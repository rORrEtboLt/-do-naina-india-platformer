#include "player.h"

#include "prims.h"
#include "touch_controls.h"

#include <godot_cpp/classes/capsule_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void Player::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_hope", "hope"), &Player::set_hope);
	ClassDB::bind_method(D_METHOD("get_hope"), &Player::get_hope);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "hope"), "set_hope", "get_hope");
}

void Player::set_hope(double p_hope) {
	hope = Math::clamp(p_hope, 0.0, 100.0);
}

void Player::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	add_to_group("player");

	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<CapsuleShape3D> shape;
	shape.instantiate();
	shape->set_radius(0.32);
	shape->set_height(1.5);
	cs->set_shape(shape);
	cs->set_position(Vector3(0, 0.75, 0));
	add_child(cs);

	// The villager: saffron kurta, white trousers, dark hair. Faces +X.
	visual = memnew(Node3D);
	add_child(visual);
	prims::box(visual, Vector3(0.16, 0.45, 0.16), Vector3(0.11, 0.225, 0.09), Color(0.96, 0.94, 0.88)); // legs
	prims::box(visual, Vector3(0.16, 0.45, 0.16), Vector3(0.11, 0.225, -0.09), Color(0.96, 0.94, 0.88));
	prims::box(visual, Vector3(0.42, 0.5, 0.4), Vector3(0, 0.7, 0), Color(0.93, 0.55, 0.15)); // kurta
	prims::box(visual, Vector3(0.13, 0.42, 0.13), Vector3(0, 0.72, 0.26), Color(0.93, 0.55, 0.15)); // arms
	prims::box(visual, Vector3(0.13, 0.42, 0.13), Vector3(0, 0.72, -0.26), Color(0.93, 0.55, 0.15));
	prims::sphere(visual, 0.21, Vector3(0, 1.15, 0), Color(0.72, 0.5, 0.34)); // head
	prims::box(visual, Vector3(0.34, 0.12, 0.36), Vector3(-0.03, 1.31, 0), Color(0.12, 0.08, 0.05)); // hair
	prims::sphere(visual, 0.035, Vector3(0.19, 1.17, 0.08), Color(0.05, 0.05, 0.05)); // eyes
	prims::sphere(visual, 0.035, Vector3(0.19, 1.17, -0.08), Color(0.05, 0.05, 0.05));
}

void Player::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	if (message_timer > 0.0) {
		message_timer -= p_delta;
	}
	if (invuln_timer > 0.0) {
		invuln_timer -= p_delta;
	}

	Vector3 vel = get_velocity();
	vel.y -= 34.0 * p_delta;
	if (vel.y < -24.0) {
		vel.y = -24.0;
	}

	if (finished) {
		vel.x = Math::move_toward((double)vel.x, 0.0, 32.0 * p_delta);
	} else {
		Input *in = Input::get_singleton();
		double dir = 0.0;
		if (in->is_physical_key_pressed(KEY_LEFT) || in->is_physical_key_pressed(KEY_A) || TouchControls::left_pressed()) {
			dir -= 1.0;
		}
		if (in->is_physical_key_pressed(KEY_RIGHT) || in->is_physical_key_pressed(KEY_D) || TouchControls::right_pressed()) {
			dir += 1.0;
		}
		double speed = 6.6 * (in_smog() ? 0.75 : 1.0); // smog makes every step heavier
		vel.x = dir * speed;
		if (dir != 0.0) {
			facing = dir;
		}
		bool jump = in->is_physical_key_pressed(KEY_SPACE) ||
				in->is_physical_key_pressed(KEY_UP) ||
				in->is_physical_key_pressed(KEY_W) ||
				TouchControls::jump_pressed();
		if (jump && is_on_floor()) {
			vel.y = 13.2;
		}
	}

	vel.z = 0.0;
	set_velocity(vel);
	move_and_slide();

	// Stay in the road's lane
	Vector3 pos = get_global_position();
	pos.z = 0.0;
	set_global_position(pos);

	if (visual) {
		visual->set_rotation(Vector3(0, facing > 0 ? 0.0 : Math_PI, 0));
		bool moving = Math::abs(get_velocity().x) > 0.5 && is_on_floor();
		visual->set_position(Vector3(0, moving ? Math::abs(Math::sin(anim_time * 9.0)) * 0.06 : 0.0, 0));
		// Hit flash
		visual->set_visible(!(invuln_timer > 0.0 && Math::fmod(anim_time, 0.2) < 0.1));
	}

	if (in_smog() && !finished) {
		smog_tick += p_delta;
		if (smog_tick >= 1.5) {
			smog_tick = 0.0;
			add_hope(-1.0, "The smog stings your eyes and lungs...");
		}
	}

	if (get_global_position().y < -6.0 && !finished) {
		respawn("You fell! Mind the open pits.");
	}
}

void Player::add_hope(double p_amount, const String &p_msg) {
	set_hope(hope + p_amount);
	show_message(p_msg);
	if (hope <= 0.0) {
		set_hope(25.0);
		show_message("Hope is the one thing India never runs out of. Keep going!");
	}
}

void Player::show_message(const String &p_msg) {
	message = p_msg;
	message_timer = 3.5;
}

void Player::hazard_hit(double p_damage, const String &p_msg, double p_knock_dir) {
	if (invuln_timer > 0.0 || finished) {
		return;
	}
	invuln_timer = 1.2;
	add_hope(-p_damage, p_msg);
	Vector3 vel = get_velocity();
	vel.x = 6.4 * p_knock_dir;
	vel.y = 7.0;
	set_velocity(vel);
}

void Player::respawn(const String &p_msg) {
	set_global_position(respawn_point);
	set_velocity(Vector3());
	invuln_timer = 1.5;
	add_hope(-5.0, p_msg);
}

void Player::finish() {
	if (finished) {
		return;
	}
	finished = true;
	show_message("You are free.");
}
