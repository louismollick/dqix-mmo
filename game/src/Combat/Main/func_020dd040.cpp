#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
extern const char gActionDescriptionPath_jpn_020f2b82[];
#else

extern const char gActionDescriptionPath_020f2994[];
extern const char gActionDescriptionFileName_020f29a8[];
#endif

// JPN: func_020dea34
// USA: GetActionDescription_020dd040
extern "C" ARM void GetActionDescription_020dd040(int actionId, char* buffer) {
    const char* natPath;
#if !defined(jpn)
    const char* gp2Path;
#endif
    if (actionId > 0 && buffer != NULL) {
#if defined(jpn)
        natPath = gActionDescriptionPath_jpn_020f2b82;
#else
        gp2Path = gActionDescriptionPath_020f2994;
        natPath = gActionDescriptionFileName_020f29a8;
#endif
        buffer[0] = 0;
        StringList stringList;
        stringList.Reset();
    } else {
        return;
    }
#if defined(jpn)
    GetStringFromNAT(buffer, natPath, actionId, 0, true);
#else
    GetStringFromNAT((char*)((int)buffer), (const char*)((void*)natPath), actionId, 0, 1, (const char*)((int)gp2Path));
#endif
}
