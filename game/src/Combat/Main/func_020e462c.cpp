#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);

extern char gStringFormat_020f2dc8;
extern char gApostropheTag_020f2dcb;
extern char data_020f2dcf;

// USA: AppendNameWithArticle_020e462c
extern "C" ARM char* AppendNameWithArticle_020e462c(char* outText, char* article, char* name) {
    if (article != 0 && *article != 0) {
        outText += sprintf(outText, &gStringFormat_020f2dc8, article);
        int isSpaceNeeded;
        if (article == 0) goto setFlag1;
        {
            int articleLength = func_020d2ff0(article);
            if (articleLength <= 3) goto setFlag1;
            isSpaceNeeded = memcmp(article + (articleLength - 3), &gApostropheTag_020f2dcb, 3);
            goto flagDone;
        }
    setFlag1:
        isSpaceNeeded = 1;
    flagDone:
        if (isSpaceNeeded != 0) {
            outText += sprintf(outText, &data_020f2dcf);
        }
    }
    outText += sprintf(outText, name);
    return outText;
}
