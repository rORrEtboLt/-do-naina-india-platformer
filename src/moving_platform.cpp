#include "moving_platform.h"

#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void MovingPlatform::_bind_methods() {
}

void MovingPlatform::configure(int p_style, const Vector2 &p_move_offset, double p_period) {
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

	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<RectangleShape2D> shape;
	shape.instantiate();
	// Ride on the roof
	shape->set_size(style == PAINTED_LORRY ? Vector2(150, 16) : Vector2(90, 14));
	cs->set_shape(shape);
	cs->set_position(Vector2(0, style == PAINTED_LORRY ? -28 : -22));
	add_child(cs);
}

void MovingPlatform::_physics_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	set_position(base_pos + move_offset * Math::sin(anim_time * Math_TAU / period));
	queue_redraw();
}

void MovingPlatform::_draw() {
	double dir = Math::cos(anim_time * Math_TAU / period) >= 0.0 ? 1.0 : -1.0;
	if (move_offset.x < 1.0) {
		dir = 1.0;
	}
	if (style == PAINTED_LORRY) {
		// The classic hand-painted Indian truck
		Color body(0.85, 0.35, 0.1);
		Color trim(0.15, 0.55, 0.5);
		draw_rect(Rect2(-75, -20, 110, 40), body); // cargo bed
		draw_rect(Rect2(-75, -20, 110, 8), trim);
		draw_rect(Rect2(-75, 12, 110, 6), Color(0.95, 0.8, 0.2));
		// Painted motifs: lotus dots and waves
		for (int i = 0; i < 5; i++) {
			draw_circle(Vector2(-60 + i * 22, -2), 5.0, Color(0.98, 0.9, 0.3));
			draw_circle(Vector2(-60 + i * 22, -2), 2.5, Color(0.2, 0.5, 0.8));
		}
		// Cab
		draw_rect(Rect2(dir > 0 ? 35 : -95, -14, 60, 34), Color(0.9, 0.65, 0.15));
		draw_rect(Rect2(dir > 0 ? 45 : -85, -10, 24, 14), Color(0.6, 0.85, 0.95)); // windshield
		// Wheels
		draw_circle(Vector2(-50, 22), 11.0, Color(0.08, 0.08, 0.08));
		draw_circle(Vector2(10, 22), 11.0, Color(0.08, 0.08, 0.08));
		draw_circle(Vector2(dir > 0 ? 70 : -70, 22), 11.0, Color(0.08, 0.08, 0.08));
	} else {
		// Friendly autorickshaw
		draw_rect(Rect2(-42, -18, 84, 22), Color(0.95, 0.8, 0.1));
		draw_rect(Rect2(-42, -26, 84, 10), Color(0.1, 0.1, 0.1)); // canopy
		draw_rect(Rect2(dir > 0 ? 18 : -38, -16, 20, 12), Color(0.65, 0.85, 0.95)); // windshield
		draw_circle(Vector2(-26, 8), 7.0, Color(0.08, 0.08, 0.08));
		draw_circle(Vector2(26, 8), 7.0, Color(0.08, 0.08, 0.08));
		draw_circle(Vector2(dir * 40, -10), 3.0, Color(1, 1, 0.75)); // headlamp
	}
}
