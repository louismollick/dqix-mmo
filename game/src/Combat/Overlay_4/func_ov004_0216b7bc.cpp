#include <globaldefs.h>

extern "C" void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id);
extern "C" void func_ov023_021f8120(void* arg0);
extern "C" void DrawMenuWindow_ov023_021f7eb8(void* window, void* menu, int characterDataOffset, int x, int y, int width, int height, int palette, int isTransparent, int isFrameless);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing);
struct Menu_ov004_0216b7bc;
extern "C" ARM void RequestMenuGridRefresh_ov011_02184ad8(Menu_ov004_0216b7bc* menu);

extern unsigned char data_ov004_02171034;

#if defined(jpn)
enum { Enum_ov004_0216b7bc_3 = 5, Enum_ov004_0216b7bc_2 = 0 };
#else
enum { Enum_ov004_0216b7bc_3 = 3, Enum_ov004_0216b7bc_2 = 2 };
#endif

// USA: DrawTitleMenuWindow_ov004_0216b7bc
extern "C" ARM int DrawTitleMenuWindow_ov004_0216b7bc(void* menu, int id, int characterDataOffset, int hasWideLineSpacing) {
	void* window = FindMenuWindowById_ov004_0216ae9c(menu, id);
	func_ov023_021f8120(window);
	switch (id) {
	case 0xd4:
		if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_3] == 0 || hasWideLineSpacing == 1) {
			SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, 6);
		}
		DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0, 0x10, 0x20, 8, 0, 1, 0);
		characterDataOffset += 0x2800;
		break;
	case 0xd3:
		if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_3] == 4) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0x19, 0xa, 7, 5, 0, 1, 0);
			characterDataOffset += 0x460;
		} else if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_2] == 0) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0x19, 0xb, 7, 5, 0, 1, 0);
			characterDataOffset += 0x460;
		} else if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_2] == 1) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 8, 0xa, 0x18, 5, 0, 1, 0);
			characterDataOffset += 0xf00;
		}
		break;
	case 0x3e8:
		if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_3] == 4) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0x19, 0xa, 7, 5, 0, 1, 0);
			characterDataOffset += 0x460;
		} else if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_2] == 0) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0x19, 0xb, 7, 5, 0, 1, 0);
			characterDataOffset += 0x460;
		} else if (((unsigned char*)&data_ov004_02171034)[Enum_ov004_0216b7bc_2] == 1) {
			DrawMenuWindow_ov023_021f7eb8(window, menu, characterDataOffset, 0xc, 0xb, 0x14, 4, 0, 1, 0);
			characterDataOffset += 0xa00;
		}
		break;
	}
	RequestMenuGridRefresh_ov011_02184ad8((Menu_ov004_0216b7bc*)menu);
	return characterDataOffset;
}
