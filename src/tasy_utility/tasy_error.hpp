#ifndef TASY_ERROR_HPP
#define TASY_ERROR_HPP

// reference: https://github.com/ChichoRD/cecs/blob/dev-x/cecs_core/cecs_core/cecs_error.c

/*
* This header if for de manage of fatal errors
*/

#ifndef TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC
#define TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC_DEFAULT false
#define TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC_DEFAULT
#endif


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

    /// @brief Exception thrown by exit_failure() in non-debug builds.
    /// Caught in main() to allow engine.cleanup() before termination.
    struct tasy_fatal_error {};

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
/// @brief Marks a function as not returning to the caller.
/// This is a standard C++11 attribute that indicates that the function will not return control to the caller,
/// allowing for optimizations and better code generation by the compiler.
/// @todo Move to tasy_attribute.hpp
#define tasy_noreturn [[noreturn]]
#else
/// @brief Marks a function as not returning to the caller.
/// If the compiler does not support [[noreturn]], defines tasy_noreturn as
/// empty, effectively disabling the attribute.
/// This allows code to compile without errors on older compilers while sacrificing the potential optimizations from the [[noreturn]] attribute.
#define tasy_noreturn
#endif
#endif


#if !defined(tasy_likely) && !defined(tasy_unlikely)
#if defined(__cplusplus) && (__cplusplus >= 202002L)
/// @brief Hints to the compiler that a condition is likely to be true, allowing for potential optimizations in branch prediction and code generation.
/// This is a standard C++20 attribute and is available in compliant compilers when compiling in C++20 mode or later.
/// @todo Move to tasy_attribute.hpp
#define tasy_likely [[likely]]
/// @brief Hints to the compiler that a condition is unlikely to be true, allowing for potential optimizations in branch prediction and code generation.
/// This is a standard C++20 attribute and is available in compliant compilers when compiling in C++20 mode or later.
/// @todo Move to tasy_attribute.hpp
#define tasy_unlikely [[unlikely]]
#else
/// @brief Hints to the compiler that a condition is likely to be true, allowing for potential optimizations in branch prediction and code generation.
/// If the compiler does not support [[likely]], defines tasy_likely as empty, effectively disabling the attribute.
/// This allows code to compile without errors on older compilers while sacrificing the potential optimizations from
#define tasy_likely
/// @brief Hints to the compiler that a condition is unlikely to be true, allowing for potential optimizations in branch prediction and code generation.
/// If the compiler does not support [[unlikely]], defines tasy_unlikely as empty, effectively disabling the attribute.
/// This allows code to compile without errors on older compilers while sacrificing the potential
#define tasy_unlikely
#endif
#endif

    /// @brief Invokes undefined behaviour if the code path is reached. This can be used in places where the code should never reach,
    /// such as the default case of a switch statement that should be exhaustive.
    /// @param void This function takes no parameters. 
    inline constexpr void unreachable(void) noexcept {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#if !TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC
#pragma message ( \
    "[tasy] warning: unreachable code POTENTIALLY reached in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching unreachable code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#endif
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

    /// @brief Invokes undefined behaviour if the code path is reached, and prints an error message to stderr if possible.
    /// This can be used in places where the code should never reach,
    /// @param message The error message to print to stderr if the code path is reached. This can provide more context about the error and help with debugging. 
    inline constexpr void debugbreak_unreachable(const std::string_view message) noexcept {
#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
        if (!std::is_constant_evaluated()) {
            std::cerr << "\x1B[31m""[tasy] error:""\x1B[0m" " " << message << '\n';
        }
#endif
        (void)message;
        assert(false && "[tasy] error: unreachable code reached");
        unreachable();
    }

    /// @brief Hints to the compiler about the likelihood of a condition being true.
    /// @param condition The condition to hint about.
    /// @return The condition, potentially optimized by the compiler.
    inline constexpr bool expect(const bool condition) noexcept {
#if TASY_COMPILER == TASY_COMPILER_CLANG
        return __builtin_expect((condition), 1);
#elif TASY_COMPILER == TASY_COMPILER_GCC
        return __builtin_expect((condition), 1);
#elif TASY_COMPILER == TASY_COMPILER_MSVC
        return condition;
#endif
    }
    /// @brief Hints to the compiler about the likelihood of a condition being false.
    /// @param condition The condition to hint about.
    /// @return The condition, potentially optimized by the compiler.
    inline constexpr bool expect_not(const bool condition) noexcept {
#if TASY_COMPILER == TASY_COMPILER_CLANG
        return __builtin_expect((condition), 0);
#elif TASY_COMPILER == TASY_COMPILER_GCC
        return __builtin_expect((condition), 0);
#elif TASY_COMPILER == TASY_COMPILER_MSVC
        return condition;
#endif
    }
    /// @brief Hints to the compiler that a condition is never expected to be true, and invokes undefined behaviour if it is.
    /// This can be used for conditions that should never be true, such as error conditions that are checked at runtime.
    /// @param condition The condition to hint about.
    /// @return The condition, potentially optimized by the compiler.
    inline constexpr bool expect_never(const bool condition) noexcept {
        if (condition) {
            unreachable();
        }
        return false;
    }
    /// @brief Hints to the compiler that a condition is always expected to be true, and invokes undefined behaviour if it is not.
    /// This can be used for conditions that should always be true, such as invariants that are checked at runtime.
    /// @param condition The condition to hint about.
    /// @return The condition, potentially optimized by the compiler.
    inline constexpr bool expect_always(const bool condition) noexcept {
        if (!condition) {
            unreachable();
        }
        return true;
    }

    /// @brief Exits the program with a success status code. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// This can be used in places where the program should exit successfully, such as after a successful test case or when a certain condition is met that indicates the program can terminate successfully.
    /// @param void This function takes no parameters.
    /// @return This function does not return, as it will either exit the program; or throw an exception if evaluated at compile time.
    tasy_noreturn inline constexpr void exit_success(void) noexcept {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#if !TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC
#pragma message ( \
    "[tasy] warning: exit_success POTENTIALLY called in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching an exit_success call code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#endif
#else
            throw "[tasy] fatal error: exit_success called in a constant evaluated context";
#endif
        } else {
            std::exit(EXIT_SUCCESS);
        }
    }
    /// @brief Exits the program with a failure status code. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// This can be used in places where the program should exit with a failure status, such as after a failed test case or when a certain condition is met that indicates the program cannot continue and should terminate with an error.
    /// @param void This function takes no parameters.
    /// @return This function does not return, as it will either exit the program; or throw an exception if evaluated at compile time.
    tasy_noreturn inline constexpr void exit_failure(void) {
        if (std::is_constant_evaluated()) {
#if TASY_COMPILER == TASY_COMPILER_MSVC
#if !TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC
#pragma message ( \
    "[tasy] warning: exit_failure POTENTIALLY called in a constant evaluated context\n" \
    "[tasy] note: it is not possible to discern if this this is a FALSE POSITIVE of an actual code-path reaching an exit_failure call code when compiling with MSVC.\n" \
    "[tasy] note: please check all evaluations in your code of compile-time error assertions." \
)
#endif
#else
        throw "[tasy] fatal error: exit_failure called in a constant evaluated context";
#endif
        } else {
            throw tasy_fatal_error{};
        }
    }
    /// @brief Exits the program with a failure status code if the condition evaluates to true. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// Before that, in debug builds, it will call assert with a false condition to force an interrupt for debuggers and stop the program with an error message.
    /// @param void This function takes no parameters.
    /// @return This function does not return, as it will either exit the program; or throw an exception if evaluated at compile time.
    tasy_noreturn inline constexpr void debugbreak_fail(void) {
        if (!std::is_constant_evaluated()) {
            assert(false && "[tasy] error: fail and exit called");
        }
        exit_failure();
    }
    /// @brief Exits the program with a failure status code and prints an error message to stderr if possible. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// This can be used for runtime assertions, where the program should terminate with an error if a certain condition is met that indicates a failure. The error message can provide more context about the error and help with debugging.
    /// @param message The error message to print to stderr if the program is exiting due to a failure. This can provide more context about the error and help with debugging.
    /// @return This function does not return, as it will either exit the program; or throw an exception if evaluated at compile time.
    tasy_noreturn inline constexpr void debugbreak_fail_message(const std::string_view message) {
#if !NDEBUG || TASY_ERROR_PRINTS_STDERR
        if (!std::is_constant_evaluated()) {
            std::cerr << "\x1B[31m""[tasy] error:""\x1B[0m" " " << message << '\n';
        }
#endif
        (void)message;
        debugbreak_fail();
    }

    /// @brief Exits the program with a failure status code and prints an error message to stderr if the condition evaluates to true, and forces an interrupt for debuggers in debug builds. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// This can be used for runtime assertions, where the program should terminate with an error if a certain condition is met that indicates a failure. The error message can provide more context about the error and help with debugging. In debug builds, it will also trigger an interrupt for debuggers, allowing developers to inspect the state of the program at the point of failure.
    /// @param condition The condition to check. If this condition evaluates to true, the program will exit with a failure status code and trigger an interrupt in debug builds.
    /// @param message The error message to print to stderr if the program is exiting due to a failure. This can provide more context about the error and help with debugging.
    inline constexpr void debugbreak_fail_if(const bool condition, const std::string_view message) {
        if (expect_not(condition)) tasy_unlikely {
            debugbreak_fail_message(message);
        }
        expect_never(condition);
    }
    /// @brief Exits the program with a failure status code and prints an error message to stderr if the condition evaluates to false, and forces an interrupt for debuggers in debug builds. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// This can be used for runtime assertions, where the program should terminate with an error if a certain condition is met that indicates a failure. The error message can provide more context about the error and help with debugging. In debug builds, it will also trigger an interrupt for debuggers, allowing developers to inspect the state of the program at the point of failure.
    /// @param condition The condition to check. If this condition evaluates to false, the program will exit with a failure status code and trigger an interrupt in debug builds.
    /// @param message The error message to print to stderr if the program is exiting due to a failure. This can provide more context about the error and help with debugging.
    inline constexpr void debugbreak_fail_unless(const bool condition, const std::string_view message) {
        if (expect_not(!condition)) tasy_unlikely {
            debugbreak_fail_message(message);
        }
        expect_always(condition);
    }

    /// @brief Exits the program with a failure status code and prints an error message to stderr if possible, indicating that a certain feature or code path is unimplemented. If called in a constant evaluated context, it will throw an exception instead to abort compilation.
    /// @param message The error message to print to stderr if the program is exiting due to an unimplemented feature or code path. This can provide more context about the error and help with debugging. The message should indicate which feature or code path is unimplemented to assist developers in understanding what is missing and needs to be implemented.
    /// @return This function does not return, as it will either exit the program; or throw an exception if evaluated at compile time.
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
