#include <print>
#include <chrono>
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

    auto start = std::chrono::steady_clock::now();
    auto res = naive_constract_code_prufer(g);
    auto end = std::chrono::steady_clock::now();
    auto timer = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::println("Naive constract code prufer:\n{}\nTime: {}\n", res, timer);

    start = std::chrono::steady_clock::now();
    res = naive_constract_code_prufer_v2(g.begin(), g.end());
    end = std::chrono::steady_clock::now();
    timer = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::println("Naive constract code prufer with iterators:\n{}\nTime: {}", res, timer);

    return 0;
}
