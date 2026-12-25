#include <globaldefs.h>

struct QuestMessageList_0208bf78_5;

struct Struct_0208dac4 {
    char unknown_0_[0x10];
    int pCompletedText_10_;
    int unknown_14_;
};

extern "C" struct Struct_0208dac4* FindQuestMessage_0208d994(struct QuestMessageList_0208bf78_5* questMessages, int questNumber);

// USA: GetQuestMessageCompletedText_0208dac4
extern "C" ARM int GetQuestMessageCompletedText_0208dac4(struct QuestMessageList_0208bf78_5* questMessages, int questNumber) {
    struct Struct_0208dac4* message = FindQuestMessage_0208d994(questMessages, questNumber);
    return message ? message->pCompletedText_10_ : 0;
}
