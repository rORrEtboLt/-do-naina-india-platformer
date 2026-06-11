#include "register_types.h"

#include "ball.h"
#include "buster.h"
#include "hud.h"
#include "level_builder.h"
#include "player.h"
#include "touch_controls.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_india_platformer(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	ClassDB::register_class<Player>();
	ClassDB::register_class<Buster>();
	ClassDB::register_class<Ball>();
	ClassDB::register_class<GameHUD>();
	ClassDB::register_class<TouchControls>();
	ClassDB::register_class<LevelBuilder>();
}

void uninitialize_india_platformer(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {
GDExtensionBool GDE_EXPORT india_platformer_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(initialize_india_platformer);
	init_obj.register_terminator(uninitialize_india_platformer);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
}
