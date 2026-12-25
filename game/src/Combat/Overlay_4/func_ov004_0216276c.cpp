#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

class Struct_ov004_0216276c_2 {
public:
    virtual void inline_ov004_0216276c_19(); virtual void inline_ov004_0216276c_20(); virtual void inline_ov004_0216276c_21(); virtual void inline_ov004_0216276c_22();
    virtual void inline_ov004_0216276c_23(); virtual void inline_ov004_0216276c_24(); virtual void inline_ov004_0216276c_25();
    virtual void inline_ov004_0216276c_26(const Vector3i&);
    virtual Vector3i inline_ov004_0216276c_27();
    virtual void inline_ov004_0216276c_28(); virtual void inline_ov004_0216276c_29(); virtual void inline_ov004_0216276c_30(); virtual void inline_ov004_0216276c_31();
    virtual void inline_ov004_0216276c_32(); virtual void inline_ov004_0216276c_33(); virtual void inline_ov004_0216276c_34(); virtual void inline_ov004_0216276c_35();
    virtual void inline_ov004_0216276c_36(); virtual void inline_ov004_0216276c_37(); virtual void inline_ov004_0216276c_38(); virtual void inline_ov004_0216276c_39();
    virtual void inline_ov004_0216276c_40(); virtual void inline_ov004_0216276c_41(); virtual void inline_ov004_0216276c_42(); virtual void inline_ov004_0216276c_43();
    virtual void inline_ov004_0216276c_44(); virtual void inline_ov004_0216276c_45(); virtual void inline_ov004_0216276c_46(); virtual void inline_ov004_0216276c_47();
    virtual void inline_ov004_0216276c_48(); virtual void inline_ov004_0216276c_49(); virtual void inline_ov004_0216276c_50(); virtual void inline_ov004_0216276c_51();
    virtual void inline_ov004_0216276c_52(); virtual void inline_ov004_0216276c_53(); virtual void inline_ov004_0216276c_54(); virtual void inline_ov004_0216276c_55();
    virtual void inline_ov004_0216276c_56(); virtual void inline_ov004_0216276c_57(); virtual void inline_ov004_0216276c(); virtual void inline_ov004_0216276c_2();
    virtual void inline_ov004_0216276c_3(); virtual void inline_ov004_0216276c_4(); virtual void inline_ov004_0216276c_5(); virtual void inline_ov004_0216276c_6();
    virtual void inline_ov004_0216276c_7(); virtual void inline_ov004_0216276c_8(); virtual void inline_ov004_0216276c_9(); virtual void inline_ov004_0216276c_10();
    virtual void inline_ov004_0216276c_11(); virtual void inline_ov004_0216276c_12(); virtual void inline_ov004_0216276c_13(); virtual void inline_ov004_0216276c_14();
    virtual void inline_ov004_0216276c_15(); virtual void inline_ov004_0216276c_16(int); virtual void inline_ov004_0216276c_17();
    virtual void inline_ov004_0216276c_18(int);
    char unknown_4_[8];
    unsigned char flags_c_;
    char unknown_d_[0x2b];
    short stringId_38_;
};
struct Struct_ov004_0216276c {
    char unknown_0_[0x16c];
    unsigned short levels_16c_[13];
    unsigned char revocationCounts_186_[13];
};
struct Struct_ov004_021707e8_6 {
#if defined(jpn)
    char unknown_0_[6]; unsigned char categoryEntryId_7_; char unknown_7_[0x15];
#else
    char unknown1_0_[7]; unsigned char categoryEntryId_7_; char unknown_8_[0x14];
#endif
    int memberIndex_1c_;
};
extern Struct_ov004_021707e8_6 data_ov004_021707e8;
#if defined(jpn)
extern int data_ov004_021705c4[];
extern unsigned char data_ov004_021710d5[];
#else
extern int data_ov004_0216fe5c[];
extern unsigned char data_ov004_02170845[];
#endif
extern "C" Struct_ov004_0216276c* func_02053c6c(unsigned char*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void CenterMenuTextLabel_ov004_0215e574(void*, int, int, int, int);
extern "C" Struct_ov004_0216276c_2* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov004_0215eb20(void*, int);
extern "C" int HasHaloObject_ov004_0215e460();
extern "C" void SetMenuTextLabelStringId_ov004_0215e49c(void*, int, int);
extern "C" int GetMenuTextLabelWidth_ov004_0215e4e8(void*, short);
extern "C" Struct_ov004_0216276c_2* FindMenuObject_ov004_0215e47c(void*, int);

// USA: ShowVocationLevels_ov004_0216276c
extern "C" ARM int ShowVocationLevels_ov004_0216276c(void* menu) {
    data_ov004_021707e8.categoryEntryId_7_ = 0x68;
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), data_ov004_021707e8.memberIndex_1c_);
    if (!member) return 0;
    Struct_ov004_0216276c* memberData = func_02053c6c(((unsigned char*)(member)));
    if (!memberData) return 0;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
#if !defined(jpn)
    CenterMenuTextLabel_ov004_0215e574(menu, 12, 255, 0, 0);
#endif
    unsigned char hiddenRow = 0;
    while (hiddenRow < 12) {
        Struct_ov004_0216276c_2* hiddenObject = FindMenuObjectById_ov023_021f6880(objectList, hiddenRow + 0x51);
        if (!hiddenObject) { ++hiddenRow; continue; }
        hiddenObject->flags_c_ |= 8;
        hiddenObject = FindMenuObjectById_ov023_021f6880(objectList, hiddenRow + 13);
        if (!hiddenObject) { ++hiddenRow; continue; }
        hiddenObject->flags_c_ |= 8;
        hiddenObject = FindMenuObjectById_ov023_021f6880(objectList, hiddenRow + 25);
        if (!hiddenObject) { ++hiddenRow; continue; }
        hiddenObject->flags_c_ |= 8;
        hiddenObject = FindMenuObjectById_ov023_021f6880(objectList, hiddenRow + 38);
        if (!hiddenObject) { ++hiddenRow; continue; }
        hiddenObject->flags_c_ |= 8;
        ++hiddenRow;
    }
    unsigned char shownRow = 0;
#if defined(jpn)
    int* vocations = data_ov004_021705c4;
    unsigned char* unlockedVocationFlags = data_ov004_021710d5;
#else
    int* vocations = data_ov004_0216fe5c;
    unsigned char* unlockedVocationFlags = data_ov004_02170845;
#endif
    for (int i = 0; i < 12; ++i) {
        int vocationOrderIndex = i + 1;
        if (!func_ov004_0215eb20(member, vocations[vocationOrderIndex]) || !unlockedVocationFlags[vocationOrderIndex]) continue;
        Struct_ov004_0216276c_2* rowObject = FindMenuObjectById_ov023_021f6880(objectList, shownRow + 13);
        if (!rowObject) continue;
        rowObject->flags_c_ &= ~8;
        rowObject = FindMenuObjectById_ov023_021f6880(objectList, shownRow + 25);
        if (!rowObject) continue;
        rowObject->flags_c_ &= ~8;
        if (HasHaloObject_ov004_0215e460())
            SetMenuTextLabelStringId_ov004_0215e49c(menu, shownRow + 13, 4);
        else
            SetMenuTextLabelStringId_ov004_0215e49c(menu, shownRow + 13, vocations[vocationOrderIndex] + 4);
        SetMenuTextLabelStringId_ov004_0215e49c(menu, shownRow + 25, 0x1f1);
        rowObject = FindMenuObjectById_ov023_021f6880(objectList, shownRow + 0x51);
        if (!rowObject) continue;
        int vocation = vocations[i + 1];
        rowObject->inline_ov004_0216276c_18(memberData->levels_16c_[vocation]);
        rowObject->flags_c_ &= ~8;
        unsigned char revocationCount = memberData->revocationCounts_186_[vocation];
        if (revocationCount != 0) {
            rowObject = FindMenuObjectById_ov023_021f6880(objectList, shownRow + 38);
            if (!rowObject) continue;
            rowObject->flags_c_ &= ~8;
            int nameObjectId = 13;
            nameObjectId += shownRow;
            int nameWidth = GetMenuTextLabelWidth_ov004_0215e4e8(menu, static_cast<short>(nameObjectId));
            rowObject = FindMenuObject_ov004_0215e47c(menu, nameObjectId);
            if (rowObject) {
                Vector3i revocationPosition;
                const Vector3i& namePosition = rowObject->inline_ov004_0216276c_27();
                revocationPosition = namePosition;
                revocationPosition.x += (nameWidth + 2) << 12;
#if defined(jpn)
                revocationPosition.y += 0x2000;
#endif
                rowObject = FindMenuObject_ov004_0215e47c(menu, shownRow + 38);
                if (rowObject) {
                    rowObject->inline_ov004_0216276c_26(revocationPosition);
                    rowObject->stringId_38_ = revocationCount + 0x1d3;
                    if (revocationCount == 10) rowObject->inline_ov004_0216276c_16(13);
                    else rowObject->inline_ov004_0216276c_16(5);
                }
            }
        }
        ++shownRow;
    }
    return 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
