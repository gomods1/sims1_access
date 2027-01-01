# Roadmap

Note (2026-09-29): the keys changed to the one model of `NAVIGATION.md` (the lot's things are the
groups "objetos por tipo" / "objetos por habitación", placing uses Tab for spots, PageUp/PageDown for
rooms, comma/period to turn; the build cursor Tab for rooms, PageUp/PageDown for floors, comma/period
for ready-made sizes). Since 2026-10-29 the lot's things are on PageDown/PageUp again in every
mode (Shift+ the kinds, Ctrl+ the rooms), placing's spots too (Ctrl+ rooms, Shift+ turns), and the
build cursor's rooms also on Ctrl+PageDown/PageUp. Entries below describe the keys of their day.


What the mod must eventually cover so a blind player can play the whole game by keyboard. The
mouse is useless for blind players: every item below has to work without it. Status of individual
screens and dialogs lives in `SCREENS.md`; this file is the list of flows still to build and test.

## Everywhere

- Keyboard navigation of every screen, panel, dialog and popup (see `SCREENS.md` for what is not
  started yet), with each control read correctly in every language the game ships.
- Objects work: every object type's interaction menu opens by keyboard, its choices are queued and
  performed, and the result is announced (what the Sim is doing, needs changing, messages).
- Game state by ear: pause and speed changes, clock, day, money, the selected Sim's current action,
  need warnings, live popups and the event log.

## Base game

- Neighborhood: choose, buy, move into and evict houses (done: choose, buy, move in). Each house
  describes itself as build mode's overview would, from its saved file (done: rooms, what is
  missing, rooms with no way in; Ctrl+Up on the house or Ctrl+Shift+L).
- Create a family and create Sims (`cWinDesignFamily`, `cWinDesignCharacter`): names by typing,
  gender, age, skin, personality points, zodiac, biography (done). Heads and bodies are spoken
  with **descriptions of what each one looks like** (done for every head and body the game ships:
  adult and child, male and female, all builds): the game has no text for them, so the mod keeps
  its own (`nav/appearance.cpp`), written from rendered previews as feature words ("pelo rubio,
  media melena"; "camisa, vaqueros, azul") in `tools/appearance/*.txt`, keyed by mesh name without
  the skin tone; `tools/appearance_table.py` generates the table. Custom content (meshes not in the
  table) still says the list position, body shape and the mesh's word.
- Live mode: browse objects by category (done), rooms, walk to a spot, what each Sim is doing,
  relationships, mood, job, skills, personality, interests, inventory, phone, calls and visitors.
- Options, saving, quitting, the help system (done). Out of scope: photo/camera mode and the
  family album (visual only; the players are blind).

## Camera (done)

The game's sounds come from what the camera shows, so the camera is part of what a blind player
hears. Done (`nav/camera.cpp`): the camera follows the selected Sim through the game's own follow
mode; while PageUp/PageDown browse (objects, Sims, rooms, placement spots) it points at the browsed
thing and following pauses; leaving the browser (arrows, Tab, Home/End) resumes following. Ctrl+Shift+F
turns following off and on. Ctrl+1..9 select a family member by position. Open: what a player
hears while browsing far from the Sim is the object's surroundings, not the Sim; the narrator
below is what will keep them informed of the Sim meanwhile (its actions, needs, rooms, spoken as
they change, wherever the camera is).

## The tutorial (done)

House 7 ("Para aprender a jugar") runs the game's tutorial: a SimAntics object (`Tutorial.iff`,
text in its STR# 301) that shows each step in a non-modal panel with an arrow on the control to
use and waits for UI events (zoom, scroll, rotate, the live button, a portrait click, "Ir a este
punto", an interaction, the shower, a need bar, buy mode, a chair bought, placed and rotated, back
to live, personality, the second Sim, Space, socials, relationships, the newspaper job, the job
panel, options). `nav/tutorial.cpp` speaks each step (known by its index in STR# 301, so in any
language), the arrow's target and a keyboard hint;
`tools/tutorial_drive.py` replays the whole tutorial by keyboard to check it still passes. Options
> Opciones de juego > Reiniciar tutorial restarts it. Known: the "press Live" step only
completes by a mode change back to live when live mode is already on (the hint says so).

## Languages (done; checks open)

The mod speaks the game's language: all 17 translations of its strings (`mod/core/lang/`, English
in `util/strings_table.h`), the game's text decoded with each language's code page, tutorial
steps matched by index. Still to check in the real game (launch with `-l<Language>`, CLAUDE.md
"Languages"): each translation read aloud by a native speaker's synthesizer; the game's own money
format in each language (the mod's separators follow each language's custom); Thai text without
the `_` word marks; typing echo in Japanese, Chinese and Korean fields (lead bytes wait for the
second byte; untested, and whether the game's text fields take IME input at all is unknown).

## Live mode: following the Sim by ear (mostly done)

A sighted player watches the selected Sim walk, act, and show thought balloons. A blind player
hears none of that today unless they ask (the Sims category of the object browser, the action
queue group). The mod should announce what changes, briefly, as it happens, and put each line in
the eventos buffer.

What to announce (the selected Sim; the others only when it needs the player):

- **Rooms** (done, `nav/sim_watch.cpp`, not heard live yet: the test lot had one room): "Cris,
  ahora en cocina" once the Sim has been in a room 1.2 s and stopped walking (or 4 s anyway), so
  hallways and doorways say nothing.
- **Actions** (done, verified live 2026-09-23): the running interaction ("Cris: Sentarte"; "Cris,
  por su cuenta: Tomar un tentempié" for free will, told apart by the queue record's priority:
  50 chosen by the player, 2 free will, `STRUCTS.md` "Action queue"); the end is spoken only for
  what the player chose ("Cris terminó: Sentarte"), free will's ends go to the buffer. Open:
  whether an action shows while the Sim still walks to the object; a cancelled action reads as
  finished.
- **Needs and mood** (done, verified live): every family member's needs are read from the Sim
  state record (`STRUCTS.md` "Sims' data"), without the panel. Low (below -30, cleared above -20)
  is spoken for the selected Sim, urgent (below -70, cleared above -60) for everyone; the mood
  meter turning red for the selected Sim; the rest and recoveries go to the buffer.
- **What the game only shows**:
  - Balloons (done, `nav/narrator.cpp`; CLAUDE.md "The narrator"): thoughts, shouts,
    conversation topics, the `+`/`-` after a social, headlines over objects (flies), and route
    failures ("Bella no puede pasar: Silla ... bloquea el camino") come from the balloon
    primitive, hooked. Open: dreams are recognised only by repetition (a tree that keeps
    showing balloons is spoken once); knowing the tree's name ("Dream Topic") would let them be
    left out entirely, but no path from a frame to its tree's name was found yet. A topic crossed out
    in conversation is said as "no le interesa" (verified 2026-09-23 on two Sims: every crossed
    topic had the speaker's interest at 6 or less, every plain one 7 or more).
  - Refusals (done, verified 2026-09-23): an action the player queued that leaves the queue
    without running is said: "Cris se niega, está de mal humor: Llamar taxi.../Ir de
    Vacaciones" (the Sim stomps, "¡Pisar fuerte!"; the mood is named when it is red), "X no lo va
    a hacer: ..." otherwise; the player's own cancel (Enter on the queue) is not reported.
  - Relationship changes as numbers (done, verified): the selected Sim's daily relationship with
    each Sim on the lot, "Marisa, con Cris: +8, ahora 28"; the game's own drift of a point or two with no
    social behind it (no + / - balloon in the last 4 s) only goes to the events buffer.
  - Money (done): every payment or income outside buy mode, "-$40, quedan $8.415" (the game
    only plays a sound).
  - Empty interaction menus explained (done): "sin interacciones. solo para niños: Jugar,
    Participar" from the object's tree table flags; "ahora no disponible: ..." when the game's
    own test refused (it gives no reason); "con este objeto no se puede hacer nada".
  - Skill gains: the game announces each point itself ("Mortimer received 1 Creativity Skill
    Point", read as a dialog); the progress bars in between are in the object browser's line.
  - Arrivals and departures (done for Sims): anyone placed on the lot from outside the family,
    "X ha llegado" / "X se ha ido". Walk-by townies and strays make it chatty at ultra speed; a
    verbosity setting (below) should be able to leave them out. Open: the carpool and the school
    bus are not Sims on the lot (their dialogs are read).
  - Thefts (done, not seen live yet): furniture removed by someone outside the family ("Some
    Sneaky Sim se ha llevado ..., valor $...") through the Remove Object Instance primitive.
    Ghosts are announced as ghosts; the burglar's arrival starts with "¡Ladrón!". "El Bandito"
    is the Unleashed raccoon, not the burglar. To
    test, a thief night can be forced by setting the NPC Controller's attribute 4 to the day of
    month early in the day (`STRUCTS.md` "SimAntics and balloons"); set at 2 AM or 7 AM it did not
    bring one in two tries (the controller also keeps attribute 6, meaning unknown).
  - Sounds: the player hears them (phone, doorbell, alarms, a crying baby) and they are **not**
    narrated. Only what a sound does not tell is said: which car is honking (carpool, school
    bus, police; every car honks alike). Every sound event goes through `0x527250` (hooked,
    `game/sounds.cpp`), with its FWAV name and the object playing it; not verified live yet.
- **The other family members**: only urgent needs, passing out, and events that need the player
  ("Marisa se ha quedado dormida en el suelo"), not every action (free will would flood the
  speech). What each one is doing is already available from the object browser.

Rules:

- Announcements never interrupt the player's own navigation (`speech::Say` without interrupt).
  Several changes in one poll become one line. Lines of the same kind are rate-limited, since
  ultra speed changes everything quickly.
- Switching the selected Sim, leaving the lot, or changing mode resets the baselines, so no stale
  change is announced.
- Verbosity (done): Ctrl+N cycles everything / warnings only / off (`SimsAccess.ini`); Ctrl+E
  says the selected Sim's room, actions, low needs and mood.
- One module (`nav/narrator.cpp` with `nav/sim_watch.cpp`, ticked from the navigator) that
  polls and compares snapshots; hooks only for what cannot be polled (balloons, route failures,
  sounds).

## Buy mode

How it works (done, `nav/buy_mode.cpp`, `nav/placement.cpp`, `game/buy.cpp`, `game/lotgrid.cpp`):

- **The catalog** is the game's own (categories, subcategories, product buttons, walked with the
  arrows; moving past a page's end turns the page); each product reads what its hover popup
  shows: name, price (and "no te alcanza"), ratings, the description. The details buffer
  (Ctrl+Up/Down) has every rating, the rooms it is meant for and the description by sentences.
- **Placing** (Enter on a product): the mod lifts the held object and, for every room of the floor
  and the yard around the house, asks the engine's own placement check which tiles and directions
  it fits in (walls, floor, other objects, money), and which places on tables and counters take
  it (container slots). Then it keeps only the spots where the object is **usable**: a Sim can
  reach one of the tiles its routing slots (SLOT resource) say it is used from, on the object's
  side of any wall; no door or stair landing is blocked; every object already there stays usable;
  no floor is cut off. Nothing is known per object: footprints, use tiles, walls and flags all
  come from the engine (`STRUCTS.md` "Buy mode").
- **Order and words**: rooms the object is meant for first (OBJD room flags; when moving, the room
  it came from), then by distance. In a room the best spots come first: objects used only from
  the front get their back to a wall, seats face a table, objects go next to related ones.
  "cocina, piso 1, 19 sitios. 1 de 19: contra la pared oeste, mirando al este, junto a Cubo de
  basura, a 8 casillas al noreste"; "sobre Encimera alicatada".
- **Keys while placing**: PageDown/PageUp spots, Ctrl+ rooms, Shift+ other directions on the same
  tile, Enter buys (or puts down), Escape cancels (a moved object goes back), Delete sells a
  moved object, R repeats; the details buffer (Ctrl+Up/Down) has the spot's parts and tile and
  how many spots were refused and why (the engine's reason).
- **Moving and selling**: in buy mode, Enter on an object of the lot browser (PageUp/PageDown)
  picks it up ("moviendo Nevera Llamark, se vende por $600") and the same spot list follows.

Still to do:

- The catalog by room (done, verified 2026-09-23; the game has one of its own, F2 or its button pressed
  again, said since 2027-01-01): Ctrl+R cycles a mod-side filter (kitchen, bathroom, bedroom, living
  room, dining room, study, outside, all) by the products' OBJD room flags; moving through a list
  skips other products and turns pages until one fits ("no hay más productos para ... en esa
  dirección" at the end).
- A tile-by-tile cursor (done, verified 2026-09-23): while placing, the arrows move the held
  object one tile (Shift: five), each step saying the tile, whether the engine lets it stand
  there (its reason when not), the room, the walls around the tile and its direction;
  Shift+PageUp/PageDown turn it, Enter puts it there, PageDown goes back to the spot list. The
  mod's usability checks (reach, doors) are not run for these.
- Upper floors (spots are searched on the floor buy mode shows; the level buttons and stairs
  reachability are untested) and multi-tile objects on surfaces. (Wall hangings work: "contra
  la pared norte, mirando al sur"; having no floor footprint they block nothing.)
- Hear a room's layout on demand (done, Ctrl+L, `nav/room_layout.cpp`): the build cursor's room or
  the selected Sim's: size and bounds, doors and windows by wall and where they lead, what stands
  along each wall and in the middle (details buffer).

## Build mode

Done for walls (`nav/build_mode.cpp`, `game/build.cpp`, verified 2026-09-23): the build panel's
tools and styles read like products; Enter on a wall style starts a corner cursor that says the
corner, the walls meeting there, what stands there, the free space each way and the room (R);
Space marks a start, and from then on the plan and its price are spoken ("desde el inicio: 3 al
este. Intro construye una pared de 3, $225"); Enter builds a wall, Shift+Enter a room,
Ctrl+Enter/Delete removes; PageDown/PageUp choose ready-made rooms (3x3 .. 10x8, said with area
and price), Insert builds one. Before building, the walls are checked from the lot's entrance:
objects Sims could no longer reach, Sims shut in, doors closed, tiles cut off; any of these asks
for a second Enter. A new room without a door is said, not asked about. Still to do below.

- Doors and windows (done for doors, verified: they use buy mode's spot list; a spot says the
  wall, the two rooms it joins and whether it is the room's first door, rooms without a door come
  first; windows use the same words, verified 2026-09-23: "en la pared norte de sala de estar, da a
  exterior", and the room stops counting as dark). Floors (done, verified: the same cursor
  on tiles; Enter a rectangle, Shift+Enter the whole room, Ctrl removes; size and price spoken).
  Wallpaper (done, verified: whole rooms only, Enter papers the room under the cursor, Ctrl+Enter
  strips it; a single wall's side cannot be chosen by ear). Pools (done, verified: the tile cursor
  digs a rectangle, checked like walls for blocked objects, doors, Sims shut in and tiles cut off;
  Ctrl+Enter fills in; ladders, diving boards and slides from the spot list; ponds untested).
  Terrain (done, verified: the level tool flattens the rectangle from the start to the cursor,
  raise/lower press once at the cursor; every tile cursor says "inclinado" on sloped tiles and
  the terrain cursor the height, from the terrain map, world + 0x14; Grass paints the tile, 2026-11-02). Roofs have no
  cursor: the game builds them over the walls; the panel's pitch and texture buttons read by name
  and colour, and a hint says so (a tester looked for a map to place one, 2026-11-02). Stairs (verified 2026-09-23): the spot list says
  which way they climb, the bottom tile and the upper floor tile they reach; they need a floor on
  the story above first (without one every tile is refused). Upper floors (verified): the cursor
  starts with its floor ("piso 2"; choosing a tool puts the view back on floor 1),
  Shift+PageUp/PageDown change floor through the game's floor buttons, every tile upstairs says
  what is below ("encima de cocina", "debajo no hay nada construido"), Ctrl+PageDown/PageUp jump
  to the rooms (upstairs: the rooms below); walls across a staircase warn "cierra la escalera".
  Fireplaces and plants are objects of the spot list (not checked).
  (the same cursor, rectangles of tiles), wallpaper (by room and wall), stairs, terrain, water,
  pools, roofs, second floors; fences that are objects (some expansion fences use the buy tool);
  diagonal walls are drawn but not checked. Earlier plan:
  Walls, doors, windows, floors, wallpaper, stairs, terrain, water, pools, fences, roofs, second
  floors (`cWinArch`, `cWinRoofPanel`, tools such as `cNewWallTool`, `cNewFloorTool`,
  `cPoolTool`): a keyboard cursor on the lot grid, drawing by start and end points, costs and
  errors spoken.
- Hear the lot layout (done): entering build mode speaks the house (`nav/house_overview.cpp`,
  also Ctrl+Shift+L): floors and rooms with sizes, the yard, the game's house ratings, what a
  household needs and is missing (toilet, shower or bath, beds for everyone, fridge, stove,
  phone, smoke alarm, by internal names), rooms with no way in, objects nobody can reach, dark
  rooms, rooms the Sims dislike (negative impact) or clearly like (impact 50 or more: a furnished
  house read 96 and 123 for its kitchen and living room, 1 to 40 for plainer rooms). Per room: Ctrl+L.
- **Sound cues for the cursors (done 2026-11-01, `nav/cues.cpp`; heard live in the map, the
  build cursor's and placing's not yet):** every step of the build cursor, placing's tile cursor
  and the live map plays the floor (grass/ground, wood, tile, carpet, paving, water, no floor
  upstairs: the game's own footstep material, `STRUCTS.md` "The lot grid"), then each side's
  wall, fence or railing, door or window (west panned left, east right, north higher, south
  lower), then stairs, a Sim or an object on the tile, a slope; a room change, the lot's edge, an
  unbuildable corner and placing's fits / does not fit have their own. All foley (knocks, thuds,
  latches, scuffs): the user turned down the first, tonal set ("clings and dings... nope").
  Made with genny (`mod/sounds/batch.json`), played by SpeechHost through XAudio2 (`play` on the
  pipe); Ctrl+Shift+S off/on, `[mod] cues`, `cue_volume`. Open: whether the stereo sides read
  well, the volume against NVDA, ponds (the "Water" map) untested.
- **Map mode in live mode (done 2026-11-01, `nav/map_mode.cpp`, verified on the Lápida
  mansion):** Ctrl+M starts a tile cursor at the selected Sim; each step says what stands there
  and which way it faces, the room and the floor when they change, walls, fences, railings,
  doors and windows by side, stairs, a slope. Home back to the Sim, Ctrl+Shift+PageUp/Down the
  floors, the Page keys browse the lot's things and the map follows, Enter opens the menu of
  what stands there (verified: the aquarium's "Alimentar peces"), Ctrl+Enter walks there (not
  tried yet), R in full, Ctrl+L that room's layout, Escape or Ctrl+M leaves. Menus and dialogs do
  not end it. Open: the camera does not follow the map cursor.
- Door reports (a tester, 2026-11-02). Not reproduced: "my Sim can't use the door". A curtain door
  placed from the spot list let the Sim walk in and out on a sloped lot; the arrow-placed one was
  not walked. Asked for: which door, placed how, on which lot. Added so the next report says more:
  the check after placing (`CheckDoor`) and the wall named on the arrow cursor. Fixed: doors and
  windows could not be listed, moved or removed (type 8 objects were left out of the list).
- Phone (the same tester): no object or text the game shows offers quitting a job (every TTAs and
  readable STR#/CTSS of the archives and loose IFFs, 2026-11-02; unreadable: player houses and
  Sims, editor-only label tables). A Sim loses a job by missing work; the newspaper and computer
  offer others (replacing the job by taking another is not verified). "Throw Party" is on the phone:
  its test (`PhoneGlobals.iff` 8264) wants a residential lot, the hour above 6, the phone free and a
  loop over neighbors that needs enough of them to pass; semi-global 8239 inside it is not decoded.
- Build mode "can't build here" while the game allowed it (a tester, 2026-11-01): the mod's check
  (tile flag 0x20 at the corner) matches the wall tool's own (`0x58a660`) except under the
  move_objects cheat; waiting for the tool, floor and place it happened at.

## Object descriptions (next sub-project)

A tester (2026-11-09) asked for visual descriptions of every buy and build mode item (about 750
in buy mode), traced from each object's sprites, as other mods have done for thousands of items.
Plan (agreed with the user to do separately): extract and render each catalog object's sprites
(SPR2 / DGRP chunks in the object IFFs inside the FAR archives; `tools/simsfmt.py` reads both
containers), describe each one from the rendering with a fixed vocabulary of feature words
(colors, materials, style, shape) as the head and body descriptions do (`nav/appearance.cpp`), so
the 16 translations only need the vocabulary; key the table by object GUID; speak it after the
product's name and keep it in the details buffer.

Also from that tester: Vacation, Superstar and Makin' Magic's own trips and screens (see below).

## Tester feedback 2026-11-06: open checks

Done in code; still to see live:
- Interrupted actions ("X stopped A for B"): told by the player's action going back to the queue or
  by a priority above 50 on what pushes in; the gnome case the tester met was not reproduced, and
  the priorities of reactions (fire, ghosts, a burglar) are only logged.
- Conversations of visitors with the family (Ctrl+Shift+N): a visitor counts as talking with the
  family by the balloon's stack object or either Sim's running action naming the other; not
  heard live yet. Relationship numbers of other pairs: heard ("Elvira, con Casandra: -2").
- The travel maps' filters now hide the lots they do not mark; whether pressing a filter again
  clears it (so the list comes back) is not verified.
- Control+Shift+V moves the real mouse pointer onto the focused thing (the game's window in
  front, live mode only); not tried on this PC, where the user works with the mouse.
- The job panel's skills read the person data now (the game's own bars); the Lápidas had no
  points, so a skilled Sim is still to be heard.
- Placing's arrows crossed from a living room into the yard at a tile with no wall bit (Lápida
  house, tile 30,26 to 31,26); the engine refused the spot ("can't go through a wall"), so the
  wall is there in some form the wall mask does not show.

## Expansions (each flow end to end)

- **Livin' Large**: its new objects and events (genie lamp, chemistry set, servo, visitors such as
  the tragic clown and the vampire state).
- **House Party**: throwing parties (party meter, guests arriving, costume trunk, buffet, DJ booth,
  campfire, dancing, celebrity visitors). Verified 2026-09-23: the phone's "Invitar a fiesta"
  brings the guests (each announced as arriving; the mime's entrance dialog is read); no party
  meter showed on screen (`cWinSweepMeter` stayed hidden), so there is nothing more to read yet.
  Costume trunk, buffet, DJ booth and celebrity visitors not tried.
- **Hot Date**: travelling downtown, dates, downtown lots and shopping, gifts, the relationship
  changes they bring. Gifts verified 2026-09-23: at the Centro comercial Landgraab a display's
  "Comprar..." lists its gifts with prices ("Rosa amarilla $50"); the gift waits in the
  inventory; after a greeting, a Sim's "Regalar..." lists the inventory's gifts, and the
  relationship change is said ("Homero, con Pierre Urbino: -1, ahora 0").
- **Vacation**: travelling to Vacation Island, lodging, activities, souvenirs, coming home.
- **Unleashed**: pets (adopting done, verified 2026-09-23: phone > Llamar taxi > Explorar la
  Ciudad Vieja, the trolley's dialogs, the Old Town map, a pet shop's pen > Adoptar, the breed
  picker, the name; the pet skills subpanel reads its points; a Sim's menu on the new pet only
  offered "Jugar con... > Acariciar": training (the Old Town pet trainer) not tried), community lots (room
  rooms: toilets by name, "tienda" for rooms with a cash register or display cases).
- **Superstar**: Studio Town, fame and the career, performing. (Trip verified 2026-09-23: the
  car's dialogs, the Studio Town map with filters, a studio lot, the pay phone's "Ir a casa";
  fame, the career and performing not tried.)
- **Makin' Magic**: travelling to Magic Town, spells and charms, magic recipes and ingredients
  (the spell book `CWinMagicBook`, `cPickSpellList`), magic duels and the other magic places.
  (Trip verified 2026-09-23: the balloon's dialogs, the Magic Town map with filters, a magic
  lot; its shop was closed at night, so buying ingredients is untested.) The spell book reads
  (verified): a newly moved-in family finds "Un paquete misterioso" on its lot (other objects);
  "Abrir" gives MagiCo's starter kit (a table with the wand charger, the book "Libro de conjuros
  Empiece aquí"); the charger's "Adquirir... > Varita mágica" gives the wand the book needs
  ("Buscar conjuros" says the book wants one otherwise); the Sim refuses both in a bad mood. Not
  tried: casting (the charm case, ingredients), the cookbook, magic duels.
- **Vacation**: trip verified 2026-09-23 (the tour dialogs, the van, the Vacation Island map with
  filters, a camping lot). Lodging verified the same day: the whole family must be home to leave;
  the hotel ("Hotel Palmeras Palazzo") is an ordinary lot to the mod (beds, bathrooms by floor, "en
  otro piso"); its phone's "Llamar taxi > Ir a otra parte" brings the map back, and the lot
  chosen on any travel map is said on arrival ("llegada: Playa Atardecer"). Souvenirs verified:
  a shop display's "Comprar..." lists them with prices, the money is said, and the souvenir sits in
  the inventory ("Cascanueces Landgrave, botón"; "Vales, 10 unidades", the vouchers won at games).
  Fishing verified (the pier's "Alquilar Caña de pescar", -$45, "Pescar", its end; catches are
  caught and released, heard through the game's own sounds). Volleyball and the voucher games are
  ordinary interaction menus, not tried one by one.

## Animations (2026-11-25)

A Sims 2 tester asked to know what animation a Sim runs, in both games: much of the game's charm
is in them. Control+Shift+A says it, from the Sim's animator (STRUCTS.md "Animations"), each
animation described in the player's language (about 15,000 descriptions written for both games'
Sim animations, `mod/anims/<tag>.tsv`, made in the Sims 2 repo). Heard live on the Lápida lot:
"Homero: playing the piano", "Elvira: waiting, weight on the left foot". Open: whether the carried
object's practice (`+0x10`) ever says something worth hearing; an animation without a description
is said by its key's words.

2026-12-24: none is left without one. The names are now read from the skills of every `.bcf`
(archives and loose, 7,950) instead of by a pattern over the archives, whose filter had dropped the
dragons (`f2o-dragon-...`, `a2f-dragon-pet-...`), their nest, begging and wagging dogs, foosball for
four, the DJ's headphones: 54 keys written in every language (`tools/anim_keys.py check` in the
Sims 2 repo). Not heard live.

## Travel

Every trip away from the home lot (downtown, vacation, studio, magic town, and any other magic
places) needs: choosing the destination, who goes, the loading and arrival announcements, moving
around the destination lot, and coming back home.
