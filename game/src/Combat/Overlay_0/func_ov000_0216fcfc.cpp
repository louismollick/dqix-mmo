#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;

// USA: GetBattleMessageString_ov000_0216fcfc
extern "C" ARM int GetBattleMessageString_ov000_0216fcfc(void* messageStrings, int messageId) {
    return ((int)((StringList*)((struct Struct_0201099c_3*)((char*)messageStrings + 0x88)))->GetString(messageId));
}
