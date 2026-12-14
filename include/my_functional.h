#ifndef _MY_FUNCTIONAL_H
#define _MY_FUNCTIONAL_H

#include "my_type_traits.h"

namespace My {

    // ===================================================================
    // Arithmetic function objects
    // ===================================================================

    template <typename T = void>
    struct plus {
        T operator()(const T& lhs, const T& rhs) const { return lhs + rhs; }
    };

    template <typename T = void>
    struct minus {
        T operator()(const T& lhs, const T& rhs) const { return lhs - rhs; }
    };

    template <typename T = void>
    struct multiplies {
        T operator()(const T& lhs, const T& rhs) const { return lhs * rhs; }
    };

    // ===================================================================
    // Comparison function objects
    // ===================================================================

    template <typename T = void>
    struct less {
        bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
    };

    template <typename T = void>
    struct equal_to {
        bool operator()(const T& lhs, const T& rhs) const { return lhs == rhs; }
    };

    template <typename T = void>
    struct not_equal_to {
        bool operator()(const T& lhs, const T& rhs) const { return lhs != rhs; }
    };

    template <typename T = void>
    struct greater {
        bool operator()(const T& lhs, const T& rhs) const { return lhs > rhs; }
    };

    // ===================================================================
    // binder1st — binds the first argument of a binary function
    // ===================================================================

    template <typename BinaryFunc, typename T>
    class binder1st {
    public:
        binder1st(BinaryFunc f, T value) : func_(f), bound_(value) { }

        template <typename Arg>
        auto operator()(Arg&& arg) const // -> decltype(this->func_(this->bound_, My::forward<Arg>(arg)))
        {
            return this->func_(this->bound_, My::forward<Arg>(arg));
        }

    private:
        BinaryFunc func_;
        T bound_;
    };

    template <typename BinaryFunc, typename T>
    binder1st<BinaryFunc, T> bind1st(BinaryFunc f, T value)
    {
        return binder1st<BinaryFunc, T>(f, value);
    }

    // ===================================================================
    // unary_negate — negates a unary predicate
    // ===================================================================

    template <typename Predicate>
    class unary_negate {
    public:
        explicit unary_negate(Predicate pred) : pred_(pred) { }

        template <typename Arg>
        bool operator()(Arg&& arg) const
        {
            return !pred_(My::forward<Arg>(arg));
        }

    private:
        Predicate pred_;
    };

    template <typename Predicate>
    unary_negate<Predicate> not1(Predicate pred)
    {
        return unary_negate<Predicate>(pred);
    }

    // ===================================================================
    // binary_negate — negates a binary predicate
    // ===================================================================

    template <typename Predicate>
    class binary_negate {
    public:
        explicit binary_negate(Predicate pred) : pred_(pred) { }

        template <typename Arg1, typename Arg2>
        bool operator()(Arg1&& arg1, Arg2&& arg2) const
        {
            return !pred_(My::forward<Arg1>(arg1), My::forward<Arg2>(arg2));
        }

    private:
        Predicate pred_;
    };

    template <typename Predicate>
    binary_negate<Predicate> not2(Predicate pred)
    {
        return binary_negate<Predicate>(pred);
    }

    // ===================================================================
    // bind — simplified: binds a single argument
    //   bind(f, val) is equivalent to bind1st(f, val)
    // ===================================================================

    template <typename BinaryFunc, typename T>
    binder1st<BinaryFunc, T> bind(BinaryFunc f, T value)
    {
        return binder1st<BinaryFunc, T>(f, value);
    }

}

#endif
