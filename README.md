# Adventures with Buster

A gentle, Endling-inspired companion game built with **Godot 4 + C++
(GDExtension)**, about a half-indie half-dachshund named Buster and the human
he trained. Each chapter is one real memory and one real skill — not always
the skill anyone planned to learn.

**▶ Play in the browser:** https://rorretbolt.github.io/-do-naina-india-platformer/

All art is procedural — every character, tree, and sunset is assembled from
primitive meshes in C++. Works on desktop (keyboard) and phones (on-screen
touch controls).

## Chapter 1 — The Play Phase *(playable now)*

A golden-hour meadow at the farm. Fireflies are out, the farmhouse windows
are warm, and a puppy with ears too big for his head is vibrating with joy.

Throw the ball. Buster will chase it like a rocket, catch it brilliantly,
carry it proudly… somewhere else entirely, drop it, and beam at you. Go fetch
it yourself. Throw it again. Pet him in between. The Bond meter doesn't care
that the ball never comes back — and by the end, neither do you.

> **Skill unlocked: Friendship.** Buster never learned fetch.
> You learned to play his way.

**Controls** — A/D or arrows: move · Space/W: jump · **E / heart button**:
throw the ball, or pet Buster when your hands are empty. On phones the
touch controls appear automatically.

## The road ahead — chapters from a real life

2. **The Whistle** — recall in a crowded ground: one whistle, a hundred people, one dog
3. **Street Smart** — making friends with the street dogs, properly
4. **Farm Days** — monkey-chasing duty while saplings get planted
5. **The Hill** — cycling a fast-paced hill climb without faking it
6. **Clean Sweep** — picking plastic while Buster supervises and entertains
7. **The Cottage** — building a wooden cottage, plank by plank
8. **Treehouse — Kodaikanal** — learning treehouse craft at Anaikadu with Jivan, Antonia, Mouri & Vijeth
9. **Stone — Hampi** — stone masonry with Sam & Dafne among the boulders
10. **Cacao — Sadhu Farm** — Mayoor's cacao, while Buster negotiates with the farm dogs
11. **Coffee — Kerehaklu** — post-processing with Pranoy, the smell of drying cherries
12. **The Himalaya, Alone** — the mountains are vast and Buster is not there
13. **Bangkok** — a friend, a far city, and learning how to actually relax
14. **Two Huskies — Bengaluru** — Skiva and Lyla, and how to be small among the big
15. **The Leopard** — Sunny and Sinku, a night everyone still talks about, and Buster the escape artist
16. **Goa** — beach-dog diplomacy, sunsets, and doing absolutely nothing, beautifully
17. **Paddy Fields — Shivamogga** — wandering open farms with Panther
18. **Scooter Ears** — riding pillion, ears in the wind
19. **Stolen — Hampi** — losing him, and getting him back from a dog stealer
20. **Tatvam Asi** — speciality coffee with Mohsin and Vishal, a long drive
21. **Boa — Mysuru** — one more friend made the slow way
22. **The Hilltop** — hiking up high together, like always
23. **The Crowd** — losing him in the bazaar. Finding him. Always finding him.

## Building (desktop)

Requires: Godot **4.3+**, a C++17 compiler, Python 3 + SCons.

```bash
git clone -b 4.3 --depth 1 https://github.com/godotengine/godot-cpp
scons target=template_debug -j$(nproc)        # builds into project/bin/
godot --path project                          # then open & play
```

> Open the editor only **after** building — the scene uses C++ node types
> from the compiled extension.

## Web build

```bash
# Emscripten 3.1.64 (matches the official Godot 4.3 web templates)
git clone --depth 1 https://github.com/emscripten-core/emsdk && cd emsdk
./emsdk install 3.1.64 && ./emsdk activate 3.1.64 && source emsdk_env.sh && cd ..

scons platform=web target=template_release threads=no -j$(nproc)
godot --headless --path project --import
godot --headless --path project --export-release "Web" ../dist/index.html
```

`dist/` is a static site (the no-threads build runs on GitHub Pages without
cross-origin-isolation headers). Pushing `dist/` to the `gh-pages` branch
deploys it.

## Project structure

```
├── SConstruct              # build script (expects ./godot-cpp checkout)
├── src/
│   ├── register_types.cpp  # GDExtension entry point
│   ├── player.cpp          # you: movement, Bond, messages
│   ├── buster.cpp          # Buster: follow, zoomies, chase, carry, HAPPY
│   ├── ball.cpp            # the red ball: thrown, bounced, abandoned
│   ├── level_builder.cpp   # the golden-hour meadow + chapter logic
│   ├── touch_controls.cpp  # on-screen controls for phones
│   ├── hud.cpp             # Bond bar, messages, chapter-end screen
│   └── prims.h             # box/sphere/cylinder builders for the art style
└── project/                # the Godot project (open this in the editor)
```
