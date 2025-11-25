#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013-2014 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of         //
//                   The United States.                                  //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author     : Ming Fu
// Module     : MPT_PatternSupport.h
// Created    : 01/08.2013
// Description: Class defintion for MPT instrument PE Functional Tests
//
// History    : 01/08/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iterator>
#include <fstream>
#include <string>
#include <algorithm>
#include <cmath>
#include <vector>

#include "utl_PinML.h"               // for utl_IPinML

#include "dev/PinGroupFilter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "dev/DcvTaskBase.h"

#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  // MP1 register defs
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "UnisonDlog.h"


namespace DCV {
	// Used for "captureType" argument in the functions below.
  unsigned const FailCapture = 0;
  unsigned const DataCapture = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
}

///////////////////////////////////////////////////////////////////////
// Pattern No LB Verify
///////////////////////////////////////////////////////////////////////

// PE Func setup
class MPT_PatNoLB_Setup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_Setup() {};
	virtual ~MPT_PatNoLB_Setup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// PE Func cleanup
class MPT_PatNoLB_Cleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_Cleanup() {};
	virtual ~MPT_PatNoLB_Cleanup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern All 0 verify
class MPT_PatNoLB_All0 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_All0() {};
	virtual ~MPT_PatNoLB_All0() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern All 1 verify
class MPT_PatNoLB_All1 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_All1() {};
	virtual ~MPT_PatNoLB_All1() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern Walking 0 verify
class MPT_PatNoLB_Walk0 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_Walk0() {};
	virtual ~MPT_PatNoLB_Walk0() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern Walking 1 verify
class MPT_PatNoLB_Walk1 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_Walk1() {};
	virtual ~MPT_PatNoLB_Walk1() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Toggle Pattern verify
class MPT_PatNoLB_Toggle : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_Toggle() {};
	virtual ~MPT_PatNoLB_Toggle() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Run a user-specified diag pattern
class MPT_PatNoLB_UserPat : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_UserPat() {};
	virtual ~MPT_PatNoLB_UserPat() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class MPT_PatNoLB_UserPatTimingBlock : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_UserPatTimingBlock() {};
	virtual ~MPT_PatNoLB_UserPatTimingBlock() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class MPT_PatNoLB_UserPatVarTiming : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_UserPatVarTiming() {};
	virtual ~MPT_PatNoLB_UserPatVarTiming() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class MPT_PatNoLB_UserPat2 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_UserPat2() {};
	virtual ~MPT_PatNoLB_UserPat2() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class MPT_PatNoLB_ExecPat : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_ExecPat() {};
	virtual ~MPT_PatNoLB_ExecPat() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class MPT_PatNoLB_UserPat193 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatNoLB_UserPat193() {};
	virtual ~MPT_PatNoLB_UserPat193() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual bool ExecutePerSlot(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class PSM5_MP1_PatternVrf : public LTXC::DCVAPI::DcvTaskBase
{
public:
	PSM5_MP1_PatternVrf() {};
	virtual ~PSM5_MP1_PatternVrf() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


///////////////////////////////////////////////////////////////////////
// Pattern With LB Verify
///////////////////////////////////////////////////////////////////////
//
// PE Func setup
class MPT_PatLB_Setup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Setup() {};
	virtual ~MPT_PatLB_Setup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// PE Func cleanup
class MPT_PatLB_Cleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Cleanup() {};
	virtual ~MPT_PatLB_Cleanup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern All 0 verify
class MPT_PatLB_All0 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_All0() {};
	virtual ~MPT_PatLB_All0() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern All 1 verify
class MPT_PatLB_All1 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_All1() {};
	virtual ~MPT_PatLB_All1() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern Walking 0 verify
class MPT_PatLB_Walk0 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Walk0() {};
	virtual ~MPT_PatLB_Walk0() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Pattern Walking 1 verify
class MPT_PatLB_Walk1 : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Walk1() {};
	virtual ~MPT_PatLB_Walk1() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Walking 1/0 Short Pattern verify
class MPT_PatLB_Walk10Short : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Walk10Short() {};
	virtual ~MPT_PatLB_Walk10Short() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Walking 1/0 Long Pattern verify
class MPT_PatLB_Walk10Long : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Walk10Long() {};
	virtual ~MPT_PatLB_Walk10Long() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// Toggle Pattern verify
class MPT_PatLB_Toggle : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_PatLB_Toggle() {};
	virtual ~MPT_PatLB_Toggle() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


//******************************************************************
// Firmware Verify
//******************************************************************

// FwVrf: setup
class MPT_FwVrf_Setup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_Setup() {};
	virtual ~MPT_FwVrf_Setup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: cleanup
class MPT_FwVrf_Cleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_Cleanup() {};
	virtual ~MPT_FwVrf_Cleanup() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Min and Max Period verify
class MPT_FwVrf_MinMaxPeriod : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_MinMaxPeriod() {};
	virtual ~MPT_FwVrf_MinMaxPeriod() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  SDR and DDR verify
class MPT_FwVrf_SeqSdrDdr : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_SeqSdrDdr() {};
	virtual ~MPT_FwVrf_SeqSdrDdr() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  IOS Mask verify
class MPT_FwVrf_IosMask : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_IosMask() {};
	virtual ~MPT_FwVrf_IosMask() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Back-to-Back Loops verify
class MPT_FwVrf_BackToBackLoop : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_BackToBackLoop() {};
	virtual ~MPT_FwVrf_BackToBackLoop() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Min and Max Repeat verify
class MPT_FwVrf_MinMaxRepeat : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_MinMaxRepeat() {};
	virtual ~MPT_FwVrf_MinMaxRepeat() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Back-to-Back Jumps verify
class MPT_FwVrf_BackToBackJump : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_BackToBackJump() {};
	virtual ~MPT_FwVrf_BackToBackJump() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Halt-Fail Opcode verify
class MPT_FwVrf_HaltFailOpcode : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_HaltFailOpcode() {};
	virtual ~MPT_FwVrf_HaltFailOpcode() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Min and Max Loop verify
class MPT_FwVrf_MinMaxLoop : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_MinMaxLoop() {};
	virtual ~MPT_FwVrf_MinMaxLoop() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  Nested Loops verify
class MPT_FwVrf_NestedLoops : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_NestedLoops() {};
	virtual ~MPT_FwVrf_NestedLoops() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf:  T0 Offset verify
class MPT_FwVrf_T0Offset : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_T0Offset() {};
	virtual ~MPT_FwVrf_T0Offset() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Match loop verify
class MPT_FwVrf_MatchLoop : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_MatchLoop() {};
	virtual ~MPT_FwVrf_MatchLoop() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Match loop with Halt on Fail verify
class MPT_FwVrf_MatchLpHaltFail : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_MatchLpHaltFail() {};
	virtual ~MPT_FwVrf_MatchLpHaltFail() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Pin state test
class MPT_FwVrf_PinState : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_PinState() {};
	virtual ~MPT_FwVrf_PinState() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Pin Mode test
class MPT_FwVrf_PinMode : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_PinMode() {};
	virtual ~MPT_FwVrf_PinMode() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Halt test
class MPT_FwVrf_HaltOpcode : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_HaltOpcode() {};
	virtual ~MPT_FwVrf_HaltOpcode() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Halt on Count test
class MPT_FwVrf_HaltOnCount : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_HaltOnCount() {};
	virtual ~MPT_FwVrf_HaltOnCount() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: Keep Alive test
class MPT_FwVrf_KeepAlive : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_KeepAlive() {};
	virtual ~MPT_FwVrf_KeepAlive() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// FwVrf: DCM Capture Map test
class MPT_FwVrf_DcmCaptureMap : public LTXC::DCVAPI::DcvTaskBase
{
public:
	MPT_FwVrf_DcmCaptureMap() {};
	virtual ~MPT_FwVrf_DcmCaptureMap() {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define PAT_DIAG_DEBUG(verbose, x, y)                                           \
do {                                                                            \
    if (verbose) {                                                              \
        cout << left << setfill(' ') << setw(35) << (x) << ": " << (y) << endl; \
    }                                                                           \
} while(false)

#define MAX_MEM_CH 72

struct Status {
  LTXC::Core::HwStatus::ItemPtr itemPtr;
  int slot;

  Status(LTXC::Core::HwStatus::ItemPtr itemPtr, int slot) : itemPtr(itemPtr), slot(slot) {}
};
typedef std::vector<Status> Statuses;

void PatternTrainingInit(const utl_IPinML& iPins);
void SaveOrigRegVal(const utl_IPinML& iPins, int verbose);
void RestoreOrigRegVal(const utl_IPinML& iPins, int verbose);
void SerdesReset(const utl_IPinML& iPins, int verbose);
void FullReset(const utl_IPinML& iPins, int verbose);
bool CheckLoadBoard(const utl_IPinML& iPins, int verbose);
bool CheckSerdesAlive(const utl_IPinML& iPins, int verbose);
int  CheckCapBusy(const utl_IPinML& iPins, int verbose);
bool Load(const utl_IPinML& iPins, char const *fileName, int verbose);
void Unload(const utl_IPinML& iPins);
bool Start(const utl_IPinML& iPins, char const *seqName,
           double timeout, bool checkFailCnt,
           bool doStartBurst, int verbose);
bool SeqSetup(const utl_IPinML& iPins, bool NoLB, int testVectCnt,
              int captureType, int verbose);
void DcvPatternSetup(const utl_IPinML& iPins, int verbose);
void DcvPatternCleanup(const utl_IPinML& iPins);
void PeLoopbackSetup(const utl_IPinML& iPins);
void PrintVectData(string strName, int vectorLen, int *data[72], int direction);
void ClearFailCounters(const utl_IPinML& iPins, int verbose);
void ClearCaptureCounter(const utl_IPinML& iPins, int verbose);
bool CheckFailPinCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog);  // Deprecated
bool CheckPinFailCnt2(const utl_IPinML& iPins, int expFailCnt, bool dlog);
bool CheckGlobalFailCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog,
                        int verbose);
bool CheckCaptureFailCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog,
                         int verbose);
bool CheckCycleCnt(const utl_IPinML& iPins, unsigned long long  expCycleCntA,
                   bool dlog, int verbose);
bool DisplayCounters(const utl_IPinML& iPins);
bool checkGFC(const utl_IPinML& iPins, unsigned expectVal);
bool CheckTxVectorCnt(const utl_IPinML& iPins, bool dlog,
                      const unsigned long long testVectCnt, int verbose);
bool CheckRxVectorCnt(const utl_IPinML& iPins, bool dlog,
                      const unsigned long long testVectCnt, int verbose, int captureType);
void ClearTxMemData(const utl_IPinML& iPins, int startAddr,
                    int clearLen, int dumpLen, int verbose);
void ClearRxMemData(const utl_IPinML& iPins, int startAddr,
                    int clearLen, int dumpLen, int verbose, int captureType);
bool GetTxMemRawData(int slot, LTXC::Core::Register &reg, unsigned int startAddr,
                     int dataLen, int *rdData, int verbose);
bool GetRxMemRawData(int slot, LTXC::Core::Register &reg, unsigned int startAddr,
                     int dataLen, int *rdData, int verbose, int captureType);
bool GetRxMemVectPattern(int slot, LTXC::Core::Register &reg, unsigned int startAddr,
                         int vectorLen, int direction, int wordn,
                         int *testPatData[72], int *rdData[72], int verbose,
                         bool NoLB, int captureType);
void PrintMemoryData(int slot, string memName, int startAddr,
                     unsigned int dataLen, int *data);
string GetDutPinName(int chNum);
int GetRxDutPin(int txDutPin);
int GetRxMemCh(int txMemCh);
int GetMemCh(int dutPin);
bool checkPatternBusy(LTXC::Core::Register &reg, int verbose);

