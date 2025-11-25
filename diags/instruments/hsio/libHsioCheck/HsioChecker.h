#ifndef _HSIO_CHECKER_H
#define _HSIO_CHECKER_H

#include "GOemTester.h"

class DiagRegistry;

CCV_STATE HSIO_DefaultCal_Test(int);
CCV_STATE HSIO_BasicBus_Test(int);
CCV_STATE HSIO_Ppmu_Test(int);
CCV_STATE HSIO_Register_Test(int);
CCV_STATE HSIO_Memory_Test(int);
CCV_STATE HSIO_AdcTransfer_Test(int);
CCV_STATE HSIO_Levels_Test(int);
CCV_STATE HSIO_RelayConnect_Test(int);
CCV_STATE HSIO_Communication_Test(int);
CCV_STATE HSIO_DcLBConnect_Test(int);
CCV_STATE HSIO_BIBBFaultAlarm_Test(int, DiagRegistry*);

#endif
