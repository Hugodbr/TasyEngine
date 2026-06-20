#include "tasy_error.hpp"

/**
 * This file contains the methods to be called when an error happens in tasy.
 */

namespace tasy {
    /**
     * It is not recommended to use this function manually in most cases, see expect or debugbreak instead. Most of tasy_error functions call it underneath.
     * This function should only be used if calling this function means an error has ocurred. And if you need this, it is recommended to call debugbreak_unreachable instead.
     *
     * This informs the compiler this path should not be taken, and allows it to optimize accordingly.
     *
     * An implementation may use this to optimize impossible code branches away (typically, in optimized builds) or to trap them to prevent further execution (typically, in debug builds).
     */
    tasy_noreturn extern inline constexpr void unreachable(void) noexcept;
    /**
     * See tasy::unreachable, this accomplishes the same but will allow you to print a message in the process.
     */
    tasy_noreturn extern inline constexpr void debugbreak_unreachable(const std::string_view message) noexcept;

    /**
     * Optimization function, do not call it if you are unsure it will greatly improve performance.
     * You can use this function to indicate that an expression is likely to evaluate to true. The compiler can use this knowledge to direct optimizations.
     */
    extern inline constexpr bool expect(const bool condition) noexcept;
    /**
     * Optimization function, do not call it if you are unsure it will greatly improve performance.
     * You can use this function to indicate that an expression is likely to evaluate to false. The compiler can use this knowledge to direct optimizations.
     */
    extern inline constexpr bool expect_not(const bool condition) noexcept;
    /**
     * Unreacheable will be called if the condition is true. Resulting in the halt of the program. Thik of this as assert(!condition).
     */
    extern inline constexpr bool expect_never(const bool condition) noexcept;
    /**
     * Unreacheable will be called if the condition is false. Resulting in the halt of the program. Thik of this as assert(condition).
     */
    extern inline constexpr bool expect_always(const bool condition) noexcept;
    /**
     * Exits the program with return value 0.
     */
    tasy_noreturn extern inline constexpr void exit_success(void) noexcept;
    /**
     * Exits the program with return value 1.
     */
    tasy_noreturn extern inline constexpr void exit_failure(void) noexcept;
    /**
     * Calls exit_failure.
     */
    tasy_noreturn extern inline constexpr void debugbreak_fail(void) noexcept;
    /**
     * Calls exit_failure, printing an error message first.
     */
    tasy_noreturn extern inline constexpr void debugbreak_fail_message(const std::string_view message) noexcept;
    /**
     * If condition is true, the program will halt. Use this to throw errors.
     * Consider using debugbreak_fail_message or debugbreak_fail_unless to be able to print a message.
     */
    extern inline constexpr void debugbreak_fail_if(const bool condition, const std::string_view message) noexcept;
    /**
     * If contidition if false, the program will halt. Use this to throw errors.
     * Consider adding an explicative message to be able to understand and fix what caused this function to be called.
     */
    extern inline constexpr void debugbreak_fail_unless(const bool condition, const std::string_view message) noexcept;

    /**
     * Use this function in access to functions that are yet to be implemented instead of leaving them empty.
     * This way when they are called an error will happen. And it will be noticed that it should be adressed now.
     */
    tasy_noreturn extern inline constexpr void unimplemented_fail(const std::string_view message) noexcept;
}