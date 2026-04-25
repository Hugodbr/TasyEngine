#ifndef TASY_PANEL_HPP
#define TASY_PANEL_HPP

#include "../tasy_ui.hpp"

namespace tasy
{
    struct panel_identifier {
        tasy::panel id; 
    };
    struct panel_auto {
        bool visible;
    };

    inline constexpr panel_identifier make_panel_identifier(const tasy::panel::value_type index) {
        return panel_identifier{ .id = tasy::make_identifier_from_valid<panel>(index) };
    }
} // namespace tasy


#endif
