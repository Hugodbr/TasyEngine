#ifndef TASY_VIEW_TRAITS_HPP
#define TASY_VIEW_TRAITS_HPP

#include <type_traits>
#include <tasy_type_list.hpp>
#include <tasy_type_traits.hpp>

namespace tasy {
    template <typename Storage, typename ...View>
    struct view_traits;

    template <typename Storage>
    struct view_traits<Storage> {
        template <typename T>
        using storage_ref_t = std::conditional_t<
            std::is_const_v<std::remove_reference_t<T>>,
            std::reference_wrapper<const Storage>,
            std::reference_wrapper<Storage>
        >;

        template <typename T>
        using is_const_accessible = std::disjunction<
            std::negation<std::is_reference<T>>,
            std::is_const<std::remove_reference_t<T>>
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
            std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>*, tasy::remove_cvref_t<T>*
        >;
        template <typename T>
        using deref_type_single_t = std::conditional_t<
            std::is_reference_v<T>, reference_type_single_t<T>, value_type_single_t<T>
        >;

        using key_type = typename Storage::container::key_t;
        using index_type = std::conditional_t<
            std::is_signed_v<typename Storage::container::index_t>,
            typename Storage::container::index_t,
            std::ptrdiff_t
        >;
        using difference_type = std::ptrdiff_t;
    };

    template <typename Storage, template <typename ...Ts> typename View, typename ...Ts>
    struct view_traits<Storage, View<Ts...>> : public view_traits<Storage> {
        using components_list = type_list<Ts...>;
        using is_const_iterable = std::conjunction<typename view_traits<Storage>::template is_const_accessible<Ts>...>;
        inline static constexpr auto is_const_iterable_v = is_const_iterable::value;

        using view_type = std::tuple<typename view_traits<Storage>::template storage_ref_t<Ts>...>;

        template <typename K>
        using pointer_type = std::tuple<const K *, typename view_traits<Storage>::template pointer_type_single_t<Ts>...>;
        template <typename K>
        using deref_type = std::tuple<const K &, typename view_traits<Storage>::template deref_type_single_t<Ts>...>;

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
