#include "translator.h"
#include <cassert>
#include <iostream>

void test_translator() {
    Translator tr;

    
    assert(tr.evaluate("2+3") == 5.0);
    
    assert(tr.evaluate("2+3*4") == 14.0);
    
    assert(tr.evaluate("(2+3)*4") == 20.0);
    assert(tr.evaluate("(((1+23)*1-22)+5)*2-7") == 7.0);

    bool caught = false;
    try {
        tr.evaluate("2++3");
    }
    catch (...) {
        caught = true;
    }
    assert(caught);

    std::cout << "[OK] test_translator\n";
}