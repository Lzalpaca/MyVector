#ifndef _MY_ALGORITHM_H
#define _MY_ALGORITHM_H

#include "my_type_traits.h"
#include "my_iterator.h"
#include "type.h"

namespace My {

    // ===================================================================
    // Non-modifying sequence operations
    // ===================================================================

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    distance(InputIt first, InputIt last);

    template <typename InputIt, typename UnaryFunc>
    UnaryFunc foreach(InputIt first, InputIt last, UnaryFunc f);

    template <typename InputIt, typename T>
    InputIt find(InputIt first, InputIt last, const T& value);

    template <typename InputIt, typename T>
    typename iterator_traits<InputIt>::difference_type
    count(InputIt first, InputIt last, const T& value);

    template <typename InputIt, typename BoolFunc>
    bool all_of(InputIt first, InputIt last, BoolFunc f);

    template <typename InputIt, typename BoolFunc>
    bool any_of(InputIt first, InputIt last, BoolFunc f);

    template <typename InputIt, typename BoolFunc>
    bool none_of(InputIt first, InputIt last, BoolFunc f);

    template <typename InputIt>
    bool equal(InputIt first1, InputIt last1, InputIt first2);

    template <typename InputIt>
    bool equal(InputIt first1, InputIt last1, InputIt first2, InputIt last2);

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    mismatch(InputIt first1, InputIt last1, InputIt first2);

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    mismatch(InputIt first1, InputIt last1, InputIt first2, InputIt last2);

    // ===================================================================
    // Modifying sequence operations
    // ===================================================================

    template <typename InputIt, typename OutputIt>
    OutputIt copy(InputIt first, InputIt last, OutputIt d_first);

    template <typename InputIt, typename OutputIt>
    OutputIt move(InputIt first, InputIt last, OutputIt d_first);

    template <typename T>
    void swap(T& a, T& b);

    template <typename ForwardIt, typename T>
    ForwardIt remove(ForwardIt first, ForwardIt last, const T& value);

    template <typename BidirectionalIt>
    void reverse(BidirectionalIt first, BidirectionalIt last);

    template <typename ForwardIt>
    ForwardIt unique(ForwardIt first, ForwardIt last);

    template <typename InputIt, typename T>
    void replace(InputIt first, InputIt last, const T& old_value, const T& new_value);

    template <typename InputIt, typename BoolFunc, typename T>
    void replace_if(InputIt first, InputIt last, BoolFunc f, const T& new_value);

    // ===================================================================
    // Sorting and searching
    // ===================================================================

    template <typename RandomIt>
    void sort(RandomIt first, RandomIt last);

    template <typename RandomIt>
    void stable_sort(RandomIt first, RandomIt last);

    template <typename ForwardIt, typename T>
    bool binary_search(ForwardIt first, ForwardIt last, const T& value);

    template <typename ForwardIt, typename T>
    ForwardIt lower_bound(ForwardIt first, ForwardIt last, const T& value);

    template <typename ForwardIt, typename T>
    ForwardIt upper_bound(ForwardIt first, ForwardIt last, const T& value);

    template <typename InputIt1, typename InputIt2, typename OutputIt>
    OutputIt merge(InputIt1 first1, InputIt1 last1,
                   InputIt2 first2, InputIt2 last2,
                   OutputIt d_first);

    // ===================================================================
    // Numeric operations
    // ===================================================================

    template <typename InputIt, typename T>
    T accumulate(InputIt first, InputIt last, T init);

    template <typename InputIt1, typename InputIt2, typename T>
    T inner_product(InputIt1 first1, InputIt1 last1,
                    InputIt2 first2, T init);

    template <typename InputIt, typename OutputIt>
    OutputIt adjacent_difference(InputIt first, InputIt last,
                                 OutputIt d_first);

    template <typename InputIt, typename OutputIt>
    OutputIt partial_sum(InputIt first, InputIt last, OutputIt d_first);

    // ===================================================================
    // Min/max element
    // ===================================================================

    template <typename ForwardIt>
    ForwardIt max_element(ForwardIt first, ForwardIt last);

    template <typename ForwardIt>
    ForwardIt min_element(ForwardIt first, ForwardIt last);

}

#include "my_algorithm.cpp"
#endif
