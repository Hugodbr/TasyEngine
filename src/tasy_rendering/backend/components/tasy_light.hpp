#ifndef TASY_LIGHT 
#define TASY_LIGHT

#include "../tasy_rendering_types.hpp"

namespace tasy{
    using light_id_t = rendering_scene_object_identifier;
    // FIXME: Define light_id_t here, instead of grabbing the definition from the parent directory
struct light{
    enum types : uint8_t{
        LT_POINT, //Point light sources give off light equally in all directions, so require only position not direction.
        LT_DIRECTIONAL, //Directional lights simulate parallel light beams from a distant source, hence have direction but no position.
        LT_SPOTLIGHT, //Spotlights simulate a cone of light from a source so require position and direction, plus extra values for falloff.
        LT_RECLIGHT //A rectangular area light, requires position, direction, width and height.
    };
    /**
     * Stores the unique identifier of the camera this entity holds. 
     */
    light_id_t light_id;
    
    vec3_f32 color;
    /**
     * This is the range in which light has its maximum intensity
     * After changing this parameter tasy will convey it to the render system at the end of the frame
     */
    float range;
    /**
     * Stores which tipe of light this is. 
     * Cannot be changed after construction. 
     * Light types are found on tasy::light::types
     */
    types light_type;
};
    struct light_descriptor {
        vec3_f32 color;
        float range;
        light::types light_type;
    };

    inline constexpr light make_light_default() {
        light l;
        l.color = tasy::vec3_f32{ 1,1,1 };
        l.range = 1000;
        l.light_type = light::LT_POINT;
        return l;
    }
}

#endif