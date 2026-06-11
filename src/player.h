#ifndef INDIA_PLAYER_H
#define INDIA_PLAYER_H

#include <godot_cpp/classes/character_body3d.hpp>

namespace godot {

class Node3D;

// 2.5D platforming in a 3D world: the player runs and jumps along the X axis
// (Z is locked to the road's centre lane).
class Player : public CharacterBody3D {
	GDCLASS(Player, CharacterBody3D)

	double hope = 50.0;
	Vector3 respawn_point = Vector3(2.4, 1.5, 0);
	String message;
	double message_timer = 0.0;
	double invuln_timer = 0.0;
	double anim_time = 0.0;
	double facing = 1.0;
	bool finished = false;
	int smog_count = 0;
	double smog_tick = 0.0;
	int plastic_cleaned = 0;
	int dog_comforted = 0;

	Node3D *visual = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;

	void add_hope(double p_amount, const String &p_msg);
	void show_message(const String &p_msg);
	void hazard_hit(double p_damage, const String &p_msg, double p_knock_dir);
	void respawn(const String &p_msg);
	void set_respawn_point(const Vector3 &p_point) { respawn_point = p_point; }
	void enter_smog() { smog_count++; }
	void exit_smog() { smog_count = (smog_count > 0) ? smog_count - 1 : 0; }
	bool in_smog() const { return smog_count > 0; }
	void finish();
	bool is_finished() const { return finished; }

	void set_hope(double p_hope);
	double get_hope() const { return hope; }
	String get_active_message() const { return message_timer > 0.0 ? message : String(); }
	double get_facing() const { return facing; }

	void note_plastic_cleaned() { plastic_cleaned++; }
	void note_dog_comforted() { dog_comforted++; }
	int get_plastic_cleaned() const { return plastic_cleaned; }
	int get_dog_comforted() const { return dog_comforted; }
};

} // namespace godot

#endif // INDIA_PLAYER_H
