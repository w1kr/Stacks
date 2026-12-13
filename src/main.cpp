#include <print>
#include <string>
#include "binary_search_tree.hpp"


int main(void)
{
    // реализовать бинарное дерево поиска (со всеми рассмотренными операциями)
    // C*logN -> найти C (из лекции)
    // доп:
    //      1) bst.get_height() - поиск высоты
    //      2) исследование случайной высоты случ. дерева поиска
    //      3) реализовать функцию bst.visiter(worker) - перебирает узлы деерва в порядке возрастания ключа 
    //         функция worker с параметрами (key, value) которая вызывается для каждого посещенного узла
    //         например worker может выводить всё дерево, или например соклько раз value встретилось в дереве
    //      4) конструкторы копирования и перемещения и операторы копирования и перемещения

    BinarySearchTree<int, std::string> bst;

    bst.insert(50, "A");
    bst.insert(30, "B");
    bst.insert(70, "C");
    bst.insert(20, "D");
    bst.insert(40, "E");
    bst.insert(60, "F");
    bst.insert(80, "G");
    bst.insert(55, "H");
    bst.insert(65, "I");

    if (auto value = bst.find(50))
    {
        std::println("bst.find(50):\t{}", *value);
    }

    if (auto next = bst.find_next(50))
    {
        std::println("Find next(50):\t{}", next->key);
    }

    if (auto prev = bst.find_prev(50))
    //    std::cout << prev->key << '\n';
    {
        std::println("find prev(50):\t{}", prev->key);
    }

    bst.erase(50);

    // std::cout << "Size: " << bst.size() << '\n';
    std::println("Size:\t{}", bst.size());

    return 0;
}
