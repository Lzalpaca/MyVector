#ifndef _MY_ITERATOR_H
#define _MY_ITERATOR_H

#include <cstddef>

namespace My {

    // ===================================================================
    // Iterator category tags
    // ===================================================================

    struct input_iterator_tag {};
    struct output_iterator_tag {};
    struct forward_iterator_tag : input_iterator_tag {};
    struct bidirectional_iterator_tag : forward_iterator_tag {};
    struct random_access_iterator_tag : bidirectional_iterator_tag {};

    // ===================================================================
    // iterator_traits
    // ===================================================================

    template <typename Iterator>
    struct iterator_traits {
        using difference_type   = typename Iterator::difference_type;
        using value_type        = typename Iterator::value_type;
        using pointer           = typename Iterator::pointer;
        using reference         = typename Iterator::reference;
        using iterator_category = typename Iterator::iterator_category;
    };

    template <typename T>
    struct iterator_traits<T*> {
        using difference_type   = std::ptrdiff_t;
        using value_type        = T;
        using pointer           = T*;
        using reference         = T&;
        using iterator_category = random_access_iterator_tag;
    };

    template <typename T>
    struct iterator_traits<const T*> {
        using difference_type   = std::ptrdiff_t;
        using value_type        = T;
        using pointer           = const T*;
        using reference         = const T&;
        using iterator_category = random_access_iterator_tag;
    };

    // ===================================================================
    // reverse_iterator
    // ===================================================================

    template <typename Iterator>
    class reverse_iterator {
    public:
        using iterator_type     = Iterator;
        using value_type        = typename iterator_traits<Iterator>::value_type;
        using difference_type   = typename iterator_traits<Iterator>::difference_type;
        using pointer           = typename iterator_traits<Iterator>::pointer;
        using reference         = typename iterator_traits<Iterator>::reference;
        using iterator_category = typename iterator_traits<Iterator>::iterator_category;

        reverse_iterator();
        explicit reverse_iterator(Iterator it);
        template <typename U>
        reverse_iterator(const reverse_iterator<U>& other);

        Iterator base() const;

        reference operator*() const;
        pointer   operator->() const;

        reverse_iterator& operator++();
        reverse_iterator  operator++(int);
        reverse_iterator& operator--();
        reverse_iterator  operator--(int);

        reverse_iterator  operator+(difference_type n) const;
        reverse_iterator& operator+=(difference_type n);
        reverse_iterator  operator-(difference_type n) const;
        reverse_iterator& operator-=(difference_type n);

        reference operator[](difference_type n) const;

    private:
        Iterator current;
    };

    // ---- non-member comparison operators ----

    template <typename Iterator>
    bool operator==(const reverse_iterator<Iterator>& lhs,
                    const reverse_iterator<Iterator>& rhs);

    template <typename Iterator>
    bool operator!=(const reverse_iterator<Iterator>& lhs,
                    const reverse_iterator<Iterator>& rhs);

    // ===================================================================
    // back_insert_iterator — output iterator adapter
    // ===================================================================

    template <typename Container>
    class back_insert_iterator {
    public:
        using iterator_category = output_iterator_tag;
        using value_type        = void;
        using difference_type   = std::ptrdiff_t;
        using pointer           = void;
        using reference         = void;
        using container_type    = Container;

        explicit back_insert_iterator(Container& c);

        back_insert_iterator& operator*();
        back_insert_iterator& operator++();
        back_insert_iterator  operator++(int);

        back_insert_iterator& operator=(const typename Container::value_type& value);
        back_insert_iterator& operator=(typename Container::value_type&& value);

    private:
        Container* container;
    };

    template <typename Container>
    back_insert_iterator<Container> back_inserter(Container& c);

    // ===================================================================
    // insert_iterator — output iterator adapter
    // ===================================================================

    template <typename Container>
    class insert_iterator {
    public:
        using iterator_category = output_iterator_tag;
        using value_type        = void;
        using difference_type   = std::ptrdiff_t;
        using pointer           = void;
        using reference         = void;
        using container_type    = Container;

        insert_iterator(Container& c, typename Container::iterator iter);

        insert_iterator& operator*();
        insert_iterator& operator++();
        insert_iterator  operator++(int);

        insert_iterator& operator=(const typename Container::value_type& value);
        insert_iterator& operator=(typename Container::value_type&& value);

    private:
        Container* container;
        typename Container::iterator iter;
    };

    template <typename Container>
    insert_iterator<Container> inserter(Container& c, typename Container::iterator iter);

}

#include "my_iterator.cpp"
#endif
