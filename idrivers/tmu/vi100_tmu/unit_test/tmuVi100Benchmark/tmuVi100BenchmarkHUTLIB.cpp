/*************************************************************************\
* (c) Copyright 2024-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "../tmuVi100UT.h" // code shared by EUT and HUT
#include "config/phx_vi100/VI100Globals.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "sys/utsname.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UnisonDriver.h"
#include "unit_test/UnitTestDebug.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include <ctime>
#include <functional>

using namespace std;
using namespace LTXC::UT_DEBUG;
using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace VI100_TMU_UT;
using namespace LTXC::VI100_SUP_LIB;

typedef std::function<void(const PinML&)> TTRSetup;
typedef std::function<void(const PinML&)> TTRTestTarget;

namespace
{
    constexpr unsigned ACTIVE_SETTLE_MAX_TIMEOUT_US(500000); // 500ms
    constexpr int vi100NumBoards(1);
    int vi100NumSites(0);
    bool doNotRunHUT(false);
    int measureSamples(100);
    int pulseCount(1000);

    void PrintTestHeaderInformation()
    {
        time_t timev;
        time(&timev);
        char time_buf[128];
        struct tm t;
        struct tm *tmp = &t;
        std::cout << "Build: " <<  ev_GetTargetName()  << "  " << asctime_r(localtime_r(&timev, tmp), time_buf); // asctime_r terminates with \n.

        std::cout << "Tester: " << SYS.GetTesterName() << "; " << vi100NumBoards << " Boards; " << vi100NumSites << " Sites" << std::endl;
    }

    void PrintMeasureResult(const char *title, const Sites& activeSites, const int& numPins, vector<double>::iterator itTime, bool enablePTE)
    {
        // Print header of table.
        dprintf(title);
        dprintf("\n");
        dprintf("%11s,", "pins\\sites");
        bool doPTE(false);
        int cnt(0);
        const Sites savedSites(ActiveSites);
        for (SiteIter siteItr = savedSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            dprintf("%20d,", siteNo);
            ++cnt;
            if (cnt > 1)
                doPTE = true;  // if more than 1 site active then do PTE
        }
        dprintf("\n");

        // Print table content.
        std::vector<double> finalValues;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("%11d,", pinNo + 1);
            for (SiteIter it = savedSites.Begin(); !it.End(); ++it)
            {
                if (pinNo == (numPins - 1))
                {
                    finalValues.push_back(*itTime);
                }
                dprintf("%20g,", *itTime);
                ++itTime;
            }
            dprintf("\n");
        }

        // Calculate and print PTE
        if (enablePTE) {
            if (doPTE) {
                dprintf("%11s,", "PTE");
                double site1Time(0.0);
                int siteCnt(0);
                vector<double>::iterator itVal = finalValues.begin();
                for (SiteIter it = savedSites.Begin(); !it.End(); ++it)
                {
                    if (siteCnt == 0)
                    {
                        site1Time = *itVal;
                        dprintf("%20s,", "");
                    }
                    else {
                        double curSiteTime(*itVal);
                        double pte = 100-(100 * (curSiteTime - site1Time) / siteCnt / site1Time);
                        // std::cout << "site1:" << site1Time << " site" << siteCnt+1 << ":" << curSiteTime << std::endl;
                        dprintf("%20g,", pte);
                    }
                    ++itVal;
                    ++siteCnt;
                }
                dprintf("\n");
            }
            else {
                dprintf("\n");  // Let single site data that doesn't do PTE have an line just like PTE is done.
            }
        }
        dprintf("\n\n");
    };

    void StartTest(const char* title, const TTRTestTarget target, const TTRSetup preSetup = NULL, const TTRSetup postSetup = NULL)
    {
        dprintf("\n");
        subTestHeader(title, 1);

        Sites savedSites = ActiveSites;
        PinML testPins = "AllPins";
        int numPins = testPins.GetNumPins();

        vector<double> avgTime, minTime, maxTime, postDelayTime;
        PinML pins;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            //std::cout << pinNo;
            Sites sites;
            pins += testPins[pinNo];

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                //std::cout << "\n" << it.GetValue() << "\n";
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0, min_time = 999999, max_time = 0, posted_delay = 0;
                int maxLoops = 8;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    // std::cout << loopNo << "\t";
	                // Preperation of the test
                    if (NULL != preSetup)
                    {
                        preSetup(pins);
                    }

		            FloatM1D pinResult;
                    double timeOfEach = 0;
                    TIME.WaitForAllDelays();
                    TIME.StartTimer(); // Start of timer, only after setup is completed and stable.
                    target(pins); // Focused API whose benchmark measurement is done.
                    timeOfEach = TIME.StopTimer(); // Stop of timer, immediately after API is returned.

                    TIME.StartTimer(); // Start posted delay timer, only after API returned.
                    TIME.WaitForAllDelays(); // Wait for posted delay time to expire.
                    posted_delay += TIME.StopTimer(); // Stop of timer, immediately after API is returned.

                    min_time = timeOfEach < min_time ? timeOfEach : min_time;
                    max_time = timeOfEach > max_time ? timeOfEach : max_time;
                    time += timeOfEach;

                    if (NULL != postSetup)
                    {
                        postSetup(pins);
                    }
                }

                avgTime.push_back(time / maxLoops * 1e3);
                minTime.push_back(min_time * 1e3);
                maxTime.push_back(max_time * 1e3);
                postDelayTime.push_back(posted_delay / maxLoops * 1e3);
            }
        }

        PrintMeasureResult("Average time (ms) vs number of pins and number of sites.", savedSites, numPins, avgTime.begin(), true);
        PrintMeasureResult("Minimum time (ms) vs number of pins and number of sites.", savedSites, numPins, minTime.begin(), true);
        PrintMeasureResult("Maximum time (ms) vs number of pins and number of sites.", savedSites, numPins, maxTime.begin(), true);

        PrintMeasureResult("Posted delay time (ms) vs number of pins and number of sites.", savedSites, numPins, postDelayTime.begin(), false);

        RunTime.SetActiveSites(savedSites);
    };

    //----------------------------------------------------------------------------
    void GateOff(const UTL::PinML& pinML, VI_GATE_STATE gateState, unsigned delay_us = ACTIVE_SETTLE_MAX_TIMEOUT_US)
    {
        IMPORT_UT_CONTEXT(); // to use CHECK

        FloatS prior_timeout = VI.GetTimeout();
        FloatS gate_timeout(delay_us * 1e-6);
        VI.SetTimeout(gate_timeout);
        VI.Gate(pinML, gateState);
        BoolM1D actWaitVal(VI.Wait(pinML));
        VERBOSE_CHECK(checkEqual(pinML, false, actWaitVal)); // no timeout should occur
        if ( actWaitVal.AnyEqual(true) && (delay_us < ACTIVE_SETTLE_MAX_TIMEOUT_US) ) {
            std::cout << "GateOff delay_us(" << delay_us << ") < ACTIVE_SETTLE_MAX_TIMEOUT_US("
                                             << ACTIVE_SETTLE_MAX_TIMEOUT_US << ") may be reason for VI.Wait() reporting timeout was detected." << std::endl;
        }
        VI.SetTimeout(prior_timeout);
    }
}

// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
    PrintTestName();

    doNotRunHUT = false;  // initialze back to false for opvar changes.

    const char* pnumSites(getenv("vi100NumSites"));

    if (pnumSites)
        vi100NumSites = atoi(pnumSites);
    else
        vi100NumSites = intVar("AdapterBoardCheck_NumSites");

    measureSamples = intVar("Measure_Samples");
    pulseCount = intVar("Measure_PulseCount");

    // For the Adapterboard test the header information needs to come after boards, sites, and gang are set as global variables.
    PrintTestHeaderInformation();

    const int MAX_BRDS_TO_USE(1);
    int numVi10016Brds(0);
    int numVi10032Brds(0);
    int cnt(0);
    Core::Resource allRsrcs("AllSystemResources");
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        if (cnt < MAX_BRDS_TO_USE) {
            Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
            Core::InstrumentId const &id(iInfo.getId());
            const std::string &partNum(id.partNum());
            const std::string &varNum(id.variationId());
            // const std::string &revNum(id.revisionId());
            // std::cout<<"  Slot: " << rItr.getSlotId() << " partNum: " << partNum << " varNum: " << varNum << std::endl;
            if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) == 0) {
                ++numVi10016Brds;
                ++cnt;
            }
            else if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) == 0) {
                ++numVi10032Brds;
                ++cnt;
            }
        }
    }

    if (cnt == 0) {
        std::cout << "Skipping HUT run, no VI100 boards found." << std::endl;
        doNotRunHUT = true;
        return;
    }

    int maxSitesToTest(0);
    if (numVi10016Brds) {
        if (vi100NumBoards < MAX_BRDS_TO_USE) {
            maxSitesToTest = 2;
        }
        else if(numVi10016Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_16 brds
            maxSitesToTest = 4;
        }
        else if (numVi10032Brds) {
            maxSitesToTest = 4;
        }
        else {
            maxSitesToTest = 2;
        }
    }
    else { // single vi100_32
        maxSitesToTest = 4;
    }

    std::cout << " maxSitesToTest: " << maxSitesToTest << std::endl;
    if (vi100NumBoards > MAX_BRDS_TO_USE) {
        std::cout << "Skipping HUT run, Too many boards requested. Requested boards: " << vi100NumBoards << " boards to be tested: " << MAX_BRDS_TO_USE << std::endl;
        doNotRunHUT = true;
        return;
    }

    if (vi100NumSites > maxSitesToTest) {
        std::cout << "Skipping HUT run, Too many sites requested than resources available. Requested sites: " << vi100NumSites << " supported sites: " << maxSitesToTest << std::endl;
        doNotRunHUT = true;
        return;
    }

    std::string defaultLB("brd1_1site");  // safe adapterboard to load in case a selected adapterboard has insufficient resources.

    std::stringstream needAdapterboard;
    needAdapterboard << "brd" << vi100NumBoards <<"_" << vi100NumSites << "site";
    // std::cout << "needAdapterboard: " << needAdapterboard.str() << std::endl;

    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard.str().c_str());
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        doNotRunHUT = false;
        VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
        SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        return;
    }

    bool validAdapterboard = SetActiveAdapterboard(needAdapterboard.str().c_str());
    if (!validAdapterboard) {
        doNotRunHUT = false;
        VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
        SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        return;
    }

    // Note: static ganging is being used and the PinType used by the adapterboard will determine ganging.
    // FIXME need to figure out how to support dynamic ganging testing. Focus on SetConfig and SetConfigIndependent APIs.

    UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
    // LTXC::VI100_SUP_LIB::enableCalBypass();

    // override LB_PRESENT because HUT doesn't test with a loadboard
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);
}

//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    // Check the actual against the minimum FPGA revisions
    // FIXME review this change after BETA
    class FpgaRev
    {
    private:
        std::string Name;
        int Major, Minor, Rev;

    public:
        FpgaRev(const std::string Name, int Major, int Minor, int Rev)
            :Name(Name),  Major(Major), Minor(Minor), Rev(Rev)
            {}

        bool operator >=(const FpgaRev &rhs) const
            {
                return (isSimMode ? true : ((Major >= rhs.Major) && (Minor >= rhs.Minor) && (Rev >= rhs.Rev)));
            }

        void Display() const
            {
                std::cout << "  " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
            }

        void Display(int slot) const
        {
            std::cout << "       Slot " << std::setw(2) << std::setfill(' ') << slot << ", ";
            BoolS slotValid(false);
            StringS1D Info = SYS.GetHardwareType(slot, slotValid);
            //CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                //CHECK_EQUAL(1, Info.GetSize());
                RStringS1DIter instr = Info.Begin();
                std::cout << "HWType " << *instr << ", ";
            }
            std::cout << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    std::cout << "Minimum FPGA Revisions" << std::endl;
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    std::cout << std::endl;

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    std::cout << "Actual FPGA Revisions" << std::endl;
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    Core::SitelessHwResource sitelessPinRsrc(vi100Rsrcs); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot) {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
        int instr_at_slot = brdInfo.PartNumber;
        CHECK_EQUAL(true, slotValid);

        // Display the board information similar to the way it appears in the cmiService log
        Core::InstrumentInfo const &iInfo(i_slot.getInstrInfo());
        std::cout << "  " << iInfo << ", PN# " << brdInfo.Prefix << "-" << brdInfo.PartNumber << ", SN# " << brdInfo.SerialNumber << ", VRev " << brdInfo.Variation << "." << brdInfo.Revision << std::endl;

        {
            using namespace SEG0::CPIN;
            Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName(SegmentInfo::CPIN_SEG_NAME));
            SegmentInfo::CacheCpinSegRegisterBus(slot, cpinRegBus);
            reg.setRegisterBus(cpinRegBus);
            const uint32_t cpinFpgaRev(reg.read(FPGA_REV));

            // Display and check the CPIn FPGA Rev info
            FpgaRev CPIn_FpgaRev("CPIn FPGA Revision",
                                 ((cpinFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            CPIn_FpgaRev.Display(slot);
            CHECK(CPIn_FpgaRev >= CPIn_FpgaRevMin);
        }

        {
            using namespace SEG1::VIC;
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG1_NAME));
            SegmentInfo::CacheVicSeg1RegisterBus(slot, vicRegBus);
            reg.setRegisterBus(vicRegBus);
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName("SEG1-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG1);
        }

        {
            // for VI100_32 Segment2
            using namespace SEG1::VIC; // register FPGA_REV has the same name and address in segment1 and segment2
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG2_NAME));
            reg.setRegisterBus(vicRegBus);
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName("SEG2-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2);
        }
    }
}

TEST(Measure)
{
    PrintTestName();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    const double       bandwidth = 20e3;
    const double       forceRange = 2.5;
    const double       wfStartLevel = -2.5;
    const double       wfPeakLevel = 2.5;
    const unsigned int wfSamples = 30;
    const double       wfSampleRate = 30000.0;
    const unsigned int wfLoopCount = 0;

    PinML allPins("AllPins");
    VI.ForceV(allPins, wfStartLevel, forceRange);
    VI.SetMeasureVRange(allPins, forceRange);

    VI.DefineTriangleWaveform("MyTriWave", allPins, wfStartLevel, wfPeakLevel, wfSamples, VI_FORCE_V);
    VI.SetWaveformRange("MyTriWave", forceRange);
    VI.SetWaveformSampleRate("MyTriWave", wfSampleRate);
    VI.SetWaveformLoopCount("MyTriWave", wfLoopCount);

    VI.SetBandwidth(allPins, bandwidth);
    VI.LoadWaveform( "MyTriWave");
    VI.SelectWaveform("MyTriWave", allPins);
    VI.PrepareWaveform();

    TMU.SetMeasureMode(allPins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol(allPins, 1.5, -1.5);
    TMU.SetTrigger(allPins, allPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);

    VI.SetTimeout(0.5);
    VI.Gate(allPins, VI_GATE_ON);
    VI.Wait(allPins);

    FloatM1D results;
    UnsignedM1D unsignedResults;
    TMUStatusM1D status;
    TMUCMPStateM1D cmpState;

    auto PostSetup = [](const PinML& pins)
    {
        VI.StopWaveform(pins);
        TIME.Wait(0.015);
    };

    StartTest("TC1:MeasurePeriod",
            [&results](const PinML& pins)
            {
                TMU.MeasurePeriod(pins, 9e6, TMU_RISING_EDGE, measureSamples, results, 0.0);
            },
            [&results](const PinML& pins)
            {
                results = FloatM1D(pins.GetNumPins());
                VI.StartWaveform(pins);
                TIME.Wait(0.015);
            },
            PostSetup);
    StartTest("TC2:MeasureFrequency",
            [&results](const PinML& pins)
            {
                TMU.MeasureFrequency(pins, 20e6, TMU_RISING_EDGE, measureSamples, results, 0.0);
            },
            [&results](const PinML& pins)
            {
                results = FloatM1D(pins.GetNumPins());
                VI.StartWaveform(pins);
                TIME.Wait(0.015);
            },
            PostSetup);
    StartTest("TC3:MeasureFrequencyByCount",
            [&results](const PinML& pins)
            {
                TMU.MeasureFrequencyByCount(pins, pulseCount, 10e6, results, 9.9e6);
            },
            [&results](const PinML& pins)
            {
                results = FloatM1D(pins.GetNumPins());
                VI.StartWaveform(pins);
                TIME.Wait(0.015);
            },
            PostSetup);
    StartTest("TC4:ReadStatus",
            [&status](const PinML& pins)
            {
                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            },
            [&status](const PinML& pins)
            {
                status = TMUStatusM1D(pins.GetNumPins());
            });
    StartTest("TC5:ReadCompareState",
            [&cmpState](const PinML& pins)
            {
                TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_HIGH);
            },
            [&cmpState](const PinML& pins)
            {
                cmpState = TMUCMPStateM1D(pins.GetNumPins());
            });
    StartTest("TC6:ReadPulseCount",
            [&unsignedResults](const PinML& pins)
            {
                TMU.ReadPulseCount(pins, unsignedResults, 200);
            },
            [&unsignedResults](const PinML& pins)
            {
                unsignedResults = UnsignedM1D(pins.GetNumPins());
            });
    StartTest("TC7:ReadResolution",
            [&results](const PinML& pins)
            {
                TMU.ReadResolution(pins, results, 1);
            },
            [&results](const PinML& pins)
            {
                results = FloatM1D(pins.GetNumPins());
            });
    
    // restore to default
    VI.ForceV(allPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(allPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetRailsV(allPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(allPins);
    GateOff(allPins, VI_GATE_OFF_LOZ);
    TMU.SetMeasureMode(allPins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(allPins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    VI.DeleteAllWaveforms();
    VI.SetBandwidth(allPins, VI100_DEF_BANDWIDTH);
    VI.SetTimeout(VI100_TIMEOUT_DFLT);
}

//------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    // LTXC::VI100_SUP_LIB::disableCalBypass();

    // reset LB_PRESENT
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    VI100_CommonUtil::LbPresentReset(vi100Rsrcs);
}
