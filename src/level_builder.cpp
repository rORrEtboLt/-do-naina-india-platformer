#include "level_builder.h"

#include "backdrop.h"
#include "checkpoint.h"
#include "collectible.h"
#include "dog_companion.h"
#include "hazard.h"
#include "hud.h"
#include "moving_platform.h"
#include "player.h"

#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
#include <godot_cpp/classes/static_body2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

// Terrain palette
static const Color CITY_GROUND(0.45, 0.42, 0.38);
static const Color ROAD(0.32, 0.31, 0.30);
static const Color MIX_GROUND(0.40, 0.48, 0.32);
static const Color GREEN_GROUND(0.30, 0.55, 0.30);
static const Color HILL(0.26, 0.50, 0.28);

void LevelBuilder::_bind_methods() {
}

void LevelBuilder::add_block(const Rect2 &p_rect, const Color &p_color) {
	StaticBody2D *sb = memnew(StaticBody2D);
	sb->set_position(p_rect.get_center());
	CollisionShape2D *cs = memnew(CollisionShape2D);
	Ref<RectangleShape2D> shape;
	shape.instantiate();
	shape->set_size(p_rect.size);
	cs->set_shape(shape);
	sb->add_child(cs);
	add_child(sb);
	blocks.push_back({ p_rect, p_color });
}

void LevelBuilder::add_ground(double p_x0, double p_x1, const Color &p_color) {
	add_block(Rect2(p_x0, 600, p_x1 - p_x0, 250), p_color);
}

void LevelBuilder::add_drain(double p_x0, double p_x1) {
	Rect2 liquid(p_x0, 680, p_x1 - p_x0, 170);
	drains.push_back(liquid);
	Hazard *hz = add_hazard(Hazard::DRAIN, Vector2((p_x0 + p_x1) * 0.5, 760), Vector2(p_x1 - p_x0, 140));
	(void)hz;
}

Hazard *LevelBuilder::add_hazard(int p_type, const Vector2 &p_pos, const Vector2 &p_size, double p_range, double p_speed, int p_variant) {
	Hazard *hz = memnew(Hazard);
	hz->configure(p_type, p_size, p_range, p_speed, p_variant);
	hz->set_position(p_pos);
	add_child(hz);
	return hz;
}

Collectible *LevelBuilder::add_collectible(int p_type, const Vector2 &p_pos) {
	Collectible *c = memnew(Collectible);
	c->configure(p_type);
	c->set_position(p_pos);
	add_child(c);
	return c;
}

void LevelBuilder::add_checkpoint(const Vector2 &p_pos, bool p_finish) {
	Checkpoint *cp = memnew(Checkpoint);
	cp->configure(p_finish);
	cp->set_position(p_pos);
	add_child(cp);
}

void LevelBuilder::add_moving_platform(int p_style, const Vector2 &p_pos, const Vector2 &p_move_offset, double p_period) {
	MovingPlatform *mp = memnew(MovingPlatform);
	mp->configure(p_style, p_move_offset, p_period);
	mp->set_position(p_pos);
	add_child(mp);
}

void LevelBuilder::add_decor(int p_type, const Vector2 &p_pos, double p_scale) {
	decors.push_back({ p_type, p_pos, p_scale });
}

void LevelBuilder::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	player = memnew(Player);
	player->set_position(Vector2(120, 520));

	CanvasLayer *bg_layer = memnew(CanvasLayer);
	bg_layer->set_layer(-10);
	Backdrop *backdrop = memnew(Backdrop);
	backdrop->set_player(player);
	bg_layer->add_child(backdrop);
	add_child(bg_layer);

	build_level();

	add_child(player);

	DogCompanion *dog = memnew(DogCompanion);
	dog->set_player(player);
	dog->set_position(Vector2(60, 555));
	add_child(dog);

	GameHUD *hud = memnew(GameHUD);
	hud->set_player(player);
	add_child(hud);

	player->show_message("Namaste! Walk east with your dog - through all that India is. ->");
}

void LevelBuilder::build_level() {
	// World walls
	add_block(Rect2(-80, 200, 80, 650), Color(0.2, 0.2, 0.2));
	add_block(Rect2(11900, 250, 80, 600), Color(0.5, 0.55, 0.65));

	// ============ ACT I : THE CITY (0 - 6000) ============
	// Opening street
	add_ground(0, 880, CITY_GROUND);
	add_decor(BUILDING, Vector2(220, 600), 1.0);
	add_decor(BUILDING, Vector2(450, 600), 1.25);
	add_decor(POLE, Vector2(700, 600), 1.0);
	add_collectible(Collectible::PLASTIC, Vector2(520, 585));

	// First open drain
	add_drain(880, 1000);

	// Wires and stains
	add_ground(1000, 1900, CITY_GROUND);
	add_collectible(Collectible::PLASTIC, Vector2(1110, 585));
	add_decor(BUILDING, Vector2(1300, 600), 1.1);
	add_hazard(Hazard::GUTKA, Vector2(1355, 540), Vector2(50, 60));
	add_decor(POLE, Vector2(1640, 600), 1.0);
	add_hazard(Hazard::WIRE, Vector2(1640, 470), Vector2(150, 60)); // tangle on the pole
	add_hazard(Hazard::WIRE, Vector2(1790, 585), Vector2(90, 26)); // fallen line on the road

	add_drain(1900, 2030);

	// The smog quarter, with waste burning in the open
	add_ground(2030, 3000, CITY_GROUND);
	add_hazard(Hazard::SMOG, Vector2(2515, 470), Vector2(850, 260));
	add_hazard(Hazard::FIRE, Vector2(2480, 572), Vector2(80, 50));
	add_decor(BUILDING, Vector2(2220, 600), 0.95);
	add_decor(BUILDING, Vector2(2820, 600), 1.2);
	add_collectible(Collectible::PLASTIC, Vector2(2700, 585));

	// The road: traffic, and a cow nobody cares for
	add_ground(3000, 4000, ROAD);
	add_hazard(Hazard::COW, Vector2(3080, 558), Vector2(90, 60), 50.0, 0.4);
	add_hazard(Hazard::TRAFFIC, Vector2(3350, 565), Vector2(90, 70), 270.0, 1.6, 0);
	add_hazard(Hazard::TRAFFIC, Vector2(3720, 560), Vector2(130, 80), 240.0, 1.1, 1);
	add_block(Rect2(3280, 470, 140, 22), Color(0.55, 0.52, 0.48)); // footbridge slabs
	add_block(Rect2(3600, 470, 140, 22), Color(0.55, 0.52, 0.48));

	// The festival street: joy and noise, flags and crackers
	add_ground(4000, 4900, CITY_GROUND);
	add_decor(FLAGS, Vector2(4100, 600), 1.0);
	add_decor(SHRINE, Vector2(4480, 600), 1.0);
	add_decor(FLAGS, Vector2(4500, 600), 1.0);
	add_hazard(Hazard::CRACKER, Vector2(4330, 588), Vector2(110, 24));
	add_hazard(Hazard::CRACKER, Vector2(4680, 588), Vector2(110, 24));
	add_collectible(Collectible::PLASTIC, Vector2(4820, 585));

	add_drain(4900, 5040);

	// Last stretch of the old city
	add_ground(5040, 6000, CITY_GROUND);
	add_hazard(Hazard::GUTKA, Vector2(5200, 545), Vector2(50, 60));
	add_decor(BUILDING, Vector2(5340, 600), 1.0);
	add_decor(POLE, Vector2(5620, 600), 1.0);
	add_hazard(Hazard::WIRE, Vector2(5560, 585), Vector2(90, 26));
	add_collectible(Collectible::PLASTIC, Vector2(5760, 585));
	add_collectible(Collectible::PLASTIC, Vector2(5890, 585));

	// ============ TRANSITION (6000 - 7100) ============
	add_ground(6000, 6800, MIX_GROUND);
	add_decor(TREE, Vector2(6150, 600), 0.9);
	add_decor(TREE, Vector2(6650, 600), 1.1);
	add_checkpoint(Vector2(6420, 560), false);

	// An autorickshaw ferries you over the last broken stretch of road
	add_moving_platform(MovingPlatform::AUTO_RICKSHAW, Vector2(6950, 600), Vector2(140, 0), 3.2);

	// ============ ACT II : THE OPEN COUNTRY (7100 - 11900) ============
	add_ground(7100, 8000, GREEN_GROUND);
	add_decor(TREE, Vector2(7220, 600), 1.0);
	add_decor(TREE, Vector2(7480, 600), 1.3);
	add_collectible(Collectible::FRUIT, Vector2(7320, 540));
	add_collectible(Collectible::FRUIT, Vector2(7420, 505));
	add_collectible(Collectible::FRUIT, Vector2(7520, 540));
	add_decor(FRIENDLY_DOG, Vector2(7700, 600), 1.0);
	add_decor(TREE, Vector2(7860, 600), 0.9);

	// Climbing hills
	add_block(Rect2(8000, 520, 240, 330), HILL);
	add_block(Rect2(8300, 440, 240, 410), HILL);
	add_collectible(Collectible::FRUIT, Vector2(8120, 470));
	add_collectible(Collectible::FRUIT, Vector2(8420, 390));
	add_decor(DEER, Vector2(8460, 440), 1.0);

	// High meadow: peace, craft, art
	add_ground(8600, 9600, GREEN_GROUND);
	add_decor(PEACOCK, Vector2(8800, 600), 1.0);
	add_checkpoint(Vector2(9000, 560), false);
	add_decor(SHRINE, Vector2(9320, 600), 1.2);
	add_collectible(Collectible::ART, Vector2(9320, 540));
	add_decor(TREE, Vector2(9520, 600), 1.2);

	// A painted lorry carries you across the river valley
	add_moving_platform(MovingPlatform::PAINTED_LORRY, Vector2(9850, 600), Vector2(210, 0), 4.5);

	// The final ascent to the falls
	add_ground(10100, 11900, GREEN_GROUND);
	add_collectible(Collectible::FRUIT, Vector2(10250, 540));
	add_collectible(Collectible::FRUIT, Vector2(10360, 540));
	add_decor(WATERFALL, Vector2(10550, 600), 1.0);
	add_decor(TREE, Vector2(10760, 600), 1.1);
	add_collectible(Collectible::ART, Vector2(11050, 555));
	add_decor(TREE, Vector2(11250, 600), 1.3);
	add_decor(DEER, Vector2(11420, 600), 1.0);
	add_checkpoint(Vector2(11680, 545), true); // the summit
}

void LevelBuilder::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	anim_time += p_delta;
	queue_redraw();
}

void LevelBuilder::_draw() {
	// Terrain
	for (const Block &b : blocks) {
		draw_rect(b.rect, b.color);
		draw_rect(Rect2(b.rect.position, Vector2(b.rect.size.x, 6)), b.color.lightened(0.18));
	}
	// Drain liquid in the gaps
	for (const Rect2 &d : drains) {
		draw_rect(d, Color(0.17, 0.27, 0.12));
		draw_rect(Rect2(d.position, Vector2(d.size.x, 7)), Color(0.32, 0.44, 0.2));
		for (int i = 0; i < 3; i++) {
			double bx = d.position.x + d.size.x * (0.25 + 0.25 * i);
			double by = d.position.y + 16.0 + Math::sin(anim_time * 2.0 + i * 2.1) * 5.0;
			draw_circle(Vector2(bx, by), 3.0, Color(0.45, 0.55, 0.3, 0.7));
		}
	}
	for (const Decor &d : decors) {
		draw_decor(d);
	}
}

void LevelBuilder::draw_decor(const Decor &d) {
	const Vector2 p = d.pos; // ground anchor
	const double s = d.scale;
	switch (d.type) {
		case BUILDING: {
			double w = 150 * s, h = 220 * s;
			Color wall(0.62, 0.55, 0.48);
			draw_rect(Rect2(p.x - w / 2, p.y - h, w, h), wall);
			draw_rect(Rect2(p.x - w / 2, p.y - h, w, 10 * s), wall.darkened(0.25));
			for (int r = 0; r < 4; r++) {
				for (int c = 0; c < 3; c++) {
					draw_rect(Rect2(p.x - w / 2 + (12 + c * 46) * s, p.y - h + (26 + r * 48) * s, 24 * s, 28 * s), Color(0.25, 0.3, 0.4));
				}
			}
			// Streaks of damp and grime
			draw_rect(Rect2(p.x - w / 2 + 6 * s, p.y - h + 10 * s, 5 * s, h * 0.6), Color(0.3, 0.3, 0.28, 0.4));
			break;
		}
		case POLE: {
			draw_rect(Rect2(p.x - 4, p.y - 190, 8, 190), Color(0.35, 0.33, 0.3));
			draw_rect(Rect2(p.x - 26, p.y - 190, 52, 6), Color(0.3, 0.28, 0.26));
			// A hopeless knot of cables sagging off the crossarm
			for (int i = 0; i < 5; i++) {
				double sag = 18.0 + i * 7.0;
				Vector2 a(p.x - 26 + i * 3, p.y - 184);
				Vector2 b(p.x + 120 + i * 14, p.y - 150 + sag);
				Vector2 mid = (a + b) * 0.5 + Vector2(0, sag);
				draw_line(a, mid, Color(0.08, 0.08, 0.08), 1.5);
				draw_line(mid, b, Color(0.08, 0.08, 0.08), 1.5);
			}
			break;
		}
		case FLAGS: {
			// Festival bunting between two points
			Vector2 a(p.x - 130, p.y - 200);
			Vector2 b(p.x + 130, p.y - 200);
			Color string_col(0.4, 0.35, 0.3);
			draw_line(a, a.lerp(b, 0.5) + Vector2(0, 26), string_col, 1.5);
			draw_line(a.lerp(b, 0.5) + Vector2(0, 26), b, string_col, 1.5);
			Color cols[4] = { Color(0.95, 0.55, 0.1), Color(0.2, 0.6, 0.3), Color(0.85, 0.2, 0.3), Color(0.95, 0.8, 0.2) };
			for (int i = 0; i < 8; i++) {
				double t = (i + 0.5) / 8.0;
				Vector2 base = (t < 0.5 ? a.lerp(a.lerp(b, 0.5) + Vector2(0, 26), t * 2.0)
									  : (a.lerp(b, 0.5) + Vector2(0, 26)).lerp(b, (t - 0.5) * 2.0));
				double sway = Math::sin(anim_time * 3.0 + i) * 2.0;
				PackedVector2Array tri;
				tri.push_back(base);
				tri.push_back(base + Vector2(12, 2));
				tri.push_back(base + Vector2(6 + sway, 18));
				PackedColorArray cc;
				cc.push_back(cols[i % 4]);
				draw_polygon(tri, cc);
			}
			break;
		}
		case TREE: {
			double h = 130 * s;
			draw_rect(Rect2(p.x - 7 * s, p.y - h * 0.55, 14 * s, h * 0.55), Color(0.4, 0.28, 0.16));
			draw_circle(Vector2(p.x, p.y - h * 0.72), 46 * s, Color(0.2, 0.45, 0.2));
			draw_circle(Vector2(p.x - 30 * s, p.y - h * 0.58), 32 * s, Color(0.24, 0.5, 0.22));
			draw_circle(Vector2(p.x + 30 * s, p.y - h * 0.58), 32 * s, Color(0.17, 0.4, 0.18));
			break;
		}
		case PEACOCK: {
			// The national bird, tail fanned
			Color body(0.1, 0.35, 0.7);
			for (int i = 0; i < 7; i++) {
				double a = Math_PI * (0.25 + 0.5 * i / 6.0);
				Vector2 tip = Vector2(p.x, p.y - 26) - Vector2(Math::cos(a), Math::sin(a)) * 56.0;
				draw_line(Vector2(p.x, p.y - 26), tip, Color(0.1, 0.5, 0.3), 5.0);
				draw_circle(tip, 6.0, Color(0.05, 0.3, 0.5));
				draw_circle(tip, 3.0, Color(0.9, 0.7, 0.2));
			}
			draw_circle(Vector2(p.x, p.y - 22), 13.0, body);
			draw_rect(Rect2(p.x - 2, p.y - 12, 4, 12), body.darkened(0.2)); // legs
			draw_circle(Vector2(p.x + 10, p.y - 38), 7.0, body);
			draw_line(Vector2(p.x + 10, p.y - 45), Vector2(p.x + 10, p.y - 52), Color(0.9, 0.7, 0.2), 2.0); // crest
			draw_circle(Vector2(p.x + 12, p.y - 39), 1.5, Color(0, 0, 0));
			break;
		}
		case DEER: {
			Color coat(0.7, 0.5, 0.3);
			double graze = Math::sin(anim_time * 1.2) * 3.0;
			draw_rect(Rect2(p.x - 22, p.y - 40, 44, 20), coat);
			for (int i = 0; i < 4; i++) {
				draw_rect(Rect2(p.x - 18 + i * 11, p.y - 22, 4, 22), coat.darkened(0.2));
			}
			draw_circle(Vector2(p.x + 26, p.y - 46 + graze), 7.0, coat);
			draw_line(Vector2(p.x + 28, p.y - 52 + graze), Vector2(p.x + 34, p.y - 64 + graze), coat.darkened(0.3), 2.0);
			draw_line(Vector2(p.x + 24, p.y - 52 + graze), Vector2(p.x + 22, p.y - 64 + graze), coat.darkened(0.3), 2.0);
			// Chital spots
			for (int i = 0; i < 5; i++) {
				draw_circle(Vector2(p.x - 14 + i * 7, p.y - 32 + (i % 2) * 5), 1.5, Color(0.95, 0.92, 0.85));
			}
			break;
		}
		case WATERFALL: {
			// Cliff and cascade
			double top = p.y - 420;
			draw_rect(Rect2(p.x - 90, top, 70, 420), Color(0.45, 0.42, 0.4));
			draw_rect(Rect2(p.x + 40, top, 70, 420), Color(0.45, 0.42, 0.4));
			// Falling water, shimmering
			for (int i = 0; i < 4; i++) {
				double shift = Math::fmod(anim_time * 160.0 + i * 90.0, 360.0);
				draw_rect(Rect2(p.x - 36 + i * 18, top + shift, 12, 70), Color(0.7, 0.85, 0.98, 0.8));
			}
			draw_rect(Rect2(p.x - 40, top, 80, 420), Color(0.55, 0.75, 0.95, 0.45));
			// Mist at the base
			for (int i = 0; i < 4; i++) {
				draw_circle(Vector2(p.x - 36 + i * 24, p.y - 8 + Math::sin(anim_time * 3.0 + i) * 3.0), 14.0, Color(0.85, 0.92, 1.0, 0.5));
			}
			break;
		}
		case SHRINE: {
			// A small roadside shrine with carved pillars
			double w = 110 * s, h = 120 * s;
			Color stone(0.75, 0.6, 0.4);
			draw_rect(Rect2(p.x - w / 2, p.y - h, w, h), stone);
			draw_rect(Rect2(p.x - w / 2 + 10 * s, p.y - h + 30 * s, 16 * s, h - 30 * s), stone.darkened(0.25));
			draw_rect(Rect2(p.x + w / 2 - 26 * s, p.y - h + 30 * s, 16 * s, h - 30 * s), stone.darkened(0.25));
			draw_rect(Rect2(p.x - 18 * s, p.y - 56 * s, 36 * s, 56 * s), Color(0.2, 0.12, 0.08)); // doorway
			// Shikhara (tower)
			PackedVector2Array tower;
			tower.push_back(Vector2(p.x - w / 2, p.y - h));
			tower.push_back(Vector2(p.x + w / 2, p.y - h));
			tower.push_back(Vector2(p.x, p.y - h - 70 * s));
			PackedColorArray tc;
			tc.push_back(stone.darkened(0.1));
			draw_polygon(tower, tc);
			draw_circle(Vector2(p.x, p.y - h - 74 * s), 5.0 * s, Color(0.9, 0.7, 0.2)); // kalash
			break;
		}
		case FRIENDLY_DOG: {
			// A happy stray, well fed by the village
			Color fur(0.8, 0.72, 0.6);
			double wag = Math::sin(anim_time * 9.0) * 6.0;
			draw_rect(Rect2(p.x - 14, p.y - 18, 28, 12), fur);
			draw_rect(Rect2(p.x - 11, p.y - 7, 4, 7), fur.darkened(0.2));
			draw_rect(Rect2(p.x + 7, p.y - 7, 4, 7), fur.darkened(0.2));
			draw_circle(Vector2(p.x + 16, p.y - 22), 7.0, fur);
			draw_rect(Rect2(p.x + 12, p.y - 32, 3, 7), fur.darkened(0.25));
			draw_rect(Rect2(p.x + 18, p.y - 32, 3, 7), fur.darkened(0.25));
			draw_line(Vector2(p.x - 14, p.y - 14), Vector2(p.x - 22, p.y - 24 + wag), fur.darkened(0.2), 3.0);
			draw_circle(Vector2(p.x + 18, p.y - 23), 1.4, Color(0, 0, 0));
			break;
		}
	}
}
