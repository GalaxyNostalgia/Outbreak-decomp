/* Where the PC port (Outbreak-PC, src/improve.c) steps into the game: its improvements, each with a switch.
   The original has none of this; the code that calls it is inside #ifdef PLATFORM_PC. */
#ifndef PCPORT_H
#define PCPORT_H
#ifdef __cplusplus
extern "C" {
#endif

enum {
    PC_WIDE,            /* 16:9 */
    PC_SMOOTH,          /* 60 pictures a second */
    PC_DIRECTION,       /* a held direction outlives a change of camera */
    PC_SHADOWS,         /* shadows end at the ground */
    PC_SCENES,          /* cutscenes begin and end without a broken picture */
    PC_MOVIES,          /* movies cleaned and enlarged better */
    PC_BELL,            /* hellfire's bell counts as an event */
    PC_IMPROVEMENTS
};

/* Is this one on now? (its switch, the "Original game" switch, and whether it may be used online) */
int pc_improved(int what);

/* The heading the held stick asks for: view is where the camera looks now, stick the stick's angle, heading
   where our character looks; cut: the camera has just changed. */
short pc_stick_heading(short view, short stick, short heading, int cut, int room);
void pc_stick_released(void);

/* The picture stays black for this many v-blanks. */
void pc_hide_picture(int vblanks);

/* 1 at the moment our own player has rung hellfire's bell: asked is on while we are at it, rung once it rings. */
int pc_bell_rung(int asked, int rung);

#ifdef __cplusplus
}
#endif
#endif
