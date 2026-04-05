#ifndef TASY_RESOURCE_HPP
#define TASY_RESOURCE_HPP

#include <type_traits>
#include <unordered_map>
#include <tasy_identifier.hpp>
#include <any>
#include <optional>
#include <utility>

#include <tasy_registrable.hpp>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí.
 * ver todos los métodos que tienen que ver con resources
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
    // TODO: add compile option to select underlying resource id type
    using resource_id_underlying_type = std::size_t;
    /**
     *  * Esto define lo que es una entidad (el id) en nuestro juego.
     * Es un tipo entero size_t (unsigned long long int). Del que reservamos algunos de los primeros bits para flags.
     * Como por ejemplo si ha sido registrado o si es valido
     */
    using resource_id = identifier<
        resource_id_underlying_type,
        identifier_traits,
        validity_traits,
        registrable_traits
    >;
    using resource = resource_id::value_type;

    /**
     * IMPORTANTE: tasy_world.hpp tiene una abstracción sobre todo esto, es posible que no lo necesites
     */
    struct resource_storage {
        using storage = std::unordered_map<resource, std::any>;
        storage resources{};

        template <typename T>
        T &find(const resource resource_id);
        template <typename T>
        const T &find(const resource resource_id) const;

        template <typename T>
        auto find_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;

        template <typename T>
        void insert(const resource resource_id, T &&res);
        template <typename T>
        void insert(const resource resource_id, const T &res);
        template <typename T, typename... Args>
        T &emplace(const resource resource_id, Args &&...args);

        template <typename T>
        bool insert_ok(const resource resource_id, T &&res);
        template <typename T>
        bool insert_ok(const resource resource_id, const T &res);
        template <typename T, typename... Args>
        std::optional<std::reference_wrapper<T>> emplace_ok(const resource resource_id, Args &&...args);
        
        void erase(const resource resource_id);
        bool erase_ok(const resource resource_id);
    };

    template <typename T>
    inline T &resource_storage::find(const resource resource_id) {
        return std::any_cast<T &>(resources.at(resource_id));
    }
    template <typename T>
    inline const T &resource_storage::find(const resource resource_id) const {
        return std::any_cast<const T &>(resources.at(resource_id));
    }
    template <typename T>
    inline auto resource_storage::find_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>> {
        const auto it = resources.find(resource_id);
        if (it == resources.end()) {
            return std::nullopt;
        }
        return std::any_cast<T &>(it->second);
    }
    template <typename T>
    inline auto resource_storage::find_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>> {
        const auto it = resources.find(resource_id);
        if (it == resources.end()) {
            return std::nullopt;
        }
        return std::any_cast<const T &>(it->second);
    }
    
    template <typename T>
    inline void resource_storage::insert(const resource resource_id, T &&res) {
        const bool inserted = insert_ok(resource_id, std::move(res));
        tasy::debugbreak_fail_unless(inserted, "error: resource with the same id already exists");
    }
    template <typename T>
    inline void resource_storage::insert(const resource resource_id, const T &res) {
        const bool inserted = insert_ok(resource_id, res);
        tasy::debugbreak_fail_unless(inserted, "error: resource with the same id already exists");
    }
    template <typename T, typename... Args>
    inline T &resource_storage::emplace(const resource resource_id, Args &&...args) {
        auto res = emplace_ok<T>(resource_id, std::forward<Args>(args)...);
        tasy::debugbreak_fail_unless(res.has_value(), "error: resource with the same id already exists");
        return res->get();
    }
    template <typename T>
    inline bool resource_storage::insert_ok(const resource resource_id, T &&res) {
        const auto [it, inserted] =
            resources.emplace(resource_id, std::make_any<T>(std::move(res)));
        (void)it;
        return inserted;
    }
    template <typename T>
    inline bool resource_storage::insert_ok(const resource resource_id, const T &res) {
        const auto [it, inserted] =
            resources.emplace(resource_id, std::make_any<T>(res));
        (void)it;
        return inserted;
    }
    template <typename T, typename... Args>
    inline std::optional<std::reference_wrapper<T>> resource_storage::emplace_ok(const resource resource_id, Args &&...args) {
        const auto [it, inserted] =
            resources.emplace(resource_id, std::make_any<T>(std::forward<Args>(args)...));
        if (!inserted) {
            return std::nullopt;
        } else {
            return std::any_cast<T &>(it->second);
        }
    }
}

#endif
