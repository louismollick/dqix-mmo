#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };
extern int data_02109404;

// USA: RunSetQuestIdCommand_020954b0
extern "C" ARM int RunSetQuestIdCommand_020954b0(struct Struct_0201c1c8* params) {
    unsigned char questId = ((Script::Parameter*)params)->ToInt();
    unsigned char questNumber = ((Script::Parameter*)(params + 1))->ToInt();
    if (questNumber < 0xcc) {
        unsigned char* questIdTable = *(unsigned char**)((char*)&data_02109404 + 0x10);
        questIdTable[questNumber] = questId;
    }
    return 1;
}
