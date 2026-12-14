#pragma once

#include <cstddef>
#include <stack>
#include <vector>

// дерево без ссылки на родителя
// без рекурсии!!!

template <typename Key, typename Data>
class BinarySearchTree
{
private:
    struct Node
    {
        Key key;
        Data data;
        Node *left = nullptr, *right = nullptr;

        Node(const Key& k, const Data& d) : key(k), data(d) {}
    } *root = nullptr;

    std::size_t count = 0;

    void clear() noexcept
    {
        while (root)
        {
            if (root->left)
            {
                Node* left = root->left;
                root->left = left->right;
                left->right = root;
                root = left;
            }
            else
            {
                Node* old = root;
                root = root->right;
                delete old;
            }
        }

        count = 0;
    }

    Node** find_node(const Key& key) const
    {
        Node** p = (Node**)&root;

        while (*p && (*p)->key != key)
        {
            p = (*p)->key < key ? &((*p)->right) : &((*p)->left);
        }

        return p;
    }

public:
    BinarySearchTree() = default;

    ~BinarySearchTree()
    {
        clear();
    }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    BinarySearchTree(BinarySearchTree&&) = delete;
    BinarySearchTree& operator=(BinarySearchTree&&) = delete;

    void insert(const Key& key, const Data& data)
    {
        Node** pos = find_node(key);

        if (*pos)
        {
            (*pos)->data = data;
            return;
        }

        *pos = new Node(key, data);
        ++count;
    }

    Data* find(const Key& key)
    {
        Node** pos = find_node(key);
        return *pos ? &((*pos)->data) : nullptr;
    }

    const Data* find(const Key& key) const
    {
        const Node* const* pos = find_node(key);
        return *pos ? &((*pos)->data) : nullptr;
    }

    const Node* find_next(const Key& key) const
    {
        const Node* pos = root;
        const Node* res = nullptr;

        while (pos)
        {
            if (key < pos->key)
            {
                res = pos;
                pos = pos->left;
            }
            else
            {
                pos = pos->right;
            }
        }

        return res;
    }

    const Node* find_prev(const Key& key) const
    {
        const Node* pos = root;
        const Node* res = nullptr;

        while (pos)
        {
            if (pos->key < key)
            {
                res = pos;
                pos = pos->right;
            }
            else
            {
                pos = pos->left;
            }
        }

        return res;
    }

    void erase(const Key& key)
    {
        Node** pos = find_node(key);

        if (!(*pos))
        {
            return;
        }

        Node* cand = *pos;

        // Нет детей
        if (!(cand->left) && !(cand->right))
        {
            delete cand;
        }

        // Только один ребёнок
        if (cand->left || cand->right)
        {
            *pos = cand->left ? cand->left : cand->right;
            delete cand;
        }
        // Два ребёнка
        else
        {
            Node** next = (Node**)&cand->right;

            while ((*next)->left)
            {
                next = &((*next)->left);
            }

            Node* success = *next;
            *next = success->right; 

            success->left = cand->left;
            success->right = cand->right;

            *pos = success;
            delete cand;
        }

        --count;
    }

    void erase_v2(const Key& key)
    {
        Node** pos = find_node(key);

        if (!(*pos))
        {
            return;
        }

        Node** to_delete = pos;

        if ((*pos)->left || (*pos)->right)
        {
            to_delete = &((*to_delete)->right);

            while (!((*to_delete)->left))
            {
                to_delete = &((*to_delete)->left);
            }

            (*pos)->key = std::move((*to_delete)->key);
            (*pos)->data = std::move((*to_delete)->data);
        }

        Node* z = *to_delete;
        *to_delete = z->left ? z->left : z->right;
        delete z;
        --count;
    }

    // std::string print_tree() <- code from height()
    std::string print_tree()
    {
        if (count == 0)
        {
            return "";
        }

        std::string result;
        std::stack<std::pair<Node*, std::size_t>> stack;
        stack.push({root, 0});

        // while ()




        return result;
    }

    std::size_t height()
    {

    }

    // std::size_t find_constant_C*logn

    std::size_t size() const noexcept
    {
        return count;
    }

    bool empty() const noexcept
    {
        return count == 0;
    }
};
