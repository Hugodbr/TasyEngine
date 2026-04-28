--you may want to use the same panel for several ui elements
my_panel = Panel(true)

table = {
    image2d = Image2D.new()
}

table.image2d.panel = my_panel
table.image2d.image_path = "assets/2D/tiling.png"
table.image2d.pos = Vec2(0,0.0)
table.image2d.size = Vec2(0.2,0.2)
table.image2d.center = false
table.image2d.visible = true

return table;