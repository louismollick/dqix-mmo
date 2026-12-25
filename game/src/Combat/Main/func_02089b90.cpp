#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_02089b90_2 {
    unsigned short itemIds_0_[10];
};

struct Struct_02089b90_3 {
    unsigned char levels_0_[13];
};

struct Struct_02089b90_4 {
    signed char id_0_;
    int pName_4_;
    unsigned char gender_8_;
    short unknown_a_;
    int unknown_c_;
    unsigned char skinColor_10_;
    unsigned char hairColor_11_;
    unsigned char eyeColor_12_;
    float unknown_14_;
    float unknown_18_;
    struct Struct_02089b90_2 equipmentItemIds_1c_;
    struct Struct_02089b90_3 levels_30_;
    unsigned char vocation_3d_;
    unsigned char color_3e_;
    unsigned char specialPresetNumber_3f_;
};

struct Struct_02089b90_5 {
    struct Struct_02089b90_4* pEntries_0_;
    short count_4_;
    short capacity_6_;
    short version_8_;
};

extern "C" void AppendPresetEntry_02089edc(struct Struct_02089b90_5* table, struct Struct_02089b90_4* entry);

struct PresetScriptContext_02108efc_4 {
    struct Struct_02089b90_5* pPresetTable_0_;
    int unknown_4_;
    int unknown_8_;
    SafeAllocator* pAllocator_c_;
};
extern struct PresetScriptContext_02108efc_4 gPresetScriptContext_02108efc;

extern int gPresetWidthScales_020e8c58[5][5][2];
extern int gPresetHeightScales_020e8c5c[5][5][2];

struct Struct_02089b90 {
    int unknown_0_;
    void* unknown_4_;
};

extern "C" int func_020d2ff0(const char* arg0);
extern "C" float _fflt(int arg0);
extern "C" float _fdiv(float arg0, float arg1);

// USA: RunAppendPresetEntryCommand_02089b90
extern "C" ARM int RunAppendPresetEntryCommand_02089b90(struct Struct_02089b90* params) {
    struct Struct_02089b90_4 entry;
    char* name;
    int i;
    int bodyType;
    struct Struct_02089b90* recordParams;
    entry.id_0_ = -1;
    entry.pName_4_ = 0;
    entry.gender_8_ = 0;
    entry.unknown_a_ = 0;
    entry.unknown_c_ = 0;
    entry.skinColor_10_ = 0;
    entry.hairColor_11_ = 0;
    entry.eyeColor_12_ = 0;
    entry.unknown_14_ = 1.0f;
    entry.unknown_18_ = 1.0f;
    memset(&entry.equipmentItemIds_1c_, -1, sizeof(entry.equipmentItemIds_1c_));
    memset(&entry.levels_30_, -1, sizeof(entry.levels_30_));
    entry.vocation_3d_ = 0;
    entry.color_3e_ = 0;
    entry.specialPresetNumber_3f_ = 0;
    if (gPresetScriptContext_02108efc.pPresetTable_0_->version_8_ == 1) {
        entry.id_0_ = (signed char)((Script::Parameter*)&params[0])->ToInt();
        name = (char*)(void*)((Script::Parameter*)&params[1])->ToString();
        if (name != 0) {
            int nameLength = func_020d2ff0(name);
            entry.pName_4_ = (int)gPresetScriptContext_02108efc.pAllocator_c_->Allocate(nameLength + 1);
            memset((void*)entry.pName_4_, 0, nameLength + 1);
            memcpy((void*)entry.pName_4_, name, nameLength);
        }
        entry.gender_8_ = (unsigned char)((Script::Parameter*)&params[2])->ToInt();
        entry.unknown_a_ = (short)((Script::Parameter*)&params[3])->ToInt();
        entry.unknown_c_ = ((Script::Parameter*)&params[4])->ToInt();
        entry.skinColor_10_ = (unsigned char)((Script::Parameter*)&params[5])->ToInt();
        entry.hairColor_11_ = (unsigned char)((Script::Parameter*)&params[6])->ToInt();
        entry.eyeColor_12_ = (unsigned char)((Script::Parameter*)&params[7])->ToInt();
        recordParams = params;
        params += 9;
        bodyType = ((Script::Parameter*)&recordParams[8])->ToInt();
        if (bodyType >= 0 && bodyType <= 5) {
            entry.unknown_14_ = _fdiv(_fflt(gPresetWidthScales_020e8c58[entry.gender_8_][bodyType][0]), 4096.0f);
            entry.unknown_18_ = _fdiv(_fflt(gPresetHeightScales_020e8c5c[entry.gender_8_][bodyType][0]), 4096.0f);
        }
        for (i = 0; i < 10; i++) {
            entry.equipmentItemIds_1c_.itemIds_0_[i] = (short)((Script::Parameter*)params)->ToInt();
            params++;
        }
        for (i = 0; i < 13; i++) {
            entry.levels_30_.levels_0_[i] = (unsigned char)((Script::Parameter*)params)->ToInt();
            params++;
        }
        entry.vocation_3d_ = (unsigned char)((Script::Parameter*)&params[0])->ToInt();
        entry.color_3e_ = (unsigned char)((Script::Parameter*)&params[1])->ToInt();
        entry.specialPresetNumber_3f_ = (unsigned char)((Script::Parameter*)&params[2])->ToInt();
    }
    AppendPresetEntry_02089edc(gPresetScriptContext_02108efc.pPresetTable_0_, &entry);
    return 1;
}
