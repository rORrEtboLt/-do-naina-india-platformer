#include "buster.h"

#include "ball.h"
#include "player.h"
#include "prims.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Buster::_bind_methods() {
}

void Buster::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	add_to_group("buster");

	Color fur(0.55, 0.38, 0.22); // warm brown
	Color tan(0.78, 0.6, 0.38);
	Color dark(0.32, 0.2, 0.1);

	body = memnew(Node3D);
	add_child(body);
	// The dachshund half: a LONG low body on short legs
	prims::box(body, Vector3(0.78, 0.24, 0.24), Vector3(0, 0.26, 0), fur); // torso
	prims::box(body, Vector3(0.3, 0.1, 0.22), Vector3(0.1, 0.13, 0), tan); // tan chest/belly
	prims::box(body, Vector3(0.07, 0.16, 0.07), Vector3(0.3, 0.08, 0.08), dark); // stubby legs
	prims::box(body, Vector3(0.07, 0.16, 0.07), Vector3(0.3, 0.08, -0.08), dark);
	prims::box(body, Vector3(0.07, 0.16, 0.07), Vector3(-0.3, 0.08, 0.08), dark);
	prims::box(body, Vector3(0.07, 0.16, 0.07), Vector3(-0.3, 0.08, -0.08), dark);
	prims::sphere(body, 0.15, Vector3(0.44, 0.42, 0), fur); // head
	prims::box(body, Vector3(0.18, 0.1, 0.12), Vector3(0.56, 0.38, 0), fur); // the snout
	prims::sphere(body, 0.045, Vector3(0.66, 0.4, 0), Color(0.08, 0.08, 0.08)); // nose
	prims::sphere(body, 0.032, Vector3(0.52, 0.48, 0.085), Color(0.05, 0.05, 0.05)); // eyes
	prims::sphere(body, 0.032, Vector3(0.52, 0.48, -0.085), Color(0.05, 0.05, 0.05));
	prims::sphere(body, 0.04, Vector3(0.49, 0.53, 0.1), tan); // eyebrow dots
	prims::sphere(body, 0.04, Vector3(0.49, 0.53, -0.1), tan);
	// The indie half ruined nothing; the dachshund gave him these ears
	ear_l = prims::box(body, Vector3(0.07, 0.24, 0.12), Vector3(0.4, 0.36, 0.14), dark);
	ear_r = prims::box(body, Vector3(0.07, 0.24, 0.12), Vector3(0.4, 0.36, -0.14), dark);
	tail = prims::box(body, Vector3(0.3, 0.05, 0.05), Vector3(-0.5, 0.36, 0), dark);
	tongue = prims::box(body, Vector3(0.1, 0.03, 0.06), Vector3(0.62, 0.32, 0), Color(0.95, 0.5, 0.55));
	tongue->set_visible(false);

	heart = prims::sphere(this, 0.11, Vector3(0, 1.0, 0), Color(0.95, 0.25, 0.4), 1.0, true);
	heart->set_visible(false);
}

void Buster::start_chase() {
	state = CHASE;
	if (tongue) {
		tongue->set_visible(true);
	}
}

void Buster::move_towards(const Vector3 &p_target, double p_speed, double p_delta) {
	Vector3 pos = get_global_position();
	Vector3 to = p_target - pos;
	to.y = 0;
	double dist = to.length();
	if (dist > 0.05) {
		Vector3 step = to.normalized() * Math::min(p_speed * p_delta, dist);
		pos += step;
		if (Math::abs(step.x) > 0.001) {
			facing = step.x > 0 ? 1.0 : -1.0;
		}
	}
	pos.y = 0.0;
	set_global_position(pos);
}

void Buster::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint() || player == nullptr || ball == nullptr) {
		return;
	}
	anim_time += p_delta;
	if (heart_timer > 0.0) {
		heart_timer -= p_delta;
	}

	Vector3 pos = get_global_position();
	Vector3 ppos = player->get_global_position();

	switch (state) {
		case FOLLOW: {
			Vector3 target = ppos + Vector3(-1.0 * player->get_facing(), 0, 0.45);
			double dist = (target - pos).length();
			move_towards(target, dist > 4.0 ? 7.0 : 3.2, p_delta);
			if (tongue) {
				tongue->set_visible(false);
			}
			zoomies_timer -= p_delta;
			if (zoomies_timer <= 0.0) {
				state = ZOOMIES;
				state_timer = 2.6;
				if (tongue) {
					tongue->set_visible(true);
				}
			}
			break;
		}
		case ZOOMIES: {
			// Joy has no destination: fast laps around you
			state_timer -= p_delta;
			double a = anim_time * 4.2;
			Vector3 target = ppos + Vector3(Math::cos(a) * 2.4, 0, Math::sin(a) * 1.6);
			move_towards(target, 9.0, p_delta);
			if (state_timer <= 0.0) {
				state = FOLLOW;
				zoomies_timer = UtilityFunctions::randf_range(6.0, 13.0);
			}
			break;
		}
		case CHASE: {
			Vector3 bpos = ball->get_global_position();
			move_towards(Vector3(bpos.x, 0, bpos.z), 8.5, p_delta); // faster than you, always
			if (ball->get_state() != Ball::HELD_BY_BUSTER &&
					Vector2(pos.x - bpos.x, pos.z - bpos.z).length() < 0.45 && bpos.y < 0.6) {
				ball->grab_by_buster();
				state = CARRY;
				// Anywhere but back to you. That's the whole point.
				double away = (pos.x > ppos.x) ? 1.0 : -1.0;
				carry_target = Vector3(
						Math::clamp(pos.x + away * UtilityFunctions::randf_range(4.0, 9.0) + UtilityFunctions::randf_range(-3.0, 3.0), 2.0, 63.0),
						0,
						UtilityFunctions::randf_range(-1.5, 1.5));
			}
			break;
		}
		case CARRY: {
			move_towards(carry_target, 6.5, p_delta);
			if ((Vector3(carry_target.x, 0, carry_target.z) - Vector3(pos.x, 0, pos.z)).length() < 0.4) {
				ball->drop_at(get_global_position() + Vector3(0.5 * facing, 0, 0));
				state = HAPPY;
				state_timer = 2.2;
			}
			break;
		}
		case HAPPY: {
			// Sits facing you, immensely proud. The ball is over there now.
			state_timer -= p_delta;
			facing = (ppos.x > pos.x) ? 1.0 : -1.0;
			if (state_timer <= 0.0) {
				state = FOLLOW;
				zoomies_timer = UtilityFunctions::randf_range(5.0, 10.0);
			}
			break;
		}
	}

	// Carry the ball in his mouth
	if (ball->get_state() == Ball::HELD_BY_BUSTER) {
		ball->set_global_position(pos + Vector3(0.68 * facing, 0.38, 0));
	}

	// --- animation ---
	bool running = (state == CHASE || state == ZOOMIES || state == CARRY);
	if (body) {
		body->set_rotation(Vector3(0, facing > 0 ? 0.0 : Math_PI, 0));
		double bounce = running ? Math::abs(Math::sin(anim_time * 12.0)) * 0.08 : 0.0;
		double sit = (state == HAPPY) ? -0.35 : 0.0; // haunches down
		body->set_position(Vector3(0, bounce, 0));
		body->set_rotation(Vector3(0, facing > 0 ? 0.0 : Math_PI, sit));
	}
	if (tail) {
		tail->set_rotation(Vector3(0, Math::sin(anim_time * (running ? 16.0 : 9.0)) * 0.7, 0.25));
	}
	if (ear_l && ear_r) { // ears flap when he runs
		double flap = running ? Math::sin(anim_time * 14.0) * 0.5 : 0.0;
		ear_l->set_rotation(Vector3(0.25 + flap, 0, 0));
		ear_r->set_rotation(Vector3(-0.25 - flap, 0, 0));
	}
	if (tongue && state == HAPPY) {
		tongue->set_visible(true);
	}
	if (heart) {
		heart->set_visible(heart_timer > 0.0);
		if (heart_timer > 0.0) {
			heart->set_position(Vector3(0, 0.9 + (2.0 - heart_timer) * 0.35, 0));
		}
	}
}
