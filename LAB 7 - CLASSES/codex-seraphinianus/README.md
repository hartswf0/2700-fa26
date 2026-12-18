# Reply

[A screening after Luigi Serafini’s *Codex Seraphinianus*](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/)  ·  [The Cyberiad](../cyberiad/)  ·  [Lab 7](../)

How do you know it’s an encyclopedia if you can’t read a word?

[Play the full screening](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#screen) · 3:54 in stereo. In his Rome studio, Luigi Serafini opens the *Codex Seraphinianus*. Three pages lead from a stroke of ink to the city on a rainbow. The [animation alone](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#reply) runs 3:14. The drawings, workshop and study links still use its clock.

## The opening

- **0:00** · Edited excerpts from Chris Livesay’s [*The wonderfully weird world of artist Luigi Serafini*](https://www.cbsnews.com/video/the-wonderfully-weird-world-of-artist-luigi-serafini/), *CBS Sunday Morning*, June 1, 2025. The studio footage, cover still, questions and replies come from the report. The edit juxtaposes remarks from about 1:09 and 2:38. The page turns come from the same report. Captions and score were added for this film.
- **0:16** · [Writing under a lens](https://www.flickr.com/photos/nerdcoreblog/6323597839/in/album-72157627953793229). How did you know you could look through the circle?
- **0:24** · [A rainbow tied into a bow](https://www.flickr.com/photos/nerdcoreblog/6324059762/in/album-72157627953793229). The line becomes something a hand could hold.
- **0:29** · [The city by day and by night](https://www.flickr.com/photos/nerdcoreblog/6323441205/in/album-72157627953793229). If a bird needs blue thread for her nest, how much blue can the city spare?
- **0:40** · *Reply*, an original fable after Luigi Serafini.

Illustrations by Luigi Serafini, *Codex Seraphinianus*, first published by Franco Maria Ricci in 1981. Page images via Rene Walter. The English questions express our interpretation. [Compare the drawings to the scenes](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#book). The footage and book images belong to their respective rights holders. Credits do not grant permission for further reuse.

## World Text

[Move the caption](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#worldtext) from a bird to a spool of thread and then under both. The inscription stays the same. In [Watson Hartsoe’s World Text research](https://hartswf0.github.io/in-other-worlds/worldtext.html#carry-across), a reader’s guess can become a rule that changes what happens next.

[The Bird’s Name](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#preface) is a separate 24-second study using the film’s own bird, spool and handwriting. [Serafini’s interview](https://www.wired.com/2013/10/codex-seraphinianus-interview/) gives his own account of the script. Contents also includes *The Third Letter*, the making of the film, two earlier studies and the cutting room.

- The city appears in Chapter XI, p. 327 in the 2007 RCS Libri edition. The other drawings appear on pp. 166–167 and 261. The English descriptions are ours. See [the source notes](https://hartswf0.github.io/2700-fa26/LAB%207%20-%20CLASSES/codex-seraphinianus/#credits) for the edition, study and photographic references.
- Concept and direction by Watson Hartsoe. Animation, edit and score by OpenAI Codex. Four backgrounds generated with OpenAI. PAELEO Studio and Bolas Crash Lab.
- Press Space to pause or play, C for Contents, F for full screen, and the arrow keys to move ten seconds. Escape returns to the previous screen.

## Running the screening

Serve this folder as a static website, for example with `python3 -m http.server 8000`, and open [the title screen](http://localhost:8000/). No build or third-party video host is required. Hash links include `#book`, `#making`, `#workshop`, `#sound` and `#reply@137`.

The player uses eight-second fragmented MP4 segments with H.264 video and stereo AAC audio. The full screening joins five opening segments to the original animation in the browser. It advances the animation’s media timestamps by 40 seconds, so the playhead can scrub across the transition. The two standalone films support native HLS. A complete MP4 fallback works without Media Source Extensions.

To make viewing copies from this directory, run

```sh
ffmpeg -i film/stream.m3u8 -c copy -movflags +faststart Reply.mp4
ffmpeg -i open/stream.m3u8 -c copy Opening.mp4
printf "file 'Opening.mp4'\nfile 'Reply.mp4'\n" > screening.txt
ffmpeg -f concat -safe 0 -i screening.txt -c copy -movflags +faststart Reply-Open-Book.mp4
ffmpeg -i making/stream.m3u8 -c copy -movflags +faststart The-Third-Letter.mp4
```

The comparison frames, sound stems, review notes and drawing code excerpts are linked from the cutting room. The two typefaces are IM Fell English and IBM Plex Mono. Their licenses are in [fonts](fonts/).
