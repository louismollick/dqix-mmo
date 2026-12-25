#pragma once

#include "../Graphics/Vector.h"
#include "../Memory/SafeAllocator.h"
#include "../NitroSDK/Memory.h"
#include "../Grotto/Main/TileFeatures.h"

#if defined(jpn)
#define func_0201e248 func_0201dfd4
#endif

union Struct_02014900
{
    fix32_t unknown_0_[3];
    Vector3fix unknown1_0_;
};

// I don't know what this is, but in practice it gets populated from a pair
// of vector3s (a, b). The resulting vector component is b - a normalized, and
// the scalar is the inner product of a with said normalized vector. The only
// thing I can think of that looks like this is a representation of a plane
// in 3D space...?
struct Struct_0201d044
{
    Struct_02014900 normal_0_;
    fix32_t offset_c_;

    // copy assignment operator, but it's explicitly defined?!
    // if we make it implicit, it gets placed too early in the TU
    // defining as operator= works but causes trouble on other compilers
    // when put in a union
    Struct_0201d044& func_0201d474(const Struct_0201d044& arg0);
};

class Struct_020134e0
{
public:
    struct Struct_020146fc
    {
        int id_0_;
        Struct_02014900 unknown_4_;
        char fileName_10_[0x10];
        char unknown_20_[0x10];
        char unknown_30_[0x10];
        int unknown_40_[6];
    };

    struct Struct_0201c96c
    {
        fix32_t unknown_0_[6];
        int unknown_18_[2];
        fix16_t unknown_20_; 
    };

    struct Struct_0201cb60_3
    {
        int unknown_0_;
        int corners_4_[6];
        int destinationZoneId_1c_;
        Vector3fix unknown_20_[4];
        short arrivalFacing_50_;
        short angle_52_;
        int maxDistanceSq_54_;
        int center_58_[3];
        int unknown_64_[2];
        int unknown_6c_;

        void InitZoneExit_0201ce10();
    };

    // Used by opcodes 6a, 6b, 73, 74
    struct Struct_02018300
    {
        unsigned short id_0_;
        int type_4_;
        Struct_02014900 center_8_;
        Struct_02014900 size_14_;
        short facing_20_;
        short angle_22_;
        int maxDistanceSq_24_;
        int triggerFlags_28_;
        union
        {
            struct {
                unsigned char unknown_0_;
            } unknown_0_;
            struct {
                unsigned char unknown_0_;
                unsigned char unknown_1_;
                unsigned short unknown_2_0_ : 4;
                unsigned short unknown_2_4_ : 12;
                unsigned short unknown_4_;
                unsigned short unknown_6_;
                unsigned short unknown_8_;
                char unknown_a_[2];
                Vector3fix unknown_c_[4];
                fix16_t unknown_3c_;
                fix16_t unknown_3e_;
                fix32_t unknown_40_;
            } unknown1_0_;
            struct {
                unsigned char unknown_0_;
            } unknown2_0_;
            struct {
                unsigned char unknown_0_0_ : 7;
                unsigned char unknown_0_7_ : 1;
                char unknown_1_;
                char unknown_2_[2];
                Struct_0201d044 unknown_4_;
                fix32_t unknown_14_;
                Vector3fix unknown_18_;
                Vector3fix unknown_24_;
                Vector3fix unknown_30_;
            } unknown3_0_;
            struct {
                unsigned short unknown_0_;
                unsigned short unknown_2_;
                unsigned short unknown_4_;
            } unknown4_0_;
            struct {
                unsigned short unknown_0_;
                unsigned short unknown_2_;
                unsigned char unknown_4_;
                unsigned char unknown_5_;
                unsigned short unknown_6_;
                unsigned short unknown_8_;
                unsigned short unknown_a_;
                Vector3fix unknown_c_;
                Vector3fix unknown_18_;
                Vector3fix unknown_24_;
                Vector3fix unknown_30_;
                fix16_t unknown_3c_;
                fix16_t unknown_3e_;
                fix16_t unknown_40_;
                unsigned short unknown_42_;
            } unknown5_0_;
            struct {
                unsigned short unknown_0_;
                fix16_t unknown_2_;
                Vector3fix unknown_4_;
                fix32_t unknown_10_;
                Vector3fix unknown_14_;
                fix16_t unknown_20_;
            } unknown6_0_;
            struct {
                unsigned char unknown_0_;
                unsigned char unknown_1_;
                unsigned char unknown_2_;
                char unknown_3_;
                union
                {
                    struct {
                        unsigned char unknown_0_;
                        unsigned char unknown_1_;
                        unsigned char unknown_2_;
                        unsigned char unknown_3_;
                        unsigned char unknown_4_;
                        unsigned char unknown_5_;
                    } unknown_4_;
                    struct {
                        unsigned char unknown_0_;
                        fix32_t unknown_4_;
                        fix32_t unknown_8_;
                        fix32_t unknown_c_;
                        unsigned char unknown_10_;
                    } unknown1_4_;
                    struct {
                        unsigned char unknown_0_;
                        unsigned char unknown_1_;
                        fix32_t unknown_4_;
                        fix32_t unknown_8_;
                        fix32_t unknown_c_;
                        fix32_t unknown_10_;
                    } unknown2_4_;
                };
            } unknown7_0_;
        } typeData_2c_;
        Struct_02018300* pNext_70_;

        void func_0201d424();
    };

    struct Struct_0201dfcc
    {
        Struct_02014900 unknown_0_;
        Struct_02014900 unknown_c_;
        fix16_t unknown_18_;
        char unknown_1a_[2];
        fix32_t unknown_1c_;
        fix32_t unknown_20_;
        fix32_t unknown_24_;
        fix32_t unknown_28_;
    };

    Struct_020146fc* pBMDJPlacements_0_;
    int bmdjPlacementCount_4_;
    int bmdjPlacementCapacity_8_;

    Struct_0201c96c* unknown_c_;
    int unknown_10_;
    int unknown_14_;

    Struct_0201cb60_3* pExits_18_;
    int exitCount_1c_;
    int exitCapacity_20_;

    Struct_02018300* pFeatures_24_;
    int featureCount_28_;
    int featureCapacity_2c_;

    TileFeaturePlacementData* unknown_30_;
    int unknown_34_;
    int unknown_38_;

    Struct_02018300* pFirstFeatureByType_3c_[13];

    Vector3fix defaultPosition_70_;
    fix16_t defaultFacing_7c_;
    // not sure what this is used for. In outdoor areas it tends to be blue
    // (0, 5, 30) but in caves it's black. It isn't background color though
    uint16_t clearColor_7e_;

    unsigned short unknown_80_;
    unsigned short unknown_82_;
    Struct_0201dfcc* unknown_84_;

    void AllocateBMDJPlacements_0201e25c(int capacity, SafeAllocator* allocator);
    void func_0201e288(int arg0, SafeAllocator* arg1);

    void RunZoneFeatureScript_0201e2b4(SafeAllocator* allocator, const void* fileData, unsigned int fileSize);
    Struct_020146fc* GetBMDJPlacement_0201e2d8(int index);

    void AppendBMDJPlacement_0201e304(const Struct_020146fc& placement);
    void func_0201e3c4(const TileFeaturePlacementData& arg0);

    void func_0201e480(int arg0, SafeAllocator* arg1);
    void func_0201e4b0(const Struct_0201c96c& arg0);

    void AllocateZoneExits_0201e518(int capacity, SafeAllocator* allocator);
    void AppendZoneExit_0201e574(const Struct_0201cb60_3& zoneExit);

    void AllocateZoneFeatures_0201e634(int capacity, SafeAllocator* allocator);
    Struct_02018300* func_0201e710(const Struct_02018300& arg0);
    // not real, just here for testing purposes
    Struct_02018300* func_0201e710(const Struct_02018300& arg0, int arg1);

    void func_0201e878(Struct_0201dfcc* arg0, unsigned short arg1);
    void func_0201e88c(const Struct_0201dfcc& arg0);
};

extern "C" void func_0201e248(Struct_020134e0* arg0);
extern "C" Struct_020134e0::Struct_02018300* FindLadderFeatureById_0201e6d4(Struct_020134e0* zoneFeatures, int featureId);
extern "C" Struct_020134e0::Struct_02018300* GetZoneFeature_0201e664(Struct_020134e0* zoneFeatures, int index);
extern "C" void* GetZoneExit_0201e548(Struct_020134e0* zoneFeatures, int index);
