#ifndef TASY_STORAGE_HPP
#define TASY_STORAGE_HPP

#include <cstdint>
// #include <shared_mutex>
#include <tasy_any_sparse_set.hpp>
#include <tasy_export.hpp>
#include <functional>
#include <utility>
#include <optional>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
    struct storage {
        using flags_underlying_type = std::uint8_t;
        enum flags : flags_underlying_type {
            flags_none = 0ull,
            /// @brief Indicates that this storage has been mutably accessed since the last time it was clean.
            /// Therefore its contents may have been modified since the last shared access.
            flags_dirty = 1ull << 0ull,
            // XXX: potential flags
            // flags_readonly = 1ull << 1ull,
            // flags_has_side_effects = 1ull << 2ull,
            // flags_engine_storage = 1ull << 3ull,
        };
        using container = any_sparse_set;
        static inline constexpr std::size_t invalid_component_size = (std::numeric_limits<std::size_t>::max)();

        // void *userdata{nullptr}; // XXX
        // std::shared_mutex mutex{}; // XXX: this works as a read/write lock for the storage.
        container components{};
        std::size_t component_size{invalid_component_size};
        flags_underlying_type flags{flags::flags_none};

        TASY_MODULE_API const container &acquire() const;
        TASY_MODULE_API container &acquire_mut();

        TASY_MODULE_API void destroy_raw();
        template <typename T>
        void destroy();

        template <typename T>
        T &find(const container::key_t entity);
        template <typename T>
        const T &find(const container::key_t entity) const;

        template <typename T>
        auto find_ok(const container::key_t entity) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const container::key_t entity) const -> std::optional<std::reference_wrapper<const T>>;

        template <typename T>
        void insert(const container::key_t entity, T &&component);
        template <typename T>
        void insert(const container::key_t entity, const T &component);
        template <typename T, typename... Args>
        T &emplace(const container::key_t entity, Args &&...args);

        template <typename T>
        void erase(const container::key_t entity);
        template <typename T>
        bool erase_ok(const container::key_t entity);

        TASY_MODULE_API void erase_raw(const container::key_t entity);
        TASY_MODULE_API bool erase_raw_ok(const container::key_t entity);

        TASY_MODULE_API bool has(const container::key_t entity) const;

        TASY_MODULE_API std::size_t size() const;
    };

    template <typename T>
    inline void storage::destroy() {
        flags = flags::flags_none;
        acquire_mut().destroy<T>();
    }

    template <typename T>
    inline T &storage::find(const container::key_t entity)
    {
        return *acquire_mut().find<T>(entity);
    }
    template <typename T>
    inline const T &storage::find(const container::key_t entity) const {
        return *acquire().find<T>(entity);
    }

    template <typename T>
    inline auto storage::find_ok(const container::key_t entity) -> std::optional<std::reference_wrapper<T>> {
        const auto it = acquire_mut().find_ok<T>(entity);
        if(it != acquire_mut().iter<T>().end()){
            return std::make_optional(std::ref(*it));
        } else {
            return std::nullopt;
        }
    }
    template <typename T>
    inline auto storage::find_ok(const container::key_t entity) const -> std::optional<std::reference_wrapper<const T>> {
        const auto it = acquire().find_ok<T>(entity);
        if(it != acquire().iter<T>().end()){
            return std::make_optional(std::cref(*it));
        } else {
            return std::nullopt;
        }
    }

    template <typename T>
    inline void storage::insert(const container::key_t entity, T &&component) {
        const auto pair = acquire_mut().insert_ok<T>(entity, std::move(component));
        const bool already_exists = !pair.second;
        if (already_exists) tasy_unlikely{
            tasy::debugbreak_fail_message(
                "error: an element was not inserted due to an element with the same key already existing in call to insert<T>()"
            );
        }
        tasy::expect_never(already_exists);
    }
    template <typename T>
    inline void storage::insert(const container::key_t entity, const T &component) {
        const auto pair = acquire_mut().insert_ok<T>(entity, component);
        const bool already_exists = !pair.second;
        if (already_exists) tasy_unlikely{
            tasy::debugbreak_fail_message(
                "error: an element was not inserted due to an element with the same key already existing in call to insert<T>()"
            );
        }
        tasy::expect_never(already_exists);
    }
    template <typename T, typename... Args>
    inline T &storage::emplace(const container::key_t entity, Args &&...args) {
        const auto pair = acquire_mut().emplace<T>(entity, std::forward<Args>(args)...);
        const bool already_exists = !pair.second;
        if (already_exists) tasy_unlikely{
            tasy::debugbreak_fail_message(
                "error: an element was not emplaced due to an element with the same key already existing in call to emplace<T>()"
            );
        }
        tasy::expect_never(already_exists);
        return *pair.first;
    }

    template <typename T>
    inline void storage::erase(const container::key_t entity) {
        acquire_mut().erase<T>(entity);
    }
    template <typename T>
    inline bool storage::erase_ok(const container::key_t entity) {
        return acquire_mut().erase_ok<T>(entity);
    }
}

#endif