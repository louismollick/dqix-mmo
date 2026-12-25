#include <globaldefs.h>

struct TextWindowManager_0205d81c;
extern "C" unsigned int FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);

#if defined(jpn)
#define LIST_02157030 0xe20
#else
#define LIST_02157030 0xec8
#endif

// USA: GetMenuWindowRect_ov002_02157030
extern "C" ARM void GetMenuWindowRect_ov002_02157030(unsigned int menu, unsigned int windowId, short* x, short* y, short* width, short* height) {
    char* window = (char*)FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + LIST_02157030), windowId);
    if (window == 0) {
        return;
    }
    *x = *(short*)(window + 0xac);
    *y = *(short*)(window + 0xae);
    *width = *(short*)(window + 0xa8);
    *height = *(short*)(window + 0xaa);
}
