#include "tasy_physics_system.hpp"
namespace tasy {
	void physics_system::add_command(add_collider_cmd cmd)
	{
		a_c_cmds.push(cmd);
	}
	void physics_system::add_command(add_force_cmd cmd)
	{
		a_f_cmds.push(cmd);
	}
	void physics_system::add_command(velocity_change_cmd cmd)
	{
		v_c_cmds.push(cmd);
	}
	//void physics_system::add_command(physics_cmd cmd)
	//{
	//	cmds.push(cmd);
	//}
	void physics_system::init()
	{
		//cmds = std::queue<physics_cmd>();
	}
	void physics_system::update()
	{
		// TODO: CREATE COMMANDS FROM GAME STATE
		export_commands();
	}
	void physics_system::export_commands()
	{
		while (!a_c_cmds.empty()) {
			//TODO
		}
		while (!a_f_cmds.empty()) {
			//TODO
		}
		while (!v_c_cmds.empty()) {
			//TODO
		}


		//while (!cmds.empty()) {
		//	physics_cmd& cmd = cmds.front();
		//	switch (cmd.type) {
		//	case ADD_COLLIDER_CMD:
		//		// TODO
		//		break;
		//	case ADD_FORCE_CMD:
		//		// TODO
		//		break;
		//	case VELOCITY_CHANGE_CMD:
		//		// TODO
		//		break;
		//	}
		//	cmds.pop();
		//}
		
	}
}

