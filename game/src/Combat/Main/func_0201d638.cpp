#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Memory.h"
#include "Resource/Script.h"
#include "World/ZoneFeatures.h"
#include "Combat/Main/ElementLookup.h"

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

struct Vector3i;

struct Struct_0201d638 { int unknown_0_, unknown_4_, unknown_8_; };
extern "C" void __clear(void* arg0, int arg1);

struct Struct_020fdc20_9 { unsigned char* pCurrentFeature_0_; };
extern struct Struct_020fdc20_9 gZoneFeatureScriptContext_020fdc20;

#define REC ((unsigned char*)gZoneFeatureScriptContext_020fdc20.pCurrentFeature_0_)
#define B(off) (*(unsigned char*)(REC + (off)))
#define H(off) (*(short*)(REC + (off)))
#define W(off) (*(int*)(REC + (off)))

struct Struct_0201d638_2 { unsigned char cameraMode_0_0_ : 7; unsigned char isTurningAllowed_0_7_ : 1; };
#define BITS2C (*(struct Struct_0201d638_2*)(REC + 0x2c))

struct Struct_0201d638_3 { unsigned short doorSoundIndex_0_0_ : 4; unsigned short doorFlags_0_4_ : 12; };
#define BITS2E (*(struct Struct_0201d638_3*)(REC + 0x2e))

// USA: RunSetZoneFeatureTypeDataCommand_0201d638
extern "C" ARM int RunSetZoneFeatureTypeDataCommand_0201d638(Script::Parameter* params, int numParams) {
    if (gZoneFeatureScriptContext_020fdc20.pCurrentFeature_0_ == 0) return 0;

    void* mapList = func_02011584((void*)GameState::GetInstance());

    switch (W(4)) {
    case 0:
        B(0x2c) = 0;
        if (numParams != 0) {
            H(0) = params[0].ToInt();
        }
        goto ret1;

    case 6:
        W(4) = 0;
        B(0x2c) = 1;
        if (numParams != 0) {
            H(0) = params[0].ToInt();
        }
        goto ret1;

    case 1:
        if (numParams != 0) {
            H(0) = params[0].ToInt();
        }
        goto ret1;

    case 2: {
        if (numParams == 3) {
            B(0x2c) = params[0].ToInt();
            B(0x2d) = params[1].ToInt();
            BITS2E.doorFlags_0_4_ = params[2].ToInt();
            BITS2E.doorSoundIndex_0_0_ = 0;
            goto ret1;
        }

        int paramsRead = 0;
        B(0x2c) = params[0].ToInt();
        B(0x2d) = params[1].ToInt();
        BITS2E.doorFlags_0_4_ = params[2].ToInt();
        Script::Parameter* doorSoundParam = params + 3;
        params += 4;
        BITS2E.doorSoundIndex_0_0_ = doorSoundParam->ToInt();
        paramsRead += 4;

        if (BITS2E.doorFlags_0_4_ & 8) {
            if (params->type == 0) {
                const char* doorMapShortName = params->ToString();
                params += 1;
                paramsRead += 1;
                struct MapListEntry_0201cb60* doorMapEntry = FindMapListEntryByShortName_0209998c((struct MapList_0201cb60_2*)mapList, doorMapShortName);
                if (doorMapEntry == 0) return 0;
                H(0x30) = doorMapEntry->zoneId_0_;
            } else {
                H(0x30) = params->ToInt();
                params += 1;
                paramsRead += 1;
            }

            H(0x32) = params[0].ToInt();
            H(0x34) = params[1].ToInt();

            int arrivalPosition[3];
            Script::Parameter* doorParam = params[2].ToVec3fix((Vector3i*)arrivalPosition);
            *(Vector3i*)((int*)(REC + 0x38)) = *(Vector3i const*)arrivalPosition;
            int arrivalFacing = (int)(4096.0f * doorParam[0].ToFloat());
            params = doorParam + 2;
            H(0x68) = arrivalFacing;
            int var8 = (int)(4096.0f * doorParam[1].ToFloat());
            H(0x6a) = var8;
            paramsRead += 7;

            int i;
            for (i = 1; i < 4; i++) {
                doorParam = params->ToVec3fix((Vector3i*)arrivalPosition);
                params = doorParam;
                paramsRead += 3;
                *(Vector3i*)((int*)(REC + 0x38 + i * 0xc)) = *(Vector3i const*)arrivalPosition;
            }
        }

        if (paramsRead < numParams) {
            params->ToFloat();
            params += 1;
            paramsRead += 1;
        }
        if (paramsRead < numParams) {
            params->ToInt();
            params += 1;
        }
        if (BITS2E.doorFlags_0_4_ & 0x20) {
            W(0x6c) = (int)(4096.0f * params->ToFloat());
        }
        goto ret1;
    }

    case 3:
        B(0x2c) = params[0].ToInt();
        goto ret1;

    case 4: {
        unsigned char cameraMode = params[0].ToInt();
        BITS2C.cameraMode_0_0_ = cameraMode;
        B(0x2d) = params[1].ToInt();
        unsigned char isTurningAllowed = params[2].ToInt();
        BITS2C.isTurningAllowed_0_7_ = isTurningAllowed;

        int blendStart[3], blendEnd[3];
        Script::Parameter* cameraParam = params[3].ToVec3fix((Vector3i*)blendStart);
        cameraParam = cameraParam->ToVec3fix((Vector3i*)blendEnd);
        params = cameraParam;

        Struct_0201d044 blendPlane;
        Vector3fix_Subtract((const Vector3fix*)((struct Struct_0201d638*)blendEnd), (const Vector3fix*)((struct Struct_0201d638*)blendStart), &blendPlane.normal_0_.unknown1_0_);
        int blendLength = Vector3fix_Length(&blendPlane.normal_0_.unknown1_0_);
        Vector3fix_Normalize(&blendPlane.normal_0_.unknown1_0_, &blendPlane.normal_0_.unknown1_0_);
        blendPlane.offset_c_ = Vector3fix_InnerProduct(&blendPlane.normal_0_.unknown1_0_, (const Vector3fix*)blendStart);

        int orbit[3];
        __clear(orbit, 0xc);
        if (BITS2C.cameraMode_0_0_ == 4) {
            cameraParam = params->ToVec3fix((Vector3i*)orbit);
            params = cameraParam;
        } else {
            orbit[1] = (int)(4096.0f * params->ToFloat());
            Script::Parameter* orbitDistanceParam = params + 1;
            params += 2;
            orbit[2] = (int)(4096.0f * orbitDistanceParam->ToFloat());
        }

        int targetOffset[3];
        cameraParam = params->ToVec3fix((Vector3i*)targetOffset);

        ((Struct_0201d044*)(REC + 0x30))->func_0201d474(blendPlane);
        W(0x40) = blendLength;
        *(Vector3i*)((int*)(REC + 0x44)) = *(Vector3i const*)orbit;
        *(Vector3i*)((int*)(REC + 0x50)) = *(Vector3i const*)targetOffset;
        goto ret1;
    }

    case 5:
        H(0x2c) = params[0].ToInt();
        H(0x2e) = params[1].ToInt();
        if (numParams <= 2) goto ret1;
        H(0) = params[2].ToInt();
        goto ret1;

    case 8:
        if (numParams != 0) {
            H(0) = params[0].ToInt();
        }
        goto ret1;

    case 9: {
        H(0x2c) = params[0].ToInt();
        H(0x2e) = params[1].ToInt();
        B(0x30) = params[2].ToInt();
        B(0x31) = params[3].ToInt();
        if ((B(0x31) & 2) == 0) goto ret1;

        if (params[4].type == 0) {
            Script::Parameter* ladderMapParam = params + 4;
            params += 5;
            const char* ladderMapShortName = ladderMapParam->ToString();
            struct MapListEntry_0201cb60* ladderMapEntry = FindMapListEntryByShortName_0209998c((struct MapList_0201cb60_2*)mapList, ladderMapShortName);
            if (ladderMapEntry == 0) return 0;
            H(0x32) = ladderMapEntry->zoneId_0_;
        } else {
            Script::Parameter* ladderZoneParam = params + 4;
            params += 5;
            H(0x32) = ladderZoneParam->ToInt();
        }

        H(0x34) = params[0].ToInt();
        H(0x36) = params[1].ToInt();

        Script::Parameter* ladderParam = params[2].ToVec3fix((Vector3i*)(REC + 0x38));
        H(0x68) = (int)(4096.0f * ladderParam[0].ToFloat());
        H(0x6a) = (int)(4096.0f * ladderParam[1].ToFloat());
        ladderParam = ladderParam[2].ToVec3fix((Vector3i*)(REC + 0x44));
        ladderParam = ladderParam->ToVec3fix((Vector3i*)(REC + 0x50));
        ladderParam = ladderParam->ToVec3fix((Vector3i*)(REC + 0x5c));
        H(0x6c) = (int)(4096.0f * ladderParam[0].ToFloat());
        H(0x6e) = ladderParam[1].ToInt();
        goto ret1;
    }

    case 10: {
        H(0x2c) = params[0].ToInt();
        Script::Parameter* mooringParam = params[1].ToVec3fix((Vector3i*)(REC + 0x30));
        H(0x2e) = (int)(4096.0f * mooringParam[0].ToFloat());
        W(0x3c) = (int)(4096.0f * mooringParam[1].ToFloat());
        if (numParams <= 6) goto ret1;
        mooringParam = mooringParam[2].ToVec3fix((Vector3i*)(REC + 0x40));
        H(0x4c) = (int)(4096.0f * mooringParam[0].ToFloat());
        goto ret1;
    }

    case 12: {
        VectorizedMemset(REC + 0x2c, 0, 0x18);
        B(0x2c) = params[0].ToInt();
        B(0x2d) = params[1].ToInt();
        B(0x2e) = params[2].ToInt();

        unsigned char* currentFeature = REC;
        switch (currentFeature[0x2c]) {
        case 1:
            currentFeature[0x30] = 0;
            currentFeature[0x31] = 0;
            currentFeature[0x33] = 0;
            currentFeature[0x34] = params[3].ToInt();
            currentFeature[0x35] = params[4].ToInt();
            currentFeature[0x32] = params[5].ToInt();
            goto ret1;

        case 2:
            currentFeature[0x30] = 0;
            *(int*)(currentFeature + 0x34) = 0;
            *(int*)(currentFeature + 0x38) = (int)(4096.0f * params[3].ToFloat());
            *(int*)(currentFeature + 0x3c) = (int)(4096.0f * params[4].ToFloat());
            currentFeature[0x40] = 0x19;
            goto ret1;

        case 3:
            currentFeature[0x30] = 0;
            currentFeature[0x31] = 0;
            *(int*)(currentFeature + 0x34) = 0x733;
            *(int*)(currentFeature + 0x38) = (int)(4096.0f * params[3].ToFloat());
            *(int*)(currentFeature + 0x3c) = (int)(4096.0f * params[4].ToFloat());
            *(int*)(currentFeature + 0x40) = (int)(4096.0f * params[5].ToFloat());
            *(int*)(currentFeature + 0x38) = 0x733;
            *(int*)(currentFeature + 0x40) = ~0x198;
            goto ret1;
        }
        goto ret1;
    }
    }

    goto ret1;
ret1:
    return 1;
}
