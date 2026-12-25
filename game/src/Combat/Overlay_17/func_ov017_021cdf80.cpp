#include <globaldefs.h>

extern "C" void func_ov017_021c83a0(void);
extern "C" void func_ov017_021c6378(void* arg0);
extern "C" void func_ov017_021c66e8(char* arg0);
extern "C" void func_ov017_021ca2f8(unsigned char arg0);
extern "C" void func_ov017_021ca3c4(void* arg0);
extern "C" void func_ov017_021ca534(void* arg0);
extern "C" void func_ov017_021ca81c(void* arg0);
extern "C" void func_ov017_021ca9bc(void* arg0);
extern "C" void func_ov017_021caea8(void* arg0);
extern "C" void func_ov017_021cb5f8(void* arg0);
extern "C" void QueueBattleMemberStatusPackets_ov017_021c6bc8(void);
extern "C" void func_ov017_021c6d50(void);
extern "C" void func_ov017_021c6ff0(void);
extern "C" void func_ov017_021c71a4(void);
extern "C" void func_ov017_021c7484(void);
extern "C" void func_ov017_021c7b8c(void);
extern "C" void func_ov017_021cbbd0(unsigned char* arg0);

// USA: SendBattleState_ov017_021cdf80
extern "C" ARM void SendBattleState_ov017_021cdf80(char* battle, unsigned char isLateJoin) {
    func_ov017_021c83a0();
    func_ov017_021c6378(battle);
    func_ov017_021c66e8(battle);
    func_ov017_021ca2f8(isLateJoin);
    func_ov017_021ca3c4(battle + 0x1b0 + 0x8000);
    func_ov017_021ca534(battle + 0x1b0 + 0x8000);
    func_ov017_021ca81c(battle + 0x1b0 + 0x8000);
    func_ov017_021ca9bc(battle + 0x1b0 + 0x8000);
    func_ov017_021caea8(battle + 0x1b0 + 0x8000);
    func_ov017_021cb5f8(battle + 0x1b0 + 0x8000);
    QueueBattleMemberStatusPackets_ov017_021c6bc8();
    func_ov017_021c6d50();
    func_ov017_021c6ff0();
    func_ov017_021c71a4();
    func_ov017_021c7484();
    func_ov017_021c7b8c();
    func_ov017_021cbbd0((unsigned char*)battle);
}
