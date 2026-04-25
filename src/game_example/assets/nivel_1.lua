local nivel = {}

-- Configuración general
nivel["Configuracion"] = {
    -- sky_dome = { 
    --     textura = "assets/2D/tiling.png", 
    --     curvatura = 30.0, 
    --     repeticion = 1.0 
    -- }
    sky_plane = {
        curvatura = 1.0,
        textura = "assets/2D/towers.jpg",
        repeticion = 1000,
        segmentos_en_y = 100,
        segmentos_en_x = 100,
        dibujar_primero = true,
        escala = 1000
    }
}

-- nivel["my_prefab"] = {
--     prefab = "assets/button_prefab.lua"
-- }

-- Camara con su tag
nivel["CamaraPrincipal"] = {
    -- prefab = "assets/prefabs/camera.lua"
    components = {
        tag_camera = TagCamera.new(),
        position = Position.new(Vec3.MakeVec3(12.0, 12.0, 12.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        camera_descriptor = CameraDescriptor.new(90, 0.1, 1000.0),
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 100.0, LightTypes.directional);
        -- light = Light.new(0, Vec3.MakeVec3(1,1,1), 1000000.0)
    }
}

-- nivel["LuzPrincipal"] = {
--     components = {
--         -- tipo 0 (LT_POINT), color (0.35, 0.35, 0.55), distancia 1000.0
--         light = Light.new(0, Vec3.MakeVec3(1,1,1), 1000000.0),
--         position = Position.new(Vec3.MakeVec3(5.0, 5.0, 5.0))
--     }
-- }

-- jugador en la coordenada X=500
nivel["MiJugador"] = {
    components = {
        -- etiqueta del jugador
        tag_player = TagPlayer.new(),
        
        -- posicion, usa el Vec3 que le enseñamos
        position = Position.new(Vec3.MakeVec3(0.0, 0.0, 0.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        -- world_image = Image2d.new("assets/2D/stone_bricks.png"),
        -- prueba de audio
        -- speaker = Speaker.new("sound.wav")
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("Sinbad.mesh")
    }
}
return nivel