#include "translator.h"
#include <cassert>
#include <iostream>

void test_queue() {
    Queue<int> q;
    q.push(1); q.push(2); q.push(3);
    assert(q.front() == 1);
    q.pop();
    assert(q.front() == 2);
    std::cout << "[OK] test_queue\n";
}