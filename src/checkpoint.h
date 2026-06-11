#ifndef INDIA_CHECKPOINT_H
#define INDIA_CHECKPOINT_H

#include <godot_cpp/classes/area3d.hpp>

namespace godot {

class MeshInstance3D;
class Node3D;

class Checkpoint : public Area3D {
	GDCLASS(Checkpoint, Area3D)

	bool finish = false;
	bool activated = false;
	double anim_time = 0.0;
	Node3D *visual = nullptr;
	MeshInstance3D *aura = nullptr;
	Node3D *flag = nullptr;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void configure(bool p_finish) { finish = p_finish; }
	void on_body_entered(Node3D *p_body);
};

} // namespace godot

#endif // INDIA_CHECKPOINT_H
