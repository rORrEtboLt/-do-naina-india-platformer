#ifndef BUSTER_PLAYER_H
#define BUSTER_PLAYER_H

#include <godot_cpp/classes/character_body3d.hpp>

namespace godot {

class Node3D;

// You. Side-on movement through a 3D world (Z locked to the play lane).
class Player : public CharacterBody3D {
	GDCLASS(Player, CharacterBody3D)

	double bond = 0.0;
	String message;
	double message_timer = 0.0;
	double anim_time = 0.0;
	double facing = 1.0;
	bool finished = false;
	int throws = 0;
	int pets = 0;

	Node3D *visual = nullptr;
	Node3D *hand = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;

	void add_bond(double p_amount, const String &p_msg);
	void show_message(const String &p_msg);
	void finish();
	bool is_finished() const { return finished; }

	void set_bond(double p_bond);
	double get_bond() const { return bond; }
	String get_active_message() const { return message_timer > 0.0 ? message : String(); }
	double get_facing() const { return facing; }
	Node3D *get_hand() const { return hand; }

	void note_throw() { throws++; }
	void note_pet() { pets++; }
	int get_throws() const { return throws; }
	int get_pets() const { return pets; }
};

} // namespace godot

#endif // BUSTER_PLAYER_H
