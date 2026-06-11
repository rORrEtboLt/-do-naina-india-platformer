#include "level_builder.h"

#include "ball.h"
#include "buster.h"
#include "hud.h"
#include "player.h"
#include "prims.h"
#include "touch_controls.h"

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/directional_light3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/sky.hpp>
#include <godot_cpp/classes/static_body3d.hpp>
#include <godot_cpp/classes/world_environment.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void LevelBuilder::_bind_methods() {
}

void LevelBuilder::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	build_environment();
	build_meadow();

	player = memnew(Player);
	player->set_position(Vector3(6.0, 0.5, 0));
	add_child(player);

	ball = memnew(Ball);
	add_child(ball);

	buster = memnew(Buster);
	buster->set_player(player);
	buster->set_ball(ball);
	buster->set_position(Vector3(4.6, 0, 0.5));
	add_child(buster);

	camera = memnew(Camera3D);
	camera->set_position(player->get_position() + Vector3(1.2, 2.2, 9.0));
	add_child(camera);
	camera->make_current();

	GameHUD *hud = memnew(GameHUD);
	hud->set_player(player);
	add_child(hud);

	player->show_message("Chapter 1 - The Play Phase. Buster is here! Throw the ball (heart button / E).");
}

void LevelBuilder::build_environment() {
	// Golden hour, forever
	sun = memnew(DirectionalLight3D);
	sun->set_rotation(Vector3(-0.35, 2.6, 0)); // low warm sun from behind the hills
	sun->set_color(Color(1.0, 0.78, 0.5));
	sun->set_param(Light3D::PARAM_ENERGY, 1.25);
	add_child(sun);

	sky_mat.instantiate();
	sky_mat->set_sky_top_color(Color(0.36, 0.42, 0.62));
	sky_mat->set_sky_horizon_color(Color(0.98, 0.62, 0.38));
	sky_mat->set_ground_horizon_color(Color(0.95, 0.6, 0.4));
	sky_mat->set_ground_bottom_color(Color(0.3, 0.25, 0.25));
	Ref<Sky> sky;
	sky.instantiate();
	sky->set_material(sky_mat);

	env.instantiate();
	env->set_background(Environment::BG_SKY);
	env->set_sky(sky);
	env->set_ambient_source(Environment::AMBIENT_SOURCE_SKY);
	env->set_fog_enabled(true);
	env->set_fog_light_color(Color(0.95, 0.68, 0.48));
	env->set_fog_density(0.008);
	env->set_tonemapper(Environment::TONE_MAPPER_FILMIC);

	WorldEnvironment *we = memnew(WorldEnvironment);
	we->set_environment(env);
	add_child(we);
}

void LevelBuilder::add_ground_block(const Vector3 &p_center, const Vector3 &p_size, const Color &p_color) {
	StaticBody3D *sb = memnew(StaticBody3D);
	sb->set_position(p_center);
	CollisionShape3D *cs = memnew(CollisionShape3D);
	Ref<BoxShape3D> shape;
	shape.instantiate();
	shape->set_size(p_size);
	cs->set_shape(shape);
	sb->add_child(cs);
	add_child(sb);
	prims::box(sb, p_size, Vector3(), p_color);
}

void LevelBuilder::build_meadow() {
	// The meadow floor, warm in the evening light
	add_ground_block(Vector3(32.5, -1.0, 0), Vector3(75, 2, 18), Color(0.34, 0.5, 0.26));
	// Two soft mounds to hop over
	add_ground_block(Vector3(24, 0.3, 0), Vector3(5, 0.6, 18), Color(0.37, 0.53, 0.28));
	add_ground_block(Vector3(44, 0.45, 0), Vector3(6, 0.9, 18), Color(0.36, 0.52, 0.27));
	// Invisible-ish hedges keep the game in the meadow
	add_ground_block(Vector3(-0.5, 1.0, 0), Vector3(1.5, 2.4, 18), Color(0.22, 0.38, 0.2));
	add_ground_block(Vector3(66.0, 1.0, 0), Vector3(1.5, 2.4, 18), Color(0.22, 0.38, 0.2));

	decor_hills_and_sky();
	decor_farmhouse(Vector3(9.5, 0, -6.5));
	decor_banyan(Vector3(36, 0, -5.5), 1.6);
	decor_banyan(Vector3(56, 0, -6.5), 1.1);
	decor_banyan(Vector3(18, 0, -7.0), 0.9);
	decor_fence(1.0, 65.0, 4.2);
	decor_pond(Vector3(50, 0, 2.2));
	decor_grass_and_flowers();
	decor_fireflies();
	decor_butterflies();
}

void LevelBuilder::decor_hills_and_sky() {
	// Layered dusk hills
	for (int i = 0; i < 8; i++) {
		double x = i * 11.0 - 4.0;
		prims::sphere(this, 9.0 + (i * 37) % 5, Vector3(x, -4.5, -26.0 - (i % 3) * 6.0), Color(0.25, 0.34, 0.30).lerp(Color(0.45, 0.4, 0.5), (i % 3) / 2.0));
	}
	// The setting sun, huge and warm on the horizon
	prims::sphere(this, 6.0, Vector3(46, 4.0, -55), Color(1.0, 0.62, 0.3), 1.0, true);
	prims::sphere(this, 9.0, Vector3(46, 4.0, -56), Color(1.0, 0.55, 0.3), 0.25, true); // halo
	// Slow clouds catching the light
	for (int i = 0; i < 6; i++) {
		Node3D *cloud = memnew(Node3D);
		Vector3 base(i * 13.0, 11.0 + (i % 3) * 2.0, -34.0 - (i % 2) * 8.0);
		cloud->set_position(base);
		add_child(cloud);
		prims::sphere(cloud, 2.6, Vector3(0, 0, 0), Color(1.0, 0.78, 0.68), 0.85);
		prims::sphere(cloud, 1.9, Vector3(2.4, -0.3, 0), Color(1.0, 0.72, 0.62), 0.85);
		prims::sphere(cloud, 1.6, Vector3(-2.2, -0.4, 0), Color(0.98, 0.7, 0.6), 0.85);
		anims.push_back({ CLOUD, cloud, base, (double)i });
	}
}

void LevelBuilder::decor_farmhouse(const Vector3 &p_pos) {
	Node3D *h = memnew(Node3D);
	h->set_position(p_pos);
	add_child(h);
	Color wood(0.5, 0.34, 0.2);
	prims::box(h, Vector3(4.4, 2.4, 3.2), Vector3(0, 1.2, 0), wood);
	// Sloped roof from two leaning slabs
	MeshInstance3D *r1 = prims::box(h, Vector3(2.8, 0.16, 3.6), Vector3(-1.1, 3.0, 0), Color(0.65, 0.28, 0.18));
	r1->set_rotation(Vector3(0, 0, 0.5));
	MeshInstance3D *r2 = prims::box(h, Vector3(2.8, 0.16, 3.6), Vector3(1.1, 3.0, 0), Color(0.65, 0.28, 0.18));
	r2->set_rotation(Vector3(0, 0, -0.5));
	// Warm windows: the lights are on at home
	prims::box(h, Vector3(0.7, 0.7, 0.06), Vector3(-1.2, 1.3, 1.62), Color(1.0, 0.8, 0.4), 1.0, true);
	prims::box(h, Vector3(0.7, 0.7, 0.06), Vector3(1.2, 1.3, 1.62), Color(1.0, 0.8, 0.4), 1.0, true);
	prims::box(h, Vector3(0.8, 1.4, 0.06), Vector3(0, 0.7, 1.62), Color(0.3, 0.18, 0.1)); // door
	// Chimney
	prims::box(h, Vector3(0.4, 1.0, 0.4), Vector3(1.4, 3.6, -0.6), wood.darkened(0.2));
}

void LevelBuilder::decor_banyan(const Vector3 &p_pos, double p_scale) {
	Node3D *t = memnew(Node3D);
	t->set_position(p_pos);
	add_child(t);
	Color bark(0.38, 0.27, 0.16);
	Color leaf_dark(0.16, 0.32, 0.16);
	Color leaf_warm(0.3, 0.42, 0.18); // catching the sunset
	prims::cyl(t, 0.3 * p_scale, 0.5 * p_scale, 2.6 * p_scale, Vector3(0, 1.3 * p_scale, 0), bark);
	prims::cyl(t, 0.08 * p_scale, 0.12 * p_scale, 1.8 * p_scale, Vector3(1.1 * p_scale, 0.9 * p_scale, 0.3), bark.darkened(0.15)); // hanging roots
	prims::cyl(t, 0.08 * p_scale, 0.12 * p_scale, 1.6 * p_scale, Vector3(-1.0 * p_scale, 0.8 * p_scale, -0.3), bark.darkened(0.15));
	prims::sphere(t, 2.0 * p_scale, Vector3(0, 3.4 * p_scale, 0), leaf_dark);
	prims::sphere(t, 1.4 * p_scale, Vector3(-1.5 * p_scale, 2.9 * p_scale, 0.4), leaf_dark.lightened(0.06));
	prims::sphere(t, 1.4 * p_scale, Vector3(1.5 * p_scale, 3.0 * p_scale, -0.3), leaf_warm);
	prims::sphere(t, 1.0 * p_scale, Vector3(0.6 * p_scale, 4.2 * p_scale, 0.5), leaf_warm.lightened(0.1)); // sunset rim
}

void LevelBuilder::decor_fence(double p_x0, double p_x1, double p_z) {
	Color wood(0.45, 0.32, 0.2);
	for (double x = p_x0; x <= p_x1; x += 3.0) {
		prims::box(this, Vector3(0.12, 0.9, 0.12), Vector3(x, 0.45, p_z), wood);
	}
	int spans = (int)((p_x1 - p_x0) / 3.0);
	for (int i = 0; i < spans; i++) {
		prims::box(this, Vector3(3.0, 0.08, 0.06), Vector3(p_x0 + 1.5 + i * 3.0, 0.65, p_z), wood.lightened(0.1));
		prims::box(this, Vector3(3.0, 0.08, 0.06), Vector3(p_x0 + 1.5 + i * 3.0, 0.3, p_z), wood.lightened(0.05));
	}
}

void LevelBuilder::decor_pond(const Vector3 &p_pos) {
	Node3D *p = memnew(Node3D);
	p->set_position(p_pos);
	add_child(p);
	prims::cyl(p, 2.4, 2.4, 0.1, Vector3(0, 0.05, 0), Color(0.95, 0.62, 0.45), 0.75); // sunset on the water
	prims::cyl(p, 2.0, 2.0, 0.12, Vector3(0, 0.05, 0), Color(0.4, 0.55, 0.7), 0.6);
	prims::sphere(p, 0.18, Vector3(0.8, 0.12, 0.4), Color(0.2, 0.45, 0.25)); // lily pads
	prims::sphere(p, 0.14, Vector3(-0.6, 0.12, -0.5), Color(0.22, 0.48, 0.27));
	prims::sphere(p, 0.08, Vector3(0.82, 0.2, 0.42), Color(0.95, 0.7, 0.8)); // lotus
}

void LevelBuilder::decor_grass_and_flowers() {
	for (int i = 0; i < 130; i++) {
		double x = UtilityFunctions::randf_range(1.5, 64.0);
		double z = UtilityFunctions::randf_range(-3.8, 3.8);
		double hgt = UtilityFunctions::randf_range(0.25, 0.5);
		Node3D *tuft = memnew(Node3D);
		tuft->set_position(Vector3(x, 0, z));
		tuft->set_rotation(Vector3(0, UtilityFunctions::randf_range(0.0, Math_PI), 0));
		add_child(tuft);
		Color g = Color(0.32, 0.5, 0.22).lerp(Color(0.55, 0.6, 0.25), UtilityFunctions::randf());
		prims::box(tuft, Vector3(0.05, hgt, 0.18), Vector3(0, hgt / 2, 0), g);
		prims::box(tuft, Vector3(0.18, hgt * 0.8, 0.05), Vector3(0, hgt * 0.4, 0), g.darkened(0.1));
		anims.push_back({ SWAY, tuft, tuft->get_position(), x * 0.7 });
	}
	for (int i = 0; i < 36; i++) {
		double x = UtilityFunctions::randf_range(2.0, 63.0);
		double z = UtilityFunctions::randf_range(-3.5, 3.8);
		Node3D *f = memnew(Node3D);
		f->set_position(Vector3(x, 0, z));
		add_child(f);
		prims::box(f, Vector3(0.03, 0.3, 0.03), Vector3(0, 0.15, 0), Color(0.3, 0.45, 0.2));
		Color petals[4] = { Color(0.95, 0.6, 0.15), Color(0.9, 0.45, 0.55), Color(0.95, 0.9, 0.85), Color(0.85, 0.75, 0.2) };
		prims::sphere(f, 0.07, Vector3(0, 0.32, 0), petals[i % 4], 1.0, i % 4 == 0);
		anims.push_back({ SWAY, f, f->get_position(), x * 1.3 });
	}
}

void LevelBuilder::decor_fireflies() {
	for (int i = 0; i < 18; i++) {
		Vector3 base(UtilityFunctions::randf_range(3.0, 63.0), UtilityFunctions::randf_range(0.6, 2.2), UtilityFunctions::randf_range(-4.0, 3.0));
		MeshInstance3D *fly = prims::sphere(this, 0.045, base, Color(0.95, 0.9, 0.4), 0.9, true);
		anims.push_back({ FIREFLY, fly, base, (double)i * 0.7 });
	}
}

void LevelBuilder::decor_butterflies() {
	for (int i = 0; i < 5; i++) {
		Node3D *b = memnew(Node3D);
		Vector3 base(UtilityFunctions::randf_range(6.0, 60.0), 1.0, UtilityFunctions::randf_range(-2.0, 2.5));
		b->set_position(base);
		add_child(b);
		Color wing = (i % 2) ? Color(0.9, 0.55, 0.2) : Color(0.75, 0.8, 0.95);
		prims::box(b, Vector3(0.12, 0.02, 0.16), Vector3(-0.07, 0, 0), wing);
		prims::box(b, Vector3(0.12, 0.02, 0.16), Vector3(0.07, 0, 0), wing);
		anims.push_back({ BUTTERFLY, b, base, (double)i * 1.4 });
	}
}

void LevelBuilder::chapter_logic(double p_delta) {
	if (pet_cooldown > 0.0) {
		pet_cooldown -= p_delta;
	}
	bool action = Input::get_singleton()->is_physical_key_pressed(KEY_E) || TouchControls::action_pressed();
	bool just_pressed = action && !action_was_pressed;
	action_was_pressed = action;

	Vector3 ppos = player->get_global_position();

	// Carry the ball in your hand
	if (ball->get_state() == Ball::HELD_BY_PLAYER && player->get_hand()) {
		ball->set_global_position(player->get_hand()->get_global_position());
	}

	// Walk over the resting ball to pick it up
	if (ball->get_state() == Ball::ON_GROUND && !buster->is_busy()) {
		Vector3 bpos = ball->get_global_position();
		if (Vector2(ppos.x - bpos.x, ppos.z - bpos.z).length() < 0.9 && bpos.y < 1.0) {
			ball->hold_by_player();
			if (player->get_throws() > 0) {
				retrieves++;
				switch (retrieves) {
					case 1:
						player->add_bond(10, "He took it... and dropped it over there. You fetched it. (+10 bond)");
						break;
					case 2:
						player->add_bond(10, "Again! He watches you carry it back, delighted. (+10 bond)");
						break;
					case 3:
						player->add_bond(10, "Fetch is not happening, is it? (+10 bond)");
						break;
					case 4:
						player->add_bond(10, "You realise: HE is training YOU. And you don't mind. (+10 bond)");
						break;
					default:
						player->add_bond(10, "Buster never learned fetch. You learned to play his way. (+10 bond)");
						break;
				}
			}
		}
	}

	if (just_pressed && !player->is_finished()) {
		if (ball->get_state() == Ball::HELD_BY_PLAYER) {
			// Throw!
			ball->throw_ball(ppos + Vector3(0.4 * player->get_facing(), 1.2, 0), player->get_facing());
			player->note_throw();
			buster->start_chase();
			if (player->get_throws() == 1) {
				player->show_message("Buster bolts after it like a rocket!");
			}
		} else if (!buster->is_busy() && pet_cooldown <= 0.0) {
			// Pet him
			Vector3 dpos = buster->get_global_position();
			if (Vector2(ppos.x - dpos.x, ppos.z - dpos.z).length() < 1.4) {
				pet_cooldown = 2.0;
				buster->show_heart();
				player->note_pet();
				player->add_bond(3, "Buster melts into the scratches. Tail thunder. (+3 bond)");
			}
		}
	}

	if (player->get_bond() >= 100.0 && !player->is_finished()) {
		player->finish();
	}
}

void LevelBuilder::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint() || player == nullptr) {
		return;
	}
	anim_time += p_delta;

	chapter_logic(p_delta);

	// Soft chase camera
	Vector3 ppos = player->get_global_position();
	Vector3 cam_target = ppos + Vector3(1.2, 2.2, 9.0);
	double k = 1.0 - Math::exp(-4.5 * p_delta);
	camera->set_global_position(camera->get_global_position().lerp(cam_target, k));
	camera->look_at(ppos + Vector3(1.2, 1.0, 0));

	// The meadow breathes
	for (Anim &a : anims) {
		switch (a.kind) {
			case SWAY:
				a.node->set_rotation(Vector3(0, a.node->get_rotation().y, Math::sin(anim_time * 1.6 + a.phase) * 0.1));
				break;
			case FIREFLY: {
				Vector3 pos = a.base;
				pos.x += Math::sin(anim_time * 0.7 + a.phase) * 0.8;
				pos.y += Math::sin(anim_time * 1.3 + a.phase * 2.0) * 0.4;
				pos.z += Math::cos(anim_time * 0.9 + a.phase) * 0.5;
				a.node->set_position(pos);
				a.node->set_scale(Vector3(1, 1, 1) * (0.6 + 0.4 * Math::sin(anim_time * 2.5 + a.phase * 3.0)));
				break;
			}
			case BUTTERFLY: {
				Vector3 pos = a.base;
				pos.x += Math::sin(anim_time * 0.5 + a.phase) * 3.0;
				pos.y += 0.4 + Math::sin(anim_time * 1.8 + a.phase) * 0.3;
				pos.z += Math::cos(anim_time * 0.4 + a.phase) * 1.2;
				a.node->set_position(pos);
				a.node->set_rotation(Vector3(0, anim_time * 0.4 + a.phase, Math::sin(anim_time * 12.0 + a.phase) * 0.6));
				break;
			}
			case CLOUD: {
				Vector3 pos = a.base;
				pos.x = Math::fposmod(a.base.x + anim_time * 0.25, 80.0) - 6.0;
				a.node->set_position(pos);
				break;
			}
			default:
				break;
		}
	}
}
