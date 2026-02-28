#ifndef TASY_TYPE_TRAITS_HPP
#define TASY_TYPE_TRAITS_HPP

#include <type_traits>

namespace tasy {
    template <typename T>
    struct remove_cvref {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };
    template <typename T>
    using remove_cvref_t = typename remove_cvref<T>::type;


    template <std::size_t Offset, std::size_t ...Is>
    struct index_sequence_offset {
        using type = std::index_sequence<(Is + Offset)...>;
    };
    template <std::size_t Offset, std::size_t ...Is>
    using index_sequence_offset_t = typename index_sequence_offset<Offset, Is...>::type;

    inline static constexpr auto make_index_sequence_offset_impl = []<std::size_t Offset, std::size_t ...Is>(std::index_sequence<Is...>) {
        return index_sequence_offset_t<Offset, Is...>{};
    };
    template <std::size_t Offset, std::size_t N>
    using make_index_sequence_offset =
        decltype(make_index_sequence_offset_impl.template operator()<Offset>(std::make_index_sequence<N>{}));


    template <typename T>
    T &dangling_mut() {
        alignas(T) /*static*/ unsigned char buffer[sizeof(T)] = {0};
        return *std::launder(reinterpret_cast<T *>(buffer));
    }
    template <typename T>
    const T &dangling() {
        alignas(T) /*static*/ const unsigned char buffer[sizeof(T)] = {0};
        return *std::launder(reinterpret_cast<const T *>(buffer));
    }
}
#endif
