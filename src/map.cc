#include <iterator>
#include <unordered_map>

#include "map.hh"

/* Empty Constructor */
KV_Store::KV_Store() {}

void KV_Store::set(KVStoreType key, KVStoreType value) {
    map[key] = value;
}

KVStoreType KV_Store::get(KVStoreType key) {
    return map[key];
}

bool KV_Store::remove(KVStoreType key) {
    int found = map.erase(key);
    return (found == 1) ? true : false;
}

bool KV_Store::contains(KVStoreType key) {
    return map.contains(key);
}

std::string KV_Store::toString(KVStoreType val) {
    if (std::holds_alternative<int>(val)) {
        int x = std::get<int>(val);
        return std::to_string(x);
    }

    return std::get<std::string>(val);
}
