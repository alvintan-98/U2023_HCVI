/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifndef DDP_IDRIVER_H
#define DDP_IDRIVER_H

#ifdef __cplusplus
#include "../../Core/DynamicDigital/Include/Pattern.h"
#include "msd/Core/Include/Label.h"
#include "msd/Core/Include/PatternExecMode.h"
#include "msd/Core/Include/DDTypes.h"
#include "msd/Core/Include/PatternDll.h"
#include "msd/Core/Include/ChannelMapList.h"
#include "msd/Core/Include/Dlink.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/WaveTypeList.h"
#include "msd/Core/Include/SourceFile.h"
#include "msd/Core/Include/LowSpeedModeData.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"
#include "../DynamicDigital/Include/DpcSys.h"
#include "../DynamicDigital/Include/DsqSys.h"
#include "../../Core/DynamicDigital/Include/PatternList.h"
#include "msd/Core/Include/Label.h"
#include "msd/Core/Include/PatternExecMode.h"
#include "msd/Core/Include/DDTypes.h"
#include "msd/Core/Include/PatternDll.h"
#include "msd/Core/Include/ChannelMapList.h"
#include "msd/Core/Include/Dlink.h"
#include "msd/Core/Include/WaveTypeList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/SourceFile.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/LowSpeedModeData.h"
#include "msd/Core/Include/port.h"
#else
#include "DdpCommon.h"
#endif

#include "../GIDrivers.h"
#include "MSVSDefs.h"
#include "include/memory.h"

#ifdef __cplusplus         
#include "TraceMessage.h"
#endif

typedef struct {
    BOOL selected;
    DsqSys *dsq;
} DDP_CAGE;

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Ddp board register map.

#define    DDP_MAX_SITES    32

// Hardware System
	extern int numDsqs;								// number of dsq's
	extern int dsqSlot[MAX_DSQ_BOARDS];				// dsquencer slots

	extern int numDpcs;								// number of pcd's
	extern int dpcSlot[MAX_DPC_BOARDS];

	extern int maxPin;
	
// storage to map channel map to pinlist, pin cards or pin masks

#ifdef __cplusplus
	extern HVDP_MODE HVDP_Mode [MAX_DIG_PINS];	// deafault = io;
//	extern DDP_SYNBUS_STATUS	SyncBusLine[8];
	extern DDP_SYNBUS_STATUS	SyncBusLineEx[OEM_CAGES][8];


//////////////////////////////////////////////////////////////
	extern DpcSys	*dpcList[MAX_DPC_BOARDS+1];

	typedef void ErrorHandler(unsigned int error, const char * fname, const char * memo);
	extern ErrorHandler * m_ErrorHandler;
	extern unsigned int errorCode;	

//	extern PatternList patternList;
	extern unsigned int debugFlag;	

	extern DDP_CAGE cage_list[MAX_DSQ_BOARDS];

	C_DRIVER_API IDRIVERS_API  void DdpOnErrorHandler (ErrorHandler * error);
	C_DRIVER_API IDRIVERS_API  const char * DdpGetErrorMessage(const int code);

#endif

#endif //DDP_IDRIVER_H

