#include "collectible.h"

#include "player.h"

#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void Collectible::_bind_methods() {
	ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &Collectible::on_body_entered);
}

void Collectible::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<CircleShape2D> shape;
	shape.instantiate();
	shape->set_radius(22.0);
	cs->set_shape(shape);
	add_child(cs);
	connect("body_entered", Callable(this, "on_body_entered"));
}

void Collectible::on_body_entered(Node2D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr) {
		return;
	}
	switch (type) {
		case FRUIT:
			player->add_hope(3.0, "A ripe mango from a kind street vendor! (+3 hope)");
			break;
		case PLASTIC:
			player->note_plastic_cleaned();
			player->add_hope(2.0, "You picked up the plastic. Small hands, big change. (+2 hope)");
			break;
		case ART:
			player->add_hope(4.0, "A hand-carved masterpiece - centuries of craft live on. (+4 hope)");
			break;
	}
	queue_free();
}

void Collectible::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	queue_redraw();
}

void Collectible::_draw() {
	double bob = (type == PLASTIC) ? 0.0 : Math::sin(anim_time * 3.0) * 4.0;
	switch (type) {
		case FRUIT: {
			// Mango
			draw_circle(Vector2(0, bob), 9.0, Color(0.98, 0.65, 0.1));
			draw_circle(Vector2(3, bob + 3), 7.0, Color(0.95, 0.5, 0.08));
			draw_line(Vector2(-2, bob - 8), Vector2(-5, bob - 14), Color(0.3, 0.5, 0.2), 2.0);
			draw_circle(Vector2(-6, bob - 14), 3.5, Color(0.35, 0.6, 0.25));
			break;
		}
		case PLASTIC: {
			// Pile of bags and bottles
			Color bag(0.75, 0.78, 0.8, 0.95);
			draw_circle(Vector2(-8, 4), 7.0, bag);
			draw_circle(Vector2(4, 2), 8.0, Color(0.4, 0.65, 0.85, 0.9));
			draw_circle(Vector2(12, 6), 5.0, bag);
			draw_rect(Rect2(-4, -10, 6, 14), Color(0.55, 0.8, 0.6, 0.9)); // bottle
			draw_rect(Rect2(-4, -13, 6, 3), Color(0.2, 0.4, 0.7));
			break;
		}
		case ART: {
			// Carved wooden panel
			Color wood(0.5, 0.3, 0.12);
			draw_rect(Rect2(-12, bob - 14, 24, 28), wood);
			draw_rect(Rect2(-12, bob - 14, 24, 28), wood.darkened(0.35), false, 2.0);
			draw_circle(Vector2(0, bob), 6.0, wood.lightened(0.25));
			draw_circle(Vector2(0, bob), 3.0, wood.darkened(0.2));
			draw_line(Vector2(-8, bob - 9), Vector2(8, bob - 9), wood.lightened(0.3), 1.5);
			draw_line(Vector2(-8, bob + 9), Vector2(8, bob + 9), wood.lightened(0.3), 1.5);
			break;
		}
	}
}
