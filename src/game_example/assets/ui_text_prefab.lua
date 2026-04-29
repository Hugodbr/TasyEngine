--you may want to use the same panel for several ui elements
my_panel = Panel(true)

table = {
    uitext = UIText.new()
}

table.uitext.panel = my_panel
table.uitext.text = "LUA HELLO"
table.uitext.font_path = "assets/Fonts/PS2P.ttf"
table.uitext.visible = true
table.uitext.color = Vec4(1,0,0,1)
table.uitext.pos = Vec2(0.5,0.5)
table.uitext.size = Vec2(0.3,0.3)
table.uitext.center = true
table.uitext.char_height = 32

return table;