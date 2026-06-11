# Do Naina — Two Eyes of India

A 3D platformer built with **Godot 4 + C++ (GDExtension)**. You and your loyal
indie dog walk across India — from a city drowning in its problems to the
mountains that remind you why it is worth fighting for. Classic side-on
platforming (2.5D) through a fully 3D world whose sky, fog and sun clear from
smog-brown to Himalayan blue as you travel. All art is procedural — every
character, vehicle and temple is assembled from primitive meshes in C++.

The game does not look away from the worst, and it does not forget the best.

**▶ Play in the browser:** https://rorretbolt.github.io/-do-naina-india-platformer/
(deployed from `dist/` via GitHub Pages — see *Web build* below)

## The journey

**The hard truths (first half — the grey city)**

| Hazard | Effect |
|---|---|
| Open drains | Gaps in the road; fall in and you respawn, losing Hope |
| Plastic pollution | Litter everywhere — pick it up to *gain* Hope |
| Air pollution / smog | A choking grey zone that slowly drains Hope and slows you |
| Open burning of waste | Fire pits that hurt on touch |
| Tangled / fallen live wires | Sparking hazards on poles and roads |
| Reckless traffic | Speeding autos and lorries you must dodge or hop over |
| Cows on the road | Gentle giants left to wander — go around them with respect |
| Crackers at gatherings | Loud bangs that terrify your dog; he freezes, scared, until you walk back and **press E** to comfort him |
| Gutka stains | Red spit splattered on walls and heritage |

**The beauty (second half — the green ascent)**

- Yoga checkpoints that restore inner peace (and save your progress)
- Fresh mangoes and street fruit (+Hope)
- Wood carvings and temple art (+Hope)
- Peacocks, deer and birds in the open
- A friendly autorickshaw and a colourful painted lorry that carry you across gaps
- A great waterfall, pine trees, and the high Himalaya
- Freedom — the tricolour at the summit

**Hope meter.** You start at 50. The city wears it down; small acts of care
(cleaning plastic, comforting your dog, finding beauty) build it back up. If it
hits zero, the game gently refuses to let you give up.

## Controls

- **A/D** or **Arrow keys** — move
- **Space / W / Up** — jump
- **E** — comfort your scared dog (stand close to him)

## Building (desktop)

Requires: Godot **4.3+**, a C++17 compiler, Python 3 + SCons.

```bash
cd india-platformer
git clone -b 4.3 --depth 1 https://github.com/godotengine/godot-cpp
scons target=template_debug -j$(nproc)        # builds into project/bin/
```

Then open `project/project.godot` in Godot 4.3+ and press **Play** (F5), or run
from CLI:

```bash
godot --path project
```

> Note: open the editor only **after** building — the scene uses C++ node types
> from the compiled extension.

## Web build

The C++ is compiled to WebAssembly with Emscripten and exported with Godot's
web templates (GDExtension on the web needs Godot **4.3+**; this build uses the
*no-threads* variant so it runs on GitHub Pages without cross-origin-isolation
headers).

```bash
# 1. Emscripten (3.1.64 matches the official 4.3 templates)
git clone --depth 1 https://github.com/emscripten-core/emsdk && cd emsdk
./emsdk install 3.1.64 && ./emsdk activate 3.1.64 && source emsdk_env.sh && cd ..

# 2. Compile the extension to wasm
scons platform=web target=template_release threads=no -j$(nproc)

# 3. Export (needs Godot 4.3 editor + web export templates installed)
godot --headless --path project --import
godot --headless --path project --export-release "Web" ../dist/index.html
```

The result in `dist/` is a static site. The included GitHub Actions workflow
(`.github/workflows/deploy-pages.yml`) publishes `dist/` to the `gh-pages`
branch on every push to `main`, which serves it on GitHub Pages.

## Project structure

```
india-platformer/
├── SConstruct              # build script (expects ./godot-cpp checkout)
├── src/                    # all gameplay code, C++
│   ├── register_types.cpp  # GDExtension entry point
│   ├── player.cpp          # movement, Hope meter, respawn, messages
│   ├── dog_companion.cpp   # your indie dog: follows, gets scared, is comforted
│   ├── hazard.cpp          # drains, wires, fire, smog, traffic, crackers, gutka, cow
│   ├── collectible.cpp     # mangoes, plastic (clean-up), wood carvings
│   ├── checkpoint.cpp      # yoga checkpoints + the summit finish
│   ├── moving_platform.cpp # autorickshaw & painted lorry rides
│   ├── touch_controls.cpp  # on-screen controls for phones
│   ├── prims.h             # box/sphere/cylinder builders for the art style
│   ├── hud.cpp             # Hope bar, messages, smog overlay, ending screen
│   └── level_builder.cpp   # builds the 3D world + drives sky/fog/sun progression
└── project/                # the Godot project (open this in the editor)
    ├── project.godot
    ├── main.tscn
    └── bin/india_platformer.gdextension
```

All art is procedural (primitive meshes + materials built in C++) — no assets
needed.
