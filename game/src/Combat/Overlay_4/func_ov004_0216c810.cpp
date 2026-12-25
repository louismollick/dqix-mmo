#include <globaldefs.h>
#include "GameState/GameState.h"

struct SoundEffectManager_02108760_2;
struct Struct_0209c3b4_2;
struct StringList_02072a68_2;
struct Struct_02000c9c_8;
struct Menu_ov004_0216b7bc;

extern "C" void SetMusicVolumeLevel_0209ca70(void* manager, int volumeLevel);
extern "C" void SetSoundEffectVolumeLevel_0205e9f4(struct SoundEffectManager_02108760_2* manager, int volumeLevel);
extern "C" void PlayMusic_0209c3b4(struct Struct_0209c3b4_2* manager, int musicIndex);
extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);
extern "C" void* SetActiveMenuGridAndClearCells_ov004_0216b1c4(void* menu, int gridId);
extern "C" void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id);
extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8* arg0);
extern "C" void RequestMenuGridRefresh_ov011_02184ad8(struct Menu_ov004_0216b7bc* menu);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

class Struct_ov004_0216c810_3 {
public:
    virtual void inline_ov004_0216c810_22(); virtual void inline_ov004_0216c810_23(); virtual void inline_ov004_0216c810_24(); virtual void inline_ov004_0216c810_25();
    virtual void inline_ov004_0216c810_26(); virtual void inline_ov004_0216c810_27(); virtual void inline_ov004_0216c810_28(); virtual void inline_ov004_0216c810_29();
    virtual void inline_ov004_0216c810_30(); virtual void inline_ov004_0216c810_31(); virtual void inline_ov004_0216c810_32(); virtual void inline_ov004_0216c810();
    virtual void inline_ov004_0216c810_2(); virtual void inline_ov004_0216c810_3(); virtual void inline_ov004_0216c810_4(); virtual void inline_ov004_0216c810_5();
    virtual void inline_ov004_0216c810_6();
    virtual void inline_ov004_0216c810_7(int arg0);
    virtual void inline_ov004_0216c810_8(); virtual void inline_ov004_0216c810_9(); virtual void inline_ov004_0216c810_10(); virtual void inline_ov004_0216c810_11();
    virtual void inline_ov004_0216c810_12(); virtual void inline_ov004_0216c810_13(); virtual void inline_ov004_0216c810_14(); virtual void inline_ov004_0216c810_15();
    virtual void inline_ov004_0216c810_16(); virtual void inline_ov004_0216c810_17(); virtual void inline_ov004_0216c810_18(); virtual void inline_ov004_0216c810_19();
    virtual void inline_ov004_0216c810_20();
    virtual void inline_ov004_0216c810_21(int arg0);
    char unknown_4_[8];
    unsigned char flags_c_;
};

struct Struct_ov004_0216c810 {
    char unknown_0_[0x998];
    int isOpen_998_;
    char unknown_99c_[0x19af - 0x99c];
    unsigned char isNextPageMarkerVisible_19af_;
    char unknown_19b0_[0x19ca - 0x19b0];
    unsigned char hasNextPageMarker_19ca_;
};

struct Struct_ov004_0216c810_2 {
    char unknown_0_[0x7f73];
    unsigned char titleCursorRow_7f73_;
};

struct Struct_ov004_02170174 {
    unsigned char unknown_0_[6];
};

struct Struct_ov004_02171034_2 {
    unsigned char unknown_0_;
    unsigned char soundEffectVolumeLevel_1_;
    unsigned char isReturningToTitle_2_;
    unsigned char titleState_3_;
    unsigned char musicVolumeLevel_4_;
    char unknown_5_[5];
    unsigned short activeGridId_a_;
    int characterDataOffset_c_;
};

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov004_0216c810_3* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void AddTitleMenuLabels_ov004_0216b498(void* menu, int layout, int iconYIndex);
extern "C" void SetMenuGridFirstColumnCell_ov004_0216b2c8(void* menu, int gridId, int objectId, int row);
extern "C" void SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(void* menu, int objectId, int entryIdOrCallbackIndex, int isCallbackIndex);
extern "C" void SetMenuGridCursorRow_ov023_021f9ba8(void* grid, unsigned short row);
extern "C" struct StringList_02072a68_2* GetMenuObjectStringList_ov023_021fa598(void* object);
extern "C" Struct_ov004_0216c810* GetMessageWindow_020421a0();
extern "C" void StartMessage_0204500c(Struct_ov004_0216c810* window, void* text, int arg2, int arg3);
extern "C" void func_ov023_021f8120(void* arg0);
extern "C" void DrawMenuWindow_ov023_021f7eb8(void* window, void* menu, int characterDataOffset, int x, int y, int width, int height, int palette, int isTransparent, int isFrameless);
extern "C" void ShowAdventureLog_ov004_0216ba70(void* menu);

extern char gMusicManager_02109bf4[];
extern struct SoundEffectManager_02108760_2 gSoundEffectManager_02108760;
extern Struct_ov004_02171034_2 data_ov004_02171034;
extern Struct_ov004_02170174 data_ov004_02170174;

// USA: OpenTitleMenu_ov004_0216c810
extern "C" ARM int OpenTitleMenu_ov004_0216c810(void* menu) {
    GameState* gameState;
    Struct_ov004_0216c810_2* titleGameState;
    int layout;
    int iconYIndex;
    int gridId;
    Struct_ov004_0216c810_3* object;

    SetMusicVolumeLevel_0209ca70(gMusicManager_02109bf4, 3);
    SetSoundEffectVolumeLevel_0205e9f4(&gSoundEffectManager_02108760, 3);
    data_ov004_02171034.musicVolumeLevel_4_ = 3;
    data_ov004_02171034.soundEffectVolumeLevel_1_ = 3;
    data_ov004_02171034.activeGridId_a_ = 0;
    if (data_ov004_02171034.titleState_3_ != 4) {
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)gMusicManager_02109bf4, 2);
    }
    gameState = GameState::GetInstance();
    GetParty_02010828(gameState);
    layout = 0;
    iconYIndex = 0;
    data_ov004_02171034.isReturningToTitle_2_ = 0;
    FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xb)->flags_c_ |= 8;

    if (data_ov004_02171034.titleState_3_ == 0) {
        FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 1)->flags_c_ |= 8;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0xc9);
        return 0;
    } else if (data_ov004_02171034.titleState_3_ == 1) {
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xc);
        if (object) object->flags_c_ &= ~8;
        layout = 1;
        iconYIndex = 0;
        gridId = 0x12e;
        SetActiveMenuGridAndClearCells_ov004_0216b1c4(menu, gridId);
        data_ov004_02171034.activeGridId_a_ = gridId;
        AddTitleMenuLabels_ov004_0216b498(menu, layout, iconYIndex);
        for (int i = 0; i < 3; i++) {
            SetMenuGridFirstColumnCell_ov004_0216b2c8(menu, gridId, i + 0x32, i);
        }
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x32);
        if (object) {
            object->inline_ov004_0216c810_7(8);
            object->inline_ov004_0216c810_21(8);
        }
        SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(menu, 0x33, 0x96, 0);
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x34);
        if (object) {
            object->inline_ov004_0216c810_7(0xa);
            object->inline_ov004_0216c810_21(0xa);
        }
        titleGameState = (Struct_ov004_0216c810_2*)gameState;
        int savedCursorRow = titleGameState->titleCursorRow_7f73_;
        if (savedCursorRow > 0) {
            Struct_ov004_0216c810_3* gridObject = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x12e);
            Struct_ov004_0216c810_3* grid;
            if (gridObject == 0) {
                grid = 0;
            } else if (func_ov023_021f6f10(gridObject) != 7) {
                grid = 0;
            } else {
                grid = gridObject;
            }
            if (grid) {
                SetMenuGridCursorRow_ov023_021f9ba8(grid, savedCursorRow);
            }
            titleGameState->titleCursorRow_7f73_ = 0;
        }
    } else if (data_ov004_02171034.titleState_3_ == 2) {
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xc);
        if (object) object->flags_c_ &= ~8;
        layout = 2;
        iconYIndex = 0;
        gridId = 0x12d;
        SetActiveMenuGridAndClearCells_ov004_0216b1c4(menu, gridId);
        data_ov004_02171034.activeGridId_a_ = gridId;
        AddTitleMenuLabels_ov004_0216b498(menu, layout, iconYIndex);
        for (int i = 0; i < 2; i++) {
            SetMenuGridFirstColumnCell_ov004_0216b2c8(menu, gridId, i + 0x32, i);
        }
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x32);
        if (object) {
            object->inline_ov004_0216c810_7(5);
            object->inline_ov004_0216c810_21(5);
        }
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x33);
        if (object) {
            object->inline_ov004_0216c810_7(0xa);
            object->inline_ov004_0216c810_21(0xa);
        }
    } else if (data_ov004_02171034.titleState_3_ == 3) {
        layout = 3;
        gridId = 0x12c;
        SetActiveMenuGridAndClearCells_ov004_0216b1c4(menu, gridId);
        data_ov004_02171034.activeGridId_a_ = gridId;
        AddTitleMenuLabels_ov004_0216b498(menu, layout, iconYIndex);
        SetMenuGridFirstColumnCell_ov004_0216b2c8(menu, gridId, 0x32, iconYIndex);
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x32);
        if (object) {
            object->inline_ov004_0216c810_7(8);
            object->inline_ov004_0216c810_21(8);
        }
    } else if (data_ov004_02171034.titleState_3_ == 4) {
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x190);
        return 0;
    } else if (data_ov004_02171034.titleState_3_ == 5) {
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xc);
        if (object) object->flags_c_ &= ~8;
        layout = 1;
        iconYIndex = 0;
        gridId = 0x12e;
        SetActiveMenuGridAndClearCells_ov004_0216b1c4(menu, gridId);
        data_ov004_02171034.activeGridId_a_ = gridId;
        AddTitleMenuLabels_ov004_0216b498(menu, layout, iconYIndex);
        for (int i = 0; i < 3; i++) {
            SetMenuGridFirstColumnCell_ov004_0216b2c8(menu, gridId, i + 0x32, i);
        }
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x32);
        if (object) {
            object->inline_ov004_0216c810_7(0);
            object->inline_ov004_0216c810_21(0);
        }
        SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(menu, 0x33, 0x96, 0);
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x34);
        if (object) {
            object->inline_ov004_0216c810_7(0xa);
            object->inline_ov004_0216c810_21(0xa);
        }
    } else if (data_ov004_02171034.titleState_3_ == 6) {
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        void* objectList = GetMenuObjectList_ov011_021849c8(menu);
        Struct_ov004_0216c810_3* hiddenObject = FindMenuObjectById_ov023_021f6880(objectList, 1);
        if (hiddenObject == 0) return 0;
        if (func_ov023_021f6f10(hiddenObject) != 0xb) return 0;
        hiddenObject->flags_c_ |= 8;
        Struct_ov004_0216c810_3* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 0x192);
        if (stringListObject == 0) return 0;
        if (func_ov023_021f6f10(stringListObject) != 4) return 0;
        struct StringList_02072a68_2* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);
        Struct_ov004_0216c810* messageWindow = GetMessageWindow_020421a0();
        messageWindow->isOpen_998_ = 1;
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68(stringList, 0x5dc), 0, 0xe3);
        messageWindow->hasNextPageMarker_19ca_ = 0;
        messageWindow->isNextPageMarkerVisible_19af_ = 0;
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        return 0;
    } else if (data_ov004_02171034.titleState_3_ == 7) {
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x258);
        return 0;
    }

    RequestMenuGridRefresh_ov011_02184ad8((struct Menu_ov004_0216b7bc*)menu);
    int characterDataOffset;
    void* window = FindMenuWindowById_ov004_0216ae9c(menu, 0xd2);
    func_ov023_021f8120(window);
    characterDataOffset = 0x60;
    unsigned char language = func_0200fb08((struct Struct_02000c9c_8*)GameState::GetInstance());
    Struct_ov004_02170174 windowWidths = data_ov004_02170174;
    int width;
    switch (layout) {
    case 0:
        DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 1, 1, 0x12, 5, 0, 1, 0);
        characterDataOffset += 0xb40;
        break;
    case 1:
        switch (iconYIndex) {
        case 0:
            width = windowWidths.unknown_0_[language];
            DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 1, 1, width, 6, 0, 1, 0);
            characterDataOffset += width * 0xc0;
            break;
        default:
            width = windowWidths.unknown_0_[language];
            DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 1, 1, width, 6, 0, 1, 0);
            characterDataOffset += width * 0xc0;
            break;
        }
        break;
    case 2:
        width = windowWidths.unknown_0_[language];
        DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 1, 1, width, 5, 0, 1, 0);
        characterDataOffset += width * 0xa0;
        break;
    case 3:
        DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 1, 1, 0xc, 3, 0, 1, 0);
        characterDataOffset += 0xb40;
        break;
    }
    data_ov004_02171034.characterDataOffset_c_ = characterDataOffset;
    RequestMenuGridRefresh_ov011_02184ad8((struct Menu_ov004_0216b7bc*)menu);
    if (layout == 1 && data_ov004_02171034.titleState_3_ != 5) {
        ShowAdventureLog_ov004_0216ba70(menu);
    }
    return 0;
}
