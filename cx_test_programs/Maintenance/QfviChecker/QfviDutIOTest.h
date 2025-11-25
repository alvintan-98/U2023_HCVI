//***************************************************************
//
//  Module : QfviDutIoTest.h
//  Purpose: Header file for QfviDutIoTest.cpp
//
//  This file is used in both qfvi_ck and connect_ck,
//  any changes need to be tested in both.
//
//***************************************************************

#ifndef    _QFVIDUTIOTEST_H_
#define    _QFVIDUTIOTEST_H_

#define QFVI_AUTONUM (-1000)

#include "UilbDutSiteChecker.h"

extern bool QfviTestForceVMeasVTestForSanity(int InstSlot, int channel);
extern bool QfviNForceChannel(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel);
extern bool QfviNForceRtnA(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel);
extern bool QfviNSenseChannel(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel);
extern bool QfviNSenseRtnA(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel);
extern bool QfviRippleTest(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel);
extern bool QFVIX_SmartMatrix_Test(int InstSlot, int channel);
extern bool DelayValidation(int InstSlot);
extern bool BusyValidation(int InstSlot);
extern bool ErrorValidation(int InstSlot);


#define QFVI_RAIL_SETTLING_TIME  30 // mS

#endif /* !_QFVIDUTIOTEST_H_ */
