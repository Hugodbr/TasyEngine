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
    template <std::size_t Offset, template <std::size_t ...Is> typename Seq, Seq seq, std::size_t ...Is>
    using index_sequence_offset_t = typename index_sequence_offset<Offset, Is...>::type;

    template <std::size_t Offset, std::size_t N>
    using make_index_sequence_offset = index_sequence_offset_t<Offset, std::index_sequence, std::make_index_sequence<N>{}>;


    template <typename T>
    T &dangling() {
        alignas(T) static std::uint8_t buffer[sizeof(T)];
        return *std::launder(reinterpret_cast<T *>(buffer));
    }
}
#endif
