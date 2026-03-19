local nivel = {}

-- jugador en la coordenada X=500
nivel["MiJugador"] = {
    components = {
        -- etiqueta del jugador
        tag_player = TagPlayer.new(),
        
        -- posicion, usa el Vec3 que le enseñamos
        position = Position.new(Vec3.new(500.0, 0.0, -100.0))
    }
}

return nivel