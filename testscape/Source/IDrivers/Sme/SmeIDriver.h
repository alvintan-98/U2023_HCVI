/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef SmeIDriver_H
#define SmeIDriver_H

//include "SmeBoard.h"
#include "../GIDrivers.h"
#include "SmeBox.h"



//-----------------------------------------------------------------------------
// Sme primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

C_DRIVER_API IDRIVERS_API STISTATUS SmeGateOff (UINT box);
C_DRIVER_API IDRIVERS_API STISTATUS SmeBoxInit (UINT box);
C_DRIVER_API IDRIVERS_API BOOL      SmeIsSme   (UINT box);
C_DRIVER_API IDRIVERS_API int SmeGetGpibAddress(UINT box);
C_DRIVER_API IDRIVERS_API StiSmeBox *GetSmeBoxPtr(UINT box);


#endif
