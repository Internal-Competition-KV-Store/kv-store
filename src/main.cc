#include <iostream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#include "map.hh"
#include "./http/httplib.h"
#include "./utils/utils.hh"

using namespace httplib;

/**
 * Creates the key-value (string (unlimited) & integer (32-bit)) store.
 * @returns {void}
 */
KV_Store BootstrapStore() {
    std::cout << "[INFO] Bootstrapping Key-Value Store..." << std::endl;
    KV_Store store = KV_Store();
    std::cout << "[INFO] Done." << std::endl;

    return store;
}

/**
 * Defines the endpoints for the HTTP server.
 * @param {KV_Store} store - The Key-Value Store.
 * @param {Serveer} svr - The HTTP server.
 * @returns {void}
 */
void BootstrapServer(KV_Store &store, Server &svr) {
    std::cout << "[INFO] Defining HTTP Endpoints..." << std::endl;

    svr.Get("/get", [&store](const Request& req, Response& res) {
        try {
            std::string key = req.get_param_value("key");
            std::string key_type = req.get_param_value("key-type");

            // Lowercase the key type.
            std::transform(
                key_type.begin(), 
                key_type.end(),
                key_type.begin(),
                [](unsigned char c) { return std::tolower(c); }
            );

            KVStoreType val;
            if (key_type == "string") {
                if (store.contains(key)) {
                    val = store.get(key);
                } else {
                    res.status = 404; // Not Found.
                    std::string failedRequestMsg = "[ERROR] KV-store returned empty for key: " + key;
                    res.set_content(failedRequestMsg, "text/plain");
                    return;
                }
            } else if (key_type == "int") {
                int x = parseInt32(key);
                if (store.contains(x)) {
                    val = store.get(x);
                } else {
                    res.status = 404; // Not Found.
                    std::string failedRequestMsg = "[ERROR] KV-store returned empty for key: " + key;
                    res.set_content(failedRequestMsg, "text/plain");
                    return;
                }
            } else {
                std::string err_msg = "[ERROR] 'key-type' do not follow the type conventions. It should only be either 'string' or 'int'.";
                throw std::invalid_argument(err_msg);
            }

            std::string transport_val;
            if (std::holds_alternative<int>(val)) {
                int x = std::get<int>(val);
                transport_val = std::to_string(x);
            } else {
                std::string y = std::get<std::string>(val);
                transport_val = (std::string) y;
            }

            res.set_content(transport_val, "text/plain");
        } catch (const std::invalid_argument &e) {
            std::cerr << "Error: " << e.what() << '\n';
            res.status = 400; // Bad Request.
            res.set_content("[ERROR] Key-Value 'get' operation failed with a invalid argument due to: " + ((std::string) e.what()), "text/plain");
            return;
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << '\n';
            res.status = 500; // Internal Server Error.
            res.set_content("[ERROR] Key-Value 'get' operation failed with an internal error of: " + ((std::string) e.what()), "text/plain");
            return;
        }
        return;
    });

    /**
     * HTTP-POST ~ Requires Multipart form.
     * The form should contain the following:
     * key ~ The actual key of what is being stored.
     * val ~ The actual value fo what is being stored.
     * key-type ~ The datatype of the key. Can be a 32-bit integer or string.
     * val-type ~ The datatype of the value. Can be a 32-bit integer or string.
     */
    svr.Post("/set", [&](const auto& req, auto& res) {
        try {
            std::string key = req.form.get_field("key");
            std::string val = req.form.get_field("value");

            std::string key_type = req.form.get_field("key-type");
            std::string val_type = req.form.get_field("val-type");

            if (
                key.empty() || 
                val.empty() || 
                key_type.empty() ||
                val_type.empty()
            ) {
                std::string errMsg = std::format(
                    "[ERROR] A field in 'multipart/form-data' has returned empty!\nBelow are received form fields.\n\tkey: \"{}\"\n\tval: \"{}\"\n\tkey_type: \"{}\"\n\tval_type: \"{}\"\n", 
                    key, val, key_type, val_type
                );
                res.status = 400;
                res.set_content(errMsg, "text/plain");
                return;
            }
            
            // Lowercase the key type.
            std::transform(
                key_type.begin(), 
                key_type.end(),
                key_type.begin(),
                [](unsigned char c) { return std::tolower(c); }
            );

            // Lowercase the value type.
            std::transform(
                val_type.begin(), 
                val_type.end(),
                val_type.begin(),
                [](unsigned char c) { return std::tolower(c); }
            );

            // Handle key parsing.
            if (key_type == "string" && val_type == "string") {
                store.set(key, val);
            } else if (key_type == "string" && val_type == "int") {
                int x = parseInt32(val);
                store.set(key, x);
            } else if (key_type == "int" && val_type == "string") {
                int x = parseInt32(key);
                store.set(x, val);
            } else if (key_type == "int" && val_type == "int") {
                int x = parseInt32(key);
                int y = parseInt32(val);
                store.set(x, y);
            } else {
                std::string err_msg = "[ERROR] Either 'key-type' and 'value-type' do not follow the type conventions. It should only be either 'string' or 'int'.";
                throw std::invalid_argument(err_msg);
            }

        } catch (const std::invalid_argument &e) {
            std::cerr << "Error: " << e.what() << '\n';
            res.status = 400; // Bad Request.
            res.set_content("[ERROR] Key-Value 'set' operation with a invalid argument due to: " + ((std::string) e.what()), "text/plain");
            return;
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << '\n';
            res.status = 500; // Internal Server Error.
            res.set_content("[ERROR] Key-Value 'set' operation failed with an internal error of: " + ((std::string) e.what()), "text/plain");
            return;
        }

        res.status = 201; // Successful.
        res.set_content("Key-Value 'set' successful!", "text/plain");
        return;
    });

    std::cout << "[INFO] Done." << std::endl;
    return;
}

int main() {
    Server svr;
    KV_Store store = BootstrapStore();

    BootstrapServer(store, svr);

    svr.listen("localhost", 8080);

    std::cout << "[INFO] Server has shutdown!" << std::endl;
    return 0;
}