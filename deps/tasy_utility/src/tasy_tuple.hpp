#ifndef TASY_TUPLE_HPP
#define TASY_TUPLE_HPP

#include <tuple>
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
}

#endif