#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_02189d68 func_ov012_0218a804
#define data_ov009_0218ac04 data_ov009_0218bb6c
#define data_ov013_02187d94 data_ov013_02188cd0
#define func_ov012_0218432c func_ov012_021853a0
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov009_021847c4 { int unknown_0_, unknown_4_, unknown_8_, unknown_c_, unknown_10_, unknown_14_, unknown_18_, unknown_1c_; };

extern "C" void func_ov009_021847c4(struct Struct_ov009_021847c4 *arg0);

extern const short data_ov009_0218ac04[] = {
	1, 64, 48, 128, 32, 0, 48, 1, 2,
	2, 32, 40, 32, 72, 40, 0, 5, 1,
	3, 32, 40, 32, 32, 40, 40, 5, 2,
	4, 32, 40, 32, 32, 40, 40, 5, 2,
	5, 32, 40, 32, 32, 40, 40, 5, 2,
	7, 40, 40, 32, 32, 48, 40, 4, 2,
	6, 40, 40, 32, 32, 48, 40, 4, 2,
	8, 24, 56, 16, 16, 16, 16, 11, 6,
	-1,
};

// USA: SetStepCursorLayout_ov009_02188d9c
extern "C" ARM void SetStepCursorLayout_ov009_02188d9c(void *menu) {
	int *layout = (int*)((char*)menu + R(0xbf0,0xc2c));
	int rowStart;

	func_ov009_021847c4((struct Struct_ov009_021847c4*)layout);

	rowStart = 0;
	while (data_ov009_0218ac04[rowStart] >= 0) {
		if (*(signed char*)((char*)menu + R(0xc1c,0xc58)) == data_ov009_0218ac04[rowStart]) {
			int leftIndex = rowStart + 1;
			int topIndex = rowStart + 2;
			int widthIndex = rowStart + 3;
			int heightIndex = rowStart + 4;
			int columnSpacingIndex = rowStart + 5;
			int rowSpacingIndex = rowStart + 6;
			int columnCountIndex = rowStart + 7;
			int rowCountIndex = rowStart + 8;
			layout[0] = data_ov009_0218ac04[leftIndex];
			layout[1] = data_ov009_0218ac04[topIndex];
			layout[2] = data_ov009_0218ac04[widthIndex];
			layout[3] = data_ov009_0218ac04[heightIndex];
			layout[4] = data_ov009_0218ac04[columnSpacingIndex];
			layout[5] = data_ov009_0218ac04[rowSpacingIndex];
			layout[6] = data_ov009_0218ac04[columnCountIndex];
			layout[7] = data_ov009_0218ac04[rowCountIndex];
			return;
		}
		rowStart += 9;
	}
}
