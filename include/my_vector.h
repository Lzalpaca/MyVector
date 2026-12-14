#ifndef _MY_VECTOR_H
#define _MY_VECTOR_H

#include <cstddef>
#include "my_allocator.h"
#include "my_iterator.h"
#include "my_type_traits.h"

namespace My{

    template <typename T, typename Alloc = allocator<T>>
    class vector {
    public:
        using type              = vector<T, Alloc>;

        using value_type        = T;
        using allocator_type    = Alloc;
        using size_type         = std::size_t;
        using difference_type   = std::ptrdiff_t;
        using reference         = T&;
        using const_reference   = const T&;
        using pointer           = T*;
        using const_pointer     = const T*;
        using iterator          = pointer;
        using const_iterator    = const_pointer;
        using reverse_iterator  = My::reverse_iterator<iterator>;
        using const_reverse_iterator = My::reverse_iterator<const_iterator>;

        vector() noexcept(noexcept(Alloc()));
        explicit vector(const Alloc& alloc) noexcept;
        vector(size_type n, const T& value, const Alloc& alloc = Alloc());
        vector(const vector& other);
        vector(vector&& other) noexcept;
        ~vector();

        vector& operator=(const vector& other);
        vector& operator=(vector&& other) noexcept;

        size_type size() const noexcept;
        size_type capacity() const noexcept;
        bool empty() const noexcept;

        reference operator[](size_type n);
        const_reference operator[](size_type n) const;
        reference front();
        const_reference front() const;
        reference back();
        const_reference back() const;
        reference at(size_type n);
        const_reference at(size_type n) const;
        pointer data() noexcept;
        const_pointer data() const noexcept;

        void push_back(const T& value);
        void push_back(T&& value);

        template <typename... Args>
        reference emplace_back(Args&&... args);

        void pop_back();
        void clear() noexcept;
        void reserve(size_type new_cap);
        void shrink_to_fit();
        void resize(size_type count);
        void resize(size_type count, const T& value);

        iterator insert(const_iterator pos, const T& value);
        iterator insert(const_iterator pos, T&& value);
        template <typename... Args>
        iterator emplace(const_iterator pos, Args&&... args);

        iterator erase(const_iterator pos);
        iterator erase(const_iterator first, const_iterator last);

        void assign(size_type n, const T& value);

        void swap(vector& other) noexcept;

        iterator begin() noexcept;
        const_iterator begin() const noexcept;
        const_iterator cbegin() const noexcept;
        iterator end() noexcept;
        const_iterator end() const noexcept;
        const_iterator cend() const noexcept;
        reverse_iterator rbegin() noexcept;
        const_reverse_iterator rbegin() const noexcept;
        reverse_iterator rend() noexcept;
        const_reverse_iterator rend() const noexcept;

        friend bool operator==(const vector& lhs, const vector& rhs)
        {
            size_type lhs_sz = lhs.end_ - lhs.begin_;
            size_type rhs_sz = rhs.end_ - rhs.begin_;
            if (lhs_sz != rhs_sz) return false;
            for (size_type i = 0; i < lhs_sz; ++i) {
                if (lhs.begin_[i] != rhs.begin_[i]) return false;
            }
            return true;
        }

        friend bool operator!=(const vector& lhs, const vector& rhs)
        {
            return !(lhs == rhs);
        }

    private:
        pointer         begin_ = nullptr;
        pointer         end_   = nullptr;
        pointer         cap_   = nullptr;
        allocator_type  alloc_;

        void destroy_range(pointer first, pointer last) noexcept;
        void reallocate(size_type new_cap);
    };

}

#include "my_vector.cpp"
#endif
