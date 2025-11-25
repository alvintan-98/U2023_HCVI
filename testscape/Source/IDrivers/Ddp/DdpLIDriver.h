/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------
#ifndef DDP_LIDRIVER_H
#define DDP_LIDRIVER_H
#include "DdpIDriver.h"

#ifdef __cplusplus
#endif
//	C_DRIVER_API IDRIVERS_API  STISTATUS DdpSetChannelMapList( const ChannelMapList * mapList );


#ifdef __cplusplus
	C_DRIVER_API IDRIVERS_API  int DdpDoPatternDump   ( PatternFile *patternFile, FILE *cFile, int flags );
	C_DRIVER_API IDRIVERS_API  STISTATUS DdoInitXcodeBits (const unsigned int addr);
#endif


#endif //LIDRIVER_H
