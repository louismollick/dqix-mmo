#include <globaldefs.h>

struct Struct_0208d51c {
    short questNumber_0_;
    short unknown_2_;
    int pTitle_4_;
    int pDescription_8_;
    int pProgressTexts_c_;
    int pCompletionText_10_;
    int pHint_14_;
};

// USA: InitQuestMessage_0208d51c
extern "C" ARM void InitQuestMessage_0208d51c(struct Struct_0208d51c* message) {
    message->questNumber_0_ = -1;
    message->pTitle_4_ = 0;
    message->pDescription_8_ = 0;
    message->pProgressTexts_c_ = 0;
    message->pCompletionText_10_ = 0;
    message->pHint_14_ = 0;
}
