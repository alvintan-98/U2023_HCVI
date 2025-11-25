#pragma once
#include <strings.h>
#include <stdio.h> 
#include <stdlib.h>
#include <iostream>     // std::cout, std::endl
#include <iomanip>      // std::setw
using namespace std;
#define MAX_TX_LANES 16

#define SERIAL_BLOCK_BEGIN  { \
                                Sites SavedSites = ActiveSites; \
                                SITE __site;\
                                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)   \
                                    {                                           \
                                        __site = siteIter.GetValue();      \
                                        RunTime.SetActiveSites(__site);         
                                                                                        
#define SERIAL_BLOCK_END    \
                                } \
                                RunTime.SetActiveSites(SavedSites); \
                                }



extern const char calcPrintChar(unsigned int val, unsigned int merr);
extern void PrintEyeScanResult(const PinML &RxLanes, UnsignedM2D& Values, int xdim, int ydim, double ystep, double yspan);
extern void SetupEyeScan(PinML RxLanes, FloatS TimeSpanUI, FloatS TimeStepUI, FloatS VoltageSpan, FloatS VoltageStep);

extern BoolS getOpVarBoolS(OpVar OpVarName);

enum SerdesStatus {HOME_KEEP_ALIVE, USER_KEEP_ALIVE, INFINITE_REPEAT, TIMEOUT};
extern FloatM1D statusDlogVal (PinML RxPosPins, StringS SeqName, BoolS WaitForSeq, EnumS <SerdesStatus> Status);
extern void testValue (IntS &MinorId, UnsignedS MinorIdIncr, PinML TestPins, FloatM1D MeasVal, FloatM LoLim, FloatM HiLim, StringS UnitStr, StringS DlogStr, TMResultM &TestResult);
extern void testValue (UnsignedS &MinorId, UnsignedS MinorIdIncr, PinML TestPins, FloatM1D MeasVal, FloatM LoLim, FloatM HiLim, StringS UnitStr, StringS DlogStr, TMResultM &TestResult);
