#include <iostream>

void test_vector();
void test_stack();
void test_queue();
void test_translator();

int main() {
    std::cout << "Running lab3 tests...\n";

    test_vector();
    test_stack();
    test_queue();
    test_translator();

    std::cout << "All tests passed successfully!\n";
    return 0;
}