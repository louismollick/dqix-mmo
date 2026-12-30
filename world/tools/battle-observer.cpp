#include "battle-view.h"

// Only the full game records presentation events. The isolated calculations
// share the functions that produce these results, with no display or observer.
namespace BattleView {
bool Enabled() { return false; }
void Record(Kind, int, int, int, int) {}
void Result(Kind, const void*, int, int, int, int, int) {}
}
