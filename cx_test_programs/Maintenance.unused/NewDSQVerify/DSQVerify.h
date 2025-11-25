/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifdef  WIN32
#include "resource.h"
extern UINT g_firstBoardSlot;
extern UINT g_firstDsqBoard;
extern bool g_passFlag;
#else
DRIVER_API BOOL DsqVerify(int slot, VERIFY_TYPE type, unsigned long * abort_flag);
#endif

#define DSQ_VER_VERSION_NUMBER	"1.0.0"

// Macro Definitions DpcSys * Dpc::GetDpcBoard(UINT slot)
#define GETDPCREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
#define GETDSQADDR(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetRegAddr ((address));

#define DSQ_VERIFY_PATTERN_NAME "DSQVerify_pattern.do"
#define TMU_VERIFY_PATTERN_NAME "TMUVerify_pattern.do"
#define FACTORY_TEST_MODE		"FactoryModeON"
#define SKIP_TMU_TEST			"SkipTMUVerify"
#define SKIP_DSQ_TEST			"SkipDSQVerify"

typedef struct
{
  double    DrvStartRise;
  double    DrvStartFall;
  double    DrvEndRise;
  double    DrvEndFall;
  double    DrvEnable;
  double    DrvDisable;
  double    CmpStartRise;
  double    CmpStartFall;
  double    CmpEndRise;
  double    CmpEndFall;

  double    DrvStartRise2;      // 2nd set only used by odd channels (zero-base)
  double    DrvStartFall2;
  double    DrvEndRise2;
  double    DrvEndFall2;
  double    DrvEnable2;
  double    DrvDisable2;
  double    CmpStart2;
  double    CmpEnd2;

} all_delays;           // one set for each channel

#define TSET1        "TSET1"
#define TSET2        "TSET2"
#define ALLPINS      "Allpins"

#define MAX_DPC				16
#define MAX_CHAN			(MAX_DPC * 16)
#define MCLOCK_FREQ			100.0e6
#define PATTERN_TIME_OUT	1000.0
#define NUM_VERNIERS		4
#define CAL_ERROR_VAL		-0.001
#define NUM_FAILS			100

#define RISE_RISE_LIMIT		1.0
#define FALL_FALL_LIMIT		1.5
#define RISE_FALL_LIMIT		2.5
#define FALL_RISE_LIMIT		2.5
#define POS_PW_LIMIT		2.5
#define NEG_PW_LIMIT		2.5
#define JITTER_LIMIT		0.7
#define FREQ_ACC_LIMIT		0.7
#define FREQ_PPM_LIMIT		100.0

#define NEGATIVE_TMU_MEASURE_LIMIT	-0.75
#define FACTORY_MODE_CORRECTION		0.95

#define NUM_TMU_AVG 		10
#define MEASURE_TIME_OUT	5000		// 5 Seconds Time Out
