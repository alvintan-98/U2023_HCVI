/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Master Instrument Driver include file for TestExec.
//------------------------------------------------------------------------------

#ifdef __cplusplus

#ifdef _AFXDLL
#undef  EXCLUDE_DATACORE
#else
#define EXCLUDE_DATACORE 1
#undef  PINMAP_IAPI
#endif

#include "Sba/Sba.h"
#include "Gpib/Gpib.h"
#include "MeterMan/MeterMan.h"

#include "DspHr/DspHr.h"
#include "DspHr/DigHr.h"
#include "DspHr/AwgHr.h"
#include "AwgHsb/AwgHsb.h"
#include "DigHsb/DigHsb.h"

#include "Sme/Sme.h"

#include "Hcovi/Hcovi.h"
#include "Hvvi/Hvvi.h"
#include "Ovi/Ovi.h"

#include "Dsq/Dsq.h"
#include "Dpc/Dpc.h"
#include "Ddp/Ddp.h"
#include "Hvdp/Hvdp.h"

#include "Qtmu/Qtmu.h"

#include "FX1/Tmbdfx.h"
#include "FX1/Pecfx.h"

// Testscape does not support DCTM/Pechd/hs/hv
#include "Dctm/Dctm.h"
#include "FX1/Pechv.h"
#include "FX1/Pechs.h"
#include "FX1/Pechd.h"
#include "FX1/PecUnknown.h"
#include "Hsio/Hsio.h"

#include "Qfvi/Qfvi.h"
//  Property sets
#include "Sba/TesterPropertySet.h"
#include "Sba/SbaPropertySet.h"
#include "Sba/SsbaPropertySet.h"
#include "Ovi/ViPropertySet.h"
#include "Hcovi/HcoviPropertySet.h"
#include "Hvvi/HvviPropertySet.h"
#include "DigHsb/DigHsbPropertySet.h"
#include "Qfvi/QfviPropertySet.h"
#include "DspHr/DigHrPropertySet.h"
#include "DspHr/AwgHrPropertySet.h"

#include "ICompatibility.h"
#define  StiTdio    StiIDriver
#define  StiRf      StiIDriver
#define  StiAwgBox  StiIDriver
#define  StiIQBox   StiIDriver
#define  StingRay   StiIDriver
#define  TH_SLOT_TDIO  TH_SLOT_SBB
#define  TH_SLOT_RF    TH_SLOT_RFTRAY
#define  BOX_STINGRAY     BOX_UNUSED1
#define  BOX_AWG          BOX_UNUSED2
#define  BOX_IQ_MODULATOR BOX_UNUSED3
#endif
