table = {
    particle_generator = ParticleGenerator.make_particle_generator_default(),
}

table.particle_generator.emitter_type = EmitterType.point
table.particle_generator.particle_type = ParticleType.star
table.particle_generator.quota = 500
table.particle_generator.active = true
table.particle_generator.particle_size = Vec2(1,1)
table.particle_generator.emision_direction = Vec3(0,1,0)
table.particle_generator.start_spectrum_initial_color = Vec4(1,0,0,1)
table.particle_generator.end_spectrum_initial_color = Vec4(1,0,0,1)
table.particle_generator.angle = 30
table.particle_generator.time_to_live = 2
table.particle_generator.particles_per_second = 20
table.particle_generator.particles_initial_velocity = 100
table.particle_generator.force_for_particles_per_second = Vec3(0,-100,0)

return table;