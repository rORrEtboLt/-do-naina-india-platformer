#include "hazard.h"

#include "dog_companion.h"
#include "player.h"

#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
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

void Hazard::configure(int p_type, const Vector2 &p_size, double p_range, double p_speed, int p_variant) {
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

	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<RectangleShape2D> shape;
	shape.instantiate();
	shape->set_size(size);
	cs->set_shape(shape);
	add_child(cs);

	connect("body_entered", Callable(this, "on_body_entered"));
	connect("body_exited", Callable(this, "on_body_exited"));
}

void Hazard::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;

	if ((type == TRAFFIC || type == COW) && move_range > 0.0) {
		Vector2 pos = get_position();
		pos.x = base_x + Math::sin(anim_time * move_speed) * move_range;
		set_position(pos);
	}

	if (type == CRACKER) {
		if (flash_timer > 0.0) {
			flash_timer -= p_delta;
		}
		bang_timer -= p_delta;
		if (bang_timer <= 0.0) {
			bang_timer = 4.5;
			flash_timer = 0.5;
			Node *dog_node = get_tree()->get_first_node_in_group("dog");
			DogCompanion *dog = Object::cast_to<DogCompanion>(dog_node);
			if (dog && dog->get_global_position().distance_to(get_global_position()) < 650.0) {
				dog->scare();
			}
		}
	}

	if (type == SMOG && player_inside) {
		// The slow Hope drain itself is handled by the player while flagged in smog.
	}

	queue_redraw();
}

void Hazard::on_body_entered(Node2D *p_body) {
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

void Hazard::on_body_exited(Node2D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr) {
		return;
	}
	if (type == SMOG) {
		player_inside = false;
		player->exit_smog();
	}
}

void Hazard::_draw() {
	Vector2 h = size * 0.5;
	switch (type) {
		case DRAIN: {
			// Murky sewage with slow bubbles
			draw_rect(Rect2(-h, size), Color(0.18, 0.28, 0.12));
			draw_rect(Rect2(Vector2(-h.x, -h.y), Vector2(size.x, 6)), Color(0.3, 0.42, 0.18));
			for (int i = 0; i < 5; i++) {
				double bx = -h.x + size.x * (0.15 + 0.175 * i);
				double by = -h.y + 14.0 + Math::sin(anim_time * 2.0 + i * 1.7) * 5.0;
				draw_circle(Vector2(bx, by), 3.0, Color(0.45, 0.55, 0.3, 0.7));
			}
			break;
		}
		case WIRE: {
			// A snarl of black cables with sparks
			Color cable(0.08, 0.08, 0.08);
			for (int i = 0; i < 6; i++) {
				double y0 = -h.y + i * (size.y / 6.0);
				draw_line(Vector2(-h.x, y0), Vector2(h.x, y0 + Math::sin(i * 2.1) * 8.0), cable, 2.0);
			}
			draw_line(Vector2(-h.x, -h.y), Vector2(h.x, h.y), cable, 2.0);
			if (Math::fmod(anim_time, 0.5) < 0.25) {
				draw_circle(Vector2(Math::sin(anim_time * 3.0) * h.x * 0.6, 0), 4.0, Color(1.0, 0.95, 0.3));
				draw_circle(Vector2(Math::cos(anim_time * 4.0) * h.x * 0.4, 4), 2.5, Color(0.6, 0.85, 1.0));
			}
			break;
		}
		case FIRE: {
			// Trash pile with flames
			draw_rect(Rect2(Vector2(-h.x, 0), Vector2(size.x, h.y)), Color(0.25, 0.22, 0.18));
			for (int i = 0; i < 4; i++) {
				double fx = -h.x + size.x * (0.2 + 0.2 * i);
				double fh = h.y + 12.0 + Math::sin(anim_time * 7.0 + i * 2.0) * 6.0;
				PackedVector2Array tri;
				tri.push_back(Vector2(fx - 7, 0));
				tri.push_back(Vector2(fx + 7, 0));
				tri.push_back(Vector2(fx, -fh));
				PackedColorArray col;
				col.push_back(i % 2 == 0 ? Color(0.95, 0.45, 0.1) : Color(0.9, 0.15, 0.05));
				draw_polygon(tri, col);
			}
			// Smoke drifting up
			for (int i = 0; i < 3; i++) {
				double sy = -h.y - 18.0 * i - Math::fmod(anim_time * 14.0, 18.0);
				draw_circle(Vector2(Math::sin(anim_time + i) * 6.0, sy), 7.0 + i * 2.0, Color(0.35, 0.35, 0.35, 0.35));
			}
			break;
		}
		case SMOG: {
			draw_rect(Rect2(-h, size), Color(0.5, 0.48, 0.42, 0.30));
			for (int i = 0; i < 6; i++) {
				double cx = -h.x + Math::fposmod(i * size.x / 6.0 + anim_time * 25.0, (double)size.x);
				draw_circle(Vector2(cx, -h.y * 0.4 + Math::sin(i * 2.0) * h.y * 0.4), 28.0, Color(0.55, 0.52, 0.46, 0.18));
			}
			break;
		}
		case TRAFFIC: {
			double dir = Math::cos(anim_time * move_speed) >= 0.0 ? 1.0 : -1.0;
			if (variant == 1) {
				// A goods lorry in a hurry
				draw_rect(Rect2(Vector2(-h.x, -h.y), Vector2(size.x * 0.72, size.y * 0.7)), Color(0.75, 0.3, 0.1));
				draw_rect(Rect2(Vector2(-h.x + size.x * 0.72, -h.y + 6), Vector2(size.x * 0.28, size.y * 0.7 - 6)), Color(0.9, 0.7, 0.2));
				draw_circle(Vector2(-h.x + 16, h.y - 4), 8.0, Color(0.1, 0.1, 0.1));
				draw_circle(Vector2(h.x - 16, h.y - 4), 8.0, Color(0.1, 0.1, 0.1));
			} else {
				// The classic yellow-and-black auto
				draw_rect(Rect2(Vector2(-h.x, -h.y), Vector2(size.x, size.y * 0.45)), Color(0.1, 0.1, 0.1));
				draw_rect(Rect2(Vector2(-h.x, -h.y + size.y * 0.45), Vector2(size.x, size.y * 0.35)), Color(0.95, 0.8, 0.1));
				draw_circle(Vector2(-h.x + 10, h.y - 3), 6.0, Color(0.1, 0.1, 0.1));
				draw_circle(Vector2(h.x - 10, h.y - 3), 6.0, Color(0.1, 0.1, 0.1));
				draw_circle(Vector2(dir * (h.x - 4), -h.y + size.y * 0.55), 3.0, Color(1, 1, 0.7));
			}
			break;
		}
		case CRACKER: {
			// A string of crackers on the ground
			draw_rect(Rect2(Vector2(-h.x, 0), Vector2(size.x, 8)), Color(0.7, 0.1, 0.1));
			for (int i = 0; i < 5; i++) {
				draw_rect(Rect2(Vector2(-h.x + i * size.x / 5.0, -6), Vector2(5, 8)), Color(0.85, 0.2, 0.1));
			}
			if (flash_timer > 0.0) {
				double r = (0.5 - flash_timer) * 160.0 + 16.0;
				draw_circle(Vector2(0, -20), r, Color(1.0, 0.9, 0.4, flash_timer * 1.4));
				draw_circle(Vector2(0, -20), r * 0.5, Color(1.0, 0.6, 0.2, flash_timer * 1.6));
			}
			break;
		}
		case GUTKA: {
			// Red paan/gutka splatter
			Color stain(0.6, 0.12, 0.08, 0.85);
			draw_circle(Vector2(0, 0), 9.0, stain);
			draw_circle(Vector2(-12, 6), 5.0, stain);
			draw_circle(Vector2(10, -8), 4.0, stain);
			draw_circle(Vector2(14, 8), 3.0, stain);
			draw_line(Vector2(0, 6), Vector2(-2, 22), stain, 3.0);
			break;
		}
		case COW: {
			double f = (move_range > 0.0 && Math::cos(anim_time * move_speed) < 0.0) ? -1.0 : 1.0;
			Color hide(0.92, 0.9, 0.85);
			// Legs
			for (int i = 0; i < 4; i++) {
				draw_rect(Rect2(Vector2(-h.x + 8 + i * (size.x - 24) / 3.0, 4), Vector2(5, h.y - 4)), hide.darkened(0.15));
			}
			// Body and hump
			draw_rect(Rect2(Vector2(-h.x + 4, -h.y + 10), Vector2(size.x - 8, h.y)), hide);
			draw_circle(Vector2(-f * (h.x - 18), -h.y + 10), 9.0, hide);
			// Head, horns, ear
			draw_rect(Rect2(Vector2(f * (h.x - 14) - 7, -h.y + 2), Vector2(14, 18)), hide);
			draw_line(Vector2(f * (h.x - 18), -h.y + 2), Vector2(f * (h.x - 24), -h.y - 8), Color(0.4, 0.35, 0.3), 2.5);
			draw_line(Vector2(f * (h.x - 8), -h.y + 2), Vector2(f * (h.x - 4), -h.y - 8), Color(0.4, 0.35, 0.3), 2.5);
			draw_circle(Vector2(f * (h.x - 10), -h.y + 8), 1.5, Color(0.1, 0.1, 0.1));
			// Tail
			draw_line(Vector2(-f * (h.x - 6), -h.y + 14), Vector2(-f * (h.x + 2), 8 + Math::sin(anim_time * 3.0) * 3.0), hide.darkened(0.2), 2.0);
			break;
		}
		default:
			break;
	}
}
