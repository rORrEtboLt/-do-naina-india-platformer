#ifndef INDIA_MOVING_PLATFORM_H
#define INDIA_MOVING_PLATFORM_H

#include <godot_cpp/classes/animatable_body3d.hpp>

namespace godot {

class Node3D;

class MovingPlatform : public AnimatableBody3D {
	GDCLASS(MovingPlatform, AnimatableBody3D)

public:
	enum Style {
		AUTO_RICKSHAW,
		PAINTED_LORRY,
	};

private:
	int style = AUTO_RICKSHAW;
	Vector3 move_offset = Vector3(3, 0, 0);
	double period = 3.0;
	double anim_time = 0.0;
	Vector3 base_pos;
	Node3D *visual = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;

	void configure(int p_style, const Vector3 &p_move_offset, double p_period);
};

} // namespace godot

#endif // INDIA_MOVING_PLATFORM_H
