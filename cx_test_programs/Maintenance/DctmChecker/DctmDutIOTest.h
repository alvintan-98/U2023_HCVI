//***************************************************************
//
//  Module : DctmDutIoTest.h
//  Purpose: Header file for DctmDutIoTest.cpp
//
//  This file is used in both dctm_ck and connect_ck,
//  any changes need to be tested in both.
//
//***************************************************************

#ifndef   INCLUDED_DCTMDUTIOTEST_H
#define   INCLUDED_DCTMDUTIOTEST_H

#include "UilbDutSiteChecker.h"      // For trumped_result

/////////////////////////////////////////////////////////////////
// Don't know equvalents for these in Cadence (for Connect_ck)
// ... defined using ">" to avoid compiler "always true" messages 

#ifndef     EVt_CONNECTED_TO_TESTER
#define     EVt_CONNECTED_TO_TESTER  (tester->IsEmulating())
#endif /* ! EVt_CONNECTED_TO_TESTER */

#undef  AUTONUM
#define AUTONUM (-1000)

#define HYDRA_TP_CNTL_REG   0x45
#define TP1_DRIVE_0     0x2a00
#define TP1_DRIVE_1     0x2b00
#define TP2_DRIVE_0     0x002a
#define TP2_DRIVE_1     0x002b
#define CHICKLET_LED_ON 1
#define DZ_ENB          0x20
#define AC_ENB          0x40
#define DC_ENB          0x80
#define DZ1_ENB         2
#define DZ2_ENB         4
#define DZ3_ENB         8
#define DZ4_ENB         0x10
#define TP1             0x20
#define TP2             0x40
#define DC_ENB          0x80

bool Dctmck_DutIO_Present_HP3458A(UINT SLOT);
bool Dctmck_DutIO_Present_DUT_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
bool Dctmck_DutIO_Present_DCTM_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
bool Dctmck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
bool DCTMXck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
bool DelayValidation(int SLOT);
bool BusyValidation(int SLOT);
bool ErrorValidation(int SLOT);
bool IsDvmChannelCardInstalled();

#endif /* INCLUDED_DCTMDUTIOTEST_H */

