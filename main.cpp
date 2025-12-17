#include "memory_resource.h"
#include "stack.h"
#include "person.h"
#include <iostream>
#include <memory_resource>
#include <string>


int main() {
    MyMemoryResource mr(1024 * 1024);  // 1MB arena
    std::pmr::polymorphic_allocator<int> int_alloc(&mr);
    Stack<int, std::pmr::polymorphic_allocator<int>> int_stack(int_alloc);

    int_stack.push(1);
    int_stack.push(2);
    int_stack.push(3);

    std::cout << "Int stack (from top to bottom):" << std::endl;
    for (auto it = int_stack.begin(); it != int_stack.end(); ++it) {
        std::cout << *it << std::endl;
    }

    while (!int_stack.empty()) {
        std::cout << "Top: " << int_stack.top() << std::endl;
        int_stack.pop();
    }

    std::pmr::polymorphic_allocator<Person> person_alloc(&mr);
    Stack<Person, std::pmr::polymorphic_allocator<Person>> person_stack(person_alloc);

    person_stack.push({"Alice", 30});
    person_stack.push({"Bob", 25});

    std::cout << "Person stack (from top to bottom):" << std::endl;
    for (auto it = person_stack.begin(); it != person_stack.end(); ++it) {
        std::cout << it->name << ", " << it->age << std::endl;
    }

    return 0;
}