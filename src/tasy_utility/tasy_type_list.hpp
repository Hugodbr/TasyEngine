#ifndef TASY_TYPE_LIST_HPP
#define TASY_TYPE_LIST_HPP

#include <type_traits>

namespace tasy {
    /**
     * Stores a list of types.
     */
    template <typename ...Ts>
    struct type_list {
        using type = type_list;
    };
    /**
     * Stores a list of types. The first type passed is specifficaly stored, and can be referred as type_list<T, ...Ts>::head. 
     */
    template <typename T, typename ...Ts>
    struct type_list<T, Ts...> {
        using head = T;
        using tail = type_list<Ts...>;
    };

    /**
     * Used in order to know if the list contains a given type.
     * IMPORTANT: See type_list_contains_v for usage.
    */    
    template <typename List, typename T>
    struct type_list_contains;

    /**
     * inherits from std::disjuncton<std::is_same<T,Ts>...>.
     * Allows to know if type T is in the type list.
     * IMPORTANT: See type_list_contains_v for usage.
     */
    template <typename T, typename ...Ts>
    struct type_list_contains<type_list<Ts...>, T>
        : public std::disjunction<std::is_same<T, Ts>...> { };

    /**
     * value is true if type T is in List.
     */
    template <typename List, typename T>
    inline constexpr auto type_list_contains_v = type_list_contains<List, T>::value;

    /**
     * Used in order to know the size (number of types) in the list.
     * IMPORTANT: See type_list_size_v for usage.
     */
    template <typename List>
    struct type_list_size;

    /**
     * inherits from std::integral_constant<std::size_t, sizeof...(Ts)>.
     * Allows to know the size (number of types) in a type_list.
     * IMPORTANT: See type_list_size_v for usage.
     */
    template <typename ...Ts>
    struct type_list_size<type_list<Ts...>>
        : public std::integral_constant<std::size_t, sizeof...(Ts)> { };

    /**
     * gives an integer with the size (number of types) in the type List.
     */
    template <typename List>
    inline constexpr auto type_list_size_v = type_list_size<List>::value;

    /**
     * Used in order to know if the list is empty.
     * IMPORTANT: See type_list_empty_v for usage.
     */
    template <typename List>
    struct type_list_empty;

    /**
     * inherits from std::bool_constant<sizeof...(Ts) == 0>.
     * Allows to know if a type_list is empty.
     * IMPORTANT: See type_list_empty_v for usage.
     */
    template <typename ...Ts>
    struct type_list_empty<type_list<Ts...>>
        : public std::bool_constant<sizeof...(Ts) == 0> { };

    /**
     * value is true if List contains 0 types.
     */
    template <typename List>
    inline constexpr auto type_list_empty_v = type_list_empty<List>::value;

    /**
     * Used in order to get the first type of the list.
     * IMPORTANT: See type_list_front_t for usage.
     */
    template <typename List>
    struct type_list_front;

    /**
     * type is the first type stored in the type_list (head).
     */
    template <typename T, typename ...Ts>
    struct type_list_front<type_list<T, Ts...>> {
        using type = T;
    };

    /**
     * type alias to the first type of the type list (head).
     */
    template <typename List>
    using type_list_front_t = typename type_list_front<List>::type;

    /**
     * Used in order to remove the first type of the list.
     * IMPORTANT: See type_list_pop_front_t for usage.
     */
    template <typename List>
    struct type_list_pop_front {
        static_assert(!type_list_empty_v<List>, "[tasy_type_list] error: cannot pop front from an empty type list.");
        using type = void;
    };

    /**
     * type is the list without its first type.
     */
    template <typename T, typename ...Ts>
    struct type_list_pop_front<type_list<T, Ts...>> {
        using type = type_list<Ts...>;
    };

    /**
     * type alias to the list without its first type.
     */
    template <typename List>
    using type_list_pop_front_t = typename type_list_pop_front<List>::type;

    /**
     * Used in order to get the last type of the list. 
     * IMPORTANT: See type_list_back_t for usage.
     */
    template <typename List>
    struct type_list_back;

    /**
     * Base case: when the list has a single element, that element is the back.
     */
    template <typename T>
    struct type_list_back<type_list<T>> {
        using type = T;
    };

    /**
     * Recursively computes the last element of the list by stripping the head.
     */
    template <typename T, typename ...Ts>
    struct type_list_back<type_list<T, Ts...>> {
        using type = typename type_list_back<type_list<Ts...>>::type;
    };

    /**
     * type alias to the last type of the list.
     */
    template <typename List>
    using type_list_back_t = typename type_list_back<List>::type;

    /**
     * Used in order to remove the last type of the list.
     * IMPORTANT: See type_list_pop_back_t for usage.
     */
    template <typename List>
    struct type_list_pop_back {
        static_assert(!type_list_empty_v<List>, "[tasy_type_list] error: cannot pop back from an empty type list.");
        using type = void;
    };

    /**
     * Base case: popping back from a 1-element list yields an empty list.
     */
    template <typename T>
    struct type_list_pop_back<type_list<T>> {
        using type = type_list<>;
    };

    /**
     * Recursively removes the last element, rebuilding the list as it unwinds.
     */
    template <typename T, typename ...Ts>
    struct type_list_pop_back<type_list<T, Ts...>> {
        using type = type_list<T, typename type_list_pop_back<type_list<Ts...>>::type>;
    };

    /**
     * type alias to the list without its last type.
     */
    template <typename List>
    using type_list_pop_back_t = typename type_list_pop_back<List>::type;

    /**
     * Used in order to add a type at the beginning of the list.
     * IMPORTANT: See type_list_push_front_t for usage.
     */
    template <typename List, typename T>
    struct type_list_push_front;

    /**
     * type is List with T inserted as first element.
     */
    template <typename ...Ts, typename T>
    struct type_list_push_front<type_list<Ts...>, T> {
        using type = type_list<T, Ts...>;
    };

    /**
     * type alias to List with T inserted as first element.
     */
    template <typename List, typename T>
    using type_list_push_front_t = typename type_list_push_front<List, T>::type;

    /**
     * Used in order to add a type at the end of the list.
     * IMPORTANT: See type_list_push_back_t for usage.
     */
    template <typename List, typename T>
    struct type_list_push_back;

    /**
     * type is List with T appended as last element.
     */
    template <typename ...Ts, typename T>
    struct type_list_push_back<type_list<Ts...>, T> {
        using type = type_list<Ts..., T>;
    };

    /**
     * type alias to List with T appended as last element.
     */
    template <typename List, typename T>
    using type_list_push_back_t = typename type_list_push_back<List, T>::type;

    /**
     * Used in order to extend a list by appending N copies of a type.
     * IMPORTANT: See type_list_extend_with_t for usage.
     */
    template <typename List, std::size_t N, typename T>
    struct type_list_extend_with;

    /**
     * Base case: when N == 0, the list is unchanged.
     */
    template <typename ...Ts, typename T>
    struct type_list_extend_with<type_list<Ts...>, 0ull, T> {
        using type = type_list<Ts...>;
    };

    /**
     * Recursively appends T and decrements N until reaching 0.
     */
    template <typename ...Ts, std::size_t N, typename T>
    struct type_list_extend_with<type_list<Ts...>, N, T> {
        static_assert(N > 0, "[tasy_type_list] static error: N must be greater than 0 in type_list_extend_with.");
        using type = typename type_list_extend_with<type_list<Ts..., T>, N - 1ull, T>::type;
    };

    /**
     * type alias to List extended with N copies of T appended at the end.
     */
    template <typename List, std::size_t N, typename T>
    using type_list_extend_with_t = typename type_list_extend_with<List, N, T>::type;

    /**
     * Used in order to get the type at index I in the list.
     * IMPORTANT: See type_list_at_t for usage.
     */
    template <typename List, std::size_t I>
    struct type_list_at {
        static_assert(I < type_list_size_v<List>, "[tasy_type_list] error: index out of bounds in type_list_at.");
        using type = void;
    };

    /**
     * Base case: index 0 refers to the head type.
     */
    template <typename T, typename ...Ts>
    struct type_list_at<type_list<T, Ts...>, 0> {
        using type = T;
    };

    /**
     * Recursively strips the head while decrementing I until I == 0.
     */
    template <typename T, typename ...Ts, std::size_t I>
    struct type_list_at<type_list<T, Ts...>, I> {
        using type = typename type_list_at<type_list<Ts...>, I - 1>::type;
    };

    /**
     * type alias to the type at index I in List.
     */
    template <typename List, std::size_t I>
    using type_list_at_t = typename type_list_at<List, I>::type;

    /**
     * Used in order to get the type at index I in a parameter pack.
     * IMPORTANT: See parameter_pack_at_t for usage.
     */
    template <std::size_t I, typename ...Ts>
    struct parameter_pack_at {
        static_assert(I < sizeof...(Ts), "[tasy_type_list] error: index out of bounds in parameter_pack_at.");
        using type = typename type_list_at<type_list<Ts...>, I>::type;
    };

    /**
     * type alias to the type at index I in the parameter pack Ts...
     */
    template <std::size_t I, typename ...Ts>
    using parameter_pack_at_t = typename parameter_pack_at<I, Ts...>::type;

    /**
     * Used in order to get the index of a type in the list.
     * If the type is not present, this triggers a static_assert.
     * IMPORTANT: See type_list_index_of_v for usage.
     */
    template <typename List, typename T>
    struct type_list_index_of : public std::integral_constant<std::size_t, type_list_size_v<List>> {
        static_assert(type_list_contains_v<T, List>, "[tasy_type_list] error: type not found in type_list_index_of.");
    };

    /**
     * Base case: if the head matches T, index is 0.
     */
    template <typename T, typename ...Ts>
    struct type_list_index_of<type_list<T, Ts...>, T>
        : public std::integral_constant<std::size_t, 0> { };

    /**
     * Recursive case: if head does not match, index is 1 + index in the tail.
     */
    template <typename T, typename U, typename ...Ts>
    struct type_list_index_of<type_list<T, Ts...>, U>
        : public std::integral_constant<std::size_t, 1 + type_list_index_of<type_list<Ts...>, U>::value> { };

    /**
     * gives the index of type T in List (0-based).
     */
    template <typename List, typename T>
    inline constexpr auto type_list_index_of_v = type_list_index_of<List, T>::value;
}

#endif