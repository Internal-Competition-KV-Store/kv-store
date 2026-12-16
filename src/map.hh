#pragma once

#include <string>
#include <variant>
#include <unordered_map>

using KVStoreType = std::variant<std::string, int>;

/**
 * @brief Key-Value Store Object.
 */
class KV_Store {
    std::unordered_map<KVStoreType, KVStoreType> map;

    public: 
        /* Empty Constructor */
        KV_Store();

        /**
         * Sets the value in the map.
         * @param {KVStoreType} key - Takes in a key for the hashmap. Can be either string or integer.
         * @param {KVStoreType} b - Sets the value in the hashmap. Can be either string or integer.
         * @returns {void}
         */
        void set(KVStoreType key, KVStoreType value);

        /**
         * Gets the value in the map.
         * WARNING: This uses the 'subscript operator', so if a key doesn't exist, it will silently insert one.
         * Use the contains method before to make sure the value is there!
         * @param {KVStoreType} key - Takes in a key to fetch the value. Can be either string or integer.
         * @returns {KVStoreType} The value itself.
         */
        KVStoreType get(KVStoreType key);

        /**
         * Removes a key-value Pair.
         * @param {KVStoreType} key - The target key you want to delete.
         * @returns {bool} If the operation is successful.
         */
        bool remove(KVStoreType key);

        /**
         * Checks if a key is contained in the map.
         * @param {KVStoreType} key - The key to check for existence. Can be either string or integer.
         * @returns {bool} If it exists or not.
         */
        bool contains(KVStoreType key);

        /**
         * Returns a string representation of the key or value. TODO: Should overload '<<'. Internal use only.
         * @param {KVStoreType} val - What to convert to string.
         * @returns {string} The string representation
         */
        std::string toString(KVStoreType val);
};

