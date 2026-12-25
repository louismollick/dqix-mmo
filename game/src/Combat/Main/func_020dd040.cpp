#include <globaldefs.h>
#include "Resource/StringList.h"


extern const char gActionDescriptionPath_020f2994[];
extern const char gActionDescriptionFileName_020f29a8[];

// JPN: func_020dea34
// USA: GetActionDescription_020dd040
extern "C" ARM void GetActionDescription_020dd040(int actionId, char* buffer) {
    const char* natPath;
    const char* gp2Path;
    if (actionId > 0 && buffer != NULL) {
        gp2Path = gActionDescriptionPath_020f2994;
        natPath = gActionDescriptionFileName_020f29a8;
        buffer[0] = 0;
        StringList stringList;
        stringList.Reset();
    } else {
        return;
    }
    GetStringFromNAT((char*)((int)buffer), (const char*)((void*)natPath), actionId, 0, 1, (const char*)((int)gp2Path));
}
