#ifndef _MY_ITERATOR_CPP_
#define _MY_ITERATOR_CPP_

#include "my_algorithm.h"
#include "my_iterator.h"

namespace My {

    // ===================================================================
    // reverse_iterator — constructors
    // ===================================================================

    template <typename Iterator>
    reverse_iterator<Iterator>::reverse_iterator()
        : current()
    { }

    template <typename Iterator>
    reverse_iterator<Iterator>::reverse_iterator(Iterator it)
        : current(it)
    { }

    template <typename Iterator>
    template <typename U>
    reverse_iterator<Iterator>::reverse_iterator(const reverse_iterator<U>& other)
        : current(other.base())
    { }

    // ===================================================================
    // reverse_iterator — base
    // ===================================================================

    template <typename Iterator>
    Iterator reverse_iterator<Iterator>::base() const
    {
        return current;
    }

    // ===================================================================
    // reverse_iterator — dereference
    // ===================================================================

    template <typename Iterator>
    typename reverse_iterator<Iterator>::reference
    reverse_iterator<Iterator>::operator*() const
    {
        Iterator tmp = current;
        return *--tmp;
    }

    template <typename Iterator>
    typename reverse_iterator<Iterator>::pointer
    reverse_iterator<Iterator>::operator->() const
    {
        return &(operator*());
    }

    // ===================================================================
    // reverse_iterator — increment / decrement
    // ===================================================================

    template <typename Iterator>
    reverse_iterator<Iterator>&
    reverse_iterator<Iterator>::operator++()
    {
        --current;
        return *this;
    }

    template <typename Iterator>
    reverse_iterator<Iterator>
    reverse_iterator<Iterator>::operator++(int)
    {
        reverse_iterator tmp = *this;
        --current;
        return tmp;
    }

    template <typename Iterator>
    reverse_iterator<Iterator>&
    reverse_iterator<Iterator>::operator--()
    {
        ++current;
        return *this;
    }

    template <typename Iterator>
    reverse_iterator<Iterator>
    reverse_iterator<Iterator>::operator--(int)
    {
        reverse_iterator tmp = *this;
        ++current;
        return tmp;
    }

    // ===================================================================
    // reverse_iterator — random-access arithmetic
    // ===================================================================

    template <typename Iterator>
    reverse_iterator<Iterator>
    reverse_iterator<Iterator>::operator+(difference_type n) const
    {
        return reverse_iterator(current - n);
    }

    template <typename Iterator>
    reverse_iterator<Iterator>&
    reverse_iterator<Iterator>::operator+=(difference_type n)
    {
        current -= n;
        return *this;
    }

    template <typename Iterator>
    reverse_iterator<Iterator>
    reverse_iterator<Iterator>::operator-(difference_type n) const
    {
        return reverse_iterator(current + n);
    }

    template <typename Iterator>
    reverse_iterator<Iterator>&
    reverse_iterator<Iterator>::operator-=(difference_type n)
    {
        current += n;
        return *this;
    }

    // ===================================================================
    // reverse_iterator — subscript
    // ===================================================================

    template <typename Iterator>
    typename reverse_iterator<Iterator>::reference
    reverse_iterator<Iterator>::operator[](difference_type n) const
    {
        return *(*this + n);
    }

    // ===================================================================
    // reverse_iterator — non-member comparison
    // ===================================================================

    template <typename Iterator>
    bool operator==(const reverse_iterator<Iterator>& lhs,
                    const reverse_iterator<Iterator>& rhs)
    {
        return lhs.base() == rhs.base();
    }

    template <typename Iterator>
    bool operator!=(const reverse_iterator<Iterator>& lhs,
                    const reverse_iterator<Iterator>& rhs)
    {
        return lhs.base() != rhs.base();
    }

    // ===================================================================
    // back_insert_iterator
    // ===================================================================

    template <typename Container>
    back_insert_iterator<Container>::back_insert_iterator(Container& c)
        : container(&c)
    { }

    template <typename Container>
    back_insert_iterator<Container>&
    back_insert_iterator<Container>::operator*()
    {
        return *this;
    }

    template <typename Container>
    back_insert_iterator<Container>&
    back_insert_iterator<Container>::operator++()
    {
        return *this;
    }

    template <typename Container>
    back_insert_iterator<Container>
    back_insert_iterator<Container>::operator++(int)
    {
        return *this;
    }

    template <typename Container>
    back_insert_iterator<Container>&
    back_insert_iterator<Container>::operator=(const typename Container::value_type& value)
    {
        container->push_back(value);
        return *this;
    }

    template <typename Container>
    back_insert_iterator<Container>&
    back_insert_iterator<Container>::operator=(typename Container::value_type&& value)
    {
        container->push_back(My::move(value));
        return *this;
    }

    template <typename Container>
    back_insert_iterator<Container> back_inserter(Container& c)
    {
        return back_insert_iterator<Container>(c);
    }

    // ===================================================================
    // insert_iterator
    // ===================================================================

    template <typename Container>
    insert_iterator<Container>::insert_iterator(Container& c,
                                                 typename Container::iterator iter)
        : container(&c)
        , iter(iter)
    { }

    template <typename Container>
    insert_iterator<Container>&
    insert_iterator<Container>::operator*()
    {
        return *this;
    }

    template <typename Container>
    insert_iterator<Container>&
    insert_iterator<Container>::operator++()
    {
        return *this;
    }

    template <typename Container>
    insert_iterator<Container>
    insert_iterator<Container>::operator++(int)
    {
        return *this;
    }

    template <typename Container>
    insert_iterator<Container>&
    insert_iterator<Container>::operator=(const typename Container::value_type& value)
    {
        iter = container->insert(iter, value);
        ++iter;
        return *this;
    }

    template <typename Container>
    insert_iterator<Container>&
    insert_iterator<Container>::operator=(typename Container::value_type&& value)
    {
        iter = container->insert(iter, My::move(value));
        ++iter;
        return *this;
    }

    template <typename Container>
    insert_iterator<Container> inserter(Container& c, typename Container::iterator iter)
    {
        return insert_iterator<Container>(c, iter);
    }

}

#endif
