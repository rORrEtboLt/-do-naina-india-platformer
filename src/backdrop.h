#ifndef INDIA_BACKDROP_H
#define INDIA_BACKDROP_H

#include <godot_cpp/classes/node2d.hpp>

namespace godot {

class Player;

class Backdrop : public Node2D {
	GDCLASS(Backdrop, Node2D)

	Player *player = nullptr;
	double anim_time = 0.0;

protected:
	static void _bind_methods();

public:
	void _process(double p_delta) override;
	void _draw() override;

	void set_player(Player *p_player) { player = p_player; }
};

} // namespace godot

#endif // INDIA_BACKDROP_H
