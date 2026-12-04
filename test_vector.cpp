#include "translator.h"
#include <cassert>
#include <iostream>

void test_vector() {
    Vector<int> v;
    v.push_back(1); v.push_back(2); v.push_back(3);
    assert(v.size() == 3);
    assert(v[0] == 1 && v[2] == 3);
    v.clear();
    assert(v.empty());
    std::cout << "[OK] test_vector\n";
}