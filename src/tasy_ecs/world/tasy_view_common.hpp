#ifndef TASY_VIEW_COMMON_HPP
#define TASY_VIEW_COMMON_HPP

#include <type_traits>
#include <utility>
#include <cstddef>
#include <tasy_error.hpp>
#include <tasy_type_traits.hpp>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí.
 * Ver tasy_world::iter_leading y tasy_world::iter
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */


namespace tasy {
    
    template <template <typename ...Ts> typename View, typename ...Ts>
    const auto &view_iterator_acquire_storage(const typename View<Ts...>::storage_type &storage) {
        return storage.acquire();
    }
    template <template <typename ...Ts> typename View, typename ...Ts>
    auto &view_iterator_acquire_storage(typename View<Ts...>::storage_type &storage) {
        return storage.acquire_mut();
    }

    template <template <typename ...Ts> typename View, std::size_t I, typename ...Ts>
    bool view_iterator_nonlading_single_ptr_ok(
        std::tuple_element_t<I + 1ull, typename View<Ts...>::iterator::pointer_type> &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::key_type &key
    ) {
        auto &&storage = std::get<I>(it.storages).get();
        const auto result = storage.template find_ok<
            tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
        >(key);
        if (result.has_value()) {
            destination = &result.value().get();
            return true;
        } else {
            destination = nullptr;
            return false;
        }
    }
    template <template <typename ...Ts> typename View, typename ...Ts, std::size_t ...Is>
    bool view_iterator_nonlading_gather_ptr_ok(
        typename View<Ts...>::iterator::pointer_type &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::key_type &key,
        std::index_sequence<Is...>
    ) {
        if ((true
            && ...
            && view_iterator_nonlading_single_ptr_ok<View, Is, Ts...>(std::get<Is + 1ull>(destination), it, key)
        )) {
            return true;
        } else {
            return false;
        }
    }
    template <template <typename ...Ts> typename View, std::size_t Leading, typename ...Ts>
    auto view_iterator_leading_single_ptr_ok(
        std::tuple_element_t<Leading + 1ull, typename View<Ts...>::iterator::pointer_type> &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::index_type index
    ) -> const typename View<Ts...>::iterator::key_type * {
        auto &&storage = std::get<Leading>(it.storages).get();
        auto &&container = view_iterator_acquire_storage<View, Ts...>(storage);
        const std::size_t i = std::size_t(index);
        if (i < storage.size()) tasy_likely {
            tasy::expect_always(i < storage.size());
            destination = &container.get_values().template at<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Leading, Ts...>>
            >(i);
            return &container.get_dense_to_index_vector().at(i);
        } else {
            tasy::debugbreak_fail_message(
                "error: attempt to access leading storage with out-of-bounds index in call to view_iterator_leading_single_ptr_ok<Leading, Ts...>()"
            );
            return nullptr;
        }
    }
    template <template <typename ...Ts> typename View, typename std::size_t Leading, typename ...Ts>
    auto view_iterator_gather_ptr_ok(
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::difference_type offset
    ) -> typename View<Ts...>::iterator::pointer_type {
        using iterator = typename View<Ts...>::iterator;
        using key_type = typename iterator::key_type;
        using index_type = typename iterator::index_type;
        using difference_type = typename iterator::difference_type;

        using pointer_type = typename iterator::pointer_type;
        const index_type index = difference_type(it.current_index) + offset;
        pointer_type result{};

        const key_type *key_ptr = view_iterator_leading_single_ptr_ok<View, Leading, Ts...>(std::get<Leading + 1ull>(result), it, index);
        if (view_iterator_nonlading_gather_ptr_ok<View, Ts...>(result, it, *key_ptr, tasy::make_index_sequence_offset<0ull, Leading>{})
            && view_iterator_nonlading_gather_ptr_ok<View, Ts...>(result, it, *key_ptr, tasy::make_index_sequence_offset<(Leading + 1ull), (sizeof...(Ts) - Leading - 1ull)>{})
        ) {
            std::get<0>(result) = key_ptr;
            return result;
        } else {
            std::get<0>(result) = nullptr;
            return result;
        }
    }

    template <template <typename ...Ts> typename View, std::size_t I, typename ...Ts>
    bool view_iterator_nonlading_single_ok(
        std::tuple_element_t<I + 1ull, typename View<Ts...>::iterator::deref_wrap_type> &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::key_type &key
    ) {
        auto &&storage = std::get<I>(it.storages).get();
        const auto result = storage.template find_ok<
            tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
        >(key);
        if (result.has_value()) {
            destination = result.value().get();
            return true;
        } else {
            return false;
        }
    }
    template <template <typename ...Ts> typename View, typename ...Ts, std::size_t ...Is>
    bool view_iterator_nonlading_gather_ok(
        typename View<Ts...>::iterator::deref_wrap_type &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::key_type &key,
        std::index_sequence<Is...>
    ) {
        if ((true
            && ...
            && view_iterator_nonlading_single_ok<View, Is, Ts...>(std::get<Is + 1ull>(destination), it, key)
        )) {
            return true;
        } else {
            return false;
        }
    }
    template <template <typename ...Ts> typename View, std::size_t Leading, typename ...Ts>
    auto view_iterator_leading_single_ok(
        std::tuple_element_t<Leading + 1ull, typename View<Ts...>::iterator::deref_wrap_type> &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::index_type index
    ) -> const typename View<Ts...>::iterator::key_type & {
        auto &&storage = std::get<Leading>(it.storages).get();
        auto &&container = view_iterator_acquire_storage<View, Ts...>(storage);
        const std::size_t i = std::size_t(index);
        if (i < storage.size()) tasy_likely {
            tasy::expect_always(i < storage.size());
            destination = container.get_values().template at<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Leading, Ts...>>
            >(i);
            return container.get_dense_to_index_vector().at(i);
        } else {
            tasy::debugbreak_fail_message(
                "error: attempt to access leading storage with out-of-bounds index in call to view_iterator_leading_single_ok<Leading, Ts...>()"
            );
            return View<Ts...>::iterator::invalid_key;
        }
    }
    template <template <typename ...Ts> typename View, typename std::size_t Leading, typename ...Ts>
    auto view_iterator_gather_wrap_ok(
        typename View<Ts...>::iterator::deref_wrap_type &destination,
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::difference_type offset
    ) -> void {
        using iterator = typename View<Ts...>::iterator;
        using key_type = typename iterator::key_type;
        using index_type = typename iterator::index_type;
        using difference_type = typename iterator::difference_type;

        const index_type index = difference_type(it.current_index) + offset;
        const key_type &key = view_iterator_leading_single_ok<View, Leading, Ts...>(std::get<Leading + 1ull>(destination), it, index);
        
        if (view_iterator_nonlading_gather_ok<View, Ts...>(destination, it, key, tasy::make_index_sequence_offset<0ull, Leading>{})
            && view_iterator_nonlading_gather_ok<View, Ts...>(destination, it, key, tasy::make_index_sequence_offset<(Leading + 1ull), (sizeof...(Ts) - Leading - 1ull)>{})
        ) {
            std::get<0>(destination) = std::cref(key);
        } else {
            std::get<0>(destination) = std::cref(iterator::invalid_key);
        }
    }
    template <template <typename ...Ts> typename View, typename std::size_t Leading, typename ...Ts, std::size_t ...Is>
    auto view_iterator_gather_ok(
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::difference_type offset,
        std::index_sequence<Is...>
    ) -> typename View<Ts...>::iterator::deref_type {
        using iterator = typename View<Ts...>::iterator;
        using deref_wrap_type = typename iterator::deref_wrap_type;
        deref_wrap_type wrapped_result{
            std::cref(iterator::invalid_key),
            std::ref(tasy::dangling_mut<tasy::remove_cvref_t<Ts>>())...
        };
        view_iterator_gather_wrap_ok<View, Leading, Ts...>(wrapped_result, it, offset);
        return std::make_tuple(
            std::cref(std::get<0>(wrapped_result)),
            (std::ref(std::get<Is + 1ull>(wrapped_result).get()))...
        );
    }
    template <template <typename ...Ts> typename View, typename std::size_t Leading, typename ...Ts>
    auto view_iterator_gather_ok(
        const typename View<Ts...>::iterator &it,
        const typename View<Ts...>::iterator::difference_type offset
    ) -> typename View<Ts...>::iterator::deref_type {
        return view_iterator_gather_ok<View, Leading, Ts...>(it, offset, std::index_sequence_for<Ts...>{});
    }

    template <template <typename ...Ts> typename View, typename ...Ts, std::size_t ...Is>
    auto view_iterator_mut_storages_seq(
        const typename View<Ts...>::iterator &it,
        std::index_sequence<Is...>
    ) -> std::array<std::reference_wrapper<const typename View<Ts...>::storage_type>, sizeof...(Ts)>{
        return {std::cref(std::get<Is>(it.storages))...};
    }
    template <template <typename ...Ts> typename View, typename ...Ts>
    auto view_iterator_mut_storages(
        const typename View<Ts...>::iterator &it
    ) -> std::array<std::reference_wrapper<const typename View<Ts...>::storage_type>, sizeof...(Ts)> {
        return view_iterator_mut_storages_seq<View, Ts...>(it, std::index_sequence_for<Ts...>{});
    }

    template <template <typename ...Ts> typename View, typename ...Ts, std::size_t ...Is>
    auto view_iterator_storages_seq(
        const typename View<Ts...>::const_iterator &it,
        std::index_sequence<Is...>
    ) -> std::array<std::reference_wrapper<const typename View<Ts...>::storage_type>, sizeof...(Ts)>{
        return {std::cref(std::get<Is>(it.storages))...};
    }
    template <template <typename ...Ts> typename View, typename ...Ts>
    auto view_iterator_storages(
        const typename View<Ts...>::const_iterator &it
    ) -> std::array<std::reference_wrapper<const typename View<Ts...>::storage_type>, sizeof...(Ts)> {
        return view_iterator_storages_seq<View, Ts...>(it, std::index_sequence_for<Ts...>{});
    }
}

#endif
