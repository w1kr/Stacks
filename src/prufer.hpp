#pragma once

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <iterator>
#include <random>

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


std::vector<std::size_t> optimized_constract_code_prufer(const vgraph& src)
{
    std::vector<std::size_t> res;
    const std::size_t n = src.size();
    std::vector<std::size_t> degree(n);
    std::priority_queue<std::size_t, std::vector<std::size_t>, std::greater<std::size_t>> queue;

    for (std::size_t i = 0; i < n; ++i)
    {
        degree[i] = src[i].size();
        
        if (degree[i] == 1)
        {
            queue.push(i);
        }
    }

    std::size_t dist = n;

    while (dist > 2)
    {
        const std::size_t leaf = queue.top();
        queue.pop();
        
        std::size_t neigh = n;

        for (const auto v : src[leaf])
        {
            if (degree[v] > 0)
            {
                neigh = v;
                break;
            }
        }

        res.push_back(neigh);
        degree[leaf] = 0;
        --degree[neigh];

        if (degree[neigh] == 1)
        {
            queue.push(neigh);
        }

        --dist;
    }

    return res;
}


std::vector<std::size_t> ideal_constract_code_prufer(const vgraph& src)
{
    std::vector<std::size_t> res;
    const std::size_t n = src.size();
    res.reserve(n > 2 ? n - 2 : 0);

    if (n <= 2)
    {
        return res;
    }

    std::vector<std::size_t> degree(n);

    for (std::size_t i = 0; i < n; ++i)
    {
        degree[i] = src[i].size();
    }

    std::size_t cur = 0;

    while (cur < n && degree[cur] != 1)
    {
        ++cur;
    }

    std::size_t leaf = cur;

    for (std::size_t i = 0; i < n - 2; ++i)
    {
        std::size_t candidate = n;

        for (const auto v : src[leaf])
        {
            if (degree[v] > 0)
            {
                candidate = v;
                break;
            }
        }

        res.push_back(candidate);
        degree[leaf] = 0;
        --degree[candidate];

        if (i + 1 == n - 2)
        {
            break;
        }

        if (candidate < cur && degree[candidate] == 1)
        {
            leaf = candidate;
            continue;
        }

        ++cur;

        while (cur < n && degree[cur] != 1)
        {
            ++cur;
        }

        leaf = cur;
    }

    return res;
}


vgraph generate_random_tree(std::size_t n)
{
    vgraph g(n);

    std::random_device rd;
    std::mt19937 gen(rd());

    for (std::size_t i = 1; i < n; ++i)
    {
        std::uniform_int_distribution<std::size_t> dist(0, i - 1);
        const std::size_t parent = dist(gen);

        g[i].push_back(parent);
        g[parent].push_back(i);
    }

    // random reset new numbers of vertex (std::shuffle)
    std::shuffle(g.begin(), g.end(), gen);

    return g;
}


vgraph generate_random_sun(std::size_t n)
{
    vgraph g(n);

    std::random_device rd;
    std::mt19937 gen(rd());

    for (std::size_t i = 1; i < n; ++i)
    {
        g[0].push_back(i);
        g[i].push_back(0);
    }

    std::shuffle(g.begin(), g.end(), gen);

    return g;
}


vgraph naive_decode_code_prufer(const std::vector<std::size_t>& code)
{
    const std::size_t n = code.size() + 2;
    vgraph g(n);
    std::vector<std::size_t> unused(n);

    for (std::size_t i = 0; i < n; ++i)
    {
        unused[i] = i;
    }

    for (std::size_t i = 0; i < code.size(); ++i)
    {
        auto leaf = std::find_if(unused.begin(), unused.end(), [&](std::size_t v)
        {
            return std::find(code.begin() + i, code.end(), v) == code.end();
        });

        const std::size_t u = *leaf;
        const std::size_t v = code[i];

        g[u].push_back(v);
        g[v].push_back(u);

        unused.erase(leaf);
    }

    g[unused[0]].push_back(unused[1]);
    g[unused[1]].push_back(unused[0]);

    return g;
}


vgraph optimized_decode_code_prufer(const std::vector<std::size_t>& code)
{
    const std::size_t n = code.size() + 2;
    vgraph g(n);
    std::vector<std::size_t> unused(n);
    std::vector<std::size_t> counts(n, 0);

    for (std::size_t i = 0; i < n; ++i)
    {
        unused[i] = i;
    }

    for (const auto v : code)
    {
        ++counts[v];
    }

    for (const auto v : code)
    {
        std::size_t i = 0;

        while (counts[unused[i]] != 0)
        {
            ++i;
        }

        const std::size_t u = unused[i];

        g[u].push_back(v);
        g[v].push_back(u);

        --counts[v];
        unused.erase(unused.begin() + i);
    }

    g[unused[0]].push_back(unused[1]);
    g[unused[1]].push_back(unused[0]);

    return g;
}


vgraph ideal_decode_code_prufer(const std::vector<std::size_t>& code)
{
    const std::size_t n = code.size() + 2;
    vgraph g(n);
    std::vector<std::size_t> counts(n, 0);
    std::vector<bool> removed(n, false);

    for (const auto v : code)
    {
        ++counts[v];
    }

    std::size_t u = 0;
    std::size_t candidate = n;

    for (const auto v : code)
    {
        std::size_t leaf;

        if (candidate < u && counts[candidate] == 0)
        {
            leaf = candidate;
        }
        else
        {
            while (u < v && (counts[u] != 0 || removed[u]))
            {
                ++u;
            }

            leaf = u;
            ++u;
        }

        g[leaf].push_back(v);
        g[v].push_back(leaf);

        removed[leaf] = true;
        candidate = v;
        --counts[v];
    }

    std::size_t first = n;
    std::size_t second = n;

    for (std::size_t i = 0; i < n; ++i)
    {
        if (!removed[i])
        {
            if (first == n)
            {
                first = i;
            }
            else
            {
                second = i;
                break;
            }
        }
    }

    g[first].push_back(second);
    g[second].push_back(first);

    return g;
}
