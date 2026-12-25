#pragma once

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

extern "C" void ResetChest_020133fc(Struct_020133fc* chest);
extern "C" void func_02013cb0(Zone3D* arg0, unsigned int arg1);
extern "C" Struct_020134e0::Struct_02018300* func_02018c20(Zone3D* arg0, int arg1);
extern "C" int GetDoorIndex_02018bc4(Zone3D* zone, Struct_020134e0::Struct_02018300* door);
extern "C" void OpenDoorsByMask_02018c74(Zone3D* zone, unsigned int openDoorMask);
extern "C" void SetUpZoneLootContainers_0201647c(Zone3D* zone);
extern "C" int PlaceGrottoChests_0201afd0(Zone3D* zone, const void* treasureArchive, unsigned int archiveLength, int arg3);
extern "C" BMDJEntry_02016874_2* FindDoorEntry_02018b34(Zone3D* zone, Struct_020134e0::Struct_02018300* door);
extern "C" void MarkDoorEntries_02018ab8(Zone3D* zone);
extern "C" void OpenDoor_02018300(Zone3D*, Struct_020134e0::Struct_02018300*, int, int, int);
extern "C" void CloseDoor_0201874c(Zone3D*, Struct_020134e0::Struct_02018300*);
extern "C" void func_02018918(Zone3D*, Struct_020134e0::Struct_02018300*);
