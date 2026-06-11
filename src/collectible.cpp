#include "collectible.h"

#include "player.h"
#include "prims.h"

#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/sphere_shape3d.hpp>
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
	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<SphereShape3D> shape;
	shape.instantiate();
	shape->set_radius(0.55);
	cs->set_shape(shape);
	add_child(cs);
	connect("body_entered", Callable(this, "on_body_entered"));

	visual = memnew(Node3D);
	add_child(visual);
	switch (type) {
		case FRUIT: {
			prims::sphere(visual, 0.18, Vector3(0, 0, 0), Color(0.98, 0.65, 0.1));
			prims::sphere(visual, 0.14, Vector3(0.06, -0.06, 0), Color(0.95, 0.5, 0.08));
			prims::box(visual, Vector3(0.04, 0.12, 0.04), Vector3(-0.04, 0.2, 0), Color(0.3, 0.5, 0.2)); // stem
			prims::sphere(visual, 0.07, Vector3(-0.12, 0.26, 0), Color(0.35, 0.6, 0.25)); // leaf
			break;
		}
		case PLASTIC: {
			Color bag(0.75, 0.78, 0.8);
			prims::sphere(visual, 0.16, Vector3(-0.18, 0.1, 0.05), bag, 0.95);
			prims::sphere(visual, 0.18, Vector3(0.08, 0.08, -0.05), Color(0.4, 0.65, 0.85), 0.9);
			prims::sphere(visual, 0.11, Vector3(0.26, 0.08, 0.1), bag, 0.95);
			prims::cyl(visual, 0.06, 0.06, 0.3, Vector3(-0.04, 0.3, 0), Color(0.55, 0.8, 0.6), 0.9); // bottle
			prims::cyl(visual, 0.04, 0.04, 0.06, Vector3(-0.04, 0.48, 0), Color(0.2, 0.4, 0.7));
			break;
		}
		case ART: {
			Color wood(0.5, 0.3, 0.12);
			prims::box(visual, Vector3(0.5, 0.6, 0.1), Vector3(0, 0, 0), wood);
			prims::box(visual, Vector3(0.36, 0.46, 0.04), Vector3(0, 0, 0.06), wood.lightened(0.25)); // carved face
			prims::sphere(visual, 0.1, Vector3(0, 0, 0.1), wood.darkened(0.2)); // medallion
			break;
		}
	}
}

void Collectible::on_body_entered(Node3D *p_body) {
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
	if (Engine::get_singleton()->is_editor_hint() || visual == nullptr) {
		return;
	}
	anim_time += p_delta;
	if (type != PLASTIC) {
		visual->set_position(Vector3(0, Math::sin(anim_time * 3.0) * 0.08, 0));
		visual->set_rotation(Vector3(0, anim_time * 1.5, 0));
	}
}
