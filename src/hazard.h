#ifndef INDIA_HAZARD_H
#define INDIA_HAZARD_H

#include <godot_cpp/classes/area3d.hpp>

#include <vector>

namespace godot {

class MeshInstance3D;
class Node3D;
class OmniLight3D;

class Hazard : public Area3D {
	GDCLASS(Hazard, Area3D)

public:
	enum Type {
		DRAIN, // open sewage drain at the bottom of a road gap
		WIRE, // fallen / tangled live wires
		FIRE, // open burning of waste
		SMOG, // air-pollution zone
		TRAFFIC, // speeding vehicle, oscillates
		CRACKER, // fireworks that scare the dog
		GUTKA, // spit stains
		COW, // wandering cow, harmless but in the way
	};

private:
	int type = WIRE;
	Vector3 size = Vector3(1.6, 0.8, 2.0);
	double move_range = 0.0;
	double move_speed = 1.0;
	int variant = 0; // TRAFFIC: 0 = autorickshaw, 1 = lorry
	double anim_time = 0.0;
	double base_x = 0.0;
	double flash_timer = 0.0;
	double bang_timer = 2.0;
	bool player_inside = false;

	Node3D *visual = nullptr;
	std::vector<MeshInstance3D *> flames;
	std::vector<MeshInstance3D *> sparks;
	MeshInstance3D *flash_ball = nullptr;
	OmniLight3D *flash_light = nullptr;

	void build_visual();

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;

	void configure(int p_type, const Vector3 &p_size, double p_range = 0.0, double p_speed = 1.0, int p_variant = 0);

	void on_body_entered(Node3D *p_body);
	void on_body_exited(Node3D *p_body);

	void set_hazard_type(int p_type) { type = p_type; }
	int get_hazard_type() const { return type; }
};

} // namespace godot

#endif // INDIA_HAZARD_H
