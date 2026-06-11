#include "dog_companion.h"

#include "player.h"
#include "prims.h"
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

	// A lean desi street dog, facing +X
	Color fur(0.62, 0.45, 0.28);
	Color dark(0.35, 0.24, 0.14);
	body = memnew(Node3D);
	add_child(body);
	prims::box(body, Vector3(0.6, 0.26, 0.24), Vector3(0, 0.34, 0), fur); // torso
	prims::box(body, Vector3(0.08, 0.22, 0.08), Vector3(0.22, 0.11, 0.08), dark); // legs
	prims::box(body, Vector3(0.08, 0.22, 0.08), Vector3(0.22, 0.11, -0.08), dark);
	prims::box(body, Vector3(0.08, 0.22, 0.08), Vector3(-0.22, 0.11, 0.08), dark);
	prims::box(body, Vector3(0.08, 0.22, 0.08), Vector3(-0.22, 0.11, -0.08), dark);
	prims::sphere(body, 0.15, Vector3(0.36, 0.5, 0), fur); // head
	prims::box(body, Vector3(0.06, 0.14, 0.05), Vector3(0.3, 0.66, 0.07), dark); // perked ears
	prims::box(body, Vector3(0.06, 0.14, 0.05), Vector3(0.3, 0.66, -0.07), dark);
	prims::sphere(body, 0.045, Vector3(0.5, 0.5, 0), Color(0.1, 0.1, 0.1)); // nose
	prims::sphere(body, 0.03, Vector3(0.45, 0.56, 0.08), Color(0, 0, 0)); // eyes
	prims::sphere(body, 0.03, Vector3(0.45, 0.56, -0.08), Color(0, 0, 0));
	tail = prims::box(body, Vector3(0.26, 0.05, 0.05), Vector3(-0.4, 0.46, 0), dark);

	alarm = prims::box(this, Vector3(0.1, 0.34, 0.1), Vector3(0, 1.15, 0), Color(0.9, 0.2, 0.1), 1.0, true);
	alarm->set_visible(false);
	heart = prims::sphere(this, 0.12, Vector3(0, 1.1, 0), Color(0.95, 0.25, 0.4), 1.0, true);
	heart->set_visible(false);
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

	Vector3 pos = get_global_position();
	Vector3 ppos = player->get_global_position();
	double dist = pos.distance_to(ppos);

	if (scared) {
		// He freezes where the bang caught him, trembling, until you come back.
		bool comfort = Input::get_singleton()->is_physical_key_pressed(KEY_E) || TouchControls::action_pressed();
		if (dist < 1.6 && comfort) {
			scared = false;
			heart_timer = 2.0;
			player->note_dog_comforted();
			player->add_hope(6.0, "You knelt down and held him. He licks your hand. (+6 hope)");
		} else if (dist > 28.0) {
			// Too far away - he gathers his courage and bolts after you.
			scared = false;
			set_global_position(ppos + Vector3(-1.2 * player->get_facing(), 0, 0));
		}
		if (body) {
			body->set_position(Vector3(Math::sin(anim_time * 40.0) * 0.03, 0, 0));
		}
	} else {
		Vector3 target = ppos + Vector3(-1.1 * player->get_facing(), 0, 0.35);
		double k = 1.0 - Math::exp(-4.5 * p_delta);
		Vector3 next = pos.lerp(target, k);
		if (Math::abs(next.x - pos.x) > 0.01) {
			facing = (next.x > pos.x) ? 1.0 : -1.0;
		}
		set_global_position(next);
		if (body) {
			body->set_position(Vector3());
		}
	}

	if (body) {
		body->set_rotation(Vector3(0, facing > 0 ? 0.0 : Math_PI, 0));
	}
	if (tail) {
		// Wags when happy, tucked when scared
		tail->set_rotation(Vector3(0, scared ? 0.0 : Math::sin(anim_time * 10.0) * 0.6, scared ? -0.9 : 0.0));
	}
	if (alarm) {
		alarm->set_visible(scared);
	}
	if (heart) {
		heart->set_visible(heart_timer > 0.0);
		if (heart_timer > 0.0) {
			heart->set_position(Vector3(0, 1.1 + (2.0 - heart_timer) * 0.4, 0));
		}
	}
}
