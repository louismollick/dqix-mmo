#include <globaldefs.h>

struct TextWindowManager_0205d81c;

struct TextWindow_0205d0e0 {
    char unknown_0_[0xa8];
    short width_a8_;
    short unknown_aa_;
    short tileX_ac_;
    short tileY_ae_;
};

extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTouchMenuCursorEntryRects_0205d904(unsigned char* windowManager);

// USA: PositionAttachedWindowPair_ov000_02176210
extern "C" ARM void PositionAttachedWindowPair_ov000_02176210(struct TextWindowManager_0205d81c* windowManager, int windowId, int attachedWindowId) {
    struct TextWindow_0205d0e0* window = FindTextWindow_0205d81c(windowManager, windowId);
    struct TextWindow_0205d0e0* attachedWindow = FindTextWindow_0205d81c(windowManager, attachedWindowId);
    if (window == NULL || attachedWindow == NULL) return;

    short tileY = window->tileY_ae_;
    short height = window->unknown_aa_;
    short attachedWidth = attachedWindow->width_a8_;
    short width = window->width_a8_;
    short attachedHeight = attachedWindow->unknown_aa_;
    window->tileX_ac_ = 0x20 - width;
    window->tileY_ae_ = tileY;
    short attachedTileX = 0x20 - attachedWidth;
    short attachedTileY = tileY + height;
    if (attachedTileY + attachedHeight > 0x18) attachedTileY = tileY - attachedHeight;
    attachedWindow->tileX_ac_ = attachedTileX;
    attachedWindow->tileY_ae_ = attachedTileY;
    SetTouchMenuCursorEntryRects_0205d904((unsigned char*)windowManager);
}
