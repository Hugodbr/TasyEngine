#ifndef TASY_TYPE_LIST_HPP
#define TASY_TYPE_LIST_HPP

#include <type_traits>

namespace tasy {
    template <typename ...Ts>
    struct type_list {
        using type = type_list;
    };

    template <typename T, typename ...Ts>
    struct type_list<T, Ts...> {
        using head = T;
        using tail = type_list<Ts...>;
    };


    template <typename List, typename T>
    struct type_list_contains;

    template <typename T, typename ...Ts>
    struct type_list_contains<type_list<Ts...>, T>
        : public std::disjunction<std::is_same<T, Ts>...> { };

    template <typename List, typename T>
    inline constexpr auto type_list_contains_v = type_list_contains<List, T>::value;

    
    template <typename List>
    struct type_list_size;
    template <typename ...Ts>
    struct type_list_size<type_list<Ts...>>
        : public std::integral_constant<std::size_t, sizeof...(Ts)> { };
    template <typename List>
    inline constexpr auto type_list_size_v = type_list_size<List>::value;
    
    template <typename List>
    struct type_list_empty;
    template <typename ...Ts>
    struct type_list_empty<type_list<Ts...>>
        : public std::bool_constant<sizeof...(Ts) == 0> { };
    template <typename List>
    inline constexpr auto type_list_empty_v = type_list_empty<List>::value;

    template <typename List>
    struct type_list_front;
    template <typename T, typename ...Ts>
    struct type_list_front<type_list<T, Ts...>> {
        using type = T;
    };
    template <typename List>
    using type_list_front_t = typename type_list_front<List>::type;

    template <typename List>
    struct type_list_pop_front {
        static_assert(!type_list_empty_v<List>, "error: cannot pop front from an empty type list");
        using type = void;
    };
    template <typename T, typename ...Ts>
    struct type_list_pop_front<type_list<T, Ts...>> {
        using type = type_list<Ts...>;
    };
    template <typename List>
    using type_list_pop_front_t = typename type_list_pop_front<List>::type;


    template <typename List>
    struct type_list_back;
    template <typename T>
    struct type_list_back<type_list<T>> {
        using type = T;
    };
    template <typename T, typename ...Ts>
    struct type_list_back<type_list<T, Ts...>> {
        using type = typename type_list_back<type_list<Ts...>>::type;
    };
    template <typename List>
    using type_list_back_t = typename type_list_back<List>::type;

    template <typename List>
    struct type_list_pop_back {
        static_assert(!type_list_empty_v<List>, "error: cannot pop back from an empty type list");
        using type = void;
    };
    template <typename T>
    struct type_list_pop_back<type_list<T>> {
        using type = type_list<>;
    };
    template <typename T, typename ...Ts>
    struct type_list_pop_back<type_list<T, Ts...>> {
        using type = type_list<T, typename type_list_pop_back<type_list<Ts...>>::type>;
    };
    template <typename List>
    using type_list_pop_back_t = typename type_list_pop_back<List>::type;


    template <typename List, typename T>
    struct type_list_push_front;
    template <typename ...Ts, typename T>
    struct type_list_push_front<type_list<Ts...>, T> {
        using type = type_list<T, Ts...>;
    };
    template <typename List, typename T>
    using type_list_push_front_t = typename type_list_push_front<List, T>::type;


    template <typename List, typename T>
    struct type_list_push_back;
    template <typename ...Ts, typename T>
    struct type_list_push_back<type_list<Ts...>, T> {
        using type = type_list<Ts..., T>;
    };
    template <typename List, typename T>
    using type_list_push_back_t = typename type_list_push_back<List, T>::type;


    template <typename List, std::size_t N, typename T>
    struct type_list_extend_with;
    template <typename ...Ts, typename T>
    struct type_list_extend_with<type_list<Ts...>, 0ull, T> {
        using type = type_list<Ts...>;
    };
    template <typename ...Ts, std::size_t N, typename T>
    struct type_list_extend_with<type_list<Ts...>, N, T> {
        static_assert(N > 0, "static error: N must be greater than 0 in type_list_extend_with");
        using type = typename type_list_extend_with<type_list<Ts..., T>, N - 1ull, T>::type;
    };
    template <typename List, std::size_t N, typename T>
    using type_list_extend_with_t = typename type_list_extend_with<List, N, T>::type;


    template <typename List, std::size_t I>
    struct type_list_at {
        static_assert(I < type_list_size_v<List>, "error: index out of bounds in type_list_at");
        using type = void;
    };
    template <typename T, typename ...Ts>
    struct type_list_at<type_list<T, Ts...>, 0> {
        using type = T;
    };
    template <typename T, typename ...Ts, std::size_t I>
    struct type_list_at<type_list<T, Ts...>, I> {
        using type = typename type_list_at<type_list<Ts...>, I - 1>::type;
    };
    template <typename List, std::size_t I>
    using type_list_at_t = typename type_list_at<List, I>::type;


    template <std::size_t I, typename ...Ts>
    struct parameter_pack_at {
        static_assert(I < sizeof...(Ts), "error: index out of bounds in parameter_pack_at");
        using type = typename type_list_at<type_list<Ts...>, I>::type;
    };
    template <std::size_t I, typename ...Ts>
    using parameter_pack_at_t = typename parameter_pack_at<I, Ts...>::type;


    template <typename List, typename T>
    struct type_list_index_of : public std::integral_constant<std::size_t, type_list_size_v<List>> {
        static_assert(type_list_contains_v<T, List>, "error: type not found in type_list_index_of");
    };
    template <typename T, typename ...Ts>
    struct type_list_index_of<type_list<T, Ts...>, T>
        : public std::integral_constant<std::size_t, 0> { };
    template <typename T, typename U, typename ...Ts>
    struct type_list_index_of<type_list<T, Ts...>, U>
        : public std::integral_constant<std::size_t, 1 + type_list_index_of<type_list<Ts...>, U>::value> { };
    template <typename List, typename T>
    inline constexpr auto type_list_index_of_v = type_list_index_of<List, T>::value;
}

#endif
