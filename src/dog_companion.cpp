#include "dog_companion.h"

#include "player.h"
#include "touch_controls.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void DogCompanion::_bind_methods() {
}

void DogCompanion::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	add_to_group("dog");
}

void DogCompanion::scare() {
	if (!scared) {
		scared = true;
		if (player) {
			player->show_message(TouchControls::active()
							? "BOOM! The crackers terrified your dog. Go to him and hold the heart button."
							: "BOOM! The crackers terrified your dog. Go to him and press E.");
		}
	}
}

void DogCompanion::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint() || player == nullptr) {
		return;
	}
	anim_time += p_delta;
	if (heart_timer > 0.0) {
		heart_timer -= p_delta;
	}

	Vector2 pos = get_global_position();
	Vector2 ppos = player->get_global_position();
	double dist = pos.distance_to(ppos);

	if (scared) {
		// He freezes where the bang caught him, trembling, until you come back.
		bool comfort = Input::get_singleton()->is_physical_key_pressed(KEY_E) || TouchControls::action_pressed();
		if (dist < 80.0 && comfort) {
			scared = false;
			heart_timer = 2.0;
			player->note_dog_comforted();
			player->add_hope(6.0, "You knelt down and held him. He licks your hand. (+6 hope)");
		} else if (dist > 1400.0) {
			// Too far away — he gathers his courage and bolts after you.
			scared = false;
			set_global_position(ppos + Vector2(-60.0 * player->get_facing(), 0));
		}
	} else {
		Vector2 target = ppos + Vector2(-52.0 * player->get_facing(), 12.0);
		double k = 1.0 - Math::exp(-4.5 * p_delta);
		Vector2 next = pos.lerp(target, k);
		if (Math::abs(next.x - pos.x) > 0.5) {
			facing = (next.x > pos.x) ? 1.0 : -1.0;
		}
		set_global_position(next);
	}

	queue_redraw();
}

void DogCompanion::_draw() {
	double f = facing;
	Vector2 shake;
	if (scared) {
		shake = Vector2(Math::sin(anim_time * 40.0) * 2.0, 0);
	}

	Color fur(0.62, 0.45, 0.28); // desi street-dog brown
	Color dark(0.35, 0.24, 0.14);

	// Tail: tucked when scared, wagging when happy
	if (scared) {
		draw_line(Vector2(-14 * f, 2) + shake, Vector2(-16 * f, 10) + shake, dark, 3.0);
	} else {
		double wag = Math::sin(anim_time * 10.0) * 5.0;
		draw_line(Vector2(-14 * f, 0) + shake, Vector2(-20 * f, -8 + wag) + shake, dark, 3.0);
	}
	// Legs
	double trot = scared ? 0.0 : Math::sin(anim_time * 12.0) * 3.0;
	draw_rect(Rect2(Vector2(-10 + trot * 0.3, 6) + shake, Vector2(3, 8)), dark);
	draw_rect(Rect2(Vector2(6 - trot * 0.3, 6) + shake, Vector2(3, 8)), dark);
	// Body
	draw_rect(Rect2(Vector2(-13, -6) + shake, Vector2(26, 13)), fur);
	// Head
	draw_circle(Vector2(13 * f, -8) + shake, 7.0, fur);
	// Ears (perked normally, flat when scared)
	if (scared) {
		draw_rect(Rect2(Vector2(13 * f - 6, -12) + shake, Vector2(4, 3)), dark);
	} else {
		draw_rect(Rect2(Vector2(13 * f - 5, -18) + shake, Vector2(3, 7)), dark);
		draw_rect(Rect2(Vector2(13 * f + 1, -18) + shake, Vector2(3, 7)), dark);
	}
	// Eye + nose
	draw_circle(Vector2(15 * f, -9) + shake, 1.4, Color(0, 0, 0));
	draw_circle(Vector2(19 * f, -7) + shake, 1.8, Color(0.1, 0.1, 0.1));

	if (scared) {
		// Fear mark above his head
		Color alarm(0.9, 0.2, 0.1);
		draw_rect(Rect2(Vector2(-2, -34) + shake, Vector2(4, 10)), alarm);
		draw_rect(Rect2(Vector2(-2, -21) + shake, Vector2(4, 4)), alarm);
	} else if (heart_timer > 0.0) {
		// A little love after being comforted
		Color love(0.95, 0.25, 0.4, Math::clamp(heart_timer, 0.0, 1.0));
		double y = -30.0 - (2.0 - heart_timer) * 8.0;
		draw_circle(Vector2(-3, y), 3.5, love);
		draw_circle(Vector2(3, y), 3.5, love);
		PackedVector2Array tri;
		tri.push_back(Vector2(-6, y + 1.5));
		tri.push_back(Vector2(6, y + 1.5));
		tri.push_back(Vector2(0, y + 9));
		PackedColorArray cols;
		cols.push_back(love);
		draw_polygon(tri, cols);
	}
}
