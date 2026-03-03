#ifndef TASY_VIEW_TRAITS_HPP
#define TASY_VIEW_TRAITS_HPP

#include <type_traits>
#include <cstddef>
#include <tuple>
#include <tasy_type_list.hpp>
#include <tasy_tuple.hpp>
#include <tasy_type_traits.hpp>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Esto es código a muy bajo nivel es muy posible que no lo necesites, para hacer operaciones con los iteradores de tasy
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * Este código permite guardar información adiccional que necesitan los iteradores dentro del mismo "iterador", reservando ciertos bits de este para flags internas
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
    template <typename Storage, typename ...View>
    struct view_traits;

    template <typename Storage>
    struct view_traits<Storage> {
        using type = view_traits;
        using storage_type = Storage;

        using const_storage_ref_t = std::reference_wrapper<const storage_type>;
        using mut_storage_ref_t = std::reference_wrapper<storage_type>;
        template <typename T>
        using is_const_accessible = std::disjunction<
            std::negation<std::is_reference<T>>,
            std::is_const<std::remove_reference_t<T>>
        >;
        template <typename T>
        inline static constexpr auto is_const_accessible_v = is_const_accessible<T>::value;
        template <typename T>
        using storage_ref_t = std::conditional_t<
            is_const_accessible_v<T>,
            const_storage_ref_t,
            mut_storage_ref_t
        >;


        template <typename T>
        using value_type_single_t = std::conditional_t<
            std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>, tasy::remove_cvref_t<T>
        >;
        template <typename T>
        using reference_type_single_t = std::conditional_t<
            std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>&, tasy::remove_cvref_t<T>&
        >;

        template <typename T>
        using pointer_type_single_t = std::conditional_t<
            is_const_accessible_v<T>, const tasy::remove_cvref_t<T>*, tasy::remove_cvref_t<T>*
        >;
        template <typename T>
        using deref_type_single_t = std::conditional_t<
            std::is_reference_v<T>, reference_type_single_t<T>, value_type_single_t<T>
        >;
        template <typename T>
        using deref_wrap_type_single_t = std::conditional_t<
            is_const_accessible_v<T>, std::reference_wrapper<const tasy::remove_cvref_t<T>>, std::reference_wrapper<tasy::remove_cvref_t<T>>
        >;

        
        using key_type = typename storage_type::container::key_t;
        using index_type = std::conditional_t<
            std::is_signed_v<typename storage_type::container::index_t>,
            typename storage_type::container::index_t,
            std::ptrdiff_t
        >;
        using difference_type = std::ptrdiff_t;
    };

    template <typename Storage, template <typename ...Ts> typename View, typename ...Ts>
    struct view_traits<Storage, View<Ts...>> : public view_traits<Storage> {
        using base_traits = typename view_traits<Storage>::type;
        using components_list = type_list<Ts...>;
        template <std::size_t I>
        using component_at_t = tasy::type_list_at_t<components_list, I>;

        using is_const_iterable = std::conjunction<typename base_traits::template is_const_accessible<Ts>...>;
        inline static constexpr auto is_const_iterable_v = is_const_iterable::value;

        using view_type = std::tuple<typename base_traits::template storage_ref_t<Ts>...>;
        // template <typename I>
        // using view_map_type = tasy::tuple_from_extension_t<type_list_size_v<components_list>, I>;

        using const_view = std::tuple<typename base_traits::template storage_ref_t<std::add_const_t<std::remove_reference_t<Ts>>>...>;
        using mut_view = std::tuple<typename base_traits::template storage_ref_t<std::add_lvalue_reference_t<std::remove_const_t<std::remove_reference_t<Ts>>>>...>;
        // static_assert(
        //     std::conjunction_v<
        //         std::is_const_v<std::unwrap_reference_t<std::tuple_element_t<0, const_view>>>...

        template <typename K>
        using pointer_type = std::tuple<const K *, typename base_traits::template pointer_type_single_t<Ts>...>;
        template <typename K>
        using deref_type = std::tuple<const K &, typename base_traits::template deref_type_single_t<Ts>...>;
        template <typename K>
        using deref_wrap_type = std::tuple<std::reference_wrapper<const K>, typename base_traits::template deref_wrap_type_single_t<Ts>...>;

        template <typename Iterator>
        struct const_iterator_error : public Iterator {
            static_assert(
                is_const_iterable_v,
                "static error: view_traits<Storage, View>::const_iterator is only available if all Ts are const or non-reference types"
            );
        };
        template <typename Iterator>
        using const_iterator = std::conditional_t<
            is_const_iterable_v,
            Iterator,
            const_iterator_error<Iterator>
        >;
    };
}

#endif
