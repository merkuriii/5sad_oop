// tests/test_memory_resource.cpp
#include <gtest/gtest.h>
#include "../include/memory_resource.h"
#include <memory_resource>
#include <vector>
#include <string>

TEST(MyMemoryResourceTest, BasicAllocation) {
    MyMemoryResource mr(1024);
    void* p1 = mr.allocate(16);
    EXPECT_NE(p1, nullptr);
    mr.deallocate(p1, 16);
}

TEST(MyMemoryResourceTest, MultipleAllocations) {
    MyMemoryResource mr(1024);
    void* p1 = mr.allocate(16);
    void* p2 = mr.allocate(32);
    void* p3 = mr.allocate(64);
    EXPECT_NE(p1, nullptr);
    EXPECT_NE(p2, nullptr);
    EXPECT_NE(p3, nullptr);
    mr.deallocate(p2, 32);
    mr.deallocate(p1, 16);
    mr.deallocate(p3, 64);
}

TEST(MyMemoryResourceTest, MergingFreeBlocks) {
    MyMemoryResource mr(1024);
    void* p1 = mr.allocate(16);
    void* p2 = mr.allocate(32);
    void* p3 = mr.allocate(64);
    mr.deallocate(p1, 16);
    mr.deallocate(p3, 64);
    mr.deallocate(p2, 32);  // Should merge all
    void* p4 = mr.allocate(16 + 32 + 64);
    EXPECT_NE(p4, nullptr);
    mr.deallocate(p4, 16 + 32 + 64);
}

TEST(MyMemoryResourceTest, Alignment) {
    MyMemoryResource mr(1024);
    void* p1 = mr.allocate(8, 16);  // Aligned to 16
    uintptr_t addr = reinterpret_cast<uintptr_t>(p1);
    EXPECT_EQ(addr % 16, 0);
    mr.deallocate(p1, 8);
}

TEST(MyMemoryResourceTest, OutOfMemory) {
    MyMemoryResource mr(64);
    void* p1 = mr.allocate(32);
    void* p2 = mr.allocate(32);
    EXPECT_THROW(static_cast<void>(mr.allocate(1)), std::bad_alloc);
    mr.deallocate(p1, 32);
    mr.deallocate(p2, 32);
}

TEST(MyMemoryResourceTest, PolymorphicAllocator) {
    MyMemoryResource mr(1024);
    std::pmr::polymorphic_allocator<std::string> alloc(&mr);
    std::pmr::vector<std::string> vec(alloc);
    vec.push_back("test");
    EXPECT_EQ(vec.size(), 1);
    EXPECT_EQ(vec[0], "test");
}