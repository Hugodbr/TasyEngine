#ifndef TASY_TUPLE_HPP
#define TASY_TUPLE_HPP

#include <tuple>
#include <utility>
#include "tasy_type_list.hpp"

namespace tasy {
    /**
     * Used in order to transform a type_list into a std::tuple with the same types.
     * IMPORTANT: See tuple_from_type_list_t for usage
     */
    template <typename List>
    struct tuple_from_type_list;

    /**
     * Specialization for type_list<Ts...>
     * type is std::tuple<Ts...>
     */
    template <typename ...Ts>
    struct tuple_from_type_list<tasy::type_list<Ts...>> {
        using type = std::tuple<Ts...>;
    };

    /**
     * type alias to std::tuple created from a type_list
     */
    template <typename List>
    using tuple_from_type_list_t = typename tuple_from_type_list<List>::type;

    /**
     * Helper alias that creates a std::tuple with N copies of type T.
     * It is implemented by extending an empty type_list with N occurrences of T
     * and then converting it to std::tuple.
     *
     * IMPORTANT: See tuple_from_extension_t for usage
     */
    template <std::size_t N, typename T>
    using tuple_from_extension = tuple_from_type_list<type_list_extend_with_t<type_list<>, N, T>>;

    /**
     * type alias to std::tuple<T, T, ...> (N times)
     */
    template <std::size_t N, typename T>
    using tuple_from_extension_t = typename tuple_from_extension<N, T>::type;

    /**
     * Creates a tuple_from_extension_t<N, T> by repeating the given value N times.
     *
     * This overload takes an index_sequence only to "drive" pack expansion. The values
     * of Is... are not used, only the number of indices matters.
     *
     * IMPORTANT: This function returns a tuple where each element is constructed from
     * the forwarded value (i.e. repeated N times).
     */
    template <std::size_t N, typename T, std::size_t ...Is>
    inline tuple_from_extension_t<N, T> make_tuple_from_extension(T &&value, std::index_sequence<Is...>) {
        // The weird std::pair trick is used to produce N copies of (forwarded) value via pack expansion.
        return tuple_from_extension_t<N, T>{(std::forward<std::pair<T, decltype(Is)>::first_type>(value))...};
    }

    /**
     * Creates a tuple_from_extension_t<N, T> by repeating the given value N times.
     *
     * This overload builds the required index_sequence automatically.
     */
    template <std::size_t N, typename T>
    inline tuple_from_extension_t<N, T> make_tuple_from_extension(T &&value) {
        return make_tuple_from_extension<N, T>(std::forward<T>(value), std::make_index_sequence<N>{});
    }

    /**
     * Creates a tuple_from_extension_t<N, T> from an index_sequence whose values are of type T.
     *
     * IMPORTANT: This function treats the sequence values Is... as the arguments used
     * to build the tuple, effectively producing a tuple filled with the sequence values.
     *
     * Note: The template parameter pack is `T ...Is` (values), so this only works when
     * you can represent the desired values as non-type template parameters of type T.
     */
    template <std::size_t N, typename T, T ...Is>
    inline tuple_from_extension_t<N, T> make_tuple_from_sequence(std::index_sequence<Is...>) {
        return make_tuple_from_extension<N, T>(Is...);
    }

    /**
     * Creates a tuple_from_extension_t<N, T> from the sequence [0, 1, 2, ... N-1]
     * (as values of type std::size_t) and then forwards them into make_tuple_from_sequence.
     *
     * IMPORTANT: In practice, this is most useful for integral T types.
     */
    template <std::size_t N, typename T>
    inline tuple_from_extension_t<N, T> make_tuple_from_sequence() {
        return make_tuple_from_sequence<N, T>(std::make_index_sequence<N>{});
    }
}

#endif