#ifndef INDIA_COLLECTIBLE_H
#define INDIA_COLLECTIBLE_H

#include <godot_cpp/classes/area3d.hpp>

namespace godot {

class Node3D;

class Collectible : public Area3D {
	GDCLASS(Collectible, Area3D)

public:
	enum Type {
		FRUIT, // fresh mango
		PLASTIC, // litter you clean up
		ART, // wood carving / heritage craft
	};

private:
	int type = FRUIT;
	double anim_time = 0.0;
	Node3D *visual = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void configure(int p_type) { type = p_type; }
	void on_body_entered(Node3D *p_body);
};

} // namespace godot

#endif // INDIA_COLLECTIBLE_H
