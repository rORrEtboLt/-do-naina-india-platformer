#ifndef INDIA_LEVEL_BUILDER_H
#define INDIA_LEVEL_BUILDER_H

#include <godot_cpp/classes/environment.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/procedural_sky_material.hpp>

#include <vector>

namespace godot {

class Camera3D;
class Collectible;
class DirectionalLight3D;
class Hazard;
class Player;

// Builds the whole 3D world and drives the environment: the sky, fog and sun
// clear from smog-brown to Himalayan blue as the player travels east.
// Level layout is authored in the original 2D pixel coordinates and mapped
// to metres (50 px = 1 m), X east, Y up, Z toward the camera.
class LevelBuilder : public Node3D {
	GDCLASS(LevelBuilder, Node3D)

	Player *player = nullptr;
	Camera3D *camera = nullptr;
	DirectionalLight3D *sun = nullptr;
	Ref<Environment> env;
	Ref<ProceduralSkyMaterial> sky_mat;
	double anim_time = 0.0;

	struct Anim { // gently bobbing decor (waterfall mist, birds)
		Node3D *node;
		Vector3 base;
		double phase;
		double amplitude;
		double drift; // X drift per second (birds)
	};
	std::vector<Anim> anims;

	// Layout helpers take the original 2D pixel coordinates
	static Vector3 P(double p_x_px, double p_y_px, double p_z = 0.0);
	void add_block_px(double p_x_px, double p_y_px, double p_w_px, double p_h_px, const Color &p_color, double p_depth = 8.0);
	void add_ground(double p_x0_px, double p_x1_px, const Color &p_color);
	void add_drain(double p_x0_px, double p_x1_px);
	Hazard *add_hazard(int p_type, const Vector3 &p_pos, const Vector3 &p_size, double p_range = 0.0, double p_speed = 1.0, int p_variant = 0);
	Collectible *add_collectible(int p_type, const Vector3 &p_pos);
	void add_checkpoint(const Vector3 &p_pos, bool p_finish);
	void add_moving_platform(int p_style, const Vector3 &p_pos, const Vector3 &p_move_offset, double p_period);

	// Decor builders (positions in metres, anchored at ground level)
	void decor_building(const Vector3 &p_pos, double p_scale);
	void decor_pole(const Vector3 &p_pos);
	void decor_flags(const Vector3 &p_pos);
	void decor_tree(const Vector3 &p_pos, double p_scale);
	void decor_peacock(const Vector3 &p_pos);
	void decor_deer(const Vector3 &p_pos);
	void decor_waterfall(const Vector3 &p_pos);
	void decor_shrine(const Vector3 &p_pos, double p_scale);
	void decor_friendly_dog(const Vector3 &p_pos);
	void decor_mountains();

	void build_environment();
	void build_level();

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;
};

} // namespace godot

#endif // INDIA_LEVEL_BUILDER_H
