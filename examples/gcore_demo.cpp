#include "gcore/gcore.hpp"

#include <iostream>

int main() {
    gcore::HandlePool<int> pool(4);
    std::optional<gcore::Handle> handle = pool.create(42);
    std::cout << "hash: " << gcore::hash_text("player.run") << '\n';
    std::cout << "handle: " << (handle ? "yes" : "no") << '\n';
    std::cout << "length: " << gcore::length({3.0f, 4.0f}) << '\n';
    return 0;
}
