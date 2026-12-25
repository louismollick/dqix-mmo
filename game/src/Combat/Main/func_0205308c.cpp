#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "World/Object3D.h"

#if defined(jpn)
extern char gGestureSpritePathFormat_jpn_020f04d0;
#endif

struct Struct_02052e2c;

struct Struct_0205308c {
#if defined(jpn)
    char unknown_0_[0x174];
#else
    char unknown1_0_[0x180];
#endif
    int animationLoadTaskId_180_;
    char unknown_184_[0x194 - 0x184];
    int spriteLoadTaskId_194_;
};

extern "C" short* GetAppearance_02052e2c(struct Struct_02052e2c*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);

extern signed char gGenderFileNameLetters_020e7bf8[];
extern char gGestureAnimationPathFormat_020f0434;
extern char gLocalizedGestureSpriteFileNameFormat_020f044c;
extern char gGestureSpriteFileNameFormat_020f045c;
extern char gGestureSpriteArchivePath_020f0467;

struct Struct_0205308c_2 {
    unsigned char gender_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};

// USA: QueueGestureFileLoads_0205308c
extern "C" ARM void QueueGestureFileLoads_0205308c(void* gameObject, int gestureId) {
    struct Struct_0205308c* performer = (struct Struct_0205308c*)gameObject;
    char filePath[0x50];
    short* appearance = GetAppearance_02052e2c((struct Struct_02052e2c*)gameObject);
    BackgroundLoader* backgroundLoader;
    int hasSprite;

    sprintf(filePath, &gGestureAnimationPathFormat_020f0434, gestureId, gGenderFileNameLetters_020e7bf8[((struct Struct_0205308c_2*)((char*)appearance + 0x14))->gender_0_0_]);

    backgroundLoader = BackgroundLoader::GetInstance();
    if (performer->animationLoadTaskId_180_ > BackgroundLoader::TaskStatus_Invalid) {
        backgroundLoader->RemoveTask(performer->animationLoadTaskId_180_);
        performer->animationLoadTaskId_180_ = -1;
    }
    performer->animationLoadTaskId_180_ = backgroundLoader->QueueLoadFile(filePath, 0);

    {
        unsigned short currentZoneID = *(unsigned short*)GetZone3D_02012fe4();
        if (currentZoneID != ((Object3D*)gameObject)->GetField06()) {
            return;
        }
    }

#if defined(jpn)
    if (gestureId != 0xc && gestureId != 0xd && gestureId != 0xe &&
        gestureId != 0xf && gestureId != 0x10 && gestureId != 0x1e) {
        return;
    }
    VectorizedMemset(filePath, 0, 0x50);
    sprintf(filePath, &gGestureSpritePathFormat_jpn_020f04d0, gestureId);
#else
    hasSprite = 0;
    switch (gestureId) {
        case 0xc:
        case 0xd:
        case 0xe:
            VectorizedMemset(filePath, 0, 0x50);
            sprintf(filePath, &gLocalizedGestureSpriteFileNameFormat_020f044c, gestureId);
            hasSprite = 1;
            break;
        case 0xf:
        case 0x10:
        case 0x1e:
            VectorizedMemset(filePath, 0, 0x50);
            sprintf(filePath, &gGestureSpriteFileNameFormat_020f045c, gestureId);
            hasSprite = 1;
            break;
    }

    if (hasSprite == 0) {
        return;
    }
#endif
    if (performer->spriteLoadTaskId_194_ > BackgroundLoader::TaskStatus_Invalid) {
        backgroundLoader->RemoveTask(performer->spriteLoadTaskId_194_);
        performer->spriteLoadTaskId_194_ = -1;
    }
#if defined(jpn)
    performer->spriteLoadTaskId_194_ = backgroundLoader->QueueLoadFile(filePath, 0);
#else
    performer->spriteLoadTaskId_194_ = backgroundLoader->QueueLoadFileInGP2(&gGestureSpriteArchivePath_020f0467, filePath, 0);
#endif
}
