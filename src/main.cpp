#include <print>
#include <chrono>
#include "prufer.hpp"


int main(void)
{
    vgraph random_tree = generate_random_tree(5000);
    
    auto start_naive2 = std::chrono::steady_clock::now();
    vgraph g2 = random_tree;
    auto code_naive2 = naive_constract_code_prufer_v2(g2.begin(), g2.end());
    auto end_naive2 = std::chrono::steady_clock::now();
    auto timer_naive2 = std::chrono::duration_cast<std::chrono::milliseconds>(end_naive2 - start_naive2);

    // optimization naive to code prufer
    auto start_optimized = std::chrono::steady_clock::now();
    auto code_optimized = optimized_constract_code_prufer(random_tree);
    auto end_optimized = std::chrono::steady_clock::now();
    auto timer_optimized = std::chrono::duration_cast<std::chrono::milliseconds>(end_optimized - start_optimized);

    // ideal to code prufer
    auto start_ideal = std::chrono::steady_clock::now();
    auto code_ideal = optimized_constract_code_prufer(random_tree);
    auto end_ideal = std::chrono::steady_clock::now();
    auto timer_ideal = std::chrono::duration_cast<std::chrono::milliseconds>(end_ideal - start_ideal);

    if (!(code_naive2.size() == code_optimized.size() &&
        code_optimized.size() == code_ideal.size()))
    {
        std::println("Some results are incorrect");
        return 1;
    }

    for (std::size_t i = 0; i < code_ideal.size(); ++i)
    {
        if (!(code_naive2[i] == code_optimized[i] &&
            code_optimized[i] == code_ideal[i]))
        {
            std::println("Some results are incorrect");
            return 1;
        }
    }

    std::println("Naive constract code prufer with iters:\t{}", timer_naive2);
    std::println("Optimized constract code prufer:\t{}", timer_optimized);
    std::println("Ideal constract code prufer:\t\t{}\n", timer_ideal);

    // ============================================================================

    auto start_naive_decode = std::chrono::steady_clock::now();
    vgraph g_naive = naive_decode_code_prufer(code_ideal);
    auto end_naive_decode = std::chrono::steady_clock::now();
    auto timer_naive_decode = std::chrono::duration_cast<std::chrono::milliseconds>(end_naive_decode - start_naive_decode);
    std::println("Naive decode code prufer:\t{}", timer_naive_decode);

    auto start_optimized_decode = std::chrono::steady_clock::now();
    vgraph g_optimized = optimized_decode_code_prufer(code_ideal);
    auto end_optimized_decode = std::chrono::steady_clock::now();
    auto timer_optimized_decode = std::chrono::duration_cast<std::chrono::milliseconds>(end_optimized_decode - start_optimized_decode);
    std::println("Optimized decode code prufer:\t{}", timer_optimized_decode);

    auto start_ideal_decode = std::chrono::steady_clock::now();
    vgraph g_ideal = ideal_decode_code_prufer(code_ideal);
    auto end_ideal_decode = std::chrono::steady_clock::now();
    auto timer_ideal_decode = std::chrono::duration_cast<std::chrono::milliseconds>(end_ideal_decode - start_ideal_decode);
    std::println("Ideal decode code prufer:\t{}", timer_ideal_decode);

    return 0;
}
