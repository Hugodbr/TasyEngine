#ifndef TASY_TYPE_TRAITS_HPP
#define TASY_TYPE_TRAITS_HPP

#include <type_traits>

#ifndef tasy_no_unique_address
#if defined(__cplusplus) && (__cplusplus >= 202002L)

#ifdef _MSC_VER
#define tasy_no_unique_address [[msvc::no_unique_address]]
#else 
#define tasy_no_unique_address [[no_unique_address]]
#endif

#endif
#define tasy_no_unique_address 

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
    template <typename T>
    T& dangling_mut() {
        alignas(T) /*static*/ char buffer[sizeof(T)] = { 0 };
        return *std::launder(reinterpret_cast<T*>(buffer));
    }
}
#endif
