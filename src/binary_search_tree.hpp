#pragma once

#include <cstddef>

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

    // constructors
    // ...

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

    Node** find_node(const Key& key)
    {
        Node** p = (Node**)&root;

        while (*p && (*p)->key != key)
        {
            p = (*p)->key < key ? &((*p)->right) : &((*p)->left);
        }

        return p;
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
        const Node* p = root;
        const Node* res = nullptr;

        while (p)
        {
            if (key < p->key)
            {
                res = p;
                p = p->left;
            }
            else
            {
                p = p->right;
            }
        }

        return res;
    }

    const Node* find_prev(const Key& key) const
    {
        const Node* p = root;
        const Node* res = nullptr;

        while (p)
        {
            if (p->key < key)
            {
                res = p;
                p = p->right;
            }
            else
            {
                p = p->left;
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
        // Нет детей или только один ребёнок
        if (!(cand->left) || !(cand->right))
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

    std::size_t size() const noexcept
    {
        return count;
    }

    bool empty() const noexcept
    {
        return count == 0;
    }
};
