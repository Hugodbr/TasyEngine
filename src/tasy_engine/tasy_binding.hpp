#ifndef TASY_BINDING_HPP
#define TASY_BINDING_HPP

#include "tasy_lua_user.hpp"
#include <tasy_ecs.hpp>

namespace tasy {
    template <typename T>
    tasy::component register_component(tasy::ecs &ecs);
    template <typename T, typename AddFunctor, typename ...Bindings>
    void register_scripting_type(
        tasy::lua_user &binder,
        const std::string_view typename_lua,
        const std::string_view component_name_lua,
        AddFunctor &&add_functor,
        Bindings&&... bindings
    );
    template <typename T, typename AddFunctor, typename ...Bindings>
    tasy::component register_component_with_scripting(
        tasy::ecs &ecs,
        tasy::lua_user &binder,
        const std::string_view typename_lua,
        const std::string_view component_name_lua,
        AddFunctor &&add_functor,
        Bindings&&... bindings
    );
    void register_engine_types(tasy::lua_user &binder);

    // struct engine;
    void register_engine_descriptors(tasy::engine &engine, tasy::lua_user &binder);
    void register_engine_components(tasy::engine &engine, tasy::ecs &ecs, tasy::lua_user &binder);
    

    template <typename T>
    inline tasy::component register_component(tasy::ecs &ecs) {
        return ecs.register_component<T>();
    }
    template <typename T, typename AddFunctor, typename... Bindings>
    void register_scripting_type(
        tasy::lua_user &binder,
        const std::string_view typename_lua,
        const std::string_view component_name_lua,
        AddFunctor &&add_functor,
        Bindings &&...bindings
    ) {
        binder.register_usertype<T>(typename_lua, std::forward<Bindings>(bindings)...);
        binder.insert_component_creation_functor<T>(component_name_lua, std::forward<AddFunctor>(add_functor));
    }
    template <typename T, typename AddFunctor, typename... Bindings>
    inline tasy::component register_component_with_scripting(
        tasy::ecs &ecs,
        tasy::lua_user &binder,
        const std::string_view typename_lua,
        const std::string_view component_name_lua,
        AddFunctor &&add_functor,
        Bindings &&...bindings)
    {
        const tasy::component component = register_component<T>(ecs);
        register_scripting_type<T>(binder, typename_lua, component_name_lua, std::forward<AddFunctor>(add_functor), std::forward<Bindings>(bindings)...);
        return component;
    }
}

#endif
