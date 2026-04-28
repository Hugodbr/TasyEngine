--you may want to use the same panel for several ui elements
-- my_panel = Panel(true)

-- table = {
--     button = Button.new()
-- }
-- table.button.panel = my_panel
-- table.button.idle_image = "assets/2D/idle.png"
-- table.button.hover_image = "assets/2D/hovering.png"
-- table.button.pressed_image = "assets/2D/pressed.png"
-- table.button.pos = Vec2(0,0.8)
-- table.button.size = Vec2(0.3,0.2)
-- table.button.center = false
-- table.button.visible = true

table = {
    image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
        "assets/2D/idle.png", Rect.MakeRectCorner(Vec2.MakeVec2(0.0, 0.8), Vec2.MakeVec2(0.3, 0.2)), PanelAuto.new(true)
    ),
    button = Button.MakeButton("assets/2D/idle.png", "assets/2D/hovering.png", "assets/2D/pressed.png")
}

return table;