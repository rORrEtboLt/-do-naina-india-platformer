#include "touch_controls.h"

#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event_screen_drag.hpp>
#include <godot_cpp/classes/input_event_screen_touch.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

bool TouchControls::s_active = false;
bool TouchControls::s_left = false;
bool TouchControls::s_right = false;
bool TouchControls::s_jump = false;
bool TouchControls::s_action = false;

void TouchControls::_bind_methods() {
}

void TouchControls::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	s_active = DisplayServer::get_singleton()->is_touchscreen_available();
	s_left = s_right = s_jump = s_action = false;
	set_process_input(true);
}

void TouchControls::_input(const Ref<InputEvent> &p_event) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	Ref<InputEventScreenTouch> touch = p_event;
	if (touch.is_valid()) {
		s_active = true;
		if (touch->is_pressed()) {
			touches[touch->get_index()] = touch->get_position();
		} else {
			touches.erase(touch->get_index());
		}
		update_states();
		return;
	}
	Ref<InputEventScreenDrag> drag = p_event;
	if (drag.is_valid()) {
		touches[drag->get_index()] = drag->get_position();
		update_states();
	}
}

void TouchControls::update_states() {
	s_left = s_right = s_jump = s_action = false;
	for (const auto &kv : touches) {
		const Vector2 &p = kv.second;
		// Generous hit areas: 1.35x the visible circle
		if (p.distance_to(btn_left.center) < btn_left.radius * 1.35) {
			s_left = true;
		}
		if (p.distance_to(btn_right.center) < btn_right.radius * 1.35) {
			s_right = true;
		}
		if (p.distance_to(btn_jump.center) < btn_jump.radius * 1.35) {
			s_jump = true;
		}
		if (p.distance_to(btn_action.center) < btn_action.radius * 1.35) {
			s_action = true;
		}
	}
}

void TouchControls::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	queue_redraw();
}

void TouchControls::_draw() {
	if (!s_active) {
		return;
	}
	Color base(1, 1, 1, 0.18);
	Color rim(1, 1, 1, 0.35);
	Color pressed(1, 0.85, 0.3, 0.35);
	Color glyph(1, 1, 1, 0.65);

	// Left arrow
	draw_circle(btn_left.center, btn_left.radius, s_left ? pressed : base);
	draw_arc(btn_left.center, btn_left.radius, 0, Math_TAU, 32, rim, 2.0);
	{
		PackedVector2Array tri;
		tri.push_back(btn_left.center + Vector2(-26, 0));
		tri.push_back(btn_left.center + Vector2(14, -24));
		tri.push_back(btn_left.center + Vector2(14, 24));
		PackedColorArray c;
		c.push_back(glyph);
		draw_polygon(tri, c);
	}
	// Right arrow
	draw_circle(btn_right.center, btn_right.radius, s_right ? pressed : base);
	draw_arc(btn_right.center, btn_right.radius, 0, Math_TAU, 32, rim, 2.0);
	{
		PackedVector2Array tri;
		tri.push_back(btn_right.center + Vector2(26, 0));
		tri.push_back(btn_right.center + Vector2(-14, -24));
		tri.push_back(btn_right.center + Vector2(-14, 24));
		PackedColorArray c;
		c.push_back(glyph);
		draw_polygon(tri, c);
	}
	// Jump (up arrow)
	draw_circle(btn_jump.center, btn_jump.radius, s_jump ? pressed : base);
	draw_arc(btn_jump.center, btn_jump.radius, 0, Math_TAU, 32, rim, 2.0);
	{
		PackedVector2Array tri;
		tri.push_back(btn_jump.center + Vector2(0, -28));
		tri.push_back(btn_jump.center + Vector2(-24, 12));
		tri.push_back(btn_jump.center + Vector2(24, 12));
		PackedColorArray c;
		c.push_back(glyph);
		draw_polygon(tri, c);
	}
	// Comfort-the-dog button: a heart
	draw_circle(btn_action.center, btn_action.radius, s_action ? pressed : base);
	draw_arc(btn_action.center, btn_action.radius, 0, Math_TAU, 32, rim, 2.0);
	{
		Color heart(1.0, 0.45, 0.55, 0.85);
		Vector2 hc = btn_action.center + Vector2(0, -4);
		draw_circle(hc + Vector2(-9, 0), 10.0, heart);
		draw_circle(hc + Vector2(9, 0), 10.0, heart);
		PackedVector2Array tri;
		tri.push_back(hc + Vector2(-18, 4));
		tri.push_back(hc + Vector2(18, 4));
		tri.push_back(hc + Vector2(0, 26));
		PackedColorArray c;
		c.push_back(heart);
		draw_polygon(tri, c);
	}
}
