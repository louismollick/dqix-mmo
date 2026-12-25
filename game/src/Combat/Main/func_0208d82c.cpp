#include <globaldefs.h>

struct Struct_0208b9a0 {
    unsigned int pEntries_0_;      /* 0x00 */
    unsigned short count_4_;    /* 0x04 */
    unsigned short capacity_6_;    /* 0x06 */
    unsigned int pQuestNumbers_8_;      /* 0x08 */
    unsigned short questNumberCount_c_;    /* 0x0c */
    unsigned short textMask_e_;    /* 0x0e */
};

// USA: InitQuestMessages_0208d82c
extern "C" ARM void InitQuestMessages_0208d82c(struct Struct_0208b9a0* questMessages) {
    questMessages->pEntries_0_ = 0;
    questMessages->capacity_6_ = 0;
    questMessages->count_4_ = 0;
    questMessages->pQuestNumbers_8_ = 0;
    questMessages->questNumberCount_c_ = 0;
    questMessages->textMask_e_ = 0xfff;
}
