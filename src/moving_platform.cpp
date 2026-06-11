#include "moving_platform.h"

#include "prims.h"

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void MovingPlatform::_bind_methods() {
}

void MovingPlatform::configure(int p_style, const Vector3 &p_move_offset, double p_period) {
	style = p_style;
	move_offset = p_move_offset;
	period = p_period;
}

void MovingPlatform::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	base_pos = get_position();
	set_sync_to_physics(true);

	// You ride on the roof
	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<BoxShape3D> shape;
	shape.instantiate();
	shape->set_size(style == PAINTED_LORRY ? Vector3(3.2, 0.3, 1.4) : Vector3(1.9, 0.3, 1.2));
	cs->set_shape(shape);
	cs->set_position(Vector3(0, style == PAINTED_LORRY ? 1.7 : 1.15, 0));
	add_child(cs);

	visual = memnew(Node3D);
	add_child(visual);
	if (style == PAINTED_LORRY) {
		// The classic hand-painted Indian truck
		prims::box(visual, Vector3(2.4, 1.1, 1.3), Vector3(-0.4, 1.0, 0), Color(0.85, 0.35, 0.1)); // cargo bed
		prims::box(visual, Vector3(2.4, 0.2, 1.34), Vector3(-0.4, 1.62, 0), Color(0.15, 0.55, 0.5)); // trim
		prims::box(visual, Vector3(2.42, 0.16, 1.32), Vector3(-0.4, 0.5, 0), Color(0.95, 0.8, 0.2));
		for (int i = 0; i < 4; i++) { // painted lotus dots
			prims::sphere(visual, 0.09, Vector3(-1.3 + i * 0.6, 1.0, 0.67), Color(0.98, 0.9, 0.3), 1.0, true);
		}
		prims::box(visual, Vector3(1.0, 0.9, 1.2), Vector3(1.4, 0.85, 0), Color(0.9, 0.65, 0.15)); // cab
		prims::box(visual, Vector3(0.1, 0.4, 0.9), Vector3(1.92, 1.0, 0), Color(0.6, 0.85, 0.95)); // windshield
		for (int i = 0; i < 3; i++) {
			for (int s = -1; s <= 1; s += 2) {
				MeshInstance3D *w = prims::cyl(visual, 0.3, 0.3, 0.2, Vector3(-1.2 + i * 1.3, 0.3, 0.7 * s), Color(0.08, 0.08, 0.08));
				w->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
			}
		}
	} else {
		// Friendly autorickshaw
		prims::box(visual, Vector3(1.7, 0.55, 1.05), Vector3(0, 0.55, 0), Color(0.95, 0.8, 0.1));
		prims::box(visual, Vector3(1.7, 0.3, 1.1), Vector3(0, 0.95, 0), Color(0.1, 0.1, 0.1)); // canopy
		prims::box(visual, Vector3(0.08, 0.3, 0.75), Vector3(0.82, 0.68, 0), Color(0.65, 0.85, 0.95)); // windshield
		prims::sphere(visual, 0.07, Vector3(0.88, 0.55, 0), Color(1, 1, 0.75), 1.0, true); // headlamp
		MeshInstance3D *fw = prims::cyl(visual, 0.2, 0.2, 0.15, Vector3(0.6, 0.2, 0), Color(0.08, 0.08, 0.08));
		fw->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
		for (int s = -1; s <= 1; s += 2) {
			MeshInstance3D *w = prims::cyl(visual, 0.2, 0.2, 0.15, Vector3(-0.55, 0.2, 0.48 * s), Color(0.08, 0.08, 0.08));
			w->set_rotation(Vector3(Math_PI / 2.0, 0, 0));
		}
	}
}

void MovingPlatform::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	set_position(base_pos + move_offset * Math::sin(anim_time * Math_TAU / period));
	if (visual && move_offset.x > 0.01) {
		visual->set_rotation(Vector3(0, Math::cos(anim_time * Math_TAU / period) >= 0.0 ? 0.0 : Math_PI, 0));
	}
}
