#include "checkpoint.h"

#include "player.h"
#include "prims.h"

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void Checkpoint::_bind_methods() {
	ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &Checkpoint::on_body_entered);
}

void Checkpoint::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<BoxShape3D> shape;
	shape.instantiate();
	shape->set_size(Vector3(1.6, 2.4, 3.0));
	cs->set_shape(shape);
	cs->set_position(Vector3(0, 1.2, 0));
	add_child(cs);
	connect("body_entered", Callable(this, "on_body_entered"));

	visual = memnew(Node3D);
	add_child(visual);

	if (finish) {
		// The summit: a fluttering tricolour
		prims::cyl(visual, 0.05, 0.05, 3.0, Vector3(0, 1.5, 0), Color(0.45, 0.3, 0.2)); // pole
		flag = memnew(Node3D);
		flag->set_position(Vector3(0, 2.7, 0));
		visual->add_child(flag);
		prims::box(flag, Vector3(1.1, 0.22, 0.04), Vector3(0.6, 0.22, 0), Color(1.0, 0.6, 0.2));
		prims::box(flag, Vector3(1.1, 0.22, 0.04), Vector3(0.6, 0.0, 0), Color(0.98, 0.98, 0.98));
		prims::box(flag, Vector3(1.1, 0.22, 0.04), Vector3(0.6, -0.22, 0), Color(0.05, 0.5, 0.06));
		prims::cyl(flag, 0.09, 0.09, 0.05, Vector3(0.6, 0.0, 0.0), Color(0.05, 0.2, 0.6))->set_rotation(Vector3(Math_PI / 2.0, 0, 0)); // chakra
	} else {
		// A yogi in lotus pose on a mat
		Color robe(0.9, 0.55, 0.15);
		Color skin(0.7, 0.48, 0.32);
		prims::box(visual, Vector3(1.3, 0.06, 0.8), Vector3(0, 0.03, 0), Color(0.5, 0.2, 0.5)); // mat
		prims::box(visual, Vector3(0.8, 0.25, 0.6), Vector3(0, 0.18, 0), robe); // crossed legs
		prims::box(visual, Vector3(0.45, 0.55, 0.35), Vector3(0, 0.55, 0), robe); // torso
		prims::sphere(visual, 0.17, Vector3(0, 1.0, 0), skin); // head
		prims::box(visual, Vector3(0.1, 0.4, 0.1), Vector3(0.05, 0.45, 0.28), skin); // resting arms
		prims::box(visual, Vector3(0.1, 0.4, 0.1), Vector3(0.05, 0.45, -0.28), skin);
		aura = prims::sphere(visual, 1.0, Vector3(0, 0.7, 0), Color(1.0, 0.9, 0.5), 0.10, true);
	}
}

void Checkpoint::on_body_entered(Node3D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr || activated) {
		return;
	}
	activated = true;
	if (finish) {
		player->finish();
	} else {
		player->set_respawn_point(get_global_position() + Vector3(0, 0.4, 0));
		player->add_hope(5.0, "You join a yogi for three deep breaths. Peace returns. Checkpoint! (+5)");
	}
}

void Checkpoint::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	if (aura) {
		double breathe = 1.0 + Math::sin(anim_time * 1.5) * 0.08;
		aura->set_scale(Vector3(breathe, breathe, breathe));
	}
	if (flag) {
		flag->set_rotation(Vector3(0, Math::sin(anim_time * 3.0) * 0.18, Math::sin(anim_time * 4.0) * 0.05));
	}
}
