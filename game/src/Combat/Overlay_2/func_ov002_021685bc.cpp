#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

struct StringList_02072a68_2;
struct Struct_02046574_2;
struct MessageWindow_020465c0;
struct Struct_020466c8;
struct Struct_0201099c_3;
extern "C" void *FindStringInList_02072a68(struct StringList_02072a68_2 *stringList, int stringId);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);
extern "C" void *GetMessageWindow_020421a0();
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2 *window, int index, char *text);
extern "C" void InitPartyMemberNoun_020e4bf4(void *noun, int partyMemberIndex);
extern "C" void *FindNounInTable_020e5294(void *nounTable, int nounId);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0 *window, int index, int number);
extern "C" void func_020466c8(struct Struct_020466c8 *arg0, int arg1);
extern "C" int GetMemberListEntry_ov002_021574d4(void *menu, int listIndex);
extern "C" void *FindSkillEntry_0209a594(void *table, int skillEntryId);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void ExpandInflectionTags_020e4864(void *text, void *buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void *window, char *text, int arg2);
#else
extern "C" void StartMessage_0204500c(void *window, char *text, int arg2, int arg3);
#endif
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" void *__clear(void *arg0, int arg1);

struct Struct_ov002_021685bc {
    unsigned short unknown_0_0_ : 11;
    unsigned short effectType_1_3_ : 5;
    short actionId_2_;
    unsigned int skill_4_0_ : 5;
    unsigned int unknown_4_5_ : 7;
    unsigned int bonus_5_4_ : 8;
    unsigned int messageId_6_4_ : 5;
    unsigned int unknown_7_1_ : 7;
};

// USA: ShowLearnedSkillMessage_ov002_021685bc
#if defined(jpn)
extern "C" ARM void ShowLearnedSkillMessage_ov002_021685bc(unsigned char *menu) {
    while (*(menu + 0x2000 + 0x288) < *(menu + 0x2000 + 0x289)) {
        char *messageText = (char *) FindStringInList_02072a68(*(struct StringList_02072a68_2 **) (menu + 0x2000 + 0x280),
                                            (*(short **) (menu + 0x2000 + 0x284))[*(menu + 0x2000 + 0x288)]);
        if (messageText != NULL) {
            GameState *gameState  = GameState::GetInstance();
            int memberIndex         = GetMemberListEntry_ov002_021574d4(menu, *(short *) (menu + 0x1a00 + 0xd0));
            GameObject *member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (member != NULL) {
                unsigned char *messageWindow = (unsigned char *) GetMessageWindow_020421a0();
                memset(*(char **) (menu + 0x1000 + 0xa98), 0, 0x800);
                AppendText_02042058(*(char **) (menu + 0x1000 + 0xa98), messageText);
                AppendText_02042058(*(char **) (menu + 0x1000 + 0xa98),
                              (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(7)));
                ClearMessageParams_02046380(messageWindow);
                SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) ((char *) member + 0x134));
                func_020466c8((struct Struct_020466c8 *) messageWindow, (*(int **) menu)[4]);
                StartMessage_0204500c(messageWindow, *(char **) (menu + 0x1000 + 0xa98), 0);
                *(messageWindow + 0x1000 + 0x7e2) = 0;
                *(int *) (messageWindow + 0x868)  = 1;
                (*(menu + 0x2000 + 0x288))++;
                (*(int *) (menu + 0x1000 + 0xa88))++;
                return;
            }
        }
        (*(menu + 0x2000 + 0x288))++;
    }
    (*(int *) (menu + 0x1000 + 0xa88))++;
}
#else
extern "C" ARM void ShowLearnedSkillMessage_ov002_021685bc(unsigned char *menu) {
    while (*(menu + 0x2000 + 0x454) < *(menu + 0x2000 + 0x455)) {
        struct Struct_ov002_021685bc *skillEntry = (struct Struct_ov002_021685bc *) FindSkillEntry_0209a594(
            menu + 0x3c + 0x2400, (*(unsigned short **) (menu + 0x2000 + 0x450))[*(menu + 0x2000 + 0x454)]);
        char *messageText = NULL;
        if (skillEntry != NULL) {
            messageText = (char *) FindStringInList_02072a68(*(struct StringList_02072a68_2 **) (menu + 0x2000 + 0x448), skillEntry->messageId_6_4_);
        }
        if (messageText != NULL) {
            GameState *gameState = GameState::GetInstance();
            int memberIndex        = GetMemberListEntry_ov002_021574d4(menu, *(short *) (menu + 0x1c00 + 8));
            GameObject *member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (member != NULL) {
                char memberNoun[0xc];
                char skillNameText[0x80];
                unsigned char *messageWindow = (unsigned char *) GetMessageWindow_020421a0();
                memset(*(char **) (menu + 0x1000 + 0xbd0), 0, 0x960);
                AppendText_02042058(*(char **) (menu + 0x1000 + 0xbd0), messageText);
                AppendText_02042058(*(char **) (menu + 0x1000 + 0xbd0),
                                     (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(7)));
                ClearMessageParams_02046380(messageWindow);
                SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) ((char *) member + 0x134));
                InitPartyMemberNoun_020e4bf4(memberNoun, memberIndex);
                *(void **) messageWindow = memberNoun;
                if (skillEntry->messageId_6_4_ == 1) {
                    void **noun            = (void **) FindNounInTable_020e5294(*(void **) (menu + 0x2000 + 0x44c), skillEntry->actionId_2_);
                    *(void ***) (messageWindow + 8) = noun;
                    __clear(skillNameText, 0x80);
                    ExpandInflectionTags_020e4864(*noun, skillNameText, 1, 0, 0, 0);
                    SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 1, skillNameText);
                } else {
                    SetMessageString_02046574(
                        (struct Struct_02046574_2 *) messageWindow, 1,
                        (char *) FindStringInList_02072a68(*(struct StringList_02072a68_2 **) (menu + 0x2000 + 0x448), (short) (skillEntry->skill_4_0_ + 0x64)));
                }
                int stringIndex = 2;
                if (skillEntry->messageId_6_4_ == 4 || skillEntry->messageId_6_4_ == 0x10) stringIndex = 1;
                SetMessageString_02046574(
                    (struct Struct_02046574_2 *) messageWindow, stringIndex,
                    (char *) FindStringInList_02072a68(*(struct StringList_02072a68_2 **) (menu + 0x2000 + 0x448), (short) (skillEntry->effectType_1_3_ + 0xc8)));
                SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, skillEntry->bonus_5_4_);
                func_020466c8((struct Struct_020466c8 *) messageWindow, (*(int **) menu)[4]);
                StartMessage_0204500c(messageWindow, *(char **) (menu + 0x1000 + 0xbd0), 0, 0xe3);
                *(messageWindow + 0x1000 + 0x9b2) = 0;
                *(int *) (messageWindow + 0x998)  = 1;
                (*(menu + 0x2000 + 0x454))++;
                (*(int *) (menu + 0x1000 + 0xbc0))++;
                return;
            }
        }
        (*(menu + 0x2000 + 0x454))++;
    }
    (*(int *) (menu + 0x1000 + 0xbc0))++;
}
#endif
