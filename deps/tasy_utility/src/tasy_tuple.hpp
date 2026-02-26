#ifndef TASY_TUPLE_HPP
#define TASY_TUPLE_HPP

#include <tuple>
#include <utility>
#include "tasy_type_list.hpp"

namespace tasy {
    template <typename List>
    struct tuple_from_type_list;
    template <typename ...Ts>
    struct tuple_from_type_list<tasy::type_list<Ts...>> {
        using type = std::tuple<Ts...>;
    };
    template <typename List>
    using tuple_from_type_list_t = typename tuple_from_type_list<List>::type;


    template <std::size_t N, typename T>
    using tuple_from_extension = tuple_from_type_list<type_list_extend_with_t<type_list<>, N, T>>;
    template <std::size_t N, typename T>
    using tuple_from_extension_t = typename tuple_from_extension<N, T>::type;

    template <std::size_t N, typename T, std::size_t ...Is>
    inline tuple_from_extension_t<N, T> make_tuple_from_extension(T &&value, std::index_sequence<Is...>) {
        return tuple_from_extension_t<N, T>{(std::forward<std::pair<T, decltype(Is)>::first_type>(value))...};
    }
    template <std::size_t N, typename T>
    inline tuple_from_extension_t<N, T> make_tuple_from_extension(T &&value) {
        return make_tuple_from_extension<N, T>(std::forward<T>(value), std::make_index_sequence<N>{});
    }
    template <std::size_t N, typename T, T ...Is>
    inline tuple_from_extension_t<N, T> make_tuple_from_sequence(std::index_sequence<Is...>) {
        return make_tuple_from_extension<N, T>(Is...);
    }
    template <std::size_t N, typename T>
    inline tuple_from_extension_t<N, T> make_tuple_from_sequence() {
        return make_tuple_from_sequence<N, T>(std::make_index_sequence<N>{});
    }
}

#endif