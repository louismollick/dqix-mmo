#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_02072adc;
struct Object3D;

// USA: CloneMonsterModelTemplate_02072adc
extern "C" ARM void CloneMonsterModelTemplate_02072adc(struct Struct_02072adc* modelTemplate, struct Struct_02072adc* monster) {
    ((Object3D*)modelTemplate)->ShallowCloneModelAndAnimationsTo((Object3D*)monster);
    *(short*)((char*)monster + 0x178) = *(int*)((char*)modelTemplate + 0xac);
}
