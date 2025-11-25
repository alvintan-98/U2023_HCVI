#include <Unison.h>
#include <math.h>
#include "Serdes.h"
using namespace std;

const char calcPrintChar(unsigned int val, unsigned int merr)
{
  if (val == 0) return '.';
  //if (val < 10) return 'a'; // a for almost pass
  if (val > merr/4) return 'F'; // More than 1/4 err count
  if (val < merr/16) return 'F';

  return 'F'; // between 1/16 and 1/4 errors. 
} // End of calcPrintChar()

void PrintEyeScanResult(const PinML &RxLanes, UnsignedM2D& Values, int xdim, int ydim,
                            double ystep, double yspan) {
  int numPoints = Values.GetSize(1);
  int numPins = Values.GetSize(2);
  int maxFail = 0;

  if (numPoints != (xdim * ydim)) {
    std::cout << " NonMatching results, EyeScan print skipped."<< std::endl;
    return;
  }

  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
    SITE site = (*siter);
    int pinIndex = 0;
    for (PinMLIter pItr = RxLanes.Begin(); !pItr.End(); ++pItr)  {
      PinM thisPin = *pItr;
        StringS PinName = thisPin.GetName();
        std::cout << "\nSITE = " << site << " PinIndex: "<< pinIndex << " PinName = "<<PinName<<std::endl;
        for (int y(0), i(0); y<ydim; ++y) {
          double yval = (yspan/2 + (y * -1 * ystep));
          if (fabs(yval*2) < ystep) yval = 0; // RG: This forces an improperly calculated zero to zero
          std::cout << std::setw(6) << yval << "V  ";
          for (int x(0); x<xdim; ++x, ++i)
            std::cout << calcPrintChar(Values[site][pinIndex][i], maxFail);
          std::cout << "|" << std::endl;
        } // for
        std::cout << std::endl;
        pinIndex++;
    } // for
  } // for
  std::cout << "*************************************************************\n"
            << std::endl;
} // End of PrintEyeScanResult()


void SetupEyeScan(PinML RxLanes, FloatS TimeSpanUI, FloatS TimeStepUI, FloatS VoltageSpan, FloatS VoltageStep) {
  double xstep = TimeStepUI; // xstep in UI (0.01 works good)
  double ystep = VoltageStep; // ystep in V (50mV works good)
  double yspan = VoltageSpan; // Total voltage span. Plot goes from +yspan/2 to -yspan/2
  int xdim = TimeSpanUI/TimeStepUI; // 1.0UI works good for TimeSpanUI
  int ydim=VoltageSpan/VoltageStep; 
  FloatM1D timeScan(xdim*ydim);  // Time array
  FloatM1D levelScan(xdim*ydim); // Level array

  // Fill Time and Level arrays. Same index of each array is a time and voltage point for 1 test
  for(int y(0), i(0); y<ydim; ++y) {
    for(int x(0); x<xdim; ++x, ++i) {
  	  levelScan.SetValue(i, (y*-ystep)+yspan/2); // Volt hi to low to match print method.
  	  timeScan.SetValue(i, (x*xstep)); // Time -0% to 100% left to right to match print method.
    } // for
  } // for
  SERDES.SetupEyeMeasure(RxLanes, timeScan, levelScan);
}

// ---------------------------------------------------------------------------
StringS ConvertStatusToString(SerdesStatusM1D Status, SITE site, int pin) {
    StringS TextString("");
    switch (Status[site][pin]) {
      case 0:
        TextString += "SERDES_STATUS_NO_ERROR";
        break;
      case 1:
        TextString += "SERDES_STATUS_SIGNAL_DETECT";
        break;
      case 2:
        TextString += "SERDES_STATUS_CLOCK_DATA_RECOVERY";
        break;
      case 3:
        TextString += "                              >>> SERDES_STATUS_SYNC_KEY_TIMEOUT";
        break;
      case 10:
        TextString += "PERIOD_LOCK_FAILURE";
        break;
      case 11:
        TextString += "SERDES_STATUS_COMPARE_FAILURES";
        break;
      case 13:
        TextString += "SERDES_STATUS_IDLE";
        break;
      case 14:
        TextString += "SERDES_STATUS_RUNNING (Are you using TX pins?)";
        break;
      default:
        TextString += CONV.IntToString(Status[site][pin]);
    }
    return (TextString);
}

// ---------------------------------------------------------------------------
FloatM1D statusDlogVal (PinML RxPosPins, StringS SeqName, BoolS WaitForSeq, EnumS <SerdesStatus> Status)
{
    UnsignedS NumLanes = RxPosPins.GetNumPins();
    FloatM1D DlogVal (NumLanes);

    BoolS Debug = false;

    BoolM WaitFailed;

    TMResultM SimResult = TM_PASS;
    TMResultM SeqStatus = TM_FAIL;

    if (WaitForSeq) {
        SeqStatus = SERDES.WaitForSequenceResult (SeqName,SimResult);

        for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si) {
            SITE site = (*si);
            if (SeqStatus[site] == TM_TIMEOUT) {
                WaitFailed[site] = true;
                if (Debug) {
                    std::cout << "Site " << site << " :  WaitForSequence Result = " << SeqStatus[site] << std::endl;
                }
            }
        }
    }
    else { WaitFailed = false; }

    SerdesStatusM1D SerdesStatus;
    SerdesStatusM1D SimStatus;  // Just a dummy value to allow compile
    if (SYS.TesterSimulated()) { DlogVal = 0; }    
    else {
        SerdesStatus = SERDES.ReadStatus(RxPosPins, SimStatus);
        for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si) {
            SITE site = (*si);
            for (UnsignedS LanePtr = 0; LanePtr < NumLanes; ++LanePtr) {   
                if (Status == USER_KEEP_ALIVE ) {
                    if (!WaitFailed[site] && SerdesStatus[site][LanePtr] == SERDES_STATUS_USER_KEEP_ALIVE) {
                        DlogVal[site][LanePtr] = 0; } // Expect no timeout and in home keep-alive
                    else { DlogVal[site][LanePtr] = 1; }
                }
                else if (Status == HOME_KEEP_ALIVE ) {
                    if (!WaitFailed[site] && SerdesStatus[site][LanePtr] == SERDES_STATUS_IDLE) {
                        DlogVal[site][LanePtr] = 0; // Expect no timeout and in user keep-alive
                        if (Debug) {
                            std::cout << ">>> Serdes status (Readback) = " << ConvertStatusToString(SerdesStatus,site,LanePtr) << 
                                         " for pin " << RxPosPins[LanePtr].GetName() << std::endl;
                        }
                    } 
                    else { 
                        DlogVal[site][LanePtr] = 1;
                        if (Debug) {
                            std::cout << ">>> Serdes status (Readback) = " << ConvertStatusToString(SerdesStatus,site,LanePtr) << 
                                         " for pin " << RxPosPins[LanePtr].GetName() << std::endl;
                        }
                    }
                }
                else if (Status == INFINITE_REPEAT ) {
                    if (!WaitFailed[site] && SerdesStatus[site][LanePtr] == SERDES_STATUS_INFINITE_REPEAT) {
                        DlogVal[site][LanePtr] = 0; } // Expect no timeout and in infinite repeat
                    else { DlogVal[site][LanePtr] = 1; }
                }
                else if (Status == UTL_VOID ) {
                    if (!WaitFailed[site]) {
                        DlogVal[site] = 0; } // Expect no timeout, ignore status
                    else { DlogVal[site] = 1; }
                    break;
                }
                else {
                    std::cout << "ERROR : HSIO status " << Status << " is not valid" << std::endl;
                    DlogVal[site] = 1;
                    break;
                }
            }
        }
    }

    return (DlogVal);
}
void testValue (IntS &MinorId, UnsignedS MinorIdIncr, PinML TestPins, FloatM1D MeasVal, FloatM LoLim, FloatM HiLim, StringS UnitStr, StringS DlogStr, TMResultM &TestResult)
{
    FloatM1D LoLimM1D(TestPins.GetNumPins());
    FloatM1D HiLimM1D(TestPins.GetNumPins());
    LoLimM1D = LoLim;
    HiLimM1D = HiLim;
    TestResult = DLOG.AccumulateResults(TestResult, DLOG.Value(TestPins, MeasVal, LoLimM1D, HiLimM1D, UnitStr, DlogStr, UTL_VOID, UTL_VOID, MinorId));
    MinorId = MinorId + MinorIdIncr;
}

void testValue (UnsignedS &MinorId, UnsignedS MinorIdIncr, PinML TestPins, FloatM1D MeasVal, FloatM LoLim, FloatM HiLim, StringS UnitStr, StringS DlogStr, TMResultM &TestResult)
{
    FloatM1D LoLimM1D(TestPins.GetNumPins());
    FloatM1D HiLimM1D(TestPins.GetNumPins());
    LoLimM1D = LoLim;
    HiLimM1D = HiLim;
    TestResult = DLOG.AccumulateResults(TestResult, DLOG.Value(TestPins, MeasVal, LoLimM1D, HiLimM1D, UnitStr, DlogStr, UTL_VOID, UTL_VOID, MinorId));
    MinorId = MinorId + MinorIdIncr;
}

