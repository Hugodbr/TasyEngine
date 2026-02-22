#ifndef TASY_STORAGE_HPP
#define TASY_STORAGE_HPP

#include <cstdint>
// #include <shared_mutex>
#include <tasy_any_sparse_set.hpp>
#include <functional>
#include <utility>

namespace tasy {
    struct storage {
        using flags_underlying_type = std::uint8_t;
        enum flags : flags_underlying_type {
            flags_none = 0ull,
            flags_dirty = 1ull << 0ull,
            // XXX: potential flags
            // flags_readonly = 1ull << 1ull,
            // flags_has_side_effects = 1ull << 2ull,
            // flags_engine_storage = 1ull << 3ull,
        };
        
        // void *userdata{nullptr}; // XXX
        // std::shared_mutex mutex{}; // XXX: this works as a read/write lock for the storage.
        any_sparse_set components{};
        flags_underlying_type flags{flags::flags_none};

        
        template <typename T>
        T &find(const any_sparse_set::key_t entity);
        template <typename T>
        const T &find(const any_sparse_set::key_t entity) const;

        template <typename T>
        auto find_ok(const any_sparse_set::key_t entity) -> std::pair<std::reference_wrapper<T>, bool>;
        template <typename T>
        auto find_ok(const any_sparse_set::key_t entity) const -> std::pair<std::reference_wrapper<const T>, bool>;

        template <typename T>
        void insert(const any_sparse_set::key_t entity, T &&component);
        template <typename T>
        void insert(const any_sparse_set::key_t entity, const T &component);
        template <typename T, typename... Args>
        T &emplace(const any_sparse_set::key_t entity, Args &&...args);

        template <typename T>
        void erase(const any_sparse_set::key_t entity);
        template <typename T>
        bool erase_ok(const any_sparse_set::key_t entity);
    };
    
    template <typename T>
    inline T &storage::find(const any_sparse_set::key_t entity) {
        return components.at<T>(entity);
    }
    template <typename T>
    inline const T &storage::find(const any_sparse_set::key_t entity) const {
        return components.at<T>(entity);
    }

    template <typename T>
    inline auto storage::find_ok(const any_sparse_set::key_t entity) -> std::pair<std::reference_wrapper<T>, bool> {
        const auto it = components.find<T>(entity);
        if(it != components.iter<T>().end()){
            return std::make_pair(std::ref(*it), true);
        } else {
            static T dangling{};
            return std::make_pair(std::ref(dangling), false);
        }
    }
    template <typename T>
    inline auto storage::find_ok(const any_sparse_set::key_t entity) const -> std::pair<std::reference_wrapper<const T>, bool> {
        const auto it = components.find<T>(entity);
        if(it != components.iter<T>().end()){
            return std::make_pair(std::cref(*it), true);
        } else {
            static const T dangling{};
            return std::make_pair(std::cref(dangling), false);
        }
    }

    template <typename T>
    inline void storage::insert(const any_sparse_set::key_t entity, T &&component) {
        const auto pair = components.insert<T>(entity, std::move(component));
        const bool already_exists = !pair.second;
        if (already_exists) tasy_unlikely{
            tasy::debugbreak_fail_message(
                "error: an element was not inserted due to an element with the same key already existing in call to insert<T>()"
            );
        }
        tasy::expect_never(already_exists);
    }
    template <typename T>
    inline void storage::insert(const any_sparse_set::key_t entity, const T &component) {
        insert<T>(entity, T{component});
    }
    template <typename T, typename... Args>
    inline T &storage::emplace(const any_sparse_set::key_t entity, Args &&...args) {
        const auto pair = components.emplace<T>(entity, std::forward<Args>(args)...);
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
    inline void storage::erase(const any_sparse_set::key_t entity) {
        const bool erased = erase_ok<T>(entity);
        if (!erased) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: an element was not erased due to there being no element with the given key in call to erase<T>()"
            );
        }
        tasy::expect_never(!erased);
    }
    template <typename T>
    inline bool storage::erase_ok(const any_sparse_set::key_t entity) {
        return components.erase<T>(entity);
    }
}

#endif