#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
enum { Enum_ov004_0216033c_7=6,Enum_ov004_0216033c_11=8,Enum_ov004_0216033c_6=4,Enum_ov004_0216033c_8=7,Enum_ov004_0216033c_336=0x144,Enum_ov004_0216033c_2128=0x7b8 };
#else
enum { Enum_ov004_0216033c_7=7,Enum_ov004_0216033c_11=0xb,Enum_ov004_0216033c_6=6,Enum_ov004_0216033c_8=8,Enum_ov004_0216033c_336=0x150,Enum_ov004_0216033c_2128=0x850 };
#endif

extern "C" void SetAttributesPageNumbers_ov004_0215f6f4(void* menu, short page, short pageCount, int isGreyedOut);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" int GetSkillStrengthBonus_02085fb4(unsigned char* memberData);
extern "C" int GetSkillAgilityBonus_02086020(unsigned char* memberData);
extern "C" int GetSkillResilienceBonus_0208608c(unsigned char* memberData);
extern "C" int GetSkillDeftnessBonus_020860f8(unsigned char* memberData);
extern "C" int GetSkillCharmBonus_02086164(unsigned char* memberData);
extern "C" int GetSkillMagicalMendingBonus_020861d0(unsigned char* memberData);
extern "C" int GetSkillMagicalMightBonus_0208623c(unsigned char* memberData);
extern "C" int GetSkillMaxHPBonus_020862a8(unsigned char* memberData);
extern "C" int GetSkillMaxMPBonus_02086314(unsigned char* memberData);
extern "C" void SetMenuTextLabelStringId_ov004_0215e49c(void*, int, int);
extern "C" extern int func_ov023_021f6f10(void* arg0);
extern "C" int HasHaloObject_ov004_0215e460(void);
extern "C" int GetMenuTextLabelWidth_ov004_0215e4e8(void* menu, int id);
extern "C" int GetVocationSkill_020dd11c(unsigned int vocation, unsigned int index);

typedef Vector3i Type_02000c9c_18;
class Struct_ov004_0215fdfc_4 {
public:
    virtual void inline_ov004_0215fdfc(); virtual void inline_ov004_0215fdfc_2(); virtual void inline_ov004_0215fdfc_3(); virtual void inline_ov004_0215fdfc_4();
    virtual void inline_ov004_0215fdfc_5(); virtual void inline_ov004_0215fdfc_6(); virtual void inline_ov004_0215fdfc_7();
    virtual void inline_ov004_0216033c(const Type_02000c9c_18& arg0);
    virtual Type_02000c9c_18 inline_ov004_0216033c_2();
};
extern "C" Struct_ov004_0215fdfc_4* FindMenuObject_ov004_0215e47c(void* menu, int id);

extern "C" void* FindMenuWindow_ov004_0215e4c0(void* menu, int id);
struct Struct_ov004_0215f6f4;
extern "C" void func_ov023_021f8944(struct Struct_ov004_0215f6f4* arg0, int arg1, int arg2, int arg3);

extern unsigned char data_ov004_021707e8;
extern int data_ov004_02170854[];
#define D0 (&data_ov004_021707e8)
#define D1 (data_ov004_02170854)

class Struct_ov004_0216033c {
public:
    virtual void inline_ov004_0216033c_3();
    virtual void inline_ov004_0216033c_4();
    virtual void inline_ov004_0216033c_5();
    virtual void inline_ov004_0216033c_6();
    virtual void inline_ov004_0216033c_7();
    virtual void inline_ov004_0216033c_8();
    virtual void inline_ov004_0216033c_9();
    virtual void inline_ov004_0216033c_10();
    virtual void inline_ov004_0216033c_11();
    virtual void inline_ov004_0216033c_12();
    virtual void inline_ov004_0216033c_13();
    virtual void inline_ov004_0216033c_14();
    virtual void inline_ov004_0216033c_15();
    virtual void inline_ov004_0216033c_16();
    virtual void inline_ov004_0216033c_17();
    virtual void inline_ov004_0216033c_18();
    virtual void inline_ov004_0216033c_19();
    virtual void inline_ov004_0216033c_20();
    virtual void inline_ov004_0216033c_21();
    virtual void inline_ov004_0216033c_22();
    virtual void inline_ov004_0216033c_23();
    virtual void inline_ov004_0216033c_24();
    virtual void inline_ov004_0216033c_25();
    virtual void inline_ov004_0216033c_26();
    virtual void inline_ov004_0216033c_27();
    virtual void inline_ov004_0216033c_28();
    virtual void inline_ov004_0216033c_29();
    virtual void inline_ov004_0216033c_30();
    virtual void inline_ov004_0216033c_31();
    virtual void inline_ov004_0216033c_32();
    virtual void inline_ov004_0216033c_33();
    virtual void inline_ov004_0216033c_34();
    virtual void inline_ov004_0216033c_35();
    virtual void inline_ov004_0216033c_36();
    virtual void inline_ov004_0216033c_37();
    virtual void inline_ov004_0216033c_38();
    virtual void inline_ov004_0216033c_39();
    virtual void inline_ov004_0216033c_40();
    virtual void inline_ov004_0216033c_41();
    virtual void inline_ov004_0216033c_42();
    virtual void inline_ov004_0216033c_43();
    virtual void inline_ov004_0216033c_44();
    virtual void inline_ov004_0216033c_45();
    virtual void inline_ov004_0216033c_46();
    virtual void inline_ov004_0216033c_47();
    virtual void inline_ov004_0216033c_48();
    virtual void inline_ov004_0216033c_49();
    virtual void inline_ov004_0216033c_50();
    virtual void inline_ov004_0216033c_51();
    virtual void inline_ov004_0216033c_52();
    virtual void inline_ov004_0216033c_53();
    virtual void inline_ov004_0216033c_54();
    virtual void inline_ov004_0216033c_55();
    virtual void inline_ov004_0216033c_56();
    virtual void inline_ov004_0216033c_57(int arg0);
    virtual void inline_ov004_0216033c_58();
    virtual void inline_ov004_0216033c_59(int arg0);
    unsigned char unknown_4_[0xc - 4];
    unsigned char flags_c_;
    char unknown_d_[0x20 - 0xd];
    int pText_20_;
    char unknown_24_[0x38 - 0x24];
    short stringId_38_;
};
extern "C" Struct_ov004_0216033c* FindMenuObjectById_ov023_021f6880(void* objectList, int id);

struct Struct_02000c9c_90 {
    char unknown_0_[0x30];
    unsigned short unknown_30_, unknown_32_, unknown_34_, unknown_36_;
};

struct Struct_ov004_0216033c_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov003_021539a0_3 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

// USA: ShowVocationAttributes_ov004_0216033c
extern "C" ARM int ShowVocationAttributes_ov004_0216033c(void* menu) {
    int statIndex;
    Struct_ov003_021539a0_3* levelStats;
    Struct_ov004_0216033c* statNumber;
    unsigned char* memberData;
    unsigned char* member;
    *(unsigned char*)((char*)D0 + Enum_ov004_0216033c_7) = 0x64;
    short page = *(signed char*)((char*)D0 + Enum_ov004_0216033c_11);
    short pageCount = *(signed char*)((char*)D0 + Enum_ov004_0216033c_6);
    SetAttributesPageNumbers_ov004_0215f6f4(menu, page, pageCount, 0);

    int memberIndex = *(int*)((char*)D0 + 0x1c);
    unsigned char vocationSlot = *(unsigned char*)((char*)D0 + Enum_ov004_0216033c_8);
    GameState* gameState = GameState::GetInstance();
    member = (unsigned char*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!member) goto stats_done;
    memberData = (unsigned char*)func_02053c6c(member);
    if (!memberData) goto stats_done;
    {

    short defence, attack, maxMP, maxHP, magicalMight, magicalMending, charm, deftness, resilience, agility, strength;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);

    int vocation = D1[vocationSlot];
    int levelStatsIndex = memberIndex * 0xc + (vocation - 1);
    levelStats = (Struct_ov003_021539a0_3*)(*(int*)((char*)D0 + 0x14) + levelStatsIndex * 0x18);

    for (statIndex = 0; statIndex < 0xe; statIndex++) {
        statNumber = FindMenuObjectById_ov023_021f6880(objectList, statIndex + 0x51);
        if (!statNumber) continue;

        int shownVocation = D1[vocationSlot];
        if (*(unsigned char*)((char*)D0 + 2) == shownVocation) {
            Struct_ov003_021539a0_3* memberStats;
            unsigned short statValue;
            switch (statIndex) {
            case 0: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[0].unknown_0_0_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 1: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[0].unknown_1_2_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 2: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[0].unknown_2_4_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 3: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[1].unknown_0_0_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 4: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[1].unknown_1_2_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 5: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[1].unknown_2_4_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 6: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[2].unknown_0_0_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 7: statValue = *(unsigned short*)((char*)*(void**)((char*)member + 0x134) + 0x30); statNumber->inline_ov004_0216033c_59(statValue); break;
            case 8: statValue = *(unsigned short*)((char*)*(void**)((char*)member + 0x134) + 0x32); statNumber->inline_ov004_0216033c_59(statValue); break;
            case 9: statValue = *(unsigned short*)((char*)*(void**)((char*)member + 0x134) + 0x34); statNumber->inline_ov004_0216033c_59(statValue); break;
            case 10: statValue = *(unsigned short*)((char*)*(void**)((char*)member + 0x134) + 0x36); statNumber->inline_ov004_0216033c_59(statValue); break;
            case 11: memberStats = *(Struct_ov003_021539a0_3**)((char*)member + Enum_ov004_0216033c_336); statValue = memberStats[3].unknown_0_0_; statNumber->inline_ov004_0216033c_59(statValue); break;
            case 12: statValue = *(unsigned short*)(memberData + 0x100 + shownVocation * 2 + 0x6c); statNumber->inline_ov004_0216033c_59(statValue); break;
            case 13: { int experience = *(int*)(memberData + shownVocation * 4 + 0x138); statNumber->inline_ov004_0216033c_59(experience); } break;
            default: break;
            }
            statNumber->inline_ov004_0216033c_57(0xf);
        } else {
            int seedBonuses = func_02053c6c(member) + Enum_ov004_0216033c_2128;
            int seedVocation = D1[vocationSlot];
            int seedBonusOffset = (seedVocation & 0xff) * 0xc;
            Struct_ov003_021539a0_3* seedBonus = (Struct_ov003_021539a0_3*)(seedBonuses + seedBonusOffset);

            strength = (GetSkillStrengthBonus_02085fb4(memberData) + levelStats[0].unknown_0_0_ + seedBonus[0].unknown_0_0_);
            agility = (GetSkillAgilityBonus_02086020(memberData) + levelStats[0].unknown_1_2_ + seedBonus[0].unknown_1_2_);
            resilience = (GetSkillResilienceBonus_0208608c(memberData) + levelStats[0].unknown_2_4_ + seedBonus[0].unknown_2_4_);
            deftness = (GetSkillDeftnessBonus_020860f8(memberData) + levelStats[1].unknown_0_0_ + seedBonus[1].unknown_0_0_);
            charm = (GetSkillCharmBonus_02086164(memberData) + levelStats[1].unknown_1_2_ + seedBonus[1].unknown_1_2_);
            magicalMending = (GetSkillMagicalMendingBonus_020861d0(memberData) + levelStats[1].unknown_2_4_ + seedBonus[1].unknown_2_4_);
            magicalMight = (GetSkillMagicalMightBonus_0208623c(memberData) + levelStats[2].unknown_0_0_ + seedBonus[2].unknown_0_0_);
            maxHP = (GetSkillMaxHPBonus_020862a8(memberData) + levelStats[2].unknown_1_2_ + seedBonus[2].unknown_1_2_);
            maxMP = (GetSkillMaxMPBonus_02086314(memberData) + levelStats[2].unknown_2_4_ + seedBonus[2].unknown_2_4_);
            attack = strength;
            defence = resilience;
            int style = (short)(GetSkillCharmBonus_02086164(memberData) + levelStats[3].unknown_0_0_ + seedBonus[1].unknown_1_2_);

            enum { Enum_ov004_0216033c_999 = 999 };
            if (strength > Enum_ov004_0216033c_999) strength = Enum_ov004_0216033c_999;
            if (agility > Enum_ov004_0216033c_999) agility = Enum_ov004_0216033c_999;
            if (resilience > Enum_ov004_0216033c_999) resilience = Enum_ov004_0216033c_999;
            if (deftness > Enum_ov004_0216033c_999) deftness = Enum_ov004_0216033c_999;
            if (charm > Enum_ov004_0216033c_999) charm = Enum_ov004_0216033c_999;
            if (magicalMending > Enum_ov004_0216033c_999) magicalMending = Enum_ov004_0216033c_999;
            if (magicalMight > Enum_ov004_0216033c_999) magicalMight = Enum_ov004_0216033c_999;
            if (maxHP > Enum_ov004_0216033c_999) maxHP = Enum_ov004_0216033c_999;
            if (maxMP > Enum_ov004_0216033c_999) maxMP = Enum_ov004_0216033c_999;
            if (attack > Enum_ov004_0216033c_999) attack = Enum_ov004_0216033c_999;
            if (defence > Enum_ov004_0216033c_999) defence = Enum_ov004_0216033c_999;
            if (style > Enum_ov004_0216033c_999) style = Enum_ov004_0216033c_999;

            switch (statIndex) {
            case 0: statNumber->inline_ov004_0216033c_59(strength); break;
            case 1: statNumber->inline_ov004_0216033c_59(agility); break;
            case 2: statNumber->inline_ov004_0216033c_59(resilience); break;
            case 3: statNumber->inline_ov004_0216033c_59(deftness); break;
            case 4: statNumber->inline_ov004_0216033c_59(charm); break;
            case 5: statNumber->inline_ov004_0216033c_59(magicalMending); break;
            case 6: statNumber->inline_ov004_0216033c_59(magicalMight); break;
            case 7: statNumber->inline_ov004_0216033c_59(maxHP); break;
            case 8: statNumber->inline_ov004_0216033c_59(maxMP); break;
            case 9: statNumber->inline_ov004_0216033c_59(attack); break;
            case 10: statNumber->inline_ov004_0216033c_59(defence); break;
            case 11: statNumber->inline_ov004_0216033c_59(style); break;
            case 12: { unsigned short level = *(unsigned short*)(memberData + 0x100 + D1[vocationSlot] * 2 + 0x6c); statNumber->inline_ov004_0216033c_59(level); } break;
            case 13: { int vocationExperience = *(int*)(memberData + D1[vocationSlot] * 4 + 0x138); statNumber->inline_ov004_0216033c_59(vocationExperience); } break;
            default: break;
            }
            statNumber->inline_ov004_0216033c_57(3);
        }
    }

    {
        if (!(*(Struct_ov004_0216033c_2**)(member + Enum_ov004_0216033c_336))->gender_49c_0_) {
            SetMenuTextLabelStringId_ov004_0215e49c(menu, 0xe, 2);
        } else {
            SetMenuTextLabelStringId_ov004_0215e49c(menu, 0xe, 3);
        }
    }

    {
        Struct_ov004_0216033c* genderLabel = FindMenuObjectById_ov023_021f6880(objectList, 0xe);
        if (genderLabel) {
            if (*(unsigned char*)((char*)D0 + 2) == D1[vocationSlot]) {
                genderLabel->inline_ov004_0216033c_57(0xf);
            } else {
                genderLabel->inline_ov004_0216033c_57(3);
            }
        }
    }

    {
        Struct_ov004_0216033c* nameLabel = FindMenuObjectById_ov023_021f6880(objectList, 0xc);
        if (nameLabel) {
            if (func_ov023_021f6f10(nameLabel) == 8) {
                nameLabel->pText_20_ = *(int*)((char*)member + 0x134);
                Struct_ov004_0216033c* recolouredGenderLabel = FindMenuObjectById_ov023_021f6880(objectList, 0xe);
                if (recolouredGenderLabel) {
                    if (*(unsigned char*)((char*)D0 + 2) == D1[vocationSlot]) {
                        recolouredGenderLabel->inline_ov004_0216033c_57(0xf);
                    } else {
                        recolouredGenderLabel->inline_ov004_0216033c_57(3);
                    }
                }
            }
        }
    }

    {
        for (int i = 0; i < 0x13; i++) {
            Struct_ov004_0216033c* lineLabel = FindMenuObjectById_ov023_021f6880(objectList, i + 0x12c);
            if (lineLabel && func_ov023_021f6f10(lineLabel) == 8) {
                if (*(unsigned char*)((char*)D0 + 2) == D1[vocationSlot]) {
                    lineLabel->inline_ov004_0216033c_57(0xf);
                } else {
                    lineLabel->inline_ov004_0216033c_57(3);
                }
            }
        }
    }

    {
        int revocationVocation = D1[vocationSlot];
        unsigned char revocationCount = *(unsigned char*)(memberData + revocationVocation + 0x186);
        Struct_ov004_0216033c* revocationLabel = FindMenuObjectById_ov023_021f6880(objectList, 0xc8);
        if (revocationLabel) {
            if (revocationCount != 0) {
                revocationLabel->flags_c_ &= ~8;
                revocationLabel->stringId_38_ = revocationCount + 0x1d3;
                if (revocationCount == 0xa) {
                    revocationLabel->inline_ov004_0216033c_57(0xd);
                } else {
                    revocationLabel->inline_ov004_0216033c_57(5);
                }
            } else {
                revocationLabel->flags_c_ |= 8;
            }
        }
    }

    }
stats_done:

    int vocationStringId = 0;
    switch (D1[*(unsigned char*)((char*)D0 + Enum_ov004_0216033c_8)]) {
    case 0: vocationStringId = 4; break;
    case 1: vocationStringId = 5; break;
    case 2: vocationStringId = 6; break;
    case 3: vocationStringId = 7; break;
    case 4: vocationStringId = 8; break;
    case 5: vocationStringId = 9; break;
    case 6: vocationStringId = 0xa; break;
    case 7: vocationStringId = 0xb; break;
    case 9: vocationStringId = 0xd; break;
    case 8: vocationStringId = 0xc; break;
    case 12: vocationStringId = 0x10; break;
    case 10: vocationStringId = 0xe; break;
    case 11: vocationStringId = 0xf; break;
    }
    if (HasHaloObject_ov004_0215e460() != 0) vocationStringId = 4;
    SetMenuTextLabelStringId_ov004_0215e49c(menu, 0xf, vocationStringId);

    int vocationTextWidth = GetMenuTextLabelWidth_ov004_0215e4e8(menu, 0xf);
    Struct_ov004_0215fdfc_4* vocationLabel = FindMenuObject_ov004_0215e47c(menu, 0xf);
    if (vocationLabel) {
        const Vector3i& vocationPosition = vocationLabel->inline_ov004_0216033c_2();
        Vector3i position;
        position = vocationPosition;
        position.x = ((0x80 - vocationTextWidth) >> 1) << 12;
        vocationLabel->inline_ov004_0216033c(position);
        int revocationX = position.x + ((vocationTextWidth + 2) << 12);
        position.x = revocationX;
#if defined(jpn)
        position.y += 0x2000;
#endif
        Struct_ov004_0215fdfc_4* movedRevocationLabel = FindMenuObject_ov004_0215e47c(menu, 0xc8);
        if (movedRevocationLabel) {
            movedRevocationLabel->inline_ov004_0216033c(position);
        }
    }

    int skillMemberIndex = *(int*)((char*)D0 + 0x1c);
    unsigned char skillVocationSlot = *(unsigned char*)((char*)D0 + Enum_ov004_0216033c_8);
    GameState* skillGameState = GameState::GetInstance();
    unsigned char* skillMember = (unsigned char*)GetPartyMemberBaseByIndex_0200ff1c(skillGameState, skillMemberIndex);
    Struct_ov004_0216033c* skillLineLabel;
    int skill;
    Struct_ov004_0216033c* skillNameLabel;
    int skillIndex;
    int skillNameOffset;
    Struct_ov004_0216033c* skillPointsNumber;
    int isSkillHidden;
    int skillNameStringId;
    void* skillObjectList = GetMenuObjectList_ov011_021849c8(menu);
    skillNameOffset = 0;
    skillNameStringId = 0;
    isSkillHidden = 0;
    if (HasHaloObject_ov004_0215e460() != 0) isSkillHidden = 1;

    for (skillIndex = 0; skillIndex < 5; skillIndex++) {
        skill = GetVocationSkill_020dd11c(D1[skillVocationSlot] & 0xff, skillIndex & 0xff);
        switch (skill) {
        case 1: skillNameStringId = 0x12; break;
        case 2: skillNameStringId = 0x13; break;
        case 3: skillNameStringId = 0x14; break;
        case 4: skillNameStringId = 0x15; break;
        case 5: skillNameStringId = 0x16; break;
        case 6: skillNameStringId = 0x17; break;
        case 7: skillNameStringId = 0x18; break;
        case 8: skillNameStringId = 0x19; break;
        case 9: skillNameStringId = 0x1a; break;
        case 10: skillNameStringId = 0x1b; break;
        case 11: skillNameStringId = 0x1c; break;
        case 12: skillNameStringId = 0x1d; break;
        case 13: skillNameStringId = 0x1e; break;
        case 14: skillNameStringId = 0x1f; break;
        case 15: skillNameStringId = 0x20; break;
        case 16: skillNameStringId = 0x21; break;
        case 17: skillNameStringId = 0x22; break;
        case 18: skillNameStringId = 0x23; break;
        case 19: skillNameStringId = 0x24; break;
        case 20: skillNameStringId = 0x25; break;
        case 21: skillNameStringId = 0x26; break;
        case 22: skillNameStringId = 0x27; break;
        case 23: skillNameStringId = 0x28; break;
        case 24: skillNameStringId = 0x29; break;
        case 25: skillNameStringId = 0x2a; break;
        case 26: skillNameStringId = 0x2b; break;
        }
        SetMenuTextLabelStringId_ov004_0215e49c(menu, skillNameOffset + 0x2a, skillNameStringId);

        skillPointsNumber = FindMenuObjectById_ov023_021f6880(skillObjectList, skillIndex + 0x5f);
        if (skillPointsNumber) {
            skillPointsNumber->inline_ov004_0216033c_59(*(unsigned char*)(*(unsigned char**)(skillMember + Enum_ov004_0216033c_336) + skill + 0x464));
            if (*(unsigned char*)((char*)D0 + 2) != D1[skillVocationSlot]) {
                skillPointsNumber->inline_ov004_0216033c_57(3);
            } else if (*(unsigned char*)(*(unsigned char**)(skillMember + Enum_ov004_0216033c_336) + skill + 0x464) >= 100) {
                skillPointsNumber->inline_ov004_0216033c_57(0xd);
            } else {
                skillPointsNumber->inline_ov004_0216033c_57(0xf);
            }

            skillNameLabel = 0;
            Struct_ov004_0216033c* skillNameObject = FindMenuObjectById_ov023_021f6880(skillObjectList, skillNameOffset + 0x2a);
            if (skillNameObject && func_ov023_021f6f10(skillNameObject) == 8) skillNameLabel = skillNameObject;
            skillLineLabel = 0;
            Struct_ov004_0216033c* skillLineObject = FindMenuObjectById_ov023_021f6880(skillObjectList, skillIndex + 0x13a);
            if (skillLineObject && func_ov023_021f6f10(skillLineObject) == 8) skillLineLabel = skillLineObject;

            if (isSkillHidden != 0) {
                skillPointsNumber->flags_c_ |= 8;
                if (skillNameLabel) skillNameLabel->flags_c_ |= 8;
                if (skillLineLabel) skillLineLabel->flags_c_ |= 8;
            } else {
                skillPointsNumber->flags_c_ &= ~8;
                if (skillNameLabel) skillNameLabel->flags_c_ &= ~8;
                if (skillLineLabel) skillLineLabel->flags_c_ &= ~8;
            }

            skillNameOffset += 2;
        }
    }

    unsigned char colorVocationSlot = *(unsigned char*)((char*)D0 + Enum_ov004_0216033c_8);
    int colorIndex;
    int var67;
    void* colorObjectList = GetMenuObjectList_ov011_021849c8(menu);
    var67 = 0;
    colorIndex = 0xf;
    if (*(unsigned char*)((char*)D0 + 2) == D1[colorVocationSlot]) {
        for (int i = 0; i < 0x28; i++) {
            Struct_ov004_0216033c* object = FindMenuObjectById_ov023_021f6880(colorObjectList, i + 0xc);
            if (object) object->inline_ov004_0216033c_57(colorIndex);
        }
        for (int i = 0; i < 3; i++) {
            Struct_ov004_0216033c* extraObject = FindMenuObjectById_ov023_021f6880(colorObjectList, i + 0x64);
            if (extraObject) extraObject->inline_ov004_0216033c_57(colorIndex);
        }
    } else {
        for (var67 = 0; var67 < 0x28; var67++) {
            Struct_ov004_0216033c* greyedObject = FindMenuObjectById_ov023_021f6880(colorObjectList, var67 + 0xc);
            if (greyedObject) greyedObject->inline_ov004_0216033c_57(3);
        }
        for (var67 = 0; var67 < 3; var67++) {
            Struct_ov004_0216033c* greyedExtraObject = FindMenuObjectById_ov023_021f6880(colorObjectList, var67 + 0x64);
            if (greyedExtraObject) greyedExtraObject->inline_ov004_0216033c_57(3);
        }
        var67 = 1;
        colorIndex = 3;
    }
    void* window = FindMenuWindow_ov004_0215e4c0(menu, 3);
    if (window) {
        *(unsigned char*)((char*)window + 0x10a) = (unsigned char)colorIndex;
        func_ov023_021f8944((struct Struct_ov004_0215f6f4*)window, (int)(long)menu, var67, 1);
    }

    return 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
