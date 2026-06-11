#include "hazard.h"

#include "dog_companion.h"
#include "player.h"
#include "prims.h"

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/omni_light3d.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void Hazard::_bind_methods() {
	ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &Hazard::on_body_entered);
	ClassDB::bind_method(D_METHOD("on_body_exited", "body"), &Hazard::on_body_exited);
	ClassDB::bind_method(D_METHOD("set_hazard_type", "type"), &Hazard::set_hazard_type);
	ClassDB::bind_method(D_METHOD("get_hazard_type"), &Hazard::get_hazard_type);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "hazard_type"), "set_hazard_type", "get_hazard_type");
}

void Hazard::configure(int p_type, const Vector3 &p_size, double p_range, double p_speed, int p_variant) {
	type = p_type;
	size = p_size;
	move_range = p_range;
	move_speed = p_speed;
	variant = p_variant;
}

void Hazard::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	base_x = get_position().x;

	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<BoxShape3D> shape;
	shape.instantiate();
	shape->set_size(size);
	cs->set_shape(shape);
	add_child(cs);

	connect("body_entered", Callable(this, "on_body_entered"));
	connect("body_exited", Callable(this, "on_body_exited"));

	build_visual();
}

void Hazard::build_visual() {
	visual = memnew(Node3D);
	add_child(visual);
	Vector3 h = size * 0.5;

	switch (type) {
		case DRAIN: {
			// Murky sewage filling the pit
			prims::box(visual, Vector3(size.x, 0.5, size.z), Vector3(0, h.y - 0.25, 0), Color(0.18, 0.28, 0.12), 0.95);
			for (int i = 0; i < 4; i++) {
				flames.push_back(prims::sphere(visual, 0.07, Vector3(-h.x + size.x * (0.2 + 0.2 * i), h.y, 0.4 - 0.25 * i), Color(0.45, 0.55, 0.3), 0.8)); // bubbles
			}
			break;
		}
		case WIRE: {
			// A snarl of fallen cables
			Color cable(0.08, 0.08, 0.08);
			for (int i = 0; i < 5; i++) {
				MeshInstance3D *w = prims::box(visual, Vector3(size.x, 0.035, 0.035), Vector3(0, 0.05 + 0.05 * i, -0.2 + 0.1 * i), cable);
				w->set_rotation(Vector3(0, i * 0.25 - 0.5, i % 2 ? 0.12 : -0.1));
			}
			for (int i = 0; i < 3; i++) {
				sparks.push_back(prims::sphere(visual, 0.06, Vector3(-h.x + size.x * (0.25 + 0.25 * i), 0.18, 0), Color(1.0, 0.95, 0.3), 1.0, true));
			}
			break;
		}
		case FIRE: {
			// Trash pile with flames and a smoke column
			prims::box(visual, Vector3(size.x, 0.3, size.z), Vector3(0, 0.15, 0), Color(0.25, 0.22, 0.18));
			for (int i = 0; i < 4; i++) {
				flames.push_back(prims::cyl(visual, 0.0, 0.16, 0.6, Vector3(-h.x + size.x * (0.2 + 0.2 * i), 0.6, 0.1 - 0.07 * i), i % 2 == 0 ? Color(0.95, 0.45, 0.1) : Color(0.9, 0.15, 0.05), 1.0, true));
			}
			for (int i = 0; i < 3; i++) {
				sparks.push_back(prims::sphere(visual, 0.16 + 0.05 * i, Vector3(0, 1.2 + 0.5 * i, 0), Color(0.35, 0.35, 0.35), 0.35)); // smoke
			}
			break;
		}
		case SMOG: {
			prims::box(visual, size, Vector3(0, 0, 0), Color(0.5, 0.48, 0.42), 0.22);
			break;
		}
		case TRAFFIC: {
			if (variant == 1) {
				// A goods lorry in a hurry
				prims::box(visual, Vector3(2.2, 1.1, 1.2), Vector3(-0.5, 0.95, 0), Color(0.75, 0.3, 0.1)); // cargo
				prims::box(visual, Vector3(2.2, 0.18, 1.22), Vector3(-0.5, 1.55, 0), Color(0.15, 0.55, 0.5)); // trim
				prims::box(visual, Vector3(0.9, 0.8, 1.1), Vector3(1.15, 0.8, 0), Color(0.9, 0.65, 0.15)); // cab
				prims::box(visual, Vector3(0.1, 0.35, 0.8), Vector3(1.62, 0.95, 0), Color(0.6, 0.85, 0.95)); // windshield
				for (int i = 0; i < 3; i++) {
					MeshInstance3D *wheel = prims::cyl(visual, 0.28, 0.28, 0.2, Vector3(-1.1 + i * 1.1, 0.28, 0.62), Color(0.08, 0.08, 0.08));
					wheel->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
					MeshInstance3D *wheel2 = prims::cyl(visual, 0.28, 0.28, 0.2, Vector3(-1.1 + i * 1.1, 0.28, -0.62), Color(0.08, 0.08, 0.08));
					wheel2->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
				}
			} else {
				// The classic yellow-and-black auto
				prims::box(visual, Vector3(1.5, 0.55, 1.0), Vector3(0, 0.55, 0), Color(0.95, 0.8, 0.1));
				prims::box(visual, Vector3(1.5, 0.3, 1.04), Vector3(0, 1.0, 0), Color(0.1, 0.1, 0.1)); // canopy
				prims::box(visual, Vector3(0.08, 0.32, 0.7), Vector3(0.72, 0.7, 0), Color(0.65, 0.85, 0.95)); // windshield
				prims::sphere(visual, 0.07, Vector3(0.78, 0.6, 0), Color(1, 1, 0.75), 1.0, true); // headlamp
				MeshInstance3D *fw = prims::cyl(visual, 0.2, 0.2, 0.14, Vector3(0.55, 0.2, 0), Color(0.08, 0.08, 0.08));
				fw->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
				MeshInstance3D *bw1 = prims::cyl(visual, 0.2, 0.2, 0.14, Vector3(-0.5, 0.2, 0.45), Color(0.08, 0.08, 0.08));
				bw1->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
				MeshInstance3D *bw2 = prims::cyl(visual, 0.2, 0.2, 0.14, Vector3(-0.5, 0.2, -0.45), Color(0.08, 0.08, 0.08));
				bw2->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
			}
			break;
		}
		case CRACKER: {
			// A string of crackers laid on the road
			prims::box(visual, Vector3(size.x, 0.06, 0.16), Vector3(0, 0.03, 0), Color(0.7, 0.1, 0.1));
			for (int i = 0; i < 5; i++) {
				prims::cyl(visual, 0.045, 0.045, 0.16, Vector3(-h.x + size.x * (0.1 + 0.2 * i), 0.1, 0), Color(0.85, 0.2, 0.1));
			}
			flash_ball = prims::sphere(visual, 0.3, Vector3(0, 0.5, 0), Color(1.0, 0.9, 0.4), 0.9, true);
			flash_ball->set_visible(false);
			flash_light = memnew(OmniLight3D);
			flash_light->set_position(Vector3(0, 0.8, 0));
			flash_light->set_color(Color(1.0, 0.85, 0.4));
			flash_light->set_param(Light3D::PARAM_RANGE, 9.0);
			flash_light->set_param(Light3D::PARAM_ENERGY, 0.0);
			visual->add_child(flash_light);
			break;
		}
		case GUTKA: {
			// Red paan splatter low on the wall / ground
			Color stain(0.6, 0.12, 0.08);
			prims::sphere(visual, 0.16, Vector3(0, 0.1, 0), stain, 0.9);
			prims::sphere(visual, 0.09, Vector3(-0.25, 0.06, 0.1), stain, 0.9);
			prims::sphere(visual, 0.07, Vector3(0.22, 0.05, -0.12), stain, 0.9);
			break;
		}
		case COW: {
			Color hide(0.92, 0.9, 0.85);
			prims::box(visual, Vector3(1.5, 0.7, 0.65), Vector3(0, 0.85, 0), hide); // body
			prims::sphere(visual, 0.28, Vector3(0.62, 1.25, 0), hide); // hump
			prims::box(visual, Vector3(0.42, 0.5, 0.4), Vector3(0.95, 0.95, 0), hide); // head
			prims::cyl(visual, 0.02, 0.05, 0.3, Vector3(1.0, 1.35, 0.16), Color(0.4, 0.35, 0.3)); // horns
			prims::cyl(visual, 0.02, 0.05, 0.3, Vector3(1.0, 1.35, -0.16), Color(0.4, 0.35, 0.3));
			for (int i = 0; i < 4; i++) {
				prims::box(visual, Vector3(0.14, 0.5, 0.14), Vector3(-0.55 + (i % 2) * 1.1, 0.25, 0.2 - 0.4 * (i / 2)), hide.darkened(0.15));
			}
			prims::sphere(visual, 0.04, Vector3(1.18, 1.05, 0.12), Color(0.1, 0.1, 0.1)); // eyes
			prims::sphere(visual, 0.04, Vector3(1.18, 1.05, -0.12), Color(0.1, 0.1, 0.1));
			break;
		}
		default:
			break;
	}
}

void Hazard::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;

	if ((type == TRAFFIC || type == COW) && move_range > 0.0) {
		Vector3 pos = get_position();
		pos.x = base_x + Math::sin(anim_time * move_speed) * move_range;
		set_position(pos);
		if (visual) {
			visual->set_rotation(Vector3(0, Math::cos(anim_time * move_speed) >= 0.0 ? 0.0 : Math_PI, 0));
		}
	}

	if (type == FIRE) {
		for (size_t i = 0; i < flames.size(); i++) {
			double s = 0.8 + 0.3 * Math::sin(anim_time * 7.0 + i * 2.0);
			flames[i]->set_scale(Vector3(1, s, 1));
		}
		for (size_t i = 0; i < sparks.size(); i++) { // smoke drift
			sparks[i]->set_position(Vector3(Math::sin(anim_time + i) * 0.15, 1.2 + 0.5 * i + Math::fmod(anim_time * 0.6 + i * 0.3, 0.5), 0));
		}
	}
	if (type == WIRE) {
		bool on = Math::fmod(anim_time, 0.5) < 0.25;
		for (MeshInstance3D *s : sparks) {
			s->set_visible(on);
		}
	}
	if (type == DRAIN) {
		for (size_t i = 0; i < flames.size(); i++) { // bubbles
			flames[i]->set_position(Vector3(flames[i]->get_position().x, size.y * 0.5 + Math::sin(anim_time * 2.0 + i * 1.7) * 0.08, flames[i]->get_position().z));
		}
	}

	if (type == CRACKER) {
		if (flash_timer > 0.0) {
			flash_timer -= p_delta;
			double t = Math::clamp(flash_timer / 0.5, 0.0, 1.0);
			if (flash_ball) {
				flash_ball->set_visible(true);
				flash_ball->set_scale(Vector3(1, 1, 1) * (1.0 + (1.0 - t) * 5.0));
			}
			if (flash_light) {
				flash_light->set_param(Light3D::PARAM_ENERGY, t * 5.0);
			}
		} else if (flash_ball && flash_ball->is_visible()) {
			flash_ball->set_visible(false);
			if (flash_light) {
				flash_light->set_param(Light3D::PARAM_ENERGY, 0.0);
			}
		}
		bang_timer -= p_delta;
		if (bang_timer <= 0.0) {
			bang_timer = 4.5;
			flash_timer = 0.5;
			Node *dog_node = get_tree()->get_first_node_in_group("dog");
			DogCompanion *dog = Object::cast_to<DogCompanion>(dog_node);
			if (dog && dog->get_global_position().distance_to(get_global_position()) < 13.0) {
				dog->scare();
			}
		}
	}
}

void Hazard::on_body_entered(Node3D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr) {
		return;
	}
	double knock = (player->get_global_position().x < get_global_position().x) ? -1.0 : 1.0;
	switch (type) {
		case DRAIN:
			player->respawn("You slipped into an open drain! Why are these still uncovered?");
			break;
		case WIRE:
			player->hazard_hit(8.0, "ZAP! Loose live wires dangling over the street.", knock);
			break;
		case FIRE:
			player->hazard_hit(8.0, "Ouch! Garbage burning in the open - poison for everyone.", knock);
			break;
		case TRAFFIC:
			player->hazard_hit(10.0, variant == 1 ? "A speeding lorry! Traffic shows no mercy here." : "An auto cut right across you! Watch the traffic.", knock);
			break;
		case GUTKA:
			player->add_hope(-1.0, "Gutka spit stains on a beautiful old wall. It hurts to see.");
			break;
		case COW:
			player->show_message("A gentle cow, abandoned to the streets. Go around her kindly.");
			break;
		case SMOG:
			player_inside = true;
			player->enter_smog();
			player->show_message("The air turns grey and heavy here...");
			break;
		default:
			break;
	}
}

void Hazard::on_body_exited(Node3D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr) {
		return;
	}
	if (type == SMOG) {
		player_inside = false;
		player->exit_smog();
	}
}
