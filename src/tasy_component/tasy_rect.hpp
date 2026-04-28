#ifndef TASY_RECT
#define TASY_RECT

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    // NOTE: A rect always has the same data: position and scale
    struct rect {
        vec2_f32 position; // Numero del 0 al 1
        vec2_f32 scale; // Numero del 0 al 1
        // FIXME: REMOVE
        bool center;
    };

    // NOTE: what differs is how we interpret rects
    //      - rect_centered: position is the center of the rect
    //      - rect_corner: position is the upper left corner of the rect
    using rect_centered = rect;
    using rect_corner = rect;

    // struct rect{
    //     // el 1 dice que use solo un bit para guardar esta variable
    //     // ^^^ @Eric11195 eso no es del todo correcto. "Bit-packing" sólo se aplica si hubiera más variables
    //     //     a continuación de esta, y se reservan tantos bits hasta llegar al tamaño de la unidad de almacenamiento (en este caso, 8 bits para un uint8_t).
    //     //     Aquí, como no continuan más variables, el booleano ocupa 8 bits enteros, aunque hará máscara de bits para sólo leer el primero.
    //     //     Y tras ello, se aplicará el padding correspondiente al struct: 4 bytes, por lo que el struct ocupará 12 bytes en total.
    //     bool center : 1 = false; // False: La posicion desde la esquina superior izquierda; True: La posicion desde el centro de la imagen
    // };

    inline constexpr rect_centered make_rect_centered(vec2_f32 position, vec2_f32 scale) {
        return rect_centered{position, scale, true};
    }
    inline constexpr rect_corner make_rect_corner(vec2_f32 position, vec2_f32 scale) {
        return rect_corner{position, scale, false};
    }
}

#endif