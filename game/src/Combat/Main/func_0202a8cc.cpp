#include <globaldefs.h>

extern "C" void func_0202a6c4(void* arg0);

typedef void (*Type_0202a8cc)(void* obj);

// USA: OpenTextMenu_0202a8cc
extern "C" ARM void OpenTextMenu_0202a8cc(char* menu, int isOpenCallbackRun) {
    if (*(unsigned char*)(menu + 0x6c) == 0) return;
    *(unsigned char*)(menu + 0x6c) = 2;
    func_0202a6c4(menu);
    *(unsigned char*)(menu + 0x71) = 0;
    *(unsigned char*)(menu + 0x73) = 0;
    *(unsigned char*)(menu + 0x74) = 0;
    if (isOpenCallbackRun != 0 && *(Type_0202a8cc*)(menu + 0x78) != NULL) {
        (*(Type_0202a8cc*)(menu + 0x78))(menu);
    }
}
