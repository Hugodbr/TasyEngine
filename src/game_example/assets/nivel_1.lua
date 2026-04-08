local nivel = {}

-- Camara con su tag
 nivel["CamaraPrincipal"] = {
     components = {
         tag_camera = TagCamera.new(),
         position = Position.new(Vec3(-5.0, 5.0, 5.0)),
         orientation = Orientation.new(),
         scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
         camera = Camera.new()
     }
}

-- nivel["LuzPrincipal"] = {
--     components = {
--         -- tipo 0 (LT_POINT), color (0.35, 0.35, 0.55), distancia 1000.0
--         light = Light.new(0, Vec3(1,1,1), 1000000.0),
--         position = Position.new(Vec3(-20.0, 20.0, 20.0))
--     }
-- }

-- jugador en la coordenada X=500
nivel["MiJugador"] = {
    components = {
        -- etiqueta del jugador
        tag_player = TagPlayer.new(),
        
        -- posicion, usa el Vec3 que le enseñamos
        position = Position.new(Vec3(0.0, 0.0, 0.0)),

        -- prueba de audio
        speaker = Speaker.new("sound.wav")

    }
}

-- GENERAMOS UNOS CUANTOS POKEMON PARA PROBAR
local filas = 5
local columnas = 5
local separacion = 2.0

-- Desplazamiento inicial para que no aparezcan encima de la cámara
local origen_X = 0.0
local origen_Z = 0.0 

for i = 0, filas - 1 do
    for j = 0, columnas - 1 do
        
        -- 1. Creamos un nombre único para la tabla (ej: "Pokemon_2_3")
        local nombre_entidad = "Pokemon_" .. tostring(i) .. "_" .. tostring(j)
        
        -- 2. Calculamos sus coordenadas X y Z exactas en la cuadrícula
        local pos_X = origen_X + (i * separacion)
        local pos_Y = 0.0 -- A ras de suelo
        local pos_Z = origen_Z + (j * separacion)
        
        -- 3. Lo inyectamos en la tabla del nivel
        nivel[nombre_entidad] = {
            components = {
                position = Position.new(Vec3(pos_X, pos_Y, pos_Z)),
                scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
                rendering_entity = RenderingEntity.new("assets/3D/BSurfaceMesh.001.mesh")
            }
        }
        
    end
end
return nivel