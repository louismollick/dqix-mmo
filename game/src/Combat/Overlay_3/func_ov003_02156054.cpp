#include <globaldefs.h>

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

extern int data_ov003_0217f304[];

static inline int inline_ov003_02156054(int arg0) {
    return data_ov003_0217f304[arg0];
}

struct Struct_ov003_02156054 {
    char unknown_0_[0x20];
    int* pVocations_20_;
};

// USA: BuildAbbeyVocationList_ov003_02156054
extern "C" ARM void BuildAbbeyVocationList_ov003_02156054(struct Struct_ov003_02156054* abbey) {
    unsigned char count = 0;
    for (unsigned char i = 1; i < 7; i++) {
        abbey->pVocations_20_[count] = i;
        count++;
    }
    unsigned char* flagManager = (unsigned char*)func_0205ec34();
    for (unsigned char i = 0; data_ov003_0217f304[i] != 0; i++) {
        int vocation = inline_ov003_02156054(i);
        if (func_0206dfb0((int)flagManager, flagManager + 0x8c, vocation + 0x113f)) {
            abbey->pVocations_20_[count] = vocation;
            count++;
        }
    }
}
