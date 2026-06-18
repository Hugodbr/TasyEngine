#pragma once
#include <optional>
#include <sol/sol.hpp>
#include <tasy_lua_component_registry.hpp>
#include <string_view>
#include <stack>

namespace tasy {

	struct engine;

	class lua_user
	{
	private:

		std::stack<std::vector<tasy::entity>> current_level_entities;

		// FIXME: investigate which parts of Lua are getting 'stuck'/'stored' in the .dll memory space,
		// making us not able to let the "normal" RAII of sol::state work, and forcing us to use an optional and reset it manually
		// before 'tasy::engine' as a whole runs its destructor. Because before running it, it has already freed the .dll.
		std::optional<sol::state> lua_state{sol::state{}};
		tasy::ComponentRegistry lua_component_registry{};

		// TODO: upgrade from pointer to reference
		// Do you need a pointer?
		// Would you accept a nullptr to be passed to this function?
		// If the answer to the previous question is no, then you should use a reference 
	public:
		bool init();

		template <typename T, typename... Args>
		inline void register_usertype(const std::string_view name, Args&&... args) {
			lua_state.value().new_usertype<T>(name, std::forward<Args>(args)...);
		}
		template <typename ...Args>
		inline void register_enum_readonly(const std::string_view name, Args&&... args) {
			lua_state.value().new_enum(name, std::forward<Args>(args)...);
		}


		template <typename T, typename AddFunctor>
		inline void insert_component_creation_functor(const std::string_view registry_name, AddFunctor&& add_functor) {
			lua_component_registry.register_component_type<T>(std::string{registry_name}, std::forward<AddFunctor>(add_functor));
		}

		tasy::entity instantiate(tasy::engine* engine, const std::string& path, int level=0);
		std::optional<tasy::entity> instantiate_ok(tasy::engine* engine, const std::string& path, int level = 0);

		bool load_level_ok(tasy::engine* engine, const std::string& level);

		void unload_all_levels(tasy::engine* engine);
		void unload_level(tasy::engine* engine);
		bool unload_level_ok(tasy::engine* engine);

		void load_lua_configuration(tasy::engine* engine, sol::table config_data);

		sol::state& get_lua_state() { return *lua_state; }
		tasy::ComponentRegistry &get_lua_component_registry() { return lua_component_registry; }

		void destroy();
	};
}

