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
    // (dodelat')!!! - есть фото

    // реализовать рандомизированное дерево поиска (insert_rand, insert_into_root, erase_rand)
    // поле data = размер поддерева!!! (чтобы не заводить еще одно поле size)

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

    bst.erase_v2(40);

    std::println("Size:\t{}", bst.size());

    return 0;
}
