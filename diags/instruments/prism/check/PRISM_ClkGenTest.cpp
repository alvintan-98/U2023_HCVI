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
// Module: PRISM_ClkGenTest.cpp
//
// Purpose:
// Digitizer DC calibration.  For algorithm, See PRISM DCV Design Doc
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/DCV/PRISM_DCV_Design.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_ClkGenTest.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "support_lib/prism/config/prismChannelIter.h"
#include "GNUplotSV.h"

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace std;

namespace {

    // Compute the pulse width from the digitizer sample data.
    // Args:
    //   data      - raw sample data, all samples s/b -0.5 or +0.5V
    //   nSamples  - # of samples (size of data array)
    //   freq      - digitizer sample frequency (clock rate)
    //   numTrans  - (return val) number of transitions seen in the sample data.
    //               For a single-shot pulse, exactly 2 transitions are
    //               expected.
    //   numLow    - (return val) number of low samples
    //   numHigh   - (return val) number of high samples
    // Return:
    //   calcualated pulse width, in seconds.
    double getPulseWidth(double data[], unsigned nSamples, double freq, int& numTransition, int& numLow, int& numHigh)
    {
        double pulseWidth = 0.0;
        int prevState     = -1;  // -1 == low, +1 == high
        if (data[0] > 0.0)
            prevState = 1;
        for (unsigned int n=1; n < nSamples; ++n) {
            if (prevState < 0) {
                if (data[n] > 0.0) {
                    // Previous state is low and the current sample value is > 0.0, so
                    // this is a rising edge.
                    ++numTransition;
                    ++numHigh;
                    prevState = 1;
                }
                else {
                    ++numLow;
                }
            }
            else {
                // Prev state is high, and current sample is high
                if (data[n] > 0.0) {
                    ++numHigh;
                }
                else {
                    // Previous state is high and the current sample value is < 0.0, so
                    // this is a falling edge.
                    ++numTransition;
                    ++numLow;
                    prevState = -1;
                }
            }
        }  // for n
        pulseWidth = double(numHigh) / freq;
        return pulseWidth;
    }

    bool isDxV(){
        StringS TestHeadType = SYS.GetTestHeadType();
        if(TestHeadType == "DxV")
            return true;
        else
            return false;
    }

}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_ClkGenTest::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));

    bool testPassed = true;
    int verbose = 0;
    bool enablePlot  = false;
    bool showGrid    = false;
    bool savePlotPng = false;
    const char * _fname = "PrismDigClkGen";
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("enablePlot",         enablePlot);
    DiagSupportLib::GetCharParameter("showGrid",           showGrid);
    DiagSupportLib::GetCharParameter("savePlotPng",        savePlotPng);
    DiagSupportLib::GetCharParameter("plotFileNamePrefix", _fname);
    // Workaround for temporary variable bug in GetCharParameter().
    std::string plotFileNamePrefix(_fname);

    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Highest slot number for cage 0 is 30.
    int const maxCage0Slot = 30;
    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        using namespace LTXC::PHX_PRISM;
        int const slot = sItr.getSlotId();
        if (slot < minPrismSlot)
            minPrismSlot = slot;
        if (slot > maxPrismSlot)
            maxPrismSlot = slot;
        if (minPrismSlot < maxCage0Slot)
            prismCage0Present = true;
        if (maxPrismSlot > maxCage0Slot)
            prismCage1Present = true;
    }

    double pulseWidth(0.0);
    if (isDxV())
        pulseWidth = 0.000764;
    else // DMDx
        pulseWidth = 0.000653;

    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);
    if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc0Slot = thc0.getFirstResourceItem().getSlotId();
        g_pmu->init(thc0Slot);
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        g_pmu->init(thc1Slot);
    }

    // int const conn = PRISMDcvUtil::differential;
    // int const term = PRISMDcvUtil::HiZ;
    {
        Core::Resource digPinsRsrc("DIGPRISM");
        digPinsRsrc &= allPinsRsrc;
        for (Core::SlotRsrcIter slotItr(digPinsRsrc); !slotItr.atEnd(); ++slotItr) {
            int testID = 0;
            int const slot = slotItr.getSlotId();
            for (PHX_PRISM::DigChannelGroupIter dItr(*slotItr); !dItr.atEnd(); ++dItr) {
                Core::Resource digPinsRsrc = (*dItr);
                // Test just the first selected channel on each PRISM board.
                // If "AP and AN" are both selected, test just once.
                int pgid = (utl_PinSRec::Lookup(digPinsRsrc.getFirstResourceItem())).GetPgid();
                PinML digPins = UTL_GetPinMLFromPgid(pgid);
                utl_IPinML digiPins = UTL_GetInternalPinML(digPins);

                // The test points represent the THCTL force voltage; the proper DIG VCM
                // voltage can be calculated from that.  Test points were chosen to
                // implicitly select each available decimation ratio.
                struct tp {
                    double freq;
                    int    dec;  // decimation ratio
                };
                tp const testPoints[] = {
                    {   1.0E+6, 256 },
                    {   2.0E+6, 128 },
                    {   5.0E+6,  64 },
                    {  10.0E+6,  32 },
                    {  20.0E+6,  16 },
                    {  30.0E+6,   8 },
                    {  75.0E+6,   4 },
                    { 150.0E+6,   2 },
                    { 300.0E+6,   1 },
                    { 400.0E+6,   1 },
                };
                unsigned const numTestPointsPerRange = sizeof(testPoints) / sizeof(testPoints[0]);

                // int vrng = 0;  // 2.0V range
                {
                    // Open all Relays & Set all channels' Input Impedance to HiZ. Set THCtl
                    // Vforce to 0V.
                    PRISMDcvUtil::disconnectAll(digiPins);
                    hwc.usDelay().wait(); // Wait for all queued tag delays.
                    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                    if (slot < maxCage0Slot) {
                        g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc0Slot, 1);
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (slot > maxCage0Slot) {
                        g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc1Slot, 1);
                        g_pmu->gate_on(thc1Slot, 1);
                    }

                    // Do not connect DIG VCM; the THCTL will drive DIG + and -
                    // inputs.
                    DSP.SetCommonModeOffset(digPins, 0.0);

                    // Close each test channel Cal_Hi_Bus, Cal_Lo_Bus Relays
                    unsigned state = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                        (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL, state);
                    }

                    Core::HWContext::ResourcePusher push(hwc, digPinsRsrc);

                    // Close MB_DIG_Loop_P, MB_DIG_P & MB_DIG_Loop_N, MB_DIG_N Switches
                    PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                            PRISMDcvUtil::differential, PRISMDcvUtil::digLoop);

                    // Close the per-board cal bus relays (BHF_KHF, KHF_PHF, BLF_KLF,
                    // KLF_PLF, etc.) in straight through path (not swapped) to
                    // connect the THCtl
                    PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, PRISMDcvUtil::CAL_BUS_CONNECT);
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, state);
                    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmDisconnect);
                    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::HiZ);
                    PRISMDcvUtil::checkAllBusy(digiPins);

                    if (slot < maxCage0Slot)
                        g_pmu->gate_off(thc0Slot, 1 /*thc  chan*/);
                    if (slot > maxCage0Slot)
                        g_pmu->gate_off(thc1Slot, 1 /*thc  chan*/);
                    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                    double vrange = 2.0;

                    for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {
                        // nSamples varies based on sample clock rate.
                        // Given pulse width = 1 msec, we want at least 100 samples of the
                        // pulse (so we can attempt rudimentary glitch detection, etc.),
                        // so sample count = (pulse width * sample rate).  For example, if
                        // sample rate = 1MHz (the minimum tested here), then sample count
                        // during the pulse = 1000, and the goal is achieved.
                        // Additional samples are required to account for the pre-pulse
                        // and post-pulse delays in the data sequence (2 msec and 2
                        // msec, respectively).

                        int nSamples = (testPoints[tp].freq * .001);
                        nSamples += (testPoints[tp].freq * .002);  // 2msec pre-pulse delay
                        nSamples += (testPoints[tp].freq * .002);  // 2 msec post-pulse delay

                        // Define the waveform.
                        StringS wvfmName = "DIGCapture";
                        DSP.DefineWaveform(wvfmName, digPins);
                        DSP.SetRange(wvfmName, vrange);
                        DSP.SetSampleRate(wvfmName, testPoints[tp].freq);
                        DSP.SetPoints(wvfmName, nSamples);
                        DSP.Select(wvfmName, digPins);   // associate waveform with pins
                        DSP.Prepare();  // Prepare may not be needed for 2nd and subsequent captures.
                        double vMin = -0.5;
                        double vMax =  0.5;

                        // Force to known level before triggering DIG capture.
                        if (slot < maxCage0Slot) {
                            g_pmu->force(thc0Slot, 1, vMin, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (slot > maxCage0Slot) {
                            g_pmu->force(thc1Slot, 1, vMin, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            g_pmu->gate_on(thc1Slot, 1);
                        }

                        // Define (record) the sequence of events that will generate the
                        // pulse.
                        SEQ.BeginRecording("ClkGenSeq");
                        SEQ.Wait(0.010);   // 10 msec

                        // Measure.
                        DSP.Start(digPins);
                        // Capture time will increase as decimation ratio increases.  Must
                        // scale up the delay times accordingly.
                        SEQ.Wait(0.002);  // 2 msec prior to pulse
                        if (slot < maxCage0Slot) {
                            g_pmu->force(thc0Slot, 1, vMax, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present && (slot > maxCage0Slot)) {
                            g_pmu->force(thc1Slot, 1, vMax, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        SEQ.Wait(pulseWidth);  // 1 msec pulse width
                        if (slot < maxCage0Slot) {
                            g_pmu->force(thc0Slot, 1, vMin, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present && (slot > maxCage0Slot)) {
                            g_pmu->force(thc1Slot, 1, vMin, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        SEQ.Wait(0.002);  // 2 msec post-pulse delay
                        SEQ.EndRecording();

                        SEQ.Start("ClkGenSeq");
                        BoolS timedOut = SEQ.Wait();
                        if (timedOut)
                            DCV::GenericDlog::DLogFailMessage(TR_NO_INT,0,0,"SEQ Timed Out","");

                        SEQ.Stop();
                        SEQ.DeleteAll();
                        DSP.Wait(digPins);
                        DSP.Stop(digPins);

                        FloatM2D digData = UTL_VOID;
                        double pwexpect = 0.0;  // expected pulse width, in seconds.
                        double loLim  = 0.0;   // minimum allowed pulse width, in seconds.
                        double hiLim  = 0.0;   // maximum allowed pulse width, in seconds.
                        DiagSupportLib::GetTaskLimits("pulse_width", pwexpect, loLim, hiLim, 0.0, 0.0, 0.0);

                        unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
                        FloatS2D simData(numDigPins, nSamples, 0.0);

                        // Construct pulse data for use in sim mode.  % complete is based
                        // on 2 msec delay pre-pulse, 1 msec pulse, 0.5 msec delay
                        // post-pulse.
                        for (int n=0; n < nSamples; ++n) {
                            double percentComplete = (n*1.0 / nSamples);
                            if (percentComplete < 0.571)
                                simData[0][n] = -0.5;
                            else if (percentComplete < 0.857)
                                simData[0][n] =  0.5;
                            else
                                simData[0][n] = -0.5;
                        }
                        for (unsigned int pin=1; pin < numDigPins; ++pin) {
                            simData[pin] = simData[0];
                        }

                        DSP.ReadWaveform(wvfmName, digPins, digData, simData);
                        if (enablePlot) {
                            ostringstream filename, title;
                            // Create file in current directory.
                            filename << plotFileNamePrefix << "_" << testPoints[tp].freq << ".png";
                            title << "Sample Rate = " << testPoints[tp].freq;
                            GNUPlotSV   plotSV(StringS(filename.str().c_str()), StringS(title.str().c_str()));
                            if( savePlotPng ) {
                                // gnuplot will use an x11 terminal to render
                                // graphics - X11 is profiled to be ~15%
                                // faster that wxt for large arrays ( > 1M )
                                plotSV.SetTerminal(true);
                            }
                            else {
                                // Default Terminal Mode will be wxt - wxt is
                                // a better terminal with more control
                                // functions in persist mode
                                plotSV.SetPersist(true);
                            }

                            plotSV.SetXLabel("Time");
                            plotSV.SetYLabel("Volts");
                            plotSV.SetGrid(showGrid);
                            // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                            int ySize = 1;
                            //plotSV.SetLinesPointsStyle(1);
                            StringS1D XYheader(ySize, "Header");

                            ostringstream buff;
                            buff << "Slot " << slotItr.getSlotId() ;
                            plotSV.PlotYSeries(IntS(0)  /*SeriesIndex*/,
                                /*FloatS1D*/ digData[SITE_1][0],
                                (1.0 / testPoints[tp].freq),  //X_Increment
                                StringS(buff.str().c_str()));

                            if( savePlotPng )
                                plotSV.DoPlot((filename.str().c_str()));
                            else
                                plotSV.DoPlot();
                            plotSV.Close();
                        }

                        // Analyze the samples to determine pulse width.
                        FloatS1D pwidth(numDigPins);
                        IntS1D numTransition(numDigPins);
                        IntS1D numLow(numDigPins);
                        IntS1D numHigh(numDigPins);
                        for (unsigned int i=0; i < numDigPins; ++i) {
                            double *startData=0, *endData=0;
                            digData[SITE_1][i].GetPointers(startData, endData);
                            int nTrans=0, nlow=0, nhi=0;
                            pwidth[i] = getPulseWidth(startData, nSamples,
                                                      testPoints[tp].freq, nTrans, nlow, nhi);
                            numTransition[i] = nTrans;
                            numLow[i] = nlow;
                            numHigh[i] = nhi;
                        }

                        stringstream comment;
                        comment << "pulse width @ clk rate = " << testPoints[tp].freq ;
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ ++testID,
                                                         /* utl_IPinML*/ digiPins,
                                                         /* FloatS1D  */ pwidth,
                                                         /* expected  */ pwexpect,
                                                         /* loLim     */ loLim,
                                                         /* hiLim     */ hiLim,
                                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                         /* units     */ DCV::DLOG_UNIT_SEC,
                                                         /* comment   */ comment.str().c_str());

                        // Num transitions == 2 for a single-shot pulse (one rise, one
                        // fall).  Anything else implies there is a glitch,
                        // over/undershoot, etc. This will be displayed in
                        // Verbose Mode only since the current algorithm will
                        // detect false transitions at the higher frequencies
                        if (verbose)
                        {
                            comment.str("");
                            comment << "edge count  @ clk rate = " << testPoints[tp].freq ;
                            testPassed &= PRISMDcvUtil::DLog(
                                    /* testID    */ 999999,
                                    /* utl_IPinML*/ digiPins,
                                    /* IntS1D    */ numTransition,
                                    /* expected  */ 2,
                                    /* loLim     */ 2,
                                    /* hiLim     */ 2,
                                    /* scaling   */ DCV::DLOG_SCALE_NONE,
                                    /* units     */ DCV::DLOG_UNIT_INT,
                                    /* comment   */ comment.str().c_str());
                        }

                        comment.str("");
                        comment << "low samples count @ clk rate = " << testPoints[tp].freq ;
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ ++testID,
                                                         /* utl_IPinML*/ digiPins,
                                                         /* IntS1D    */ numLow,
                                                         /* expected  */ nSamples*0.71428571, // ~70% of samples will be low samples due to the additional start and stop (post pulse) delays
                                                         /* loLim     */ 0,
                                                         /* hiLim     */ nSamples,
                                                         /* scaling   */ DCV::DLOG_SCALE_NONE,
                                                         /* units     */ DCV::DLOG_UNIT_INT,
                                                         /* comment   */ comment.str().c_str());

                        comment.str("");
                        comment << "high samples count @ clk rate = " << testPoints[tp].freq ;
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ ++testID,
                                                         /* utl_IPinML*/ digiPins,
                                                         /* IntS1D    */ numHigh,
                                                         /* expected  */ nSamples*0.28571429, // ~30% of samples will be high samples due to the additional start and stop (post pulse) delays

                                                         /* loLim     */ 0,
                                                         /* hiLim     */ nSamples,
                                                         /* scaling   */ DCV::DLOG_SCALE_NONE,
                                                         /* units     */ DCV::DLOG_UNIT_INT,
                                                         /* comment   */ comment.str().c_str());

                    }  // for tp
                    // Set THCtl voltage to 0V & VCM_DAC (Digitizer) to 0V (no hot switching)
                    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
                    if (slot < maxCage0Slot) {
                        g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (slot > maxCage0Slot) {
                        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->gate_on(thc1Slot, 1);
                    }
                }

                // Since there is one DDS sample clock per PRISM board, test just
                // one channel per board.
                break;
            }  // for dItr
        }  // slotItr
    }

    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero). Set THCtl
    // Vforce to 0V.
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::checkAllBusy(iPins);

    if (prismCage0Present) {
        g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->open_relay_cal_bus(thc0Slot, 1);
        g_pmu->gate_on(thc0Slot, 1);
    }
    if (prismCage1Present) {
        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->open_relay_cal_bus(thc1Slot, 1);
        g_pmu->gate_on(thc1Slot, 1);
    }
    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_ClkGenTest::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);

}

// ---------------------------------------------------------------------------
