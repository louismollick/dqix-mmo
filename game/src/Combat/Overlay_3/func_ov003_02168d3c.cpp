#include <globaldefs.h>
extern "C" void* memset(void*, int, unsigned int);
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205d81c;
struct Struct_0201099c_3;
struct MessageWindow_020465c0;
extern "C" void* GetMessageWindow_020421a0();
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" void AppendBankBalanceText_ov003_0216abd8(void*, char*);
extern "C" void func_ov003_02169c3c(void*);
extern "C" int RunBankAmountEntry_ov003_02169eec(void*, void*);
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void CloseTopTextWindows_0205d6e4(TextWindowManager_0205d81c*, int);
extern "C" void* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" int func_ov003_02169938(int, int);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, int, int);
extern "C" void func_020474a8(void*, int, int, char*);
enum { Enum_ov003_02168d3c_228=0xe0, Enum_ov003_02168d3c_2464=0x870, Enum_ov003_02168d3c_6574=0x17de, Enum_ov003_02168d3c_2400=0x800 };
#else
extern "C" void StartMessage_0204500c(void*, int, int, int);
extern "C" void func_02046608(void*, int, int, char*, int, int, unsigned char);
enum { Enum_ov003_02168d3c_228=0xe4, Enum_ov003_02168d3c_2464=0x9a0, Enum_ov003_02168d3c_6574=0x19ae, Enum_ov003_02168d3c_2400=0x960 };
#endif
struct Struct_ov003_02168d3c {
    char unknown_0_[0x64];
    char stringList_64_[0x18];
    char* pTextBuffer_7c_;
    char unknown_80_[Enum_ov003_02168d3c_228-0x80];
    char windowManager_e4_[0x404];
    unsigned char step_4e8_;
    char unknown_4e9_[2];
    unsigned char isGoldTextStale_4eb_;
    unsigned char state_4ec_;
    char unknown_4ed_[2];
    unsigned char digits_4ef_[4];
    unsigned char maxDigits_4f3_[4];
    char unknown_4f7_;
    unsigned int maxGoldAmount_4f8_;
    char unknown_4fc_[0xa4];
    unsigned int goldAmount_5a0_;
};
struct Struct_ov003_02168d3c_2 {
    char unknown_0_[Enum_ov003_02168d3c_2464-8];
    int isOpen_998_;
    int unknown_99c_;
    int messageState_9a0_;
    char unknown_9a4_[Enum_ov003_02168d3c_6574-Enum_ov003_02168d3c_2464-4];
    unsigned char nextPageMarkerCounter_19ae_;
};
struct Struct_ov003_02168d3c_3 { char unknown_0_[0xf68]; unsigned int depositedGold_f68_; unsigned int gold_f6c_; };
static inline void inline_ov003_02168d3c(Struct_ov003_02168d3c_2* arg0, int arg1) {
#if defined(jpn)
    StartMessage_0204500c(arg0,arg1,0);
#else
    StartMessage_0204500c(arg0,arg1,0,0xe3);
#endif
}
static inline void inline_ov003_02168d3c_2(Struct_ov003_02168d3c_2* arg0,int arg1,char* arg2) {
#if defined(jpn)
    func_020474a8(arg0,0xc,arg1,arg2);
#else
    func_02046608(arg0,0xc,arg1,arg2,0xe3,0,1);
#endif
}
// USA: UpdateBankTransaction_ov003_02168d3c
extern "C" ARM void UpdateBankTransaction_ov003_02168d3c(Struct_ov003_02168d3c* bank, void* ticks, int promptMessageId) {
    GameState* gameState=GameState::GetInstance();
    Struct_ov003_02168d3c_2* messageWindow=(Struct_ov003_02168d3c_2*)GetMessageWindow_020421a0();
    Struct_ov003_02168d3c_3* party=(Struct_ov003_02168d3c_3*)GetParty_02010828(gameState);
    if(messageWindow->messageState_9a0_==3) messageWindow->nextPageMarkerCounter_19ae_=0;
    if(bank->step_4e8_==0) {
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)bank->windowManager_e4_,1,1);
        if(promptMessageId==0x3f2) {
            int depositRefusalMessageId=-1;
            if(party->depositedGold_f68_>=0x3b9ac618) depositRefusalMessageId=(short)(promptMessageId+5);
            else if(party->gold_f6c_<1000) depositRefusalMessageId=(short)(promptMessageId+3);
            if(depositRefusalMessageId>=0) {
                memset(bank->pTextBuffer_7c_,0,Enum_ov003_02168d3c_2400);
                int depositRefusalText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(depositRefusalMessageId));
                AppendText_02042058(bank->pTextBuffer_7c_,(const char*)depositRefusalText);
                AppendBankBalanceText_ov003_0216abd8(bank,bank->pTextBuffer_7c_);
                inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
                bank->step_4e8_=3;
                return;
            }
            unsigned int carriedThousands=party->gold_f6c_/1000;
            int depositPlaceValue=1;
            for(int i=3;i>=0;--i) {
                unsigned int depositQuotient=carriedThousands/depositPlaceValue;
                unsigned int nextDepositQuotient=carriedThousands/(depositPlaceValue*10);
                bank->maxDigits_4f3_[i]=depositQuotient-nextDepositQuotient*10;
                depositPlaceValue*=10;
            }
            bank->maxGoldAmount_4f8_=carriedThousands*1000;
        } else if(promptMessageId==0x3fc) {
            int withdrawalRefusalMessageId=-1;
            if(party->depositedGold_f68_==0) withdrawalRefusalMessageId=(short)(promptMessageId+3);
            else if(party->gold_f6c_>=0x989298) withdrawalRefusalMessageId=(short)(promptMessageId+4);
            if(withdrawalRefusalMessageId>=0) {
                memset(bank->pTextBuffer_7c_,0,Enum_ov003_02168d3c_2400);
                int withdrawalRefusalText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(withdrawalRefusalMessageId));
                AppendText_02042058(bank->pTextBuffer_7c_,(const char*)withdrawalRefusalText);
                AppendBankBalanceText_ov003_0216abd8(bank,bank->pTextBuffer_7c_);
                inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
                bank->step_4e8_=3;
                return;
            }
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow,0,party->depositedGold_f68_);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow,0,0);
            unsigned int withdrawableThousands=party->depositedGold_f68_/1000;
            unsigned int heldThousands=party->gold_f6c_/1000;
            int withdrawalPlaceValue=1;
            if(0x270f-heldThousands<withdrawableThousands) withdrawableThousands=0x270f-heldThousands;
            for(int i=3;i>=0;--i) {
                unsigned int withdrawalQuotient=withdrawableThousands/withdrawalPlaceValue;
                unsigned int nextWithdrawalQuotient=withdrawableThousands/(withdrawalPlaceValue*10);
                bank->maxDigits_4f3_[i]=withdrawalQuotient-nextWithdrawalQuotient*10;
                withdrawalPlaceValue*=10;
            }
            bank->maxGoldAmount_4f8_=withdrawableThousands*1000;
        }
        int promptText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString((short)promptMessageId));
        inline_ov003_02168d3c(messageWindow,promptText);
        bank->step_4e8_++;
    } else if(bank->step_4e8_==1) {
        if(messageWindow->messageState_9a0_==3) {
            func_ov003_02169c3c(bank);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)bank->windowManager_e4_,0,0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)bank->windowManager_e4_,2,0);
            bank->step_4e8_++;
        }
    } else if(bank->step_4e8_==2) {
        int entryResult=RunBankAmountEntry_ov003_02169eec(bank,ticks);
        if(entryResult==-1) return;
        if(entryResult==-2) {
            CloseTopTextWindows_0205d6e4((TextWindowManager_0205d81c*)bank->windowManager_e4_,1);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)bank->windowManager_e4_,1,1);
            memset(bank->pTextBuffer_7c_,0,Enum_ov003_02168d3c_2400);
            int cancelText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(0x406));
            AppendText_02042058(bank->pTextBuffer_7c_,(const char*)cancelText);
            AppendBankBalanceText_ov003_0216abd8(bank,bank->pTextBuffer_7c_);
            inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
            bank->step_4e8_++;
            return;
        }
        if(entryResult!=0) return;
        CloseTopTextWindows_0205d6e4((TextWindowManager_0205d81c*)bank->windowManager_e4_,1);
        void* menuWindow=FindTextWindow_0205d81c((TextWindowManager_0205d81c*)bank->windowManager_e4_,1);
        *(unsigned short*)((char*)menuWindow+0xc2)=1;
        bool isCompleted=false;
        bool isOverLimit=false;
        int resultMessageId=(short)promptMessageId;
        if(resultMessageId==0x3f2) {
            if(party->depositedGold_f68_+bank->goldAmount_5a0_>0x3b9ac618) {
                isOverLimit=true;
                resultMessageId=(short)(resultMessageId+4);
            } else if(func_ov003_02169938((int)bank,-bank->goldAmount_5a0_)) {
                isCompleted=true;
                party->depositedGold_f68_+=bank->goldAmount_5a0_;
            }
        } else if(resultMessageId==0x3fc) {
            if(bank->goldAmount_5a0_<=party->depositedGold_f68_) {
                if(party->gold_f6c_+bank->goldAmount_5a0_>0x98967f) {
                    isOverLimit=true;
                    resultMessageId=(short)(resultMessageId+4);
                } else {
                    party->depositedGold_f68_-=bank->goldAmount_5a0_;
                    func_ov003_02169938((int)bank,bank->goldAmount_5a0_);
                    isCompleted=true;
                }
            }
        }
        if(isCompleted) {
            bank->isGoldTextStale_4eb_=1;
            memset(bank->pTextBuffer_7c_,0,Enum_ov003_02168d3c_2400);
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow,0,bank->goldAmount_5a0_);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow,0,0);
            int completedText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString((short)(resultMessageId+1)));
            inline_ov003_02168d3c_2(messageWindow,completedText,bank->pTextBuffer_7c_);
            AppendBankBalanceText_ov003_0216abd8(bank,bank->pTextBuffer_7c_);
            inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
            bank->step_4e8_++;
        } else if(isOverLimit) {
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow,0,0x3b9ac618-party->depositedGold_f68_);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow,0,0);
            int overLimitText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(resultMessageId));
            inline_ov003_02168d3c_2(messageWindow,overLimitText,bank->pTextBuffer_7c_);
            AppendBankBalanceText_ov003_0216abd8(bank,bank->pTextBuffer_7c_);
            inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
            bank->step_4e8_++;
        } else {
            memset(bank->pTextBuffer_7c_,0,Enum_ov003_02168d3c_2400);
            int retryText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString((short)(resultMessageId+2)));
            AppendText_02042058(bank->pTextBuffer_7c_,(const char*)retryText);
            retryText=((int)((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(resultMessageId));
            AppendText_02042058(bank->pTextBuffer_7c_,(const char*)retryText);
            inline_ov003_02168d3c(messageWindow,(int)bank->pTextBuffer_7c_);
            for(int i=0;i<4;++i) bank->digits_4ef_[i]=0;
            bank->goldAmount_5a0_=0;
            bank->step_4e8_=1;
        }
    } else if(bank->step_4e8_==3) {
        if(messageWindow->isOpen_998_==0) { bank->state_4ec_=6; bank->step_4e8_=0; }
    }
}
