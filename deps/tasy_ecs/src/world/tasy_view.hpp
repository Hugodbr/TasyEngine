#ifndef TASY_VIEW_HPP
#define TASY_VIEW_HPP

#include <array>
#include "tasy_view_traits.hpp"
#include "tasy_storage.hpp"

namespace tasy {
    template <typename... Ts>
    struct view {
        using traits = view_traits<storage, view>;
        using view_type = typename traits::view_type;
        view_type storages;
        struct iterator {
            using index_type = typename traits::index_type;
            using key_type = typename traits::key_type;
            using difference_type = typename traits::difference_type;
            inline static constexpr key_type invalid{
                storage::container::UNUSED
            };
            
            using pointer_type = typename traits::template pointer_type<key_type>;
            using deref_type = typename traits::template deref_type<key_type>;
            using deref_wrap_type = typename traits::template deref_wrap_type<key_type>;
            

            view_type storages;
            index_type current_index;
            std::size_t leading_storage;

            pointer_type operator->() const;
            deref_type operator*() const;
            deref_type operator[](difference_type) const;
            iterator& operator++();
            iterator operator++(int);
            iterator& operator--();
            iterator operator--(int);
            iterator& operator+=(difference_type);
            iterator& operator-=(difference_type);
            bool operator==(const iterator &other) const;
            bool operator!=(const iterator &other) const;
            auto operator<=>(const iterator &other) const {
                return current_index <=> other.current_index;
            }
            friend difference_type operator-(const iterator &a, const iterator &b) {
                return difference_type{a.current_index} - difference_type{b.current_index};
            }
            friend iterator operator+(iterator it, difference_type offset) {
                it += offset;
                return it;
            }
            friend iterator operator-(iterator it, difference_type offset) {
                it -= offset;
                return it;
            }
            friend iterator operator+(difference_type offset, iterator it) {
                it += offset;
                return it;
            }
        };

        using const_iterator = typename traits::template const_iterator<iterator>;
        iterator begin();
        iterator end();
        const_iterator begin() const;
        const_iterator end() const;
    };

    template <typename ...Ts, std::size_t ...Is>
    auto view_iterator_storage_array(const typename view<Ts...>::iterator &it, std::index_sequence<Is...>) {
        using const_storage_ref = typename view<Ts...>::traits::const_storage_ref_t;
        return std::array<const_storage_ref, sizeof...(Ts)>{std::cref(std::get<Is>(it.storages).get())...};
    }
    template <typename ...Ts>
    auto view_iterator_storage_array(const typename view<Ts...>::iterator &it) {
        return view_iterator_storage_array<Ts...>(it, std::index_sequence_for<Ts...>{});
    }

    template <std::size_t I, typename ...Ts>
    auto view_iterator_split_select(const typename view<Ts...>::iterator &it) {
        using traits = typename view<Ts...>::traits;
        typename traits::storage_type dangling{};
        if constexpr (traits::template is_const_accessible_v<typename traits::template component_at_t<I>>) {
            return std::get<I>(it.storages);
        } else {
            return std::cref(dangling);
        }
    }
    template <std::size_t I, typename ...Ts>
    auto view_iterator_split_select_mut(const typename view<Ts...>::iterator &it) {
        using traits = typename view<Ts...>::traits;
        typename traits::storage_type dangling{};
        if constexpr (traits::template is_const_accessible_v<typename traits::template component_at_t<I>>) {
            return std::ref(dangling);
        } else {
            return std::get<I>(it.storages);
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    auto view_iterator_split(const typename view<Ts...>::iterator &it, std::index_sequence<Is...>) -> 
    std::pair<
        typename view<Ts...>::traits::mut_view,
        typename view<Ts...>::traits::const_view
    > {
        using traits = typename view<Ts...>::traits;
        using mut_view = traits::mut_view;
        using const_view = traits::const_view;
        static_assert(
            std::conjunction_v<
                std::is_const<std::remove_reference_t<std::unwrap_reference_t<std::tuple_element_t<Is, const_view>>>>...
            >   ,
            "fatal error: "
        );
        static_assert(
            std::conjunction_v<
                std::negation<std::is_const<std::remove_reference_t<std::unwrap_reference_t<std::tuple_element_t<Is, mut_view>>>>>...
            >,
            "fatal error: "
        );
        static_assert(
            std::conjunction_v<
                std::is_same<
                    std::bool_constant<std::is_const_v<std::remove_reference_t<std::unwrap_reference_t<std::tuple_element_t<Is, decltype(it.storages)>>>>>,
                    std::bool_constant<traits::template is_const_accessible_v<typename traits::template component_at_t<Is>>>
                >...
            >,
            "fatal error: "
        );


        return std::make_pair(
            std::make_tuple(view_iterator_split_select_mut<Is, Ts...>(it)...),
            std::make_tuple(view_iterator_split_select<Is, Ts...>(it)...)
        );
    }
    template <typename ...Ts>
    auto view_iterator_split(const typename view<Ts...>::iterator &it) {
        return view_iterator_split<Ts...>(it, std::index_sequence_for<Ts...>{});
    }
    template <typename ...Ts, std::size_t ...Is>
    auto view_iterator_split_array(const typename view<Ts...>::iterator &it, std::index_sequence<Is...>) {
        using mut_storage_ref = typename view<Ts...>::traits::mut_storage_ref_t;
        using const_storage_ref = typename view<Ts...>::traits::const_storage_ref_t;
        auto split = view_iterator_split<Ts...>(it);
        return std::make_pair(
            std::array<mut_storage_ref, sizeof...(Ts)>{std::get<Is>(split.first)...},
            std::array<const_storage_ref, sizeof...(Ts)>{std::get<Is>(split.second)...}
        );
    }
    template <typename ...Ts>
    auto view_iterator_split_array(const typename view<Ts...>::iterator &it) {
        return view_iterator_split_array<Ts...>(it, std::index_sequence_for<Ts...>{});
    }
    template <typename T, typename ...Ts>
    auto view_iterator_storage_at(const auto &split, const std::size_t index) {
        using traits = typename view<Ts...>::traits;
        if constexpr (traits::template is_const_accessible_v<T>) {
            return split.second.at(index);
        } else {
            return split.first.at(index);
        }
    }

    template <std::size_t I, typename ...Ts>
    std::optional<std::reference_wrapper<const typename view<Ts...>::iterator::key_type>> view_iterator_leading_storage_key_single_at(
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        if (I == it.leading_storage) {
            return std::cref(view_iterator_storage_at<tasy::parameter_pack_at_t<I, Ts...>, Ts...>(split, I).get().components.get_dense_to_index_vector().at(index));
        } else {
            return std::nullopt;
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    const typename view<Ts...>::iterator::key_type &view_iterator_leading_storage_key_at(
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index,
        std::index_sequence<Is...>
    ) {
        std::optional<std::reference_wrapper<const typename view<Ts...>::iterator::key_type>> result{};
        ((result = view_iterator_leading_storage_key_single_at<Is, Ts...>(split, it, index)) || ...);
        return result.value().get();
    }
    template <typename ...Ts>
    const typename view<Ts...>::iterator::key_type &view_iterator_leading_storage_key_at(
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        return view_iterator_leading_storage_key_at<Ts...>(split, it, index, std::index_sequence_for<Ts...>{});
    }

    template <std::size_t I, typename ...Ts>
    void view_iterator_leading_single_at(
        auto &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        if (I == it.leading_storage) {
            auto &&storage = view_iterator_storage_at<tasy::parameter_pack_at_t<I, Ts...>, Ts...>(split, I);
            destination = storage.get().components.get_values().template at<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
            >(index);
        }
    }
    template <std::size_t I, typename ...Ts>
    void view_iterator_leading_single_ptr_at(
        auto &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        if (I == it.leading_storage) {
            auto &&storage = view_iterator_storage_at<tasy::parameter_pack_at_t<I, Ts...>, Ts...>(split, I);
            destination = &storage.get().components.get_values().template at<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
            >(index);
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    void view_iterator_leading_at(
        typename view<Ts...>::iterator::deref_wrap_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index,
        std::index_sequence<Is...>
    ) {
        (view_iterator_leading_single_at<Is, Ts...>(std::get<Is + 1ull>(destination), split, it, index), ...);
    }
    template <typename ...Ts, std::size_t ...Is>
    void view_iterator_leading_ptr_at(
        typename view<Ts...>::iterator::pointer_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index,
        std::index_sequence<Is...>
    ) {
        (view_iterator_leading_single_ptr_at<Is, Ts...>(std::get<Is + 1ull>(destination), split, it, index), ...);
    }
    template <typename ...Ts>
    void view_iterator_leading_at(
        typename view<Ts...>::iterator::deref_wrap_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        view_iterator_leading_at<Ts...>(destination, split, it, index, std::index_sequence_for<Ts...>{});
    }
    template <typename ...Ts>
    void view_iterator_leading_ptr_at(
        typename view<Ts...>::iterator::pointer_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::index_type index
    ) {
        view_iterator_leading_ptr_at<Ts...>(destination, split, it, index, std::index_sequence_for<Ts...>{});
    }
    template <std::size_t I, typename ...Ts>
    bool view_iterator_nonleading_single_at(
        auto &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key
    ) {
        if (I != it.leading_storage) {
            auto &&storage = view_iterator_storage_at<tasy::parameter_pack_at_t<I, Ts...>, Ts...>(split, I).get();
            auto result = storage.template find_ok<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
            >(key);
            if (result.has_value()) {
                destination = result.value();
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
    template <std::size_t I, typename ...Ts>
    bool view_iterator_nonleading_single_ptr_at(
        auto &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key
    ) {
        if (I != it.leading_storage) {
            auto &&storage = view_iterator_storage_at<tasy::parameter_pack_at_t<I, Ts...>, Ts...>(split, I).get();
            auto result = storage.template find_ok<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<I, Ts...>>
            >(key);
            if (result.has_value()) {
                destination = &result.value().get();
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    bool view_iterator_nonleading_at(
        typename view<Ts...>::iterator::deref_wrap_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key,
        std::index_sequence<Is...>
    ) {
        if ((true && ... && view_iterator_nonleading_single_at<Is, Ts...>(std::get<Is + 1ull>(destination), split, it, key))) {
            return true;
        } else {
            return false;
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    bool view_iterator_nonleading_ptr_at(
        typename view<Ts...>::iterator::pointer_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key,
        std::index_sequence<Is...>
    ) {
        if ((true && ... && view_iterator_nonleading_single_ptr_at<Is, Ts...>(std::get<Is + 1ull>(destination), split, it, key))) {
            return true;
        } else {
            return false;
        }
    }
    template <typename ...Ts>
    bool view_iterator_nonleading_at(
        typename view<Ts...>::iterator::deref_wrap_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key
    ) {
        return view_iterator_nonleading_at<Ts...>(destination, split, it, key, std::index_sequence_for<Ts...>{});
    }
    template <typename ...Ts>
    bool view_iterator_nonleading_ptr_at(
        typename view<Ts...>::iterator::pointer_type &destination,
        const auto &split,
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::key_type &key
    ) {
        return view_iterator_nonleading_ptr_at<Ts...>(destination, split, it, key, std::index_sequence_for<Ts...>{});
    }

    template <typename... Ts, std::size_t... Is>
    auto view_iterator_at_ptr_ok(
        const typename view<Ts...>::iterator &it,
        std::ptrdiff_t offset,
        std::index_sequence<Is...>
    ) -> typename view<Ts...>::iterator::pointer_type {
        using iterator = typename view<Ts...>::iterator;
        const auto split = view_iterator_split_array<Ts...>(it);
        const typename iterator::index_type index =
            std::ptrdiff_t(it.current_index) + offset;

        // TODO: provide API into inner storage (container)
        const typename iterator::key_type *key_ptr = &view_iterator_leading_storage_key_at<Ts...>(split, it, index);        
        typename view<Ts...>::iterator::pointer_type result{};
        view_iterator_leading_ptr_at<Ts...>(result, split, it, index);
        if (view_iterator_nonleading_ptr_at<Ts...>(result, split, it, *key_ptr)) {
            std::get<0>(result) = key_ptr;
            return result;
        } else {
            std::get<0>(result) = nullptr;
            return result;
        }
    }
    template <typename ...Ts, std::size_t ...Is>
    auto view_iterator_at_ok(
        const typename view<Ts...>::iterator &it,
        const std::ptrdiff_t offset,
        std::index_sequence<Is...>
    ) -> typename view<Ts...>::iterator::deref_type {
        using iterator = typename view<Ts...>::iterator;
        const auto split = view_iterator_split_array<Ts...>(it);
        const typename iterator::index_type index =
            std::ptrdiff_t(it.current_index) + offset;
        
        const typename iterator::key_type &key = view_iterator_leading_storage_key_at<Ts...>(split, it, index);
        std::tuple<
            tasy::remove_cvref_t<tasy::parameter_pack_at_t<Is, Ts...>>...
        > dangling{};
        typename view<Ts...>::iterator::deref_wrap_type result{
            std::cref(view<Ts...>::iterator::invalid),
            (std::ref(std::get<Is>(dangling)))...
        };
        view_iterator_leading_at<Ts...>(result, split, it, index);
        if (view_iterator_nonleading_at<Ts...>(result, split, it, key)) {
            return std::make_tuple(
                std::cref(key),
                (std::ref(std::get<Is + 1ull>(result).get()))...
            );
        } else {
            return std::make_tuple(
                std::cref(view<Ts...>::iterator::invalid),
                (std::ref(std::get<Is + 1ull>(result).get()))...
            );
        }
    }
    template <typename ...Ts>
    auto view_iterator_at_ptr_ok(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::pointer_type {
        return view_iterator_at_ptr_ok<Ts...>(it, offset, std::index_sequence_for<Ts...>{});
    }
    template <typename ...Ts>
    auto view_iterator_at_ok(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::deref_type {
        return view_iterator_at_ok<Ts...>(it, offset, std::index_sequence_for<Ts...>{});
    }
    template <typename ...Ts>
    auto view_iterator_at(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::deref_type {
        auto result = view_iterator_at_ok<Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != view<Ts...>::iterator::invalid,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_at<Ts...>()"
        );
        return result;
    }
    template <typename ...Ts>
    auto view_iterator_at_ptr(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::pointer_type {
        auto result = view_iterator_at_ptr_ok<Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != nullptr,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_at_ptr<Ts...>()"
        );
        return result;
    }

    
    template <typename ...Ts>
    inline view<Ts...>::iterator::pointer_type view<Ts...>::iterator::operator->() const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator->() is not defined for empty component list");
        return view_iterator_at_ptr<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator::deref_type view<Ts...>::iterator::operator*() const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator*() is not defined for empty component list");
        return view_iterator_at<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator::deref_type view<Ts...>::iterator::operator[](difference_type offset) const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator[]() is not defined for empty component list");
        return view_iterator_at<Ts...>(*this, offset);
    }


    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator++() {
        (*this) += 1;
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::iterator::operator++(int) {
        iterator old = *this;
        (*this) += 1;
        return old;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator--() {
        (*this) -= 1;
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::iterator::operator--(int) {
        iterator old = *this;
        (*this) -= 1;
        return old;
    }

    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator+=(difference_type offset) {
        current_index += offset;
        bool dereferenciable = false;
        if (offset > 0) {
            const index_type end = view_iterator_storage_array<Ts...>(*this).at(leading_storage).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    ++current_index;
                } else {
                    break;
                }
            };
        } else if (offset < 0) {
            const index_type begin = 0;
            while (current_index > begin) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    --current_index;
                } else {
                    break;
                }
            };
        }
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator-=(difference_type offset) {
        current_index -= offset;
        bool dereferenciable = false;
        if (offset < 0) {
            const index_type end = view_iterator_storage_array<Ts...>(*this).at(leading_storage).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    ++current_index;
                } else {
                    break;
                }
            };
        } else if (offset > 0) {
            const index_type begin = 0;
            while (current_index > begin) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    --current_index;
                } else {
                    break;
                }
            };
        }
        return *this;
    }


    template <typename ...Ts>
    inline bool view<Ts...>::iterator::operator==(const iterator &other) const {
        return current_index == other.current_index;
    }
    template <typename ...Ts>
    inline bool view<Ts...>::iterator::operator!=(const iterator &other) const {
        return !(*this == other);
    }

    template<typename ...Ts, std::size_t ...Is>
    std::size_t view_get_leading_storage(const view<Ts...> &v, std::index_sequence<Is...>) {
        const std::array<std::size_t, sizeof...(Ts)> sizes{std::get<Is>(v.storages).get().size()...};
        return std::min_element(sizes.begin(), sizes.end()) - sizes.begin();
    }
    template<typename ...Ts>
    std::size_t view_get_leading_storage(const view<Ts...> &v) {
        return view_get_leading_storage<Ts...>(v, std::index_sequence_for<Ts...>{});
    }
    template<typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::begin() {
        iterator result{storages, typename iterator::index_type{0ll}, view_get_leading_storage<Ts...>(*this)};
        
        const typename iterator::index_type end = view_iterator_storage_array<Ts...>(result).at(result.leading_storage).get().size();
        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename iterator::key_type *>(
                view_iterator_at_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template<typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::end() {
        iterator end{
            storages,
            typename iterator::index_type{0ll},
            view_get_leading_storage<Ts...>(*this)
        };
        end.current_index = view_iterator_storage_array<Ts...>(end).at(end.leading_storage).get().size();
        return end;
    }
    
    template <typename... Ts>
    inline typename view<Ts...>::const_iterator view<Ts...>::begin() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view<Ts...>::begin() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator result{storages, typename const_iterator::index_type{0ll}, view_get_leading_storage<Ts...>(*this)};
        const typename const_iterator::index_type end = view_iterator_storage_array<Ts...>(result).at(result.leading_storage).get().size();
        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename const_iterator::key_type *>(
                view_iterator_at_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = std::get<const typename const_iterator::key_type *>(
                    view_iterator_at_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template <typename... Ts>
    inline typename view<Ts...>::const_iterator view<Ts...>::end() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view<Ts...>::end() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator end{
            storages,
            typename const_iterator::index_type{0ll},
            view_get_leading_storage<Ts...>(*this)
        };
        end.current_index = view_iterator_storage_array<Ts...>(end).at(end.leading_storage).get().size();
        return end;
    }
}

#endif
