#pragma once
#include <optional>
#include <sol/sol.hpp>
#include <tasy_lua_component_registry.hpp>
#include <string_view>
#include <stack>
#include <unordered_set>

namespace tasy {

	struct engine;

	class lua_user
	{
	private:

		std::stack<std::vector<tasy::entity>> current_level_entities;

		// making us not able to let the "normal" RAII of sol::state work, and forcing us to use an optional and reset it manually
		// before 'tasy::engine' as a whole runs its destructor. Because before running it, it has already freed the .dll.
		std::optional<sol::state> lua_state{sol::state{}};
		tasy::ComponentRegistry lua_component_registry{};

	public:

		/*
		* Initialize Lua and Sol
		*/
		bool init();

		/*
		* Allow register own types and use in lua file 
		*/
		template <typename T, typename... Args>
		inline void register_usertype(const std::string_view name, Args&&... args) {
			lua_state.value().new_usertype<T>(name, std::forward<Args>(args)...);
		}
		template <typename ...Args>
		inline void register_enum_readonly(const std::string_view name, Args&&... args) {
			lua_state.value().new_enum(name, std::forward<Args>(args)...);
		}

		//Add a Create function for the T type on the component registry of Lua
		template <typename T, typename AddFunctor>
		inline void insert_component_creation_functor(const std::string_view registry_name, AddFunctor&& add_functor) {
			lua_component_registry.register_component_type<T>(std::string{registry_name}, std::forward<AddFunctor>(add_functor));
		}

		//Create a new entity for a lua prefab
		tasy::entity instantiate(tasy::engine* engine, const std::string& path, int level=0);
		std::optional<tasy::entity> instantiate_ok(tasy::engine* engine, const std::string& path, int level = 0);

		//Load a lua level
		bool load_level_ok(tasy::engine* engine, const std::string& level);

		//Unload lua levels
		void unload_all_levels(tasy::engine* engine);
		void unload_level(tasy::engine* engine);
		bool unload_level_ok(tasy::engine* engine);

		//Load lua configuration
		void load_lua_configuration(tasy::engine* engine, sol::table config_data);

		//Return the state of lua
		sol::state& get_lua_state() { return *lua_state; }
		tasy::ComponentRegistry &get_lua_component_registry() { return lua_component_registry; }

		void destroy();

		// Recursively reads every lua file under root_dir and checks declared component. Returns false if any file has an unregistered component name or a broken invariant
		bool validate_lua_assets_ok(const std::string& root_dir);

		private:

		bool check_physics_invariants(const std::unordered_set<std::string>& component_names);
		bool validate_components_table(const sol::table& components, const std::string& file_path);
	};
}

