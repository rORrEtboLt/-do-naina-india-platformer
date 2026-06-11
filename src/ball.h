#ifndef BUSTER_BALL_H
#define BUSTER_BALL_H

#include <godot_cpp/classes/node3d.hpp>

namespace godot {

// Buster's red ball. Simple bespoke physics: a parabola, a few bounces,
// then it rests where it lands (or where Buster abandons it).
class Ball : public Node3D {
	GDCLASS(Ball, Node3D)

public:
	enum State {
		HELD_BY_PLAYER,
		FLYING,
		ON_GROUND,
		HELD_BY_BUSTER,
	};

private:
	int state = HELD_BY_PLAYER;
	Vector3 vel;
	double anim_time = 0.0;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void throw_ball(const Vector3 &p_from, double p_dir);
	void grab_by_buster() { state = HELD_BY_BUSTER; }
	void drop_at(const Vector3 &p_pos);
	void hold_by_player() { state = HELD_BY_PLAYER; }

	int get_state() const { return state; }
};

} // namespace godot

#endif // BUSTER_BALL_H
