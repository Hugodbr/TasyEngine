#ifndef TASY_TYPE_TRAITS_HPP
#define TASY_TYPE_TRAITS_HPP

#include <type_traits>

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


namespace tasy {
    /**
     * Removes modifiers "const" or "volatile" of the type T, so that its simply T.
     * simple T type can be accesed via remove_cvref<const T>::type.
     * IMPORTANT: If you require to use this, you should probably be looking at remove_cvref_t instead 
     */
    template <typename T>
    struct remove_cvref {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };
    /**
     * Returns const or volatile modifiers of the type T, so that its simply T.
     * T = remove_cvref_t<const T>
     */
    template <typename T>
    using remove_cvref_t = typename remove_cvref<T>::type;

    /**
     * Used in oreder to iterate over tuples as if they were a vector.
     * I assume (do not take for granted) index_sequence_offset::type gets a list of the offset of each type stored in the tuple.
     * 
     * If you need this, you probably should be looking at index_sequence_offset_t instead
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
     * builds an index_sequence_offset_t (somehow?)
     */
    inline static constexpr auto make_index_sequence_offset_impl = []<std::size_t Offset, std::size_t ...Is>(std::index_sequence<Is...>) {
        return index_sequence_offset_t<Offset, Is...>{};
    };

    /**
     * Declares the function to create index_sequence_offset_t (?)
     */
    template <std::size_t Offset, std::size_t N>
    using make_index_sequence_offset =
        decltype(make_index_sequence_offset_impl.template operator()<Offset>(std::make_index_sequence<N>{}));

    /**
     * Returns a reference to an object that does not exist.
     * Can be used for:
     *      - Creating a “poison” reference to test whether code accidentally uses a reference
     */
    template <typename T>
    const T &dangling() {
        alignas(T) /*static*/ const char buffer[sizeof(T)] = {0};
        return *std::launder(reinterpret_cast<const T *>(buffer));
    }
    /// @brief Returns a mutable reference to an object that does not exist.
    /// @tparam T The type of the object for which to create a dangling mutable reference.
    /// @return A mutable reference to an object of type T that does not exist.
    /// This can be used for testing purposes, such as creating a "poison" reference to check if code accidentally uses it.
    template <typename T>
    T& dangling_mut() {
        alignas(T) /*static*/ char buffer[sizeof(T)] = { 0 };
        return *std::launder(reinterpret_cast<T*>(buffer));
    }
}
#endif
