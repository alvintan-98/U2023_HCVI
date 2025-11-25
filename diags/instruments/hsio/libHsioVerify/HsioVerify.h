#ifndef _HSIO_VERIFY_H
#define _HSIO_VERIFY_H

#include "GOemTester.h"

class DiagRegistry;

CCV_STATE HSIO_AdcTransfer_Test(int);
CCV_STATE HSIO_FunctionalLB_Test(int);
CCV_STATE HSIO_Levels_Test(int);
CCV_STATE HSIO_MiscLoopBack_Test(int);
CCV_STATE HSIO_Ppmu_Test(int);
CCV_STATE HSIO_LVDSBusEyeVerify_Test(int);
CCV_STATE HSIO_BIBBFaultAlarm_Test(int, DiagRegistry*);

#endif
