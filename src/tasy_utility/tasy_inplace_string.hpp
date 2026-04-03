#ifndef TASY_INPLACE_STRING_HPP
#define TASY_INPLACE_STRING_HPP

#include <cstddef>
#include <string_view>
#include "tasy_inplace_vector.hpp"

namespace tasy {
    template <std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(char))>
    struct inplace_string {
        using char_type = char;
        using storage_type = tasy::inplace_vector<char_type, Capacity, Alignment>;

        using value_type = typename storage_type::value_type;
        using size_type = typename storage_type::size_type;
        using alignment_type = typename storage_type::alignment_type;
        using capacity_type = typename storage_type::capacity_type;
        
        inline static constexpr auto capacity_v = storage_type::capacity_v;
        inline static constexpr auto alignment_v = storage_type::alignment_v;

        storage_type buffer;

        constexpr inplace_string() = default;
        
        template <std::size_t N>
        inline constexpr inplace_string(const char_type (&literal)[N]) : buffer{} {
            static_assert(N <= capacity_v, "Literal string is too long for inplace_string");
            buffer.extend_from_span(std::span<const char_type>{std::forward<const char_type (&)[N]>(literal)});
        }
        inline constexpr inplace_string(const std::string_view view) : buffer{} {
            tasy::debugbreak_fail_unless(view.size() <= capacity_v, "String view is too long for inplace_string");
            buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
        }
        inline constexpr inplace_string(const std::string &str) : buffer{} {
            tasy::debugbreak_fail_unless(str.size() <= capacity_v, "String is too long for inplace_string");
            buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
        }

        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(const inplace_string<OtherCapacity, OtherAlignment>& other)
            : buffer{other.buffer} { }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(const inplace_string<OtherCapacity, OtherAlignment>& other) {
            std::construct_at(std::addressof(buffer), other.buffer);
            return *this;
        }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(inplace_string<OtherCapacity, OtherAlignment>&& other)
            : buffer{std::move(other.buffer)} { }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(inplace_string<OtherCapacity, OtherAlignment>&& other) {
            std::construct_at(std::addressof(buffer), std::move(other.buffer));
            return *this;
        }
        
        template <std::size_t N>
        inline constexpr inplace_string& operator=(const char_type (&literal)[N]) {
            static_assert(N <= capacity_v, "Literal string is too long for inplace_string");
            std::construct_at(std::addressof(buffer), std::span<const char_type>{std::forward<const char_type (&)[N]>(literal)});
            return *this;
        }
        inline constexpr inplace_string& operator=(const std::string_view view) {
            tasy::debugbreak_fail_unless(view.size() <= capacity_v, "String view is too long for inplace_string");
            std::construct_at(std::addressof(buffer), std::span<const char_type>{view.data(), view.size()});
            return *this;
        }
        inline constexpr inplace_string& operator=(const std::string &str) {
            tasy::debugbreak_fail_unless(str.size() <= capacity_v, "String is too long for inplace_string");
            std::construct_at(std::addressof(buffer), std::span<const char_type>{str.data(), str.size()});
            return *this;
        }


        inline static constexpr capacity_type capacity() noexcept {
            return capacity_v;
        }
        inline constexpr size_type size() const noexcept {
            return buffer.size();
        }

        inline constexpr const char_type* data() const noexcept {
            return buffer.data();
        }
        inline constexpr char_type* data_mut() noexcept {
            return buffer.data_mut();
        }

        inline constexpr void clear() {
            buffer.clear();
        }
        inline constexpr std::string_view view() const noexcept {
            return std::string_view{data(), size()};
        }


        inline constexpr char_type& at_mut(const size_type idx) noexcept {
            return buffer.at_mut(idx);
        }
        inline constexpr const char_type& at(const size_type idx) const noexcept {
            return buffer.at(idx);
        }

        inline constexpr void push(const char_type value) {
            buffer.push(value);
        }
        inline constexpr void pop() {
            buffer.pop();
        }
        inline constexpr void swap_last_pop(const size_type idx) {
            buffer.swap_last_pop(idx);
        }
        inline constexpr void truncate(const size_type new_size) {
            buffer.truncate(new_size);
        }

        template <std::size_t N>
        inline constexpr void append(const char_type (&literal)[N]) {
            static_assert(N <= capacity_v, "Literal string is too long to append to inplace_string");
            tasy::debugbreak_fail_unless(size() + N <= capacity(), "Literal string is too long to append to inplace_string");
            buffer.extend_from_span(std::span<const char_type>{std::forward<const char_type (&)[N]>(literal)});
        }
        inline constexpr void append(const std::string_view view) {
            tasy::debugbreak_fail_unless(size() + view.size() <= capacity(), "String view is too long to append to inplace_string");
            buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
        }
        inline constexpr void append(const std::string &str) {
            tasy::debugbreak_fail_unless(size() + str.size() <= capacity(), "String is too long to append to inplace_string");
            buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
        }

        inline constexpr char_type& front_mut() noexcept {
            return buffer.at_mut(0);
        }
        inline constexpr const char_type& front() const noexcept {
            return buffer.at(0);
        }
        inline constexpr char_type& back_mut() noexcept {
            return buffer.at_mut(size() - 1);
        }
        inline constexpr const char_type& back() const noexcept {
            return buffer.at(size() - 1);
        }

        inline constexpr char_type* cstr_mut() noexcept {
            tasy::debugbreak_fail_unless(size() < capacity(), "Cannot get mutable C string from inplace_string: no space for null terminator");
            buffer.data_mut()[size()] = char_type{0};
            return data_mut();
        }
        inline constexpr const char_type* cstr() const noexcept {
            tasy::debugbreak_fail_unless(size() < capacity(), "Cannot get C string from inplace_string: no space for null terminator");
            tasy::debugbreak_fail_unless(buffer.data()[size()] == char_type{0}, "Cannot get C string from inplace_string: no null terminator at end of string");
            return data();
        }
    };

    template <std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(char))>
    std::string make_string(const inplace_string<Capacity, Alignment>& str) {
        return std::string{str.data(), str.size()};
    }
    template <std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(char))>
    inline constexpr inplace_string<Capacity, Alignment> make_inplace_string() {
        return inplace_string<Capacity, Alignment>{};
    }
} // namespace tasy

#endif
