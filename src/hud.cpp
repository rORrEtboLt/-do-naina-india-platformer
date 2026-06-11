#include "hud.h"

#include "player.h"
#include "touch_controls.h"

#include <godot_cpp/classes/color_rect.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void GameHUD::_bind_methods() {
}

void GameHUD::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	set_layer(10);

	// Smog vignette behind the widgets
	smog_overlay = memnew(ColorRect);
	smog_overlay->set_position(Vector2(0, 0));
	smog_overlay->set_size(Vector2(1280, 720));
	smog_overlay->set_color(Color(0.45, 0.42, 0.36, 0.0));
	smog_overlay->set_mouse_filter(Control::MOUSE_FILTER_IGNORE);
	add_child(smog_overlay);

	// Hope bar
	ColorRect *hope_bg = memnew(ColorRect);
	hope_bg->set_position(Vector2(20, 18));
	hope_bg->set_size(Vector2(260, 26));
	hope_bg->set_color(Color(0, 0, 0, 0.45));
	add_child(hope_bg);

	hope_fill = memnew(ColorRect);
	hope_fill->set_position(Vector2(23, 21));
	hope_fill->set_size(Vector2(127, 20));
	hope_fill->set_color(Color(0.9, 0.7, 0.2));
	add_child(hope_fill);

	hope_label = memnew(Label);
	hope_label->set_position(Vector2(292, 16));
	hope_label->add_theme_font_size_override("font_size", 20);
	hope_label->set_text("Hope 50");
	add_child(hope_label);

	// Event messages
	message_label = memnew(Label);
	message_label->set_position(Vector2(0, 70));
	message_label->set_size(Vector2(1280, 40));
	message_label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
	message_label->add_theme_font_size_override("font_size", 22);
	message_label->add_theme_color_override("font_color", Color(1, 1, 0.9));
	message_label->add_theme_color_override("font_outline_color", Color(0, 0, 0, 0.8));
	message_label->add_theme_constant_override("outline_size", 6);
	add_child(message_label);

	// Controls hint
	hint_label = memnew(Label);
	hint_label->set_position(Vector2(20, 682));
	hint_label->add_theme_font_size_override("font_size", 16);
	hint_label->add_theme_color_override("font_color", Color(1, 1, 1, 0.7));
	hint_label->set_text("A/D or Arrows: move   Space/W: jump   E: comfort your dog");
	add_child(hint_label);

	// On-screen controls for touch devices
	add_child(memnew(TouchControls));

	// Ending screen (hidden until the summit)
	end_overlay = memnew(ColorRect);
	end_overlay->set_position(Vector2(0, 0));
	end_overlay->set_size(Vector2(1280, 720));
	end_overlay->set_color(Color(0, 0, 0, 0.0));
	end_overlay->set_visible(false);
	add_child(end_overlay);

	end_label = memnew(Label);
	end_label->set_position(Vector2(0, 230));
	end_label->set_size(Vector2(1280, 260));
	end_label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
	end_label->add_theme_font_size_override("font_size", 26);
	end_label->add_theme_color_override("font_color", Color(1, 0.95, 0.85));
	end_label->set_visible(false);
	add_child(end_label);
}

void GameHUD::_process(double p_delta) {
	if (Engine::get_singleton()->is_editor_hint() || player == nullptr) {
		return;
	}

	if (TouchControls::active()) {
		hint_label->set_text("Hold the arrows to walk, the up button to jump, the heart to comfort your dog");
	}

	double hope = player->get_hope();
	hope_fill->set_size(Vector2(254.0 * hope / 100.0, 20));
	hope_fill->set_color(Color(0.85, 0.25, 0.2).lerp(Color(0.3, 0.75, 0.3), hope / 100.0));
	hope_label->set_text(String("Hope ") + String::num_int64((int64_t)Math::round(hope)));

	message_label->set_text(player->get_active_message());

	double target = player->in_smog() ? 0.22 : 0.0;
	Color sc = smog_overlay->get_color();
	sc.a = Math::move_toward((double)sc.a, target, p_delta * 0.5);
	smog_overlay->set_color(sc);

	if (player->is_finished()) {
		if (!end_shown) {
			end_shown = true;
			end_overlay->set_visible(true);
			end_label->set_visible(true);
			String text = String("You reached the high mountains - clean air, cold water, open sky.\n\n") +
					"India is both of the roads you walked today:\n" +
					"the wounds we must heal, and the wonder we must protect.\n\n" +
					"Final hope: " + String::num_int64((int64_t)Math::round(hope)) +
					"      Plastic cleaned: " + String::num_int64(player->get_plastic_cleaned()) +
					"      Dog comforted: " + String::num_int64(player->get_dog_comforted()) + " times\n\n" +
					"Be the change. Jai Hind!";
			end_label->set_text(text);
		}
		Color ec = end_overlay->get_color();
		ec.a = Math::move_toward((double)ec.a, 0.65, p_delta * 0.4);
		end_overlay->set_color(ec);
	}
}
