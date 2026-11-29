/* Visit tests (visit_test.c): a scenario every console plays once everyone
 * has arrived. Tests only (DQIX_VISIT_TEST). */
#pragma once
#include <stdint.h>

/* Lockstep (session.c), once a frame while the Visit bot doesn't have the
 * buttons: 1 while the scenario has them, `*v` being this frame's press. */
int visit_test_frame(uint64_t frame, uint32_t* v);
