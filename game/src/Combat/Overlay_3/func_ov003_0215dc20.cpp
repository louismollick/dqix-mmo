#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

#if defined(jpn)
enum { Enum_ov003_0215dc20_1004 = 0x404 };
enum { Enum_ov003_0215dc20_1005 = 0x405 };
enum { Enum_ov003_0215dc20_1008 = 0x408 };
#else
enum { Enum_ov003_0215dc20_1004 = 0x3ec };
enum { Enum_ov003_0215dc20_1005 = 0x3ed };
enum { Enum_ov003_0215dc20_1008 = 0x3f0 };
#endif

// USA: UpdateInnFontLoad_ov003_0215dc20
extern "C" ARM void UpdateInnFontLoad_ov003_0215dc20(void* inn) {
	unsigned char* innBytes = (unsigned char*)inn;
	unsigned char step;
	FontLoader_0208cb08* fontLoader;
	if (innBytes[Enum_ov003_0215dc20_1004] == 0) return;
	step = innBytes[Enum_ov003_0215dc20_1005];
	if (step == 0) {
		fontLoader = GetFontLoader_02094a00();
		ClearLoadedFontSetForSize_02094b3c(fontLoader, 0xa);
		if (innBytes[Enum_ov003_0215dc20_1008] != 0) {
			RequestSingleFontLoad_02094b30(fontLoader, 0x1f5, 0);
		} else {
			RequestSingleFontLoad_02094b30(fontLoader, 0x200, 1);
		}
		innBytes[Enum_ov003_0215dc20_1005] = innBytes[Enum_ov003_0215dc20_1005] + 1;
		return;
	}
	if (step != 1) return;
	if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
		innBytes[Enum_ov003_0215dc20_1004] = 0;
		innBytes[Enum_ov003_0215dc20_1005] = 0;
	}
}
