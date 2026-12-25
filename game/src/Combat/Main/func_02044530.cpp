#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02044530_2464 = 0x870, Enum_02044530_6586 = 0x17ea, Enum_02044530_144 = 0x50 };
#else
enum { Enum_02044530_2464 = 0x9a0, Enum_02044530_6586 = 0x19ba, Enum_02044530_144 = 0x90 };
#endif

extern "C" void DrawChoiceList_0205c96c(void* choiceList, int arg1);

// USA: DrawMessageWindowChoiceList_02044530
extern "C" ARM void DrawMessageWindowChoiceList_02044530(char* window, int isTextWindowPass) {
    if (*(int*)(window + Enum_02044530_2464) != 6) return;
    if (*(unsigned char*)(window + Enum_02044530_6586) == 0) return;
    DrawChoiceList_0205c96c(window + Enum_02044530_144, isTextWindowPass);
}
