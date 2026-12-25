#if defined(jpn)
#define R(j,u) (j)
#define data_ov005_0215cd48 data_ov005_0215e128
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

extern "C" int GetMessageWindow_020421a0();
extern "C" int GetChoiceListEntryTouchedAgain_0205cecc(void* choiceList);
extern "C" int GetChoiceListCursorIndex_0205cb64(void* choiceList);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void func_0205ce94(unsigned char* arg0);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

extern "C" void OpenSkillPointAllocationChoiceList_ov013_02185990(void* allocationWindows);
extern "C" void SetSkillPointAllocationWindowCursorMark_ov013_02186c64(void* allocationWindows, int windowId, int hasCursorMark);
extern "C" void OpenSkillPointAllocationStatusWindow_ov013_02185cc0(void* allocationWindows);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateSkillPointAllocationChoice_ov013_02186590
extern "C" ARM void UpdateSkillPointAllocationChoice_ov013_02186590(void* allocationWindows) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    if (allocationWindowsBytes[R(0x5cb,0x63f)] != 0) {
        allocationWindowsBytes[R(0x5c5,0x639)] = 1;
    }
    int messageWindow = GetMessageWindow_020421a0();
    unsigned char* messageWindowBytes = (unsigned char*)messageWindow;
    int var3 = 1;
    messageWindowBytes[0x1000 + R(0x7ee,0x9be)] = var3;

    if (allocationWindowsBytes[R(0x5ca,0x63e)] == 0) {
        if (*(int*)(messageWindowBytes + R(0x870,0x9a0)) != 0) return;
        OpenSkillPointAllocationChoiceList_ov013_02185990(allocationWindows);
        unsigned char state = allocationWindowsBytes[R(0x5c8,0x63c)];
        unsigned char* cursors = allocationWindowsBytes + R(0x3ec,0x3f0);
        if (state == 4) {
            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(cursors + 4), var3);
            SetMenuCursorIndex_0205bb04(cursors + 0x54, var3);
        } else {
            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(cursors + 4), 0);
            SetMenuCursorIndex_0205bb04(cursors + 0x54, 0);
        }
        allocationWindowsBytes[R(0x5ca,0x63e)] = allocationWindowsBytes[R(0x5ca,0x63e)] + 1;
        return;
    }

    if (allocationWindowsBytes[R(0x5ca,0x63e)] != 1) return;

    int choice = GetChoiceListEntryTouchedAgain_0205cecc(allocationWindowsBytes + R(0x3d0,0x3d4));
    if (g_keyManager.TestKeysPressed(0x601) != 0) {
        choice = GetChoiceListCursorIndex_0205cb64(allocationWindowsBytes + R(0x3d0,0x3d4));
    } else if (g_keyManager.TestKeysPressed(2) != 0) {
        choice = -2;
        var3 = 0;
    }

    if (choice == -2) goto caseInvalidate;
    if (choice == 0) goto caseReset;
    if (choice == 1) goto caseInvalidate;
    return;

caseReset:
    {
        unsigned char state = allocationWindowsBytes[R(0x5c8,0x63c)];
        if (state == 4) {
            allocationWindowsBytes[R(0x5c8,0x63c)] = 5;
            ResetMessageWindow_02043204((char*)messageWindowBytes);
            func_0205ce94(allocationWindowsBytes + R(0x3d0,0x3d4));
            allocationWindowsBytes[R(0x5ec,0x664)] = 0;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        } else {
            allocationWindowsBytes[R(0x5c8,0x63c)] = 5;
            allocationWindowsBytes[R(0x5ec,0x664)] = 1;
            ResetMessageWindow_02043204((char*)messageWindowBytes);
            func_0205ce94(allocationWindowsBytes + R(0x3d0,0x3d4));
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)(allocationWindowsBytes + R(0x34,0x38)), 1);
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        }
        allocationWindowsBytes[R(0x5ca,0x63e)] = 0;
        return;
    }

caseInvalidate:
    allocationWindowsBytes[R(0x5c8,0x63c)] = 1;
    allocationWindowsBytes[R(0x5ca,0x63e)] = 0;
    g_keyManager.CancelCurrentKeyRepeat();
    if (var3 != 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    }
    allocationWindowsBytes[R(0x5ec,0x664)] = 0;
    ResetMessageWindow_02043204((char*)messageWindowBytes);
    func_0205ce94(allocationWindowsBytes + R(0x3d0,0x3d4));
    allocationWindowsBytes[R(0x5c5,0x639)] = 0;
    SetSkillPointAllocationWindowCursorMark_ov013_02186c64(allocationWindows, 0, 0);
    OpenSkillPointAllocationStatusWindow_ov013_02185cc0(allocationWindows);
}
