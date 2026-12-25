#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: AppendChurchStrings_ov003_02159290
extern "C" ARM void AppendChurchStrings_ov003_02159290(void* church, unsigned short firstStringIndex, int secondStringIndex) {
    int firstString = ((int)((StringList*)((struct Struct_0201099c_3*)((char*)church + 0x64)))->GetString((int)(short)firstStringIndex));
    AppendText_02042058(*(char**)((char*)church + 0x7c), (const char*)firstString);
    int secondString = ((int)((StringList*)((struct Struct_0201099c_3*)((char*)church + 0x64)))->GetString((int)(short)secondStringIndex));
    AppendText_02042058(*(char**)((char*)church + 0x7c), (const char*)secondString);
}
