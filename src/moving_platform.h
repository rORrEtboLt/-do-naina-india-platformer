#ifndef INDIA_MOVING_PLATFORM_H
#define INDIA_MOVING_PLATFORM_H

#include <godot_cpp/classes/animatable_body2d.hpp>

namespace godot {

class MovingPlatform : public AnimatableBody2D {
	GDCLASS(MovingPlatform, AnimatableBody2D)

public:
	enum Style {
		AUTO_RICKSHAW,
		PAINTED_LORRY,
	};

private:
	int style = AUTO_RICKSHAW;
	Vector2 move_offset = Vector2(150, 0);
	double period = 3.0;
	double anim_time = 0.0;
	Vector2 base_pos;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;
	void _draw() override;

	void configure(int p_style, const Vector2 &p_move_offset, double p_period);
};

} // namespace godot

#endif // INDIA_MOVING_PLATFORM_H
