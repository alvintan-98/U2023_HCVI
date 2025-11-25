/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DsqIDriver_H
#define DsqIDriver_H

#include "DsqBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Dsq primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Dsq board register map.

// TMU
extern void ShadowTMUMode(UINT slot, DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler);
extern void ShadowTMURange (UINT slot, DDP_TMU_RANGES range);
extern void ShadowTMUFreqCount (UINT slot, const double count);
extern void ShadowTMUMUXSelect (UINT slot, unsigned short select);
extern void ShadowTMUHOLDOFF (UINT slot, unsigned short set_def, double value);
extern void ShadowTMUError(UINT slot, DDP_TMU_ERROR errorCode);
// CLOCKs
extern void ShadowC0(UINT slot, int pin, UINT val);
extern void GetShadowC0(UINT slot, int pin, UINT * val);
extern void ShadowT0(UINT slot, int pin, UINT val);
extern void GetShadowT0(UINT slot, int pin, UINT * val);
extern void ShadowMasterClock(UINT slot, int src, double freq);
extern void GetShadowMasterClock(UINT slot, int* src, double* freq);
extern void ShadowA0Clock(UINT slot, UINT divider);
extern void ShadowA1Clock(UINT slot, UINT divider);
extern void GetShadowHRamSetup  (UINT slot, DDP_HRAM_STORAGE_MODE *storageMode, DDP_HRAM_DATA_MODE *dataMode, DDP_HRAM_STORE_TYPE *storeType);



//KA, Flags, HRAM, and Runtime
extern BOOL DsqSyncShadow (UINT slot);


#ifdef __cplusplus
extern StiDsqBoard* DsqGetTestHeadBoard (UINT slot);
#endif
extern BOOL DsqDetectTmu (UINT slot);
                              
#endif
