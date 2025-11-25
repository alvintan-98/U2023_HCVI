/*************************************************************************\
* (c) Copyright 2019-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_AwgCal.cpp
//
// Purpose:
// DDS Source differential offset calibration. Dig cal is a pre-requisite.
// For algorithm, See PRISM PPS
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/mockingbird_pps.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_AwgCal.h"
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

LTXC::DCVAPI::DiagStatus PRISM_AwgCal::Execute(const utl_IPinML& iPins)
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
    Core::Resource awgPrism("AWGPRISM");
    srcPinsRsrc &= awgPrism;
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
    double asf1 =  0.8;   // amplitude at cal point 1
    double asf2 =  0.8;   // amplitude at cal point 2
    double pow1 =  M_PI;  // phase shift at cal point 1 (radians)
    double pow2 =  0.0;   // phase shift at cal point 2 (radians)
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(numDigPins, nSamples, 0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("forceCalSave", forceCalSave);
    DiagSupportLib::GetCharParameter("enablen20dB", enablen20dB);
    DiagSupportLib::GetCharParameter("asf1", asf1);
    DiagSupportLib::GetCharParameter("asf2", asf2);
    DiagSupportLib::GetCharParameter("pow1", pow1);
    DiagSupportLib::GetCharParameter("pow2", pow2);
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
                calData.source.dc.asf.writeDefaultsToHw(hwc);
            }
        }
    }

    PRISMDcvUtil::connectType conn=PRISMDcvUtil::differential;
    {
        int term = PRISMDcvUtil::LoZ;
        {
            // The test points represent the source offset voltage.
            // Subscripts are voltage range (major) and test
            // point (minor).
            struct TestPoint {
                double asf;
                double pow;
            };
            TestPoint calPoints[3][2] = {
                // Per-range voltage scaling is provided by the ASF.
                { {asf1,      pow1}, {asf2,      pow2} },
                { {asf1/2.0,  pow1}, {asf2/2.0,  pow2} },
                { {asf1/10.0, pow1}, {asf2/10.0, pow2} },
            };
            unsigned const numCalPointsPerRange = sizeof(calPoints[0]) / sizeof(calPoints[0][0]);

            // Check at zero and full-scale, PI/2 and 3PI/2 radians corresponds to +FS and
            // -FS.
            TestPoint chkPoints[3][4] = {
                { {0.0, M_PI/2.0}, {1.0, M_PI/2.0}, {0.0, M_PI*1.5}, {1.0, M_PI*1.5} },
                { {0.0, M_PI/2.0}, {0.5, M_PI/2.0}, {0.0, M_PI*1.5}, {0.5, M_PI*1.5} },
                { {0.0, M_PI/2.0}, {0.1, M_PI/2.0}, {0.0, M_PI*1.5}, {0.1, M_PI*1.5} },
            };
            unsigned const numChkPointsPerRange = sizeof(chkPoints[0]) / sizeof(chkPoints[0][0]);

            // Verify at zero, 50% and full-scale, PI/2 and 3PI/2 radians corresponds to +FS
            // and -FS.
            TestPoint vrfPoints[3][10] = {
                { {0.0, M_PI/2.0}, {0.25, M_PI/2.0},  {0.5, M_PI/2.0},  {0.75, M_PI/2.0},  {1.0, M_PI/2.0},
                  {0.0, M_PI*1.5}, {0.25, M_PI*1.5},  {0.5, M_PI*1.5},  {0.75, M_PI*1.5},  {1.0, M_PI*1.5}, },
                { {0.0, M_PI/2.0}, {0.125, M_PI/2.0}, {0.25, M_PI/2.0}, {0.375, M_PI/2.0}, {0.5, M_PI/2.0},
                  {0.0, M_PI*1.5}, {0.125, M_PI*1.5}, {0.25, M_PI*1.5}, {0.375, M_PI*1.5}, {0.5, M_PI*1.5}, },
                { {0.0, M_PI/2.0}, {0.025, M_PI/2.0}, {0.05, M_PI/2.0}, {0.075, M_PI/2.0}, {0.1, M_PI/2.0},
                  {0.0, M_PI*1.5}, {0.025, M_PI*1.5}, {0.05, M_PI*1.5}, {0.075, M_PI*1.5}, {0.1, M_PI*1.5}, },
            };
            unsigned const numVrfPointsPerRange = sizeof(vrfPoints[0]) / sizeof(vrfPoints[0][0]);

            // These are the Source and Digitizer voltage ranges that we calibrate.
            double vRanges[] = {2.0, 1.0, 0.2};
            double srcRanges[] = {1.0, 0.5, 0.1};
            unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
            for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
                if ((!enablen20dB) && (vrng == 2))
                    continue;
                TestPoint *testPoints(0);
                unsigned numTestPoints(0);
                switch (dcvMode) {
                    case DCV::checker:
                        testPoints = &chkPoints[vrng][0];
                        numTestPoints = numChkPointsPerRange;
                        break;
                    case DCV::calibrate:
                        testPoints = calPoints[vrng];
                        numTestPoints = numCalPointsPerRange;
                        break;
                    case DCV::verify:
                        testPoints = vrfPoints[vrng];
                        numTestPoints = numVrfPointsPerRange;
                        break;
                    default: break;
                }
                unsigned const numTestPointsPerRange = numTestPoints;

                // double vrange = vRanges[vrng];
                FloatS1D y1Data(numDigPins);
                FloatS1D y2Data(numDigPins);
                FloatS1D gainData(numDigPins);
                FloatS1D offsetRTO(numDigPins);   // referred to output
                PRISMDcvUtil::disconnectAll(iPins);
                //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
                // Disconnect digitizer VCM_DAC

                hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
                DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
                PRISMDcvUtil::forceZero(iPins);
                switch (conn) {
                    case PRISMDcvUtil::sePlus:
                        // This case doesn't apply for SRC DC cal.
                        break;
                    case PRISMDcvUtil::seMinus:
                        // This case doesn't apply for SRC DC cal.
                        break;
                    case PRISMDcvUtil::differential:
                        DSP.SetCommonModeOffset(digPins, 0.0);
                        DSP.SetCommonModeOffset(srcPins, 0.0);
                        // Note:  if you call DSP.Prepare for any AWG pins, the offset from
                        // the AWG waveform will override what was specified here.
                        DSP.SetStaticDCOutput(srcPins, 0.0);
                        hwc.usDelay().wait(reg.getTag(1000).get());
                        PRISMDcvUtil::shortHfToLf(iPins);
                        PRISMDcvUtil::closeCalRel(iPins);
                        DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                        PRISMDcvUtil::openCalRel(iPins);
                        PRISMDcvUtil::openHfToLf(iPins);
                        break;
                    default: break;
                }
                PRISMDcvUtil::shortHfToLf(iPins);
                PRISMDcvUtil::closeCalRel(iPins);
                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                hwc.usDelay().wait(); // Wait for all queued tag delays.
                // Open all Relays & Set all channels' Input Impedance to HiZ.
                // Close AWG, DIG, P, N Switches as appropriate for the selected
                // connection mode.
                // Call DSP.Connect and DSP.SetDUTImpedance to select the right cal
                // values in the FPGA.
                switch (term) {
                    case PRISMDcvUtil::HiZ:
                        DSP.SetDUTImpedance(digPins, DBL_MAX);
                        //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
                        break;
                    case PRISMDcvUtil::LoZ:
                        DSP.SetDUTImpedance(digPins, 50.0);  // differential, 2 * 50
                        //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
                        break;
                    default: break;
                }
                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                PRISMDcvUtil::openCalRel(iPins);
                PRISMDcvUtil::openHfToLf(iPins);
                hwc.usDelay().wait(reg.getTag(settleTime).get());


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
                for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {
                    if ((verbose == 0) && (testPoints[tp].asf == 0.0) && (dcvMode == DCV::verify)) {
                        // Do not test at 0.0V in production, because it will
                        // not meet the limits of +/- 5.6% (0.5dB).  5.6% of
                        // zero is still zero.
                        continue;
                    }
                    // Set the DDS ASF (amplitude) and POW (phase) to the selected test point.
                    StringS const awgWaveform("SineWave");
                    DSP.DefineSineWaveform(awgWaveform, srcPins, testPoints[tp].asf /*Amplitude*/, 0/*Offset*/, 0/*Frequency*/, (testPoints[tp].pow +M_PI)/*Phase*/, UTL_VOID);
                    DSP.Select(awgWaveform, srcPins);
                    DSP.SetRange(awgWaveform, srcRanges[vrng]);

                    PRISMDcvUtil::checkAllBusy(srciPins);
                    // Allow signal to settle before starting DIG.

                    // Meas. from ADC.
                    // Setup.
                    StringS wvfmName = "DIGCapture";
                    DSP.DefineWaveform(wvfmName, digPins);
                    DSP.SetRange(wvfmName, vRanges[vrng]);
                    DSP.SetSampleRate(wvfmName, sampleRate);
                    DSP.SetPoints(wvfmName, nSamples);

                    // Measure.
                    DSP.Select(wvfmName, digPins);   // associate waveform with pins
                    DSP.Prepare();
                    DSP.Start(srcPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get());
                    DSP.Start(digPins);
                    DSP.Wait(digPins);
                    DSP.Stop(digPins);
                    //Src is stopped after datalog breakpoint
                    FloatM2D digData = UTL_VOID;

                    double vexpect = 0.0;
                    double loLim  = 0.0;
                    double hiLim  = 0.0;
                    double pctReadingLoLim = 0.0;
                    double pctReadingHiLim = 0.0;
                    double offsetLoLim = 0.0;
                    double offsetHiLim = 0.0;
                    stringstream limitName;
                    limitName << "awg_dc_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                    limitName << PRISMDcvUtil::connectNames[conn]
                              << "_" << PRISMDcvUtil::termNames[term] << "_" << PRISMDcvUtil::ddsRangeNames[vrng]
                              << "_pct" ;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctReadingLoLim, pctReadingHiLim, 0.0, 0.0, 0.0);

                    limitName.str("");
                    limitName << "awg_dc_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                    limitName << PRISMDcvUtil::connectNames[conn]
                              << "_" << PRISMDcvUtil::termNames[term] << "_" << PRISMDcvUtil::ddsRangeNames[vrng]
                              << "_abs_of_range" ;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

#if 0
                    cout << " vexpect = " << vexpect ;
                    cout << " pctReadingLoLim = " << pctReadingLoLim ;
                    cout << " pctReadingHiLim = " << pctReadingHiLim ;
                    cout << " offsetLoLim = " << offsetLoLim ;
                    cout << " offsetHiLim = " << offsetHiLim ;
                    cout << endl;
#endif
                    if (isSim() && (dcvMode == DCV::calibrate)) {
                        // Simulated array values come from the "handy dc cal
                        // spreadsheet." Subscripts are [termination][connection].
                        // Values are are for the 2.0V range; lower range values are
                        // obtained by simple division.
                        // For DDS SRC DC cal, SE+ and SE- are not used.
                        double y1SimVal[2][3] = {
                            //   SE+       SE-     diff
                            {  0.00000, -0.00000, -1.60000000 },  // HiZ
                            {  0.00000, -0.00000, -1.09219701 },
                        };  // term
                        double y2SimVal[2][3] = {
                            //   SE+       SE-     diff
                            { -0.00000,  0.00000,  1.600000000 },  // HiZ
                            { -0.00000,  0.00000,  1.092490671 },
                        };  // term
                        if (tp == 0)
                            vexpect = y1SimVal[term][conn];
                        else
                            vexpect = y2SimVal[term][conn];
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

                    double limitLo = 0.0;
                    double limitHi = 0.0;
                    {
                        // Convert (amplitude,phase) at DDS to a voltage at the op-amp
                        // output.  Scale the expected voltage according to the selected DIG
                        // termination, and multiply by -1 because polarity of the waveform is 180
                        // degrees opposite of what we learned in trigonometry.
                        if (term == PRISMDcvUtil::LoZ)
                            vexpect = testPoints[tp].asf * sin(testPoints[tp].pow) * -1.0 ;
                        else
                            vexpect = testPoints[tp].asf * sin(testPoints[tp].pow) * -2.0 ;
                        {
                            if (vexpect < 0.0) {
                                limitLo = (vexpect * pctReadingHiLim) - offsetLoLim;
                                limitHi = (vexpect * pctReadingLoLim) + offsetHiLim;
                            }
                            else {
                                limitLo = (vexpect * pctReadingLoLim) - offsetLoLim;
                                limitHi = (vexpect * pctReadingHiLim) + offsetHiLim;
                            }
                        }
                        hiLim = limitHi;
                        loLim = limitLo;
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
                    }

                    stringstream comment;
                    // Convert (amplitude,phase) at DDS to a voltage at the op-amp
                    // output.
                    double vforce = testPoints[tp].asf * sin(testPoints[tp].pow);
                    comment << "TP = " << vforce << "V, " << "Vrange = " ;
                    comment << PRISMDcvUtil::ddsRangeNames[vrng];
                    comment << ", " << PRISMDcvUtil::connectNames[conn];
                    comment << ", " << PRISMDcvUtil::termNames[term];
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

                    // Datalog before stopping DDS, to ensure SMC+ breakpoints work properly.
                    DSP.Stop(srcPins);
                }  // for tp

                if (dcvMode == DCV::calibrate) {
                    // Calculate Gain and Offset per the equations in the PPS
                    utl_IPinMLIter pinItr;
                    utl_IRFloatS1DIter y1Itr(y1Data, pinItr);
                    utl_IRFloatS1DIter y2Itr(y2Data, pinItr);
                    int inst(0);
                    int prevSlot = -1;
                    PHX_PRISM::PRISMBoardCalData *calData(0);
                    for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                        double const y1(*y1Itr);
                        double const y2(*y2Itr);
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

                        // Convert (amplitude,phase) at DDS to a voltage at the op-amp
                        // output.
                        double const vforce1 = calPoints[vrng][0].asf * sin(calPoints[vrng][0].pow);
                        double const vforce2 = calPoints[vrng][1].asf * sin(calPoints[vrng][1].pow);
                        double const slope = ((vforce2 - vforce1) / (y2 - y1));
                        gainData[inst] = (slope);

                        // RTO:  referred to output, RTI:  referred to input.  RTO is the
                        // observed offset, RTI is the value applied in hardware, I think.

                        offsetRTO[inst] = -(vforce1 - (gainData[inst] * y1));
                        if (term == PRISMDcvUtil::LoZ)
                            gainData[inst] = fabs(slope);
                        else
                            gainData[inst] = fabs(2.0 * slope);
                        ++inst;
                    }  // for pinItr

                    // Datalog the gain and offset.
                    stringstream comment, limitName;
                    double vexpect = 0.0;
                    double loLim  = 0.0;
                    double hiLim  = 0.0;
                    limitName << "awg_dc_cal_" << PRISMDcvUtil::connectNames[conn] << "_"
                              << PRISMDcvUtil::termNames[term] << "_gain_"
                              << PRISMDcvUtil::ddsRangeNames[vrng];
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                    comment << "gain Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                    comment << ", " << PRISMDcvUtil::connectNames[conn];
                    comment << ", " << PRISMDcvUtil::termNames[term];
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
                    limitName << "awg_dc_cal_" << PRISMDcvUtil::connectNames[conn] << "_"
                              << PRISMDcvUtil::termNames[term] << "_offset_"
                              << PRISMDcvUtil::ddsRangeNames[vrng];
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                    comment << "offset Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                    comment << ", " << PRISMDcvUtil::connectNames[conn];
                    comment << ", " << PRISMDcvUtil::termNames[term];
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

                    if (testPassed || forceCalSave) {
                        // If cal values are valid or forceCalSave is set, save cal data here

                        int prevSlot = -1;
                        PHX_PRISM::PRISMBoardCalData *calData(0);
                        utl_IPinMLIter pinItr;
                        utl_IRFloatS1DIter gainItr(gainData, pinItr);
                        utl_IRFloatS1DIter offsetItr(offsetRTO, pinItr);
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

                            // We cannot progrma a negative offset to DDS, so
                            // only Gain is stored and offset will be
                            // accounted for in Src Vos Cal
                            double coeffs1D[2] = {0.0 /*offsetRTO[inst]*/, gainData[inst]};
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
                                    calData->source.dc.asf.data.accessElement()[vrng][chan].setDArray(coeffs);
                                    calData->source.dc.asf.data.writeDataToHw(hwc);
                                    break;
                                default: break;
                            }
                            ++inst;

                        }  // for pinItr
                    }  // if testPassed
                }  // if (dcvMode == calibrate)
                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                PRISMDcvUtil::shortHfToLf(iPins);
                PRISMDcvUtil::closeCalRel(iPins);
                PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
                DSP.Disconnect(digPins, DSP_LOOPBACK, true);
                DSP.Disconnect(srcPins, DSP_LOOPBACK, true);
                PRISMDcvUtil::openCalRel(iPins);
                PRISMDcvUtil::openHfToLf(iPins);
            }  // for vrng
        }  // for term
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

    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void PRISM_AwgCal::TaskCleanup(const utl_IPinML& iPins)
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
LTXC::DCVAPI::DiagStatus PRISM_POWCheck::Execute(const utl_IPinML& iPins)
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
    Core::Resource awgPrism("AWGPRISM");
    srcPinsRsrc &= awgPrism;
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
    double asf1 =  0.8;   // amplitude at cal point 1
    double asf2 =  0.8;   // amplitude at cal point 2
    double pow1 =  M_PI;  // phase shift at cal point 1 (radians)
    double pow2 =  0.0;   // phase shift at cal point 2 (radians)
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(numDigPins, nSamples, 0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);

    DiagSupportLib::GetCharParameter("enablen20dB", enablen20dB);
    DiagSupportLib::GetCharParameter("asf1", asf1);
    DiagSupportLib::GetCharParameter("asf2", asf2);
    DiagSupportLib::GetCharParameter("pow1", pow1);
    DiagSupportLib::GetCharParameter("pow2", pow2);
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
                calData.source.dc.asf.writeDefaultsToHw(hwc);
            }
        }
    }

    PRISMDcvUtil::connectType conn=PRISMDcvUtil::differential;
    {
        int term = PRISMDcvUtil::LoZ;
        {
            // The test points represent the source offset voltage.
            // Subscripts are voltage range (major) and test
            // point (minor).
            struct TestPoint {
              double asf;
              double pow;
            };
            // Check at zero and full-scale, 0 and PI radians corresponds to +FS and
            // -FS.
#if 1
            TestPoint chkPoints[3][4] = {
                { {0.8, 0.0}, {0.8, M_PI/2.0}, {0.8, 1.0*M_PI}, {0.8, 3.0*M_PI/2.0} },
                { {0.8, 0.0}, {0.8, M_PI/2.0}, {0.8, 1.0*M_PI}, {0.8, 3.0*M_PI/2.0} },
                { {0.8, 0.0}, {0.8, M_PI/2.0}, {0.8, 1.0*M_PI}, {0.8, 3.0*M_PI/2.0} },
            };
#else
            double const pi2 = 6.283185308;
            TestPoint chkPoints[1][9] = { {
                {1.0, (0.0/8.0)*pi2},
                {1.0, (1.0/8.0)*pi2}, 
                {1.0, (2.0/8.0)*pi2}, 
                {1.0, (3.0/8.0)*pi2}, 
                {1.0, (4.0/8.0)*pi2}, 
                {1.0, (5.0/8.0)*pi2}, 
                {1.0, (6.0/8.0)*pi2}, 
                {1.0, (7.0/8.0)*pi2}, 
                {1.0, (8.0/8.0)*pi2}, 
                }
            };
#endif
            unsigned const numChkPointsPerRange = sizeof(chkPoints[0]) / sizeof(chkPoints[0][0]);
            // Verify at zero, 50% and full-scale, 0 and PI radians corresponds to +FS
            // and -FS.
//             TestPoint vrfPoints[3][6] = {
//                 { {0.0, 0.0}, {0.5, 0.0}, {1.0, 0.0}, {0.0, M_PI}, {0.5, M_PI}, {1.0, M_PI} },
//                 { {0.0, 0.0}, {0.5, 0.0}, {1.0, 0.0}, {0.0, M_PI}, {0.5, M_PI}, {1.0, M_PI} },
//                 { {0.0, 0.0}, {0.5, 0.0}, {1.0, 0.0}, {0.0, M_PI}, {0.5, M_PI}, {1.0, M_PI} },
//             };
//             unsigned const numVrfPointsPerRange = sizeof(vrfPoints[0]) / sizeof(vrfPoints[0][0]);

            // These are the Source and Digitizer voltage ranges that we calibrate.
            double vRanges[] = {2.0, 1.0, 0.2};
            unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
            for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
                if ((!enablen20dB) && (vrng == 2))
                    continue;
                TestPoint *testPoints(0);
                unsigned numTestPoints(0);
                switch (dcvMode) {
                    case DCV::checker:
                        testPoints = &chkPoints[vrng][0];
                        numTestPoints = numChkPointsPerRange;
                        break;
                    default: break;
                }
                unsigned const numTestPointsPerRange = numTestPoints;

                // double vrange = vRanges[vrng];
                FloatS1D y1Data(numDigPins);
                FloatS1D y2Data(numDigPins);
                FloatS1D gainData(numDigPins);
                FloatS1D offsetRTO(numDigPins);   // referred to output
                for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {

                    PRISMDcvUtil::disconnectAll(iPins);
                    //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
                    // Disconnect digitizer VCM_DAC

                    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
                    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
                    PRISMDcvUtil::forceZero(iPins);
                    switch (conn) {
                      case PRISMDcvUtil::sePlus:
                          // This case doesn't apply for SRC DC cal.
                          break;
                      case PRISMDcvUtil::seMinus:
                          // This case doesn't apply for SRC DC cal.
                          break;
                      case PRISMDcvUtil::differential:
                          DSP.SetCommonModeOffset(digPins, 0.0);
                          DSP.SetCommonModeOffset(srcPins, 0.0);
                          // Note:  if you call DSP.Prepare for any AWG pins, the offset from
                          // the AWG waveform will override what was specified here.
                          DSP.SetStaticDCOutput(srcPins, 0.0);
                          hwc.usDelay().wait(reg.getTag(1000).get());
                        PRISMDcvUtil::shortHfToLf(iPins);
                        PRISMDcvUtil::closeCalRel(iPins);
                          DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                          DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                          PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                              PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                        PRISMDcvUtil::openCalRel(iPins);
                        PRISMDcvUtil::openHfToLf(iPins);
                        break;
                    default: break;
                }
                PRISMDcvUtil::shortHfToLf(iPins);
                PRISMDcvUtil::closeCalRel(iPins);
                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                hwc.usDelay().wait(); // Wait for all queued tag delays.
                // Open all Relays & Set all channels' Input Impedance to HiZ.
                // Close AWG, DIG, P, N Switches as appropriate for the selected
                // connection mode.
                // Call DSP.Connect and DSP.SetDUTImpedance to select the right cal
                // values in the FPGA.
                switch (term) {
                    case PRISMDcvUtil::HiZ:
                        DSP.SetDUTImpedance(digPins, DBL_MAX);
                        //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
                        break;
                    case PRISMDcvUtil::LoZ:
                        DSP.SetDUTImpedance(digPins, 50.0);  // differential, 2 * 50
                        //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
                          break;
                    default: break;
                    }
                PRISMDcvUtil::openCalRel(iPins);
                PRISMDcvUtil::openHfToLf(iPins);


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
                    // Set the DDS ASF (amplitude) and POW (phase) to the selected test point.
                    StringS const awgWaveform("SineWave");
                    DSP.DefineSineWaveform(awgWaveform, srcPins, testPoints[tp].asf /*Amplitude*/, 0/*Offset*/, 0/*Frequency*/, (testPoints[tp].pow +M_PI)/*Phase*/, UTL_VOID);
                    DSP.Select(awgWaveform, srcPins);

                    PRISMDcvUtil::checkAllBusy(srciPins);
                    // Allow signal to settle before starting DIG.

                    // Meas. from ADC.
                    // Setup.
                    StringS wvfmName = "DIGCapture";
                    DSP.DefineWaveform(wvfmName, digPins);
                    DSP.SetRange(wvfmName, vRanges[vrng]);
                    DSP.SetSampleRate(wvfmName, sampleRate);
                    DSP.SetPoints(wvfmName, nSamples);

                    // Measure.
                    DSP.Select(wvfmName, digPins);   // associate waveform with pins
                    DSP.Prepare();
                    DSP.Start(srcPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get());
                    DSP.Start(digPins);
                    DSP.Wait(digPins);
                    DSP.Stop(digPins);
                    //Src is stopped after datalog breakpoint
                    FloatM2D digData = UTL_VOID;

                    double vexpect = 0.0;
                    double loLim  = 0.0;
                    double hiLim  = 0.0;
                    double pctReadingLoLim = 0.0;
                    double pctReadingHiLim = 0.0;
                    double offsetLoLim = 0.0;
                    double offsetHiLim = 0.0;
                    stringstream limitName;
                    limitName << "awg_dc_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                    limitName << PRISMDcvUtil::connectNames[conn]
                              << "_" << PRISMDcvUtil::termNames[term] << "_" << PRISMDcvUtil::ddsRangeNames[vrng]
                              << "_pct" ;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctReadingLoLim, pctReadingHiLim, 0.0, 0.0, 0.0);

                    limitName.str("");
                    limitName << "awg_dc_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                    limitName << PRISMDcvUtil::connectNames[conn]
                              << "_" << PRISMDcvUtil::termNames[term] << "_" << PRISMDcvUtil::ddsRangeNames[vrng]
                              << "_abs_of_range" ;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

#if 0
                    cout << " vexpect = " << vexpect ;
                    cout << " pctReadingLoLim = " << pctReadingLoLim ;
                    cout << " pctReadingHiLim = " << pctReadingHiLim ;
                    cout << " offsetLoLim = " << offsetLoLim ;
                    cout << " offsetHiLim = " << offsetHiLim ;
                    cout << endl;
#endif

                    double limitLo = 0.0;
                    double limitHi = 0.0;
                    {
                        // Convert (amplitude,phase) at DDS to a voltage at the op-amp
                        // output.  Scale the expected voltage according to the selected DIG
                        // termination, and multiply by -1 because polarity of the waveform is 180
                        // degrees opposite of what we learned in trigonometry.
                        if (term == PRISMDcvUtil::LoZ)
                            vexpect = testPoints[tp].asf * sin(testPoints[tp].pow) * -1.0 ;
                        else
                            vexpect = testPoints[tp].asf * sin(testPoints[tp].pow) * -2.0 ;
                        {
                            if (vexpect < 0.0) {
                                limitLo = (vexpect * pctReadingHiLim) - offsetLoLim;
                                limitHi = (vexpect * pctReadingLoLim) + offsetHiLim;
                            }
                            else {
                                limitLo = (vexpect * pctReadingLoLim) - offsetLoLim;
                                limitHi = (vexpect * pctReadingHiLim) + offsetHiLim;
                            }
                        }
                        hiLim = limitHi;
                        loLim = limitLo;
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
                    }

                    stringstream comment;
                    // Convert (amplitude,phase) at DDS to a voltage at the op-amp
                    // output.
                    // double vforce = testPoints[tp].asf * sin(testPoints[tp].pow) * vRanges[vrng];
                    comment << "ASF = " << testPoints[tp].asf << ", POW = " << testPoints[tp].pow << " rad, Vrange = " ;
                    comment << PRISMDcvUtil::ddsRangeNames[vrng];
                    comment << ", " << PRISMDcvUtil::connectNames[conn];
                    comment << ", " << PRISMDcvUtil::termNames[term];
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

                    // Datalog before stopping DDS, to ensure SMC+ breakpoints work properly.
                    DSP.Stop(srcPins);
                }  // for tp

                PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                PRISMDcvUtil::shortHfToLf(iPins);
                PRISMDcvUtil::closeCalRel(iPins);
                PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
                DSP.Disconnect(digPins, DSP_LOOPBACK, true);
                DSP.Disconnect(srcPins, DSP_LOOPBACK, true);
                PRISMDcvUtil::openCalRel(iPins);
                PRISMDcvUtil::openHfToLf(iPins);
            }  // for vrng
        }  // for term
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

    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void PRISM_POWCheck::TaskCleanup(const utl_IPinML& iPins)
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

