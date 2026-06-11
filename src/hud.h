#ifndef INDIA_HUD_H
#define INDIA_HUD_H

#include <godot_cpp/classes/canvas_layer.hpp>

namespace godot {

class ColorRect;
class Label;
class Player;

class GameHUD : public CanvasLayer {
	GDCLASS(GameHUD, CanvasLayer)

	Player *player = nullptr;
	Label *hope_label = nullptr;
	ColorRect *hope_fill = nullptr;
	Label *message_label = nullptr;
	ColorRect *smog_overlay = nullptr;
	ColorRect *end_overlay = nullptr;
	Label *end_label = nullptr;
	Label *hint_label = nullptr;
	bool end_shown = false;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _process(double p_delta) override;

	void set_player(Player *p_player) { player = p_player; }
};

} // namespace godot

#endif // INDIA_HUD_H
