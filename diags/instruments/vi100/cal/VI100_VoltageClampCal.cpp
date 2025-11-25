/*************************************************************************\
* (c) Copyright 2021-2024, Cohu, Inc.                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_VoltageClampCal.cpp
//
// Purpose: Calibration of the VI100 voltage clamp of each channel.
// 
// History:
//          09/14/2021  -Wayne Wang  -Rev. 1.0 Created
//////////////////////////////////////////////////////////////////////////

#include "VI100_VoltageClampCal.h"
#include "../common/VI100_Cal_Vrf_TestID_Registry.h" // for VI100_ck_Registry
#include "../common/VI100_DiagUtil.h"
#include "config/phx_vi100/VI100Globals.h"

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "dev/PinSupport.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"                         // DiagSupportLib::GetTaskParameter
#include "/vobs/idrivers/support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"

using namespace LTXC;
using namespace UTL;
using namespace DCV;
using namespace LTXC::PHX_VI100;
using LTXC::VI100_SUP_LIB::ClampsV;

// -----------------------------------------------------------------------------
// Voltage Clamp Cal
// Segment parallel. CH1 & CH17, CH2 & CH18, ..., CH16 & CH32
// Loop On Channel
//    Connect measure path relay
//    Force I = 100uA
//    Set Vclamp to +/-90%
//    Measure V with the Calibrated MV(Vcp90)
//    Set Vclamp to +/-10%
//    Measure V with the Calibrated MV(Vcp10)
//
//    Force I = -50uA
//    Set Vclamp to +/-90%
//    Measure V with the Calibrated MV(Vcn90)
//    Set Vclamp to +/-10%
//    Measure V with the Calibrated MV(Vcn10)
//
// Calculate VClampPos_GE =     (90-(10))/(Vcp90-Vcp10)
// Calculate VClampNeg_GE =(-4.5-(-40.5))/(Vcn10-Vcn90)
// Calculate VClampPos_Off= 90  -VClampPos_GE*Vcp90
// Calculate VClampNeg_Off=-40.5-VClampNeg_GE*Vcn90
// -----------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------------

namespace {

    struct vClampStruct {
        double iForce;
        double iRange;
        double vClamp;
    };
}

// -----------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus VI100_VoltageClampCal::Execute(const utl_IPinML& iPins)
{
    int    samples = 0;
    double selectBw = 160e3;    
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBw", selectBw);    

    double clampOfsTol  = 0.0;
    double clampGainTol = 0.0;
    double dummyVar = 0.0;
    DiagSupportLib::GetTaskLimits("vClamp_Offset_Tolerance", clampOfsTol , dummyVar, dummyVar, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("vClamp_Gain_Tolerance"  , clampGainTol, dummyVar, dummyVar, 0.0, 0.0, 0.0);

    double gainExp   = 1.0;
    double vClampGainSpec   = 0.0;
    double gainLoLim = 0.0;
    double gainHiLim = 0.0;
    double offsetExp   = 0.0;
    double vClampOffsetSpec   = 0.0;
    double offsetLoLim = 0.0;
    double offsetHiLim = 0.0;
    DiagSupportLib::GetTaskLimits("VClampGainSpec",   vClampGainSpec,   gainLoLim,   gainHiLim, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("VClampOffsetSpec", vClampOffsetSpec, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

    std::vector<vClampStruct> vClampInfo = {
        //iForce|              iRange |vClamp
        { 100e-6, VI100_DcvUtil::r500uA, 100.0},
        { -50e-6, VI100_DcvUtil::r500uA,  45.0}
    };

    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    int const CLAMP_POS_IDX = 0;
    int const CLAMP_NEG_IDX = 1;
    int const CLAMP_90PCT_IDX = 0;
    int const CLAMP_10PCT_IDX = 1;
    int const GAIN_TESTID     = 1000;
    int const OFFSET_TESTID   = 2000;
    int const VMEASURE_TESTID = 3000;

    bool testPassed = true;
    int  vMeasTestId  =  0;
    int  gainTestId   =  0;
    int  offsetTestId =  0;
    FloatM  simVal = 0.0;
    double  vMeasLoLim  = 0.0;
    double  vMeasHiLim  = 0.0;
    std::stringstream DlogMsg;
    DlogMsg.str("");

    // Initialize
    //VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500uA, -VI100_DcvUtil::r500uA);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500uA);

    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT); // TODO:replace with "VI100_DcvUtil::ResetAllSwitches()"
    // Write default cal data to HW
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            Core::HWContext::ResourcePusher push(hwc, (*sItr));
            calData.dac.vClampH.writeDefaultsToHw(hwc); // vClampH: positive clamp coefficient
            calData.dac.vClampL.writeDefaultsToHw(hwc); // vClampL: negative clamp coefficient
        }
    }

    // Connect Cal load resistor 1Mohm
    VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::CONNECT);

    // Segment parallel for measure path with channel Cal ralay
    for (int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {

        PinML      msrPins;
        utl_IPinML msrIPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, msrPins, msrIPins, pin);
        if (msrPins.GetNumPins() == 0) // Prevent non selected resource
            continue;

        FloatM1D measureV(msrIPins.GetNumPins());
        FloatS2D vMeasS2D(msrIPins.GetNumPins(), 2, 0.0); // FloatS2D(int dim2, int dim1, double val); "dim2"=2(90%,10%)

        VI100_DcvUtil::SafeMode(msrIPins);
        // Connect channel Cal bus
        VI100_DcvUtil::ConnectChannelSwitches(msrIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

        VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r100V); // Set same vRange for those test points.
                                                           // For calibration formaula, it will be good with same measure range for consistency
        // Set up and measure
        for (int signIdx = CLAMP_POS_IDX; signIdx <= CLAMP_NEG_IDX; ++signIdx) {

            double vClampMax = 0.0;
            double vClampMin = 0.0;
            testPassed = true; // Need initialization, because write cal data depend on "testPassed"

            // Clamp 90% and 10%
            for (int rangeIdx = CLAMP_90PCT_IDX; rangeIdx <= CLAMP_10PCT_IDX; ++rangeIdx) {

                vMeasTestId = VMEASURE_TESTID + (signIdx * 2 + rangeIdx) * 100;
                DlogMsg.str("");
                double clampPercent = 1.0;

                if (rangeIdx == CLAMP_90PCT_IDX)
                    clampPercent = 0.9;
                else if (rangeIdx == CLAMP_10PCT_IDX)
                    clampPercent = 0.1;

                vClampMax = vClampInfo[signIdx].vClamp * clampPercent;
                vClampMin = vClampMax*(-1);
                if (vClampMin <= VI100_DcvUtil::RailNegLimit)
                    vClampMin = VI100_DcvUtil::RailNegLimit;

                if (vClampInfo[signIdx].iForce > 0) {
                    simVal = vClampMax;
                    vMeasHiLim = vClampMax + (fabs(vClampMax) * vClampGainSpec + vClampOffsetSpec);
                    vMeasLoLim = vClampMax - (fabs(vClampMax) * vClampGainSpec + vClampOffsetSpec);
                    DlogMsg << "VClamp= " << vClampMax << "V: Force " << vClampInfo[signIdx].iForce * 1e+6 << "uA, MV";
                }
                else if (vClampInfo[signIdx].iForce < 0) {
                    simVal = vClampMin;
                    vMeasHiLim = vClampMin + (fabs(vClampMin) * vClampGainSpec + vClampOffsetSpec);
                    vMeasLoLim = vClampMin - (fabs(vClampMin) * vClampGainSpec + vClampOffsetSpec);
                    DlogMsg << "VClamp= " << vClampMin << "V: Force " << vClampInfo[signIdx].iForce * 1e+6 << "uA, MV";
                }

                VI.SetBandwidth(msrPins, selectBw);                
                VI.SetMeasureSamples(viAPins, samples);
                double posClamp = ClampsV::GetUnadjustedClampVmax(vClampMax); 
                double negClamp = ClampsV::GetUnadjustedClampVmin(vClampMin); 
                //std::cout << "Unadjusted Pos Clamp Val: " << posClamp << std::endl;
                //std::cout << "Unadjusted Neg Clamp Val: " << negClamp << std::endl;
                VI.SetClampsV(msrPins, posClamp, negClamp);
                //VI.SetClampsV(msrPins, vClampMax, vClampMin);

                VI.ForceI(msrPins, vClampInfo[signIdx].iForce, vClampInfo[signIdx].iRange);

                VI.Gate(msrPins, VI_GATE_ON);

#ifdef DEBUG_DELAY
                Cosmos::MicroSecDelay::wait(30000); // 3ms delay
#endif
                VI.MeasureVAverage(msrPins, measureV, simVal);

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ vMeasTestId,
                    /* utl_IPinML*/ msrIPins,
                    /* FloatS1D  */ measureV[SITE_1],
                    /* expected  */ simVal[SITE_1],
                    /* loLim     */ vMeasLoLim,
                    /* hiLim     */ vMeasHiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ DlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );

                for (int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx)
                    vMeasS2D[pinIdx][rangeIdx] = measureV[SITE_1][pinIdx];

                VI.ForceI(msrPins, 0.0);
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);
            } // For loop: clamp range

            int pinIdx(0);
            gainTestId   = GAIN_TESTID   + signIdx * 100;
            offsetTestId = OFFSET_TESTID + signIdx * 100;

            // Calculate Gain and offset
            for(utl_IPinMLIter pinItr = msrIPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {

                double vClamp = vClampInfo[signIdx].vClamp;
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;

                double vClampGain   = -1.0;
                double vClampOffset = -1.0;
                std::string  dlogComment = "";

                if (signIdx == CLAMP_POS_IDX) {
                    dlogComment = "Positive";

                    vClampGain   =(vClamp * 0.9 - vClamp * 0.1) / ( vMeasS2D[pinIdx][CLAMP_90PCT_IDX] - vMeasS2D[pinIdx][CLAMP_10PCT_IDX]);
                    vClampOffset = vClamp * 0.9 - vClampGain * vMeasS2D[pinIdx][CLAMP_90PCT_IDX];
                }
                else if (signIdx == CLAMP_NEG_IDX) {
                    dlogComment  = "Negative";

                    vClamp       = vClamp * -1.0; // For sink current, expected clamp value is negative
                    vClampGain   =(vClamp * 0.1 - vClamp * 0.9) / ( vMeasS2D[pinIdx][CLAMP_10PCT_IDX] - vMeasS2D[pinIdx][CLAMP_90PCT_IDX]);
                    vClampOffset = vClamp * 0.9 - vClampGain * vMeasS2D[pinIdx][CLAMP_90PCT_IDX];
                    // Negative clamp coeffs need to be sign inverted
                    vClampOffset *= -1;
                }

                DlogMsg.str("");
                DlogMsg << "VClamp " << dlogComment << " Gain";

                GenericDlog::DLog(
                    /* testID   */ gainTestId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ vClampGain,
                    /* expected */ gainExp,
                    /* loLim    */ gainLoLim,
                    /* hiLim    */ gainHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_GAIN,
                    /* comment  */ DlogMsg.str().c_str() );

                DlogMsg.str("");
                DlogMsg << "VClamp " << dlogComment << " Offset";

                GenericDlog::DLog(
                    /* testID   */ offsetTestId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ vClampOffset,
                    /* expected */ offsetExp,
                    /* loLim    */ offsetLoLim,
                    /* hiLim    */ offsetHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ DlogMsg.str().c_str() );

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                std::vector<double> calCoeffs1D;
                calCoeffs1D.clear();
                calCoeffs1D.push_back(vClampOffset);
                calCoeffs1D.push_back(vClampGain);
                calCoeffs1D.push_back((0)); // C2
                calCoeffs1D.push_back((0)); // C3
                
                Cosmos::ConstArrayOfDouble coeffs(&calCoeffs1D[0], calCoeffs1D.size(), false);
                // write gain and offset into register
                if (testPassed) {
                    if (signIdx == CLAMP_POS_IDX)
                        calData.dac.vClampH.accessElement()[0][chan-1].setDArray(coeffs);
                    else if (signIdx == CLAMP_NEG_IDX)
                        calData.dac.vClampL.accessElement()[0][chan-1].setDArray(coeffs);
                }
            }
        } // For loop: positive or negtive

        VI100_DcvUtil::SafeMode(msrIPins);
        VI100_DcvUtil::ConnectChannelSwitches(msrIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT); // Initialize
    } // For loop(Pin Idx) of sengment parallel

    // Write calData to Hw
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            Core::HWContext::ResourcePusher push(hwc, (*sItr));
            calData.dac.vClampH.writeDataToHw(hwc);
            calData.dac.vClampL.writeDataToHw(hwc);
        }
    }

    VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::DISCONNECT); // Initialize
    // Move the rails to the SW default 1 bank at a time to avoid board shutdown
    VI100_DcvUtil::ResetRails(viAiPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_VoltageClampCal::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------

