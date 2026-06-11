#include "checkpoint.h"

#include "player.h"

#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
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
	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<RectangleShape2D> shape;
	shape.instantiate();
	shape->set_size(Vector2(70, 110));
	cs->set_shape(shape);
	add_child(cs);
	connect("body_entered", Callable(this, "on_body_entered"));
}

void Checkpoint::on_body_entered(Node2D *p_body) {
	Player *player = Object::cast_to<Player>(p_body);
	if (player == nullptr || activated) {
		return;
	}
	activated = true;
	if (finish) {
		player->finish();
	} else {
		player->set_respawn_point(get_global_position() + Vector2(0, -10));
		player->add_hope(5.0, "You join a yogi for three deep breaths. Peace returns. Checkpoint! (+5)");
	}
}

void Checkpoint::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	queue_redraw();
}

void Checkpoint::_draw() {
	if (finish) {
		// The summit: a fluttering tricolour
		double w = Math::sin(anim_time * 4.0) * 4.0;
		draw_line(Vector2(0, 40), Vector2(0, -70), Color(0.45, 0.3, 0.2), 4.0);
		draw_rect(Rect2(Vector2(2, -70), Vector2(52 + w, 12)), Color(1.0, 0.6, 0.2));
		draw_rect(Rect2(Vector2(2, -58), Vector2(52 + w, 12)), Color(0.98, 0.98, 0.98));
		draw_rect(Rect2(Vector2(2, -46), Vector2(52 + w, 12)), Color(0.05, 0.5, 0.06));
		draw_arc(Vector2(28 + w * 0.5, -52), 5.0, 0.0, Math_TAU, 24, Color(0.05, 0.2, 0.6), 1.5);
		for (int i = 0; i < 8; i++) {
			double a = i * Math_PI / 4.0;
			draw_line(Vector2(28 + w * 0.5, -52), Vector2(28 + w * 0.5 + Math::cos(a) * 5.0, -52 + Math::sin(a) * 5.0), Color(0.05, 0.2, 0.6), 1.0);
		}
	} else {
		// A yogi in lotus pose on a mat
		double breathe = Math::sin(anim_time * 1.5) * 1.5;
		Color robe(0.9, 0.55, 0.15);
		Color skin(0.7, 0.48, 0.32);
		draw_rect(Rect2(-30, 36, 60, 6), Color(0.5, 0.2, 0.5)); // mat
		PackedVector2Array body;
		body.push_back(Vector2(-20, 36));
		body.push_back(Vector2(20, 36));
		body.push_back(Vector2(12, 8 - breathe));
		body.push_back(Vector2(-12, 8 - breathe));
		PackedColorArray col;
		col.push_back(robe);
		draw_polygon(body, col);
		draw_circle(Vector2(0, -1 - breathe), 8.0, skin);
		draw_line(Vector2(-12, 14 - breathe), Vector2(-22, 26), skin, 4.0); // arms resting
		draw_line(Vector2(12, 14 - breathe), Vector2(22, 26), skin, 4.0);
		// A calm aura
		draw_circle(Vector2(0, 8), 38.0 + breathe * 3.0, Color(1.0, 0.9, 0.5, 0.10));
	}
}
