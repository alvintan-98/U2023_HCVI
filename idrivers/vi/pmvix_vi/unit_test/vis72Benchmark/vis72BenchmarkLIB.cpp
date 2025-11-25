/*************************************************************************\
* (c) Copyright 2019-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <ctime>
#include "sys/utsname.h"
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include </vobs/sys/include/unit_test/UnitTestDebug.h>
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "vi/support/pmvi/idriver/vis72_vi_support.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace std;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC;
using namespace LTXC::PHX_VIS72;

typedef void (*TTRSetup)(PinML pins);
typedef void (*TTRTestTarget)(PinML pins);

namespace
{    
    void PrintMeasureResult(const char *title, const Sites& activeSites, const int& numPins, vector<double>::iterator itTime)
    {
        // Print header of table.
        dprintf(title);
        dprintf("\n");
        dprintf("%20s,", "pins\\sites");    
        for (SiteIter siteItr = activeSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            dprintf("%20d,", siteNo);
        }
        dprintf("\n");
        
        // Print table content.
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("%20d,", pinNo + 1);
            for (SiteIter it = activeSites.Begin(); !it.End(); ++it)
            {            
                dprintf("%20g,", *itTime);
                ++itTime;
            }
            dprintf("\n");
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
                    //std::cout << loopNo << "\t";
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

        PrintMeasureResult("Average time (ms) vs number of pins and number of sites.", savedSites, numPins, avgTime.begin());
        PrintMeasureResult("Minimum time (ms) vs number of pins and number of sites.", savedSites, numPins, minTime.begin());
        PrintMeasureResult("Maximum time (ms) vs number of pins and number of sites.", savedSites, numPins, maxTime.begin());
        PrintMeasureResult("Posted delay time (ms) vs number of pins and number of sites.", savedSites, numPins, postDelayTime.begin());

        RunTime.SetActiveSites(savedSites);
    };
}

// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
    PrintTestName();
    
    UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());
}

//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
    
    class FpgaRev
    {
    private:
        std::string Name;
        int Major, Minor, Rev;

    public:
        FpgaRev(const std::string Name, int Major, int Minor, int Rev)
        :Name(Name),  Major(Major), Minor(Minor), Rev(Rev)
        {}

        void Display() const
        {
            std::cout << "  " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    PinML pins("AllPins");
    utl_IPinML ipins = UTL_GetInternalPinML(pins);    
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    Core::Instrument &instr(rsrc.getInstrument());

    for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        BoolS SlotValid(false);
        // Test SYS.GetHardwareType
        StringS1D hwtype = SYS.GetHardwareType(slot, SlotValid);
        std::cout << "HardwareType: " << hwtype << std::endl;

        // Test SYS.TesterBoardInfo
        std::string _hwtype1(hwtype[0]);
        if ((_hwtype1.compare("PMVIxCBIT") == 0) || (_hwtype1.compare("PMVIx") == 0))  {
            BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
            if ( SlotValid ) {
                std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << slot << ", Instrument: " << brdInfo.PartName
                << " " << std::setw(3) << brdInfo.Prefix << "-" << std::setw(4) << brdInfo.PartNumber
                << "-" << std::setw(2) << std::setfill('0') << brdInfo.Variation << " Rev(" << brdInfo.Revision
                << "), Serial# : " << std::setw(8) << brdInfo.SerialNumber << ", EEPROM Last Updated : \'" << brdInfo.Date << "\'"
                << std::endl;
            }
        }
        
        Core::RegisterBus &cpinRegBus(instr.getRegisterBusByName("Seg0"));
        reg.setRegisterBus(cpinRegBus);
        const uint32_t cpinFpgaRev(reg.read(SEG0::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev CPIn_FpgaRev("Seg0 CPIn FPGA Revision",
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MAJOR) >> SEG0::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MINOR) >> SEG0::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_REV)   >> SEG0::CPIN::FPGA_REV_REV_OFFSET));

        CPIn_FpgaRev.Display();
                
        Core::RegisterBus &seg1RegBus(instr.getRegisterBusByName("Seg1"));
        reg.setRegisterBus(seg1RegBus);
        const uint32_t seg1FpgaRev(reg.read(SEG1::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev Seg1_FpgaRev("PMVI_LO FPGA Revision",
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_MAJOR) >> SEG1::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_MINOR) >> SEG1::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_REV)   >> SEG1::CPIN::FPGA_REV_REV_OFFSET));

        Seg1_FpgaRev.Display();        

        Core::RegisterBus &seg2RegBus(instr.getRegisterBusByName("Seg2"));
        reg.setRegisterBus(seg2RegBus);
        const uint32_t seg2FpgaRev(reg.read(SEG1::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev Seg2_FpgaRev("PMVI_HI FPGA Revision",
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_MAJOR) >> SEG1::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_MINOR) >> SEG1::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_REV)   >> SEG1::CPIN::FPGA_REV_REV_OFFSET));

        Seg2_FpgaRev.Display();    
    }        
}

TEST(Initialize)
{
    PrintTestName();

    StartTest("TC1:Initialize", [](PinML pins){ VI.Initialize(pins); });
}

TEST(Connection)
{
    PrintTestName();

    auto ConnectToDUTLocal = [](PinML pins){ VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL); };
    auto ConnectToDUTRemote = [](PinML pins){ VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE); };
    auto Disconnect = [](PinML pins){ VI.Disconnect(pins); };

    StartTest("TC1:Connect with VI_DISCONNECTED -> VI_TO_DUT on VI_MODE_LOCAL", ConnectToDUTLocal, NULL, Disconnect);
    StartTest("TC2:Connect with VI_DISCONNECTED -> VI_TO_DUT on VI_MODE_REMOTE", ConnectToDUTRemote, NULL, Disconnect);
    StartTest("TC3:Connect with VI_MODE_REMOTE -> VI_MODE_LOCAL", ConnectToDUTLocal, NULL, Disconnect);
    StartTest("TC4:Connect with VI_MODE_LOCAL -> VI_MODE_REMOTE", ConnectToDUTRemote, NULL, Disconnect);

    StartTest("TC5:Disconnect from VI_TO_DUT/VI_MODE_LOCAL with instrToMatrix=true", 
            [](PinML pins){ VI.Disconnect(pins, true); }, 
            ConnectToDUTLocal);
    StartTest("TC6:Disconnect from VI_TO_DUT/VI_MODE_REMOTE with instrToMatrix=true", 
            [](PinML pins){ VI.Disconnect(pins, true); },
            ConnectToDUTRemote);
    StartTest("TC7:Disconnect from VI_TO_DUT/VI_MODE_LOCAL with instrToMatrix=false",
            [](PinML pins){ VI.Disconnect(pins, false); },
	        ConnectToDUTLocal);
    StartTest("TC8:Disconnect from VI_TO_DUT/VI_MODE_REMOTE with instrToMatrix=false",
	        [](PinML pins){ VI.Disconnect(pins, false); },
	        ConnectToDUTRemote);

    auto ConnectLocal = [](PinML pins){ VI.ConnectDZ(pins, VI_MODE_LOCAL); };
    auto ConnectRemote = [](PinML pins){ VI.ConnectDZ(pins, VI_MODE_REMOTE); };
    StartTest("TC9:ConnectDZ from VI_MODE_LOCAL to VI_MODE_REMOTE", ConnectRemote, ConnectLocal, ConnectLocal);
    StartTest("TC10:ConnectDZ from VI_MODE_REMOTE to VI_MODE_LOCAL", ConnectLocal, ConnectRemote, ConnectLocal);

    StartTest("TC11:SetSwitchMode with VI_SWITCH_HOT", [](PinML pins){ VI.SetSwitchMode(pins, VI_SWITCH_HOT); });

    VI.Connect("AllPins", VI_TO_DUT, VI_MODE_LOCAL);
    StartTest("TC12:Gate with VI_GATE_ON", 
            [](PinML pins){ VI.Gate(pins, VI_GATE_ON); },
            NULL,
            [](PinML pins){ VI.Gate(pins, VI_GATE_OFF_HIZ); });
    StartTest("TC13:Gate with VI_GATE_OFF_LOZ", 
            [](PinML pins){ VI.Gate(pins, VI_GATE_OFF_LOZ); },
            NULL,
            [](PinML pins){ VI.Gate(pins, VI_GATE_ON); });
    StartTest("TC14:Gate with VI_GATE_OFF_HIZ", 
            [](PinML pins){ VI.Gate(pins, VI_GATE_OFF_HIZ); },
            NULL,
            [](PinML pins){ VI.Gate(pins, VI_GATE_ON); });
    VI.Gate("AllPins", VI_GATE_OFF_HIZ);
    VI.Disconnect("AllPins");

    StartTest("TC15:GetConnectPath", [](PinML pins){ VI.GetConnectPath(pins); });
    StartTest("TC16:GetConnectMode", [](PinML pins){ VI.GetConnectMode(pins); });
    StartTest("TC17:GetConnectDZMode", [](PinML pins){ VI.GetConnectDZMode(pins); });
    StartTest("TC18:GetSwitchMode", [](PinML pins){ VI.GetSwitchMode(pins); });
    StartTest("TC19:GetGateState", [](PinML pins){ VI.GetGateState(pins); });
}

TEST(Triggers)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("SyncTable1");
    StartTest("TC1:ConnectMeasureTrigger with VI_TRIGGER_START", 
            [](PinML pins){ VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"); }, 
            NULL, 
            [](PinML pins){ VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START); });
    StartTest("TC2:DisconnectMeasureTrigger with VI_TRIGGER_START", 
            [](PinML pins){ VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START); },
            [](PinML pins){ VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"); });
    StartTest("TC3:ConnectSourceTrigger with VI_TRIGGER_START", 
            [](PinML pins){ VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, "SyncRef1"); },
            NULL,
            [](PinML pins){ VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START); });
    StartTest("TC4:DisconnectMeasureTrigger with VI_TRIGGER_START", 
            [](PinML pins){ VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START); },
            [](PinML pins){ VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, "SyncRef1"); });
    StartTest("TC5:GetMeasureTriggerConnectState with VI_TRIGGER_START", [](PinML pins){ VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START); });
    StartTest("TC6:GetMeasureTriggerSyncRef with VI_TRIGGER_START", [](PinML pins){ VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START); });
    StartTest("TC5:GetSourceTriggerConnectState with VI_TRIGGER_START", [](PinML pins){ VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START); });
    StartTest("TC5:GetSourceTriggerSyncRef with VI_TRIGGER_START", [](PinML pins){ VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START); });
}

TEST(Clamps)
{
    PrintTestName();

    StartTest("TC1:SetClampsI 1000mA/-100mA", [](PinML pins){ VI.SetClampsI(pins, 1000mA, -100mA); });
    StartTest("TC2:SetClampsI 500mA/0mA", [](PinML pins){ VI.SetClampsI(pins, 500mA, 0mA); });
    StartTest("TC3:SetClampsI 0mA/-100mA", [](PinML pins){ VI.SetClampsI(pins, 0mA, -100mA); });
    StartTest("TC4:SetClampsI 25mA/0mA", [](PinML pins){ VI.SetClampsI(pins, 25mA, 0mA); });
    StartTest("TC5:GetClampImax", [](PinML pins){ VI.GetClampImax(pins); });
    StartTest("TC5:GetClampImin", [](PinML pins){ VI.GetClampImin(pins); });
    StartTest("TC5:GetClampVmax", [](PinML pins){ VI.GetClampVmax(pins); });
    StartTest("TC5:GetClampVmin", [](PinML pins){ VI.GetClampVmin(pins); });
}

TEST(AmmeterAndLoadCompensation)
{
    PrintTestName();

    StartTest("TC1:SetDefaultBandwidth", [](PinML pins){ VI.SetDefaultBandwidth(pins); });
    StartTest("TC2:SetBandwidthV with VI_COMP_MIN_OVERSHOOT and 100nF", [](PinML pins){ VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 100nF); });
    StartTest("TC3:GetCompensationVType", [](PinML pins){ VI.GetCompensationVType(pins); });
    StartTest("TC4:GetCompensationVCload", [](PinML pins){ VI.GetCompensationVCload(pins); });
}

TEST(GangingConfiguration)
{
    PrintTestName();

    StartTest("TC1:SetConfig with 2.5V/1A", [](PinML pins){ VI.SetConfig(pins, 2.5V, 1A, VI_CONFIG_CONTINUOUS); });
    StartTest("TC2:GetConfigV", [](PinML pins){ VI.GetConfigV(pins); });
    StartTest("TC3:GetConfigI", [](PinML pins){ VI.GetConfigI(pins); });
    StartTest("TC4:GetConfigMode", [](PinML pins){ VI.GetConfigMode(pins); });
    StartTest("TC5:SetConfigIndependent", [](PinML pins){ VI.SetConfigIndependent(pins); });
}

TEST(Force)
{
    PrintTestName();

    StartTest("TC1:Force -2.5V", [](PinML pins){ VI.ForceV(pins, -2.5V); });
    StartTest("TC2:Force 2.5V", [](PinML pins){ VI.ForceV(pins, 2.5V); });
    StartTest("TC3:Force 6V", [](PinML pins){ VI.ForceV(pins, 6V); });
    StartTest("TC4:Force 20V", [](PinML pins){ VI.ForceV(pins, 20V); });

    StartTest("TC5:Force 30mA", [](PinML pins){ VI.ForceI(pins, 30mA); });
    StartTest("TC6:Force -30mA with measure current range changed.", [](PinML pins){ VI.ForceI(pins, -30mA); });
    StartTest("TC7:Force -1000mA with measure current range changed.", [](PinML pins){ VI.ForceI(pins, -1000mA); });

    StartTest("TC8:Force -2.5V, range: -2.5V, clamp: 0mA/-100mA", [](PinML pins){ VI.Force(pins, VI_FORCE_V, -2.5V, -2.5V, 0mA, -100mA); });
    StartTest("TC9:Force 2.5V, range: 2.5V, clamp: 1000mA", [](PinML pins){ VI.Force(pins, VI_FORCE_V, 2.5V, 2.5V, 1000mA, 0mA); });
    StartTest("TC10:Force 6V, range: 6V, clamp: 500mA", [](PinML pins){ VI.Force(pins, VI_FORCE_V, 6V, 6V, 500mA, 0mA); });
    StartTest("TC11:Force 20V, range: 20V, clamp: 25mA",[](PinML pins){ VI.Force(pins, VI_FORCE_V, 20V, 20V, 25mA, 0mA); });
    StartTest("TC12:Force 200mA, range: 200mA, clamp: -2.5V", [](PinML pins){ VI.Force(pins, VI_FORCE_I, 200mA, 200mA, 2.5V, -2.5V); });
    StartTest("TC13:Force -200mA, range: -200mA, clamp: 8V", [](PinML pins){ VI.Force(pins, VI_FORCE_I, -200mA, -200mA, 8V, -8V); });
    StartTest("TC14:Force -1000mA, range: -1000mA, clamp: 2.5V", [](PinML pins){ VI.Force(pins, VI_FORCE_I, -1000mA, -1000mA, 2.5V, -2.5V); });

    StartTest("TC15:GetForceV", [](PinML pins){ VI.GetForceV(pins); });
    StartTest("TC16:GetForceVRange", [](PinML pins){ VI.GetForceVRange(pins); });
    StartTest("TC17:GetForceI", [](PinML pins){ VI.GetForceI(pins); });
    StartTest("TC18:GetForceIRange", [](PinML pins){ VI.GetForceIRange(pins); });
    StartTest("TC19:GetForceType", [](PinML pins){ VI.GetForceType(pins); });
}

TEST(MeasureConfiguration)
{
    PrintTestName();

    StartTest("TC1:InitializeMeasure", [](PinML pins){ VI.InitializeMeasure(pins); });
    StartTest("TC2:SetInvalidMeasureValue -999", [](PinML pins){ VI.SetInvalidMeasureValue(pins, -999); });
    StartTest("TC3:SetMeasureVRange 20V", [](PinML pins){ VI.SetMeasureVRange(pins, 20V); });
    StartTest("TC4:SetMeasureIRange -1000mA", [](PinML pins){ VI.SetMeasureIRange(pins, VI.GetMeasureIRange(pins)); });
    StartTest("TC5:SetMeasureSamples 99", [](PinML pins){ VI.SetMeasureSamples(pins, 99); });
    StartTest("TC6:SetSamplesAverageCount 32", [](PinML pins){ VI.SetSamplesAverageCount(pins, 32); });
    StartTest("TC7:SetMeasureDelay with 99usec", [](PinML pins){ VI.SetMeasureDelay(pins, 99usec); });
    StartTest("TC8:SetMeasureFilter with VI_FILTER_LOW_PASS", [](PinML pins){ VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 0); });
    StartTest("TC9:SetMeasureMethod with MEASURE_PARALLEL", [](PinML pins){ VI.SetMeasureMethod(MEASURE_PARALLEL); });
    StartTest("TC10:ClearMeasurements", [](PinML pins){ VI.ClearMeasurements(pins); });
    StartTest("TC11:GetInvalidMeasureValue", [](PinML pins){ VI.GetInvalidMeasureValue(pins); });
    StartTest("TC12:GetMeasureVRange", [](PinML pins){ VI.GetMeasureVRange(pins); });
    StartTest("TC13:GetMeasureIRange", [](PinML pins){ VI.GetMeasureIRange(pins); });
    StartTest("TC14:GetMeasureSamples", [](PinML pins){ VI.GetMeasureSamples(pins); });
    StartTest("TC15:GetSamplesAverageCount", [](PinML pins){ VI.GetSamplesAverageCount(pins); });
    StartTest("TC16:GetMeasureDelay", [](PinML pins){ VI.GetMeasureDelay(pins); });
    StartTest("TC17:GetMeasureFilterType", [](PinML pins){ VI.GetMeasureFilterType(pins); });
    StartTest("TC18:GetMeasureFilterFrequency", [](PinML pins){ VI.GetMeasureFilterFrequency(pins); });
    StartTest("TC19:GetMeasureType", [](PinML pins){ VI.GetMeasureType(pins); });
    StartTest("TC20:GetMeasureMode", [](PinML pins){ VI.GetMeasureMode(pins); });
    StartTest("TC21:GetMeasureMethod", [](PinML pins){ VI.GetMeasureMethod(); });

    StartTest("TC22:StartMeasure with VI_MEASURE_I and VI_MEASURE_SAMPLES", [](PinML pins){ VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES); });
}

TEST(Measure)
{
    PrintTestName();

    int indexOfTC = 1;
    auto ExecuteTests = [&indexOfTC](const std::string& mode, const std::string& samples, const std::string& samplesAverage)
    {  
        std::string title;
        // title = "TC" + std::to_string(indexOfTC++) + ":StartMeasure with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        // StartTest(title.c_str(), [](PinML pins){ VI.Wait(pins); }, [](PinML pins){ VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES); });
        title = "TC" + std::to_string(indexOfTC++) + ":StartMeasure with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        StartTest(title.c_str(), [](PinML pins){ VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES); VI.Wait(pins); });

        title = "TC" + std::to_string(indexOfTC++) + ":StartMeasure(PinML/MeasureType/MeasureMode/Range/Samples/Delay) with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        StartTest(title.c_str(), [](PinML pins){ VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5V, UTL_VOID, UTL_VOID); VI.Wait(pins); });

        title = "TC" + std::to_string(indexOfTC++) + ":StartMeasure(PinML/MeasureType/MeasureMode/Range/Samples/Delay/AverageCount) with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        StartTest(title.c_str(), [](PinML pins){ VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5V, UTL_VOID, UTL_VOID, UTL_VOID); VI.Wait(pins); });

        title = "TC" + std::to_string(indexOfTC++) + ":MeasureVAverage with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        StartTest(title.c_str(), [](PinML pins){ FloatM1D result; VI.MeasureVAverage(pins, result, 3V); });
        
        title = "TC" + std::to_string(indexOfTC++) + ":MeasureVSamples with " + mode + " and " + samples + " samples/average by " + samplesAverage;
        StartTest(title.c_str(), [](PinML pins){ FloatM2D result; VI.MeasureVSamples(pins, result, 3V); });

        // Measure I is no different between accuracy HI/LO because it uses PCL ADC to measure.
        // ReadMeasureXXX APIs are not accuracy related.
        if (mode == "VI_ACCURACY_LOW")
        {
            title = "TC" + std::to_string(indexOfTC++) + ":MeasureIAverage with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(), [](PinML pins){ FloatM1D result; VI.MeasureIAverage(pins, result, 33mA); });

            title = "TC" + std::to_string(indexOfTC++) + ":MeasureISamples with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(), 
                    [](PinML pins){ FloatM2D result; VI.MeasureISamples(pins, result, 33mA); });

            title = "TC" + std::to_string(indexOfTC++) + ":ReadMeasureCount with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(), 
                    [](PinML pins)
                    {
                        UnsignedM1D result;
                        VI.ReadMeasureCount(pins, result, 0);
                    });

            title = "TC" + std::to_string(indexOfTC++) + ":ReadMeasureGanged with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(),
                    [](PinML pins)
                    {
                        FloatM result;
                        VI.ReadMeasureGanged(pins, result, 0);
                    });

            title = "TC" + std::to_string(indexOfTC++) + ":ReadMeasureAverage with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(),
                    [](PinML pins)
                    {
                        FloatM1D result;
                        VI.ReadMeasureAverage(pins, result, 0);
                    });

            title = "TC" + std::to_string(indexOfTC++) + ":ReadMeasureSamples with " + mode + " and " + samples + " samples/average by " + samplesAverage;
            StartTest(title.c_str(),
                    [](PinML pins)
                    {
                        FloatM2D result;
                        VI.ReadMeasureSamples(pins, result, 0.3);
                    });
        }
    };

    VI.SetTimeout(120);

    std::vector<int> samples = {1, 10, 100, 1000};
    std::vector<VI_ACCURACY_MODE> accuracyMode = {VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    std::vector<int> samplesAverage = {1, 16, 32};
    for (int i = 0; i < samples.size(); i++)
    {        
        for (int j = 0; j < accuracyMode.size(); j++)
        {
            for (int k = 0; k < samplesAverage.size(); k++)
            {
                // If the parameters setting for PVM is (samples >= 1000 and average count > 1024), it takes more than the maximum timeout time(120s).
                // Ignore the test with the settings for preventing error. 
                if ((VI_ACCURACY_HIGH == accuracyMode[j]) && (1000 <= samples[i]) && (1024 < samplesAverage[k]))
                    continue;

                std::string mode(accuracyMode[j] == VI_ACCURACY_LOW ? "VI_ACCURACY_LOW" : "VI_ACCURACY_HIGH");

                VI.InitializeMeasure("AllPins");
                VI.SetMeasureSamples("AllPins", samples[i]);
                VI.SetAccuracy("AllPins", accuracyMode[j]);
                VI.SetSamplesAverageCount("AllPins", samplesAverage[k]);
                VI.ClearMeasurements("AllPins");

                ExecuteTests(mode, std::to_string(samples[i]), std::to_string(samplesAverage[k]));
            }
        }
    }
}

TEST(Waveform)
{
    PrintTestName();

    StartTest("TC1:DefineWaveform with ArbitraryWaveform1", 
            [](PinML pins){ VI.DefineWaveform("ArbitraryWaveform1", pins, VI_FORCE_V); }, 
            NULL,
            [](PinML pins){ VI.DeleteWaveform("ArbitraryWaveform1"); });

    VI.ForceV("AllPins", 6V);
    
    StartTest("TC2:DefineSineWaveform with SineWaveform1", [](PinML pins){ VI.DefineSineWaveform("SineWaveform1", pins, 3.0, 0.0, 1000, 0.5, 1024, VI_FORCE_V); });    
    StartTest("TC3:GetSineWaveformAmplitude with SineWaveform1", [](PinML pins){ VI.GetSineWaveformAmplitude("SineWaveform1"); });
    StartTest("TC4:GetSineWaveformOffset with SineWaveform1", [](PinML pins){ VI.GetSineWaveformOffset("SineWaveform1"); });
    StartTest("TC5:GetSineWaveformPhase with SineWaveform1", [](PinML pins){ VI.GetSineWaveformPhase("SineWaveform1"); });
    StartTest("TC6:GetSineWaveformFrequency with SineWaveform1", [](PinML pins){ VI.GetSineWaveformFrequency("SineWaveform1"); });

    StartTest("TC7:DefineRampWaveform with RampWaveform1", [](PinML pins){ VI.DefineRampWaveform ("RampWaveform1", pins, 0.0, 3.0, 100, VI_FORCE_V); });
    StartTest("TC8:GetRampWaveformStartLevel with RampWaveform1", [](PinML pins){ VI.GetRampWaveformStartLevel("RampWaveform1"); });
    StartTest("TC9:GetRampWaveformStopLevel with RampWaveform1", [](PinML pins){ VI.GetRampWaveformStopLevel("RampWaveform1"); });

    StartTest("TC10:DefineTriangleWaveform with TriangleWaveform1", [](PinML pins){ VI.DefineTriangleWaveform ("TriangleWaveform1", pins, 0.0, 3.0, 100, VI_FORCE_V); });
    StartTest("TC11:GetWaveformType with TriangleWaveform1", [](PinML pins){ VI.GetWaveformType("TriangleWaveform1"); });
    StartTest("TC12:GetWaveformForceType with TriangleWaveform1", [](PinML pins){ VI.GetWaveformForceType("TriangleWaveform1"); });
    StartTest("TC13:GetTriangleWaveformStartLevel with TriangleWaveform1", [](PinML pins){ VI.GetTriangleWaveformStartLevel("TriangleWaveform1"); });
    StartTest("TC14:GetTriangleWaveformPeakLevel with TriangleWaveform1", [](PinML pins){ VI.GetTriangleWaveformPeakLevel("TriangleWaveform1"); });
    StartTest("TC15:GetWaveformSamples with TriangleWaveform1",[](PinML pins){ VI.GetWaveformSamples("TriangleWaveform1"); });
    StartTest("TC16:SetWaveformRange with TriangleWaveform1 and -1V", [](PinML pins){ VI.SetWaveformRange("TriangleWaveform1", 6.0); });
    StartTest("TC17:SetWaveformSampleRate with TriangleWaveform1", [](PinML pins){ VI.SetWaveformSampleRate("TriangleWaveform1", 1000.0); });
    StartTest("TC18:GetWaveFormSampleRate with TriangleWaveform1", [](PinML pins){ VI.GetWaveformSampleRate("TriangleWaveform1", pins); });
    StartTest("TC19:SetWaveformLoopCount with TriangleWaveform1", [](PinML pins){ VI.SetWaveformLoopCount("TriangleWaveform1", 0); });
    StartTest("TC20:GetWaveformLoopCount with TriangleWaveform1", [](PinML pins){ VI.GetWaveformLoopCount("TriangleWaveform1"); });
    StartTest("TC21:LoadWaveform with TriangleWaveform1", [](PinML pins){ VI.LoadWaveform("TriangleWaveform1"); });
    StartTest("TC22:SelectWaveform with TriangleWaveform1", [](PinML pins){ VI.SelectWaveform("TriangleWaveform1", pins); });
    
    VI.PrepareWaveform();
    StartTest("TC23:StartWaveform", [](PinML pins){ VI.StartWaveform(pins); });
    StartTest("TC24:StopWaveform", [](PinML pins){ VI.StopWaveform(pins); });
    
    VI.DeleteAllWaveforms();
}

TEST(Miscellaneous)
{
    PrintTestName();

    StartTest("TC1:SetTimeout with 0.99", [](PinML pins){ VI.SetTimeout(0.99); });

    // --- VI.Wait() ---
    auto PreSetupOfWait = [](PinML pins)
    {
        VI.SetTimeout(0.5);
        VI.ForceV(pins, 5V);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 99mA, 99, UTL_VOID);
    };

    auto PostSetupOfWait = [](PinML pins)
    {
        VI.Disconnect(pins);
        VI.SetTimeout(0);
    };

    StartTest("TC2:Wait with SetTimeout(0.5)", [](PinML pins){ VI.Wait(pins); }, PreSetupOfWait, PostSetupOfWait);
    StartTest("TC3:GetTimeout", [](PinML pins){ VI.GetTimeout(); });
    StartTest("TC4:ReadAlarms", [](PinML pins){ VI.ReadAlarms(pins); });
    StartTest("TC5:GetRailVmax", [](PinML pins){ VI.GetRailVmax(pins); });
    StartTest("TC6:GetRailVmin", [](PinML pins){ VI.GetRailVmin(pins); });
    StartTest("TC7:SetAccuracy with VI_ACCURACY_HIGH", [](PinML pins){ VI.SetAccuracy(pins, VI_ACCURACY_HIGH); });
    StartTest("TC8:SetAccuracy with VI_ACCURACY_LOW", [](PinML pins){ VI.SetAccuracy(pins, VI_ACCURACY_LOW); });
    StartTest("TC9:GetAccuracy", [](PinML pins){ VI.GetAccuracy(pins); });
    StartTest("TC10:GetConstraints with VI_CONSTR_VFORCE", 
            [](PinML pins)
            { 
                FloatS1D vForceMax, vForceMin; 
                VI.GetConstraints(pins, VI_CONSTR_VFORCE, vForceMax, vForceMin);
            });
}

TEST(DMA_Performance)
{
    PrintTestName();
    
    VI.SetMeasureSamples("AllPins", 1); 
    VI.ClearMeasurements("AllPins");
    VI.StartMeasure("AllPins", VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(PinML("AllPins"));

    StartTest("TC1:ReadMeasureAverage with 1 measure sample", 
            [](PinML pins)
            {
                FloatM1D result;
                VI.ReadMeasureAverage(pins, result, 0);
            });    
    
    // More than 1 sample should be no improvement.
    VI.SetMeasureSamples("AllPins", 2);
    VI.ClearMeasurements("AllPins");
    VI.StartMeasure("AllPins", VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.Wait(PinML("AllPins"));
    StartTest("TC2:ReadMeasureAverage with 2 measure sample", 
            [](PinML pins)
            { 
                FloatM1D result;
                VI.ReadMeasureAverage(pins, result, 0); 
            });
}
