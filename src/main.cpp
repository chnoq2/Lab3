#include "doubly_linked_list.h"
#include "dynamic_array.h"
#include "singly_linked_list.h"

#include <iostream>
#include <utility>

template <typename Container>
void print(const Container& values) {
    const char* separator = "";
    for (int value : values) {
        std::cout << separator << value;
        separator = ", ";
    }
    std::cout << '\n';
}

template <typename Container>
void demonstrate(const char* name) {
    std::cout << name << '\n';
    Container values;
    for (int value = 0; value < 10; ++value) {
        values.push_back(value);
    }
    print(values);
    std::cout << values.size() << '\n';

    // удаляем справа налево, чтобы исходные индексы не сдвигались
    values.erase(6);
    values.erase(4);
    values.erase(2);
    print(values);

    values.insert(0, 10);
    print(values);

    values.insert(values.size() / 2, 20);
    print(values);

    Container moved(std::move(values));
    moved.push_back(30);
    print(moved);
}

int main() {
    demonstrate<DynamicArray<int>>("Dynamic array");
    std::cout << '\n';
    demonstrate<SinglyLinkedList<int>>("Singly linked list");
    std::cout << '\n';
    demonstrate<DoublyLinkedList<int>>("Doubly linked list");
}
