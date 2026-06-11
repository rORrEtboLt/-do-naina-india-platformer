#include "backdrop.h"

#include "player.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void Backdrop::_bind_methods() {
}

void Backdrop::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	queue_redraw();
}

void Backdrop::_draw() {
	if (player == nullptr) {
		return;
	}
	const double W = 1280.0;
	const double H = 720.0;

	double px = player->get_global_position().x;
	double progress = Math::clamp(px / 11600.0, 0.0, 1.0);
	double cam_x = Math::clamp(px, 640.0, 11320.0) - 640.0;

	// Sky: a brown-grey smog dome that clears into Himalayan blue.
	Color top_smog(0.52, 0.47, 0.42), top_clear(0.32, 0.58, 0.88);
	Color bot_smog(0.68, 0.6, 0.5), bot_clear(0.78, 0.89, 0.96);
	Color top = top_smog.lerp(top_clear, progress);
	Color bot = bot_smog.lerp(bot_clear, progress);
	const int strips = 24;
	for (int i = 0; i < strips; i++) {
		double t0 = double(i) / strips;
		draw_rect(Rect2(0, t0 * H, W, H / strips + 1.0), top.lerp(bot, t0));
	}

	// The sun, choked at first, brilliant later.
	Color sun = Color(0.85, 0.75, 0.6, 0.5).lerp(Color(1.0, 0.95, 0.7, 1.0), progress);
	draw_circle(Vector2(W * 0.78, 130.0), 42.0, sun);

	// Far mountains (fade in as you travel east and up)
	double m_alpha = Math::clamp((progress - 0.25) * 1.8, 0.0, 1.0);
	if (m_alpha > 0.01) {
		for (int i = 0; i < 7; i++) {
			double span = W + 520.0;
			double x = Math::fposmod(i * 430.0 - cam_x * 0.12, span) - 260.0;
			double peak = 200.0 + ((i * 67) % 90);
			Color rock(0.42, 0.48, 0.62, m_alpha * 0.85);
			PackedVector2Array tri;
			tri.push_back(Vector2(x, 540));
			tri.push_back(Vector2(x + 215, peak));
			tri.push_back(Vector2(x + 430, 540));
			PackedColorArray col;
			col.push_back(rock);
			draw_polygon(tri, col);
			// Snow cap
			PackedVector2Array cap;
			cap.push_back(Vector2(x + 215 - 42, peak + 66));
			cap.push_back(Vector2(x + 215, peak));
			cap.push_back(Vector2(x + 215 + 42, peak + 66));
			PackedColorArray capcol;
			capcol.push_back(Color(0.97, 0.97, 1.0, m_alpha));
			draw_polygon(cap, capcol);
		}
	}

	// City skyline (fades out)
	double c_alpha = Math::clamp(1.0 - progress * 1.6, 0.0, 1.0);
	if (c_alpha > 0.01) {
		for (int i = 0; i < 12; i++) {
			double span = W + 240.0;
			double x = Math::fposmod(i * 185.0 - cam_x * 0.25, span) - 120.0;
			double bh = 140.0 + ((i * 73) % 130);
			Color block(0.3, 0.28, 0.27, c_alpha * 0.9);
			draw_rect(Rect2(x, 560.0 - bh, 120.0, bh), block);
			// Water tank on some roofs
			if (i % 3 == 0) {
				draw_rect(Rect2(x + 30, 560.0 - bh - 18, 24, 18), block.darkened(0.2));
			}
		}
		// A drifting haze band over the skyline
		draw_rect(Rect2(0, 380, W, 130), Color(0.6, 0.56, 0.48, c_alpha * 0.25));
	}

	// Birds gliding free in clear air
	if (progress > 0.55) {
		double b_alpha = Math::clamp((progress - 0.55) * 3.0, 0.0, 1.0);
		for (int i = 0; i < 4; i++) {
			double bx = Math::fposmod(i * 350.0 + anim_time * 28.0, W + 80.0) - 40.0;
			double by = 160.0 + (i * 47) % 110 + Math::sin(anim_time * 2.0 + i) * 8.0;
			double flap = Math::sin(anim_time * 8.0 + i * 1.3) * 5.0;
			Color ink(0.15, 0.15, 0.2, b_alpha);
			draw_line(Vector2(bx - 9, by - flap), Vector2(bx, by), ink, 2.0);
			draw_line(Vector2(bx, by), Vector2(bx + 9, by - flap), ink, 2.0);
		}
	}
}
