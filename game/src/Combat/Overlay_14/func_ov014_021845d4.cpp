#include <globaldefs.h>

struct Struct_ov014_021845d4 {
	int experience_0_;
	short monsterId_4_;
	unsigned short gold_6_;
};

// USA: ResetMonsterRewards_ov014_021845d4
extern "C" ARM void ResetMonsterRewards_ov014_021845d4(struct Struct_ov014_021845d4* monsterRewards) {
	monsterRewards->experience_0_ = 0;
	monsterRewards->monsterId_4_ = -1;
	monsterRewards->gold_6_ = 0;
}
