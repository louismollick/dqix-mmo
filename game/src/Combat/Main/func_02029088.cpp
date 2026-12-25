#include <globaldefs.h>
#include "Graphics/GlyphBitmapContext.h"
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"



// USA: FlushScreenBitmap_02029088
extern "C" ARM void FlushScreenBitmap_02029088() {
    if (glyphBitmapContext.pBitmap_0_ == NULL) return;
    CleanInvalidateCacheRange((const void*)(glyphBitmapContext.pBitmap_0_), 256 * 192 / 2);
}
