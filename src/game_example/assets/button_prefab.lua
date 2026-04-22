--you may want to use the same panel for several ui elements
my_panel = Panel(true)

table = {
    button = {
        panel = my_panel,
        default_image = "assets/2D/idle.png",
        hovering_image = "assets/2D/hovering.png",
        pressed_image = "assets/2D/pressed.png",
        pos = Vec2(0,0.8),
        size = Vec2(0.3,0.2),
        center = false
    }
}

return table;