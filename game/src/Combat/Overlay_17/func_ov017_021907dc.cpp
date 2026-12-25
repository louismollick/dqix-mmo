#include <globaldefs.h>

struct PartyOrder_ov017_021907dc { int memberIndices_0_[4]; };
extern "C" void OrderPartyFollowers_ov017_02190884(int leaderIndex, PartyOrder_ov017_021907dc* partyOrder, int* partyCount, int resumeFollowing, int updatePlayerControl, int clearFollowTrails);

// USA: LinkPartyFollowers_ov017_021907dc
extern "C" ARM void LinkPartyFollowers_ov017_021907dc(int gameResources, int leaderIndex, int resumeFollowing, int updatePlayerControl, int clearFollowTrails) {
	PartyOrder_ov017_021907dc partyOrder;
	int partyCount = 0;
	OrderPartyFollowers_ov017_02190884(leaderIndex, &partyOrder, &partyCount, resumeFollowing, updatePlayerControl, clearFollowTrails);
}
