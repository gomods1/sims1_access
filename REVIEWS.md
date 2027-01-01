# Reviews

What the independent reviews found (the playbook's 17.8), one part per area. "Fixed" means its builder fixed it
and heard it in the running game on 2027-01-01 unless it says otherwise; a reviewer closes it.

## Live mode: HUD, Sim panels, things and menus, map, narrator, dialogs
Reviewed 2027-01-01 from code and data by an agent that did not build it.

- Moving focus never cut speech. Fixed (`speech::Reply`), SpeechHost.log shows "(interrupt)"; not judged by ear.
- Friend, crush and love never said. Fixed, compared with the card's picture (smiley and pink heart). Love not seen.
- Needs' and relationships' arrows. Fixed; one red arrow (every need's slow way down) is left out on purpose. A rising or fast falling one not heard yet.
- "Go here" upstairs went downstairs, and was promised when the game refused. Fixed, both heard.
- Breakage, leaks and fire never announced. Fixed, heard by breaking the fridge (`tools/objvar.py`). A real fire or leak not seen.
- Queue: running and cancelled not said. Fixed.
- Wrong reason for an empty menu (dog house). Fixed in code, not heard (no dog on the lot).
- Names kept by neighbor id across neighborhoods. Fixed in code, not tried with two neighborhoods.
- Zodiac popup and inventory items on Enter. Fixed in code, not heard.
- Ctrl+Up after a focus change. Fixed.
- Silent keys (Ctrl+1..9 on the selected Sim, Ctrl+M while placing). Fixed; Ctrl+M while placing not heard.
- The family watch reset when a piece of furniture went. Fixed in code.
- The lot description dialog's question. Fixed in code, not seen.
- Open: the Fame panel (Superstar Sims) has no reader (`0x4da5b0`, `fame.iff`).
- Open: a relationship card's details lack that Sim's sign and biography (`0x4cd150`); the job's performance text (`0x4dea70`).
- Open, for the user: pausing moves the focus to the clock. Wanted, or should it stay?

Found while testing: a selected Sim at work put the map, the build cursor and placing at tile -1, -1 (fixed); the
map stayed on over build mode and took its arrows (fixed); Caps Lock silenced the game's letter keys (fixed);
Ctrl+E said "not on a lot" under a dialog (fixed); rooms' sizes counted the tiles under their walls (fixed); every
new screen landed on its first button group since 2026-11-09 (fixed).

## Buy mode and build mode
Reviewed 2027-01-01 from code and data by an agent that did not build it.

- The room filter of buy mode emptied build mode. Fixed.
- Terrain: refusals said as "done" or with another tool's reason; Delete raised the ground. Fixed.
- Arrows said a table could not hold a lamp. Fixed (also a counter under a window).
- Ctrl+F searched a home's catalog on every lot. Fixed in code (`catalog::kSort`), not tried on a community lot.
- Floors and wallpaper hid that the money ran out. Fixed in code; the counts and costs heard, running out not.
- Ponds did nothing. Fixed.
- Jumping to a room could land in another. Fixed in code, no L-shaped room tried.
- Things on tables: facing not said, no turning. Fixed.
- Enter on a product too dear was silent. Fixed.
- Undo silent, and the cursor lost its place. Fixed (Ctrl+Z / Ctrl+Y). Right after building, the game has not charged yet: "undone" comes without an amount.
- A refused wall moved the start mark. Fixed in code.
- Ctrl+L while placing, Home without a family. Fixed; Home not heard.
- Long mouse instructions on every wallpaper and floor. Fixed (name and price; the description in the details).
- The game's own by-room catalog. Fixed: said when it changes.
- Open: Ctrl+F in build mode does not search the styles of the open tool.
- Open: placing searches only the floor on screen, and does not say so; Shift+Enter (buy and keep another) is explained nowhere.
- Open, for the user: the second Enter before walls or pools that cut something off. No words of the user asking for it were found.

## Second round: the fixes themselves
Reviewed 2027-01-01 from the code by another agent that built neither. Of the findings above it read as done every
one marked fixed, except: grass' refusals are not read (`build.cpp` PressTerrain returns 0 for it), and there is no search among
build mode's styles. It found slips in the fixes, all fixed the same day: a walk to another floor survived
closing the map; "not available" after Escape on a window style; table spots of things that cannot turn
ranked last; a queued action's focus lost when an equal one ended; an event met by a key's own refresh cut
speech and made the answer wait.
