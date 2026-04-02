local nivel = {}
-- jugador en la coordenada X=500
nivel["MiJugador"] = {
    components = {
        -- etiqueta del jugador
        tag_player = TagPlayer.new(),
        
        -- posicion, usa el Vec3 que le enseñamos
        position = Position.new(Vec3(500.0, 0.0, -100.0))
    }
}
nivel["PokemonLegendario"] = {
    components = {
        position = Position.new(Vec3(0.0, 0.0, -500.0)),
        scale = Scale.new(Vec3(300.0, 300.0, 300.0)),
        rendering_entity = RenderingEntity.new("assets/3D/BSurfaceMesh.001.mesh")
    }
}
return nivel