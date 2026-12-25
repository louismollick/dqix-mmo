#include <globaldefs.h>

struct QuestMessageList_0208bf78_5;

struct Struct_0208dadc {
    char unknown_0_[0x14];
    int pHint_14_;
};

extern "C" struct Struct_0208dadc* FindQuestMessage_0208d994(struct QuestMessageList_0208bf78_5* questMessages, int questNumber);

// USA: GetQuestMessageHint_0208dadc
extern "C" ARM int GetQuestMessageHint_0208dadc(struct QuestMessageList_0208bf78_5* questMessages, int questNumber) {
    struct Struct_0208dadc* message = FindQuestMessage_0208d994(questMessages, questNumber);
    return message ? message->pHint_14_ : 0;
}
