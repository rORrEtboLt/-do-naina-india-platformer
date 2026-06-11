#include "ball.h"

#include "prims.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

static const double BALL_R = 0.16;
static const double MEADOW_MIN_X = 1.0;
static const double MEADOW_MAX_X = 64.0;

void Ball::_bind_methods() {
}

void Ball::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	prims::sphere(this, BALL_R, Vector3(), Color(0.85, 0.15, 0.12));
	prims::box(this, Vector3(BALL_R * 2.05, 0.05, BALL_R * 2.05), Vector3(), Color(0.95, 0.92, 0.88)); // white band
}

void Ball::throw_ball(const Vector3 &p_from, double p_dir) {
	set_global_position(p_from);
	vel = Vector3(p_dir * 9.0, 6.5, 0);
	state = FLYING;
}

void Ball::drop_at(const Vector3 &p_pos) {
	set_global_position(p_pos + Vector3(0, 0.4, 0));
	vel = Vector3(0, 1.0, 0);
	state = FLYING; // small toss, settles on its own
}

void Ball::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;

	if (state == FLYING) {
		vel.y -= 22.0 * p_delta;
		Vector3 pos = get_global_position() + vel * p_delta;
		if (pos.y <= BALL_R) { // bounce on the meadow
			pos.y = BALL_R;
			vel.y = -vel.y * 0.45;
			vel.x *= 0.7;
			if (Math::abs(vel.y) < 1.0) {
				vel = Vector3();
				state = ON_GROUND;
			}
		}
		pos.x = Math::clamp((double)pos.x, MEADOW_MIN_X, MEADOW_MAX_X);
		set_global_position(pos);
		set_rotation(Vector3(0, 0, get_rotation().z - vel.x * p_delta * 2.0));
	} else if (state == ON_GROUND) {
		// A soft glow-pulse so it's easy to spot in the grass
		double s = 1.0 + Math::sin(anim_time * 4.0) * 0.06;
		set_scale(Vector3(s, s, s));
	} else {
		set_scale(Vector3(1, 1, 1));
	}
}
