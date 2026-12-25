#include <globaldefs.h>
#include "std_library_functions.h"

extern char* gEnemyNameSuffixes_020f015c[];

// USA: BuildEnemyName_020488ec
extern "C" ARM void BuildEnemyName_020488ec(char* enemy) {
    memset(enemy + 0x14c, 0, 0x30);
    strcpy(enemy + 0x14c, *(char**)(enemy + 0x148) + 0x2c);
    strcat(enemy + 0x14c, gEnemyNameSuffixes_020f015c[*(unsigned char*)(*(char**)(enemy + 0x138) + 0x25)]);
}
