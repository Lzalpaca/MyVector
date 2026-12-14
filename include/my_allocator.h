#ifndef _MY_ALLOCATOR_H
#define _MY_ALLOCATOR_H

#include <cstddef>
#include <new>
#include "my_type_traits.h"

namespace My {

    template <typename T>
    class allocator {
    public:
        using value_type = T;
        using size_type = std::size_t;
        using propagate_on_container_move_assignment = true_type;
        using is_always_equal = true_type;

        allocator() = default;
        template <typename U>
        allocator(const allocator<U>&) noexcept;

        T* allocate(std::size_t n);
        void deallocate(T* p, std::size_t n) noexcept;

        template <typename U>
        struct rebind { using other = allocator<U>; };

    private:
        union FreeNode {
            FreeNode* next;
            char data[1];
        };
        static inline FreeNode* free_list_head   = nullptr;
        static inline std::size_t pool_block_size = 64;
    };

    template <typename T, typename U>
    bool operator==(const allocator<T>&, const allocator<U>&) noexcept;

}

#include "my_allocator.cpp"
#endif
