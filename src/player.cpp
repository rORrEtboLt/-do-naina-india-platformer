#include "player.h"

#include "touch_controls.h"

#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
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

	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<RectangleShape2D> shape;
	shape.instantiate();
	shape->set_size(Vector2(26, 46));
	cs->set_shape(shape);
	add_child(cs);

	Camera2D *cam = memnew(Camera2D);
	cam->set_limit(SIDE_LEFT, 0);
	cam->set_limit(SIDE_RIGHT, 11960);
	cam->set_limit(SIDE_TOP, -2000);
	cam->set_limit(SIDE_BOTTOM, 820);
	cam->set_position_smoothing_enabled(true);
	cam->set_position_smoothing_speed(6.0);
	add_child(cam);
	cam->make_current();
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

	Vector2 vel = get_velocity();
	vel.y += 1700.0 * p_delta;
	if (vel.y > 1200.0) {
		vel.y = 1200.0;
	}

	if (finished) {
		vel.x = Math::move_toward((double)vel.x, 0.0, 1600.0 * p_delta);
	} else {
		Input *in = Input::get_singleton();
		double dir = 0.0;
		if (in->is_physical_key_pressed(KEY_LEFT) || in->is_physical_key_pressed(KEY_A) || TouchControls::left_pressed()) {
			dir -= 1.0;
		}
		if (in->is_physical_key_pressed(KEY_RIGHT) || in->is_physical_key_pressed(KEY_D) || TouchControls::right_pressed()) {
			dir += 1.0;
		}
		double speed = 330.0 * (in_smog() ? 0.75 : 1.0); // smog makes every step heavier
		vel.x = dir * speed;
		if (dir != 0.0) {
			facing = dir;
		}
		bool jump = in->is_physical_key_pressed(KEY_SPACE) ||
				in->is_physical_key_pressed(KEY_UP) ||
				in->is_physical_key_pressed(KEY_W) ||
				TouchControls::jump_pressed();
		if (jump && is_on_floor()) {
			vel.y = -650.0;
		}
	}

	set_velocity(vel);
	move_and_slide();

	if (in_smog() && !finished) {
		smog_tick += p_delta;
		if (smog_tick >= 1.5) {
			smog_tick = 0.0;
			add_hope(-1.0, "The smog stings your eyes and lungs...");
		}
	}

	if (get_global_position().y > 950.0 && !finished) {
		respawn("You fell! Mind the open pits.");
	}

	queue_redraw();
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
	Vector2 vel = get_velocity();
	vel.x = 320.0 * p_knock_dir;
	vel.y = -340.0;
	set_velocity(vel);
}

void Player::respawn(const String &p_msg) {
	set_global_position(respawn_point);
	set_velocity(Vector2());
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

void Player::_draw() {
	// Hit flash: blink while invulnerable.
	if (invuln_timer > 0.0 && Math::fmod(anim_time, 0.2) < 0.1) {
		return;
	}

	double f = facing;
	bool moving = Math::abs(get_velocity().x) > 10.0;
	double leg = moving ? Math::sin(anim_time * 12.0) * 6.0 : 0.0;

	Color skin(0.72, 0.5, 0.34);
	Color kurta(0.93, 0.55, 0.15); // saffron kurta
	Color trousers(0.96, 0.94, 0.88);
	Color hair(0.12, 0.08, 0.05);

	// Legs
	draw_rect(Rect2(-9 + leg * 0.4, 8, 7, 15), trousers);
	draw_rect(Rect2(2 - leg * 0.4, 8, 7, 15), trousers);
	// Body (kurta)
	draw_rect(Rect2(-11, -12, 22, 22), kurta);
	// Arms
	draw_rect(Rect2(f > 0 ? 9 : -13, -10, 4, 16), kurta);
	// Head
	draw_circle(Vector2(0, -19), 8.0, skin);
	// Hair
	draw_rect(Rect2(-8, -28, 16, 6), hair);
	// Eyes face the way you walk
	draw_circle(Vector2(3 * f, -20), 1.5, Color(0.05, 0.05, 0.05));
	draw_circle(Vector2(6 * f, -20), 1.5, Color(0.05, 0.05, 0.05));
}
