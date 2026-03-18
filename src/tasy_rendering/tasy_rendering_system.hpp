#ifndef TASY_RENDERING
#define TASY_RENDERING

#include <../tasy_ecs/tasy_world.hpp>
#include <2d_rendering/tasy_ui.hpp>
#include <../tasy_input/tasy_input.hpp>

#include <2d_rendering/components/tasy_button.hpp>
namespace tasy {

	struct rendering_system {
        void init(tasy::world& world, int screen_w, int screen_h);
        void update(tasy::world& world, tasy::input& input);

        component getButtonComponent() { return button_component; };

    private:

        component button_component{};
        component image_component{};

        TasyUI ui{ 0,0 };

        void updateButton(button& btn, tasy::input& input);
	};
}
#endif // !TASY_RENDERING
