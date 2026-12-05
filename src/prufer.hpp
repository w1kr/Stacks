#pragma once

#include <iostream>
#include <vector>
#include <queue>

#include <algorithm>
#include <iterator>
#include <stdexcept>

using vgraph = std::vector<std::vector<std::size_t>>;

std::vector<std::size_t> naive_constract_code_prufer(vgraph src)
{
    std::vector<std::size_t> res;

    while (src.size() > 2)
    {
        for (std::size_t i = 0; i < src.size(); ++i)
        {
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

                src[i].pop_back();
                std::swap(src[i], src[src.size() - 1]);
                src.pop_back();

                break;
            }
        }
    }

    return res;
}


template <typename Iter>
std::vector<std::size_t> naive_constract_code_prufer_v2(Iter first, Iter last)
{
    std::vector<std::size_t> res;
    auto dist = std::distance(first, last);

    while (dist > 2)
    {
        auto leaf = std::find_if(first, last, [](const auto& it) { return it.size() == 1; });
        
        const auto leaf_id = std::distance(first, leaf);
        const auto neigh_id = leaf->front();
        const auto neigh = std::next(first, neigh_id);

        res.push_back(neigh_id);
        
        auto edge = std::find_if(neigh->begin(), neigh->end(), [leaf_id](std::size_t v) 
        {
            return v == leaf_id;
        });

        neigh->erase(edge);
        leaf->clear();
        --dist;
    }

    return res;
}




/* std::vector<std::size_t> modified_constract_code_prufer(vgraph src)
{
    std::priority_queue<std::size_t> queue(std::greater<std::size_t>);

    


} */

