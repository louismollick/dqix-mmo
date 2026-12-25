#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"


struct Struct_020534ac;


// USA: CopyProfileScript_ov012_02185ea8
extern "C" ARM void CopyProfileScript_ov012_02185ea8(char *profileMenu) {
	int backgroundLoader = (int)BackgroundLoader::GetInstance();
	int taskId = *(int *)(profileMenu + 0x1384);
	int fileData;
	((BackgroundLoader*)((Struct_020534ac *)backgroundLoader))->GetLoadedFileByID((int)(taskId), (void**)(&fileData), (unsigned int*)((int*)(profileMenu + 0x13b8)));
	memcpy(*(void**)(profileMenu + 0x13b4), (void*)fileData, *(int*)(profileMenu + 0x13b8));
	((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int *)(profileMenu + 0x1384)));
	*(int *)(profileMenu + 0x1384) = -1;
}
