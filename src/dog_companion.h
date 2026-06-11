#ifndef INDIA_DOG_COMPANION_H
#define INDIA_DOG_COMPANION_H

#include <godot_cpp/classes/node3d.hpp>

namespace godot {

class MeshInstance3D;
class Player;

class DogCompanion : public Node3D {
	GDCLASS(DogCompanion, Node3D)

	Player *player = nullptr;
	bool scared = false;
	double anim_time = 0.0;
	double heart_timer = 0.0;
	double facing = 1.0;

	Node3D *body = nullptr;
	MeshInstance3D *tail = nullptr;
	MeshInstance3D *alarm = nullptr;
	MeshInstance3D *heart = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void set_player(Player *p_player) { player = p_player; }
	void scare();
};

} // namespace godot

#endif // INDIA_DOG_COMPANION_H
