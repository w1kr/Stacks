#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <print>


using vgraph = std::vector<std::vector<std::size_t>>;

std::vector<std::size_t> naive_constract_code_prufer(vgraph src)
{
    std::vector<std::size_t> res;

    while (src.size() > 2)
    {
        for (std::size_t i = 0; i < src.size(); ++i)
        {
            // find_if

            if (src[i].size() == 1)
            {
                std::size_t neigh = src[i][0];
                res.push_back(neigh);

                for (std::size_t j = 0; j < src[neigh].size(); ++j)
                {
                    if (src[neigh][j] == i)
                    {
                        std::swap(src[neigh][j], src[neigh][src[neigh].size() - 1]);
                        src[neigh].pop_back();
                    }
                }

                // find_if

                src[i].pop_back();
                std::swap(src[i], src[src.size() - 1]);
                src.pop_back();

                break;
            }
        }
    }

    return res;
}


/* std::vector<std::size_t> modified_constract_code_prufer(vgraph src)
{
    std::priority_queue<std::size_t> queue(std::greater<std::size_t>);

    


} */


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

/*     for (auto el : res)
    {
        std::cout << el << ' ';
    }
    std::cout << '\n'; */

    std::println("{}", res);


    return 0;
}
