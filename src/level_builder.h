#ifndef INDIA_LEVEL_BUILDER_H
#define INDIA_LEVEL_BUILDER_H

#include <godot_cpp/classes/node2d.hpp>

#include <vector>

namespace godot {

class Collectible;
class Hazard;
class Player;

class LevelBuilder : public Node2D {
	GDCLASS(LevelBuilder, Node2D)

	enum DecorType {
		BUILDING,
		POLE,
		FLAGS,
		TREE,
		PEACOCK,
		DEER,
		WATERFALL,
		SHRINE,
		FRIENDLY_DOG,
	};

	struct Block {
		Rect2 rect;
		Color color;
	};
	struct Decor {
		int type;
		Vector2 pos; // anchored at ground level beneath the prop
		double scale;
	};

	std::vector<Block> blocks;
	std::vector<Rect2> drains;
	std::vector<Decor> decors;
	Player *player = nullptr;
	double anim_time = 0.0;

	void add_block(const Rect2 &p_rect, const Color &p_color);
	void add_ground(double p_x0, double p_x1, const Color &p_color);
	void add_drain(double p_x0, double p_x1);
	Hazard *add_hazard(int p_type, const Vector2 &p_pos, const Vector2 &p_size, double p_range = 0.0, double p_speed = 1.0, int p_variant = 0);
	Collectible *add_collectible(int p_type, const Vector2 &p_pos);
	void add_checkpoint(const Vector2 &p_pos, bool p_finish);
	void add_moving_platform(int p_style, const Vector2 &p_pos, const Vector2 &p_move_offset, double p_period);
	void add_decor(int p_type, const Vector2 &p_pos, double p_scale = 1.0);

	void build_level();
	void draw_decor(const Decor &d);

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;
	void _draw() override;
};

} // namespace godot

#endif // INDIA_LEVEL_BUILDER_H
