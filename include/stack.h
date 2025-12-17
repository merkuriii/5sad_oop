#ifndef STACK_H
#define STACK_H

#include <memory>
#include <iterator>
#include <cstddef>

template <class T, class Allocator = std::allocator<T>>
class Stack {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n) : value(v), next(n) {}
    };

    Node* head = nullptr;

    using node_allocator_type = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
    node_allocator_type node_alloc;

    void destroy_node(Node* node);

public:
    using allocator_type = Allocator;

    explicit Stack(const Allocator& alloc = Allocator());
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& val);
    void pop();
    T& top();
    const T& top() const;
    bool empty() const;
    void clear();

    class iterator {
    private:
        Node* current;
        friend class Stack;

        iterator(Node* node) : current(node) {}

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() : current(nullptr) {}

        reference operator*() const { return current->value; }
        pointer operator->() const { return &current->value; }

        iterator& operator++() {
            current = current->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const { return current == other.current; }
        bool operator!=(const iterator& other) const { return !(*this == other); }
    };

    iterator begin();
    iterator end();
};

#endif