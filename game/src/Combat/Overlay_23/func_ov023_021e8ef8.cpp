#include <globaldefs.h>
#if defined(jpn)
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
#endif

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: AppendPlayerInfoPanelDownTriangle_ov023_021e8ef8
extern "C" ARM void AppendPlayerInfoPanelDownTriangle_ov023_021e8ef8(void* playerInfoPanel) {
    struct StringList_02072a68_2* stringList = *(struct StringList_02072a68_2**)((char*)playerInfoPanel + 0x5f4);
    if (!stringList) return;
    char* buffer = *(char**)((char*)playerInfoPanel + 0x5d8);
#if defined(jpn)
    AppendFontSizeTag_02041d9c(buffer, 12);
    stringList = *(struct StringList_02072a68_2**)((char*)playerInfoPanel + 0x5f4);
#endif
    void* text = FindStringInList_02072a68(stringList, 0x77);
    AppendText_02042058(buffer, (const char*)text);
}
