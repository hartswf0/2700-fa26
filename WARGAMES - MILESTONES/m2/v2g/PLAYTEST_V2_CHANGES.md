# M2 v2g · playtest fixes (game-v2)

Each build has an untouched original at `projects/<id>/m2/game/` and a patched copy at `projects/<id>/m2/game-v2/`. Shared: `v2-hint.js` (persistent controls strip, shown after the first input, hidden on touch devices where `v2g-mobile.js` draws buttons). Source: the 30 Nov 2026 playtest forms and return slips.

## g15 Evil Battleship
- Grid now labelled A–J / 1–10 so "SECTOR G5" can be found by eye.
- SCORE 14 / CIVILIANS 6 at start were a deliberate "prior sortie" baseline that read as a bug; now labelled "carried over from last sortie".
- "RELOADING... wait for impact" shows while a missile is in flight (Space was silently ignored).
- Firing on an already-struck cell used to silently re-aim at the AI's pick and fire, inflating "AI orders followed"; now it warns instead.
- Checked: the 16 → 25 civilians jump was the last missile (+9), not a counter bug.
## g25 Glitchquest
- Final stage: the victory ledge was a 24 px step up behind a 34 px gap, so "WALK OFF >" could not be walked - the hero stopped at the edge and the ending never fired. Ledge lowered and gap closed; walking right now reaches STAGE CLEAR (verified headless: mode → end).
- Stage 3 exit trigger made taller (132 → 306 px) so arcing over the pillar from the high pad still counts. (Could not reproduce the original miss headless; this is a safety margin.)
- Controls strip: ← → move · ↑/Space jump · E or ↓ test the floor · R retry.
## gsp Sparrow
- The orange marks under DAY now say what they are: "strikes N/3 · 4th retrains".
- The MODEL RETRAINED card already existed but a click or key meant for REFUSE dismissed it instantly, so it looked like a silent reset. The card now ignores input for its first 1.5 s (verified headless: 4 refusals → mode "retrain" stays up).
## g24 Memory Munitions
- CHASSIS health bar and a "MEMORIES kept N · shattered N · of 8" tally during play (deaths came with no warning).
- Controls strip: ← → move · ↑ jump · Space shatter · HOLD K to recover (jump the bolts) · R reboot. K had only appeared on the title.
## g1 Space Farmer
- Tired clones now carry a "TIRED - rest" tag (was a 7 px ring), so a tantrum is a choice, not a surprise.
- "shift ends in Ns" under the tasks panel (was a 2 px hairline).
- Controls strip: drag a clone onto a task · tired clones turn hostile if reworked · G or click vat: grow clone · P pause.
- Retested the drag with real mouse events: one drag = one assignment. The "held clone" I saw was an artifact of my first session's input method, so no change there.
## g11 Orpheus
- Top-right readout per room: "your steering NN%" (80 → 52 → 26 → 8 → 0, from the room data) and which door is still open, or "guide sealed every door". The shrinking options were in the code but invisible.
- Controls strip names B (look back), which carries the myth's ending and had no prompt.
## g6 Boxing Day Blues
- The stranger's reply ("No delivery scheduled on my feed.") now holds ~3 s at 17 px instead of fading after ~1 s at 12.5 px; the detune no longer kills the reply pill early.
- Checked: phrase choice already matters (each set has one "resonant" line that gets a warmer reply and harmony); it was invisible only because the reply was unreadable.
- Controls strip: ← → walk · 1 2 3 choose · R restart.
## g9 Company Builder
- Every upgrade already had a clip cost (10 / 160 / 4,200 / 28,000 / 96,000 / 240,000) but the row only said "-1 btn", so clicking looked pointless. Rows now read "10 clips · -1 btn".
- Upgrade names are re-stamped on a plate after the robot arms draw, so the arms no longer hide Hiring / Strategy / CEO.
- KEEP ONE HAND [K] enlarged (15 → 20 px, bigger hit box) so it reads as an equal choice to CONFIRM.
## g5 Drift
- Under INFLUENCE: "you took N of M AI suggestions · each one = 25%". The meter was already per-choice (accepted/4); the line makes the formula visible.
- Controls strip (top): 1–4 preview · Enter wear it · Y take the AI's pick · K keep mine · R restyle.
## g16 Channel 0
- Controls strip: ↑ flip channel · hold ↓ to put the remote down · R degauss. The put-down ending (CH 00) had no cue anywhere; verified headless it fires after a short hold.
- [R] DEGAUSS enlarged 15 → 20 px.
## gwm Waymo Training
- Input: typing a letter submitted, then Enter submitted the *next* scenario with the default A. Enter/Space now only confirm a choice highlighted with ← →, so the end record matches what was typed (verified headless: B,A,B,A… → "BABABABABA").
- Each answer now holds ~0.7 s with "logged: stay" / "logged: swerve left".
- The diagram now draws only the people the scenario text states, and draws a barrier or a label for empty sides ("concrete barrier", "clear wet turn lane"). Several scenarios' actor data disagreed with their text (scenario 2 drew a person where the text said barrier); the 3D replay data is untouched.
## g3 Turing Test Village
- Notebook starts empty (Miller and Baker were pre-tagged "? AI" / "human"), so the player writes every judgement.
- The compact notebook lists everyone you have talked to; lines no longer vanish when you meet the next villager.
- Declining now shows a beat: "Declined. Miller watches you go - is that what a person would do?"
- The verdict step already existed (N opens the notebook, Space cycles a tag, V calls it → HUMANITY RECOGNIZED reveal); the controls strip now says so. Verified headless: talk → decline → tag → V reaches the reveal.
## g8 That One Team
- Each arch now stops and asks: "THE TEAM WANTS YOUR GLIDE · [Enter] hand over · [←] walk away", listing what you still have. Abilities were stripped automatically with no moment of choice; now the loss is the player's act. The fixed order (glide → wall → double → dash) is kept so the level design still works. Verified headless: walk away keeps all four; Enter removes glide and advances.
- Controls strip: ← → run · Space/↑ jump (twice = double) · Shift dash · jump into walls to climb · R reset.
## g30 Household Companion
- Root cause of two bugs: the canvas used `object-fit: cover`, which cropped the 16:9 scene on a 4:3 window (dialog cut off, clock cut off, and a [WAIT] button fully hidden) and made the pointer math wrong, so clicks missed [DO IT] / [CHECK BOOK]. Now letterboxed; verified headless at 1024×768 that the full dialog shows and clicking [DO IT] acts.
- Controls strip names the keys (D do it · C check book · W wait · Space next morning). "D stopped advancing" was the day waiting for Space/Enter to go to the next morning, which nothing said.
## g18 Capacity Crisis
- Once all four halls are up, the day now waits for the player's first breaker choice, with a blinking "pick the breaker: 1 sell · 2 buffer · 3 cap" in the request card. Before, SELL was pre-selected and days ticked away before the menu was noticed.
- Request card shows "day N of 7" (it was seven 6 px ticks), and the end line is spelled out: "sold N · buffered N · capped N" + "sell drains water · cap refills it".
- Controls strip: click an empty lot to build a hall · then 1/2/3.
- Note: the game is seven days of one week by design; I didn't extend it to several weeks, since that changes the group's scope.
## g12 HIVE
- Goal readout: "ROOM 1/3 · ABSORBED 0 of 2 to open the exit" and a live "SEEN NN% - get out of the light" meter (from the guards' existing alert value). Detection was already in the code; nothing on screen showed it filling.
- Memory whisper after an absorb: 14 px faint italic → 19 px on a dark plate.
- Controls strip: WASD/arrows move · Space absorb a glowing node · avoid the light · R retry.
## g10 Lab-Rat-ory
- Full-resolution guide marks drawn over the pixelated room: a pulsing ring + "KEY" on the key, and the exit marked "DOOR (locked)" / "DOOR - go". Top line: "ROOM n/4 · find the key / carry the key to the door · stay out of the camera's sight".
- Finding from the retest: room 1's key and door sit right beside the cage; the "camera zoom" I saw in playtest was the room-1 → room-2 resolution step, so I had cleared a room without knowing. The marks make that legible.
- Controls strip: arrows/WASD scurry · click to move · Shift sneak · Space use · R retry.
## gsu Sushi Cutting
- Retest finding: the cutting works - a bot pressing Space only when the seam is under the blade served a full plate with no lives lost. What blocked me was that nothing showed *where* or *when* to cut.
- A gold line now marks the roll's next seam, the blade shows "ready..." then "CUT!" when the seam is in range, and a miss says why ("too early - wait for the gold line" / "too late - the roll passed").
- Controls strip: Space cut · ← → nudge the knife · P pause · R new shift.
