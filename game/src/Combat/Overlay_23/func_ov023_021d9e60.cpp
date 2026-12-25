#include "Resource/StringList.h"

#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);

struct TextWindowManager_0205d5d0;
extern "C" int SetTextWindowText_0205d5d0(TextWindowManager_0205d5d0*, int, int, int, unsigned char);

struct Struct_0201099c_3;

extern "C" int AppendText_02042058(char*, const char*);
extern "C" int AppendXPositionTag_02041a28(char*, int);

extern "C" void __clear(void*, int);
extern "C" int func_020426bc(void*, void*, int);
extern "C" void func_02042764(void*, void*, int);
extern "C" int func_020420e8(void*, int);

// USA: func_ov023_021d9e60
extern "C" ARM void func_ov023_021d9e60(char* arg0) {
	if (!(*(int*)(arg0 + 0xd9c) & 0x8000)) return;
	char* var3 = *(char**)(arg0 + 0xf8);
	memset(var3, 0, 0x960);
	if (*(signed char*)(arg0 + 0xc58) == 8) {
		TextWindow_0205d0e0* var4 = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(arg0 + 0x2b4), 3);
		*(unsigned short*)((char*)var4 + 0xb8) = 0x11;
		*(unsigned short*)((char*)var4 + 0xba) = 0x10;
		char var5[0x80];
		char var6[0x80];
		__clear(var5, 0x80);
		__clear(var6, 0x80);
		int var7 = *(unsigned char*)(arg0 + 0xda3);
		int* var8 = *(int**)(arg0 + 0xdb0);
		int var9 = func_020426bc((void*)var8[var7], var5, 0);
		for (; var9 < 8; var9++) var5[var9] = *(unsigned char*)(arg0 + 0xdb4);
		func_02042764(var5, var6, 0);
		int var10 = func_020420e8(var6, 0);
		AppendXPositionTag_02041a28(var3, (0x50 - var10) >> 1);
		AppendText_02042058(var3, var6);
	} else {
		int var11 = ((int)((StringList*)((Struct_0201099c_3*)(arg0 + 0xe0)))->GetString(0x4274));
		AppendText_02042058(var3, (const char*)var11);
	}
	SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)(arg0 + 0x2b4), 3, (int)var3, 0, 0);
	*(int*)(arg0 + 0xd9c) &= ~0x8000;
}

