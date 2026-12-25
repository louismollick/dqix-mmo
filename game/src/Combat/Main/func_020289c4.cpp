#include <globaldefs.h>
#if defined(jpn)
#define SUBOBJECT_OFFSET(x) ((x) - 4)
#else
#define SUBOBJECT_OFFSET(x) (x)
#endif

struct Struct_0201a300_5;
struct BattleEncounterGroupList_020287b4_2;
struct FieldMonsterList_020287b4_4;

extern "C" ARM void ResetNodeGraph_020280b0(struct Struct_0201a300_5* graph);
extern "C" ARM void ClearZoneMonsterIds_0209bffc(void* monsterIds);
extern "C" ARM void ClearFieldEncounterGroups_0209bc84(void* groups);
extern "C" ARM void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups);
extern "C" ARM void* ClearMonsterTable_0206efc4(void* monsterTable);
extern "C" ARM void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList);
extern "C" ARM void ClearMonsterBattleDataOverrides_020a8e88(void* overrides);

struct ActiveZone_020288e0 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short isInUse_2_2_ : 1;
    unsigned short unknown_2_3_ : 1;
    unsigned short unknown_2_4_ : 12;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned int unknown_8_;
    unsigned char unknown_c_;
    signed char unknown_d_;
};

// USA: ResetActiveZone_020289c4
extern "C" ARM void ResetActiveZone_020289c4(struct ActiveZone_020288e0* activeZone) {
    activeZone->isInUse_2_2_ = 0;
    activeZone->unknown_2_3_ = 0;
    activeZone->zoneId_0_ = 0;
    activeZone->unknown_8_ = 0;
    activeZone->unknown_6_ = 0;
    activeZone->unknown_c_ = 0;
    activeZone->unknown_2_4_ = 0;
    activeZone->unknown_4_ = 0;
    activeZone->unknown_d_ = -1;
    ResetNodeGraph_020280b0((struct Struct_0201a300_5*)((char*)activeZone + SUBOBJECT_OFFSET(0x18)));
    ClearZoneMonsterIds_0209bffc((char*)activeZone + SUBOBJECT_OFFSET(0x44));
    ClearFieldEncounterGroups_0209bc84((char*)activeZone + SUBOBJECT_OFFSET(0x60));
    ResetBattleEncounterGroups_0209af34((struct BattleEncounterGroupList_020287b4_2*)((char*)activeZone + SUBOBJECT_OFFSET(0x124)));
    ClearMonsterTable_0206efc4((char*)activeZone + SUBOBJECT_OFFSET(0x2f8));
    ResetFieldMonsterList_0206ee60((struct FieldMonsterList_020287b4_4*)((char*)activeZone + SUBOBJECT_OFFSET(0x304)));
    ClearMonsterBattleDataOverrides_020a8e88((char*)activeZone + SUBOBJECT_OFFSET(0x30c));
}
