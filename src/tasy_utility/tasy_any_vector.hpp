#ifndef TASY_ANY_VECTOR_HPP
#define TASY_ANY_VECTOR_HPP

#include <cstdlib>
#include <memory>
#include <utility>
#include <type_traits>
#include <limits>
#include <initializer_list>

#include "tasy_error.hpp"
#include "tasy_type_traits.hpp"
#include "tasy_export.hpp"

namespace tasy {

    /**
     * any_vector
     *
     * A minimal “type-erased” vector-like container:
     *  - Internally stores a raw buffer (`void* values`) allocated with `calloc/free`
     *  - Exposes a vector interface through *templated* member functions
     *
     * IMPORTANT CONTRACT
     * ------------------
     * This container does NOT track the stored type at runtime.
     * The user must ensure that for a given instance of any_vector, all operations
     * are performed with the SAME `T` (the same element type).
     *
     * Example usage:
     *   tasy::any_vector v;
     *   v.push<MyType>(...);
     *   for (auto& x : v.iter<MyType>()) { ... }
     *
     * Memory / lifetime model:
     *  - Allocation uses `calloc(capacity, sizeof(T))`
     *  - Elements are constructed/destructed explicitly using std::construct_at / std::destroy_at
     *  - `used_size` = number of constructed (valid) elements
     *  - `allocation_size` = capacity measured in number of T elements
     *
     * Complexity:
     *  - push/emplace: amortized O(1) (growth uses reserve())
     *  - insert at index: O(n) (shifts elements)
     *  - swap_last_pop: O(1) (unordered remove)
     */
    struct any_vector {

        /**
         * RAW STORAGE
         * Pointer to the allocated buffer that holds elements of type T.
         * This is a `void*` because the container is type-erased; all access is via
         * templated member functions that cast this pointer to `T*`.
         *
         * Allocation/free:
         *  - allocated with std::calloc (so the raw bytes are zero-initialized)
         *  - released with std::free
         */
        void *values{nullptr};

        /**
         * NUMBER OF VALID ELEMENTS
         * How many elements are currently constructed and valid in this vector.
         * Valid indices are [0, used_size).
         */
        std::size_t used_size{0ull};

        /**
         * CAPACITY (IN ELEMENTS)
         * How many elements the current allocation can hold (in units of T).
         * The allocated byte size is allocation_size * sizeof(T).
         */
        std::size_t allocation_size{0ull};

        // ITERATORS --------------------------------------------------------------------------
        /**
         * view<T>
         *
         * Lightweight iterable adapter over the underlying buffer.
         * This exists so you can do:
         *   for (auto& x : vec.iter<MyType>()) { ... }
         *
         * Notes:
         *  - Iteration covers [0, used_size)
         *  - The iterator is a raw pointer (T*)
         *  - `T` may be const to create a const-view
         */
        template <typename T>
        struct view {
            /**
             * If T is const, keep a const reference to the any_vector.
             * Otherwise keep a mutable reference.
             */
            using any_vector_ref = std::conditional_t<
                std::is_const_v<T>,
                const any_vector&,
                any_vector&
            >;

            /// Reference to the vector being viewed.
            any_vector_ref vec;

            using iterator = T *;
            using const_iterator = const T *;

            /// Begin iterator (points to the first element).
            iterator begin();
            /// End iterator (one-past-last valid element).
            iterator end();

            /// Const begin iterator.
            const_iterator begin() const;
            /// Const end iterator.
            const_iterator end() const;
        };

        /**
         * iter<T>()
         *
         * Returns a view<T> that provides begin()/end() to iterate over the elements.
         *
         * Use as:
         *   for (auto& component : tasy_any_vector_instance.iter<Component>()) {
         *       ...
         *   }
         */
        template <typename T>
        view<T> iter();

        /**
         * iter<T>() const
         *
         * Const overload returning a view<const T>.
         *
         * Use as:
         *   for (const auto& component : tasy_any_vector_instance.iter<Component>()) {
         *       ...
         *   }
         */
        template <typename T>
        view<const T> iter() const;
        // -----------------------------------------------------------------------------------

        /**
         * Destructor
         *
         * Expected to destroy elements (if any) and release the allocation.
         * Actual definition is outside this header.
         */
        TASY_MODULE_API ~any_vector();

        /**
         * destroy_unchecked()
         *
         * Releases raw allocation WITHOUT calling element destructors.
         * Use this only when you know elements are already destroyed,
         * or the stored type is trivially destructible and you intentionally skip it.
         */
        TASY_MODULE_API void destroy_unchecked();

        /**
         * destroy<T>()
         *
         * Destroys all constructed elements of type T, then releases the allocation.
         * Requires that this vector actually stores Ts.
         */
        template <typename T>
        void destroy();

        /// Default constructor: empty, no allocation.
        any_vector() = default;

        /**
         * Constructs a vector containing `initial_size` copies of `default_value`.
         * Equivalent to: extend_with<T>(initial_size, default_value).
         */
        template <typename T>
        explicit any_vector(const std::size_t initial_size, const T& default_value);

        /**
         * Constructs from an initializer_list.
         * Capacity is reserved exactly to fit init_list.size().
         */
        template <typename T>
        any_vector(std::initializer_list<T> init_list);

        /**
         * Copy operations are disabled.
         * This container owns raw memory and is intended to be moved, not copied.
         */
        any_vector(const any_vector &other) = delete;
        any_vector &operator=(const any_vector &other) = delete;

        /**
         * Move assignment / move constructor
         *
         * Transfer ownership of the raw allocation and sizes.
         * Definitions are outside this header.
         */
        TASY_MODULE_API any_vector &operator=(any_vector &&other);
        TASY_MODULE_API any_vector(any_vector &&other) noexcept;

        // RESERVATION / CAPACITY MANAGEMENT -------------------------------------------------

        /**
         * reserve_exact<T>(additional_capacity)
         *
         * Ensures that the vector can grow by at least `additional_capacity` more elements
         * without reallocating.
         *
         * - If there is enough free space already, does nothing.
         * - Otherwise allocates a new buffer with:
         *     new_capacity = allocation_size + additional_capacity
         *   then move-constructs existing elements into it and frees the old buffer.
         *
         * NOTE:
         * additional_capacity is "extra space", not the final capacity.
         */
        template <typename T>
        void reserve_exact(const std::size_t additional_capacity);

        /**
         * reserve<T>(additional_capacity)
         *
         * Like reserve_exact, but grows more aggressively (amortized growth),
         * using: max(additional_capacity, used_size * 2).
         */
        template <typename T>
        void reserve(const std::size_t additional_capacity);

        /**
         * shrink_exact<T>(new_capacity)
         *
         * Shrinks allocation to exactly `new_capacity` elements (if smaller than current).
         * Requires: new_capacity >= used_size (cannot shrink below the number of live elements).
         *
         * Elements are moved into the new buffer (if any), old buffer freed.
         */
        template <typename T>
        void shrink_exact(const std::size_t new_capacity);

        /**
         * shrink<T>(new_capacity)
         *
         * Shrinks allocation, but never below used_size.
         * Equivalent to shrink_exact(max(new_capacity, used_size)).
         */
        template <typename T>
        void shrink(const std::size_t new_capacity);

        /**
         * shrink_to_fit<T>()
         *
         * Shrinks allocation so capacity becomes exactly size().
         */
        template <typename T>
        void shrink_to_fit();

        // PUSH / EMPLACE --------------------------------------------------------------------

        /**
         * push<T>(value)
         *
         * Appends a copy of value to the end.
         * May reallocate if capacity is insufficient.
         */
        template <typename T>
        void push(const T& value);

        /**
         * push<T>(value&&)
         *
         * Appends by moving value into the end.
         * May reallocate if capacity is insufficient.
         */
        template <typename T>
        void push(T &&value);

        /**
         * emplace<T>(args...)
         *
         * Constructs a T in-place at the end.
         * Returns a reference to the constructed element.
         */
        template <typename T, typename... Args>
        T &emplace(Args&&... args);

        // INSERT / EMPLACE AT POSITION ------------------------------------------------------

        /**
         * insert<T>(index, value)
         *
         * Inserts a copy of `value` at the given index.
         * Elements in [index, used_size) are shifted right by one (move-constructed).
         *
         * Requires: index <= used_size
         * Complexity: O(n)
         */
        template <typename T>
        void insert(const std::size_t index, const T& value);

        /**
         * insert<T>(index, value&&)
         *
         * Inserts by moving `value` at index, shifting elements to the right.
         * Requires: index <= used_size
         * Complexity: O(n)
         */
        template <typename T>
        void insert(const std::size_t index, T &&value);

        /**
         * emplace<T>(index, args...)
         *
         * Constructs a T in-place at the given index, shifting elements to the right.
         * Returns reference to the constructed element.
         *
         * Requires: index <= used_size
         * Complexity: O(n)
         */
        template <typename T, typename... Args>
        T &emplace(const std::size_t index, Args&&... args);

        // SIZE MODIFIERS --------------------------------------------------------------------

        /**
         * extend_with<T>(count, value)
         *
         * Appends `count` copies of `value` to the end of the vector.
         * (Ensures capacity first.)
         */
        template <typename T>
        void extend_with(const std::size_t count, const T& value);

        // TODO (if ever needed):
        // template <typename InputIterator>
        // void extend(InputIterator first, InputIterator last);

        /**
         * pop<T>()
         *
         * Removes the last element and destroys it.
         * Requires: used_size > 0
         */
        template <typename T>
        void pop();

        /**
         * swap_last_pop<T>(index)
         *
         * Unordered erase:
         *  - Destroys the element at `index`
         *  - Moves the last element into `index` (if index != last)
         *  - Destroys the old last slot
         *
         * Requires: index < used_size
         * Complexity: O(1)
         */
        template <typename T>
        void swap_last_pop(const std::size_t index);

        /**
         * truncate<T>(new_size)
         *
         * Destroys elements in [new_size, used_size) and sets size to new_size.
         * Requires: new_size <= used_size
         */
        template <typename T>
        void truncate(const std::size_t new_size);

        /**
         * clear<T>()
         *
         * Destroys all elements but keeps capacity (raw buffer remains allocated).
         * Sets size to 0.
         */
        template <typename T>
        void clear();

        // NOTE:
        // Prefer explicitly using:
        //   extend_with(count, value) and truncate(new_size)
        // instead of adding resize(...) unless you really need it.

        // ELEMENT ACCESS --------------------------------------------------------------------

        /**
         * operator[]<T>(index)
         *
         * Unchecked element access (no bounds checking).
         * Requires: index < allocation_size (and usually index < used_size for valid element).
         */
        template <typename T>
        T &operator[](const std::size_t index);
        template <typename T>
        const T &operator[](const std::size_t index) const;

        /**
         * at<T>(index)
         *
         * Checked access (asserts / debugbreak on out-of-range).
         * Requires: index < used_size
         */
        template <typename T>
        T &at(const std::size_t index);
        template <typename T>
        const T &at(const std::size_t index) const;

        /// First element (checked through at()).
        template <typename T>
        T &front();
        template <typename T>
        const T &front() const;

        /// Last element (checked through at()).
        template <typename T>
        T &back();
        template <typename T>
        const T &back() const;

        /**
         * data<T>()
         *
         * Returns the raw pointer to the underlying buffer casted to T*.
         * This does NOT guarantee elements are constructed past used_size.
         */
        template <typename T>
        T *data();
        template <typename T>
        const T *data() const;

        /// True if size() == 0
        inline bool empty() const;
        /// Number of constructed elements
        inline std::size_t size() const;
        /// Capacity in elements
        template <typename T>
        inline std::size_t capacity() const;
    };

    // template <typename T>
    // inline any_vector make_any_vector();

    // ----------------------------- ITERATION ---------------------------------------------

    template <typename T>
    inline any_vector::view<T> any_vector::iter() {
        return view<T>{*this};
    }
    template <typename T>
    inline any_vector::view<const T> any_vector::iter() const {
        return view<const T>{*this};
    }

    // ----------------------------- DESTRUCTION -------------------------------------------

    template <typename T>
    inline void any_vector::destroy() {
        for (std::size_t i = 0; i < size(); ++i) {
            T *const ptr = &this->operator[]<T>(i);
            std::destroy_at(ptr);
        }
        destroy_unchecked();
    }

    // ----------------------------- CONSTRUCTORS ------------------------------------------

    template <typename T>
    inline any_vector::any_vector(const std::size_t initial_size, const T &default_value) {
        extend_with<T>(initial_size, default_value);
    }

    template <typename T>
    inline any_vector::any_vector(std::initializer_list<T> init_list) {
        const std::size_t init_size = init_list.size();
        reserve_exact<T>(init_size);
        std::size_t i = 0;
        for (const T& value : init_list) {
            std::construct_at<T>(&this->operator[]<T>(i), value);
            ++i;
        }
        used_size = init_size;
    }

    // ----------------------------- RESERVE / SHRINK --------------------------------------

    template <typename T>
    inline void any_vector::reserve_exact(const std::size_t additional_capacity) {        
        // If we don't have enough free slots, grow the buffer.
        if (additional_capacity > capacity<T>() - size()) {
            if constexpr (std::is_empty_v<T>) {
                tasy::debugbreak_fail_unless(
                    !std::is_empty_v<T>,
                    "static fatal error: capacity overflow in reserve_exact<T>() for empty type T"
                );
            }
            tasy::expect_never(std::is_empty_v<T>);

            const std::size_t new_capacity = capacity<T>() + additional_capacity;

            // Allocate new raw buffer.
            T *const new_values = static_cast<T*>(
                std::calloc(new_capacity, sizeof(T))
            );

            // Move elements into new buffer and destroy old elements.
            for (std::size_t i = 0; i < size(); ++i) {
                T *const old = &this->operator[]<T>(i);
                std::construct_at<T>(new_values + i, std::move(*old));
                std::destroy_at(old);
            }

            // Replace old storage.
            std::free(values);
            values = new_values;
            allocation_size = new_capacity;
        } else if constexpr (std::is_empty_v<T>) {
            const bool value_null = values == nullptr;
            /*const bool size_zero = size() == 0ull;
            tasy::debugbreak_fail_unless(
                value_null == size_zero,
                "static fatal error: invariant violation in reserve_exact<T>() for empty type T - values == nullptr should be equivalent to size() == 0"
            );*/
            if (value_null) {
                values = &tasy::make_uninit_static_mut<T>();
            }
        }
    }

    template <typename T>
    inline void any_vector::reserve(const std::size_t additional_capacity) {
        // If we don't have enough free slots, grow the buffer.
        if (additional_capacity > capacity<T>() - size()) {
            if constexpr (std::is_empty_v<T>) {
                tasy::debugbreak_fail_unless(
                    !std::is_empty_v<T>,
                    "static fatal error: capacity overflow in reserve_exact<T>() for empty type T"
                );
            }
            tasy::expect_never(std::is_empty_v<T>);

            const std::size_t new_capacity = (std::max)(
                capacity<T>() + additional_capacity,
                capacity<T>() << 1ull // x2 growth for amortized O(1) push
            );

            // Allocate new raw buffer.
            T *const new_values = static_cast<T*>(
                std::calloc(new_capacity, sizeof(T))
            );

            // Move elements into new buffer and destroy old elements.
            for (std::size_t i = 0; i < size(); ++i) {
                T *const old = &this->operator[]<T>(i);
                std::construct_at<T>(new_values + i, std::move(*old));
                std::destroy_at(old);
            }

            // Replace old storage.
            std::free(values);
            values = new_values;
            allocation_size = new_capacity;
        } else if constexpr (std::is_empty_v<T>) {
            const bool value_null = values == nullptr;
            /*const bool size_zero = size() == 0ull;
            tasy::debugbreak_fail_unless(
                value_null == size_zero,
                "static fatal error: invariant violation in reserve_exact<T>() for empty type T - values == nullptr should be equivalent to size() == 0"
            );*/
            if (value_null) {
                values = &tasy::make_uninit_static_mut<T>();
            }
        }
    }

    template <typename T>
    inline void any_vector::shrink_exact(const std::size_t new_capacity) {
        // Cannot shrink below number of live elements.
        if (new_capacity < size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: new capacity less than current size in call to shrink_exact<T>()");
        }
        tasy::expect_never(new_capacity < size());

        if constexpr (std::is_empty_v<T>) {
            tasy::debugbreak_fail_unless(
                allocation_size == 0,
                "error: invariant violation in shrink_exact<T>() for empty type T - allocation_size should be 0 for empty types since we use a singleton"
            );
        } else if (new_capacity < capacity<T>()) {
            // Allocate new smaller buffer (or null if capacity becomes 0).
            T* new_values = new_capacity == 0 ? nullptr : static_cast<T*>(
                std::calloc(new_capacity, sizeof(T))
            );

            // Move elements into new buffer and destroy old elements.
            for (std::size_t i = 0; i < size(); ++i) {
                T *const old = &this->operator[]<T>(i);
                std::construct_at<T>(new_values + i, std::move(*old));
                std::destroy_at(old);
            }

            // Replace old storage.
            std::free(values);
            values = new_values;
            allocation_size = new_capacity;
        }
    }

    template <typename T>
    inline void any_vector::shrink(const std::size_t new_capacity){
        // Never shrink below size().
        shrink_exact<T>((std::max)(new_capacity, size()));
    }

    template <typename T>
    inline void any_vector::shrink_to_fit() {
        shrink_exact<T>(size());
    }

    // ----------------------------- PUSH / EMPLACE ----------------------------------------

    template <typename T>
    inline void any_vector::push(const T &value) {
        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
		} else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }
        std::construct_at<T>(&this->operator[]<T>(size()), value);
        ++used_size;
    }

    template <typename T>
    inline void any_vector::push(T &&value) {
        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
        } else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }
        std::construct_at<T>(&this->operator[]<T>(size()), std::move(value));
        ++used_size;
    }

    template <typename T, typename... Args>
    inline T &any_vector::emplace(Args &&...args) {
        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
		} else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }
        T *const ptr = std::construct_at<T>(&this->operator[]<T>(size()), std::forward<Args>(args)...);
        ++used_size;
        return *ptr;
    }

    // ----------------------------- INSERT / EMPLACE AT -----------------------------------

    template <typename T>
    inline void any_vector::insert(const std::size_t index, const T &value) {
        if (index > size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range in call to insert<T>()");
        }
        tasy::expect_never(index > size());

        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
		} else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }

        // Shift [index, size()) right by one slot.
        for (std::size_t i = size(); i > index; --i) {
            T *const to = &this->operator[]<T>(i);
            T *const from = &this->operator[]<T>(i - 1);
            std::construct_at<T>(to, std::move(*from));
            std::destroy_at(from);
        }

        std::construct_at<T>(&this->operator[]<T>(index), value);
        ++used_size;
    }

    template <typename T>
    inline void any_vector::insert(const std::size_t index, T &&value) {
        if (index > size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range in call to insert<T>()");
        }
        tasy::expect_never(index > size());

        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
        } else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }

        // Shift [index, size()) right by one slot.
        for (std::size_t i = size(); i > index; --i) {
            T *const to = &this->operator[]<T>(i);
            T *const from = &this->operator[]<T>(i - 1);
            std::construct_at<T>(to, std::move(*from));
            std::destroy_at(from);
        }

        std::construct_at<T>(&this->operator[]<T>(index), std::move(value));
        ++used_size;
    }

    template <typename T, typename... Args>
    inline T &any_vector::emplace(const std::size_t index, Args &&...args) {
        if (index > size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range in call to emplace<T>()");
        }
        tasy::expect_never(index > size());

        if constexpr (std::is_empty_v<T>) {
            reserve<T>(1ull);
		} else if (size() >= capacity<T>()) {
            reserve<T>(1ull);
        }

        // Shift [index, size()) right by one slot.
        for (std::size_t i = size(); i > index; --i) {
            T *const to = &this->operator[]<T>(i);
            T *const from = &this->operator[]<T>(i - 1);
            std::construct_at<T>(to, std::move(*from));
            std::destroy_at(from);
        }

        T *const ptr = std::construct_at<T>(&this->operator[]<T>(index), std::forward<Args>(args)...);
        ++used_size;
        return *ptr;
    }

    // ----------------------------- SIZE MODIFIERS ----------------------------------------

    template <typename T>
    inline void any_vector::extend_with(const std::size_t count, const T &value) {
        reserve<T>(count);
        for (std::size_t i = 0; i < count; ++i) {
            std::construct_at<T>(&this->operator[]<T>(i), value);
        }
        used_size += count;
    }

    template <typename T>
    inline void any_vector::pop() {
        if (size() == 0) tasy_unlikely {
            tasy::debugbreak_fail_message("error: pop from empty vector in call to pop<T>()");
        }
        tasy::expect_never(size() == 0);

        --used_size;
        T *const ptr = &this->operator[]<T>(size());
        std::destroy_at(ptr);
    }

    template <typename T>
    inline void any_vector::swap_last_pop(const std::size_t index)  {
        if (index >= size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range in call to swap_last_pop<T>()");
        }
        tasy::expect_never(index >= size());

        T *const ptr = &this->operator[]<T>(index);
        T *const last_ptr = &this->operator[]<T>(size() - 1);

        // Destroy the element at index, then move last into it (if distinct).
        std::destroy_at(ptr);
        if (ptr != last_ptr) {
            std::construct_at<T>(ptr, std::move(*last_ptr));
            std::destroy_at(last_ptr);
        }
        --used_size;
    }

    template <typename T>
    inline void any_vector::truncate(const std::size_t new_size) {
        if (new_size > size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: new size greater than current size in call to truncate<T>()");
        }
        tasy::expect_never(new_size > size());

        for (std::size_t i = new_size; i < size(); ++i) {
            T *const ptr = &this->operator[]<T>(i);
            std::destroy_at(ptr);
        }
        used_size = new_size;
    }

    template <typename T>
    inline void any_vector::clear()  {
        for (std::size_t i = 0; i < size(); ++i) {
            T *const ptr = &this->operator[]<T>(i);
            std::destroy_at(ptr);
        }
        used_size = 0;
    }

    // ----------------------------- ELEMENT ACCESS ----------------------------------------

    template <typename T>
    inline T &any_vector::operator[](const std::size_t index) {
        if constexpr (std::is_empty_v<T>) {
            return *static_cast<T*>(values);
        } else {
            return static_cast<T*>(values)[index];
        }
    }

    template <typename T>
    inline const T &any_vector::operator[](const std::size_t index) const {
        if constexpr (std::is_empty_v<T>) {
            return *static_cast<const T*>(values);
        } else {
            return static_cast<const T*>(values)[index];
        }
    }

    template <typename T>
    inline T &any_vector::at(const std::size_t index) {
        if (index >= size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range accessing with at<T>()");
        }
        tasy::expect_never(index >= size());
        return this->operator[]<T>(index);
    }

    template <typename T>
    inline const T &any_vector::at(const std::size_t index) const {
        if (index >= size()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: index out of range accessing with at<T>()");
        }
        tasy::expect_never(index >= size());
        return this->operator[]<T>(index);
    }

    template <typename T>
    inline T &any_vector::front() {
        return this->at<T>(0);
    }

    template <typename T>
    inline const T &any_vector::front() const {
        return this->at<T>(0);
    }

    template <typename T>
    inline T &any_vector::back() {
        return this->at<T>(size() - 1ull);
    }

    template <typename T>
    inline const T &any_vector::back() const {
        return this->at<T>(size() - 1ull);
    }

    template <typename T>
    inline T *any_vector::data() {
        return static_cast<T*>(values);
    }

    template <typename T>
    inline const T *any_vector::data() const {
        return static_cast<const T*>(values);
    }

    // ----------------------------- OBSERVERS ---------------------------------------------

    inline bool any_vector::empty() const {
        return size() == 0;
    }

    inline std::size_t any_vector::size() const {
        return used_size;
    }

    template <typename T>
    inline std::size_t any_vector::capacity() const {
        if constexpr (std::is_empty_v<T>) {
            tasy::debugbreak_fail_unless(
                allocation_size == 0,
                "error: invariant violation in capacity<T>() for empty type T - allocation_size should be 0 for empty types since we use a singleton"
            );
            return (std::numeric_limits<std::size_t>::max)();
        } else {
            return allocation_size;
        }
    }

    // ----------------------------- view<T> impl ------------------------------------------

    template <typename T>
    inline any_vector::view<T>::iterator any_vector::view<T>::begin() {
        return static_cast<T*>(vec.values);
    }

    template <typename T>
    inline any_vector::view<T>::iterator any_vector::view<T>::end() {
        return static_cast<T*>(vec.values) + vec.size();
    }

    template <typename T>
    inline any_vector::view<T>::const_iterator any_vector::view<T>::begin() const {
        return static_cast<const T*>(vec.values);
    }

    template <typename T>
    inline any_vector::view<T>::const_iterator any_vector::view<T>::end() const {
        return static_cast<const T*>(vec.values) + vec.size();
    }

    // template <typename T>
    // inline any_vector make_any_vector() {
    //     any_vector vec{};
    //     return vec;
    // }

} // namespace tasy

#endif