#ifndef BUSTER_LEVEL_BUILDER_H
#define BUSTER_LEVEL_BUILDER_H

#include <godot_cpp/classes/environment.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/procedural_sky_material.hpp>

#include <vector>

namespace godot {

class Ball;
class Buster;
class Camera3D;
class DirectionalLight3D;
class Player;

// Chapter 1 - The Play Phase. A golden-hour meadow at the farm: the evening
// Buster's training began, and fetch was lovingly, permanently rejected.
// This class builds the scene and runs the chapter's game logic.
class LevelBuilder : public Node3D {
	GDCLASS(LevelBuilder, Node3D)

	Player *player = nullptr;
	Buster *buster = nullptr;
	Ball *ball = nullptr;
	Camera3D *camera = nullptr;
	DirectionalLight3D *sun = nullptr;
	Ref<Environment> env;
	Ref<ProceduralSkyMaterial> sky_mat;

	double anim_time = 0.0;
	bool action_was_pressed = false;
	double pet_cooldown = 0.0;
	int retrieves = 0;

	enum AnimKind { SWAY, FIREFLY, BUTTERFLY, CLOUD, WAG };
	struct Anim {
		int kind;
		Node3D *node;
		Vector3 base;
		double phase;
	};
	std::vector<Anim> anims;

	void add_ground_block(const Vector3 &p_center, const Vector3 &p_size, const Color &p_color);
	void decor_farmhouse(const Vector3 &p_pos);
	void decor_banyan(const Vector3 &p_pos, double p_scale);
	void decor_fence(double p_x0, double p_x1, double p_z);
	void decor_grass_and_flowers();
	void decor_pond(const Vector3 &p_pos);
	void decor_hills_and_sky();
	void decor_fireflies();
	void decor_butterflies();

	void build_environment();
	void build_meadow();
	void chapter_logic(double p_delta);

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;
};

} // namespace godot

#endif // BUSTER_LEVEL_BUILDER_H
