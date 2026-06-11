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

	// Bond bar
	ColorRect *bond_bg = memnew(ColorRect);
	bond_bg->set_position(Vector2(20, 18));
	bond_bg->set_size(Vector2(260, 26));
	bond_bg->set_color(Color(0, 0, 0, 0.45));
	add_child(bond_bg);

	bond_fill = memnew(ColorRect);
	bond_fill->set_position(Vector2(23, 21));
	bond_fill->set_size(Vector2(0, 20));
	bond_fill->set_color(Color(0.95, 0.45, 0.5));
	add_child(bond_fill);

	bond_label = memnew(Label);
	bond_label->set_position(Vector2(292, 16));
	bond_label->add_theme_font_size_override("font_size", 20);
	bond_label->set_text("Bond 0");
	add_child(bond_label);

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
	hint_label->add_theme_color_override("font_color", Color(1, 1, 1, 0.75));
	hint_label->set_text("A/D or Arrows: move   Space/W: jump   E: throw the ball / pet Buster");
	add_child(hint_label);

	// On-screen controls for touch devices
	add_child(memnew(TouchControls));

	// Chapter-end screen
	end_overlay = memnew(ColorRect);
	end_overlay->set_position(Vector2(0, 0));
	end_overlay->set_size(Vector2(1280, 720));
	end_overlay->set_color(Color(0, 0, 0, 0.0));
	end_overlay->set_visible(false);
	add_child(end_overlay);

	end_label = memnew(Label);
	end_label->set_position(Vector2(0, 200));
	end_label->set_size(Vector2(1280, 320));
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
		hint_label->set_text("Arrows to walk, up to jump, heart to throw the ball or pet Buster");
	}

	double bond = player->get_bond();
	bond_fill->set_size(Vector2(254.0 * bond / 100.0, 20));
	bond_fill->set_color(Color(0.9, 0.55, 0.45).lerp(Color(0.95, 0.3, 0.45), bond / 100.0));
	bond_label->set_text(String("Bond ") + String::num_int64((int64_t)Math::round(bond)));

	message_label->set_text(player->get_active_message());

	if (player->is_finished()) {
		if (!end_shown) {
			end_shown = true;
			end_overlay->set_visible(true);
			end_label->set_visible(true);
			String text = String("Buster never learned fetch.\nYou learned to play his way.\n\n") +
					"Skill unlocked: FRIENDSHIP\n\n" +
					"Balls thrown: " + String::num_int64(player->get_throws()) +
					"      Balls he brought back: 0" +
					"      Pets: " + String::num_int64(player->get_pets()) + "\n\n" +
					"- Chapter 1 of Adventures with Buster -\n" +
					"Next: whistles in a crowd, street-dog friends, monkey chases at the farm...";
			end_label->set_text(text);
		}
		Color ec = end_overlay->get_color();
		ec.a = Math::move_toward((double)ec.a, 0.62, p_delta * 0.35);
		end_overlay->set_color(ec);
	}
}
