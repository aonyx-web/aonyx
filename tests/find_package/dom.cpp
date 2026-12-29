#include <aonyx/dom.hpp>
#include <iostream>

int main()
{
    std::cout << aonyx::dom::p("hello, aonyx!!").to_string() << '\n';
}
