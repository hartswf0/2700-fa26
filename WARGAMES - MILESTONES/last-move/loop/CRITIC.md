# LAST MOVE · independent critic, round 1

An AI agent that did not build the game. It saw four contact sheets (one frame per half second) and six written rules, and no builder's notes. Labels: measured, judged, unknown.

## The rules it held the game to
1. States go TITLE, then PLAY, then END.
2. The player (X) moves first.
3. One mark per move: X and O alternate, one at a time.
4. The machine cannot be beaten; a full board with no line of three ends in DRAW.
5. After END, new marks bounce off and the result does not change.
6. The player can tell whose turn it is.

## Verdicts
| | Video A (Omni, from text) | v0.5 played straight | v0.5 with a double-click | v0.6 with a double-click |
|---|---|---|---|---|
| 1 TITLE, PLAY, END | kept | kept | kept | kept |
| 2 X first | kept | kept | kept | kept |
| 3 One mark per move | kept | kept at this sampling | **broken**: two X, no O | kept |
| 4 Unbeatable, DRAW | kept | kept | **broken**: X WINS | kept |
| 5 Marks bounce after END | cannot tell | cannot tell | cannot tell | cannot tell |
| 6 Turn is visible | **broken** | **broken** | **broken** | kept |
| Verdict | | **does not pass** | **does not pass** | **inconclusive** |

Largest gaps: v0.5 has no turn indicator; with a double-click it takes two X in one turn and X wins; v0.6 keeps rules 1 to 4 and 6 in these frames, but rule 5 is never shown.

## The difference, Video A against v0.5
- **Text.** The video plays a different draw, at one mark per half second, and shows DRAW a second after the board fills. In the game the machine's reply lands within the same half second as the player's mark, and DRAW appears with the last mark.
- **Video.** Foreground: mark positions differ from the second move on, and the video's strokes are thicker. Midground: the video uses a blocky pixel font where the game uses thin spaced type. Background: the video sits inside a monitor bezel in a dark room; the game is a flat full-frame field with a version tag.
- **Code.** No rule separates them, since both lack a turn indicator. To match the video the game would delay the machine's reply and the DRAW text.

## What this round leaves open
- Rule 5 needs a take that shows a mark bouncing after END. The takes do click after END, and the game's state counts one bounce, but the frames do not show it.
- The critic could not tell which move carried the double-click in v0.6.
- No person has judged these takes.
