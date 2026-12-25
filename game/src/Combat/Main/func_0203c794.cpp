#include <globaldefs.h>

extern "C" int rand(void);
extern "C" void SetNPCSpriteDefaults_0203ef7c(void*);

// USA: InitNPCSprite_0203c794
extern "C" ARM void InitNPCSprite_0203c794(void* sprite) {
    SetNPCSpriteDefaults_0203ef7c(sprite);
    *(int*)((char*)sprite + 0x60) = 0;
    *(int*)((char*)sprite + 0x64) = 0;
    *(int*)((char*)sprite + 0x68) = 0x324;
    *(int*)((char*)sprite + 0x84) = (int)(((float)(rand() % 200) / 100.0f) * 4096.0f);
    *(int*)((char*)sprite + 0x5c) = 0;
    *(int*)((char*)sprite + 0x88) = 0;
    *(int*)((char*)sprite + 0x8c) = 0x7a;
    *(int*)((char*)sprite + 0x90) = 0;
    *(unsigned char*)((char*)sprite + 0x94) = 0xf;
    *(unsigned char*)((char*)sprite + 0x95) = 0;
    *(int*)((char*)sprite + 0x98) = 0;
}
