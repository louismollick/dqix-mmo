#include <globaldefs.h>
#include "World/Object3D.h"

// USA: InitMonsterModelTemplate_02072ac4
extern "C" ARM void InitMonsterModelTemplate_02072ac4(void* modelTemplate) {
    ((Object3D*)modelTemplate)->Initialize();
    *(int*)((char*)modelTemplate + 0xac) = -1;
}
