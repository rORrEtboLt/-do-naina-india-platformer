#ifndef INDIA_TOUCH_CONTROLS_H
#define INDIA_TOUCH_CONTROLS_H

#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/node2d.hpp>

#include <map>

namespace godot {

// On-screen controls for phones/tablets. Appears when a touchscreen is
// detected (or on the first touch) and exposes its state globally so the
// player and dog read it exactly like the keyboard.
class TouchControls : public Node2D {
	GDCLASS(TouchControls, Node2D)

	static bool s_active;
	static bool s_left;
	static bool s_right;
	static bool s_jump;
	static bool s_action;

	std::map<int64_t, Vector2> touches;

	struct Button {
		Vector2 center;
		double radius;
	};
	Button btn_left = { Vector2(110, 620), 58 };
	Button btn_right = { Vector2(260, 620), 58 };
	Button btn_jump = { Vector2(1165, 615), 64 };
	Button btn_action = { Vector2(1020, 640), 50 };

	void update_states();

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _input(const Ref<InputEvent> &p_event) override;
	void _process(double p_delta) override;
	void _draw() override;

	static bool active() { return s_active; }
	static bool left_pressed() { return s_active && s_left; }
	static bool right_pressed() { return s_active && s_right; }
	static bool jump_pressed() { return s_active && s_jump; }
	static bool action_pressed() { return s_active && s_action; }
};

} // namespace godot

#endif // INDIA_TOUCH_CONTROLS_H
