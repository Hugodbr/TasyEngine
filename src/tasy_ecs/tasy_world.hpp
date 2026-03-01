#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <type_traits>
#include <tuple>
#include <functional>
#include <optional>
#include <tasy_sparse_set.hpp>
#include "tasy_registry.hpp"
#include "tasy_entity.hpp"
#include "tasy_component.hpp"
#include "tasy_resource.hpp"
#include "world/tasy_storage.hpp"
#include "world/tasy_view_leading.hpp"
#include "world/tasy_view.hpp"

namespace tasy {
    struct world {
        /**
         * Contains one element in the sparse set for each component that has been registered
         * storage is a type that contains a sparse set. So this is efectively a sparse set of sparse sets
         * In the first level sparse set we choose the type of component.
         * On the second level we choose the entity whose component (of the type selected on the first level) data we want to access
         * So this can be accessed as "component_typeB_of_entityA = storages.find(component_id_B).components.find(entity_id_A)"
         */
        sparse_set<storage> storages{};

        /**
         * Unordered map that stores the resources of the game.
         * this is a unordered_map<resource_id, any>
         * any es cualquier tipo, por lo que en el otro lado podemos almacenar cualquier tipo de información.
         */
        resource_storage resource_store{};

        /**
         * Registro de entidades. Para que una entidad este viva y se puedan observar sus componentes y/o modificarlos tiene que estar dada de alta en este registro
         * Cuando una entidad muera deberá ser dada de baja en este registro.
         * Al dar de alta una entidad se obtiene un identificador único que solo es valido mientras esa entidad siga dada de alta en este registro
         */
        registry<entity_id> entities{};
        /**
         * Registro de componentes. Cualquier struct serializable puede darse de alta en este registro, al hacerlo se obtendrá un id. 
         * A partir de entonces se pueden añadir componentes con ese id a las distintas entidades
         */
        registry<component_id> components{};
        /**
         * Registro de recursos. Solo se pueden acceder y/o modificar recursos que hayan sido previamente dados de alta en este registro. 
         * Al hacerlo se obtendrá un identificador único que nos permite localizar dicho recurso de ahora en adelante
         */
        registry<resource_id> resources{};

        /**
         * Devuelve un identificador único y libre para una nueva entidad
         */
        entity allocate_entity();
        /**
         * "id" de este método requiere un identificador libre de entidad, facilmente adquirible con la función tasy::world::allocate_entity()
         * Al llamara a esta función con dicho id se podrá considerar a la entidad como viva y modificar o ver sus componentes
         */
        void register_entity(const entity id);
        /**
         * TODO: ESTA FUNCIÓN ESTA INCOMPLETA, NO HA SIDO TERMINADA DE IMPLEMENTAR
         * Para marcar una entidad como muerta usaremos esta función con el id de dicha entidad. 
         * Después de la llamada a esta función dicho id de entidad deja de ser valido y al usarlo saltará un error
         * Esta función no libera el identificador de entidad para que pueda volver a ser usado. Pues para esto hay que llamar a free_entity
         */
        void unregister_entity(const entity id);
        /**
         * Esta función libera el identificador de entidad dado para que una nueva entidad pueda hacer uso de él.
         * Es obligatorio usar unregister_entity(id) con el mismo id de esta función. De otra manera los componentes de la entidad a deregistrar no se borrarán.
         * Lo que causaría comportamiento indefinido, como por ejemplo que una entidad recien creada tenga los componentes de la anterior entidad que vivió con su mismo id
         */
        void free_entity(const entity id);

        /**
         * Devuelve un identificador único y libre para un componente.
         */
        component allocate_component();
        /**
         * Para poder usar un componente primero hay que registrar ese tippo de componente con esta función.
         * El parametro que recibe es un id de componente que esté libre, facilmente obtenible con la función allocate_component()
         * Solo hace falta llamar esta función una vez por "tipo" de componente. 
         * IMPORTANTE: Cada tipo de componente solo llamará a esta función una vez. Así registraremos position, orientation, node o similares una vez. 
         * A partir de ese momento se pueden añadir componentes de ese tipo a las distintas entidades.
         * IMPORTANTE: No se debe llamar a está función al crear nuevas instancias de componentes. Si ya has hecho esto con un componente entonces lo puedes usar libremente y registrarlo varias veces es posible que lleve a errores.
         * 
         * Puedes registrar varios componentes que tengan el mismo tipo subyacente. Por ejemplo puedes tener varios componentes que usen el struct position. Pero se trataran como pools de objetos diferentes.
         * Esto puede ser útil por ejemplo, para tener dos bandos cada uno con armas que pueden ser iguales o distintas pero todas con {daño y alcance}. Por debajo todas las armas son la misma estructura de datos. 
         * Pero podríamos iterar todas las entidades con armas de un bando. Así, separar las entidades en dos bandos al tener dos component_id distintos es trivial
         */
        void register_component(const component id);
        /**
         * Hay que llamar a esta función cuando ya no se planee usar más veces el componente con el id dado.
         * Al hacerlo se eliminarán los componentes de este tipo de todas las entidades y el identificador de componente "id" dejará de ser valido
         * De forma que lanzará error al intentar usarlo como argumento en alguna otra función.
         * Esta función no hace que el id pueda volver a ser usado por otra entidad distinta. Para eso hay que llamar a la función free_component
         */
        void unregister_component(const component id);
        /**
         * Hace que un identificador de componente que necesariamente ha sido deregistrado con la función "unregister_component(id)" pueda volver a ser usado por otro nuevo componente
         */
        void free_component(const component id);

        /**
         * Obtiene un identificador único libre para un nuevo recurso
         */
        resource allocate_resource();
        /**
         * recibe como argumento un identificador de recurso único y lo convierte en un recurso valido. A partir de la llamada a esta función se puede almacenar, ver y modificar
         * un recurso con dicho id
         */
        void register_resource(const resource id);
        void unregister_resource(const resource id);
        void free_resource(const resource id);


        template <typename T>
        T &find(const component component_id, const entity entity_id);
        template <typename T>
        const T &find(const component component_id, const entity entity_id) const;

        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;

        template <typename T>
        void insert(const component component_id, const entity entity_id, T &&component);
        template <typename T>
        void insert(const component component_id, const entity entity_id, const T &component);
        template <typename T, typename... Args>
        T &emplace(const component component_id, const entity entity_id, Args &&...args);

        template <typename T>
        void erase(const component component_id, const entity entity_id);
        template <typename T>
        bool erase_ok(const component component_id, const entity entity_id);
        

        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        template <typename T>
        storage &find_storage(const component component_id);
        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        template <typename T>
        const storage &find_storage(const component component_id) const;


        template <typename T>
        void insert_resource(const resource resource_id, T &&res);
        template <typename T>
        void insert_resource(const resource resource_id, const T &res);
        template <typename T, typename... Args>
        T &emplace_resource(const resource resource_id, Args &&...args);
        
        template <typename T>
        T &find_resource(const resource resource_id);
        template <typename T>
        const T &find_resource(const resource resource_id) const;
        template <typename T>
        auto find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;

        
        tasy::entity_id get_registered_entity(const entity id) const;
        tasy::component_id get_registered_component(const component id) const;
        tasy::resource_id get_registered_resource(const resource id) const;

        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);
    };

    template <typename T>
    inline T &world::find(const component component_id, const entity entity_id)
    {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template find<T>(stored_entity.read_index());
    }
    template <typename T>
    inline const T &world::find(const component component_id, const entity entity_id) const {
        const auto stored_entity = get_registered_entity(entity_id);
        const auto &storage = find_storage<T>(component_id);
        return storage.template find<T>(stored_entity.read_index());
    }

    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>> {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template find_ok<T>(stored_entity.read_index());
    }
    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) const ->
        std::optional<std::reference_wrapper<const T>> {
        const auto stored_entity = get_registered_entity(entity_id);

        const auto &storage = find_storage<T>(component_id);
        return storage.template find_ok<T>(stored_entity.read_index());
    }

    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, T &&component) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template insert<T>(stored_entity.read_index(), std::move(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        insert<T>(component_id, entity_id, T{component});
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template emplace<T>(stored_entity.read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline void world::erase(const component component_id, const entity entity_id) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template erase<T>(stored_entity.read_index());
    }
    template <typename T>
    inline bool world::erase_ok(const component component_id, const entity entity_id) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template erase_ok<T>(stored_entity.read_index());
    }

    template <typename T>
    inline storage &world::find_storage(const component component_id) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        return storages.at(stored_component.read_index());
    }
    template <typename T>
    inline const storage &world::find_storage(const component component_id) const {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        return storages.at(stored_component.read_index());
    }

    template <typename T>
    inline void world::insert_resource(const resource resource_id, T &&res) {
        const auto stored_resource = get_registered_resource(resource_id);
        resource_store.insert<T>(stored_resource.read_index(), std::move(res));
    }
    template <typename T>
    inline void world::insert_resource(const resource resource_id, const T &res) {
        const auto stored_resource = get_registered_resource(resource_id);
        resource_store.insert<T>(stored_resource.read_index(), res);
    }
    template <typename T, typename... Args>
    inline T &world::emplace_resource(const resource resource_id, Args &&...args) {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.emplace<T>(stored_resource.read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline T &world::find_resource(const resource resource_id) {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find<T>(stored_resource.read_index());
    }
    template <typename T>
    inline const T &world::find_resource(const resource resource_id) const {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find<T>(stored_resource.read_index());
    }
    template <typename T>
    inline auto world::find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>> {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find_ok<T>(stored_resource.read_index());
    }
    template <typename T>
    inline auto world::find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>> {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find_ok<T>(stored_resource.read_index());
    }

    template <typename ...Ts, typename ...Components>
    inline view_leading<Ts...> world::iter_leading(Components ...pools) {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter_leading() expects component identifiers as arguments"
        );
        return view_leading<Ts...>{
            std::make_tuple(
                std::ref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
    template <typename... Ts, typename... Components>
    inline view<Ts...> world::iter(Components... pools) {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter() expects component identifiers as arguments"
        );
        return view<Ts...>{
            std::make_tuple(
                std::ref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
}

#endif
