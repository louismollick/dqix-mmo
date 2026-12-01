/* A Guest the Host's game has let go stays let go: a fix to the game's own
 * network code (wrap.txt), not to the emulation.
 *
 * The game's network state (0x020FEFEC, passed as `net`) keeps, per
 * association id (AID), the player slot it holds (+0x1038, 0 for none). Once
 * a frame (func_0202b2f0) the Host gives every AID that is linked over the
 * radio but holds no slot the first free one: that is how a Guest joins.
 *
 * A Guest going home says goodbye in its game data, and the Host frees its
 * slot (func_0202c21c) and counts its party again. The Guest's own game drops
 * the radio link about 70 frames later (WM_Disconnect after its exit
 * animation), and meanwhile the join step above gives it a slot again. Alone
 * that does no harm: the party is only counted again when another player
 * comes or goes, and the link drop frees the slot for good. But when a second
 * Guest's goodbye lands in that window on another frame, the Host counts its
 * party with the first one back in it, and the party then stays one too many
 * (seen with 4 players: two Guests saying Yes to Pavo 1 to 20 frames apart;
 * on the same frame both slots are freed before the join step runs). The
 * Host's Pavo then never closes the Rapportal and it never saves.
 *
 * A DS does the same: the Host's radio bitmap changes only on connect and
 * disconnect, and the Guest's game picks when to disconnect. So the join step
 * now skips an AID the game freed while its link was up, until that link
 * drops. Deterministic: it follows the game's own calls. */
#include "nds.h"

static int g_net_frame;          /* inside func_0202b2f0 (the join step) */
static uint16_t g_let_go;        /* AIDs freed by the game while linked, until their link drops */

/* func_0202b2f0(net): the network's frame (the Host's join step is in it). */
void wrap_net_frame_orig(Cpu* c);
void wrap_net_frame(Cpu* c) {
    g_net_frame = 1;
    wrap_net_frame_orig(c);
    g_net_frame = 0;
}

/* func_0202bc8c(net): the AIDs linked over the radio (the Host's bitmap of
 * connected children). In the join step, without the ones the game let go. */
void wrap_net_linked_orig(Cpu* c);
void wrap_net_linked(Cpu* c) {
    wrap_net_linked_orig(c);
    uint16_t linked = (uint16_t)c->r[0];
    g_let_go &= linked;                                        /* link dropped: a new Guest may get that AID */
    if (g_net_frame) c->r[0] = linked & (uint16_t)~g_let_go;
}

/* func_0202c21c(net, player): frees a player's slot (a Guest going home, or
 * its link dropping). Notes its AID: the first one holding that slot, as the
 * game finds it (func_0202bcbc). */
void wrap_net_leave_orig(Cpu* c);
void wrap_net_leave(Cpu* c) {
    uint32_t net = c->r[0];
    int player = (int)c->r[1];
    for (int aid = 1; aid < 16 && player > 0; aid++)            /* (an AID without a slot reads 0: the Host's) */
        if ((int8_t)mem_read8(net + 0x1038 + (uint32_t)aid) == player) { g_let_go |= (uint16_t)(1u << aid); break; }
    wrap_net_leave_orig(c);
}
