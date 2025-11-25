/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */

#ifndef CheckMeter_H
#define CheckMeter_H

#include "GOemTester.h"
#include "dmm/diag/DMMDiag.h"

CCV_STATE CheckMeter (UINT sbaSlot);
CCV_STATE PhxCheckMeter (UINT thctlSlot);
double    GetTimeout();
const unsigned int  THCTL_SLOT_NUM = 30;
const unsigned int  DMM34401_SLOT_NUM = 208;

#define METER_BOX	22
#undef  AUTONUM
#define AUTONUM         -10000
#define METERCK_AUTONUM -10000
#endif
