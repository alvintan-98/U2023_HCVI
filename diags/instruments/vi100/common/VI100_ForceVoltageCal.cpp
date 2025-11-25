/*************************************************************************\
* (c) Copyright 2021-2021, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageCal.cpp
//
// Purpose:
// Force Voltage calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_ForceVoltageCal.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <math.h>
#include "cosmlib/numeric/EngValue.h"
#include "include/DCVBase.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageCal::Execute(const utl_IPinML& iPins)
{    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
#if 0
    double const calPoints[6][3] = {
        { 0.00, 2.25, -2.25 },
        { 0.00, 4.50, -4.50 },
        { 0.00, 9.00, -9.00 },
        { 0.00, 22.5, -22.5 },
        { 0.00, 45.0, -40.5 },
        { 0.00, 90.0, -40.5 },
    };
#endif
    double const vrfPoints[6][9] = {
        { -2.500, -1.875, -1.250, -0.625, 0.0, 0.625, 1.250, 1.875, 2.500  },
        { -5.000, -3.750, -2.500, -1.250, 0.0, 1.250, 2.500, 3.750, 5.000  },
        { -10.00, -7.500, -5.000, -2.500, 0.0, 2.500, 5.000, 7.500, 10.00  },
        { -25.00, -18.75, -12.50, -6.250, 0.0, 6.250, 12.50, 18.75, 25.00  },
        { -45.00, -33.75, -22.50, -11.25, 0.0, 12.50, 25.00, 37.50, 50.00  },
        { -45.00, -33.75, -22.50, -11.25, 0.0, 25.50, 50.00, 75.00, 100.0  },
    };
    double const chkPoints[6][2] = {
        { -2.500, 2.500  },
        { -5.000, 5.000  },
        { -10.00, 10.00  },
        { -25.00, 25.00  },
        { -45.00, 50.00  },
        { -45.00, 100.0  },
    };
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());    
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int dcvMode = 0;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    double const LimMultiplier = 0.05; // For checker and cal limits
    double multiplier = 1.0;
    double iClamps = VI100_DcvUtil::r5mA;
    int selectBWRange = 20000;
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    if (dcvMode == DCV::checker) DiagSupportLib::GetCharParameter("FVMultiplier", multiplier);
    if (dcvMode == DCV::checker) DiagSupportLib::GetCharParameter("IClamps",iClamps);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (dcvMode == DCV::calibrate){
        // Determine first and last VI100 slot, first and second cage presence, and
        // initialize all cal values to default.
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));                
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fv.writeDefaultsToHw(hwc);
            }
        }
    }
    //Initialize the VI100
    VI.Initialize(viAPins);

    for (int rail(0); rail < 2; ++rail) {     
      double negRail(-1.5);
      double posRail(1.5);
      if (rail == 0) // Neg Rail
      {
        negRail = -45;
        posRail = 0;
      }
      else // Pos Rail
      {
        negRail = 0;
        posRail = 100;
      }

      VI.SetRailsV(viAPins, posRail, negRail);
      if (verbose) std::cout << "Programming rails to: " << posRail << "V, " << negRail << "V\n";

     
    for(unsigned int vrng = 0; vrng < PHX_VI100::MAX_FV_RANGES; ++vrng) {
        if((selectRange != 0) && (VI100_DcvUtil::FVRanges[vrng] != selectRange))
            continue;
            
        double tolerance = LimMultiplier;
        if (VI100_DcvUtil::FVRanges[vrng] <= VI100_DcvUtil::r5V)
          tolerance = LimMultiplier * 2;            


#if 0 // TODO: Remove Cal and verify tests from this file
        if(dcvMode == DCV::calibrate) {            
            double const vforce0 = calPoints[vrng][0];
            double const vforce1 = calPoints[vrng][1];
            double const vforce2 = calPoints[vrng][2];
            double gain = 0.0;
            double offset = 0.0;
            stringstream limitName;
            double vexpect = 0.0;
            double loLim  = 0.0;
            double hiLim  = 0.0;
            double chGain = 0.0;
            double chOffset = 0.0;
            double dummyVar(0.0);
            int const offsetDlogId(vrng + 5000);
            int const gainDlogId(vrng + 4000);
            int const measureV1DlogId(vrng + 2000);
            int const measureV2DlogId(vrng + 3000);
            int const measureOffsetDlogId(vrng + 1000);

            FloatM1D measureOffsetM1D(viAPins.GetNumPins());
            FloatM1D measureV1M1D(viAPins.GetNumPins());
            FloatM1D measureV2M1D(viAPins.GetNumPins());            
            FloatM simM = (float) vforce0;
            
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            // Close LS_GND, HS_LCL
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);

            limitName << "FVGainSpec";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, chGain, 0.0, 0.0, 0.0); 

            //offset
            //VI.ForceV(viAPins, vforce0, VI100_DcvUtil::FVRanges[vrng]);
            //VI.SetClampsI(viAPins, 0.005, -0.005);
            VI.Force(viAPins, VI_FORCE_V, vforce0, VI100_DcvUtil::FVRanges[vrng], 0.005, -0.005);
            VI.SetMeasureSamples(viAPins, samples);
            VI.SetBandwidth(viAPins, 20e3);
            VI.SetMeasureVRange(viAPins, VI100_DcvUtil::MVRanges[vrng + 1]);
            VI.Gate(viAPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif            
            VI.MeasureVAverage(viAPins, measureOffsetM1D, simM);
            
            limitName.str("");
            limitName << "fv_cal_" << vforce0 << "V_offset"; // Get offset limits(FV 0V)
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

            std::stringstream measureVDlogMsg;
            measureVDlogMsg << "Force " << vforce0 << "V ADC Measure " << VI100_DcvUtil::FVRanges[vrng] << "V Range";

            vexpect = vforce0;
            
            if(VI100_DcvUtil::isSim()){
                measureOffsetM1D[SITE_1] = vexpect;
            }

            // Offset log
            testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureOffsetDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureOffsetM1D[SITE_1],
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_NONE,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ measureVDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
            
            //positive side voltage
            VI.ForceV(viAPins, vforce1, VI100_DcvUtil::FVRanges[vrng]);
            VI.MeasureVAverage(viAPins, measureV1M1D, simM);
            limitName.str("");
            limitName << "FVOffsetSpec_" << VI100_DcvUtil::FVRanges[vrng] << "V";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, chOffset, 0.0, 0.0, 0.0);
            //loLim = vforce1 - (fabs(vforce1)*chGain+chOffset)*LimMultiplier;
            //hiLim = vforce1 + (fabs(vforce1)*chGain+chOffset)*LimMultiplier;
            loLim = vforce1 - (fabs(vforce1)*tolerance);
            hiLim = vforce1 + (fabs(vforce1)*tolerance);
            vexpect = vforce1;
            measureVDlogMsg.str("");
            measureVDlogMsg << "Force " << vforce1 << "V ADC Measure " << VI100_DcvUtil::FVRanges[vrng] << "V Range";
            
            if(VI100_DcvUtil::isSim()){
                measureV1M1D[SITE_1] = vexpect;
            }
                
            // Measure Vcp log
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ measureV1DlogId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measureV1M1D[SITE_1],
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_NONE,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureVDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            
            //negative side voltage
            VI.ForceV(viAPins, vforce2, VI100_DcvUtil::FVRanges[vrng]);
            VI.MeasureVAverage(viAPins, measureV2M1D, simM);
            
            //loLim = vforce2 - (fabs(vforce2)*chGain+chOffset)*LimMultiplier;
            //hiLim = vforce2 + (fabs(vforce2)*chGain+chOffset)*LimMultiplier;
            loLim = vforce2 - (fabs(vforce2)*tolerance);
            hiLim = vforce2 + (fabs(vforce2)*tolerance);
            vexpect = vforce2;
            measureVDlogMsg.str("");
            measureVDlogMsg << "Force " << vforce2 << "V ADC Measure " << VI100_DcvUtil::FVRanges[vrng] << "V Range";
            
            if(VI100_DcvUtil::isSim()){
                measureV2M1D[SITE_1] = vexpect;
            }
                
            // Measure Vcn log
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ measureV2DlogId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measureV2M1D[SITE_1],
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_NONE,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureVDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            int pinIdx = 0;                
            utl_IPinMLIter pinItr;
            for(pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = ((*pinItr).GetBoardChannel()) + 1;
                std::vector<double> coeffs1D;
                
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                //calculate gain and offset
                double maxVal = calPoints[vrng][1];
                double minVal = calPoints[vrng][2];
                double measureV1 = measureV1M1D[SITE_1][pinIdx];
                double measureV2 = measureV2M1D[SITE_1][pinIdx];
                gain = (maxVal - minVal) / (measureV1 - measureV2);    
                offset = measureOffsetM1D[SITE_1][pinIdx];

                limitName.str("");
                limitName << "fv_cal_" << VI100_DcvUtil::FVRanges[vrng] << "V_gain";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                std::stringstream gainDlogMsg;
                gainDlogMsg << "FV gain " << VI100_DcvUtil::FVRanges[vrng] << "V Range";
                
                bool chGainPassed = true;
                
                // Gain log                
                chGainPassed &= GenericDlog::DLog(
                /* testID   */ gainDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ gain,
                /* expected */ vexpect,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_GAIN,
                /* comment  */ gainDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
                
                limitName.str("");
                limitName << "fv_cal_" << VI100_DcvUtil::FVRanges[vrng] << "V_offset";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                std::stringstream offsetDlogMsg;
                offsetDlogMsg << "FV offset " << VI100_DcvUtil::FVRanges[vrng] << "V Range";
                
                bool chOffsetPassed = true;
                
                // Offset log
                chOffsetPassed &= GenericDlog::DLog(
                /* testID   */ offsetDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ offset,
                /* expected */ vexpect,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ offsetDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

                //Debug Info in Engineering mode
                if(verbose) {
                    // Force Voltage offset error calculation
                    double fvOffErrCal = vforce1 - gain * measureV1M1D[SITE_1][pinIdx];
                    int const pOffErrCalDLogId = vrng + 1998;
                    std::stringstream pOffErrDLogMsg;
                    pOffErrDLogMsg << "FV Offset Error (Slope-Int Form)";
                    
                    GenericDlog::DLog(
                    /* testID   */ pOffErrCalDLogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ fvOffErrCal,
                    /* expected */ fvOffErrCal,
                    /* loLim    */ fvOffErrCal*0.98,
                    /* hiLim    */ fvOffErrCal*1.02,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ pOffErrDLogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                }
                    
                coeffs1D.clear();
                coeffs1D.push_back((offset));
                coeffs1D.push_back((gain));
                coeffs1D.push_back((0));//C2
                coeffs1D.push_back((0));//C3
                 
                Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false);
                
                // write gain and offset into register     
                if(chGainPassed && chOffsetPassed) {
                    calData.dac.fv.accessElement()[vrng][chan-1].setDArray(coeffs);
                }
                else {
                    testPassed = false;
                }

                coeffs1D.clear();

            }// pinItr
            VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            // Open LS_GND, HS_LCL, HS_LS
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            
        } // if(dcvMode == DCV::calibrate)
#endif
                 
        if (dcvMode == DCV::verify || dcvMode == DCV::checker){
            double forceV = 0.0;
            //VI100_DcvUtil::SafeMode(viAPins);            

            FloatM1D tpMeasureM1D(viAPins.GetNumPins());
            FloatM simM = (float)forceV;

            int numTestPoints(9);
            if(dcvMode == DCV::verify)
                DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 9
            else
                numTestPoints = 2;//the checker only needs to max and min.
            

            // Close LS_GND, HS_LCL
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);

            stringstream limitName;
            double offsetSpec = 0.0;
            double gainSpec = 0.0;
            double dummyVal = 0.0;
                
            // Do verification with test point data
            for (int testPoint = 0; testPoint < numTestPoints; ++testPoint){
                // Wide limits for check(TBD)
                limitName.str("");
                limitName << "OffsetSpec_" << VI100_DcvUtil::FVRanges[vrng] << "V";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVal, dummyVal, offsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "GainSpec"; 
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVal, dummyVal, gainSpec, 0.0, 0.0, 0.0);
                if(dcvMode == DCV::verify) {
                  if(numTestPoints == 9)
                    forceV = vrfPoints[vrng][testPoint];
                  else 
                    forceV = vrfPoints[vrng][0] + testPoint * ((vrfPoints[vrng][8] - vrfPoints[vrng][0]) / (numTestPoints - 1));
                }
                else{
                  forceV = chkPoints[vrng][testPoint] * multiplier;
                  gainSpec = gainSpec * LimMultiplier;
                  offsetSpec = offsetSpec * LimMultiplier;
                }

                if (rail == 0) {
                  if (forceV >= 0.0)
                    continue;
                }
                else {
                  if (forceV < 0.0)
                    continue;
                }

#if 0
                if ((forceV < 0.0) && (rail != 0))
                  continue;
                else if ((forceV >= 0.0) && (rail != 1))
                  continue;
#endif
                
                VI.Force(viAPins, VI_FORCE_V, forceV, VI100_DcvUtil::FVRanges[vrng], iClamps, -iClamps);
                VI.SetMeasureSamples(viAPins, samples);
                VI.SetBandwidth(viAPins, selectBWRange);
                VI.Gate(viAPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif                
                VI.MeasureVAverage(viAPins, tpMeasureM1D, simM);
                
                double tpLolimit = forceV - (fabs(forceV) * gainSpec + offsetSpec);
                double tpHilimit = forceV + (fabs(forceV) * gainSpec + offsetSpec);
                if (dcvMode == DCV::checker) {
                  DiagSupportLib::GetTaskLimits("Tolerance", dummyVal, dummyVal, tolerance, 0.0, 0.0, 0.0);
                  tpLolimit =  forceV - (VI100_DcvUtil::FVRanges[vrng] * tolerance);
                  tpHilimit =  forceV + (VI100_DcvUtil::FVRanges[vrng] * tolerance);
                }
                
                int tpLogId = (vrng * 10000) + (testPoint * 10);
                                
                stringstream tpDlogMsg;
                tpDlogMsg << "Force " << forceV << "V " << "@ " << VI100_DcvUtil::FVRanges[vrng] << "V Range";
                    
                if(VI100_DcvUtil::isSim()){
                    tpMeasureM1D[SITE_1] = forceV;
                }
                    
                // Verfiy or check log
                testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ tpLogId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ tpMeasureM1D[SITE_1],
                /* expected  */ forceV,
                /* loLim     */ tpLolimit,
                /* hiLim     */ tpHilimit,
                /* scaling   */ DCV::DLOG_SCALE_NONE,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ tpDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
                
            } // FV testpoint loop

            // Force 0V at current IRange to avoid glitches
            VI.ForceV(viAPins, 0.0, VI100_DcvUtil::FVRanges[vrng]); // Force 0V
            Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
            VI100_DcvUtil::SafeMode(viAPins);

        } // if (dcvMode == DCV::verify)
    } // vrange loop
    } // Rail loop 
    
#if 0
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fv.writeDataToHw(hwc);
            }
        }
    }  
#endif

    // Reset the rails back to SW default safely
    VI100_DcvUtil::ResetRails(viAiPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageCal::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
}
