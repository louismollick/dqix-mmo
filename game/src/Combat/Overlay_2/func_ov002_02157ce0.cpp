#include <globaldefs.h>

extern "C" void func_ov002_02153e90(void*);

// USA: InitFieldActionRequest_ov002_02157ce0
extern "C" ARM void InitFieldActionRequest_ov002_02157ce0(char* request) {
    *(short*)request = 0;
    request[2] = -1;
    request[3] = 0;
    for (int i = 0; i < 4; i++) {
        char* targetIndexBase = request + i;
        targetIndexBase[4] = -1;
        func_ov002_02153e90(request + 8 + i * 6);
        func_ov002_02153e90(request + 0x20 + i * 6);
    }
    *(int*)(request + 0x38) = 0;
}
