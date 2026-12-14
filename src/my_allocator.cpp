#ifndef _MY_ALLOCATOR_CPP_
#define _MY_ALLOCATOR_CPP_

#include "my_allocator.h"

namespace My {

    // ---- allocator copy-constructor from different type ----
    template <typename T>
    template <typename U>
    allocator<T>::allocator(const allocator<U>&) noexcept
    {
        // Stateless allocator — nothing to copy.
    }

    // ---- allocate ----
    template <typename T>
    T* allocator<T>::allocate(std::size_t n)
    {
        if (n == 0)
            return nullptr;

        // If the request fits in a FreeNode and only one object is requested,
        // try to serve it from the free-list (small-object pool).
        if (n == 1 && sizeof(T) <= sizeof(FreeNode)) {
            if (free_list_head != nullptr) {
                FreeNode* node = free_list_head;
                free_list_head = free_list_head->next;
                return reinterpret_cast<T*>(node);
            }

            // Pool exhausted — allocate a new block of pool_block_size nodes.
            void* block = ::operator new(pool_block_size * sizeof(FreeNode));
            FreeNode* nodes = static_cast<FreeNode*>(block);

            // Link all nodes into the free list (nodes[1] .. nodes[N-1]).
            for (std::size_t i = 0; i < pool_block_size - 1; ++i) {
                nodes[i].next = &nodes[i + 1];
            }
            nodes[pool_block_size - 1].next = nullptr;
            free_list_head = &nodes[1];       // nodes[1..N-1] are on the free list

            return reinterpret_cast<T*>(&nodes[0]);  // return nodes[0] to the caller
        }

        // Fallback: use global operator new for large or multi-object requests.
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    // ---- deallocate ----
    template <typename T>
    void allocator<T>::deallocate(T* p, std::size_t n) noexcept
    {
        if (p == nullptr)
            return;

        // If the object fits in a FreeNode, return it to the free-list pool.
        if (n == 1 && sizeof(T) <= sizeof(FreeNode)) {
            FreeNode* node = reinterpret_cast<FreeNode*>(p);
            node->next = free_list_head;
            free_list_head = node;
            return;
        }

        // Fallback: release via global operator delete.
        ::operator delete(p, n * sizeof(T));
    }

    // ---- operator== ----
    template <typename T, typename U>
    bool operator==(const allocator<T>&, const allocator<U>&) noexcept
    {
        // All instances of this stateless allocator are equal.
        return true;
    }

}

#endif
