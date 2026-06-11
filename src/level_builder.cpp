#include "level_builder.h"

#include "checkpoint.h"
#include "collectible.h"
#include "dog_companion.h"
#include "hazard.h"
#include "hud.h"
#include "moving_platform.h"
#include "player.h"
#include "prims.h"

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/directional_light3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/sky.hpp>
#include <godot_cpp/classes/static_body3d.hpp>
#include <godot_cpp/classes/world_environment.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

static const double S = 1.0 / 50.0; // 50 px = 1 m
static const double GROUND_PX = 600.0; // 2D ground line -> world y 0

// Terrain palette
static const Color CITY_GROUND(0.45, 0.42, 0.38);
static const Color ROAD(0.32, 0.31, 0.30);
static const Color MIX_GROUND(0.40, 0.48, 0.32);
static const Color GREEN_GROUND(0.30, 0.55, 0.30);
static const Color HILL(0.26, 0.50, 0.28);

void LevelBuilder::_bind_methods() {
}

Vector3 LevelBuilder::P(double p_x_px, double p_y_px, double p_z) {
	return Vector3(p_x_px * S, (GROUND_PX - p_y_px) * S, p_z);
}

void LevelBuilder::add_block_px(double p_x_px, double p_y_px, double p_w_px, double p_h_px, const Color &p_color, double p_depth) {
	// (x,y,w,h) is the 2D top-left rect; build a solid box with depth
	Vector3 size(p_w_px * S, p_h_px * S, p_depth);
	Vector3 center = P(p_x_px + p_w_px * 0.5, p_y_px + p_h_px * 0.5);

	StaticBody3D *sb = memnew(StaticBody3D);
	sb->set_position(center);
	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<BoxShape3D> shape;
	shape.instantiate();
	shape->set_size(size);
	cs->set_shape(shape);
	sb->add_child(cs);
	add_child(sb);

	prims::box(sb, size, Vector3(), p_color);
	// A lighter top face strip
	prims::box(sb, Vector3(size.x, 0.08, size.z + 0.02), Vector3(0, size.y * 0.5 - 0.04, 0), p_color.lightened(0.18));
}

void LevelBuilder::add_ground(double p_x0_px, double p_x1_px, const Color &p_color) {
	add_block_px(p_x0_px, 600, p_x1_px - p_x0_px, 250, p_color);
}

void LevelBuilder::add_drain(double p_x0_px, double p_x1_px) {
	double w = (p_x1_px - p_x0_px) * S;
	Hazard *hz = add_hazard(Hazard::DRAIN, P((p_x0_px + p_x1_px) * 0.5, 760), Vector3(w, 2.8, 8.0));
	(void)hz;
	// Pit walls so you fall into liquid, not the void sides
}

Hazard *LevelBuilder::add_hazard(int p_type, const Vector3 &p_pos, const Vector3 &p_size, double p_range, double p_speed, int p_variant) {
	Hazard *hz = memnew(Hazard);
	hz->configure(p_type, p_size, p_range, p_speed, p_variant);
	hz->set_position(p_pos);
	add_child(hz);
	return hz;
}

Collectible *LevelBuilder::add_collectible(int p_type, const Vector3 &p_pos) {
	Collectible *c = memnew(Collectible);
	c->configure(p_type);
	c->set_position(p_pos);
	add_child(c);
	return c;
}

void LevelBuilder::add_checkpoint(const Vector3 &p_pos, bool p_finish) {
	Checkpoint *cp = memnew(Checkpoint);
	cp->configure(p_finish);
	cp->set_position(p_pos);
	add_child(cp);
}

void LevelBuilder::add_moving_platform(int p_style, const Vector3 &p_pos, const Vector3 &p_move_offset, double p_period) {
	MovingPlatform *mp = memnew(MovingPlatform);
	mp->configure(p_style, p_move_offset, p_period);
	mp->set_position(p_pos);
	add_child(mp);
}

void LevelBuilder::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	build_environment();

	player = memnew(Player);
	player->set_position(Vector3(2.4, 1.5, 0));

	build_level();

	add_child(player);

	camera = memnew(Camera3D);
	camera->set_position(player->get_position() + Vector3(1.6, 2.4, 10.5));
	add_child(camera);
	camera->make_current();

	DogCompanion *dog = memnew(DogCompanion);
	dog->set_player(player);
	dog->set_position(Vector3(1.2, 1.2, 0.35));
	add_child(dog);

	GameHUD *hud = memnew(GameHUD);
	hud->set_player(player);
	add_child(hud);

	player->show_message("Namaste! Walk east with your dog - through all that India is. ->");
}

void LevelBuilder::build_environment() {
	sun = memnew(DirectionalLight3D);
	sun->set_rotation(Vector3(-0.9, 0.5, 0));
	sun->set_param(Light3D::PARAM_ENERGY, 0.9);
	add_child(sun);

	sky_mat.instantiate();
	Ref<Sky> sky;
	sky.instantiate();
	sky->set_material(sky_mat);

	env.instantiate();
	env->set_background(Environment::BG_SKY);
	env->set_sky(sky);
	env->set_ambient_source(Environment::AMBIENT_SOURCE_SKY);
	env->set_fog_enabled(true);

	WorldEnvironment *we = memnew(WorldEnvironment);
	we->set_environment(env);
	add_child(we);
}

void LevelBuilder::build_level() {
	// World walls
	add_block_px(-80, 200, 80, 650, Color(0.2, 0.2, 0.2));
	add_block_px(11900, 250, 80, 600, Color(0.5, 0.55, 0.65));

	decor_mountains();

	// ============ ACT I : THE CITY (0 - 6000) ============
	add_ground(0, 880, CITY_GROUND);
	decor_building(P(220, 600, -7), 1.0);
	decor_building(P(450, 600, -8), 1.25);
	decor_pole(P(700, 600, -3.2));
	add_collectible(Collectible::PLASTIC, P(520, 580));

	add_drain(880, 1000);

	add_ground(1000, 1900, CITY_GROUND);
	add_collectible(Collectible::PLASTIC, P(1110, 580));
	decor_building(P(1300, 600, -7.5), 1.1);
	add_hazard(Hazard::GUTKA, P(1355, 595), Vector3(1.0, 1.2, 1.0));
	decor_pole(P(1640, 600, -3.2));
	add_hazard(Hazard::WIRE, P(1790, 595), Vector3(1.8, 0.5, 1.6)); // fallen line on the road

	add_drain(1900, 2030);

	// The smog quarter, with waste burning in the open
	add_ground(2030, 3000, CITY_GROUND);
	add_hazard(Hazard::SMOG, P(2515, 470), Vector3(17.0, 5.2, 9.0));
	add_hazard(Hazard::FIRE, P(2480, 597), Vector3(1.6, 1.0, 1.4));
	decor_building(P(2220, 600, -7), 0.95);
	decor_building(P(2820, 600, -8.5), 1.2);
	add_collectible(Collectible::PLASTIC, P(2700, 580));

	// The road: traffic, and a cow nobody cares for
	add_ground(3000, 4000, ROAD);
	add_hazard(Hazard::COW, P(3080, 600), Vector3(2.4, 1.6, 0.9), 1.0, 0.4);
	add_hazard(Hazard::TRAFFIC, P(3350, 600), Vector3(1.8, 1.4, 1.1), 5.4, 1.6, 0);
	add_hazard(Hazard::TRAFFIC, P(3720, 600), Vector3(2.8, 1.7, 1.3), 4.8, 1.1, 1);
	add_block_px(3280, 470, 140, 22, Color(0.55, 0.52, 0.48), 2.2); // footbridge slabs
	add_block_px(3600, 470, 140, 22, Color(0.55, 0.52, 0.48), 2.2);

	// The festival street: joy and noise, flags and crackers
	add_ground(4000, 4900, CITY_GROUND);
	decor_flags(P(4100, 600, -2.5));
	decor_shrine(P(4480, 600, -5.5), 1.0);
	decor_flags(P(4500, 600, -2.5));
	add_hazard(Hazard::CRACKER, P(4330, 600), Vector3(2.2, 0.6, 0.8));
	add_hazard(Hazard::CRACKER, P(4680, 600), Vector3(2.2, 0.6, 0.8));
	add_collectible(Collectible::PLASTIC, P(4820, 580));

	add_drain(4900, 5040);

	// Last stretch of the old city
	add_ground(5040, 6000, CITY_GROUND);
	add_hazard(Hazard::GUTKA, P(5200, 595), Vector3(1.0, 1.2, 1.0));
	decor_building(P(5340, 600, -7), 1.0);
	decor_pole(P(5620, 600, -3.2));
	add_hazard(Hazard::WIRE, P(5560, 595), Vector3(1.8, 0.5, 1.6));
	add_collectible(Collectible::PLASTIC, P(5760, 580));
	add_collectible(Collectible::PLASTIC, P(5890, 580));

	// ============ TRANSITION (6000 - 7100) ============
	add_ground(6000, 6800, MIX_GROUND);
	decor_tree(P(6150, 600, -4), 0.9);
	decor_tree(P(6650, 600, -5), 1.1);
	add_checkpoint(P(6420, 600), false);

	// An autorickshaw ferries you over the last broken stretch of road
	add_moving_platform(MovingPlatform::AUTO_RICKSHAW, P(6950, 645), Vector3(2.8, 0, 0), 3.2);

	// ============ ACT II : THE OPEN COUNTRY (7100 - 11900) ============
	add_ground(7100, 8000, GREEN_GROUND);
	decor_tree(P(7220, 600, -4.5), 1.0);
	decor_tree(P(7480, 600, -6), 1.3);
	add_collectible(Collectible::FRUIT, P(7320, 540));
	add_collectible(Collectible::FRUIT, P(7420, 505));
	add_collectible(Collectible::FRUIT, P(7520, 540));
	decor_friendly_dog(P(7700, 600, 1.8));
	decor_tree(P(7860, 600, -4), 0.9);

	// Climbing hills
	add_block_px(8000, 520, 240, 330, HILL);
	add_block_px(8300, 440, 240, 410, HILL);
	add_collectible(Collectible::FRUIT, P(8120, 470));
	add_collectible(Collectible::FRUIT, P(8420, 390));
	decor_deer(P(8460, 440, -2));

	// High meadow: peace, craft, art
	add_ground(8600, 9600, GREEN_GROUND);
	decor_peacock(P(8800, 600, -2.2));
	add_checkpoint(P(9000, 600), false);
	decor_shrine(P(9320, 600, -5), 1.2);
	add_collectible(Collectible::ART, P(9320, 540));
	decor_tree(P(9520, 600, -5.5), 1.2);

	// A painted lorry carries you across the river valley
	add_moving_platform(MovingPlatform::PAINTED_LORRY, P(9850, 645), Vector3(4.2, 0, 0), 4.5);

	// The final ascent to the falls
	add_ground(10100, 11900, GREEN_GROUND);
	add_collectible(Collectible::FRUIT, P(10250, 540));
	add_collectible(Collectible::FRUIT, P(10360, 540));
	decor_waterfall(P(10550, 600, -6.5));
	decor_tree(P(10760, 600, -4.5), 1.1);
	add_collectible(Collectible::ART, P(11050, 555));
	decor_tree(P(11250, 600, -5.5), 1.3);
	decor_deer(P(11420, 600, -2.5));
	add_checkpoint(P(11680, 600), true); // the summit
}

// ---------------------------------------------------------------- decor ----

void LevelBuilder::decor_building(const Vector3 &p_pos, double p_scale) {
	double w = 3.0 * p_scale, h = 4.4 * p_scale, d = 3.0;
	Color wall(0.62, 0.55, 0.48);
	Node3D *b = memnew(Node3D);
	b->set_position(p_pos);
	add_child(b);
	prims::box(b, Vector3(w, h, d), Vector3(0, h / 2, 0), wall);
	prims::box(b, Vector3(w + 0.1, 0.2 * p_scale, d + 0.1), Vector3(0, h, 0), wall.darkened(0.25)); // parapet
	prims::box(b, Vector3(0.5, 0.36, 0.5), Vector3(w * 0.2, h + 0.18, 0), wall.darkened(0.2)); // water tank
	for (int r = 0; r < 3; r++) {
		for (int c = 0; c < 3; c++) {
			prims::box(b, Vector3(0.4 * p_scale, 0.5 * p_scale, 0.05), Vector3(-w * 0.3 + c * w * 0.3, h * 0.25 + r * h * 0.25, d / 2 + 0.02), Color(0.25, 0.3, 0.4));
		}
	}
	// A streak of damp and grime
	prims::box(b, Vector3(0.12, h * 0.6, 0.04), Vector3(-w * 0.42, h * 0.6, d / 2 + 0.02), Color(0.3, 0.3, 0.28, 0.6), 0.6);
}

void LevelBuilder::decor_pole(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	prims::cyl(n, 0.07, 0.09, 3.8, Vector3(0, 1.9, 0), Color(0.35, 0.33, 0.3));
	prims::box(n, Vector3(1.1, 0.08, 0.08), Vector3(0, 3.7, 0), Color(0.3, 0.28, 0.26));
	// A hopeless knot of sagging cables
	for (int i = 0; i < 4; i++) {
		MeshInstance3D *wire = prims::box(n, Vector3(3.2, 0.03, 0.03), Vector3(1.4, 3.3 - i * 0.18, -0.1 + i * 0.07), Color(0.08, 0.08, 0.08));
		wire->set_rotation(Vector3(0, 0, -0.28 - i * 0.07));
	}
}

void LevelBuilder::decor_flags(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	Color cols[4] = { Color(0.95, 0.55, 0.1), Color(0.2, 0.6, 0.3), Color(0.85, 0.2, 0.3), Color(0.95, 0.8, 0.2) };
	for (int i = 0; i < 8; i++) {
		double t = (i + 0.5) / 8.0;
		double x = -2.6 + t * 5.2;
		double y = 4.0 - Math::sin(t * Math_PI) * 0.5; // sag
		MeshInstance3D *f = prims::box(n, Vector3(0.26, 0.34, 0.02), Vector3(x, y - 0.2, 0), cols[i % 4]);
		f->set_rotation(Vector3(0.12, 0, 0));
	}
}

void LevelBuilder::decor_tree(const Vector3 &p_pos, double p_scale) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	prims::cyl(n, 0.14 * p_scale, 0.2 * p_scale, 1.5 * p_scale, Vector3(0, 0.75 * p_scale, 0), Color(0.4, 0.28, 0.16));
	prims::sphere(n, 0.95 * p_scale, Vector3(0, 1.9 * p_scale, 0), Color(0.2, 0.45, 0.2));
	prims::sphere(n, 0.65 * p_scale, Vector3(-0.6 * p_scale, 1.55 * p_scale, 0.2), Color(0.24, 0.5, 0.22));
	prims::sphere(n, 0.65 * p_scale, Vector3(0.6 * p_scale, 1.55 * p_scale, -0.2), Color(0.17, 0.4, 0.18));
}

void LevelBuilder::decor_peacock(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	Color body(0.1, 0.35, 0.7);
	// Fanned tail: a ring of flattened teal boxes
	for (int i = 0; i < 7; i++) {
		double a = Math_PI * (0.2 + 0.6 * i / 6.0);
		MeshInstance3D *feather = prims::box(n, Vector3(0.16, 1.15, 0.04), Vector3(-Math::cos(a) * 0.5, 0.55 + Math::sin(a) * 0.45, -0.15), Color(0.1, 0.5, 0.3));
		feather->set_rotation(Vector3(0, 0, a - Math_PI / 2.0));
		prims::sphere(n, 0.07, Vector3(-Math::cos(a) * 1.05, 0.55 + Math::sin(a) * 0.95, -0.12), Color(0.9, 0.7, 0.2), 1.0, true);
	}
	prims::sphere(n, 0.26, Vector3(0, 0.45, 0), body);
	prims::sphere(n, 0.14, Vector3(0.2, 0.85, 0), body);
	prims::box(n, Vector3(0.04, 0.18, 0.04), Vector3(0.24, 1.02, 0), Color(0.9, 0.7, 0.2)); // crest
	prims::box(n, Vector3(0.05, 0.25, 0.05), Vector3(0, 0.12, 0), body.darkened(0.2)); // legs
}

void LevelBuilder::decor_deer(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	Color coat(0.7, 0.5, 0.3);
	prims::box(n, Vector3(0.9, 0.4, 0.35), Vector3(0, 0.7, 0), coat);
	for (int i = 0; i < 4; i++) {
		prims::box(n, Vector3(0.09, 0.5, 0.09), Vector3(-0.32 + (i % 2) * 0.64, 0.25, 0.1 - 0.2 * (i / 2)), coat.darkened(0.2));
	}
	prims::sphere(n, 0.15, Vector3(0.55, 1.0, 0), coat);
	prims::cyl(n, 0.015, 0.03, 0.32, Vector3(0.6, 1.25, 0.07), coat.darkened(0.3)); // antlers
	prims::cyl(n, 0.015, 0.03, 0.32, Vector3(0.55, 1.25, -0.07), coat.darkened(0.3));
	for (int i = 0; i < 5; i++) { // chital spots
		prims::sphere(n, 0.03, Vector3(-0.3 + i * 0.15, 0.78 + (i % 2) * 0.1, 0.18), Color(0.95, 0.92, 0.85));
	}
}

void LevelBuilder::decor_waterfall(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	double h = 8.5;
	prims::box(n, Vector3(1.4, h, 2.4), Vector3(-1.2, h / 2, 0), Color(0.45, 0.42, 0.4)); // cliffs
	prims::box(n, Vector3(1.4, h, 2.4), Vector3(1.2, h / 2, 0), Color(0.45, 0.42, 0.4));
	prims::box(n, Vector3(1.0, h, 1.6), Vector3(0, h / 2, -0.3), Color(0.55, 0.75, 0.95), 0.5); // the falls
	for (int i = 0; i < 4; i++) { // mist
		MeshInstance3D *m = prims::sphere(n, 0.4 + 0.1 * i, Vector3(-0.7 + i * 0.45, 0.5, 0.5), Color(0.85, 0.92, 1.0), 0.45);
		anims.push_back({ m, m->get_position(), (double)i, 0.12, 0.0 });
	}
	prims::box(n, Vector3(4.0, 0.25, 3.4), Vector3(0, 0.12, 0.4), Color(0.5, 0.7, 0.9), 0.6); // pool
}

void LevelBuilder::decor_shrine(const Vector3 &p_pos, double p_scale) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	Color stone(0.75, 0.6, 0.4);
	double w = 2.2 * p_scale, h = 2.4 * p_scale;
	prims::box(n, Vector3(w, h, 1.8 * p_scale), Vector3(0, h / 2, 0), stone);
	prims::box(n, Vector3(0.3 * p_scale, h, 0.3 * p_scale), Vector3(-w / 2 + 0.2, h / 2, 0.9 * p_scale), stone.darkened(0.25)); // pillars
	prims::box(n, Vector3(0.3 * p_scale, h, 0.3 * p_scale), Vector3(w / 2 - 0.2, h / 2, 0.9 * p_scale), stone.darkened(0.25));
	prims::box(n, Vector3(0.7 * p_scale, 1.1 * p_scale, 0.1), Vector3(0, 0.55 * p_scale, 0.9 * p_scale + 0.02), Color(0.2, 0.12, 0.08)); // doorway
	prims::cyl(n, 0.0, w * 0.55, 1.4 * p_scale, Vector3(0, h + 0.7 * p_scale, 0), stone.darkened(0.1)); // shikhara
	prims::sphere(n, 0.12 * p_scale, Vector3(0, h + 1.45 * p_scale, 0), Color(0.9, 0.7, 0.2), 1.0, true); // kalash
}

void LevelBuilder::decor_friendly_dog(const Vector3 &p_pos) {
	Node3D *n = memnew(Node3D);
	n->set_position(p_pos);
	add_child(n);
	Color fur(0.8, 0.72, 0.6);
	prims::box(n, Vector3(0.55, 0.24, 0.22), Vector3(0, 0.3, 0), fur);
	prims::box(n, Vector3(0.07, 0.2, 0.07), Vector3(0.2, 0.1, 0.07), fur.darkened(0.2));
	prims::box(n, Vector3(0.07, 0.2, 0.07), Vector3(-0.2, 0.1, -0.07), fur.darkened(0.2));
	prims::sphere(n, 0.14, Vector3(0.32, 0.46, 0), fur);
	prims::box(n, Vector3(0.05, 0.12, 0.04), Vector3(0.27, 0.6, 0.06), fur.darkened(0.25));
	prims::box(n, Vector3(0.05, 0.12, 0.04), Vector3(0.27, 0.6, -0.06), fur.darkened(0.25));
	MeshInstance3D *tail = prims::box(n, Vector3(0.22, 0.05, 0.05), Vector3(-0.35, 0.42, 0), fur.darkened(0.2));
	anims.push_back({ tail, tail->get_position(), 0.0, 0.0, 0.0 }); // wag via rotation in _process (amplitude 0 -> special-cased)
}

void LevelBuilder::decor_mountains() {
	// The far Himalaya: big cones along the whole course, behind everything
	for (int i = 0; i < 14; i++) {
		double x = -10.0 + i * 20.0;
		double peak = 16.0 + ((i * 67) % 9);
		double depth = -45.0 - ((i * 31) % 18);
		prims::cyl(this, 0.0, 11.0, peak, Vector3(x, peak / 2 - 1.0, depth), Color(0.42, 0.48, 0.62));
		prims::cyl(this, 0.0, 3.2, peak * 0.3, Vector3(x, peak * 0.85 - 1.0, depth), Color(0.97, 0.97, 1.0)); // snow cap
	}
	// Birds gliding free, high up in the second half
	for (int i = 0; i < 4; i++) {
		Node3D *bird = memnew(Node3D);
		Vector3 base(150.0 + i * 25.0, 12.0 + (i % 2) * 3.0, -12.0 - i * 3.0);
		bird->set_position(base);
		add_child(bird);
		prims::box(bird, Vector3(0.5, 0.04, 0.12), Vector3(-0.25, 0, 0), Color(0.15, 0.15, 0.2));
		prims::box(bird, Vector3(0.5, 0.04, 0.12), Vector3(0.25, 0, 0), Color(0.15, 0.15, 0.2));
		anims.push_back({ bird, base, i * 1.3, 0.5, 1.2 });
	}
}

void LevelBuilder::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint() || player == nullptr) {
		return;
	}
	anim_time += p_delta;

	// Chase camera: side-on with a hint of depth, smoothed
	Vector3 ppos = player->get_global_position();
	Vector3 cam_target = ppos + Vector3(1.6, 2.4, 10.5);
	double k = 1.0 - Math::exp(-5.0 * p_delta);
	camera->set_global_position(camera->get_global_position().lerp(cam_target, k));
	camera->look_at(ppos + Vector3(1.6, 1.2, 0));

	// The land heals as you go east: smog gives way to mountain air
	double progress = Math::clamp(ppos.x / 232.0, 0.0, 1.0);
	Color sky_top = Color(0.52, 0.47, 0.42).lerp(Color(0.30, 0.55, 0.88), progress);
	Color horizon = Color(0.68, 0.6, 0.5).lerp(Color(0.78, 0.89, 0.96), progress);
	sky_mat->set_sky_top_color(sky_top);
	sky_mat->set_sky_horizon_color(horizon);
	sky_mat->set_ground_horizon_color(horizon);
	sky_mat->set_ground_bottom_color(horizon.darkened(0.4));
	env->set_fog_light_color(horizon);
	env->set_fog_density(Math::lerp(0.025, 0.004, progress));
	sun->set_color(Color(0.9, 0.82, 0.7).lerp(Color(1.0, 0.98, 0.92), progress));
	sun->set_param(Light3D::PARAM_ENERGY, Math::lerp(0.75, 1.25, progress));

	// Gentle decor animation (mist, birds, a wagging tail)
	for (Anim &a : anims) {
		if (a.drift > 0.0) { // birds circle ahead and glide
			Vector3 pos = a.base;
			pos.x += Math::sin(anim_time * 0.3 + a.phase) * 6.0;
			pos.y += Math::sin(anim_time * 2.0 + a.phase) * a.amplitude;
			a.node->set_position(pos);
			a.node->set_rotation(Vector3(0, 0, Math::sin(anim_time * 8.0 + a.phase) * 0.35));
		} else if (a.amplitude > 0.0) { // mist bobbing
			a.node->set_position(a.base + Vector3(0, Math::sin(anim_time * 3.0 + a.phase) * a.amplitude, 0));
		} else { // friendly dog's wagging tail
			a.node->set_rotation(Vector3(0, Math::sin(anim_time * 9.0) * 0.5, 0));
		}
	}
}
