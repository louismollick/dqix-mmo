#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/Model3D.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028;

static const int kModel=0x36c8, kObject=0x36cc, kFields=0x56c;

// USA: func_ov017_0219bc50
extern "C" ARM void func_ov017_0219bc50(unsigned char* arg0) {
	((Model3D*)(*(unsigned char**)(arg0 + kModel)))->Clear();
	((Object3D*)(*(void**)(arg0 + kObject)))->Initialize();
	((SafeAllocator*)(arg0 + 0xb0))->Reset();
	((TextureArena*)((struct TextureVRAMArea_0203d028*)(arg0 + kFields)))->Reset();
}
