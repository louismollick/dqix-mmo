/* Whether someone is talking (talk.c). */
#pragma once

/* 1 while the message window is open: a line shows, or a Yes/No waits. The
 * game's walk flag stays 1 ("free to walk") through an ordinary person's
 * lines and questions, so input.c asks this too before the left stick walks:
 * otherwise the stick drags the stylus there, and never moves a Yes/No's
 * cursor as the D-pad would (the lift man by Erinn's counter, e2e/touch.ts). */
int talking(void);
