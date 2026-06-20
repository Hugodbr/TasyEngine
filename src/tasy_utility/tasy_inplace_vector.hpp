#ifndef TASY_INPLACE_VECTOR_HPP
#define TASY_INPLACE_VECTOR_HPP

#include <cstddef>
#include <utility>
#include <type_traits>
#include <span>
#include <array>
#include <new>
#include <memory>
#include <initializer_list>
#include "tasy_type_traits.hpp"
#include "tasy_error.hpp"

namespace tasy {
    template <
        typename T,
        std::size_t capacity,
        std::align_val_t alignment = static_cast<std::align_val_t>(alignof(T)),
        typename = void
    >
    struct aligned_storage;

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    struct aligned_storage<T, capacity, alignment, std::enable_if_t<std::is_empty_v<T>>> {
        using value_type = T;
        using size_type = std::size_t;
        using alignment_type = std::align_val_t;

        using size_value_t = std::integral_constant<size_type, capacity>;
        using alignment_value_t = std::integral_constant<alignment_type, alignment>;

        inline static constexpr auto capacity_v = size_value_t::value;
        inline static constexpr auto alignment_v = alignment_value_t::value;

        static inline T &singleton{tasy::make_uninit_static_mut<T>()};
        static inline constexpr std::size_t size() noexcept {
            return 0u;
        }

        inline constexpr T* data_mut() noexcept {
            return std::addressof(singleton);
        }
        inline constexpr const T* data() const noexcept {
            return std::addressof(singleton);
        }

        inline constexpr T& at_mut(const std::size_t idx) noexcept {
            (void)idx;
            return singleton;
        }
        inline constexpr const T& at(const std::size_t idx) const noexcept {
            (void)idx;
            return singleton;
        }
    };


    template<typename T, std::size_t capacity, std::align_val_t alignment>
    struct aligned_storage<T, capacity, alignment, std::enable_if_t<std::is_trivially_default_constructible_v<T>>> {
        using value_type = T;
        using size_type = std::size_t;
        using alignment_type = std::align_val_t;

        using size_value_t = std::integral_constant<size_type, capacity>;
        using alignment_value_t = std::integral_constant<alignment_type, alignment>;

        inline static constexpr auto capacity_v = size_value_t::value;
        inline static constexpr auto alignment_v = alignment_value_t::value;

        alignas(static_cast<std::size_t>(alignment_v)) std::array<value_type, capacity_v> buffer;

        static inline constexpr std::size_t size() noexcept {
            return capacity_v;
        }

        inline constexpr value_type* data_mut() noexcept {
            return buffer.data();
        }

        inline constexpr const value_type* data() const noexcept {
            return buffer.data();
        }

        inline constexpr value_type& at_mut(const std::size_t idx) noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "[tasy_inplace_vector] Index out of bounds in aligned_storage::at_mut().");
            return (data_mut())[idx];
        }

        inline constexpr const value_type& at(const std::size_t idx) const noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "[tasy_inplace_vector] Index out of bounds in aligned_storage::at().");
            return (data())[idx];
        }
    };

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    struct aligned_storage<T, capacity, alignment, std::enable_if_t<!std::is_trivially_default_constructible_v<T>>> {
        using value_type = T;
        using size_type = std::size_t;
        using alignment_type = std::align_val_t;

        using size_value_t = std::integral_constant<size_type, capacity>;
        using alignment_value_t = std::integral_constant<alignment_type, alignment>;

        inline static constexpr auto capacity_v = size_value_t::value;
        inline static constexpr auto alignment_v = alignment_value_t::value;

        
        tasy::uninit_t<value_type, capacity_v, alignment_v> buffer;

        static inline constexpr std::size_t size() noexcept {
            return capacity_v;
        }

        inline value_type* data_mut() noexcept {
            return buffer.ptr_mut();
        }

        inline const value_type* data() const noexcept {
            return buffer.ptr();
        }

        inline value_type& at_mut(const std::size_t idx) noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "[tasy_inplace_vector] Index out of bounds in aligned_storage::at_mut().");
            return (data_mut())[idx];
        }

        inline const value_type& at(const std::size_t idx) const noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "[tasy_inplace_vector] Index out of bounds in aligned_storage::at().");
            return (data())[idx];
        }
    };

    
    template<typename T, std::size_t capacity, std::align_val_t alignment = std::align_val_t(alignof(T))>
    struct inplace_vector {
        using storage_type = tasy::aligned_storage<T, capacity, alignment>;
        using value_type = typename storage_type::value_type;
        using capacity_type = typename storage_type::size_type;
        using alignment_type = typename storage_type::alignment_type;

        using capacity_value_t = typename storage_type::size_value_t;
        using alignment_value_t = typename storage_type::alignment_value_t;

        inline static constexpr auto capacity_v = storage_type::capacity_v;
        inline static constexpr auto alignment_v = storage_type::alignment_v;

        using iterator = T *;
        using const_iterator = const T *;
        
        
        using size_type = typename tasy::uint_value_t<capacity_v>::least;
        size_type used;
        tasy_no_unique_address storage_type values;


        inline constexpr inplace_vector() = default;
        inline explicit constexpr inplace_vector(size_type initial_size, const value_type& default_value);
        inline explicit constexpr inplace_vector(std::span<const value_type> initial_values);
        inline constexpr inplace_vector(std::initializer_list<value_type> init_list);

        inline constexpr inplace_vector(const inplace_vector& other) = default;
        inline constexpr inplace_vector& operator=(const inplace_vector& other) = default;
        inline constexpr inplace_vector(inplace_vector&& other) = default;
        inline constexpr inplace_vector& operator=(inplace_vector&& other) = default;

        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector(const inplace_vector<T, other_capacity, other_alignment>& other);
        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector& operator=(const inplace_vector<T, other_capacity, other_alignment>& other);
        
        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector(inplace_vector<T, other_capacity, other_alignment>&& other) requires (std::is_trivially_move_constructible_v<value_type>);
        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector& operator=(inplace_vector<T, other_capacity, other_alignment>&& other) requires (std::is_trivially_move_assignable_v<value_type>);
        
        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector(inplace_vector<T, other_capacity, other_alignment>&& other) requires (!std::is_trivially_move_constructible_v<value_type>);
        template <std::size_t other_capacity, std::align_val_t other_alignment>
        inline constexpr inplace_vector& operator=(inplace_vector<T, other_capacity, other_alignment>&& other) requires (!std::is_trivially_move_assignable_v<value_type>);


        inline constexpr ~inplace_vector() = default;
        inline constexpr ~inplace_vector() requires (!std::is_trivially_destructible_v<T>);

        inline constexpr capacity_type capacity() noexcept;
        inline constexpr size_type size() const noexcept;
        inline constexpr std::size_t size_as() const noexcept;
        inline constexpr bool empty() const noexcept;

        inline constexpr storage_type& storage_mut() noexcept;
        inline constexpr const storage_type& storage() const noexcept;

        inline constexpr T* data_mut() noexcept;
        inline constexpr const T* data() const noexcept;

        inline constexpr T& at_mut(std::size_t idx) noexcept;
        inline constexpr const T& at(std::size_t idx) const noexcept;
        inline constexpr T& operator[](std::size_t idx) noexcept;
        inline constexpr const T& operator[](std::size_t idx) const noexcept;

        inline constexpr void reserve_exact(const capacity_type additional_capacity);
        inline constexpr void reserve(const capacity_type additional_capacity);
        inline constexpr void shrink_exact(const capacity_type new_capacity);
        inline constexpr void shrink(const capacity_type new_capacity);
        inline constexpr void shrink_to_fit();

        inline constexpr void push(const value_type& value);
        inline constexpr void push(value_type&& value);
        template <typename... Args>
        inline constexpr void emplace(Args&&... args);

        inline constexpr void pop();
        inline constexpr void swap_last_pop(size_type idx);

        inline constexpr void extend_with(size_type count, const value_type& value);
        inline constexpr void extend_from_span(std::span<const value_type> span);
        inline constexpr void truncate(size_type new_size);
        inline constexpr void clear();
        inline constexpr void destroy();

        inline constexpr value_type& front_mut() noexcept;
        inline constexpr const value_type& front() const noexcept;
        inline constexpr value_type& back_mut() noexcept;
        inline constexpr const value_type& back() const noexcept;

        inline constexpr iterator begin();
        inline constexpr iterator end();

        inline constexpr const_iterator begin() const;
        inline constexpr const_iterator end() const;
    };

    template <typename T, std::size_t capacity, std::align_val_t alignment = static_cast<std::align_val_t>(alignof(T))>
    inline constexpr inplace_vector<T, capacity, alignment> make_inplace_vector();
} // namespace tasy

// ===== out-of-line definitions =====

namespace tasy {
    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(const size_type initial_size, const value_type& default_value)
        : used{0u}, values{} {
        extend_with(initial_size, default_value);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(std::span<const value_type> initial_values)
        : used{0u}, values{} {
        extend_from_span(initial_values);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(std::initializer_list<value_type> init_list)
        : used{0u}, values{} {
        const std::size_t init_size = init_list.size();
        tasy::debugbreak_fail_unless(init_size <= capacity(), "[tasy_inplace_vector] Initializer list size exceeds inplace_vector capacity");
        std::size_t i = 0;
        for (const value_type& value : init_list) {
            std::construct_at(std::addressof(storage_mut().at_mut(static_cast<size_type>(i))), value);
            ++i;
        }
        used = static_cast<size_type>(init_size);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(const inplace_vector<T, other_capacity, other_alignment> &other)
        : used{0u}, values{} {
        reserve_exact(other.size());
        for (size_type i = 0; i < other.size(); ++i) {
            const value_type &value = other.at(i);
            std::construct_at(std::addressof(storage_mut().at_mut(i)), value);
        }
        used = other.size();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment> &
    inplace_vector<T, capacity, alignment>::operator=(const inplace_vector<T, other_capacity, other_alignment> &other) {
        if (this != std::addressof(other)) {
            destroy();
            reserve_exact(other.size());
            for (size_type i = 0; i < other.size(); ++i) {
                const value_type &value = other.at(i);
                std::construct_at(std::addressof(storage_mut().at_mut(i)), value);
            }
            used = other.size();
        }
        return *this;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(inplace_vector<T, other_capacity, other_alignment> &&other)
        requires (std::is_trivially_move_constructible_v<value_type>) : used{0u}, values{} {
        reserve_exact(other.size());
        for (size_type i = 0; i < other.size(); ++i) {
            value_type &value = other.at_mut(i);
            std::construct_at(std::addressof(storage_mut().at_mut(i)), std::move(value));
        }
        used = std::exchange(other.used, 0u);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment> &
    inplace_vector<T, capacity, alignment>::operator=(inplace_vector<T, other_capacity, other_alignment> &&other)
        requires (std::is_trivially_move_assignable_v<value_type>) {
        if (this != std::addressof(other)) {
            destroy();
            reserve_exact(other.size());
            for (size_type i = 0; i < other.size(); ++i) {
                value_type &value = other.at_mut(i);
                std::construct_at(std::addressof(storage_mut().at_mut(i)), std::move(value));
            }
            used = std::exchange(other.used, 0u);
        }
        return *this;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::inplace_vector(inplace_vector<T, other_capacity, other_alignment> &&other)
        requires (!std::is_trivially_move_constructible_v<value_type>) : used{0u}, values{} {
        reserve_exact(other.size());
        for (size_type i = 0; i < other.size(); ++i) {
            value_type &value = other.at_mut(i);
            std::construct_at(std::addressof(storage_mut().at_mut(i)), std::move(value));
            std::destroy_at(std::addressof(value));
        }
        used = std::exchange(other.used, 0u);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <std::size_t other_capacity, std::align_val_t other_alignment>
    inline constexpr inplace_vector<T, capacity, alignment> &
    inplace_vector<T, capacity, alignment>::operator=(inplace_vector<T, other_capacity, other_alignment> &&other)
        requires (!std::is_trivially_move_assignable_v<value_type>) {
        if (this != std::addressof(other)) {
            destroy();
            reserve_exact(other.size());
            for (size_type i = 0; i < other.size(); ++i) {
                value_type &value = other.at_mut(i);
                std::construct_at(std::addressof(storage_mut().at_mut(i)), std::move(value));
                std::destroy_at(std::addressof(value));
            }
            used = std::exchange(other.used, 0u);
        }
        return *this;
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::~inplace_vector()
        requires (!std::is_trivially_destructible_v<T>) {
        destroy();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::capacity_type inplace_vector<T, capacity, alignment>::capacity() noexcept {
        return capacity_v;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_vector<T, capacity, alignment>::size_type
    inplace_vector<T, capacity, alignment>::size() const noexcept {
        return used;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr std::size_t
    inplace_vector<T, capacity, alignment>::size_as() const noexcept {
        return static_cast<std::size_t>(size());
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr bool inplace_vector<T, capacity, alignment>::empty() const noexcept {
        return size() == 0;
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_vector<T, capacity, alignment>::storage_type &
    inplace_vector<T, capacity, alignment>::storage_mut() noexcept {
        return values;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_vector<T, capacity, alignment>::storage_type &
    inplace_vector<T, capacity, alignment>::storage() const noexcept {
        return values;
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr T* inplace_vector<T, capacity, alignment>::data_mut() noexcept {
        return storage_mut().data_mut();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const T* inplace_vector<T, capacity, alignment>::data() const noexcept {
        return storage().data();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr T& inplace_vector<T, capacity, alignment>::at_mut(std::size_t idx) noexcept {
        tasy::debugbreak_fail_unless(idx < size_as(), "[tasy_inplace_vector] Index out of bounds in at_mut().");
        return storage_mut().at_mut(idx);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const T& inplace_vector<T, capacity, alignment>::at(std::size_t idx) const noexcept {
        tasy::debugbreak_fail_unless(idx < size_as(), "[tasy_inplace_vector] Index out of bounds in at().");
        return storage().at(idx);
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr T &inplace_vector<T, capacity, alignment>::operator[](std::size_t idx) noexcept {
        return storage_mut().at_mut(idx);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const T &inplace_vector<T, capacity, alignment>::operator[](std::size_t idx) const noexcept {
        return storage().at(idx);
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::reserve_exact(const capacity_type additional_capacity) {
        tasy::debugbreak_fail_if(
            additional_capacity > capacity() - size(),
            "[tasy_inplace_vector] fatal error: cannot reserve additional capacity in inplace_vector - capacity exceeded, in reserve_exact()."
        );
        if constexpr (std::is_empty_v<T>) {
            tasy::debugbreak_fail_unless(
                storage().size() == 0,
                "[tasy_inplace_vector] error: invariant violation for empty type T - allocation_size should be 0 for empty types since we use a singleton in reserve_exact()."
            );
        }
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::reserve(const capacity_type additional_capacity) {
        reserve_exact((std::max)(additional_capacity, size_as() << 1ull));
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::shrink_exact(const capacity_type new_capacity) {
        tasy::debugbreak_fail_if(
            new_capacity < size(),
            "[tasy_inplace_vector] fatal error: cannot shrink inplace_vector to new capacity - new capacity is less than current size in shrink_exact()."
        );
        if constexpr (std::is_empty_v<T>) {
            tasy::debugbreak_fail_unless(
                storage().size() == 0,
                "[tasy_inplace_vector] error: invariant violation for empty type T - allocation_size should be 0 for empty types since we use a singleton in shrink_exact()."
            );
        }
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::shrink(const capacity_type new_capacity) {
        shrink_exact((std::max)(new_capacity, size_as()));
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::shrink_to_fit() {
        shrink_exact(size());
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::push(const value_type &value) {
        reserve_exact(1u);
        std::construct_at(std::addressof(storage_mut().at_mut(size())), value);
        ++used;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::push(value_type&& value) {
        reserve_exact(1u);
        std::construct_at(std::addressof(storage_mut().at_mut(size())), std::move(value));
        ++used;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    template <typename... Args>
    inline constexpr void inplace_vector<T, capacity, alignment>::emplace(Args&&... args) {
        reserve_exact(1u);
        std::construct_at(std::addressof(storage_mut().at_mut(size())), std::forward<Args>(args)...);
        ++used;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::pop() {
        tasy::debugbreak_fail_unless(size() > 0, "[tasy_inplace_vector] Cannot pop_back from inplace_vector: vector is empty in pop().");
        --used;
        std::destroy_at(std::addressof(storage_mut().at_mut(size())));
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::swap_last_pop(size_type idx) {
        tasy::debugbreak_fail_unless(idx < size(), "[tasy_inplace_vector] Index out of bounds in swap_last_pop().");
        value_type* const ptr = std::addressof(storage_mut().at_mut(idx));
        value_type* const last_ptr = std::addressof(storage_mut().at_mut(size() - 1));
        std::destroy_at(ptr);
        if (ptr != last_ptr) {
            std::construct_at(ptr, std::move(*last_ptr));
            std::destroy_at(last_ptr);
        }
        --used;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::extend_with(size_type count, const value_type& value) {
        reserve_exact(count);
        for (size_type i = 0; i < count; ++i) {
            std::construct_at(std::addressof(storage_mut().at_mut(size() + i)), value);
        }
        used += count;
    }
    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::extend_from_span(std::span<const value_type> span) {
        reserve_exact(static_cast<size_type>(span.size()));
        for (size_type i = 0; i < span.size(); ++i) {
            std::construct_at(std::addressof(storage_mut().at_mut(size() + i)), span[i]);
        }
        used += static_cast<size_type>(span.size());
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::truncate(size_type new_size) {
        tasy::debugbreak_fail_unless(new_size <= size(), "[tasy_inplace_vector] New size exceeds current size in truncate().");
        for (size_type i = new_size; i < size(); ++i) {
            std::destroy_at(std::addressof(storage_mut().at_mut(i)));
        }
        used = new_size;
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::clear() {
        if constexpr (!std::is_trivially_destructible_v<value_type>) {
            for (size_type i = 0; i < size(); ++i) {
                std::destroy_at(std::addressof(storage_mut().at_mut(i)));
            }
        }
        used = 0;
    }
    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_vector<T, capacity, alignment>::destroy() {
        clear();
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_vector<T, capacity, alignment>::value_type&
    inplace_vector<T, capacity, alignment>::front_mut() noexcept {
        return at_mut(0u);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_vector<T, capacity, alignment>::value_type&
    inplace_vector<T, capacity, alignment>::front() const noexcept {
        return at(0u);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_vector<T, capacity, alignment>::value_type&
    inplace_vector<T, capacity, alignment>::back_mut() noexcept {
        return at_mut(size() - 1u);
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_vector<T, capacity, alignment>::value_type&
    inplace_vector<T, capacity, alignment>::back() const noexcept {
        return at(size() - 1u);
    }


    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::iterator
    inplace_vector<T, capacity, alignment>::begin() {
        return data_mut();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::iterator
    inplace_vector<T, capacity, alignment>::end() {
        return data_mut() + size_as();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::const_iterator
    inplace_vector<T, capacity, alignment>::begin() const {
        return data();
    }

    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment>::const_iterator
    inplace_vector<T, capacity, alignment>::end() const {
        return data() + size_as();
    }

    
    template <typename T, std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_vector<T, capacity, alignment> make_inplace_vector() {
        return inplace_vector<T, capacity, alignment>{};
    }
} // namespace tasy

#endif
