#ifndef TASY_ERROR_HPP
#define TASY_ERROR_HPP

// reference: https://github.com/ChichoRD/cecs/blob/dev-x/cecs_core/cecs_core/cecs_error.c

#ifndef TASY_ERROR_PRINTS_STDERR
#define TASY_ERROR_PRINTS_STDERR_DEFAULT true
#define TASY_ERROR_PRINTS_STDERR TASY_ERROR_PRINTS_STDERR_DEFAULT

#endif

#include <cassert>
#include <cstdlib>
#include <string_view>

#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
#include <iostream>
#include <type_traits>
#endif

namespace tasy {

#ifndef TASY_COMPILER_NONE
#define TASY_COMPILER_NONE 0
#endif
#ifndef TASY_COMPILER_CLANG
#define TASY_COMPILER_CLANG 1
#endif
#ifndef TASY_COMPILER_GCC
#define TASY_COMPILER_GCC 2
#endif
#ifndef TASY_COMPILER_MSVC
#define TASY_COMPILER_MSVC 3
#endif


#ifdef __clang__
#define TASY_COMPILER TASY_COMPILER_CLANG

#elif defined(__GNUC__) || defined(__GNUG__)
#define TASY_COMPILER TASY_COMPILER_GCC

#elif defined(_MSC_VER)
#define TASY_COMPILER TASY_COMPILER_MSVC

#else
#define TASY_COMPILER TASY_COMPILER_NONE

#endif


#if TASY_COMPILER == TASY_COMPILER_NONE
#error "unsupported compiler"
#endif

#ifndef tasy_noreturn
#if defined(__cplusplus) && (__cplusplus  >= 201103L)
#define tasy_noreturn [[noreturn]]
#else
#define tasy_noreturn
#endif
#endif


#if !defined(tasy_likely) && !defined(tasy_unlikely)
#if defined(__cplusplus) && (__cplusplus >= 202002L)
#define tasy_likely [[likely]]
#define tasy_unlikely [[unlikely]]
#else
#define tasy_likely
#define tasy_unlikely
#endif
#endif


    inline constexpr void unreachable(void) {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#pragma message ( \
    "[tasy] warning: unreachable code POTENTIALLY reached in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching unreachable code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#else
        throw "[tasy] fatal error: unreachable code reached in a constant evaluated context";
#endif
        } else {
#if TASY_COMPILER == TASY_COMPILER_CLANG
            __builtin_unreachable();
#elif TASY_COMPILER == TASY_COMPILER_GCC
            __builtin_unreachable();
#elif TASY_COMPILER == TASY_COMPILER_MSVC
            __assume(0);
#endif
        }
    }

    inline constexpr void debugbreak_unreachable(const std::string_view message) {
#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
        if (!std::is_constant_evaluated()) {
            std::cerr << "\x1B[31m""[tasy] error:""\x1B[0m" " " << message << '\n';
        }
#endif
        (void)message;
        assert(false && "[tasy] error: unreachable code reached");
        unreachable();
    }


    inline constexpr bool expect(const bool condition) {
#if TASY_COMPILER == TASY_COMPILER_CLANG
        return __builtin_expect((condition), 1);
#elif TASY_COMPILER == TASY_COMPILER_GCC
        return __builtin_expect((condition), 1);
#elif TASY_COMPILER == TASY_COMPILER_MSVC
        return condition;
#endif
    }
    inline constexpr bool expect_not(const bool condition) {
#if TASY_COMPILER == TASY_COMPILER_CLANG
        return __builtin_expect((condition), 0);
#elif TASY_COMPILER == TASY_COMPILER_GCC
        return __builtin_expect((condition), 0);
#elif TASY_COMPILER == TASY_COMPILER_MSVC
        return condition;
#endif
    }

    inline constexpr bool expect_never(const bool condition) {
        if (condition) {
            unreachable();
        }
        return false;
    }
    inline constexpr bool expect_always(const bool condition) {
        if (!condition) {
            unreachable();
        }
        return true;
    }


    tasy_noreturn inline constexpr void exit_success(void) {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#pragma message ( \
    "[tasy] warning: exit_success POTENTIALLY called in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching an exit_success call code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#else
            throw "[tasy] fatal error: exit_success called in a constant evaluated context";
#endif
        } else {
            std::exit(EXIT_SUCCESS);
        }
    }
    tasy_noreturn inline constexpr void exit_failure(void) {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#pragma message ( \
    "[tasy] warning: exit_failure POTENTIALLY called in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching an exit_failure call code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#else
        throw "[tasy] fatal error: exit_failure called in a constant evaluated context";
#endif
        } else {
            std::exit(EXIT_FAILURE);
        }
    }
    tasy_noreturn inline constexpr void debugbreak_fail(void) {
        if (!std::is_constant_evaluated()) {
            assert(false && "[tasy] error: fail and exit called");
        }
        exit_failure();
    }

    tasy_noreturn inline constexpr void debugbreak_fail_message(const std::string_view message) {
#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
        if (!std::is_constant_evaluated()) {
            std::cerr << "\x1B[31m""[tasy] error:""\x1B[0m" " " << message << '\n';
        }
#endif
        (void)message;
        debugbreak_fail();
    }

    inline constexpr void debugbreak_fail_if(const bool condition) {
        if (expect_not(condition)) tasy_unlikely {
            debugbreak_fail();
        }
        expect_never(condition);
    }
    inline constexpr void debugbreak_fail_unless(const bool condition, const std::string_view message) {
        if (expect_not(!condition)) tasy_unlikely {
            debugbreak_fail_message(message);
        }
        expect_always(condition);
    }

    tasy_noreturn inline constexpr void unimplemented_fail(const std::string_view message) {
#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
        if (!std::is_constant_evaluated()) {
            std::cerr << "\x1B[33m""[tasy] unimplemented error:""\x1B[0m" " " << message << '\n';
        }
#endif
        (void)message;
        debugbreak_fail();
    }

#undef TASY_COMPILER_NONE
#undef TASY_COMPILER_CLANG
#undef TASY_COMPILER_GCC
#undef TASY_COMPILER_MSVC
#undef TASY_COMPILER
}

#endif