#ifndef TASY_TYPE_TRAITS_HPP
#define TASY_TYPE_TRAITS_HPP

#include <type_traits>
#include <utility>
#include <cstddef>
#include <limits>
#include <new>
#include <cstdint>

#ifndef tasy_no_unique_address
#if defined(__cplusplus) && (__cplusplus >= 202002L)

#ifdef _MSC_VER
/// @brief Allows marking a non-static data member with [[msvc::no_unique_address]] to indicate that it does not require a unique address, 
/// enabling empty base optimization for that member. This is a Microsoft-specific extension and is only available when compiling with MSVC in C++20 mode or later.
#define tasy_no_unique_address [[msvc::no_unique_address]]
#else 
/// @brief Allows marking a non-static data member with [[no_unique_address]] to indicate that it does not require a unique address,
/// enabling empty base optimization for that member. This is a standard C++20 attribute and is available in compliant compilers when compiling in C++20 mode or later.
#define tasy_no_unique_address [[no_unique_address]]
#endif

#else
/// @brief If the compiler does not support [[no_unique_address]], defines tasy_no_unique_address as empty, effectively disabling the optimization.
/// This allows code to compile without errors on older compilers while sacrificing the potential memory savings from empty base optimization.
#define tasy_no_unique_address 
#endif

#endif


#ifndef tasy_maybe_unused
#if defined(__cplusplus) && (__cplusplus >= 201703L)
/// @brief Allows marking a variable, function, or type as [[maybe_unused]] to indicate that it may be intentionally unused, preventing compiler warnings about unused entities. 
///This is a standard C++17 attribute and is available in compliant compilers when compiling in C++17 mode or later.
#define tasy_maybe_unused [[maybe_unused]]
#else
/// @brief If the compiler does not support [[maybe_unused]], defines tasy_maybe_unused as empty, effectively disabling the attribute. 
/// This allows code to compile without errors on older compilers while sacrificing the ability to suppress warnings about unused entities.
#define tasy_maybe_unused
#endif
#endif


namespace tasy {

    /**
     * Removes modifiers "const" or "volatile" of the type T, so that its simply T.
     * simple T type can be accesed via remove_cvref<const T>::type.
     * IMPORTANT: If you require to use this, you should probably be looking at remove_cvref_t instead.
     */
    template <typename T>
    struct remove_cvref {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };

    /**
     * Returns const or volatile modifiers of the type T, so that its simply T.
     * T = remove_cvref_t<const T>.
     */
    template <typename T>
    using remove_cvref_t = typename remove_cvref<T>::type;

    /**
     * Used in oreder to iterate over tuples as if they were a vector.
     * I assume (do not take for granted) index_sequence_offset::type gets a list of the offset of each type stored in the tuple.
     * 
     * If you need this, you probably should be looking at index_sequence_offset_t instead.
     */
    template <std::size_t Offset, std::size_t ...Is>
    struct index_sequence_offset {
        using type = std::index_sequence<(Is + Offset)...>;
    };
    
    /**
     * Used in oreder to iterate over tuples as if they were a vector.
     * I assume (do not take for granted) index_sequence_offset_t gets a list of the offset of each type stored in the tuple.
    */
    template <std::size_t Offset, std::size_t ...Is>
    using index_sequence_offset_t = typename index_sequence_offset<Offset, Is...>::type;

    /**
     * Constructs an index_sequence_offset_t.
     */
    inline static constexpr auto make_index_sequence_offset_impl = []<std::size_t Offset, std::size_t ...Is>(std::index_sequence<Is...>) {
        return index_sequence_offset_t<Offset, Is...>{};
    };

    /**
     * Declares the function to create index_sequence_offset_t.
     */
    template <std::size_t Offset, std::size_t N>
    using make_index_sequence_offset =
        decltype(make_index_sequence_offset_impl.template operator()<Offset>(std::make_index_sequence<N>{}));

    /**
     * Save a block of memory without initialize of the size of Capacity of type T elements. 
     * Do not build any object T.
     */
    template <
        typename T,
        std::size_t Capacity = 1ul,
        std::align_val_t Alignment = static_cast<std::align_val_t>(alignof(T))
    >
    struct uninit {
        struct type {
            alignas(static_cast<std::size_t>(Alignment)) std::byte buffer[sizeof(T) * Capacity];
    
            inline const T* ptr() const;
            inline T* ptr_mut();
    
            inline const T &ref() const;
            inline T &ref_mut();
        };
    };

    /**
    * Alias to directly access the internal type without typing uninit<T>::type.
    */
    template <
        typename T,
        std::size_t Capacity = 1,
        std::align_val_t Alignment = static_cast<std::align_val_t>(alignof(T))
    >
    using uninit_t = typename uninit<T, Capacity, Alignment>::type;

    template <typename T, std::size_t Capacity, std::align_val_t Alignment>
    inline const T *uninit<T, Capacity, Alignment>::type::ptr() const {
        return std::launder(reinterpret_cast<const T*>(buffer));
    }
    template <typename T, std::size_t Capacity, std::align_val_t Alignment>
    inline T *uninit<T, Capacity, Alignment>::type::ptr_mut() {
        return std::launder(reinterpret_cast<T*>(buffer));
    }

    /**
     * Dereference the obtained pointer by ptr()/ptr_mut() to return a direct reference.
     */
    template <typename T, std::size_t Capacity, std::align_val_t Alignment>
    inline const T &uninit<T, Capacity, Alignment>::type::ref() const {
        return *ptr();
    }
    template <typename T, std::size_t Capacity, std::align_val_t Alignment>
    inline T &uninit<T, Capacity, Alignment>::type::ref_mut() {
        return *ptr_mut();
    }

    /**
     * Create a uninit_t<T> instance.
     */
    template <typename T>
    inline constexpr uninit_t<T> make_uninit() {
        return uninit_t<T>{};
    }

    /**
     * Create an uninitialized buffer with static duration.
     * Returns a const reference of the buffer.
     */
    template <typename T>
    inline const T &make_uninit_static() {
        static const uninit_t<T> buffer{};
        return buffer.ref();
    }
    template <typename T>
    inline T &make_uninit_static_mut() {
        static uninit_t<T> buffer{};
        return buffer.ref_mut();
    }

    /**
     * Returns a reference to an object that does not exist.
     * Can be used for:
     *      - Creating a “poison” reference to test whether code accidentally uses a reference.
     */
    template <typename T>
    inline const T &dangling() {
        const auto buffer = make_uninit<T>();
        return buffer.ref();
    }
    /// @brief Returns a mutable reference to an object that does not exist.
    /// @tparam T The type of the object for which to create a dangling mutable reference.
    /// @return A mutable reference to an object of type T that does not exist.
    /// This can be used for testing purposes, such as creating a "poison" reference to check if code accidentally uses it.
    template <typename T>
    inline T& dangling_mut() {
        auto buffer = make_uninit<T>();
        return buffer.ref_mut();
    }


    template <typename T>
    using always_false = std::false_type;
    template <typename T>
    inline constexpr bool always_false_v = always_false<T>::value;


    // source: https://www.boost.org/doc/libs/1_80_0/libs/integer/doc/html/boost_integer/integer.html#boost_integer.integer.synopsis
    template <std::uint64_t max_value>
    struct uint_value_t {
        using least = std::conditional_t<
            max_value <= (std::numeric_limits<std::uint8_t>::max)(), std::uint8_t,
            std::conditional_t<
                max_value <= (std::numeric_limits<std::uint16_t>::max)(), std::uint16_t,
                std::conditional_t<
                    max_value <= (std::numeric_limits<std::uint32_t>::max)(), std::uint32_t,
                    std::uint64_t
                >
            >
        >;
        using fast = std::conditional_t<
            max_value <= (std::numeric_limits<std::uint8_t>::max)(), std::uint_fast8_t,
            std::conditional_t<
                max_value <= (std::numeric_limits<std::uint16_t>::max)(), std::uint_fast16_t,
                std::conditional_t<
                    max_value <= (std::numeric_limits<std::uint32_t>::max)(), std::uint_fast32_t,
                    std::uint_fast64_t
                >
            >
        >;
    };


    // source: https://www.foonathan.net/2021/03/trivially-copyable/
    template <typename T>
    static inline constexpr bool is_trivially_copyable_v
    // condition 1
    = std::is_trivially_destructible_v<T>
        // condition 2
        && (!std::is_copy_constructible_v<T> || std::is_trivially_copy_constructible_v<T>)
        && (!std::is_move_constructible_v<T> || std::is_trivially_move_constructible_v<T>)
        && (!std::is_copy_assignable_v<T> || std::is_trivially_copy_assignable_v<T>)
        && (!std::is_move_assignable_v<T> || std::is_trivially_move_assignable_v<T>)
            // condition 3
            && (std::is_copy_constructible_v<T> || std::is_move_constructible_v<T>
            || std::is_copy_assignable_v<T> || std::is_move_assignable_v<T>);

}
#endif
