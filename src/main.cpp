#include <print>
#include "prufer.hpp"


int main(void)
{
    vgraph g = {
        {3},
        {2, 3, 4},
        {1},
        {0, 1},
        {1}
    };

    auto res = naive_constract_code_prufer(g);

    std::println("{}", res);

    return 0;
}
