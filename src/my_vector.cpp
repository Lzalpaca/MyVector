#ifndef _MY_VECTOR_CPP_
#define _MY_VECTOR_CPP_

#include <new>
#include "my_vector.h"
#include "my_exception.h"

namespace My {

    // ===================================================================
    // Constructors
    // ===================================================================

    template <typename T, typename Alloc>
    vector<T, Alloc>::vector() noexcept(noexcept(Alloc()))
        : begin_(nullptr)
        , end_(nullptr)
        , cap_(nullptr)
        , alloc_()
    { }

    template <typename T, typename Alloc>
    vector<T, Alloc>::vector(const Alloc& alloc) noexcept
        : begin_(nullptr)
        , end_(nullptr)
        , cap_(nullptr)
        , alloc_(alloc)
    { }

    template <typename T, typename Alloc>
    vector<T, Alloc>::vector(size_type n, const T& value, const Alloc& alloc)
        : alloc_(alloc)
    {
        if (n > 0) {
            begin_ = alloc_.allocate(n);
            pointer p = begin_;
            try {
                for (size_type i = 0; i < n; ++i, ++p) {
                    ::new (static_cast<void*>(p)) T(value);
                }
            } catch (...) {
                // Roll back already-constructed elements.
                while (p != begin_) {
                    --p;
                    p->~T();
                }
                alloc_.deallocate(begin_, n);
                throw;
            }
            end_ = begin_ + n;
            cap_ = end_;
        }
    }

    template <typename T, typename Alloc>
    vector<T, Alloc>::vector(const vector& other)
        : alloc_(other.alloc_)
    {
        size_type n = other.end_ - other.begin_;
        if (n > 0) {
            begin_ = alloc_.allocate(n);
            pointer p = begin_;
            try {
                for (pointer src = other.begin_; src != other.end_; ++src, ++p) {
                    ::new (static_cast<void*>(p)) T(*src);
                }
            } catch (...) {
                while (p != begin_) {
                    --p;
                    p->~T();
                }
                alloc_.deallocate(begin_, n);
                throw;
            }
            end_ = begin_ + n;
            cap_ = end_;
        }
    }

    template <typename T, typename Alloc>
    vector<T, Alloc>::vector(vector&& other) noexcept
        : begin_(other.begin_)
        , end_(other.end_)
        , cap_(other.cap_)
        , alloc_(other.alloc_)           // allocator is always equal, copy is fine
    {
        other.begin_ = nullptr;
        other.end_   = nullptr;
        other.cap_   = nullptr;
    }

    // ===================================================================
    // Destructor
    // ===================================================================

    template <typename T, typename Alloc>
    vector<T, Alloc>::~vector()
    {
        if (begin_ != nullptr) {
            destroy_range(begin_, end_);
            alloc_.deallocate(begin_, static_cast<size_type>(cap_ - begin_));
        }
    }

    // ===================================================================
    // Assignment operators
    // ===================================================================

    template <typename T, typename Alloc>
    vector<T, Alloc>&
    vector<T, Alloc>::operator=(const vector& other)
    {
        if (this != &other) {
            size_type other_sz = other.end_ - other.begin_;
            if (other_sz <= static_cast<size_type>(cap_ - begin_)) {
                // We have enough capacity — overwrite in place.
                pointer p = begin_;
                pointer src = other.begin_;
                size_type common = (other_sz < static_cast<size_type>(end_ - begin_))
                                   ? other_sz
                                   : static_cast<size_type>(end_ - begin_);

                // Copy-assign over the overlap.
                for (size_type i = 0; i < common; ++i, ++p, ++src) {
                    *p = *src;
                }
                // Destroy leftovers if we are shrinking.
                if (static_cast<size_type>(end_ - begin_) > other_sz) {
                    destroy_range(begin_ + other_sz, end_);
                }
                // Construct new elements if we are growing.
                for (; src != other.end_; ++src, ++p) {
                    ::new (static_cast<void*>(p)) T(*src);
                }
                end_ = begin_ + other_sz;
            } else {
                // Need to reallocate.
                pointer new_begin = alloc_.allocate(other_sz);
                pointer p = new_begin;
                try {
                    for (pointer src = other.begin_; src != other.end_; ++src, ++p) {
                        ::new (static_cast<void*>(p)) T(*src);
                    }
                } catch (...) {
                    while (p != new_begin) {
                        --p;
                        p->~T();
                    }
                    alloc_.deallocate(new_begin, other_sz);
                    throw;
                }
                // Destroy old elements and release old storage.
                if (begin_ != nullptr) {
                    destroy_range(begin_, end_);
                    alloc_.deallocate(begin_, static_cast<size_type>(cap_ - begin_));
                }
                begin_ = new_begin;
                end_   = begin_ + other_sz;
                cap_   = end_;
            }
        }
        return *this;
    }

    template <typename T, typename Alloc>
    vector<T, Alloc>&
    vector<T, Alloc>::operator=(vector&& other) noexcept
    {
        if (this != &other) {
            // Destroy our own elements and release storage.
            if (begin_ != nullptr) {
                destroy_range(begin_, end_);
                alloc_.deallocate(begin_, static_cast<size_type>(cap_ - begin_));
            }
            // Steal other's resources.
            begin_ = other.begin_;
            end_   = other.end_;
            cap_   = other.cap_;
            alloc_ = other.alloc_;

            other.begin_ = nullptr;
            other.end_   = nullptr;
            other.cap_   = nullptr;
        }
        return *this;
    }

    // ===================================================================
    // Capacity
    // ===================================================================

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::size_type
    vector<T, Alloc>::size() const noexcept
    {
        return static_cast<size_type>(end_ - begin_);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::size_type
    vector<T, Alloc>::capacity() const noexcept
    {
        return static_cast<size_type>(cap_ - begin_);
    }

    template <typename T, typename Alloc>
    bool
    vector<T, Alloc>::empty() const noexcept
    {
        return begin_ == end_;
    }

    // ===================================================================
    // Element access
    // ===================================================================

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reference
    vector<T, Alloc>::operator[](size_type n)
    {
        return begin_[n];
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reference
    vector<T, Alloc>::operator[](size_type n) const
    {
        return begin_[n];
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reference
    vector<T, Alloc>::front()
    {
        return *begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reference
    vector<T, Alloc>::front() const
    {
        return *begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reference
    vector<T, Alloc>::back()
    {
        return *(end_ - 1);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reference
    vector<T, Alloc>::back() const
    {
        return *(end_ - 1);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reference
    vector<T, Alloc>::at(size_type n)
    {
        if (n >= static_cast<size_type>(end_ - begin_))
        {
            throw My::out_of_range("My::vector::at: index out of range");
        }
        return begin_[n];
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reference
    vector<T, Alloc>::at(size_type n) const
    {
        if (n >= static_cast<size_type>(end_ - begin_))
        {
            throw My::out_of_range("My::vector::at: index out of range");
        }
        return begin_[n];
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::pointer
    vector<T, Alloc>::data() noexcept
    {
        return begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_pointer
    vector<T, Alloc>::data() const noexcept
    {
        return begin_;
    }
    // ===================================================================
    // Modifiers — push_back / emplace_back / pop_back
    // ===================================================================

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::push_back(const T& value)
    {
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        ::new (static_cast<void*>(end_)) T(value);
        ++end_;
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::push_back(T&& value)
    {
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        ::new (static_cast<void*>(end_)) T(My::move(value));
        ++end_;
    }

    template <typename T, typename Alloc>
    template <typename... Args>
    typename vector<T, Alloc>::reference
    vector<T, Alloc>::emplace_back(Args&&... args)
    {
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        ::new (static_cast<void*>(end_)) T(My::forward<Args>(args)...);
        ++end_;
        return back();
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::pop_back()
    {
        --end_;
        end_->~T();
    }

    // ===================================================================
    // Modifiers — clear / reserve / resize
    // ===================================================================

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::clear() noexcept
    {
        destroy_range(begin_, end_);
        end_ = begin_;
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::reserve(size_type new_cap)
    {
        if (new_cap > capacity()) {
            reallocate(new_cap);
        }
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::resize(size_type count)
    {
        size_type sz = size();
        if (count < sz) {
            destroy_range(begin_ + count, end_);
            end_ = begin_ + count;
        } else if (count > sz) {
            if (count > capacity()) {
                reallocate(count);
            }
            for (size_type i = sz; i < count; ++i) {
                ::new (static_cast<void*>(begin_ + i)) T();
            }
            end_ = begin_ + count;
        }
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::resize(size_type count, const T& value)
    {
        size_type sz = size();
        if (count < sz) {
            // Shrink — destroy excess elements.
            destroy_range(begin_ + count, end_);
            end_ = begin_ + count;
        } else if (count > sz) {
            // Grow — ensure capacity and construct new elements.
            if (count > capacity()) {
                reallocate(count);
            }
            for (size_type i = sz; i < count; ++i) {
                ::new (static_cast<void*>(begin_ + i)) T(value);
            }
            end_ = begin_ + count;
        }
    }

    // ===================================================================
    // Modifiers — shrink_to_fit / insert / emplace / erase / assign / swap
    // ===================================================================

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::shrink_to_fit()
    {
        if (capacity() > size()) {
            reallocate(size());
        }
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::insert(const_iterator pos, const T& value)
    {
        size_type offset = pos - begin_;
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        pointer p = begin_ + offset;
        // Shift elements to the right.
        for (pointer src = end_; src != p; --src) {
            ::new (static_cast<void*>(src)) T(My::move(*(src - 1)));
            (src - 1)->~T();
        }
        ::new (static_cast<void*>(p)) T(value);
        ++end_;
        return p;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::insert(const_iterator pos, T&& value)
    {
        size_type offset = pos - begin_;
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        pointer p = begin_ + offset;
        for (pointer src = end_; src != p; --src) {
            ::new (static_cast<void*>(src)) T(My::move(*(src - 1)));
            (src - 1)->~T();
        }
        ::new (static_cast<void*>(p)) T(My::move(value));
        ++end_;
        return p;
    }

    template <typename T, typename Alloc>
    template <typename... Args>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::emplace(const_iterator pos, Args&&... args)
    {
        size_type offset = pos - begin_;
        if (end_ == cap_) {
            size_type new_cap = (capacity() == 0) ? 1 : capacity() * 2;
            reallocate(new_cap);
        }
        pointer p = begin_ + offset;
        for (pointer src = end_; src != p; --src) {
            ::new (static_cast<void*>(src)) T(My::move(*(src - 1)));
            (src - 1)->~T();
        }
        ::new (static_cast<void*>(p)) T(My::forward<Args>(args)...);
        ++end_;
        return p;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::erase(const_iterator pos)
    {
        pointer p = begin_ + (pos - begin_);
        p->~T();
        for (pointer dst = p; dst != end_ - 1; ++dst) {
            ::new (static_cast<void*>(dst)) T(My::move(*(dst + 1)));
            (dst + 1)->~T();
        }
        --end_;
        return p;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::erase(const_iterator first, const_iterator last)
    {
        pointer p_first = begin_ + (first - begin_);
        pointer p_last  = begin_ + (last - begin_);
        // Destroy the erased range.
        destroy_range(p_first, p_last);
        // Shift remaining elements left.
        pointer dst = p_first;
        for (pointer src = p_last; src != end_; ++src, ++dst) {
            ::new (static_cast<void*>(dst)) T(My::move(*src));
            src->~T();
        }
        end_ = dst;
        return p_first;
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::assign(size_type n, const T& value)
    {
        if (n <= capacity()) {
            // Overwrite existing and construct/destroy as needed.
            size_type sz = size();
            pointer p = begin_;
            size_type i = 0;
            for (; i < n && i < sz; ++i, ++p) {
                *p = value;
            }
            for (; i < n; ++i, ++p) {
                ::new (static_cast<void*>(p)) T(value);
            }
            if (n < sz) {
                destroy_range(begin_ + n, end_);
            }
            end_ = begin_ + n;
        } else {
            pointer new_begin = alloc_.allocate(n);
            pointer p = new_begin;
            try {
                for (size_type i = 0; i < n; ++i, ++p) {
                    ::new (static_cast<void*>(p)) T(value);
                }
            } catch (...) {
                while (p != new_begin) {
                    --p;
                    p->~T();
                }
                alloc_.deallocate(new_begin, n);
                throw;
            }
            if (begin_ != nullptr) {
                destroy_range(begin_, end_);
                alloc_.deallocate(begin_, capacity());
            }
            begin_ = new_begin;
            end_   = begin_ + n;
            cap_   = end_;
        }
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::swap(vector& other) noexcept
    {
        My::swap(begin_, other.begin_);
        My::swap(end_,   other.end_);
        My::swap(cap_,   other.cap_);
        My::swap(alloc_, other.alloc_);
    }

    // ===================================================================
    // Iterator accessors
    // ===================================================================

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::begin() noexcept
    {
        return begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_iterator
    vector<T, Alloc>::begin() const noexcept
    {
        return begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_iterator
    vector<T, Alloc>::cbegin() const noexcept
    {
        return begin_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::iterator
    vector<T, Alloc>::end() noexcept
    {
        return end_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_iterator
    vector<T, Alloc>::end() const noexcept
    {
        return end_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_iterator
    vector<T, Alloc>::cend() const noexcept
    {
        return end_;
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reverse_iterator
    vector<T, Alloc>::rbegin() noexcept
    {
        return reverse_iterator(end_);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reverse_iterator
    vector<T, Alloc>::rbegin() const noexcept
    {
        return const_reverse_iterator(end_);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::reverse_iterator
    vector<T, Alloc>::rend() noexcept
    {
        return reverse_iterator(begin_);
    }

    template <typename T, typename Alloc>
    typename vector<T, Alloc>::const_reverse_iterator
    vector<T, Alloc>::rend() const noexcept
    {
        return const_reverse_iterator(begin_);
    }

    // ===================================================================
    // Private helpers
    // ===================================================================

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::destroy_range(pointer first, pointer last) noexcept
    {
        for (pointer p = first; p != last; ++p) {
            p->~T();
        }
    }

    template <typename T, typename Alloc>
    void
    vector<T, Alloc>::reallocate(size_type new_cap)
    {
        pointer new_begin = alloc_.allocate(new_cap);
        pointer p = new_begin;
        try {
            for (pointer src = begin_; src != end_; ++src, ++p) {
                ::new (static_cast<void*>(p)) T(My::move(*src));
            }
        } catch (...) {
            while (p != new_begin) {
                --p;
                p->~T();
            }
            alloc_.deallocate(new_begin, new_cap);
            throw;
        }

        // Destroy old elements and release old storage.
        destroy_range(begin_, end_);
        alloc_.deallocate(begin_, capacity());

        begin_ = new_begin;
        end_   = p;
        cap_   = begin_ + new_cap;
    }

}

#endif
