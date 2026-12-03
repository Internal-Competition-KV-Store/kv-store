#include <iostream>
#include "map.hh"

int main() {
    KV_Store store = KV_Store();

    store.set(1, "Test_A");
    std::cout << store.toString(store.get(1)) << std::endl;

    store.set("2", "Test_B");
    std::cout << store.toString(store.get("2")) << std::endl;

    store.set("3", 10000);
    std::cout << store.toString(store.get("3")) << std::endl;

    store.set(4, 20000);
    std::cout << store.toString(store.get(4)) << std::endl;

    store.remove(4);
    store.remove("3");
    store.remove("2");
    store.remove(1);

    std::cout << store.contains(1) << std::endl;
    
    std::cout << store.contains("2") << std::endl;

    std::cout << store.contains("3") << std::endl;

    std::cout << store.contains(4) << std::endl;

    return 0;
}