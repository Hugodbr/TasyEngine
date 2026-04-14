#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <type_traits>
#include <tuple>
#include <functional>
#include <optional>
#include <tasy_sparse_set.hpp>
#include <tasy_type_traits.hpp>
#include <tasy_registry.hpp>
#include "tasy_entity.hpp"
#include "tasy_component.hpp"
#include "tasy_resource.hpp"
#include "world/tasy_storage.hpp"
#include "world/tasy_view_leading.hpp"
#include "world/tasy_view.hpp"

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE: tasy_engine tiene una capa de abstracción más sobre todo esto. Ver los comentarios en tasy_engine.hpp
 * Es posible que no necesites acceder aquí
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * HOW TO USE:
 * El ciclo normal de uso con entidades es:
    * int id = allocate_entity();
    * register_entity(id);
    * id = get_registered_entity(id).raw();
        * //usar la entidad para añadirle componentes
    * unregister_entity(id); //esto la borra, no se puede usar a partir de aquí
    * free_entity(id);
 * 
 * El ciclo normal de uso de componentes es:
    * //Hacer estas dos solo una vez por tipo de componente.
    * int velocity_id = allocate_component();
    * register_component(velocity_id);
    * velocity_id = get_registered_component(velocity_id).raw();
        * //Añadir este tipo de componente a la entidad que sea y usarlo
        * insert<velocity_type>(velocity_id, entity_id, velocity_type{0,0,1}); 
            * //o emplace<velocity_type>(velocity_id, entity_id, 0, 0, 1)
        * velocity_type& vel = find<velocity_type>(velocity_id, entity_id);
        * erase<velocity_type>(velocity_id,entity_id);
    * unregister_component(velocity_id);
    * free_component(velocity_id);
 * 
 * El ciclo normal de uso de resources:
    * int resource_id = allocate_resource();
    * register_resource(resource_id);
    * resource_id = get_registered_resource(resource_id);
        * //Hacer cosas con el recurso
        * insert_resource<resource_type>(resource_id, resource_type{arg1,arg2});
        * // o emplace_resource<resource_type>(resource_id,resource_type(arg1,arg2));
        * resource_type& t = find_resource<resource_type>(resource_id)
    * unregister_resource(resource_id);
    * free_resource(resource_id);
 * 
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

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

        void destroy_storages_raw();
        void destroy_raw();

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
        
        void register_component_sized(const component id, const std::size_t component_size);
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
         * Obtiene un identificador único libre para un nuevo recurso. Esta llamado no crea un recurso, ni reserva memoria ni absolutamente nada que modifique el estado de este struct
         * Tan solo devuelve un identificador que este libre, ni siquiera lo marca como ocupado. Eso es cosa de la función register_resource
         */
        resource allocate_resource();
        /**
         * recibe como argumento un identificador de recurso único y lo convierte en un recurso valido. A partir de la llamada a esta función se puede almacenar, ver y modificar
         * un recurso con el id aportado
         */
        template <typename T>
        void register_resource(const resource id, T &&res);
        template <typename T>
        void register_resource(const resource id, const T &res);
        template <typename T, typename... Args>
        T &register_resource(const resource id, Args &&...args);
        /**
         * A partir de esta llamada el resource_id pasado como argumento deja de ser valido, se elimina el recurso con dicho id. Y hacer llamadas con dicho resource_di resultará en un error
         */
        void unregister_resource(const resource id);
        /**
         * A partir de esta llamada el recource id previamente deregistrado con unregister_resource puede ser asignado de nuevo a otro recurso distinto a partir de allocate_resource
         */
        void free_resource(const resource id);


        /**
         * Esta función devuelve una referncia al componente del tipo component_id que esta attachado a la entidad entity_id.
         * Es necesario especificar con una plantilla el tipo del componente que queremos obtener. 
         * En caso de especificar un tipo distinto al real que guarda el componente el comportamiento de esta función es indefinido
         * Ejemplo:
             * find<tasy::position>(position_id, player_entity_id)
         * Esta función lanzará excepción si el id de la entidad o el componente no está registrado o si dicha entidad no tiene ese componente
         */
        template <typename T>
        T &find(const component component_id, const entity entity_id);
        /**
         * Esta función devuelve una referencia constante al componente del tipo component_id que esta attachado a la entidad entity_id.
         * Es necesario especificar con una plantilla el tipo del componente que queremos obtener. 
         * En caso de especificar un tipo distinto al real que guarda el componente el comportamiento de esta función es indefinido
         * Ejemplo:
            * find<tasy::position>(position_id, player_entity_id)
         * Esta función lanzará excepción si el id de la entidad o el componente no está registrado o si dicha entidad no tiene ese componente
         */
        template <typename T>
        const T &find(const component component_id, const entity entity_id) const;

        /**
         * Esta función devuelve una referencia al componente del tipo component_id que esta attachado a la entidad entity_id.
         * Es necesario especificar con una plantilla el tipo del componente que queremos obtener. 
         * En caso de especificar un tipo distinto al real que guarda el componente el comportamiento de esta función es indefinido
         * Ejemplo:
            * auto find_result = find_ok<tasy::position>(position_id, player_entity_id)
            * if(find_result){ Do things with component}
            * else { component could no be found}
         * Esta función devolvera std::nullopt_t si el id de la entidad o el componente no está registrado o si dicha entidad no tiene ese componente
         */
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        /**
         * Esta función devuelve una referencia constante al componente del tipo component_id que esta attachado a la entidad entity_id.
         * Es necesario especificar con una plantilla el tipo del componente que queremos obtener. 
         * En caso de especificar un tipo distinto al real que guarda el componente el comportamiento de esta función es indefinido
         * Ejemplo:
            * auto find_result = find_ok<tasy::position>(position_id, player_entity_id)
            * if(find_result){ Do things with component}
            * else { component could no be found}
         * Esta función devolvera std::nullopt_t si el id de la entidad o el componente no está registrado o si dicha entidad no tiene ese componente
         */
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;

        /**
         * Esta función recibe un struct componente, y se lo attacha a la entidad "entity_id", en el tipo de componente component_id
         * En el caso de insertar un componente de un tipo distinto al real de ese component_id, el comporamiento de esta función es indefinido
         * Ej:
            * insert(position_id, entidad_player_id, position{ vec3{x,y,z}});
         * Lanza excepción si el id de la entidad o el componente no están registrados o si ya tiene un componente de ese tippo
         */
        template <typename T>
        void insert(const component component_id, const entity entity_id, T &&component);
        /**
         * Esta función recibe un struct componente constante, hace una copia de este y le attacha esta última a la entidad "entity_id", en el tipo de componente component_id
         * En el caso de insertar un componente de un tipo distinto al real de ese component_id, el comporamiento de esta función es indefinido
         * Ej:
            * const position pos = position{ vec3{x,y,z}}
            * insert(position_id, entidad_player_id, pos);
         * Lanza excepción si el id de la entidad o el componente no están registrados o si ya tiene un componente de ese tippo
         */
        template <typename T>
        void insert(const component component_id, const entity entity_id, const T &component);
        /**
         * Esta función recibe los parametros del constructor del tipo T a crear, la crea con esos parametros y la attacha esta última a la entidad "entity_id", en el tipo de componente component_id
         * En el caso de insertar un componente de un tipo distinto al real de ese component_id, el comporamiento de esta función es indefinido
         * Ej:
            * emplace<position>(position_id, entidad_player_id, x_pos,y_pos,z_pos)
         * Lanza excepción si el id de la entidad o el componente no están registrados, o si los parametros no se corresponden con un constructor valido del tipo T
         */
        template <typename T, typename... Args>
        T &emplace(const component component_id, const entity entity_id, Args &&...args);

        /**
         * Borra de la entidad entity_id el componente con id component_id.
         * Lanza excepción si el id del componente o la entidad no existen, o si dicha entidad no tiene un componente de ese tipo
         */
        template <typename T>
        void erase(const component component_id, const entity entity_id);
        /**
         * Borra de la entidad entity_id el componente con id component_id.
         * Devuelve false si el id del componente o la entidad no existen, o si dicha entidad no tiene un componente de ese tipo
         * Devuelve true si el componente pudo borrarse exitosamente
         */
        template <typename T>
        bool erase_ok(const component component_id, const entity entity_id);
        

        /** TODO: verification of runtime size of type and alignement. OR even RTTI check.
         * Devuelve lo que es efectivamente un sparse set con todos los componentes del tipo component_id attachados a entidades
         * El sparse_set propiamente dicho se accede con: returned_storage.components
         */
        template <typename T>
        storage &find_storage(const component component_id);
        /** TODO: verification of runtime size of type and alignement. OR even RTTI check.
         * Devuelve lo que es efectivamente un sparse set con todos los componentes del tipo component_id attachados a entidades
         * El sparse_set propiamente dicho se accede con: returned_storage.components
         */
        template <typename T>
        const storage &find_storage(const component component_id) const;

        
        /**
         * Devuelve una referencia al recurso identificado por resource_id. 
         * Si el tipo de la plantilla (T) no coincide con el tipo original del recurso el comportamiento de esta función es indefinido
         * Lanza un error si ese resource_id no está registrado o si no existe un componente de ese tipo
         * Ej:
            * find_resource<points>(points_resoruce_id)
        */
        template <typename T>
        T &find_resource(const resource resource_id);
        /**
         * Devuelve una referencia al recurso identificado por resource_id. 
         * Si el tipo de la plantilla (T) no coincide con el tipo original del recurso el comportamiento de esta función es indefinido
         * Lanza un error si ese resource_id no está registrado o si no existe un componente de ese tipo
         * Ej:
            * find_resource_points(points_resource_id)
        */
        template <typename T>
        const T &find_resource(const resource resource_id) const;
        /**
         * Devuelve una referencia al recurso identificado por resource_id. 
         * Si el tipo de la plantilla (T) no coincide con el tipo original del recurso el comportamiento de esta función es indefinido
         * Devuelve std::nullopt_t si ese resource_id no está registrado o si no existe un componente de ese tipo
         * Ej:
            * auto find_return_value = find_resource_ok<points>(points_resource_id);
            * if(find_return_value) { do things with resource}
            * else { resource could not be found}
        */
        template <typename T>
        auto find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        /**
         * Devuelve una referencia al recurso identificado por resource_id. 
         * Si el tipo de la plantilla (T) no coincide con el tipo original del recurso el comportamiento de esta función es indefinido
         * Devuelve std::nullopt_t si ese resource_id no está registrado o si no existe un componente de ese tipo
         * Ej:
            * auto find_return_value = find_resource_ok<points>(points_resource_id);
            * if(find_return_value) { do things with resource}
            * else { resource could not be found}
        */
        template <typename T>
        auto find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;

		bool has_component(const entity, const component component_id) const;

        size_t get_number_of_components() const;

        /**
         * Devuelve el identificador actualizado de una entidad. Es importante llamar a esta función después de registrar o modificar a una entidad
         * Al hacerlo actualizamos el id que nos pudiese haber dado el allocate.
         * Esto es así, porque después de registrarlos o modificarlos varios flags contenidos en tasy::entity_id pueden haber cambiado, 
         * y el id dejaría de corresponderse con el real
         */
        tasy::entity_id get_registered_entity(const entity id) const;
        /**
         * Devuelve el identificador actualizado de un componente. Es importante llamar a esta función después de registrar o modifcar un componente
         * Al hacerlo actualizamos el id que nos pudiese haber dado el allocate.
         * Esto es así, porque después de registrarlos o modificarlos varios flags contenidos en tasy::component_id pueden haber cambiado, 
         * y el id dejaría de corresponderse con el real
         */
        tasy::component_id get_registered_component(const component id) const;
        /**
         * Devuelve el identificador actualizado de un resource. Es importante llamar a esta función después de registrar o modificar un resource
         * Al hacerlo actualizamos el id que nos pudiese haber dado el allocate.
         * Esto es así, porque después de registrarlos o modificarlos varios flags contenidos en tasy::resource_id pueden haber cambiado, 
         * y el id dejaría de corresponderse con el real
         */
        tasy::resource_id get_registered_resource(const resource id) const;

        /**
         * Permite iterar todas las entidades que contengan todos los componentes especificados en la plantilla.
         * Esta función comprueba cual es el componente de los aportados que menos entidades contienen.
         * Se recomienda encarecidamente usar iter_leading si se conoce lo anterior, pues mejorará el rendimiento considerablemente
         * Ej:
            * //sabemos que hay más entidades con componente posición que velocidad
            * auto view_leading = world.iter_leading<position &, const velocity>(component_position, component_velocity);
            * for (auto [entity, pos, vel] : view_leading) {
            *   //entity contiene el id de la entidad siendo iterada
            *   // vel contiene una referencia al componente velocidad siendo iterado
            *   // pos contiene una referencia al componente posición siendo iterado
            * }
    
         */
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools) const;
        /**
         * Permite iterar todas las entidades que contengan todos los componentes especificados en la plantilla.
         * Es importante escribir primero el componente que menos entidades tienen para mejorar el rendimiento.
         * Si no estamos seguros de cual es el componente más infrecuente de los que necesitamos se puede usar tasy::worls::iter
         * Ej:
            * auto view = world.iter<const velocity &, const position &>(component_velocity_id, component_position_id);
            * for (auto [entity, vel, pos] : view) {
            *   //entity contiene el id de la entidad siendo iterada
            *   // vel contiene una referencia al componente velocidad siendo iterado
            *   // pos contiene una referencia al componente posición siendo iterado
            * }
         */
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools) const;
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
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template insert<T>(stored_entity.read_index(), std::move(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
        insert<T>(component_id, entity_id, T{component});
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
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
    inline void world::register_resource(const resource id, T &&res)
    {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        resource_store.insert<T>(stored.read_index(), std::move(res));
    }
    template <typename T>
    inline void world::register_resource(const resource id, const T &res) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        resource_store.insert<T>(stored.read_index(), res);
    }
    template <typename T, typename... Args>
    inline T &world::register_resource(const resource id, Args &&...args) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        return resource_store.emplace<T>(stored.read_index(), std::forward<Args>(args)...);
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
    template <typename ...Ts, typename ...Components>
    inline view_leading<Ts...> world::iter_leading(Components ...pools) const {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter_leading() expects component identifiers as arguments"
        );
        return view_leading<Ts...>{
            std::make_tuple(
                std::cref<typename std::pair<storage, Ts>::first_type>(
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

    template <typename... Ts, typename... Components>
    inline view<Ts...> world::iter(Components... pools) const {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter() expects component identifiers as arguments"
        );
        return view<Ts...>{
            std::make_tuple(
                std::cref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
}

#endif
