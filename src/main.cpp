#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cmath>
#include <cstddef>


struct rectangle
{
    long double width;
    long double height;
};


long double calculate_flooded_cobbles(const std::vector<rectangle>& src)
{
    std::vector<long double> dist(src.size() + 1, 0.0);

    for (std::size_t idx = 0; idx < src.size(); ++idx)
    {
        dist[idx + 1] = dist[idx] + src[idx].width;
    }

    std::stack<std::size_t> stack;
    long double result = 0.0;

    for (std::size_t idx = 0; idx < src.size(); ++idx)
    {
        while (!stack.empty() && src[stack.top()].height < src[idx].height)
        {
            long double htop = src[stack.top()].height;
            stack.pop();

            if (!stack.empty())
            {
                result += (std::min(src[stack.top()].height, src[idx].height) - htop) * (dist[idx] - dist[stack.top() + 1]);
            }
        }

        stack.push(idx);
    }

    return result;
}


long double calculate_smuggling(const std::vector<rectangle>& src)
{
    std::vector<long double> dist(src.size() + 1, 0.0);

    for (std::size_t idx = 0; idx < src.size(); ++idx)
    {
        dist[idx + 1] = dist[idx] + src[idx].width;
    }

    std::stack<std::ptrdiff_t> stack;
    stack.push(-1);

    long double M = 0.0;

    for (std::size_t idx = 0; idx <= src.size(); ++idx)
    {
        long double current_height = idx == src.size() ? 0.0 : src[idx].height;

        while (stack.top() != -1 && src[stack.top()].height > current_height)
        {
            long double h = src[stack.top()].height;
            stack.pop();
            std::size_t left = static_cast<std::size_t>(stack.top() + 1);
            long double w = dist[idx] - dist[left];
            M = std::max(M, h * w);
        }

        stack.push(static_cast<std::ptrdiff_t>(idx));
    }

    return M;
}

// доделать этот + задача о контрабанде

int main(void)
{
    std::vector<rectangle> src = {
        {1.0L, 4.0L},
        {2.0L, 1.0L},
        {1.0L, 3.0L},
        {3.0L, 1.0L},
        {1.0L, 4.0L}
    };

    long double res = calculate_flooded_cobbles(src);
    std::cout << res << '\n';


    src = {
        {1.0L, 6.0L},
        {2.0L, 5.0L},
        {1.0L, 4.0L},
        {3.0L, 3.0L},
        {1.0L, 2.0L}
    };

    res = calculate_smuggling(src);
    std::cout << res << '\n';

    return 0;
}
