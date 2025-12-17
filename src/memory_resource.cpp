#include "memory_resource.h"
#include <stdexcept>
#include <new>

MyMemoryResource::MyMemoryResource(std::size_t size) : arena_size(size) {
    upstream = std::pmr::new_delete_resource();
    arena = upstream->allocate(arena_size, alignof(std::max_align_t));
    if (!arena) {
        throw std::bad_alloc();
    }
    free_blocks.push_back({arena, arena_size});
}

MyMemoryResource::~MyMemoryResource() {
    upstream->deallocate(arena, arena_size, alignof(std::max_align_t));
}

void* MyMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    if (bytes == 0) {
        return nullptr;
    }

    for (auto it = free_blocks.begin(); it != free_blocks.end(); ++it) {
        uintptr_t start = reinterpret_cast<uintptr_t>(it->ptr);
        uintptr_t adjust = (alignment - (start % alignment)) % alignment;
        if (adjust + bytes <= it->size) {
            void* aligned_ptr = reinterpret_cast<void*>(start + adjust);
            if (adjust > 0) {
                // Split prefix
                FreeBlock prefix = {it->ptr, adjust};
                it = free_blocks.insert(it, prefix) + 1;
            }
            if (adjust + bytes < it->size) {
                // Split suffix
                it->ptr = reinterpret_cast<void*>(start + adjust + bytes);
                it->size -= adjust + bytes;
            } else {
                // Remove the block
                free_blocks.erase(it);
            }
            return aligned_ptr;
        }
    }
    // If no suitable block, throw (as per fixed strategy)
    throw std::bad_alloc();
}

void MyMemoryResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
    if (p == nullptr || bytes == 0) {
        return;
    }
    free_blocks.push_back({p, bytes});
    std::sort(free_blocks.begin(), free_blocks.end());
    merge_free_blocks();
}

void MyMemoryResource::merge_free_blocks() {
    for (auto it = free_blocks.begin(); it != free_blocks.end() - 1; ) {
        auto next_it = it + 1;
        uintptr_t end = reinterpret_cast<uintptr_t>(it->ptr) + it->size;
        if (end == reinterpret_cast<uintptr_t>(next_it->ptr)) {
            it->size += next_it->size;
            free_blocks.erase(next_it);
        } else {
            ++it;
        }
    }
}

bool MyMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}