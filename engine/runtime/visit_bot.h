/* The Visit bot (visit_bot.c): presses the buttons that start a Visit, so
 * players never do it themselves. */
#pragma once
#include <stdint.h>

/* Where the bot is, for the page's loading screen (web_export.c). */
enum {
    BOT_OFF = 0,        /* not a bot-driven Visit */
    BOT_TITLE,          /* power-on, logos, the title menu, Continue */
    BOT_FIELD,          /* the save's own "welcome back" lines */
    BOT_PAVO,           /* walking to Pavo, talking, saving */
    BOT_WAITING,        /* Host: the Rapportal is open; Guest: searching, bridging */
    BOT_DONE,           /* everyone has arrived: the players have the buttons */
    BOT_LEAVING,        /* a Guest going home */
    BOT_HOME,           /* a Guest back in its own world, saved */
    BOT_READY,          /* asked to end: in the Quester's Rest 1F, free, standing still (the page stops its buttons) */
};
typedef struct {
    int32_t phase;      /* BOT_* */
    int32_t party;      /* Heroes in the Visit's party, as this console sees it */
    int32_t tries;      /* Guest: times it asked Pavo to visit */
    int32_t done_frame; /* the frame it finished (0: not yet) */
} VisitBotState;
extern VisitBotState g_visit_bot;

/* Lockstep (session.c), once a frame: 1 while the bot has the buttons. Then
 * `*v` is the input it presses this frame, from this console's own RAM, so
 * every PC presses the same for this console without any network. */
int visit_bot_frame(uint64_t frame, uint32_t* v);

/* Lockstep, after each frame's input is known:
 * an input with VISIT_GO_HOME_BIT sends it to the Quester's Rest 1F once
 * the player is free to walk (BOT_READY there); one with VISIT_LEAVE_BIT
 * starts it ending the Visit. */
void visit_bot_input(uint32_t v);

/* 1 once this console's player's PC is gone (VISIT_GONE seen): its copies on
 * the other PCs then write nothing into its ring, so the page's words are
 * the only ones there (session.c), the same on every PC. */
int visit_bot_gone(void);

/* The page asks this PC's console to go back to the Quester's Rest 1F (End
 * Visit, web_export.c): from then on its input carries VISIT_GO_HOME_BIT,
 * with the player's buttons, which every PC sees. */
extern int g_visit_go_home;
/* Not a DS button (session_pack's highest is bit 29); never with all the
 * others (0xffffffff is the air's "switched off"). */
#define VISIT_GO_HOME_BIT (1u << 31)
/* The input every PC gives the console of a player whose PC is gone
 * (apps/web/src/visit/runner.ts): VISIT_GO_HOME_BIT with a touch at 255,255,
 * which no player can make (y 255 is off the screen). Its bot then plays it
 * home on its own, battles and lines included, and the game never sees it. */
#define VISIT_GONE 0xBFFFE000u
/* The same without VISIT_GO_HOME_BIT: a gone Host's console until every
 * Guest is back (the Host goes last): its bot finishes battles and lines but
 * stays where it is. */
#define VISIT_GONE_STAY 0x3FFFE000u

/* The page asks this PC's console to end the Visit (web_export.c): from
 * then on its input is VISIT_LEAVE_BIT | g_visit_leave, which every PC sees.
 * g_visit_leave is the frame every Guest talks to Pavo to go home (0: not
 * ending): the PC that ends the Visit picks it, VISIT_LEAVE_AFTER frames
 * ahead, and the others copy it. */
extern uint32_t g_visit_leave;
#define VISIT_LEAVE_AFTER 600

/* Input bit a player's console sends to end the Visit: its bot takes a
 * Guest home, or the Host back to its own Rapportal, and saves. Not a DS
 * button: session_pack never sets it. The bits under it then hold the
 * frame (VISIT_LEAVE_FRAME). */
#define VISIT_LEAVE_BIT (1u << 30)
#define VISIT_LEAVE_FRAME (VISIT_LEAVE_BIT - 1)
