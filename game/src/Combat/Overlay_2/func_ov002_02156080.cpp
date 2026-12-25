#include <globaldefs.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

extern "C" char *func_0205ec34(void);
extern "C" int func_ov002_02161920(void *arg0);
extern "C" int func_0206dfb0(int, unsigned char*, int);

struct MiscMenuEntryIds_ov002_0216c9ae {
    short entryIds_0_[9];
};
extern "C" const struct MiscMenuEntryIds_ov002_0216c9ae gInitialMiscMenuEntryIds_ov002_0216c9ae;

// USA: GetMiscMenuEntries_ov002_02156080
extern "C" ARM void GetMiscMenuEntries_ov002_02156080(void *menu, short *outEntryIds, short *outCount) {
    char *flagManager               = func_0205ec34();
    int wirelessMode                 = func_ov002_02161920(menu);
    struct MiscMenuEntryIds_ov002_0216c9ae entryIds = gInitialMiscMenuEntryIds_ov002_0216c9ae;
    short entryCount                  = 0;
    for (short i = 0; i < 9; i++) {
        int isShown = 1;
        switch (i) {
            case 2: isShown = func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x119c) != 0 ? 1 : 0; break;
            case 6: isShown = 0; break;
            case 8:
                if (wirelessMode != 2) isShown = 0;
                break;
        }
        if (isShown) {
            entryIds.entryIds_0_[entryCount] = i;
            entryCount++;
        }
    }
    memcpy(outEntryIds, &entryIds, 0x12);
    *outCount = entryCount;
}
