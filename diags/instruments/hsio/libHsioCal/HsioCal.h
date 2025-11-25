#ifndef _HSIO_CAL_H
#define _HSIO_CAL_H

#include "GOemTester.h"
class DiagRegistry;

CCV_STATE HSIO_CalStruct_Test(int);
CCV_STATE HSIO_AdcTransfer_Test(int);
CCV_STATE HSIO_Ppmu_Test(int);
CCV_STATE HSIO_Levels_Test(int);
CCV_STATE HSIO_LVDSBusEyeCal_Test(int);
CCV_STATE HSIO_BIBBFaultAlarm_Test(int, DiagRegistry*);
void dlogPassing(void);

#endif
