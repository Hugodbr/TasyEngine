#include "tasy_lua_user.hpp"
#include <tasy_ecs.hpp>

namespace tasy {

    template <typename T>
    tasy::component register_component(tasy::ecs &ecs);
    template <typename T, typename AddFunctor, typename ...Bindings>
    tasy::component register_component_with_scripting(
        tasy::ecs &ecs,
        tasy::lua_user &binder,
        const std::string_view lua_name,
        const std::string_view registry_name,
        AddFunctor &&add_functor,
        Bindings&&... bindings
    );
    void register_engine_types(tasy::lua_user &binder);
    void register_engine_components(tasy::ecs &ecs, tasy::lua_user &binder);
    

    template <typename T>
    tasy::component register_component(tasy::ecs &ecs) {
        return ecs.register_component<T>();
    }
    template <typename T, typename AddFunctor, typename... Bindings>
    tasy::component register_component_with_scripting(
        tasy::ecs &ecs,
        tasy::lua_user &binder,
        const std::string_view lua_name,
        const std::string_view registry_name,
        AddFunctor &&add_functor,
        Bindings &&...bindings
    ) {
        const tasy::component component = register_component<T>(ecs);     
        binder.register_usertype<T>(lua_name, bindings...);
        binder.insert_component_creation_functor<T>(registry_name, std::forward<AddFunctor>(add_functor));
        return component;
    }
}