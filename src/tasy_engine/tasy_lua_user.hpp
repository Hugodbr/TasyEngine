#pragma once
#include <optional>
#include <sol/sol.hpp>
#include <tasy_lua_component_registry.hpp>

namespace tasy {

	struct engine;

	class lua_user
	{
	private:

		std::vector<tasy::entity> current_level_entities;

		// FIXME: investigate which parts of Lua are getting 'stuck'/'stored' in the .dll memory space,
		// making us not able to let the "normal" RAII of sol::state work, and forcing us to use an optional and reset it manually
		// before 'tasy::engine' as a whole runs its destructor. Because before running it, it has already freed the .dll.
		std::optional<sol::state> lua_state{sol::state{}};
		tasy::ComponentRegistry lua_component_registry{};

		// TODO: upgrade from pointer to reference
		// Do you need a pointer?
		// Would you accept a nullptr to be passed to this function?
		// If the answer to the previous question is no, then you should use a reference 
		void initialize_general_component_lua(tasy::engine* engine);

		void initialize_audio_component_lua(tasy::engine* engine);

		void initialize_UI_component_lua(tasy::engine* engine);

		void initialize_physics_component_lua(tasy::engine* engine);

	public:
		void init(tasy::engine* engine);

		void initialize_engine_component_lua(tasy::engine* engine);

		void instantiate(tasy::engine* engine, const std::string& path);

		void load_level(tasy::engine* engine, const std::string& level);

		void unload_level(tasy::engine* engine);

		void load_lua_configuration(tasy::engine* engine, sol::table config_data);

		sol::state& get_lua_state() { return *lua_state; }
		tasy::ComponentRegistry &get_lua_component_registry() { return lua_component_registry; }

		void destroy();
	};
}

