#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_02109404_4 {
    unsigned char unknown_0_[6];
    unsigned short entryCount_6_;
};
extern struct Struct_02109404_4 data_02109404;

// USA: RunCountQuestMessageCommand_020954e8
extern "C" ARM int RunCountQuestMessageCommand_020954e8(struct Struct_0201c1c8* params) {
    int questNumber = ((Script::Parameter*)params)->ToInt();
    if (questNumber == 0xff || questNumber == 0) {
        return 1;
    }
    data_02109404.entryCount_6_++;
    return 1;
}
