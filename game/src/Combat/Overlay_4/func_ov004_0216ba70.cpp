#if !defined(jpn)
#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"

typedef Vector3i Type_ov004_0216ba70;

class Struct_ov004_0216ba70 {
public:
    virtual void inline_ov004_0216ba70_19(); virtual void inline_ov004_0216ba70_20(); virtual void inline_ov004_0216ba70_21(); virtual void inline_ov004_0216ba70_22();
    virtual void inline_ov004_0216ba70_23(); virtual void inline_ov004_0216ba70_24(); virtual void inline_ov004_0216ba70_25();
    virtual void inline_ov004_0216ba70_26(Type_ov004_0216ba70* arg0);
    virtual Type_ov004_0216ba70 inline_ov004_0216ba70_29();
    virtual void inline_ov004_0216ba70_31(); virtual void inline_ov004_0216ba70_33(); virtual void inline_ov004_0216ba70_37();
    virtual void inline_ov004_0216ba70_39(); virtual void inline_ov004_0216ba70_40(); virtual void inline_ov004_0216ba70_41(); virtual void inline_ov004_0216ba70_42();
    virtual void inline_ov004_0216ba70_43(); virtual void inline_ov004_0216ba70_44(); virtual void inline_ov004_0216ba70_45(); virtual void inline_ov004_0216ba70_46();
    virtual void inline_ov004_0216ba70_47(); virtual void inline_ov004_0216ba70_48(); virtual void inline_ov004_0216ba70_49(); virtual void inline_ov004_0216ba70_50();
    virtual void inline_ov004_0216ba70_51(); virtual void inline_ov004_0216ba70_52(); virtual void inline_ov004_0216ba70_53(); virtual void inline_ov004_0216ba70_54();
    virtual void inline_ov004_0216ba70_55(); virtual void inline_ov004_0216ba70_56(); virtual void inline_ov004_0216ba70_57(); virtual void inline_ov004_0216ba70_58();
    virtual void inline_ov004_0216ba70_59(); virtual void inline_ov004_0216ba70_60(); virtual void inline_ov004_0216ba70_61(); virtual void inline_ov004_0216ba70_62();
    virtual void inline_ov004_0216ba70_63(); virtual void inline_ov004_0216ba70_64(); virtual void inline_ov004_0216ba70_65(); virtual void inline_ov004_0216ba70();
    virtual void inline_ov004_0216ba70_2(); virtual void inline_ov004_0216ba70_3(); virtual void inline_ov004_0216ba70_4(); virtual void inline_ov004_0216ba70_5();
    virtual void inline_ov004_0216ba70_6(); virtual void inline_ov004_0216ba70_7(); virtual void inline_ov004_0216ba70_8(); virtual void inline_ov004_0216ba70_9();
    virtual void inline_ov004_0216ba70_10(); virtual void inline_ov004_0216ba70_11(); virtual void inline_ov004_0216ba70_12(); virtual void inline_ov004_0216ba70_13();
    virtual void inline_ov004_0216ba70_14(); virtual void inline_ov004_0216ba70_15();
    virtual void inline_ov004_0216ba70_16(int arg0);
    virtual void inline_ov004_0216ba70_17();
    virtual void inline_ov004_0216ba70_18(int arg0);
    char unknown_4_[0x1c];
    void* pText_20_;
};

struct Struct_ov004_0216ba70_2 {
    char unknown_0_[0x30];
    unsigned char vocation_30_;
    unsigned char revocationCount_31_;
    unsigned short level_32_;
};

struct Struct_ov004_0216ba70_3 {
    Struct_ov004_0216ba70_2 members_0_[4];
    int returnZoneId_d0_;
    unsigned char memberCount_d4_;
    unsigned char hasTitleStar_d5_;
    unsigned char storyChapter_d6_;
    unsigned char isStartingInEvent_d7_;
};

struct Struct_ov004_0216ba70_4 {
    char unknown_0_[0x4000];
    Struct_ov004_0216ba70_3 saveSummary_4000_;
};

struct Struct_ov004_0216ba70_5 {
    char unknown_0_[0x3e80];
    Struct_ov004_0216ba70_4 unknown_3e80_;
};

struct Struct_ov004_02171034 {
    char unknown_0_[6];
    unsigned char unknown_6_;
    unsigned char unknown_7_;
    unsigned short unknown_8_;
    char unknown_a_[2];
    int unknown_c_;
};

struct Struct_02000c9c_8;
extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8* arg0);
struct Menu_ov004_0216b7bc;
extern "C" void RequestMenuGridRefresh_ov011_02184ad8(struct Menu_ov004_0216b7bc* menu);
extern "C" void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id);

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" Struct_ov004_0216ba70* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" void func_ov023_021f8120(void* arg0);
extern "C" void DrawMenuWindow_ov023_021f7eb8(void* window, void* menu, int characterDataOffset, int x, int y, int width, int height, int palette, int isTransparent, int isFrameless);

extern "C" void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId,
    int stringId, int x, int y, int fontSize, unsigned char isEnabled);
extern "C" void AddMenuNumberLabel_ov004_0216b06c(void* menu, int id, int heapId, int windowId, int x, int y, int fontSize, int digitCount, unsigned char isZeroPadded);
extern "C" void AddMenuFilledRect_ov004_0216b120(void* menu, int id, int heapId, int windowId, int x, int y, int width, int height);
extern "C" int func_ov004_0216aed0(void* arg0, int arg1, int arg2, int arg3);
extern "C" int GetMenuTextLabelWidth_ov004_0216af24(void* menu, short id);

extern Struct_ov004_02171034 data_ov004_02171034;

static inline Struct_ov004_0216ba70_3* inline_ov004_0216ba70_27(GameState* arg0) {
    return &((Struct_ov004_0216ba70_5*)arg0)->unknown_3e80_.saveSummary_4000_;
}
struct Struct_ov004_0217017a { short y_0_; short height_2_; };
extern Struct_ov004_0217017a data_ov004_0217017a[];

static inline void inline_ov004_0216ba70_28(Struct_ov004_0216ba70* arg0, int arg1) {
    const Type_ov004_0216ba70& var0 = arg0->inline_ov004_0216ba70_29();
    Type_ov004_0216ba70 var1;
    *(Vector3i*)((int*)&var1) = *(Vector3i const*)((int*)&var0);
    var1.x = arg1;
    arg0->inline_ov004_0216ba70_26(&var1);
}

static inline void inline_ov004_0216ba70_30(Struct_ov004_0216ba70* arg0, Type_ov004_0216ba70 arg1, int arg2) {
    arg1.x = arg1.x + arg2;
    arg0->inline_ov004_0216ba70_26(&arg1);
}

static inline void inline_ov004_0216ba70_32(void* arg0, Struct_ov004_0216ba70* arg1, Type_ov004_0216ba70 arg2) {
    inline_ov004_0216ba70_30(arg1, arg2, 0x4000);
    AddMenuTextLabel_ov004_0216afb0(arg0, 0x5a, 2, 0xd3, 31, 60, 5, 8, 1);
}

static inline Type_ov004_0216ba70 inline_ov004_0216ba70_34(const Type_ov004_0216ba70& arg0) {
    Type_ov004_0216ba70 var0 = arg0;
    return var0;
}

static inline Type_ov004_0216ba70 inline_ov004_0216ba70_35(const Type_ov004_0216ba70& arg0) {
    Type_ov004_0216ba70 var0 = inline_ov004_0216ba70_34(arg0);
    return var0;
}

static inline Type_ov004_0216ba70 inline_ov004_0216ba70_36(const Type_ov004_0216ba70& arg0) {
    return inline_ov004_0216ba70_35(arg0);
}

static inline void inline_ov004_0216ba70_38(void* arg0, Struct_ov004_0216ba70* arg1, const Type_ov004_0216ba70& arg2) {
    Type_ov004_0216ba70 var0 = inline_ov004_0216ba70_36(arg2);
    inline_ov004_0216ba70_32(arg0, arg1, var0);
    Struct_ov004_0216ba70* var1 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0x5a);
    if (var1) {
        var1->inline_ov004_0216ba70_16(0xd);
        inline_ov004_0216ba70_30(var1, var0, -0x5000);
    }
}

static inline void inline_ov004_0216ba70_66(void* arg0, Struct_ov004_0216ba70* arg1) {
    inline_ov004_0216ba70_38(arg0, arg1, arg1->inline_ov004_0216ba70_29());
}

static inline void inline_ov004_0216ba70_67(void* arg0) {
    inline_ov004_0216ba70_66(arg0, FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0x37));
}

// USA: ShowAdventureLog_ov004_0216ba70
extern "C" ARM int ShowAdventureLog_ov004_0216ba70(void* menu) {
    int memberCount;
    int i;
    int titleWidth;
    int yOffset;
    Struct_ov004_0216ba70_3* saveSummary;
    GameState* gameState;
    Struct_ov004_0216ba70_3* titleSummary;
    Type_ov004_0216ba70 revocationPosition;

    saveSummary = &((Struct_ov004_0216ba70_5*)GameState::GetInstance())->unknown_3e80_.saveSummary_4000_;
    memberCount = saveSummary->memberCount_d4_;

    gameState = GameState::GetInstance();
    titleSummary = inline_ov004_0216ba70_27(gameState);

    AddMenuTextLabel_ov004_0216afb0(menu, 0x37, 2, 0xd3, 6, 0x46, 4, 0xa, 1);

    titleWidth = GetMenuTextLabelWidth_ov004_0216af24(menu, 0x37);

    Struct_ov004_0216ba70* titleLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x37);
    if (titleLabel) {
        inline_ov004_0216ba70_28(titleLabel, ((0xd0 - titleWidth) >> 1) << 12);
    }

    if (titleSummary->hasTitleStar_d5_ != 0) {
        inline_ov004_0216ba70_67(menu);
    }

    AddMenuFilledRect_ov004_0216b120(menu, 0x28, 2, 0xd3, 2, 0x10, 0xcb, 1);

    {
    int languageXOffset = 0;
    if (func_0200fb08((struct Struct_02000c9c_8*)gameState) == 4 ||
        func_0200fb08((struct Struct_02000c9c_8*)gameState) == 2) {
        languageXOffset = 2;
    }
    yOffset = 0;

    AddMenuTextLabel_ov004_0216afb0(menu, 0x38, 2, 0xd3, 0x3e7, 7, yOffset + 0x13, 0xa, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x39, 2, 0xd3, 0x3e7, 0x57, yOffset + 0x13, 0xa, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x3a, 2, 0xd3, 0x15, 0xa8 - languageXOffset, yOffset + 0x13, 0xa, 1);

    Struct_ov004_0216ba70* firstLevelCaption = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x3a);
    if (firstLevelCaption) {
        firstLevelCaption->pText_20_ = (void*)((int)GetGameString((eGameString)(0x3f3)));
    }

    AddMenuTextLabel_ov004_0216afb0(menu, 0x47, 2, 0xd3, 0x3e7, 0xa1, yOffset + 0x13, 8, 1);
    AddMenuNumberLabel_ov004_0216b06c(menu, 0x96, 2, 0xd3, 0xbe, yOffset + 0x13, 8, 2, 0);

    yOffset += 0xc;
    if (memberCount > 1) {
        switch (memberCount) {
        case 2: yOffset += 2; break;
        case 3: yOffset += 1; break;
        }

        int emptyStringId = 0x3f3 - 0xc;
        for (i = 1; i < memberCount; i++) {
            int labelIdOffset = i + i * 2;
            AddMenuTextLabel_ov004_0216afb0(menu, labelIdOffset + 0x38, 2, 0xd3, emptyStringId, 7, yOffset + 0x13, 0xa, 1);
            AddMenuTextLabel_ov004_0216afb0(menu, labelIdOffset + 0x39, 2, 0xd3, emptyStringId, 0x57, yOffset + 0x13, 0xa, 1);
            AddMenuTextLabel_ov004_0216afb0(menu, labelIdOffset + 0x3a, 2, 0xd3, 0x15, 0xa8 - languageXOffset, yOffset + 0x13, 0xa, 1);

            Struct_ov004_0216ba70* levelCaption = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), labelIdOffset + 0x3a);
            if (levelCaption) {
                levelCaption->pText_20_ = (void*)((int)GetGameString((eGameString)(0x3f3)));
            }

            AddMenuTextLabel_ov004_0216afb0(menu, i + 0x47, 2, 0xd3, emptyStringId, 0xa1, yOffset + 0x13, 8, 1);
            AddMenuNumberLabel_ov004_0216b06c(menu, i + 0x96, 2, 0xd3, 0xbe, yOffset + 0x13, 8, 2, 0);

            yOffset += 0xc;
        }
        if (memberCount == 4) yOffset -= 1;
    }

    AddMenuFilledRect_ov004_0216b120(menu, 0x29, 2, 0xd3, 2, yOffset + 0x14, 0xcb, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x44, 2, 0xd3, 0x13, 7, yOffset + 0x17, 0xa, 1);

    if (data_ov004_02171034.unknown_8_ != 0) {
        AddMenuNumberLabel_ov004_0216b06c(menu, 0x9a, 2, 0xd3, 0x92, yOffset + 0x18, 8, 4, 0);
        AddMenuTextLabel_ov004_0216afb0(menu, 0x4f, 2, 0xd3, 0x34, 0x98, yOffset + 0x18, 0xa, 1);
    }
    AddMenuNumberLabel_ov004_0216b06c(menu, 0x9b, 2, 0xd3, 0xa8, yOffset + 0x18, 8, 2, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x50, 2, 0xd3, 0x34, 0xad, yOffset + 0x18, 0xa, 1);
    AddMenuNumberLabel_ov004_0216b06c(menu, 0x9c, 2, 0xd3, 0xbd, yOffset + 0x18, 8, 2, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x45, 2, 0xd3, 0x14, 7, yOffset + 0x22, 0xa, 1);
    AddMenuTextLabel_ov004_0216afb0(menu, 0x46, 2, 0xd3, 0x3e7, 0xbd, yOffset + 0x22, 0xa, 1);
    }

    for (int j = 0; j < memberCount; j++) {
        void* objectList = GetMenuObjectList_ov011_021849c8(menu);
        Struct_ov004_0216ba70* nameLabel = FindMenuObjectById_ov023_021f6880(objectList, j * 3 + 0x38);
        if (nameLabel) {
            nameLabel->pText_20_ = &saveSummary->members_0_[j];
        }

        int vocation = saveSummary->members_0_[j].vocation_30_;
        if (vocation >= 0 && vocation < 0xd) {
            int vocationStringId = 0x3e7;
            if (vocation != 0) vocationStringId = (short)(vocation + 6);
            unsigned char storyChapter = inline_ov004_0216ba70_27(GameState::GetInstance())->storyChapter_d6_;
            if (storyChapter == 1) vocationStringId = 0x46;
            func_ov004_0216aed0(menu, j * 3 + 0x39, vocationStringId, 0);
        }

        int revocationCount = saveSummary->members_0_[j].revocationCount_31_;
        if (revocationCount >= 0 && revocationCount <= 0xa) {
            int revocationStringId = 0x3e7;
            if (revocationCount != 0) revocationStringId = (short)(revocationCount + 0x15);
            func_ov004_0216aed0(menu, j + 0x47, revocationStringId, 0);
        }

        int vocationLabelId = (unsigned int)j * 3 + 0x39;
        int vocationWidth = GetMenuTextLabelWidth_ov004_0216af24(menu, vocationLabelId);
        Struct_ov004_0216ba70* vocationLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), vocationLabelId);
        if (vocationLabel) {
            const Type_ov004_0216ba70& vocationPosition = vocationLabel->inline_ov004_0216ba70_29();
            *(Vector3i*)((int*)&revocationPosition) = *(Vector3i const*)((int*)&vocationPosition);
            revocationPosition.x = revocationPosition.x + ((vocationWidth + 2) << 12);

            Struct_ov004_0216ba70* revocationLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), j + 0x47);
            if (revocationLabel) {
                revocationLabel->inline_ov004_0216ba70_26(&revocationPosition);
                unsigned char colorRevocationCount = saveSummary->members_0_[j].revocationCount_31_;
                if (colorRevocationCount == 0xa) {
                    revocationLabel->inline_ov004_0216ba70_16(0xd);
                } else if (colorRevocationCount != 0) {
                    revocationLabel->inline_ov004_0216ba70_16(5);
                }
            }
        }

        unsigned short level = saveSummary->members_0_[j].level_32_;
        Struct_ov004_0216ba70* levelNumber = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), j + 0x96);
        if (levelNumber) {
            levelNumber->inline_ov004_0216ba70_18(level);
        }
    }

    int returnZoneId = saveSummary->returnZoneId_d0_;
    int locationIndex = 0;
    if (returnZoneId >= 1100 && returnZoneId < 1200) locationIndex = 1;
    else if (returnZoneId >= 100 && returnZoneId < 200) locationIndex = 2;
    else if (returnZoneId >= 1200 && returnZoneId < 1300) locationIndex = 3;
    else if (returnZoneId >= 1300 && returnZoneId < 1400) locationIndex = 4;
    else if (returnZoneId >= 4200 && returnZoneId < 4300) locationIndex = 5;
    else if (returnZoneId >= 1500 && returnZoneId < 1600) locationIndex = 6;
    else if (returnZoneId >= 5800 && returnZoneId < 5900) locationIndex = 7;
    else if (returnZoneId >= 1800 && returnZoneId < 1900) locationIndex = 8;
    else if (returnZoneId >= 1900 && returnZoneId < 2000) locationIndex = 9;
    else if (returnZoneId >= 200 && returnZoneId < 300) locationIndex = 0xa;
    else if (returnZoneId >= 2100 && returnZoneId < 2200) locationIndex = 0xb;
    else if (returnZoneId >= 2000 && returnZoneId < 2100) locationIndex = 0xc;
    else if (returnZoneId >= 2200 && returnZoneId < 2300) locationIndex = 0xd;
    else if (returnZoneId >= 2300 && returnZoneId < 2400) locationIndex = 0xe;
    else if (returnZoneId >= 5700 && returnZoneId < 5800) locationIndex = 0xf;
    else if (returnZoneId >= 400 && returnZoneId < 500) locationIndex = 0x10;

    int locationStringId = -1;
    switch (locationIndex) {
    case 0: locationStringId = 0x24; break;
    case 1: locationStringId = 0x25; break;
    case 2: locationStringId = 0x26; break;
    case 3: locationStringId = 0x27; break;
    case 4: locationStringId = 0x28; break;
    case 5: locationStringId = 0x29; break;
    case 6: locationStringId = 0x2a; break;
    case 7: locationStringId = 0x2b; break;
    case 8: locationStringId = 0x2c; break;
    case 9: locationStringId = 0x2d; break;
    case 0xa: locationStringId = 0x2e; break;
    case 0xb: locationStringId = 0x2f; break;
    case 0xc: locationStringId = 0x30; break;
    case 0xd: locationStringId = 0x31; break;
    case 0xe: locationStringId = 0x32; break;
    case 0xf: locationStringId = 0x33; break;
    case 0x10: locationStringId = 0x47; break;
    }

    if (inline_ov004_0216ba70_27(GameState::GetInstance())->isStartingInEvent_d7_ != 0) {
        locationStringId = 0x2bc;
    }
    if (locationStringId >= 0) {
        func_ov004_0216aed0(menu, 0x46, locationStringId, 1);
    }

    unsigned char playSeconds;
    unsigned char playMinutes;
    unsigned short playHours;
    playHours = data_ov004_02171034.unknown_8_;
    playSeconds = data_ov004_02171034.unknown_6_;
    playMinutes = data_ov004_02171034.unknown_7_;
    if (playHours != 0) {
        Struct_ov004_0216ba70* hoursNumber = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x9a);
        if (hoursNumber) hoursNumber->inline_ov004_0216ba70_18(playHours);
    }
    Struct_ov004_0216ba70* minutesNumber = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x9b);
    if (minutesNumber) minutesNumber->inline_ov004_0216ba70_18(playMinutes);
    Struct_ov004_0216ba70* secondsNumber = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x9c);
    if (secondsNumber) secondsNumber->inline_ov004_0216ba70_18(playSeconds);

    void* window = FindMenuWindowById_ov004_0216ae9c(menu, 0xd3);
    func_ov023_021f8120(window);

    int characterDataOffset = data_ov004_02171034.unknown_c_;
    if (memberCount >= 1 && memberCount <= 4) {
        Struct_ov004_0217017a* windowSpan = &data_ov004_0217017a[memberCount - 1];
        DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 6, windowSpan->y_0_, 0x1a, windowSpan->height_2_, 0, 1, 0);
    }

    RequestMenuGridRefresh_ov011_02184ad8((struct Menu_ov004_0216b7bc*)menu);
    return 0;
}
#endif
