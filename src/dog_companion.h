#ifndef INDIA_DOG_COMPANION_H
#define INDIA_DOG_COMPANION_H

#include <godot_cpp/classes/node2d.hpp>

namespace godot {

class Player;

class DogCompanion : public Node2D {
	GDCLASS(DogCompanion, Node2D)

	Player *player = nullptr;
	bool scared = false;
	double anim_time = 0.0;
	double heart_timer = 0.0;
	double facing = 1.0;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;
	void _draw() override;

	void set_player(Player *p_player) { player = p_player; }
	void scare();
};

} // namespace godot

#endif // INDIA_DOG_COMPANION_H
