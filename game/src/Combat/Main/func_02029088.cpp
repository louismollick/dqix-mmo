#include <globaldefs.h>
#include "Graphics/GlyphBitmapContext.h"
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020429d4 func_02042e94
#endif

#if defined(jpn)
extern "C" int func_020429d4(void);

typedef unsigned char Type_02029088[4];
typedef Type_02029088 Type_01ff8b48_18[8];
typedef Type_02029088 Type_02029088_2[32];
typedef Type_02029088_2 Type_02029088_3[8];
#endif

// USA: FlushScreenBitmap_02029088
extern "C" ARM void FlushScreenBitmap_02029088() {
    if (glyphBitmapContext.pBitmap_0_ == NULL) return;
#if defined(jpn)
    unsigned char* tileRowBuffer = reinterpret_cast<unsigned char*>(func_020429d4());
    unsigned char* bitmap = static_cast<unsigned char*>(glyphBitmapContext.pBitmap_0_);
    unsigned char* destination;
    const unsigned char* source;
    unsigned int tileOffset;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int tileRowOffset;
    for (i = 0; i < 24; ++i) {
        tileOffset = i * sizeof(Type_02029088_3);
        destination = tileRowBuffer;
        tileRowOffset = tileOffset;
        for (j = 0; j < 32; ++j) {
            source = bitmap + tileOffset;
            for (k = 0; k < 8; ++k) {
                memcpy(destination, source, sizeof(Type_02029088));
                destination += sizeof(Type_02029088);
                source += sizeof(Type_02029088_2);
            }
            tileOffset += sizeof(Type_02029088);
        }
        memcpy(bitmap + tileRowOffset, tileRowBuffer, sizeof(Type_02029088_3));
    }
#endif
    CleanInvalidateCacheRange((const void*)(glyphBitmapContext.pBitmap_0_), 256 * 192 / 2);
}
