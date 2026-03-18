#ifndef TASY_PHYSICS_SYSTEM
#define TASY_PHYSICS_SYSTEM
#include "backend/tasy_physics_types.hpp"
#include <queue>
namespace tasy {
	class physics_system {
	public:
		//TODO: Port to physics_cmd
		
		void add_command(add_collider_cmd);
		void add_command(add_force_cmd);
		void add_command(velocity_change_cmd);
		//void add_command(physics_cmd);

	private:
		void init();
		void update();

		void export_commands();

		std::queue<add_collider_cmd> a_c_cmds;
		std::queue<add_force_cmd> a_f_cmds;
		std::queue<velocity_change_cmd> v_c_cmds;
		//std::queue<physics_cmd> cmds;
	};
}
#endif // !TASY_PHYSICS_SYSTEM