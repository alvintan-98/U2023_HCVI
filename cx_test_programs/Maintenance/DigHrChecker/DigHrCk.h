//---------------------------------------------------------------------------------------------------------------------
// DigHrCk.h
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

#undef  AUTONUM
#define AUTONUM -10000

#define DIGHR_MEMSIZE (1024 * 512)

//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCE
//---------------------------------------------------------------------------------------------------------------------
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );


//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
extern bool DigHrCk (UINT slot);

// These return true=pass, false=fail
bool        DigHrTemperatureTest(UINT slot);
bool        DigHrPllTest(UINT slot);
bool        DigHrRegistersTest(UINT slot);
bool        DigHrMemoryTest(UINT slot);
bool        DigHrDataBusTest(UINT slot);
bool        DigHrSyncBusTest(UINT slot);
bool        DigHrRelaysTest(UINT slot);
bool        BurstRead (UINT slot, int maxBurstSize); 
bool        ExhaustiveBurstRead(UINT slot);


