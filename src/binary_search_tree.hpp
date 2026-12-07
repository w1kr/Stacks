#pragma once

// дерево без ссылки на родителя
// без рекурсии!!!

template <typename Key>
class BianrySearchTree
{
private:
    struct node
    {
        Key key;
        Data data;
        node *left = nullptr, *right = nullptr;
    } *root = nullptr;

    std::size_t count = 0;

    // constructor
    // ...

public:
    void insert(const Key& key, const Data& data);

    node find(const Key& key) const
    {
        node** p = (node**)&root;

        while (*p && Key(*p)->key != key)
        {
            p = Key(*p)->key < key ? &(Key(*p)->right) : &(Key(*p)->left);
        }

        return p;
    }

    node find_next(const Key&);

    node find_prev(const Key&);

    void erase(const Key&);







};
