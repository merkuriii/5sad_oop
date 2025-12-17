// tests/test_stack.cpp
#include <gtest/gtest.h>
#include "../include/stack.h"
#include "../include/person.h"
#include <memory_resource>
#include <string>


TEST(StackTest, BasicOperationsInt) {
    Stack<int> stack;
    EXPECT_TRUE(stack.empty());

    stack.push(1);
    stack.push(2);
    stack.push(3);

    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.top(), 3);

    stack.pop();
    EXPECT_EQ(stack.top(), 2);

    stack.pop();
    EXPECT_EQ(stack.top(), 1);

    stack.pop();
    EXPECT_TRUE(stack.empty());
    EXPECT_THROW(stack.top(), std::out_of_range);
    EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(StackTest, Clear) {
    Stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.clear();
    EXPECT_TRUE(stack.empty());
}

TEST(StackTest, Iterator) {
    Stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);  // Top is 3, then 2, then 1

    auto it = stack.begin();
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(it, stack.end());
}

TEST(StackTest, WithCustomAllocator) {
    std::pmr::monotonic_buffer_resource mr(1024);
    std::pmr::polymorphic_allocator<int> alloc(&mr);
    Stack<int, std::pmr::polymorphic_allocator<int>> stack(alloc);
    stack.push(1);
    stack.push(2);
    EXPECT_EQ(stack.top(), 2);
}

TEST(StackTest, PersonStruct) {
    Stack<Person> stack;
    stack.push(Person("Alice", 30));
    stack.push(Person("Bob", 25));

    EXPECT_EQ(stack.top(), Person("Bob", 25));
    stack.pop();
    EXPECT_EQ(stack.top(), Person("Alice", 30));
    stack.pop();
    EXPECT_TRUE(stack.empty());
}