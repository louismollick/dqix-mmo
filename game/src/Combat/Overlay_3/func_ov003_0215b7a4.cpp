#include <globaldefs.h>

extern "C" void SetupChurchMenuCursors_ov003_0215b3bc(void* church);
extern "C" int IsChurchMenuConfirmPressed_ov003_0215b328(void* church);
extern "C" void RebuildChurchWindowText_ov003_0215c01c(void* church, int windowId, int hasCursorMark, int arg3);

extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" void DisableTouchMenuCursor_0205cf10(void* windowManager);

struct TextWindowManager_0205cf1c;
extern "C" void DisableKeyMenuCursor_0205cf1c(struct TextWindowManager_0205cf1c* windowManager);

struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" int IsChurchMenuCancelPressed_ov003_0215b370(void* church, int isTouchCancelAllowed);

extern int gSoundEffectManager_02108760;

// USA: RunChurchServiceMenu_ov003_0215b7a4
extern "C" ARM int RunChurchServiceMenu_ov003_0215b7a4(void* church) {
    char* churchBytes = (char*)church;
    unsigned char step = *(unsigned char*)(churchBytes + 0x581);
    if (step == 0) {
        SetupChurchMenuCursors_ov003_0215b3bc(churchBytes);
        EnableTouchMenuCursor_0205cef8(churchBytes + 0xf4);
        EnableKeyMenuCursor_0205cf04(churchBytes + 0xf4);
        *(unsigned char*)(churchBytes + 0x581) = *(unsigned char*)(churchBytes + 0x581) + 1;
    }
    if (step == 1) {
        *(unsigned char*)(churchBytes + 0x59f) |= 1;
        int cursorIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)(churchBytes + 0xf4));
        *(unsigned char*)(churchBytes + 0x584) = (unsigned char)cursorIndex;
        if (IsChurchMenuConfirmPressed_ov003_0215b328(churchBytes) != 0) {
            unsigned char flags = *(unsigned char*)(churchBytes + 0x59f);
            int clearedFlags = flags & ~1;
            *(unsigned char*)(churchBytes + 0x59f) = clearedFlags;
            RebuildChurchWindowText_ov003_0215c01c(churchBytes, 1, 1, clearedFlags);
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            DisableTouchMenuCursor_0205cf10(churchBytes + 0xf4);
            DisableKeyMenuCursor_0205cf1c((struct TextWindowManager_0205cf1c*)(churchBytes + 0xf4));
            *(unsigned char*)(churchBytes + 0x581) = 0;
            signed char selectedIndex = *(signed char*)(churchBytes + 0x584);
            return *(signed char*)(churchBytes + selectedIndex + 0x58a);
        } else {
            if (IsChurchMenuCancelPressed_ov003_0215b370(churchBytes, 1) != 0) {
                DisableTouchMenuCursor_0205cf10(churchBytes + 0xf4);
                DisableKeyMenuCursor_0205cf1c((struct TextWindowManager_0205cf1c*)(churchBytes + 0xf4));
                *(unsigned char*)(churchBytes + 0x581) = 0;
                return -2;
            }
        }
    }
    return -1;
}
