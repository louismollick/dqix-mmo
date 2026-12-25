#include <globaldefs.h>

struct QuestMessage_0208d994 {
    short questNumber_0_;
    int unknown_4_;
    int unknown_8_;
    int pProgressTexts_c_;
    int unknown_10_;
    int unknown_14_;
};

struct QuestMessageList_0208bf78_5 {
    struct QuestMessage_0208d994* unknown_0_;
    short unknown_4_;
};

extern "C" struct QuestMessage_0208d994* FindQuestMessage_0208d994(struct QuestMessageList_0208bf78_5* questMessages, int questNumber);

// USA: GetQuestMessageProgressText_0208da18
extern "C" ARM int GetQuestMessageProgressText_0208da18(struct QuestMessageList_0208bf78_5* questMessages, int questNumber, int stage) {
    int progressText;
    struct QuestMessage_0208d994* message;
    int* progressTexts;
    progressText = 0;
    message = FindQuestMessage_0208d994(questMessages, questNumber);
    if (message != NULL) {
    switch (stage) {
        case 1:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[0];
            break;
        case 2:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[1];
            break;
        case 3:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[2];
            break;
        case 4:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[3];
            break;
        case 5:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[4];
            break;
        case 6:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[5];
            break;
        case 7:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[6];
            break;
        case 8:
            progressTexts = (int*)message->pProgressTexts_c_;
            progressText = progressTexts[7];
            break;
        default:
            break;
    }
    }
    return progressText;
}
