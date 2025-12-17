#ifndef MEMORY_RESOURCE_H
#define MEMORY_RESOURCE_H

#include <memory_resource>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <algorithm>

class MyMemoryResource : public std::pmr::memory_resource {
private:
    struct FreeBlock {
        void* ptr;
        std::size_t size;
        bool operator<(const FreeBlock& other) const {
            return reinterpret_cast<uintptr_t>(ptr) < reinterpret_cast<uintptr_t>(other.ptr);
        }
    };

    std::vector<FreeBlock> free_blocks;
    void* arena;
    std::size_t arena_size;
    std::pmr::memory_resource* upstream;

    void merge_free_blocks();

protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

public:
    MyMemoryResource(std::size_t size = 1024 * 1024);
    ~MyMemoryResource();
};

#endif