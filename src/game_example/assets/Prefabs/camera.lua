-- Camara con su tag
return {
    tag_camera = TagCamera.new(),
    position = Position.new(Vec3(12.0, 12.0, 12.0)),
    orientation = Orientation.make_orientation_default(),
    scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
    camera = Camera.new()
}