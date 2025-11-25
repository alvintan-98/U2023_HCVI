/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_AwgOffsetCal.cpp
//
// Purpose:
// DDS Source differential offset calibration. Dig cal is a pre-requisite.
// For algorithm, See PRISM PPS
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/mockingbird_pps.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_AwgOffsetCal.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Cal_Vrf_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "../check/PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "support_lib/prism/config/prismConfigSupport.h"        // for getPairChannelRsrcItem()
#include <math.h>
#include <cfloat>                                               // DBL_MAX

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace UTL;
using namespace std;

// ---------------------------------------------------------------------------

namespace {

    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_AwgOffsetCal::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    // Although this is an AWG (source) cal, it uses the DIG to measure, so the
    // user must select all of the corresponding DIG pins in SMC+.  For example,
    // if you want to calibrate AWG channel 1, you must also select DIG channel
    // 1.
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(iPins.GetFilteredTesterBusResource());
    int nSamples = 256;  // ENOB = 4
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    double sampleRate = 400e+6; // Max rate for PRISM
    int dcvMode = 0;
    bool forceCalSave = false;
    bool enablen20dB = false;
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(numDigPins, nSamples, 0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("forceCalSave", forceCalSave);
    DiagSupportLib::GetCharParameter("enablen20dB", enablen20dB);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        using namespace LTXC::PHX_PRISM;
        int const slot = sItr.getSlotId();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            if (dcvMode == DCV::calibrate) {
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.source.dc.vos.writeDefaultsToHw(hwc);
            }
        }
    }

    // Per email discussion with Rich and Xiaojun on 2018-12-11, Diff offset cal
    // is to be run with the differential connection path only.
    PRISMDcvUtil::connectType conn=PRISMDcvUtil::differential;
    {
        // For DSP.Connect and a couple other places, we must specify whether we
        // want the SE+, SE-, or diff (both) pins.  Everywhere else, we want a
        // single pin per user channel.
        PinML digPNPins;
        PinML srcPNPins;
        PRISMDcvUtil::getSrcDigPins(iPins, conn, PRISMDcvUtil::aPins, srcPNPins, digPNPins);
        utl_IPinML srciPNPins = UTL_GetInternalPinML(srcPNPins);

        // The test points represent the source offset voltage.
        // Subscripts are voltage range (major) and test
        // point (minor).
        // Test points are defined for 3 ranges mainly for historical reasons.
        // The SRC offset DAC is always calibrated (and verified) at the same
        // dc levels, regardless of attenuator selection.
        double const calPoints[3][3] = {
            { -0.260, 0.260, 0.00 },
            { -0.130, 0.130, 0.00 },
            { -0.026, 0.026, 0.00 },
        };
        double const chkPoints[3][3] = {
            { -0.6500, 0.0, 0.6500, },
            { -0.1625, 0.0, 0.1625, },
            { -0.0650, 0.0, 0.0650, },
        };
        double const vrfPoints[3][7] = {
            { -0.650, -0.3250, -0.1625,  0.0, 0.16250, 0.3250, 0.650, },
            { -0.325, -0.1625, -0.08125, 0.0, 0.08125, 0.1625, 0.325, },
            { -0.065, -0.0325, -0.01625, 0.0, 0.01625, 0.0325, 0.065, },
        };
        FloatS2D testPoints(vrfPoints);
        switch (dcvMode) {
            case DCV::checker:
                testPoints = chkPoints;
                break;
            case DCV::calibrate:
                testPoints = calPoints;
                break;
            case DCV::verify:
                testPoints = vrfPoints;
                break;
            default: break;
        }
        if (dcvMode == DCV::calibrate)
            testPoints = calPoints;
        unsigned const numTestPointsPerRange = testPoints[0].GetSize();
        // These are the Source and Digitizer voltage ranges
        double vRanges[] = {2.0, 1.0, 0.2};
        unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

        for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
            if ((!enablen20dB) && (vrng == 2))
                continue;
            // double vrange = vRanges[vrng];
            FloatS1D y1Data(numDigPins);
            FloatS1D y2Data(numDigPins);
            FloatS1D y3Data(numDigPins);
            FloatS1D gainData(numDigPins);
            FloatS1D offsetRTO(numDigPins);   // referred to output
            FloatS1D offsetRTI(numDigPins);   // referred to input

            // double const LSB = SRC_VOS_DAC_REF_VAL_LSB;   // 31.783 uV
            // Open all Relays & Set all channels' Input Impedance to HiZ.
            hwc.usDelay().wait(); // Wait for all queued tag delays.

            // Set DDS to zero amplitude, and Source common mode = 0V.
            StringS waveformName = "0Vdc";
            DSP.DefineSineWaveform(waveformName, srcPins, 0 /*Amplitude*/, 0, 0/*frequency*/, 0, UTL_VOID);
            DSP.SetRange(waveformName,vRanges[vrng]/2.0);
            DSP.Select(waveformName, srcPins);

            // Close AWG, DIG, P, N Switches as appropriate for the selected
            // connection mode.
            // Call DSP.Connect and DSP.SetDUTImpedance to select the right cal
            // values in the FPGA.
            DSP.SetDUTImpedance(digPNPins, 50.0);
            DSP.SetCommonModeOffset(digPins, 0.0);
            DSP.SetOffsetMode(srcPNPins+digPNPins, DSP_OFFSET_INTERNAL);
            PRISMDcvUtil::shortHfToLf(digiPins);
            PRISMDcvUtil::closeCalRel(digiPins);
            hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
            PRISMDcvUtil::forceZero(iPins);

            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // This case doesn't apply for SRC Offset cal.
                    break;
                case PRISMDcvUtil::seMinus:
                    // This case doesn't apply for SRC Offset cal.
                    break;
                case PRISMDcvUtil::differential:
                    DSP.SetOffsetMode(srcPNPins+digPNPins, DSP_OFFSET_INTERNAL);
                    DSP.Connect(srcPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    break;
                default: break;
            }
            PRISMDcvUtil::openHfToLf(digiPins);
            PRISMDcvUtil::openCalRel(digiPins);

            hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
            DSP.SetDUTImpedance(digPNPins, DBL_MAX);
            DSP.SetOffsetMode(digPNPins, DSP_OFFSET_INTERNAL);
            DSP.SetCommonModeOffset(digPNPins, 0.0);


            for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {
                // Meas. from ADC.
                // Setup.
                StringS wvfmName = "DIGCapture";
                DSP.DefineWaveform(wvfmName, digPins);
                DSP.SetRange(wvfmName, vRanges[0]);
                DSP.SetSampleRate(wvfmName, sampleRate);
                DSP.SetPoints(wvfmName, nSamples);

                // Measure.
                DSP.Select(wvfmName, digPins);   // associate waveform with pins
                DSP.Prepare();
                // Prepare() needs to be called before setting the Offset Dac
                // voltage
                // Set the diff offset DAC to the selected cal point / test point.
                if (dcvMode == DCV::calibrate) {
                    // DAC is 16 bits, straight binary coding (not 2's comp), with
                    // full range from -4.096V to +4.096V.
                    PRISMDcvUtil::setVoffset(srciPins, testPoints[0][tp]);
                }
                else {
                    // Note:  if you call DSP.Prepare for any AWG pins, the offset from
                    // the AWG waveform will override what was specified here.
                    DSP.SetStaticDCOutput(srcPins, testPoints[0][tp]);
                }
                // Allow signal to settle before starting DIG.
                hwc.usDelay().wait(reg.getTag(1000).get());

                DSP.Start(srcPins);
                hwc.usDelay().wait(reg.getTag(settleTime).get());
                hwc.usDelay().wait();
                DSP.Start(digPins);
                DSP.Wait(digPins);
                DSP.Stop(digPins);
                // Src is stopped after dlog breakpoint
                FloatM2D digData = UTL_VOID;

                double vexpect = 0.0;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                double offsetLoLim  = 0.0;
                double offsetHiLim  = 0.0;
                double pctLoLim  = 1.0;
                double pctHiLim  = 1.0;
                // double offsetLoLim = 0.0;
                // double offsetHiLim = 0.0;
                stringstream limitName;
                limitName << "awg_offset_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                limitName << PRISMDcvUtil::connectNames[conn];
                limitName << "_" << PRISMDcvUtil::ddsRangeNames[vrng] << "_abs_of_range";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

                limitName.str("");
                limitName << "awg_offset_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                limitName << PRISMDcvUtil::connectNames[conn];
                limitName << "_" << PRISMDcvUtil::ddsRangeNames[vrng] << "_pct";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctLoLim, pctHiLim, 0.0, 0.0, 0.0);

                if (isSim() && (dcvMode == DCV::calibrate)) {
                    // Simulated array values come from the "handy dc cal
                    // spreadsheet." Subscripts are [termination][connection].
                    // Values are are for the 1.0V range; lower range values are
                    // obtained by simple division.
                    // For AWG offset cal, SE+ and SE- are not used.
                    double y1SimVal[3] = {
                        //   SE+       SE-     diff
                        0.00000, -0.00000,  0.781200 };
                    double y2SimVal[3] = {
                        //   SE+       SE-     diff
                        -0.00000,  0.00000, -0.773640 };
                    switch (tp) {
                        case 0:
                            vexpect = -2.0 * y1SimVal[conn]; break;
                        case 1:
                            vexpect = -2.0 * y2SimVal[conn]; break;
                        case 2:
                            vexpect = 0.0; break;  // 3rd calpoint is at zero.
                        default:
                            vexpect = 0.0;
                            break;
                    }
                    switch (vrng) {
                        case 0:  // 2.0V
                            break;
                        case 1:  // 1.0V
                            vexpect /= 2.0;
                            break;
                        case 2:  // 0.2V
                            vexpect /= 10.0;
                            break;
                        default:
                            cout << "Unexpected vrng value " << __FILE__ << " " << __LINE__ << endl;
                            break;
                    }
                }

                {
                    // AWG offset DAC accuracy spec is +/- 45mV.
                    vexpect = 2 * testPoints[0][tp];
                    if (vexpect < 0.0) {
                        loLim = (vexpect*pctHiLim) - (offsetLoLim);
                        hiLim = (vexpect*pctLoLim) + (offsetHiLim);
                    } else {
                        loLim = (vexpect*pctLoLim) - (offsetLoLim);
                        hiLim = (vexpect*pctHiLim) + (offsetHiLim);
                    }
                }

                // Read measurement samples.
                FloatS2D simData(numDigPins, nSamples, vexpect);
                DSP.ReadWaveform(wvfmName, digPins, digData, simData);
                // Avg measured results
                FloatS1D digAvg(numDigPins);
                for (unsigned int i=0; i < numDigPins; ++i) {
                    digAvg[i] = PRISMDcvUtil::average(digData[SITE_1][i], nSamples);
                }
                // Save first 2 measurements for calculating cal values.
                if (dcvMode == DCV::calibrate) {
                    if (tp == 0)
                        y1Data = digAvg;
                    else if (tp == 1)
                        y2Data = digAvg;
                    else if (tp == 2)
                        y3Data = digAvg;
                }

                stringstream comment;
                comment << "TP = " << testPoints[0][tp] << "V, Vrange = " ;
                comment << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                comment << ", HiZ" ;
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ ++testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ digAvg,
                        /* expected  */ vexpect,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ comment.str().c_str());
                DSP.Stop(srcPins);
            }  // for tp

            if (dcvMode == DCV::calibrate) {
                // Calculate Gain and Offset per the equations in the PPS
                utl_IPinMLIter pinItr;
                utl_IRFloatS1DIter y1Itr(y1Data, pinItr);
                utl_IRFloatS1DIter y2Itr(y2Data, pinItr);
                utl_IRFloatS1DIter y3Itr(y3Data, pinItr);
                int inst(0);
                int prevSlot = -1;
                PHX_PRISM::PRISMBoardCalData *calData(0);
                for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                    double const y1(*y1Itr);
                    double const y2(*y2Itr);
                    double const y3(*y3Itr);
                    int slot = (*pinItr).GetBoardSlot();
                    if (slot != prevSlot) {
                        // Get pointer to the cal data struct for the current slot.
                        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                        prevSlot = slot;
                        if (instr) {
                            Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                            calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                            if (calData == 0) {
                                std::ostringstream msg;
                                msg << "Could not find cal table for PRISM slot " << slot ;
                                COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                            }
                        }
                    }

                    Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                    // There should be only 1 ResourceItem in rsrc
                    // Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());
                    // int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                    Cosmos::ArrayOfDouble coeffs;

                    double slope = ((calPoints[0][1] - calPoints[0][0]) / (y2 - y1));
                    if (showDebug)
                    {
                        std::cout << "calPoints[1] = " << calPoints[0][1] << std::endl;
                        std::cout << "calPoints[0] = " << calPoints[0][0] << std::endl;
                        std::cout << "y2 = " << y2 << std::endl;
                        std::cout << "y1 = " << y1 << std::endl;
                    }
                    //gainData[inst] = -1.0 * (slope);
                    gainData[inst] = slope;

                    // RTO:  referred to output, RTI:  referred to input.  RTO is the
                    // observed offset, RTI is the value applied in hardware, I think.

                    // double ofsDacLSB = 125;  // in uV
                    offsetRTO[inst] = (calPoints[0][0] - (slope * (y1)));
                    offsetRTI[inst] = y3/2.0;
                    // Div by 4 to provide resolution suitable for the allowed
                    // customer range of the offset DAC (+/- 650mV).
                    //gainData[inst] = fabs(gainData[inst]);
                    gainData[inst] = fabs(2.0 * gainData[inst]);
                    ++inst;
                }  // for pinItr

                // Datalog the gain and offset.
                stringstream comment, limitName;
                double vexpect = 0.0;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                limitName << "awg_offset_cal_" << PRISMDcvUtil::connectNames[conn] << "_gain_"
                    << PRISMDcvUtil::ddsRangeNames[vrng];
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment << "gain Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ ++testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ gainData,
                        /* expected  */ vexpect,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_NONE,
                        /* units     */ DCV::DLOG_UNIT_NONE,
                        /* comment   */ comment.str().c_str());

                // Datalog offset RTO, then offset RTI, both with the same limits.
                // Offset RTI is the one that will be saved in the cal file.
                comment.str("");
                limitName.str("");
                limitName << "awg_offset_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTO_"
                    << PRISMDcvUtil::ddsRangeNames[vrng];
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment << "offset RTO Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ ++testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ offsetRTO,
                        /* expected  */ vexpect,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ comment.str().c_str());

                comment.str("");
                limitName.str("");
                limitName << "awg_offset_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTI_"
                    << PRISMDcvUtil::ddsRangeNames[vrng];
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment << "offset RTI Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ ++testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ offsetRTI,
                        /* expected  */ vexpect,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ comment.str().c_str());

                if (testPassed || forceCalSave) {
                    // If cal values are valid or forceCalSave is set, save cal data here

                    int prevSlot = -1;
                    PHX_PRISM::PRISMBoardCalData *calData(0);
                    utl_IPinMLIter pinItr;
                    utl_IRFloatS1DIter gainItr(gainData, pinItr);
                    utl_IRFloatS1DIter offsetItr(offsetRTI, pinItr);
                    int inst = 0;
                    for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                        int slot = (*pinItr).GetBoardSlot();
                        if (slot != prevSlot) {
                            // Get pointer to the cal data struct for the current slot.
                            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                            prevSlot = slot;
                            if (instr) {
                                Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                                calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                                if (calData == 0) {
                                    std::ostringstream msg;
                                    msg << "Could not find cal table for PRISM slot " << slot ;
                                    COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                                }
                            }
                        }
                        Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                        // There should be only 1 ResourceItem in rsrc
                        Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());

                        double coeffs1D[2] = {offsetRTI[inst], gainData[inst]};
                        Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
                        Core::HWContext::ResourcePusher push(hwc, rsrc);
                        // The double array is the coefficients C0, C1, etc. (offset, gain).
                        // Subscripts are [range][channel].  The calfile uses sequential
                        // indices for channel (0..7), not the raw testerbus resource
                        // numbers.
                        int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                        switch (conn) {
                            case PRISMDcvUtil::sePlus: // intentionally dropped to next case
                            case PRISMDcvUtil::seMinus:
                                break;
                            case PRISMDcvUtil::differential:
                                // Differential is the only supported connect path for diff
                                // offset cal.
                                calData->source.dc.vos.data.accessElement()[vrng][chan].setDArray(coeffs);
                                //calData->source.dc.vos.data.writeDataToHw(hwc);
                                break;
                            default: break;
                        }
                        ++inst;

                    }  // for pinItr
                }  // if testPassed
            }  // if (dcvMode == calibrate)
            DSP.SetStaticDCOutput(srcPins, 0.0);
            DSP.SetDUTImpedance(digPNPins, 50.0);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            DSP.Disconnect(digPNPins, DSP_LOOPBACK);
            DSP.Disconnect(srcPNPins, DSP_LOOPBACK);
        }  // for vrng
        PRISMDcvUtil::forceZero(iPins);
        // Use LoZ term to keep DIG inputs close to 0V.
        DSP.SetDUTImpedance(digPNPins, 50);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    }  // for conn

    if ((dcvMode == DCV::calibrate) && (testPassed || forceCalSave)) {
        int prevSlot = -1;
        PHX_PRISM::PRISMBoardCalData *calData(0);
        utl_IPinMLIter pinItr;
        // int inst = 0;
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            if (slot != prevSlot) {
                // Get pointer to the cal data struct for the current slot.
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                prevSlot = slot;
                if (instr) {
                    Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                    calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                    if (calData == 0) {
                        std::ostringstream msg;
                        msg << "Could not find cal table for PRISM slot " << slot ;
                        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                    }
                }
                calData->source.dc.vos.data.writeDataToHw(hwc);
            }
        }
    }

    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero). Set THCtl
    // Vforce to 0V.
    DSP.SetCommonModeOffset(digPins, 0.0);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::checkAllBusy(srciPins);
    PRISMDcvUtil::checkAllBusy(digiPins);

    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_AwgOffsetCal::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Core::Register &reg(hwc.getRegister());

    //DUT_Connect
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(srciPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::setDdsTone(srcPinsRsrc, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0 /*phase*/);
}

// ---------------------------------------------------------------------------

// This is a verify-only test (not a calibration) that shows the effect of
// changing the source common-mode voltage while holding source differential
// offset fixed.
LTXC::DCVAPI::DiagStatus PRISM_AwgOffsetVsVcm::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    // Although this is an AWG (source) cal, it uses the DIG to measure, so the
    // user must select all of the corresponding DIG pins in SMC+.  For example,
    // if you want to calibrate AWG channel 1, you must also select DIG channel
    // 1.
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(iPins.GetFilteredTesterBusResource());
    int nSamples = 256;  // ENOB = 4
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    double sampleRate = 400e+6; // Max rate for PRISM
    int dcvMode = 0;
    bool enablen20dB = false;
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(numDigPins, nSamples, 0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("enablen20dB", enablen20dB);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Per email discussion with Rich and Xiaojun on 2018-12-11, Diff offset cal
    // is to be run with the differential connection path only.
    PRISMDcvUtil::connectType conn=PRISMDcvUtil::differential;
    {
        // For DSP.Connect and a couple other places, we must specify whether we
        // want the SE+, SE-, or diff (both) pins.  Everywhere else, we want a
        // single pin per user channel.
        PinML digPNPins;
        PinML srcPNPins;
        PRISMDcvUtil::getSrcDigPins(iPins, conn, PRISMDcvUtil::aPins, srcPNPins, digPNPins);
        utl_IPinML srciPNPins = UTL_GetInternalPinML(srcPNPins);

        // The test points represent the source offset voltage.
        // Subscripts are voltage range (major) and test
        // point (minor).
        double const chkPoints[3][3] = {
            { -0.3250, 0.0, 0.325 },
            { -0.1625, 0.0, 0.1625, },
            { -0.0325, 0.0, 0.0325 },
        };
        double const vrfPoints[3][6] = {
            { -1.200, -1.0240,  0.0, 1.200, 2.200, 3.000  },
            { -0.600, -0.5120,  0.0, 0.600, 1.100, 1.500  },
            { -0.120, -0.1024,  0.0, 0.120, 0.220, 0.300  },
        };
        FloatS2D testPoints(vrfPoints);
        switch (dcvMode) {
            case DCV::checker:
                testPoints = chkPoints;
                break;
            case DCV::calibrate:
                // Do nothing, this is not a cal task.
                break;
            case DCV::verify:
                testPoints = vrfPoints;
                break;
            default: break;
        }
        unsigned const numTestPointsPerRange = testPoints[0].GetSize();
        // These are the Source and Digitizer voltage ranges
        double vRanges[] = {2.0, 1.0, 0.2};
        unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

        for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
            if ((!enablen20dB) && (vrng == 2))
                continue;
            // double vrange = vRanges[vrng];
            FloatS1D y1Data(numDigPins);
            FloatS1D y2Data(numDigPins);
            FloatS1D y3Data(numDigPins);
            FloatS1D gainData(numDigPins);
            FloatS1D offsetRTO(numDigPins);   // referred to output
            FloatS1D offsetRTI(numDigPins);   // referred to input
            for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {

                // double const LSB = SRC_VOS_DAC_REF_VAL_LSB;   // 31.783 uV
                // Open all Relays & Set all channels' Input Impedance to HiZ.
                PRISMDcvUtil::disconnectAll(iPins);
                hwc.usDelay().wait(); // Wait for all queued tag delays.
                PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);

                // Disconnect digitizer VCM_DAC
                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmDisconnect);
                // Set DDS to zero amplitude, and Source common mode = 0V.
                PRISMDcvUtil::setDdsTone(srcPinsRsrc, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0 /*phase*/);

                // Close AWG, DIG, P, N Switches as appropriate for the selected
                // connection mode.
                // Call DSP.Connect and DSP.SetDUTImpedance to select the right cal
                // values in the FPGA.
                PRISMDcvUtil::forceZero(iPins);
                DSP.SetDUTImpedance(digPNPins, DBL_MAX);

                switch (conn) {
                    case PRISMDcvUtil::sePlus:
                        // This case doesn't apply for SRC Offset cal.
                        break;
                    case PRISMDcvUtil::seMinus:
                        // This case doesn't apply for SRC Offset cal.
                        break;
                    case PRISMDcvUtil::differential:
                        DSP.Connect(srcPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        DSP.SetOffsetMode(srcPNPins, DSP_OFFSET_INTERNAL);
                        DSP.SetOffsetMode(digPNPins, DSP_OFFSET_INTERNAL);
                        break;
                    default: break;
                }
                // While the DDS attenuators precede the offset DAC in the signal
                // path, there may be some effect on the output level, so we plan to
                // calibrate for all ranges.
                PRISMDcvUtil::ddsRangeType srcRng = PRISMDcvUtil::ddsBypass;
                switch (vrng) {
                    case 0:  srcRng = PRISMDcvUtil::ddsBypass; break;
                    case 1:  srcRng = PRISMDcvUtil::n6db; break;
                    case 2:  srcRng = PRISMDcvUtil::n20db; break;
                    default: break;
                }
                PRISMDcvUtil::setDdsRange(srciPins, srcRng);
                PRISMDcvUtil::checkAllBusy(srciPins);
                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                // Set the diff offset DAC to zero, and set the VCM DAC to the
                // selected test point.  Note:  if you call DSP.Prepare for
                // any AWG pins, the offset and/or VCM from the AWG waveform
                // will override what was specified here.
                double voffset = 0.0;
                DSP.SetStaticDCOutput(srcPins, voffset);
                DSP.SetCommonModeOffset(srcPins, testPoints[0][tp]);
                // Allow signal to settle before starting DIG.
                hwc.usDelay().wait(reg.getTag(1000).get());

                // Meas. from ADC.
                // Setup.
                StringS wvfmName = "DIGCapture";
                DSP.DefineWaveform(wvfmName, digPins);
                DSP.SetRange(wvfmName, vRanges[0]);
                DSP.SetSampleRate(wvfmName, sampleRate);
                DSP.SetPoints(wvfmName, nSamples);

                // Measure.
                DSP.Select(wvfmName, digPins);   // associate waveform with pins
                DSP.Prepare();
                DSP.Start(digPins);
                DSP.Wait(digPins);
                DSP.Stop(digPins);
                FloatM2D digData = UTL_VOID;

                double vexpect = 0.0;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                // double offsetLoLim = 0.0;
                // double offsetHiLim = 0.0;
                stringstream limitName;
                limitName << "awg_offset_vcm_" << PRISMDcvUtil::getTestNamePrefix(dcvMode)
                          << "_" << PRISMDcvUtil::connectNames[conn]
                          << "_" << PRISMDcvUtil::ddsRangeNames[vrng];
                // For calibration, test limits come directly from the XML file, and
                // are specified per test point (cal point).  For checker and
                // verify, which can have many test points, the limits are applied
                // as a % of reading.
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

                // TODO:  Sync up limits calculation with the way it's done in PRISM_AwgOffsetCal.
                if (dcvMode != DCV::calibrate) {
                    // AWG offset DAC accuracy spec is +/- 45mV.
                    vexpect = voffset;
                    loLim = vexpect + (loLim);
                    hiLim = vexpect + (hiLim);
                }

                // Read measurement samples.
                FloatS2D simData(numDigPins, nSamples, vexpect);
                DSP.ReadWaveform(wvfmName, digPins, digData, simData);
                // Avg measured results
                FloatS1D digAvg(numDigPins);
                for (unsigned int i=0; i < numDigPins; ++i) {
                    digAvg[i] = PRISMDcvUtil::average(digData[SITE_1][i], nSamples);
                }

                stringstream comment;
                comment << "Vos = 0V, Vcm = " << testPoints[0][tp] << "V, Vrange = " ;
                comment << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                testPassed &= PRISMDcvUtil::DLog(
                                                 /* testID    */ ++testID,
                                                 /* utl_IPinML*/ digiPins,
                                                 /* FloatS1D  */ digAvg,
                                                 /* expected  */ vexpect,
                                                 /* loLim     */ loLim,
                                                 /* hiLim     */ hiLim,
                                                 /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                 /* units     */ DCV::DLOG_UNIT_VOLT,
                                                 /* comment   */ comment.str().c_str());
            }  // for tp

        DSP.Disconnect(digPNPins, DSP_LOOPBACK);
        DSP.Disconnect(srcPNPins, DSP_LOOPBACK);
        }  // for vrng
        PRISMDcvUtil::forceZero(iPins);
        // Use LoZ term to keep DIG inputs close to 0V.
        DSP.SetDUTImpedance(digPins, 50);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    }  // for conn

    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero). Set THCtl
    // Vforce to 0V.
    DSP.SetCommonModeOffset(digPins, 0.0);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::checkAllBusy(srciPins);
    PRISMDcvUtil::checkAllBusy(digiPins);

    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_AwgOffsetVsVcm::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Core::Register &reg(hwc.getRegister());

    //DUT_Connect
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(srciPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::setDdsTone(srcPinsRsrc, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0 /*phase*/);
}

// ---------------------------------------------------------------------------
