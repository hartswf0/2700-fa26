# Reply

[A screening after Luigi Serafini’s *Codex Seraphinianus*](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/)  ·  [The Cyberiad](../cyberiad/)  ·  [Lab 7](../)

Why does that look like the bird’s name? Serafini invented a script with no words to translate. A few marks under a drawing are enough to suggest that someone has named and studied the creature.

[Move the caption](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#worldtext) from a bird to a spool of thread and then under both. The inscription stays the same. In [Watson Hartsoe’s World Text research](https://hartswf0.github.io/in-other-worlds/worldtext.html#carry-across), a reader’s guess can become a rule that changes what happens next. Serafini drew a city on a rainbow. In *Reply*, a bird needs the blue for her nest.

[The Bird’s Name](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#preface) is a 24-second animated introduction for screenings. Its drawings use the film’s own bird, spool and handwriting. [Serafini’s interview](https://www.wired.com/2013/10/codex-seraphinianus-interview/) gives his own account of the script.

**Begin** plays the 3 minute 14 second film in stereo. **Contents** includes the prologue, the making-of film *The Third Letter*, two studies, three source drawings with scene links, and the cutting room. Compare two revisions frame by frame or isolate the five parts of the score.

- The city appears in Chapter XI, p. 327 in the 2007 RCS Libri edition. The other drawings appear on pp. 166–167 and 261. The English descriptions are ours. See [the source notes](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#credits) for the edition, study and photographic references.
- Concept and direction by Watson Hartsoe. Animation, edit and score by OpenAI Codex. Four backgrounds generated with OpenAI. PAELEO Studio and Bolas Crash Lab.
- Press Space to pause or play, C for Contents, F for full screen, and the arrow keys to move ten seconds. Escape returns to the previous screen.

## Running the screening

Serve this folder as a static website, for example with `python3 -m http.server 8000`, and open [the title screen](http://localhost:8000/). No build or third-party video host is required. Hash links include `#book`, `#making`, `#workshop`, `#sound` and `#reply@137`.

The two long films use eight-second fragmented MP4 segments with H.264 video and stereo AAC audio. The player supports native HLS, Media Source Extensions and a complete MP4 fallback. To make standalone viewing copies from this directory, run

```sh
ffmpeg -i film/stream.m3u8 -c copy -movflags +faststart Reply.mp4
ffmpeg -i making/stream.m3u8 -c copy -movflags +faststart The-Third-Letter.mp4
```

The comparison frames, sound stems, review notes and drawing code excerpts are linked from the cutting room. The two typefaces are IM Fell English and IBM Plex Mono. Their licenses are in [fonts](fonts/).
