#include <aonyx/util/escape.hpp>
#include <iostream>

int main()
{
    std::cout << aonyx::util::escape_html("<aonyx>") << '\n';
}
