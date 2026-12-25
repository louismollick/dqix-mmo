#include <globaldefs.h>

struct Struct_0208b9a0;
extern "C" void InitQuestMessages_0208d82c(struct Struct_0208b9a0* questMessages);

// USA: ResetQuestMessages_0208d854
extern "C" ARM void ResetQuestMessages_0208d854(struct Struct_0208b9a0* questMessages) {
    InitQuestMessages_0208d82c(questMessages);
}
