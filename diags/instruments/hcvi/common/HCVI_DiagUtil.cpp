/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_DiagUtil.cpp
//
// Purpose: Common utility functions for use by HCVI diags.
//
//////////////////////////////////////////////////////////////////////////

#include "HCVI_DiagUtil.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/PinGroupFilter.h"
#include "dev/PinSupport.h"
#include "DCVBase.h"
#include "DCVDatalog/genericDlog.h"
#include "instrument_generic/generic/Instrument.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"
#include "UnisonDiag.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "iomanip"
#include "fstream"
#include <cmath>
#include <vector>

//#define HCVI_DEBUG
#ifdef HCVI_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG0::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace std;

// ---------------------------------------------------------------------------

// Globally visible string names for various enums in the header file.
double HCVI_DcvUtil::FVRanges[] = { r2p5V, r5V, r10V, r25V, r60V };
double HCVI_DcvUtil::MVRanges[] = { r0p1V, r1V, r2p5V, r5V, r10V, r25V, r60V };
double HCVI_DcvUtil::IRanges[] = { r5uA, r50uA, r500uA, r5mA, r50mA, r500mA, r5A, r30A }; // FI and MI share same Range
double HCVI_DcvUtil::CALResistor[] = { r100Kohm, r10Kohm, r1Kohm, r100ohm, r10ohm, r1ohm, r0p1ohm, r16p7mohm };
double HCVI_DcvUtil::BWRanges[] = { BW5k, BW10k, BW20k, BW40k, BW80k, BW160k, BW320k, BW640k };
double HCVI_DcvUtil::IClampOffsets[] = { r5uAClampOffset, r50uAClampOffset, r500uAClampOffset, r5mAClampOffset, r50mAClampOffset, r500mAClampOffset, r5AClampOffset, r30AClampOffset };
char const *HCVI_DcvUtil::IRangeNames[] = { "5uA", "50uA", "500uA", "5mA", "50mA", "500mA", "5A", "30A" };

namespace {
  int const SWITCH_TOGGLE_DELAY(500);  // uS TODO: Confirm with HWENGR

  bool isEqual(double a, double b, double tolerance = 1e-6){
    return std::fabs(a-b) < tolerance;
  }
}

// ---------------------------------------------------------------------------
// This version of DLog() takes a utl_IPinML plus an array of values as input, instead of a single value.
// Cpk analysis requires that all measurements were made under the same test conditions,
// because the same same limits and the same testID will be applied to all pins.
// Converts utl_IPinML to slot, channel and calls GenericDlog::DLog().
//
// See the header file for detailed comments.
bool HCVI_DcvUtil::DLog(
                        int                   testINumber,
                        const utl_IPinML      &pins,
                        UTL::FloatS1D         value,
                        double                expected,
                        double                loLimit,
                        double                hiLimit,
                        DCV::DLOG_SCALE_ENUM  displayScaling,
                        DCV::DLOG_UNIT_ENUM   baseUnit,
                        const char*           comment,
                        int                   numDigits,
                        DCV::STDF_RATIO_ENUM  stdfRatio
                        )
{
    bool retval = true;
    unsigned numValues = value.GetSize();
    int chan;

    // Iterates through the pin list and the value array in parallel.
    // Stops at end of pin list.
    // If the value array is too short, the remaining pins fail. (No error message).
    // Note from Ben:
    // utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
    //
    utl_IPinMLIter pinItr = pins.Begin();
    for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());        
        chan = (*pinItr).GetBoardChannel();
        
        double dlogValue;
        if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
            // NAN (not a number) forces a dlog failure
            dlogValue = std::numeric_limits<double>::quiet_NaN();
        } else {
            dlogValue = value[n];
        }

        retval &= DCV::GenericDlog::DLog(
                                         testINumber,
                                         slot,
                                         chan,
                                         dlogValue,
                                         expected,
                                         loLimit,
                                         hiLimit,
                                         displayScaling,
                                         baseUnit,
                                         comment,
                                         numDigits,
                                         stdfRatio );

        // Disable auto-increment for subsequent pins.
        // The increment (if any) has already occurred, on the first loop iteration.
        testINumber = TR_NO_INT;
    }  // for n

    return retval;
}

// ---------------------------------------------------------------------------

void HCVI_DcvUtil::getAPins(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    int pinArray[4] = {0,2,8,10};
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);
    viAiPins = filtGrpVi.PinMLGroup();
    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)  
        std::cout << "viAPins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

void HCVI_DcvUtil::getOnePinPerSlot(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins, int viChan)
{
    std::vector<int> pinVector;
    int pinArray[4] = {0,2,8,10};
    if (viChan == -1) {
        int size = sizeof(pinArray)/sizeof(pinArray[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(pinArray[i]);
        }
        PinGroupFilter filtGrpAPin(iPins, pinVector);
        PinGroupFilter filtGrpPin(filtGrpAPin.PinMLGroup(), 0);
        viAiPins = filtGrpPin.PinMLGroup();
        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    }
    else {
        pinVector.push_back(pinArray[viChan-1]);
        PinGroupFilter filtGrpPin(iPins, pinVector);
        viAiPins = filtGrpPin.PinMLGroup();
        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    }
    if (showDebug)  
        std::cout << "OnePinPerSlot Pins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

void HCVI_DcvUtil::getPairPins(const utl_IPinML &iPins, UTL::PinML &viOddPins, UTL::PinML &viEvenPins, utl_IPinML &viOddiPins, utl_IPinML &viEveniPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);

    int pinIdx(0);
    int prevSlot(-1);
    int prevChan(-1);
    PinML oddPins;
    PinML evenPins;
    for (utl_IPinMLIter chanItr = viAiPins.Begin(); !chanItr.End(); ++chanItr, ++pinIdx)
    {
        int slot = (*chanItr).GetBoardSlot();
        int chan = (*chanItr).GetBoardChannel();
        if (pinIdx != 0)
        {
            if (prevSlot == slot)
            {
                if (prevChan == (chan - 1))
                {
                    stringstream pinName;
                    pinName << "Slot" << slot << "_VI_" << prevChan << "_A";
                    PinML addPins(pinName.str().c_str());
                    if ((chan - 1) % 2 == 1)
                    {
                        oddPins += addPins;
                        evenPins += UTL_GetPinMLFromPgid((*chanItr).GetPgid());
                    }
                }
            }
        }
        prevSlot = slot;
        prevChan = chan;
    }

    viOddPins = oddPins;
    viEvenPins = evenPins;
    viOddiPins = UTL_GetInternalPinML(viOddPins);
    viEveniPins = UTL_GetInternalPinML(viEvenPins);
}

// ---------------------------------------------------------------------------
void HCVI_DcvUtil::getMatchedPairPins(const utl_IPinML& iPins, 
                          UTL::PinML& oddPinML, 
                          UTL::PinML& evenPinML,
                          utl_IPinML& oddIPinML, 
                          utl_IPinML& evenIPinML) 
{    
    // Map to store pins by slot and channel for pairing
    std::map<int, std::map<int, UTL::PinML>> pinsBySlotAndChannel;
    
    // First pass: organize pins by slot and channel
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
      int slot = (*pinItr).GetBoardSlot();
      int channel = (*pinItr).GetBoardChannel();
      pinsBySlotAndChannel[slot][channel] = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
    }
    
    // Second pass: find matched pairs and add to output
    for (auto& slotEntry : pinsBySlotAndChannel) {
      //int slot = slotEntry.first;
      auto& channelMap = slotEntry.second;
      
      // Check for pairs (1,2), (3,4)
      for (int oddChannel = 1; oddChannel <= NUM_CHANNELS_PER_BOARD_HCVI; oddChannel += 2) {
        int evenChannel = oddChannel + 1;
        
        // Check if both odd and even channels exist for this slot
        if (channelMap.find(oddChannel) != channelMap.end() && 
            channelMap.find(evenChannel) != channelMap.end()) {
          
          // Add the matched pair to output
          oddPinML += channelMap[oddChannel];
          evenPinML += channelMap[evenChannel];
        }
      }
    }
    oddIPinML = UTL_GetInternalPinML(oddPinML);
    evenIPinML = UTL_GetInternalPinML(evenPinML);
  }


// ---------------------------------------------------------------------------

void HCVI_DcvUtil::measureGateTrigger(const utl_IPinML &iPins, UTL::VI_MEASURE_TYPE measType, double &gateTime, int samples, double delayTime, bool doMeasure)
{
    utl_IPinMLIter pinItr = iPins.Begin();
    int pin = (*pinItr).GetBoardChannel();
    unsigned gateTimeData(gateTime * 33.0e6); // HCVI gate time clock frequency is 33MHz
    unsigned delayTimeData((delayTime - 500e-9) / 10e-9); // 0 is the minimum delay of 500nS, 50 is 1uS, 125 is 1.75uS, etc.
    unsigned measTypeData(0);
    if (measType == VI_MEASURE_I)
        measTypeData = 1;
    else if (measType == VI_MEASURE_V)
        measTypeData = 2;
    else if (measType == VI_MEASURE_V_I)
        measTypeData = 3;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    reg.write(GATE_TIME, GATE_TIME_TIME_WE | (gateTimeData & GATE_TIME_TIME));
    reg.write(MEAS_GATE, MEAS_GATE_GATE_ON_MODE_WE | (2 << MEAS_GATE_GATE_ON_MODE_OFFSET)); // Start trigger, measure mode 2
    if (doMeasure) {
        // DIG_CSR
        reg.write(DIG_CSR, DIG_CSR_CLR_SAMPLE_CNT | 
                           DIG_CSR_ARM_WE | DIG_CSR_ARM | 
                           DIG_CSR_EN_WE | (measTypeData << DIG_CSR_EN_WE_OFFSET) |
                           DIG_CSR_TR_WE | (1 << DIG_CSR_TRE_OFFSET) | (0 << DIG_CSR_TR_OFFSET) | 
                           DIG_CSR_COUNT_WE | samples);
        // DIG_ID
        reg.write(DIG_ID, 0);
        // DIG_START
        reg.write(DIG_START, 0);
        // DIG_STEP
        reg.write(DIG_STEP, DIG_STEP_STEP_WE | DIG_STEP_DLY_WE | ((delayTimeData & DIG_STEP_DLY) << DIG_STEP_DLY_RESET));
        // DIG_AVG
        reg.write(DIG_AVG, 0 << DIG_AVG_COUNT_OFFSET);
    }
    reg.write(EVGEN, EVGEN_EV_WE | (((pin - 1) & EVGEN_EV) << EVGEN_EV_OFFSET)); // Set the event generator to trigger on the specified pin
}

double HCVI_DcvUtil::measureRail(const utl_IPinML &iPins, const int samples)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    unsigned railHexData = (reg.read(DIG_MV_DATA) & DIG_MV_DATA_DATA) >> DIG_MV_DATA_DATA_OFFSET;
    double railValue = (railHexData & 0x2000) * normalizationFactor;
    if (railHexData & 0x8000)
        railValue = ((~railHexData & 0x2000) + 1) * normalizationFactor * (-1);
    return railValue / samples;
}

UTL::IntM1D HCVI_DcvUtil::readAlarms(const utl_IPinML &iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    IntM1D alarmsM1D(iPins.GetNumPins());
    int iPinsItrIdx(0);
    for (utl_IPinMLIter iPinsItr = iPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
        utl_IPinML readiPin(UTL_GetInternalPinML(UTL_GetPinMFromPgid((*iPinsItr).GetPgid())));
        reg.setResource(readiPin.GetFilteredTesterBusResource());
        unsigned int chCsr1HexData = reg.read(CH_CSR1);
        int errStatus = ((chCsr1HexData & CH_CSR1_CLAMP_ERR) >> CH_CSR1_CLAMP_ERR_OFFSET); // Bit 0: VI_ALARM_CLAMP_MAX Bit 1: VI_ALARM_CLAMP_MIN
        if (errStatus > 0)
            errStatus |= 0x4; // Bit 2: VI_ALARM_CLAMP
        if ((chCsr1HexData & CH_CSR1_WDOG_ERR) >> CH_CSR1_WDOG_ERR_OFFSET)  // Bit 3: VI_ALARM_DUTY_CYCLE 
            errStatus |= 0x8;
        if ((chCsr1HexData & CH_CSR1_WDOG_ERR) >> CH_CSR1_WDOG_ERR_OFFSET)  // Bit 4: VI_ALARM_GATE
            errStatus |= 0x10;
        alarmsM1D[SITE_1][iPinsItrIdx] = errStatus;
    }
    return alarmsM1D;
}

double HCVI_DcvUtil::getAdjustedClampVmax(double vClamp)
{
    return HCVI_DcvUtil::vClampGain * vClamp + HCVI_DcvUtil::vClampOffset;
}

double HCVI_DcvUtil::getAdjustedClampVmin(double vClamp)
{
    return HCVI_DcvUtil::vClampGain * vClamp - HCVI_DcvUtil::vClampOffset;
}

double HCVI_DcvUtil::getAdjustedClampImax(double iClamp, double iRange)
{
    int iRangeIdx = 0;
    for (int idx = 0; idx < MAX_MI_RANGES; idx++) {
        if (iRange == HCVI_DcvUtil::IRanges[idx]) {
            iRangeIdx = idx;
            break;
        }
    }
    return HCVI_DcvUtil::iClampGain * iClamp + HCVI_DcvUtil::IClampOffsets[iRangeIdx];
}

double HCVI_DcvUtil::getAdjustedClampImin(double iClamp, double iRange)
{
    int iRangeIdx = 0;
    for (int idx = 0; idx < MAX_MI_RANGES; idx++) {
        if (iRange == HCVI_DcvUtil::IRanges[idx]) {
            iRangeIdx = idx;
            break;
        }
    }
    return HCVI_DcvUtil::iClampGain * iClamp - HCVI_DcvUtil::IClampOffsets[iRangeIdx];
}

// ---------------------------------------------------------------------------

bool HCVI_DcvUtil::isSim()
{
    bool isSim = Core::TesterBusIf::isSimMode();
    return isSim;
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::dumpCapture(const FloatS1D &dataS1D, const char* fileName)
{
  ofstream myFile;
  myFile.open(fileName);

  std::cout << "Dumping data to " << fileName << std::endl;

  // Add values
  for (int idx(0); idx < dataS1D.GetSize(1); ++idx)
    myFile << dataS1D[idx] << std::endl;
  myFile.close();
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::dumpCapture(FloatS2D &dataS2D, const char* fileName)
{
  int numPins(dataS2D.GetSize(2));
  int numData(dataS2D.GetSize(1));

  std::ofstream myFile;
  myFile.open(fileName);
  std::cout << "Dumping data to " << fileName << std::endl;
  //dataS2D.SetPrecision(10);

  double *dataPtr, *dataPtrEnd;
  dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

  for (int pdx(0); pdx < numPins; ++pdx) {
    myFile << "P"<<pdx << std::endl;
    for (int idx(0); idx < numData; ++idx) {
      myFile << *dataPtr++ << std::endl;
    }
    myFile << std::endl;
  }
  myFile << std::endl;
  myFile.close();
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::connectInternalLoopback(const utl_IPinML &iPinsA, const utl_IPinML &iPinsB)
{
    // Connect the internal loopback relays for the given pins.
    CalConnect::connectBoardGndCalRelay(iPinsA);
    CalConnect::connectBoardGndCalRelay(iPinsB);

    CalConnect::connectChanHsLsRelays(iPinsA, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // Connect Local Kelvin relays for A

    CalConnect::connectChanHsLsRelays(iPinsA, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
    CalConnect::connectChanHsLsRelays(iPinsB, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);

    CalConnect::connectChanHfLfRelays(iPinsA, CalConnect::HF_CAL | CalConnect::LF_CAL);
    CalConnect::connectChanHfLfRelays(iPinsB, CalConnect::HF_CAL | CalConnect::LF_CAL);

    CalConnect::disconnectChanHsLsRelays(iPinsB, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::disconnectInternalLoopback(const utl_IPinML &iPinsA, const utl_IPinML &iPinsB)
{
    CalConnect::connectBoardGndCalRelay(iPinsA);
    CalConnect::connectBoardGndCalRelay(iPinsB);

    CalConnect::connectChanHsLsRelays(iPinsA, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // Connect Local Kelvin relays for A
    CalConnect::connectChanHsLsRelays(iPinsB, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // Connect Local Kelvin relays for B

    CalConnect::disconnectChanHsLsRelays(iPinsA, CalConnect::HS_CAL | CalConnect::LS_CAL);
    CalConnect::disconnectChanHsLsRelays(iPinsB, CalConnect::HS_CAL | CalConnect::LS_CAL);

    CalConnect::disconnectChanHfLfRelays(iPinsA, CalConnect::HF_CAL | CalConnect::LF_CAL);
    CalConnect::disconnectChanHfLfRelays(iPinsB, CalConnect::HF_CAL | CalConnect::LF_CAL);
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::traceMarker(std::string const &traceMarker)
{
    if (Core::TesterBus::TesterItf::isLoggingOn())
    {
        Cosmos::AutoLog log;
        log << "HCVITraceMark: " << traceMarker << std::endl;
    }
}

// --------------------------------------------------------------------------
void HCVI_DcvUtil::ProcessData(UTL::FloatM1D inputData, double &riseTime, double startV, double stopV, 
                                double &slewRate, double &overshootPct, double &settleTime, 
                                double settlePct, int &secondOrder, double interSampleDelay, int verbose) {
  
  // Constants for transition analysis
  const double START_PERCENT = 0.1;  // 10% transition point
  const double STOP_PERCENT = 0.9;   // 90% transition point
  
  // Initialize variables
  double p10Percent = stopV + (startV - stopV) * START_PERCENT;
  double p90Percent = stopV + (startV - stopV) * STOP_PERCENT;
  int t10Point = 0, t90Point = 0;
  bool p10Found = false, p90Found = false;
  int sampleIndex = 1;
  bool isRisingEdge = (p90Percent > p10Percent);
  
  if (verbose > 1) {
    std::cout << "Analyzing " << (isRisingEdge ? "rising" : "falling") << " edge transition\n";
    std::cout << "10% threshold: " << p10Percent << "V, 90% threshold: " << p90Percent << "V\n";
  }
  
  // Find transition points
  RWFloatS1DIter dataIter = inputData[SITE_1].Begin();
  double prevValue = *dataIter;
  ++dataIter;
  
  for (; !dataIter.End(); ++dataIter, ++sampleIndex) {
    double currentValue = *dataIter;
    
    if (isRisingEdge) {
      // Rising edge detection
      if (!p10Found && (currentValue > p10Percent) && (prevValue <= p10Percent)) {
        t10Point = sampleIndex;
        p10Found = true;
      }
      if (!p90Found && (currentValue > p90Percent) && (prevValue <= p90Percent)) {
        t90Point = sampleIndex;
        p90Found = true;
        break; // Found both points
      }
    } else {
      // Falling edge detection  
      if (!p10Found && (currentValue < p10Percent) && (prevValue >= p10Percent)) {
        t10Point = sampleIndex;
        p10Found = true;
      }
      if (!p90Found && (currentValue < p90Percent) && (prevValue >= p90Percent)) {
        t90Point = sampleIndex;
        p90Found = true;
        break; // Found both points
      }
    }
    prevValue = currentValue;
  }
  
  // Ensure valid transition points
  if (t90Point <= t10Point) {
    t90Point = t10Point + 1;
  }
  
  // Calculate timing parameters using linear interpolation
  double samplingRate = 1.0 / interSampleDelay;
  double samplePeriod = 1.0 / samplingRate;
  
  // Linear interpolation for precise timing (y = mx + b)
  auto calculateInterpolatedTime = [&](int pointIndex, double targetVoltage) -> double {
    if (pointIndex >= inputData[SITE_1].GetSize() - 1) {
      return pointIndex;
    }
    
    double slope = inputData[SITE_1][pointIndex + 1] - inputData[SITE_1][pointIndex];
    if (std::abs(slope) < 1e-12) { // Avoid division by zero
      return pointIndex;
    }
    
    double intercept = inputData[SITE_1][pointIndex + 1] - slope * (pointIndex + 1);
    return (targetVoltage - intercept) / slope;
  };
  
  double interpolated10Time = calculateInterpolatedTime(t10Point, p10Percent);
  double interpolated90Time = calculateInterpolatedTime(t90Point, p90Percent);
  double interpolatedStartTime = calculateInterpolatedTime(t10Point, stopV);
  
  // Calculate rise time and slew rate
  double transitionTime = samplePeriod * (interpolated90Time - interpolated10Time);
  riseTime = transitionTime;
  slewRate = (p90Percent - p10Percent) / transitionTime / 1e6; // V/μs
  
  // Analyze overshoot
  FloatS1D extremeValues = MATH.Xtrm(inputData[SITE_1]);
  double maxValue = extremeValues[0];
  int maxIndex = static_cast<int>(extremeValues[1]);
  double minValue = extremeValues[2]; 
  int minIndex = static_cast<int>(extremeValues[3]);
  
  if (isRisingEdge) {
    overshootPct = ((maxValue - startV) / (startV - stopV)) * 100.0;
  } else {
    overshootPct = ((minValue - startV) / (stopV - startV)) * 100.0;
  }
  
  // Determine system order based on overshoot
  const double SECOND_ORDER_THRESHOLD = 5.0; // 5% overshoot threshold
  bool isSecondOrder = (std::abs(overshootPct) > SECOND_ORDER_THRESHOLD);
  secondOrder = isSecondOrder ? 1 : 0;
  
  // Calculate settling time
  if (isSecondOrder) {
    // Second-order system analysis
    double timeToPeak = isRisingEdge ? 
      (maxIndex - interpolatedStartTime) * samplePeriod :
      (minIndex - interpolatedStartTime) * samplePeriod;
    
    double dampingRatio = calculateDampingRatio(std::abs(overshootPct));
    double naturalFreq = M_PI / (timeToPeak * std::sqrt(1.0 - dampingRatio * dampingRatio));
    double tau = -std::log(settlePct);
    
    settleTime = tau / (dampingRatio * naturalFreq);
    
    if (verbose > 1) {
      std::cout << "Second-order system detected:\n";
      std::cout << "  Time to peak: " << timeToPeak << "s\n";
      std::cout << "  Damping ratio: " << dampingRatio << "\n";
      std::cout << "  Natural frequency: " << naturalFreq << " rad/s\n";
    }
  } else {
    // First-order system analysis
    settleTime = -std::log(settlePct) * riseTime / std::log(STOP_PERCENT / START_PERCENT);
    
    if (verbose > 1) {
      std::cout << "First-order system detected\n";
    }
  }
  
  // Debug output
  if (verbose > 1) {
    std::cout << "Analysis Results:\n";
    std::cout << "  Rise time: " << riseTime << "s\n";
    std::cout << "  Slew rate: " << slewRate << " V/μs\n";
    std::cout << "  Overshoot: " << overshootPct << "%\n";
    std::cout << "  Settling time: " << settleTime << "s\n";
    std::cout << "  Peak value: " << (isRisingEdge ? maxValue : minValue) << "V\n";
  }
}

/**
 * @brief Calculate damping ratio from overshoot percentage
 * @param overshootPercent Overshoot as percentage
 * @return Damping ratio (zeta)
 */
double HCVI_DcvUtil::calculateDampingRatio(double overshootPercent) {
  if (overshootPercent <= 0) {
    return 1.0; // Critically damped or overdamped
  }
  
  double overshootRatio = overshootPercent / 100.0;
  double logOvershoot = std::log(overshootRatio);
  return std::sqrt(logOvershoot * logOvershoot / (M_PI * M_PI + logOvershoot * logOvershoot));
}

std::string HCVI_DcvUtil::convertToString(double const value) {
    std::ostringstream convertToStr;
    if (std::abs(value) >= 1.0 || value == 0.0) // AmperageValue() returns a string with a space at the end when the value is ≥ 1A and = 0A. Use this method to avoid that behavior.
        convertToStr << value << "A";
    else
        convertToStr << std::setprecision(2) << Cosmos::AmperageValue(value);
    return convertToStr.str();
}

void HCVI_DcvUtil::connectBoardCalResistorLs(utl_IPinML const &iPins, double resistor)
{
    // Connect the board cal resistor LS relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateLs(0);
    if (isEqual(resistor, 100e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA;
    else if (isEqual(resistor, 10e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA;
    else if (isEqual(resistor, 1e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA;
    else if (isEqual(resistor, 100.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA;
    else if (isEqual(resistor, 10.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA;
    else if (isEqual(resistor, 1.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_500MA_WE | DBG_CAL_HSLS_LS_CAL_500MA;
    else if (isEqual(resistor, 0.1))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_5A_WE | DBG_CAL_HSLS_LS_CAL_5A;
    else if (isEqual(resistor, 0.0167))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_30A_WE | DBG_CAL_HSLS_LS_CAL_30A;

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HSLS, switchStateLs);
    }
    
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::disconnectBoardCalResistorLs(utl_IPinML const &iPins, double resistor)
{
    // Connect the board cal resistor LS relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateLs(0);
    if (isEqual(resistor, 100e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE;
    else if (isEqual(resistor, 10e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE;
    else if (isEqual(resistor, 1e3))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE;
    else if (isEqual(resistor, 100.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE;
    else if (isEqual(resistor, 10.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_50MA_WE;
    else if (isEqual(resistor, 1.0))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_500MA_WE;
    else if (isEqual(resistor, 0.1))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_5A_WE;
    else if (isEqual(resistor, 0.0167))
      switchStateLs = DBG_CAL_HSLS_LS_CAL_30A_WE;

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HSLS, switchStateLs);
    }
    
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::connectBoardCalResistorHf(utl_IPinML const &iPins, double resistor, int relayMask) {
    // Connect the board cal resistor HF relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateHf(0);
    if (isEqual(resistor, 100e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5UA_WE | DBG_CAL_HFLF_HF_CAL_5UA;
    else if (isEqual(resistor, 10e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_50UA_WE | DBG_CAL_HFLF_HF_CAL_50UA;
    else if (isEqual(resistor, 1e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_500UA_WE | DBG_CAL_HFLF_HF_CAL_500UA;
    else if (isEqual(resistor, 100.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5MA_WE | DBG_CAL_HFLF_HF_CAL_5MA;
    else if (isEqual(resistor, 10.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_50MA_WE | DBG_CAL_HFLF_HF_CAL_50MA;
    else if (isEqual(resistor, 1.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_500MA_WE | DBG_CAL_HFLF_HF_CAL_500MA;
    else if (isEqual(resistor, 0.1))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5A_WE | DBG_CAL_HFLF_HF_CAL_5A;
    else if (isEqual(resistor, 0.0167))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_30A_WE | ((relayMask << DBG_CAL_HFLF_HF_CAL_30A_OFFSET) & DBG_CAL_HFLF_HF_CAL_30A);

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HFLF, switchStateHf);
    }
    
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::disconnectBoardCalResistorHf(utl_IPinML const &iPins, double resistor, int relayMask) {
    // Disconnect the board cal resistor HF relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateHf(0);
    if (isEqual(resistor, 100e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5UA_WE;
    else if (isEqual(resistor, 10e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_50UA_WE;
    else if (isEqual(resistor, 1e3))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_500UA_WE;
    else if (isEqual(resistor, 100.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5MA_WE;
    else if (isEqual(resistor, 10.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_50MA_WE;
    else if (isEqual(resistor, 1.0))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_500MA_WE;
    else if (isEqual(resistor, 0.1))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_5A_WE;
    else if (isEqual(resistor, 0.0167))
      switchStateHf = DBG_CAL_HFLF_HF_CAL_30A_WE;

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HFLF, switchStateHf);
    }
    
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::connectBoardCalResistorHs(utl_IPinML const &iPins, double resistor)
{
    // Connect the board cal resistor HS relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateHs(0);
    if (isEqual(resistor, 100e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5UA_WE | DBG_CAL_HSLS_HS_CAL_5UA;
    else if (isEqual(resistor, 10e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_50UA_WE | DBG_CAL_HSLS_HS_CAL_50UA;
    else if (isEqual(resistor, 1e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_500UA_WE | DBG_CAL_HSLS_HS_CAL_500UA;
    else if (isEqual(resistor, 100.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5MA_WE | DBG_CAL_HSLS_HS_CAL_5MA;
    else if (isEqual(resistor, 10.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_50MA;
    else if (isEqual(resistor, 1.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_500MA_WE | DBG_CAL_HSLS_HS_CAL_500MA;
    else if (isEqual(resistor, 0.1))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5A_WE | DBG_CAL_HSLS_HS_CAL_5A;
    else if (isEqual(resistor, 0.0167))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_30A_WE | DBG_CAL_HSLS_HS_CAL_30A;

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HSLS, switchStateHs);
    }
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::disconnectBoardCalResistorHs(utl_IPinML const &iPins, double resistor)
{
    // Connect the board cal resistor HS relays for the given pins.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

    int switchStateHs(0);
    if (isEqual(resistor, 100e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5UA_WE;
    else if (isEqual(resistor, 10e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_50UA_WE;
    else if (isEqual(resistor, 1e3))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_500UA_WE;
    else if (isEqual(resistor, 100.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5MA_WE;
    else if (isEqual(resistor, 10.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_50MA_WE;
    else if (isEqual(resistor, 1.0))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_500MA_WE;
    else if (isEqual(resistor, 0.1))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_5A_WE;
    else if (isEqual(resistor, 0.0167))
      switchStateHs = DBG_CAL_HSLS_HS_CAL_30A_WE;

    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
      reg.setRegisterBus(regBus);
      reg.write(DBG_CAL_HSLS, switchStateHs);
    }
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::connectHfCalRelays(utl_IPinML const &iPins, int relayMask)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
    // Loop through all selected channels
    for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      int switchState = DBG_IO_HFLF_HF_CAL_WE | ((relayMask << DBG_IO_HFLF_HF_CAL_OFFSET) & DBG_IO_HFLF_HF_CAL);
      reg.write(DBG_IO_HFLF, switchState);
    }  // for rItr
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());       
}

void HCVI_DcvUtil::disconnectHfCalRelays(utl_IPinML const &iPins, int relayMask)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
    // Loop through all selected channels
    for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      int switchState = DBG_IO_HFLF_HF_CAL_WE | ((~relayMask << DBG_IO_HFLF_HF_CAL_OFFSET) & DBG_IO_HFLF_HF_CAL);
      reg.write(DBG_IO_HFLF, switchState);
    }  // for rItr
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());       
}

void HCVI_DcvUtil::connectLfCalRelays(utl_IPinML const &iPins, int relayMask)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
                        // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr)
  {
    reg.setResource(*rItr);
    int switchState = DBG_IO_HFLF_LF_CAL_WE | ((relayMask << DBG_IO_HFLF_LF_CAL_OFFSET) & DBG_IO_HFLF_LF_CAL);
    reg.write(DBG_IO_HFLF, switchState);
  } // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::disconnectLfCalRelays(utl_IPinML const &iPins, int relayMask)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
                        // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr)
  {
    reg.setResource(*rItr);
    int switchState = DBG_IO_HFLF_LF_CAL_WE | ((~relayMask << DBG_IO_HFLF_LF_CAL_OFFSET) & DBG_IO_HFLF_LF_CAL);
    reg.write(DBG_IO_HFLF, switchState);
  } // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::connectHfDutRelays(utl_IPinML const &iPins, int relayMask, bool bPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    if (!bPins)
      switchState |= DBG_IO_HFLF_HFLF_A_WE | ((relayMask << DBG_IO_HFLF_HF_A_OFFSET) & DBG_IO_HFLF_HF_A);
    else
      switchState |= DBG_IO_HFLF_HFLF_B_WE | ((relayMask << DBG_IO_HFLF_HF_B_OFFSET) & DBG_IO_HFLF_HF_B);
    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());       
}

void HCVI_DcvUtil::disconnectHfDutRelays(utl_IPinML const &iPins, int relayMask, bool bPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    if (!bPins) {
      switchState |= DBG_IO_HFLF_HFLF_A_WE;
      switchState &= ~((relayMask << DBG_IO_HFLF_HF_A_OFFSET) & DBG_IO_HFLF_HF_A);
    }
    else {
      switchState |= DBG_IO_HFLF_HFLF_B_WE;
      switchState &= ~((relayMask << DBG_IO_HFLF_HF_B_OFFSET) & DBG_IO_HFLF_HF_B);
    }
    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::connectLfDutRelays(utl_IPinML const &iPins, int relayMask, bool bPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    if (!bPins)
      switchState |= DBG_IO_HFLF_HFLF_A_WE | ((relayMask << DBG_IO_HFLF_LF_A_OFFSET) & DBG_IO_HFLF_LF_A);
    else
      switchState |= DBG_IO_HFLF_HFLF_B_WE | ((relayMask << DBG_IO_HFLF_LF_B_OFFSET) & DBG_IO_HFLF_LF_B);
    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());      
}

void HCVI_DcvUtil::disconnectLfDutRelays(utl_IPinML const &iPins, int relayMask, bool bPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    if (!bPins) {
      switchState |= DBG_IO_HFLF_HFLF_A_WE;
      switchState &= ~((relayMask << DBG_IO_HFLF_LF_A_OFFSET) & DBG_IO_HFLF_LF_A);
    }
    else {
      switchState |= DBG_IO_HFLF_HFLF_B_WE;
      switchState &= ~((relayMask << DBG_IO_HFLF_LF_B_OFFSET) & DBG_IO_HFLF_LF_B);
    }
    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void HCVI_DcvUtil::disconnectAllRelays(utl_IPinML const &iPins, bool disconnectLocalKelvin)
{
    // Disconnect all relays for the given pins.
    CalConnect::connectBoardGndCalRelay(iPins); // Connect GND cal relay
    CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL | CalConnect::HF_A | CalConnect::HF_B | CalConnect::LF_A | CalConnect::LF_B);
    CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::HS_LS | CalConnect::LS_A | CalConnect::LS_B);
    if (disconnectLocalKelvin)
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // Disconnect Local Kelvin relays
    CalConnect::disconnectBoardCalBusToBackplane(iPins, CalConnect::CAL_ALL); // Disconnect all cal bus relays
    // TODO: Disconnect cal load resistors if they are connected
}

void HCVI_DcvUtil::setRailsV(UTL::PinML const &pins, double maxRailV, double minRailV)
{
#ifdef USE_FPVI_POWERBOX
  UTL::VI_RAILS_MODE railsMode;
  if (maxRailV > 25.0)
    railsMode = UTL::VI_RAILS_MODE::VI_RAILS_POSITIVE;
  else if (minRailV < -25.0)
    railsMode = UTL::VI_RAILS_MODE::VI_RAILS_NEGATIVE;
  else
    railsMode = UTL::VI_RAILS_MODE::VI_RAILS_BALANCED;
  
    setRailsV(pins, maxRailV, minRailV, railsMode);
#endif
}

void HCVI_DcvUtil::setRailsV(UTL::PinML const &pins, double maxRailV, double minRailV, UTL::VI_RAILS_MODE railsMode)
{
  VI.SetRailsV(pins, maxRailV, minRailV, railsMode);
#ifdef USE_FPVI_POWERBOX
  // Use SDU control bits
  // cbits 0(lsb) to 1(msb) will control selections for channel 1
  // cbits 2(lsb) to 3(msb) will control selections for channel 2
  // cbits 4(lsb) to 5(msb) will control selections for channel 3
  // cbits 6(lsb) to 7(msb) will control selections for channel 4
  // Controls:
  // 01: PRail=73.2V, NRail=-10.2V // Positive
  // 10: PRail=20.27, NRail=-70.1V // Negative
  // 11: PRail=54.5V, NRail=-18.5V // Not Used
  // 00: PRail=36.8V, NRail=-36.27V // Balanced
  int cbitSlot = 0; // SDU slot
  PinML cbitPins;
  unsigned mask(0);

  const utl_IPinML ipins(UTL_GetInternalPinML(pins));
  for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter)
  {
    const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
    unsigned chan = rsrcItem2RelativeChannel(rsrcItem); // 0-based channel
    std::stringstream cbitBit0, cbitBit1;
    cbitBit0 << "Slot" << cbitSlot << "_CBIT_" << (chan*2 + 1);
    cbitBit1 << "Slot" << cbitSlot << "_CBIT_" << (chan*2 + 2);
    //std::cout << "cbitBit0: " << cbitBit0.str() << " cbitBit1: " << cbitBit1.str() << std::endl;
    PinML cbitPins0(cbitBit0.str().c_str());
    PinML cbitPins1(cbitBit1.str().c_str());
    cbitPins += cbitPins0;
    cbitPins += cbitPins1;
    switch (railsMode)
    {
      case UTL::VI_RAILS_MODE::VI_RAILS_POSITIVE:
        mask |= 0x01 << (chan * 2); // 01
        break;
      case UTL::VI_RAILS_MODE::VI_RAILS_NEGATIVE:
        mask |= 0x02 << (chan * 2); // 10
        break;
      case UTL::VI_RAILS_MODE::VI_RAILS_BALANCED:
        mask |= 0x03 << (chan * 2); // 11
        break;
      default: // Off
        mask |= 0x00 << (chan * 2); // 00 }
        break;
    }
  } // for pinIter
  //std::cout << "cbitPins: " << cbitPins << "mask: 0x" << std::hex << mask << " inverted: 0x" << (~mask & 0xff) << std::dec << std::endl;
  if (cbitPins.GetNumPins() == 0)
    return;
  //CBIT.Set(cbitPins, (~mask & 0xff)); // Invert mask since CBIT.Set() sets bits to 0 to enable
  CBIT.Set(cbitPins, (mask & 0xff)); // Invert mask since CBIT.Set() sets bits to 0 to enable
  Cosmos::MicroSecDelay::wait(100000); // Settling time for power switch (100ms)
#endif
}

void HCVI_DcvUtil::sduPowerSupplies(bool powerOn){
  PinML dutSupplyPin;
  int cbitSlot = 0; // SDU slot
  std::stringstream supplyr5vRsrc, supplyp15vRsrc;
  supplyr5vRsrc << "Slot" << cbitSlot << "_P5V_1";
  supplyp15vRsrc << "Slot" << cbitSlot << "_P12V_1";
  PinML supplyr5v(supplyr5vRsrc.str().c_str());
  PinML supplyp15v(supplyp15vRsrc.str().c_str());
  dutSupplyPin = supplyr5v + supplyp15v;
  if (powerOn)
    SYS.EnableDUTPower(dutSupplyPin);
  else
    SYS.DisableDUTPower(dutSupplyPin);
  Cosmos::MicroSecDelay::wait(100000); // Settling time for DUTPower (100ms)
}

void HCVI_DcvUtil::printDebugEmulatorRegs(utl_IPinML const &iPins){
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  for (Core::RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr){
      reg.setResource(*rItr);
      unsigned chan = rsrcItem2RelativeChannel(rItr.getResourceItem()) + 1;                
      int reg0 =  reg.read(VI_ADC_DATA);
      // Following registers store floating point values
      float reg1 =  std::bit_cast<float>(reg.read(0x2ec));
      float reg2 =  std::bit_cast<float>(reg.read(0x2f0));
      float reg3 =  std::bit_cast<float>(reg.read(0x2f4));
      float reg4 =  std::bit_cast<float>(reg.read(0x2f8));
      float reg5 =  std::bit_cast<float>(reg.read(0x2fc));

      std::cout << "VI_ADC_DATA[" << chan << "]: 0x" << std::hex << reg0 << std::dec<< std::endl;
      std::cout << "DBG_MV_REAL[" << chan << "]: " << reg1 << std::endl;
      std::cout << "DBG_MI_REAL[" << chan << "]: " << reg2 << std::endl;
      std::cout << "DBG_CDAC_HI_REAL[" << chan << "]: " << reg3 << std::endl;
      std::cout << "DBG_CDAC_LO_REAL[" << chan << "]: " << reg4 << std::endl;
      std::cout << "DBG_FDAC_REAL[" << chan << "]: " << reg5 << std::endl;
      std::cout << std::endl;
  }
}

bool HCVI_DcvUtil::isEmulator(int slot){
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  string name = instr->getName();
  //std::cout << "Instrument Name: " << name << std::endl;
  if (name.find("EMUL") != std::string::npos){ // LTXC_PHX_HCVI_EMUL
    return true;
  }
  return false;
}
