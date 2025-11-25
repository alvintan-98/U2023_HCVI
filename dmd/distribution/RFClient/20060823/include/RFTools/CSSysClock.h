
#ifndef CSSysClock_H
#define CSSysClock_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"

/*=======================================================*
    This should be called once at startup
 *=======================================================*/
extern void RFTOOLS_LINKSPEC SetCPUSpeed
(
    double CPUMHz       // (Input) CPU speed in MHz
);

/*=======================================================*
    Returns CPU speed from startup call to SetCPUSpeed
 *=======================================================*/
extern double RFTOOLS_LINKSPEC GetCPUSpeed();

/*=======================================================*
    This returns the time in sec since boot
 *=======================================================*/
extern CSFloat64 RFTOOLS_LINKSPEC GetTimeStamp();

/*=======================================================*
    This returns the number of clock ticks since boot
 *=======================================================*/
extern CSFloat64 RFTOOLS_LINKSPEC GetClockTicks();


/*=======================================================*
    Spin until the specified time
    This is a pure CPU burner
    If the time has passed, this returns immediately (if not sooner)
 *=======================================================*/
extern void RFTOOLS_LINKSPEC CSSpinUntil
(
    CSFloat64  endTime      // [in] end time to wait until in seconds (precision is VERY small (nS));
);

/*======================================================================*
    Retrieves the CPU speed from system registry (for WIN32 only)
    - Returns false if registry couldn't be read
 *======================================================================*/
extern CSBoolean RFTOOLS_LINKSPEC CSGetCPUSpeed
(
    CSUInt32& CPUSpeed
);

#endif
