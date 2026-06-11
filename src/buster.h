#ifndef BUSTER_BUSTER_H
#define BUSTER_BUSTER_H

#include <godot_cpp/classes/node3d.hpp>

namespace godot {

class Ball;
class MeshInstance3D;
class Player;

// Buster: half indie, half dachshund. Long body, short legs, huge floppy
// ears, infinite enthusiasm. He will chase the ball at rocket speed.
// He will not bring it back. Ever.
class Buster : public Node3D {
	GDCLASS(Buster, Node3D)

public:
	enum State {
		FOLLOW, // trotting near you
		ZOOMIES, // sudden joyful laps around you
		CHASE, // after the ball, full speed
		CARRY, // proudly carrying the ball... somewhere else
		HAPPY, // sitting, tongue out, very pleased with himself
	};

private:
	Player *player = nullptr;
	Ball *ball = nullptr;
	int state = FOLLOW;
	double anim_time = 0.0;
	double state_timer = 0.0;
	double zoomies_timer = 6.0;
	double heart_timer = 0.0;
	double facing = 1.0;
	Vector3 carry_target;

	Node3D *body = nullptr;
	MeshInstance3D *tail = nullptr;
	MeshInstance3D *ear_l = nullptr;
	MeshInstance3D *ear_r = nullptr;
	MeshInstance3D *tongue = nullptr;
	MeshInstance3D *heart = nullptr;

	void move_towards(const Vector3 &p_target, double p_speed, double p_delta);

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void set_player(Player *p_player) { player = p_player; }
	void set_ball(Ball *p_ball) { ball = p_ball; }

	void start_chase();
	void show_heart() { heart_timer = 2.0; }
	bool is_busy() const { return state == CHASE || state == CARRY; }
};

} // namespace godot

#endif // BUSTER_BUSTER_H
