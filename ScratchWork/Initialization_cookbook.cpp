#include <iostream>


struct Foo {
    explicit Foo(int) {}
};




int main() {
    Foo x(5);     // OK, direct
    Foo y{5};     // OK, direct-list
    Foo z = 5;    // ERROR: copy-init can't use an explicit constructor
    Foo w = {5};  // ERROR: same, even with braces
    return 0;
}