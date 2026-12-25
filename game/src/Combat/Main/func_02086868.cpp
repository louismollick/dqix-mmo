#include <globaldefs.h>

union Struct_02086868_5 { unsigned char unknown_0_[13]; };
union Struct_02086868_11 { int unknown_0_[13]; };
union Struct_02086868 { int unknown_0_[39]; };
union Struct_02086868_2 { unsigned char unknown_0_[27]; };
union Struct_02086868_3 { unsigned char unknown_0_[9]; };
union Struct_02086868_4 { unsigned char unknown_0_[36]; };
union Struct_02086868_6 { unsigned char unknown_0_[12]; };
union Struct_02086868_7 { int unknown_0_[5]; };
union Struct_02086868_8 { unsigned short unknown_0_[14]; };
union Struct_02086868_9 { unsigned short unknown_0_[96]; };

struct Struct_02086868_10 {
    signed char idAndFlags_0_;
    unsigned char colorAndCompanionKind_1_;
    Struct_02086868_5 levels_2_;
    Struct_02086868_5 revocationCounts_f_;
    Struct_02086868_11 experience_1c_;
    int vocation_50_;
    unsigned short takenVocations_54_;
    unsigned char unknown_56_[2];
    Struct_02086868 seedBonuses_58_;
    unsigned short remainingSkillPoints_f4_;
    Struct_02086868_2 skillPoints_f6_;
    Struct_02086868_3 learnedSpells_111_;
    Struct_02086868_4 learnedSkillEntries_11a_;
    unsigned char flags_13e_;
    unsigned char packedTactic_13f_;
    Struct_02086868_6 name_140_;
    Struct_02086868_7 packedStats_14c_;
    Struct_02086868_8 appearance_160_;
    Struct_02086868_9 vocationEquipment_17c_;
};

// USA: CopyPattyMember_02086868
extern "C" ARM void* CopyPattyMember_02086868(void* destination, void* source) {
    Struct_02086868_10* destinationMember = (Struct_02086868_10*)destination;
    Struct_02086868_10* sourceMember = (Struct_02086868_10*)source;
    destinationMember->idAndFlags_0_ = sourceMember->idAndFlags_0_;
    destinationMember->colorAndCompanionKind_1_ = sourceMember->colorAndCompanionKind_1_;
    destinationMember->levels_2_ = sourceMember->levels_2_;
    destinationMember->revocationCounts_f_ = sourceMember->revocationCounts_f_;
    destinationMember->experience_1c_ = sourceMember->experience_1c_;
    destinationMember->vocation_50_ = sourceMember->vocation_50_;
    destinationMember->takenVocations_54_ = sourceMember->takenVocations_54_;
    destinationMember->seedBonuses_58_ = sourceMember->seedBonuses_58_;
    destinationMember->remainingSkillPoints_f4_ = sourceMember->remainingSkillPoints_f4_;
    destinationMember->skillPoints_f6_ = sourceMember->skillPoints_f6_;
    destinationMember->learnedSpells_111_ = sourceMember->learnedSpells_111_;
    destinationMember->learnedSkillEntries_11a_ = sourceMember->learnedSkillEntries_11a_;
    destinationMember->flags_13e_ = sourceMember->flags_13e_;
    destinationMember->packedTactic_13f_ = sourceMember->packedTactic_13f_;
    destinationMember->name_140_ = sourceMember->name_140_;
    destinationMember->packedStats_14c_ = sourceMember->packedStats_14c_;
    destinationMember->appearance_160_ = sourceMember->appearance_160_;
    destinationMember->vocationEquipment_17c_ = sourceMember->vocationEquipment_17c_;
    return destination;
}
