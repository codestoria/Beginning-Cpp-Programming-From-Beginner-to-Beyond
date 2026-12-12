// Section 18
// Catch standard exceptions.

#include <iostream>
#include <new>
#include <vector>

int main() {
    try {
        // Simulate allocation failure without exhausting system memory.
        throw std::bad_alloc{};
    } catch (const std::bad_alloc &ex) {
        std::cerr << ex.what() << std::endl;
    }

    std::vector<int> vec{1, 2, 3, 4, 5};

    try {
        std::cout << vec.at(10);
    } catch (const std::out_of_range &ex) {
        std::cerr << ex.what() << std::endl;
    }

    std::cout << "Bye" << std::endl;

    return 0;
}
