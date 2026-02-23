#ifndef TASY_VIEW_HPP
#define TASY_VIEW_HPP

namespace tasy {
        // template <typename ...Ts>
        // struct view {
        //     using world_ref = std::conditional_t<
        //         std::conjunction_v<std::is_const<Ts>...>,
        //         const world&,
        //         world&
        //     >;
        //     world_ref w;
        //     std::tuple<std::pair<component_id, std::type_identity<Ts>>...> components;
        //     struct iterator {
        //         using storages_ref = std::tuple<
        //             std::conditional_t<
        //                 std::is_const_v<Ts>,
        //                 std::reference_wrapper<const storage>,
        //                 std::reference_wrapper<storage>
        //             >...
        //         >;
        //         using value_type = std::tuple<
        //             const entity *,
        //             std::conditional_t<
        //                 std::is_reference_v<Ts>,
        //                 std::reference_wrapper<std::remove_reference_t<Ts>>,
        //                 Ts
        //             >...
        //         >;
        //         // XXX: NOT THREAD SAFE.
        //         storages_ref storages;
        //         // tasy::component_id leading_component;
        //         value_type current_value;

        //         value_type *operator->() const;
        //         value_type operator*() const;
        //         value_type operator[](std::ptrdiff_t) const;
        //         iterator& operator++();
        //         iterator operator++(int);
        //         iterator& operator--();
        //         iterator operator--(int);
        //         iterator& operator+=(std::ptrdiff_t);
        //         iterator& operator-=(std::ptrdiff_t);
        //         bool operator==(const iterator &other) const;
        //         bool operator!=(const iterator &other) const;
        //         auto operator<=>(const iterator &other) const {
        //             return std::get<0>(current_value) <=> std::get<0>(other.current_value);
        //         }
        //         friend int operator-(const iterator &a, const iterator &b) {
        //             (void)a;
        //             (void)b;
        //             // FIXME
        //             // return std::get<0>(a.current_value).get().raw() - std::get<0>(b.current_value).get().raw();
        //             tasy::unimplemented_fail(
        //                 "operator- for world::view::iterator is not implemented yet. This is required for the iterator to be a random access iterator."
        //             );
        //         }
        //         friend iterator operator+(iterator it, std::ptrdiff_t offset) {
        //             it += offset;
        //             return it;
        //         }
        //         friend iterator operator-(iterator it, std::ptrdiff_t offset) {
        //             it -= offset;
        //             return it;
        //         }
        //         friend iterator operator+(std::ptrdiff_t offset, iterator it) {
        //             it += offset;
        //             return it;
        //         }
        //     };

        //     iterator begin();
        //     iterator end();
        // };
    }

#endif
