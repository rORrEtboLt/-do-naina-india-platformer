#ifndef INDIA_HAZARD_H
#define INDIA_HAZARD_H

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

class Hazard : public Area2D {
	GDCLASS(Hazard, Area2D)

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
	Vector2 size = Vector2(80, 40);
	double move_range = 0.0;
	double move_speed = 1.0;
	int variant = 0; // TRAFFIC: 0 = autorickshaw, 1 = lorry
	double anim_time = 0.0;
	double base_x = 0.0;
	double flash_timer = 0.0;
	double bang_timer = 2.0;
	bool player_inside = false;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;
	void _draw() override;

	void configure(int p_type, const Vector2 &p_size, double p_range = 0.0, double p_speed = 1.0, int p_variant = 0);

	void on_body_entered(Node2D *p_body);
	void on_body_exited(Node2D *p_body);

	void set_hazard_type(int p_type) { type = p_type; }
	int get_hazard_type() const { return type; }
};

} // namespace godot

#endif // INDIA_HAZARD_H
