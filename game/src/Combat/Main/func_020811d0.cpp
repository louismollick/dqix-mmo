#include <globaldefs.h>

struct MenuLayout_0207fdcc_2;
struct TextWindow_0207fdcc;

extern "C" struct TextWindow_0207fdcc* FindMenuLayoutWindow_02081da8(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);

// USA: IsMenuLayoutWindowOpen_020811d0
extern "C" ARM int IsMenuLayoutWindowOpen_020811d0(struct MenuLayout_0207fdcc_2* menuLayout, int windowId) {
    return FindMenuLayoutWindow_02081da8(menuLayout, windowId) != NULL;
}
