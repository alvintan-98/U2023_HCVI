//---------------------------------------------------------------------------------------------------------------------
// AwgHrCk.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2003-09-18 jvf   SPR 70935 - porting from Cadence
//---------------------------------------------------------------------------------------------------------------------
#pragma once
#include "TraceMessage.h"
//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define STOP_ON_ERROR				"StopOnError"
#define FACTORY_TEST_MODE		"FactoryTestMode"

#define AWGHRCK_AUTONUM -10000  /* Obsolete; use AUTONUM */
#undef  AUTONUM
#define AUTONUM         -10000


//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCE
//---------------------------------------------------------------------------------------------------------------------
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );

extern UINT PMU_CHAN1;

//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
extern bool AwgHrCk (UINT slot);

extern bool AwgHrTemperatureTest(UINT slot);
extern bool AwgHrPllTest(UINT slot);
extern bool AwgHrFpgaRevisionTest(UINT slot);
extern bool AwgHrRegistersTest(UINT slot);
extern bool AwgHrMemoryTest(UINT slot);
extern bool AwgHrDataBusTest(UINT slot);
extern bool AwgHrSyncBusTest(UINT slot);
extern bool AwgHrRelaysTest(UINT slot);

