#ifndef INDIA_CHECKPOINT_H
#define INDIA_CHECKPOINT_H

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

class Checkpoint : public Area2D {
	GDCLASS(Checkpoint, Area2D)

	bool finish = false;
	bool activated = false;
	double anim_time = 0.0;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;
	void _draw() override;

	void configure(bool p_finish) { finish = p_finish; }
	void on_body_entered(Node2D *p_body);
};

} // namespace godot

#endif // INDIA_CHECKPOINT_H
