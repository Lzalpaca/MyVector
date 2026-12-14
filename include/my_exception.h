#ifndef _MY_EXCEPTION_H
#define _MY_EXCEPTION_H

#include <exception>

namespace My {

    // ===================================================================
    // exception — base class for all My exceptions
    // ===================================================================

    class exception : public std::exception {
    public:
        exception() noexcept = default;
        explicit exception(const char* msg) : msg_(msg) {}
        exception(const exception& other) : msg_(other.msg_) {}
        exception(exception&& other) noexcept : msg_(other.msg_) { other.msg_ = nullptr; }
        ~exception() override = default;

        exception& operator=(const exception& other)
        {
            if (this != &other) msg_ = other.msg_;
            return *this;
        }

        exception& operator=(exception&& other) noexcept
        {
            if (this != &other) {
                msg_ = other.msg_;
                other.msg_ = nullptr;
            }
            return *this;
        }

        const char* what() const noexcept override
        {
            return msg_ ? msg_ : "My::exception";
        }

    private:
        const char* msg_ = nullptr;
    };

    // ===================================================================
    // logic_error — errors in program logic (preventable)
    // ===================================================================

    class logic_error : public exception {
        using exception::exception;
    };

    // ===================================================================
    // runtime_error — errors detectable only at runtime
    // ===================================================================

    class runtime_error : public exception {
        using exception::exception;
    };

    // ===================================================================
    // Concrete exception subclasses
    // ===================================================================

    class out_of_range : public logic_error {
        using logic_error::logic_error;
    };

    class length_error : public logic_error {
        using logic_error::logic_error;
    };

    class bad_alloc : public runtime_error {
        using runtime_error::runtime_error;
    };

    class bad_array_new_length : public bad_alloc {
        using bad_alloc::bad_alloc;
    };

    class overflow_error : public runtime_error {
        using runtime_error::runtime_error;
    };

    class underflow_error : public runtime_error {
        using runtime_error::runtime_error;
    };

}

#endif
