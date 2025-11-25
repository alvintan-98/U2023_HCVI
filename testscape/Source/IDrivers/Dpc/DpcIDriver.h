/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DpcIDriver_H
#define DpcIDriver_H

#include "DpcBoard.h"
#include "../Dsq/DsqBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Dpc primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Dpc board register map.

extern STISTATUS DpcSetPmuForceCMFactor   (UINT slot, DDP_PMU_I_RANGE range, double gain, double offset);

extern double    ApplyPmuCalForce       (UINT slot, DDP_PMU_I_RANGE range, double mag);
extern double    ApplyPmuCalMeasure     (UINT slot, DDP_PMU_I_RANGE range, double mag);
extern double    ApplyPmuCMCalMeasure   (UINT slot, DDP_PMU_I_RANGE range, double mag, double volts);
extern double    ApplyReferenceCal      (UINT slot, UINT pin, DDP_REF ref, double mag);
extern double    GetPinDelayCal         (UINT slot, UINT pin, DDP_PIN_DELAYS delay);
extern double    GetMultiplexedPinDelayCal (UINT slot, UINT pin, DDP_PIN_DELAYS delay);
extern double    GetTmuDelayCal         (UINT slot, UINT pin, DDP_TMU_DELAYS delay);
extern double    GetTmuBaseDelayCal     (UINT slot, DDP_TMU_DELAYS delay);

extern void ShadowPmuForce  (UINT slot, double value, PMU_CHANNEL_MODE mode, DDP_PMU_I_RANGE currentRange);
extern void ShadowPmuMeasure(UINT slot, double value);
extern double GetShadowPmuForce  (UINT slot);
extern void ShadowPmuChannelRelay (UINT slot, const int pinNum,unsigned short state, unsigned short mask);
extern void ShadowPmuBoardRelay (UINT slot, unsigned short state, unsigned short mask);

extern void ShadowTMUStartEnable(UINT slot, unsigned short mask);
extern void ShadowTMUStartSelect(UINT slot, unsigned short mask);


extern void ShadowRefValue(UINT slot, int pin, const DDP_REF ref, const double value);
extern void  GetShadowPinTimingValues (UINT slot, int pin, const int tsetNum, const DDP_TIMING_EDGE edgeType, 
     double * startTime, double * stopTime);
extern void	ShadowPinFormat(UINT slot, int pin, const DDP_FORMAT format);
extern void	GetShadowPinFormat(UINT slot, int pin, DDP_FORMAT * format);

extern void ShadowPinControl(UINT slot, int pin, const DDP_PIN_VALUE pinValue, const int value);
extern void GetShadowedPinControl(UINT slot, int pin, const DDP_PIN_VALUE pinValue, int *value);


extern void ShadowPinClock(UINT slot, int pin, const DDP_CLOCK_SET clock);
extern void GetShadowPinClock(UINT slot, int pin, DDP_CLOCK_SET *clock);

extern void ShadowPinData(UINT slot, int pin,const DDP_PIN_DATA kaData);

extern void ShadowPinFailCount (UINT slot, int pin, UINT failCount);
extern void ShadowPinFailMasked(UINT slot, int pin, BOOL masked);
#ifdef __cplusplus
extern void ShadowPinKa(UINT slot, int pin, const BOOL ka);
extern void GetShadowPinMx(UINT slot, int pin, BOOL *mx);

extern void ShadowPinHv(UINT slot, int pin, const BOOL hv);
extern void GetShadowedPpmuFmode (UINT slot,const int pinNum, PPMU_FORCE_MODE *mode);


extern BOOL DpcSyncShadow (UINT slot);
extern StiDpcBoard* DpcGetTestHeadBoard (UINT slot);
extern StiDsqBoard* GetDpcDsqBoard (UINT slot);
#endif
#endif
