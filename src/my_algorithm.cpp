#ifndef _MY_ALGORITHM_CPP_
#define _MY_ALGORITHM_CPP_

#include "my_algorithm.h"
#include "my_iterator.h"
#include "type.h"

namespace My {

    // ===================================================================
    // distance
    // ===================================================================

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    distance(InputIt first, InputIt last)
    {
        typename iterator_traits<InputIt>::difference_type d = 0;
        for (; first != last; ++first) {
            ++d;
        }
        return d;
    }

    // ===================================================================
    // foreach
    // ===================================================================

    template <typename InputIt, typename UnaryFunc>
    UnaryFunc foreach(InputIt first, InputIt last, UnaryFunc f)
    {
        for (; first != last; ++first) {
            f(*first);
        }
        return f;
    }

    // ===================================================================
    // find
    // ===================================================================

    template <typename InputIt, typename T>
    InputIt find(InputIt first, InputIt last, const T& value)
    {
        for (; first != last; ++first) {
            if (*first == value) {
                return first;
            }
        }
        return last;
    }

    // ===================================================================
    // count
    // ===================================================================

    template <typename InputIt, typename T>
    typename iterator_traits<InputIt>::difference_type
    count(InputIt first, InputIt last, const T& value)
    {
        typename iterator_traits<InputIt>::difference_type c = 0;
        for (; first != last; ++first) {
            if (*first == value) ++c;
        }
        return c;
    }

    // ===================================================================
    // all_of
    // ===================================================================

    template <typename InputIt, typename BoolFunc>
    bool all_of(InputIt first, InputIt last, BoolFunc f)
    {
        for (; first != last; ++first) {
            if (!f(*first)) return false;
        }
        return true;
    }

    // ===================================================================
    // any_of
    // ===================================================================

    template <typename InputIt, typename BoolFunc>
    bool any_of(InputIt first, InputIt last, BoolFunc f)
    {
        for (; first != last; ++first) {
            if (f(*first)) return true;
        }
        return false;
    }

    // ===================================================================
    // none_of
    // ===================================================================

    template <typename InputIt, typename BoolFunc>
    bool none_of(InputIt first, InputIt last, BoolFunc f)
    {
        for (; first != last; ++first) {
            if (f(*first)) return false;
        }
        return true;
    }

    // ===================================================================
    // equal (3-iterator version)
    // ===================================================================

    template <typename InputIt>
    bool equal(InputIt first1, InputIt last1, InputIt first2)
    {
        for (; first1 != last1; ++first1, ++first2) {
            if (*first1 != *first2) return false;
        }
        return true;
    }

    // ===================================================================
    // equal (4-iterator version)
    // ===================================================================

    template <typename InputIt>
    bool equal(InputIt first1, InputIt last1, InputIt first2, InputIt last2)
    {
        for (; first1 != last1 && first2 != last2; ++first1, ++first2) {
            if (*first1 != *first2) return false;
        }
        return first1 == last1 && first2 == last2;
    }

    // ===================================================================
    // mismatch (3-iterator version)
    // ===================================================================

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    mismatch(InputIt first1, InputIt last1, InputIt first2)
    {
        typename iterator_traits<InputIt>::difference_type idx = 0;
        for (; first1 != last1; ++first1, ++first2, ++idx) {
            if (*first1 != *first2) return idx;
        }
        return idx;
    }

    // ===================================================================
    // mismatch (4-iterator version)
    // ===================================================================

    template <typename InputIt>
    typename iterator_traits<InputIt>::difference_type
    mismatch(InputIt first1, InputIt last1, InputIt first2, InputIt last2)
    {
        typename iterator_traits<InputIt>::difference_type idx = 0;
        for (; first1 != last1 && first2 != last2; ++first1, ++first2, ++idx) {
            if (*first1 != *first2) return idx;
        }
        return idx;
    }

    // ===================================================================
    // copy
    // ===================================================================

    template <typename InputIt, typename OutputIt>
    OutputIt copy(InputIt first, InputIt last, OutputIt d_first)
    {
        for (; first != last; ++first, ++d_first) {
            *d_first = *first;
        }
        return d_first;
    }

    // ===================================================================
    // move
    // ===================================================================

    template <typename InputIt, typename OutputIt>
    OutputIt move(InputIt first, InputIt last, OutputIt d_first)
    {
        for (; first != last; ++first, ++d_first) {
            *d_first = My::move(*first);
        }
        return d_first;
    }

    // ===================================================================
    // swap
    // ===================================================================

    template <typename T>
    void swap(T& a, T& b)
    {
        T tmp = My::move(a);
        a = My::move(b);
        b = My::move(tmp);
    }

    // ===================================================================
    // remove
    // ===================================================================

    template <typename ForwardIt, typename T>
    ForwardIt remove(ForwardIt first, ForwardIt last, const T& value)
    {
        ForwardIt result = first;
        for (; first != last; ++first) {
            if (*first != value) {
                *result = My::move(*first);
                ++result;
            }
        }
        return result;
    }

    // ===================================================================
    // reverse
    // ===================================================================

    template <typename BidirectionalIt>
    void reverse(BidirectionalIt first, BidirectionalIt last)
    {
        while (first != last && first != --last) {
            My::swap(*first, *last);
            ++first;
        }
    }

    // ===================================================================
    // unique
    // ===================================================================

    template <typename ForwardIt>
    ForwardIt unique(ForwardIt first, ForwardIt last)
    {
        if (first == last) return last;
        ForwardIt result = first;
        ++first;
        for (; first != last; ++first) {
            if (*result != *first) {
                ++result;
                *result = My::move(*first);
            }
        }
        return ++result;
    }

    // ===================================================================
    // replace
    // ===================================================================

    template <typename InputIt, typename T>
    void replace(InputIt first, InputIt last,
                 const T& old_value, const T& new_value)
    {
        for (; first != last; ++first) {
            if (*first == old_value) *first = new_value;
        }
    }

    // ===================================================================
    // replace_if
    // ===================================================================

    template <typename InputIt, typename BoolFunc, typename T>
    void replace_if(InputIt first, InputIt last, BoolFunc f, const T& new_value)
    {
        for (; first != last; ++first) {
            if (f(*first)) *first = new_value;
        }
    }

    // ===================================================================
    // sort — quicksort
    // ===================================================================

    namespace detail {

        template <typename RandomIt>
        RandomIt partition(RandomIt first, RandomIt last)
        {
            RandomIt pivot = last - 1;
            RandomIt i     = first;
            for (RandomIt j = first; j != pivot; ++j) {
                if (*j < *pivot) {
                    My::swap(*i, *j);
                    ++i;
                }
            }
            My::swap(*i, *pivot);
            return i;
        }

        template <typename RandomIt>
        void quicksort(RandomIt first, RandomIt last)
        {
            if (first < last) {
                auto diff = last - first;
                if (diff <= 1) {
                    return;
                }
                RandomIt pivot = partition(first, last);
                quicksort(first, pivot);
                quicksort(pivot + 1, last);
            }
        }

    } // namespace detail

    template <typename RandomIt>
    void sort(RandomIt first, RandomIt last)
    {
        detail::quicksort(first, last);
    }

    // ===================================================================
    // stable_sort — mergesort
    // ===================================================================

    namespace detail {

        template <typename RandomIt>
        void mergesort(RandomIt first, RandomIt last)
        {
            auto diff = last - first;
            if (diff <= 1) return;

            RandomIt mid = first + diff / 2;
            mergesort(first, mid);
            mergesort(mid, last);

            // In-place merge using rotation-like approach for simplicity:
            // for each element in the right half, insert into the left half
            for (RandomIt r = mid; r != last; ++r) {
                auto val = My::move(*r);
                RandomIt pos = r;
                while (pos != first && val < *(pos - 1)) {
                    *pos = My::move(*(pos - 1));
                    --pos;
                }
                *pos = My::move(val);
            }
        }

    } // namespace detail

    template <typename RandomIt>
    void stable_sort(RandomIt first, RandomIt last)
    {
        detail::mergesort(first, last);
    }

    // ===================================================================
    // binary_search
    // ===================================================================

    template <typename ForwardIt, typename T>
    bool binary_search(ForwardIt first, ForwardIt last, const T& value)
    {
        ForwardIt it = lower_bound(first, last, value);
        return it != last && !(value < *it);
    }

    // ===================================================================
    // lower_bound
    // ===================================================================

    template <typename ForwardIt, typename T>
    ForwardIt lower_bound(ForwardIt first, ForwardIt last, const T& value)
    {
        auto len = distance(first, last);
        while (len > 0) {
            auto half = len / 2;
            ForwardIt mid = first;
            for (decltype(half) i = 0; i < half; ++i) ++mid;
            if (*mid < value) {
                first = ++mid;
                len -= half + 1;
            } else {
                len = half;
            }
        }
        return first;
    }

    // ===================================================================
    // upper_bound
    // ===================================================================

    template <typename ForwardIt, typename T>
    ForwardIt upper_bound(ForwardIt first, ForwardIt last, const T& value)
    {
        auto len = distance(first, last);
        while (len > 0) {
            auto half = len / 2;
            ForwardIt mid = first;
            for (decltype(half) i = 0; i < half; ++i) ++mid;
            if (value < *mid) {
                len = half;
            } else {
                first = ++mid;
                len -= half + 1;
            }
        }
        return first;
    }

    // ===================================================================
    // merge
    // ===================================================================

    template <typename InputIt1, typename InputIt2, typename OutputIt>
    OutputIt merge(InputIt1 first1, InputIt1 last1,
                   InputIt2 first2, InputIt2 last2,
                   OutputIt d_first)
    {
        for (; first1 != last1; ++d_first) {
            if (first2 == last2) {
                return My::copy(first1, last1, d_first);
            }
            if (*first2 < *first1) {
                *d_first = *first2;
                ++first2;
            } else {
                *d_first = *first1;
                ++first1;
            }
        }
        return My::copy(first2, last2, d_first);
    }

    // ===================================================================
    // accumulate
    // ===================================================================

    template <typename InputIt, typename T>
    T accumulate(InputIt first, InputIt last, T init)
    {
        for (; first != last; ++first) {
            init = My::move(init) + *first;
        }
        return init;
    }

    // ===================================================================
    // inner_product
    // ===================================================================

    template <typename InputIt1, typename InputIt2, typename T>
    T inner_product(InputIt1 first1, InputIt1 last1,
                    InputIt2 first2, T init)
    {
        for (; first1 != last1; ++first1, ++first2) {
            init = My::move(init) + (*first1) * (*first2);
        }
        return init;
    }

    // ===================================================================
    // adjacent_difference
    // ===================================================================

    template <typename InputIt, typename OutputIt>
    OutputIt adjacent_difference(InputIt first, InputIt last,
                                 OutputIt d_first)
    {
        if (first == last) return d_first;

        auto prev = *first;
        *d_first = prev;
        ++d_first;
        ++first;

        for (; first != last; ++first, ++d_first) {
            auto cur = *first;
            *d_first = cur - My::move(prev);
            prev = cur;
        }
        return d_first;
    }

    // ===================================================================
    // partial_sum
    // ===================================================================

    template <typename InputIt, typename OutputIt>
    OutputIt partial_sum(InputIt first, InputIt last, OutputIt d_first)
    {
        if (first == last) return d_first;

        auto sum = *first;
        *d_first = sum;
        ++d_first;
        ++first;

        for (; first != last; ++first, ++d_first) {
            sum = sum + *first;
            *d_first = sum;
        }
        return d_first;
    }

    // ===================================================================
    // max_element
    // ===================================================================

    template <typename ForwardIt>
    ForwardIt max_element(ForwardIt first, ForwardIt last)
    {
        if (first == last) {
            return last;
        }
        ForwardIt largest = first;
        ++first;
        for (; first != last; ++first) {
            if (*largest < *first) {
                largest = first;
            }
        }
        return largest;
    }

    // ===================================================================
    // min_element
    // ===================================================================

    template <typename ForwardIt>
    ForwardIt min_element(ForwardIt first, ForwardIt last)
    {
        if (first == last) {
            return last;
        }
        ForwardIt smallest = first;
        ++first;
        for (; first != last; ++first) {
            if (*first < *smallest) {
                smallest = first;
            }
        }
        return smallest;
    }

}

#endif
