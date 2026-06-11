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
	ClassDB::bind_method(D_METHOD("set_bond", "bond"), &Player::set_bond);
	ClassDB::bind_method(D_METHOD("get_bond"), &Player::get_bond);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "bond"), "set_bond", "get_bond");
}

void Player::set_bond(double p_bond) {
	bond = Math::clamp(p_bond, 0.0, 100.0);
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

	// You: comfy tee and shorts, sandals. Faces +X.
	visual = memnew(Node3D);
	add_child(visual);
	prims::box(visual, Vector3(0.16, 0.4, 0.16), Vector3(0.11, 0.2, 0.09), Color(0.72, 0.5, 0.34)); // legs
	prims::box(visual, Vector3(0.16, 0.4, 0.16), Vector3(0.11, 0.2, -0.09), Color(0.72, 0.5, 0.34));
	prims::box(visual, Vector3(0.4, 0.22, 0.38), Vector3(0, 0.5, 0), Color(0.35, 0.3, 0.28)); // shorts
	prims::box(visual, Vector3(0.42, 0.42, 0.4), Vector3(0, 0.8, 0), Color(0.25, 0.5, 0.55)); // tee
	prims::box(visual, Vector3(0.13, 0.4, 0.13), Vector3(0, 0.78, 0.26), Color(0.72, 0.5, 0.34)); // arms
	prims::box(visual, Vector3(0.13, 0.4, 0.13), Vector3(0, 0.78, -0.26), Color(0.72, 0.5, 0.34));
	prims::sphere(visual, 0.21, Vector3(0, 1.2, 0), Color(0.72, 0.5, 0.34)); // head
	prims::box(visual, Vector3(0.34, 0.12, 0.36), Vector3(-0.03, 1.36, 0), Color(0.12, 0.08, 0.05)); // hair
	prims::sphere(visual, 0.035, Vector3(0.19, 1.22, 0.08), Color(0.05, 0.05, 0.05)); // eyes
	prims::sphere(visual, 0.035, Vector3(0.19, 1.22, -0.08), Color(0.05, 0.05, 0.05));

	// Where the ball sits when carried
	hand = memnew(Node3D);
	hand->set_position(Vector3(0.3, 0.62, 0.3));
	visual->add_child(hand);
}

void Player::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	if (message_timer > 0.0) {
		message_timer -= p_delta;
	}

	Vector3 vel = get_velocity();
	vel.y -= 30.0 * p_delta;

	if (finished) {
		vel.x = Math::move_toward((double)vel.x, 0.0, 28.0 * p_delta);
	} else {
		Input *in = Input::get_singleton();
		double dir = 0.0;
		if (in->is_physical_key_pressed(KEY_LEFT) || in->is_physical_key_pressed(KEY_A) || TouchControls::left_pressed()) {
			dir -= 1.0;
		}
		if (in->is_physical_key_pressed(KEY_RIGHT) || in->is_physical_key_pressed(KEY_D) || TouchControls::right_pressed()) {
			dir += 1.0;
		}
		vel.x = dir * 5.4;
		if (dir != 0.0) {
			facing = dir;
		}
		bool jump = in->is_physical_key_pressed(KEY_SPACE) ||
				in->is_physical_key_pressed(KEY_UP) ||
				in->is_physical_key_pressed(KEY_W) ||
				TouchControls::jump_pressed();
		if (jump && is_on_floor()) {
			vel.y = 9.5;
		}
	}

	vel.z = 0.0;
	set_velocity(vel);
	move_and_slide();

	Vector3 pos = get_global_position();
	pos.z = 0.0;
	set_global_position(pos);

	if (visual) {
		visual->set_rotation(Vector3(0, facing > 0 ? 0.0 : Math_PI, 0));
		bool moving = Math::abs(get_velocity().x) > 0.5 && is_on_floor();
		visual->set_position(Vector3(0, moving ? Math::abs(Math::sin(anim_time * 9.0)) * 0.05 : 0.0, 0));
	}
}

void Player::add_bond(double p_amount, const String &p_msg) {
	set_bond(bond + p_amount);
	show_message(p_msg);
}

void Player::show_message(const String &p_msg) {
	message = p_msg;
	message_timer = 4.0;
}

void Player::finish() {
	finished = true;
}
