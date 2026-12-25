#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov013_02187a58 {
    short unknown_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short unknown_2_2_ : 7;
    unsigned short unknown_3_1_ : 7;
    const char* unknown_4_;
    const char* unknown_8_;
    Struct_ov013_02187a58* unknown_c_;
};
struct Struct_ov013_02187a58_2 {
    int unknown_0_;
    float unknown_4_;
};
struct Struct_0208e024;
struct Struct_0208e024_2;
extern "C" Struct_0208e024_2* func_0208e024(Struct_0208e024* arg0, int arg1, int arg2);
#define func_0208e934(list, kind, index) ((Struct_ov013_02187a58*)func_0208e024((Struct_0208e024*)(list), (kind), (index)))
struct Struct_0208e06c;
extern "C" Struct_ov013_02187a58* FindSkillEntryById_0208e06c(Struct_0208e06c* skillEntries, int id);
extern "C" int GetVocationSkill_020dd11c(unsigned int, unsigned int);
extern "C" int func_02053c6c(unsigned char*);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" int func_020d2ff0(const char*);
extern "C" void __clear(void*, int);
extern "C" void func_02050678(void*, short, short, const char*, int, unsigned char, short*, short*);
extern "C" void QuickSortByKey_020749ac(void*, int, int, int);
extern char data_ov013_02188e2b[];
extern char data_ov013_02188e56[];
extern char data_ov013_02188e61[];
extern char data_ov013_02188e64[];

// USA: DrawSkillEntriesPanelText_ov013_02187a58
extern "C" ARM void DrawSkillEntriesPanelText_ov013_02187a58(void* panel, void* textWindow) {
    unsigned char* var0 = (unsigned char*)panel;
    if (!textWindow) return;
    GameObject* var1 = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(signed char*)(var0 + 0x53));
    if (!var1) return;
    int var2;
    unsigned char* var3 = (unsigned char*)func_02053c6c((unsigned char*)var1);
    if (!var3) return;
    int var4 = GetVocationSkill_020dd11c(*(unsigned int*)(var3 + 0x8b8) & 0xff, var0[0x54]);
    int var5 = (var3 + var4)[0x464];
    int var6 = 30;
    const char* var7 = (const char*)FindStringInList_02072a68((StringList_02072a68_2*)(var0 + 4), var4);
    short var8, var9;
    Struct_ov013_02187a58_2 var10[10];
    char var11[256];
    char var12[32];
    char var13[16];

    func_02050678(textWindow, (short)(128 - (func_020d2ff0(var7) >> 2) * 10), 12, var7, 10, 15, &var8, &var9);
    memset(var10, 0, sizeof(var10));
    for (unsigned char var14 = 0; var14 < 10; var14++) {
        Struct_ov013_02187a58_2* var15 = &var10[var14];
        Struct_ov013_02187a58* var16 = func_0208e934(var0 + 0xc, var4, var14);
        if (var16) {
            var15->unknown_0_ = var16->unknown_0_;
            var15->unknown_4_ = var16->unknown_2_2_;
        }
    }
    QuickSortByKey_020749ac(var10, 0, 9, 0);
    for (unsigned char var17 = 0; var17 < 10; var17++) {
        var2 = 3;
        Struct_ov013_02187a58* var18 = FindSkillEntryById_0208e06c((Struct_0208e06c*)(var0 + 0xc), (short)var10[var17].unknown_0_);
        if (var18) {
            int var19 = var18->unknown_2_2_;
            if (var5 >= var19) var2 = 15;
            __clear(var12, sizeof(var12));
            sprintf(var12, data_ov013_02188e2b, var19);
            int var20 = 33;
            if ((unsigned int)var19 < 100) var20 += 10;
            if ((unsigned int)var19 < 10) var20 += 10;
            func_02050678(textWindow, (short)var20, (short)var6, var12, 10, (unsigned char)var2, &var8, &var9);
            __clear(var11, sizeof(var11));
            sprintf(var11, data_ov013_02188e56, var18->unknown_8_, var18->unknown_4_);
            char* var21 = strstr(var11, data_ov013_02188e61);
            if (var21) {
                int var22 = strlen(var21);
                __clear(var13, sizeof(var13));
                memcpy(var13, var21, var22 + 1);
                memcpy(var21, data_ov013_02188e64, 18);
                memcpy(var21 + 18, var13, var22 + 1);
            }
            func_02050678(textWindow, 84, (short)var6, var11, 10, (unsigned char)var2, &var8, &var9);
            var6 += 15;
        }
    }
}
#else
#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov013_02187a58_3 {
    short id_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short requiredPoints_2_2_ : 7;
    unsigned short skill_3_1_ : 6;
    unsigned short hasSkillIcon_3_7_ : 1;
    int pName_4_;
    struct Struct_ov013_02187a58_3* unknown_8_;
};

struct Struct_0208e024;
struct Struct_0208e06c;
struct StringList_02072a68_2;

extern "C" ARM struct Struct_ov013_02187a58_3* func_0208e024(struct Struct_0208e024* arg0, int arg1, int arg2);
extern "C" ARM struct Struct_ov013_02187a58_3* FindSkillEntryById_0208e06c(struct Struct_0208e06c* skillEntries, int id);
extern "C" ARM void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" ARM int GetVocationSkill_020dd11c(unsigned int vocation, unsigned int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* GetMessageWindow_020421a0(void);

extern "C" void __clear(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" float _ffltu(unsigned int arg0);
extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" void func_0204f41c(void* arg0, short arg1, short arg2, void* arg3, int arg4,
                              unsigned char arg5, short* arg6, short* arg7, int arg8);
extern "C" void QuickSortByKey_020749ac(void* entries, int first, int last, int isDescending);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void ExpandInflectionTags_020e4864(void* text, void* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);

extern signed char data_ov013_02187dc8[];
extern char gDecimalFormat_ov013_02187ec3;

struct Struct_ov013_02187a58_4 {
    int id_0_;
    float key_4_;
};

// USA: DrawSkillEntriesPanelText_ov013_02187a58
extern "C" ARM void DrawSkillEntriesPanelText_ov013_02187a58(void* panel, void* textWindow) {
    unsigned char* panelBytes = (unsigned char*)panel;
    if (textWindow == 0) {
        return;
    }

    GameObject* member =
        GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(signed char*)(panelBytes + 0x67));
    if (member == 0) {
        return;
    }

    int textColor;
    unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)member);
    if (memberData == 0) {
        return;
    }

    int skill = GetVocationSkill_020dd11c(*(unsigned int*)(memberData + 0x950) & 0xff, panelBytes[0x68]);
    int skillPoints = (memberData + skill)[0x464];
    int y = 0x1e;
    void* skillName = FindStringInList_02072a68((struct StringList_02072a68_2*)(panelBytes + 4), skill);

    short textWidth;
    short textHeight;
    char pointsText[0x20];
    struct Struct_ov013_02187a58_4 sortEntries[10];
    char formattedName[0x100];
    char entryName[0x100];

    func_0204f41c(textWindow, (short)((0x100 - func_020420e8(skillName, 0)) >> 1), 0xc, skillName,
                  0xa, 0xf, &textWidth, &textHeight, 0);

    memset((void*)sortEntries, (int)(0), (unsigned int)(0x50));
    for (unsigned char i = 0; i < 10; i++) {
        struct Struct_ov013_02187a58_4* sortEntry = &sortEntries[i];
        struct Struct_ov013_02187a58_3* skillEntry = func_0208e024((struct Struct_0208e024*)(panelBytes + 0xc), skill, i);
        if (skillEntry != 0) {
            sortEntry->id_0_ = skillEntry->id_0_;
            sortEntry->key_4_ = _ffltu(skillEntry->requiredPoints_2_2_);
        }
    }
    QuickSortByKey_020749ac(sortEntries, 0, 9, 0);

    struct Struct_ov013_02187a58_3* firstEntry =
        FindSkillEntryById_0208e06c((struct Struct_0208e06c*)(panelBytes + 0xc), (short)sortEntries[0].id_0_);
    int iconIndex = 0;
    while (data_ov013_02187dc8[iconIndex] >= 0) {
        if (data_ov013_02187dc8[iconIndex] == firstEntry->skill_3_1_) {
            panelBytes[0x6a] = (unsigned char)iconIndex;
            break;
        }
        iconIndex++;
    }

    for (unsigned char line = 0; line < 10; line++) {
        textColor = 3;
        struct Struct_ov013_02187a58_3* lineEntry =
            FindSkillEntryById_0208e06c((struct Struct_0208e06c*)(panelBytes + 0xc), (short)sortEntries[line].id_0_);
        if (lineEntry != 0) {
            int requiredPoints = lineEntry->requiredPoints_2_2_;
            if (skillPoints >= requiredPoints) {
                textColor = 0xf;
            }
            __clear(pointsText, 0x20);
            sprintf(pointsText, &gDecimalFormat_ov013_02187ec3, requiredPoints);
            func_0204f41c(textWindow, (short)(0x22 - func_020420e8(pointsText, 0)), (short)y, pointsText,
                          0xa, (unsigned char)textColor, &textWidth, &textHeight, 0);

            __clear(formattedName, 0x100);
            __clear(entryName, 0x100);
            func_02046608(GetMessageWindow_020421a0(), 0xa, lineEntry->pName_4_, formattedName, 0x100, 0, 0);
            ExpandInflectionTags_020e4864(formattedName, entryName, 1, 0, 0, 0);

            if (lineEntry->hasSkillIcon_3_7_ != 0 && *(signed char*)(panelBytes + 0x6a) >= 0) {
                (*(short**)(panelBytes + 0x50))[line] = (short)(func_020420e8(entryName, 0) + 0x2e);
                (*(short**)(panelBytes + 0x54))[line] = (short)(y - 2);
                if (textColor == 0xf) {
                    (*(unsigned char**)(panelBytes + 0x58))[line] = 1;
                }
            }

            func_0204f41c(textWindow, 0x2e, (short)y, entryName, 0xa, (unsigned char)textColor, &textWidth, &textHeight, 0);
            y += 0xf;
        }
    }
}
#endif
