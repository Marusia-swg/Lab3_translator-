#include "translator.h"
#include <cassert>
#include <iostream>

void test_stack() {
    Stack<int> s;
    s.push(10); s.push(20);
    assert(s.top() == 20);
    s.pop();
    assert(s.top() == 10);
    std::cout << "[OK] test_stack\n";
}