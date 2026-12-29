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
    PC_DOORS,           /* doors go faster while one is in a hurry */
    PC_PARTNERS,        /* partners keep with our player and do as he asks */
    PC_KEYS,            /* the map shows the partners, and who carries an item that the scenario needs */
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

/* How big the message lines and subtitles are drawn, in percent (100: as in the original). */
int pc_text_size(void);
/* Where a point beside a message line is, with the lines that big (main/font.c). */
void pc_text_point(short *x, short *y);

/* Loading a quicksave: the scenario is to be left (asked once); at the title: go on with it (what it needs is in D_002F88B0 and D_002FAD60 then). */
int pc_quick_leave(void);
int pc_quick_start(void);

/* Third person: the camera's place, what it looks at, lens and roll for this step, from where our player's feet and eyes are (1),
   or the game's own is kept (0). */
int pc_camera_step(const float *feet, const float *eyes, float *pos, float *target, float *fov, int *roll);
int pc_third_person(void);      /* 1: that camera is on now */
int pc_camera_preview(void);    /* 1: everything stands still but that camera (the options window shows what it changes) */
/* Who (a character or an enemy: its place, type and address) is drawn with this colour then: seen through in front of the camera;
   layers: what lies in many layers, like hair. */
unsigned int pc_seen_color(const float *feet, int type, const void *who, unsigned int color, int layers);
/* Aiming then: our player's heading a step further to where the camera looks, and how high he points. */
void pc_third_aim(short *heading, short *pitch);
/* Walking while aiming: the left stick (how far 0-0x7F and more, which way: 0 ahead), hurt: 1 slowly. The walk's frame and how much of it
   the legs have, the step to the side and ahead, and how far (radians) the legs are turned that way under him; 0: he stands. */
int pc_third_walk(int push, short way, int hurt, float *frame, float *share, float *side, float *ahead, float *turn);
/* A shot from the muzzle: its place and axes, so that it flies along the middle of the picture (0: as it is). */
int pc_third_shot(float *muzzle, float *m);

/* 1: that camera is on and he aims with the mouse: a gun's shot hits only what the crosshair is on. */
int pc_exact_shots(void);

/* Sleeps for so many lines of the screen (15,734 a second): while the network is waited for. */
void pc_rest(int lines);
float pc_seconds(void);         /* since the program began */
/* The port's own lobby (Outbreak-PC, src/lobby.cpp). The title asks: does a match begin? (then all it needs is set) */
int pc_online_start(void);
int pc_online_page(void);       /* NETWORK PLAY was chosen: opens the port's own page for it; 0: there is no window */
void pc_online_names(void);      /* NETAQ.BIN's list of the players, once it is there */
/* The match is over and its results have been shown: back to the title. */
void pc_online_end(void);

/* 1: the item page and the map stop the game while they are up (offline). */
int pc_pages_pause(void);

/* Going through a door: how many steps to take of it in one. own: our own player; run held, confirm pressed (Ctrl.cur, .pressed);
   arriving: the part in the next room, in as much of a hurry as the part before it. */
int pc_door_steps(int own, int run, int confirm, int arriving);
/* Whether our own player is in a hurry through a door: 2 at this moment, 1 between its two halves. */
int pc_door_hurry(void);

/* 1 at the moment our own player has rung hellfire's bell: asked is on while we are at it, rung once it rings. */
int pc_bell_rung(int asked, int rung);

#ifdef __cplusplus
}
#endif
#endif
