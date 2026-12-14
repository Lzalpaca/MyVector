#ifndef _MY_TYPE_TRAITS_H
#define _MY_TYPE_TRAITS_H

namespace My {

    // ===================================================================
    // integral_constant — base class for all type traits
    // ===================================================================

    template <typename T, T v>
    struct integral_constant {
        static constexpr T value = v;
        using value_type = T;
        using type       = integral_constant<T, v>;

        constexpr operator value_type() const noexcept { return value; }
        constexpr value_type operator()() const noexcept { return value; }
    };

    using true_type  = integral_constant<bool, true>;
    using false_type = integral_constant<bool, false>;

    // ===================================================================
    // is_same
    // ===================================================================

    template <typename T, typename U>
    struct is_same : false_type {};

    template <typename T>
    struct is_same<T, T> : true_type {};

    template <typename T, typename U>
    inline constexpr bool is_same_v = is_same<T, U>::value;

    // ===================================================================
    // remove_const
    // ===================================================================

    template <typename T>
    struct remove_const { using type = T; };

    template <typename T>
    struct remove_const<const T> { using type = T; };

    template <typename T>
    using remove_const_t = typename remove_const<T>::type;

    // ===================================================================
    // remove_reference
    // ===================================================================

    template <typename T>
    struct remove_reference { using type = T; };

    template <typename T>
    struct remove_reference<T&> { using type = T; };

    template <typename T>
    struct remove_reference<T&&> { using type = T; };

    template <typename T>
    using remove_reference_t = typename remove_reference<T>::type;

    // ===================================================================
    // conditional
    // ===================================================================

    template <bool B, typename T, typename F>
    struct conditional { using type = T; };

    template <typename T, typename F>
    struct conditional<false, T, F> { using type = F; };

    template <bool B, typename T, typename F>
    using conditional_t = typename conditional<B, T, F>::type;

    // ===================================================================
    // enable_if
    // ===================================================================

    template <bool B, typename T = void>
    struct enable_if {};

    template <typename T>
    struct enable_if<true, T> { using type = T; };

    template <bool B, typename T = void>
    using enable_if_t = typename enable_if<B, T>::type;

    // ===================================================================
    // move — forwards an lvalue as an xvalue
    // ===================================================================

    template <typename T>
    remove_reference_t<T>&& move(T&& arg) noexcept
    {
        return static_cast<remove_reference_t<T>&&>(arg);
    }

    // ===================================================================
    // forward — perfect-forwarding
    // ===================================================================

    template <typename T>
    T&& forward(remove_reference_t<T>& arg) noexcept
    {
        return static_cast<T&&>(arg);
    }

    template <typename T>
    T&& forward(remove_reference_t<T>&& arg) noexcept
    {
        return static_cast<T&&>(arg);
    }

    // ===================================================================
    // is_integral — checks whether T is an integral type
    // ===================================================================

    template <typename T>
    struct is_integral : false_type {};

    template <> struct is_integral<bool>               : true_type {};
    template <> struct is_integral<char>               : true_type {};
    template <> struct is_integral<signed char>        : true_type {};
    template <> struct is_integral<unsigned char>      : true_type {};
    template <> struct is_integral<wchar_t>            : true_type {};
    template <> struct is_integral<char16_t>           : true_type {};
    template <> struct is_integral<char32_t>           : true_type {};
    template <> struct is_integral<short>              : true_type {};
    template <> struct is_integral<unsigned short>     : true_type {};
    template <> struct is_integral<int>                : true_type {};
    template <> struct is_integral<unsigned int>       : true_type {};
    template <> struct is_integral<long>               : true_type {};
    template <> struct is_integral<unsigned long>      : true_type {};
    template <> struct is_integral<long long>          : true_type {};
    template <> struct is_integral<unsigned long long> : true_type {};

    template <typename T>
    inline constexpr bool is_integral_v = is_integral<T>::value;

    // ===================================================================
    // is_floating_point
    // ===================================================================

    template <typename T>
    struct is_floating_point : false_type {};

    template <> struct is_floating_point<float>       : true_type {};
    template <> struct is_floating_point<double>      : true_type {};
    template <> struct is_floating_point<long double> : true_type {};

    template <typename T>
    inline constexpr bool is_floating_point_v = is_floating_point<T>::value;

    // ===================================================================
    // is_arithmetic = is_integral || is_floating_point
    // ===================================================================

    template <typename T>
    struct is_arithmetic : integral_constant<bool, is_integral_v<T> || is_floating_point_v<T>> {};

    template <typename T>
    inline constexpr bool is_arithmetic_v = is_arithmetic<T>::value;

    // ===================================================================
    // add_lvalue_reference
    // ===================================================================

    template <typename T>
    struct add_lvalue_reference { using type = T&; };

    template <typename T>
    using add_lvalue_reference_t = typename add_lvalue_reference<T>::type;

    // ===================================================================
    // decay — strip reference and cv-qualifiers (simplified)
    // ===================================================================

    template <typename T>
    struct decay {
    private:
        using U = remove_reference_t<T>;
    public:
        using type = conditional_t<is_arithmetic<U>::value, U, U>;
    };

    template <typename T>
    using decay_t = typename decay<T>::type;

}

#endif
