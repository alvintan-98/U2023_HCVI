/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Master Board and Box include file for the test configuration and inventory.
//------------------------------------------------------------------------------

#ifdef __cplusplus

#include "../AwgHsb/AwgHsbBoard.h"
#include "../DigHsb/DigHsbBoard.h"
#include "../DspHr/DspHrBoard.h"
#include "../Hvdp/HvdpBoard.h"
#include "../Hcovi/HcoviBoard.h"
#include "../Hvvi/HvviBoard.h"
#include "../Ovi/ViBoard.h"
#include "../Sba/SbaBoard.h"
#include "../Sme/SmeBox.h"
#include "../FX1/PecfxBoard.h"

#ifndef    WIN32
// Testscape does not support DCTM, PecHD/HS/HV, HSIO
#include "../Dctm/DctmBoard.h"
#include "../FX1/PechvBoard.h"
#include "../FX1/PechsBoard.h"
#include "../FX1/PechdBoard.h"
#include "../FX1/PecUnknownBoard.h"
#include "../Hsio/HsioBoard.h"
#else
#include "../Pmux/PmuxBoard.h"
#endif /* !WIN32 */

#include "../FX1/TmbdfxBoard.h"
#include "../Qtmu/QtmuBoard.h"
#include "../Qfvi/QfviBoard.h"
#endif
