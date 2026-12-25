#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_02097054_6;
struct Struct_02097054_5;
extern "C" struct Struct_02097054_6* FindMonsterInfo_02097224(struct Struct_02097054_5* monsterInfoTable, int monsterId);

struct Vector3i;

// USA: PlaceMonsterModel_ov014_02184c08
extern "C" ARM void PlaceMonsterModel_ov014_02184c08(unsigned char* monsterPage) {
    void* monsterListItem = *(void**)(monsterPage + 0x48);
    if (monsterListItem == NULL) return;
    struct Struct_02097054_6* monsterInfo = FindMonsterInfo_02097224((struct Struct_02097054_5*)(monsterPage + 0xc), *(short*)((char*)monsterListItem + 0xc));
    if (monsterInfo == NULL) return;

    int position[3];
    int rotation[3];
    int scale[3];

    position[0] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x10));
    position[1] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x14));
    position[2] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x18));
    rotation[0] = 0;
    rotation[1] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x1c));
    rotation[2] = 0;
    scale[0] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x20));
    scale[1] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x24));
    scale[2] = (int)(4096.0f * *(float*)((char*)monsterInfo + 0x28));

    *(Vector3i*)((int*)(*(char**)(monsterPage + 0x40) + 0x44)) = *(Vector3i const*)position;
    *(Vector3i*)((int*)(*(char**)(monsterPage + 0x40) + 0x50)) = *(Vector3i const*)rotation;
    ((Object3D*)(*(unsigned char**)(monsterPage + 0x40)))->SetScale((Vector3i const*)scale);
}
