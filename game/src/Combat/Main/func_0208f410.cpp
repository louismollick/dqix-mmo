#include <globaldefs.h>
#include "World/Object3D.h"
#include "Resource/Brightness.h"

#if defined(jpn)
enum { Enum_0208f410_1788 = 0x4ec };
#else
enum { Enum_0208f410_1788 = 0x6fc };
#endif

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetFieldItemSpots_0208e0a8(void);

struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438** queue);
extern "C" int HasFieldItemSpots_0208e824(void* itemSpots, char* mapShortName);
struct Struct_0208f410;
struct Vector3i;

struct Struct_0208f410_2 {
    char unknown_0_[4];
    int position_4_[3];
    unsigned int animationTime_10_;
    Struct_0208f410_2* pNext_14_;
};

struct Struct_0208f410_3 {
    char unknown_0_[8];
    void* pObject_8_;
    Struct_0208f410_2* pFirstMarker_c_;
};

// USA: DrawFieldItemSpotMarkers_0208f410
extern "C" ARM void DrawFieldItemSpotMarkers_0208f410(Struct_0208f410_3* itemSpotMarkers) {
    if (itemSpotMarkers->pObject_8_ == 0) return;

    int gameResources = (int)GetGameResources();
    QueueNode_02015438** queue = *(QueueNode_02015438***)(gameResources + 0x3000 + Enum_0208f410_1788);
    if (GetQueueHeadType_02046b24(queue) == 0xa) return;
    if (TestFlags04((GameResources*)gameResources, 2) != 0) return;

    void* zone = GetZone3D_02012fe4();
    char* currentMap = *(char**)((char*)zone + 8);
    void* itemSpots = GetFieldItemSpots_0208e0a8();
    if (currentMap == 0) return;
    if (HasFieldItemSpots_0208e824(itemSpots, currentMap + 5) == 0) return;

    Struct_0208f410_2* marker = itemSpotMarkers->pFirstMarker_c_;
    int applyClipping = 1;
    while (marker) {
        ((Object3D*)((Struct_0208f410*)itemSpotMarkers->pObject_8_))->SetCurrentAnimationTime(marker->animationTime_10_);
        *(Vector3i*)((int*)((char*)itemSpotMarkers->pObject_8_ + 0x44)) = *(Vector3i const*)((int*)&marker->position_4_);
        ((Object3D*)itemSpotMarkers->pObject_8_)->Draw(applyClipping);
        marker = marker->pNext_14_;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
