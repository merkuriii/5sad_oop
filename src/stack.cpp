#include "stack.h"
#include "person.h"

template <class T, class Allocator>
Stack<T, Allocator>::Stack(const Allocator& alloc) : node_alloc(alloc), head(nullptr) {}

template <class T, class Allocator>
Stack<T, Allocator>::~Stack() {
    clear();
}

template <class T, class Allocator>
void Stack<T, Allocator>::destroy_node(Node* node) {
    std::allocator_traits<node_allocator_type>::destroy(node_alloc, node);
    std::allocator_traits<node_allocator_type>::deallocate(node_alloc, node, 1);
}

template <class T, class Allocator>
void Stack<T, Allocator>::push(const T& val) {
    Node* new_node = std::allocator_traits<node_allocator_type>::allocate(node_alloc, 1);
    std::allocator_traits<node_allocator_type>::construct(node_alloc, new_node, val, head);
    head = new_node;
}

template <class T, class Allocator>
void Stack<T, Allocator>::pop() {
    if (empty()) {
        throw std::out_of_range("Stack is empty");
    }
    Node* temp = head;
    head = head->next;
    destroy_node(temp);
}

template <class T, class Allocator>
T& Stack<T, Allocator>::top() {
    if (empty()) {
        throw std::out_of_range("Stack is empty");
    }
    return head->value;
}

template <class T, class Allocator>
const T& Stack<T, Allocator>::top() const {
    if (empty()) {
        throw std::out_of_range("Stack is empty");
    }
    return head->value;
}

template <class T, class Allocator>
bool Stack<T, Allocator>::empty() const {
    return head == nullptr;
}

template <class T, class Allocator>
void Stack<T, Allocator>::clear() {
    while (!empty()) {
        pop();
    }
}

template <class T, class Allocator>
typename Stack<T, Allocator>::iterator Stack<T, Allocator>::begin() {
    return iterator(head);
}

template <class T, class Allocator>
typename Stack<T, Allocator>::iterator Stack<T, Allocator>::end() {
    return iterator(nullptr);
}

// Explicit instantiations for common types (to allow definitions in .cpp)
template class Stack<int, std::pmr::polymorphic_allocator<int>>;
template class Stack<Person, std::pmr::polymorphic_allocator<Person>>;
template class Stack<int, std::allocator<int>>;
template class Stack<Person, std::allocator<Person>>;