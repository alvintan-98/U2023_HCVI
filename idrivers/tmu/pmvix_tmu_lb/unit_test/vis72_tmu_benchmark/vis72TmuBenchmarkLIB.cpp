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
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"

using namespace std;
using namespace LTXC::UT_DEBUG;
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

TEST(Connections)
{
    PrintTestName();

    StartTest("TC1:GetConnectPath", [](PinML pins){ TMU.GetConnectPath(pins); });
    StartTest("TC2:GetRangeMax with TMU_MEASURE_VOLTAGE", [](PinML pins){ TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE); });
    StartTest("TC3:GetRangeMax with TMU_MEASURE_CURRENT", [](PinML pins){ TMU.GetRangeMax(pins, TMU_MEASURE_CURRENT); });
    StartTest("TC4:GetRangeMin with TMU_MEASURE_CURRENT", [](PinML pins){ TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE); });
    StartTest("TC5:GetRangeMin with TMU_MEASURE_CURRENT", [](PinML pins){ TMU.GetRangeMin(pins, TMU_MEASURE_CURRENT); });
}

TEST(Levels)
{
    PrintTestName();

    StartTest("TC1:SetVohVol with +-3V", [](PinML pins){ TMU.SetVohVol(pins, 3V, -1.9V); });
    StartTest("TC2:SetIoh with 300mA", [](PinML pins){ TMU.SetIoh(pins, 3mA); });
    StartTest("TC3:SetIol with 30mA", [](PinML pins){ TMU.SetIol(pins, 3mA); });
    StartTest("TC4:SetIohIol with +-300mA", [](PinML pins){ TMU.SetIohIol(pins, 3mA, -3mA); });
    StartTest("TC5:GetVoh", [](PinML pins){ TMU.GetVoh(pins); });
    StartTest("TC6:GetVohHysteresis", [](PinML pins){ TMU.GetVohHysteresis(pins); });
    StartTest("TC7:GetVol", [](PinML pins){ TMU.GetVol(pins); });
    StartTest("TC8:GetVolHysteresis", [](PinML pins){ TMU.GetVolHysteresis(pins); });
    StartTest("TC9:GetIoh", [](PinML pins){ TMU.GetIoh(pins); });
    StartTest("TC10:GetIol", [](PinML pins){ TMU.GetIol(pins); });
    StartTest("TC11:ReadCompareState with TMU_CMP_VOLTAGE", 
            [](PinML pins)
            { 
                TMUCMPStateM1D results;
                TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, results, TMU_CMP_STATE_LOW); 
            });
    StartTest("TC12:ReadCompareState with TMU_CMP_CURRENT", 
            [](PinML pins)
            { 
                TMUCMPStateM1D results;
                TMU.ReadCompareState(pins, TMU_CMP_CURRENT, results, TMU_CMP_STATE_HIGH); 
            });
    StartTest("TC13:TestCompareState with TMU_CMP_STATE_LOW and TMU_CMP_VOLTAGE",
            [](PinML pins)
            {
                TMResultM result;
                TMU.TestCompareState(pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, result);
            });
    StartTest("TC14:GetConstraints of TMU_CONSTR_VOH",
            [](PinML pins)
            {
                UnsignedS1D samplesMax, samplesMin;
                TMU.GetConstraints(pins, TMU_CONSTR_VOH, samplesMax, samplesMin);
            });
}

TEST(TriggerManagement)
{
    PrintTestName();

    StartTest("TC1:SetTrigger with TMU_TRIGGER_ON_PIN", [](PinML pins){ TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN); });
    StartTest("TC2:SetTrigger with TMU_TRIGGER_IMMEDIATE and TMU_RISING_EDGE", [](PinML pins){ TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN); });
    
    UnitTestSetupObjects setupObjects("SyncTable1");
    StartTest("TC3:SetTrigger with TMU_TRIGGER_ON_SYNCREF", [](PinML pins){ TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"); });
    StartTest("TC4:GetTriggerType", [](PinML pins){ TMU.GetTriggerType(pins); });
    StartTest("TC5:GetTriggerEdge", [](PinML pins){ TMU.GetTriggerEdge(pins); });
    StartTest("TC6:GetTriggerSyncRef", [](PinML pins){ TMU.GetTriggerSyncRef(pins); });
    StartTest("TC7:SetTriggerTimeDelay", [](PinML pins){ TMU.SetTriggerTimeDelay(pins, 0.9usec); });
    StartTest("TC8:SetTriggerEventDelay", [](PinML pins){ TMU.SetTriggerEventDelay(pins, 3); });
    StartTest("TC9:GetTriggerTimeDelay", [](PinML pins){ TMU.GetTriggerTimeDelay(pins); });
    StartTest("TC10:GetTriggerEventDelay", [](PinML pins){ TMU.GetTriggerEventDelay(pins); });
    StartTest("TC11:GetTriggerMode", [](PinML pins){ TMU.GetTriggerMode(pins); });
}

TEST(MeasureSetup)
{
    PrintTestName();

    StartTest("TC1:SetInvalidMeasureValue", [](PinML pins){ TMU.SetInvalidMeasureValue(pins, -999); });
    StartTest("TC2:SetMeasureMode with TMU_MEASURE_CURRENT", [](PinML pins){ TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT); });
    StartTest("TC3:GetInvalidMeasureValue", [](PinML pins){ TMU.GetInvalidMeasureValue(pins); });
    StartTest("TC4:GetMeasureSamples", [](PinML pins){ TMU.GetMeasureSamples(pins); });
    StartTest("TC5:GetMeasureMode", [](PinML pins){ TMU.GetMeasureMode(pins); });
    StartTest("TC6:SetRiseTimeMeasure", [](PinML pins){ TMU.SetRiseTimeMeasure(pins, 99); });
    StartTest("TC7:SetFallTimeMeasure", [](PinML pins){ TMU.SetFallTimeMeasure(pins, 99); });
    StartTest("TC8:SetPulseWidthMeasure with TMU_RISING_EDGE and TMU_CMP_HIGH", [](PinML pins){ TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 99); });
    StartTest("TC9:SetDelayMeasure with TMU_RISING_EDGE ad TMU_CMP_HIGH", [](PinML pins){ TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 99); });
    StartTest("TC10:SetFrequencyMeasure", [](PinML pins){ TMU.SetFrequencyMeasure(pins, 3MHz, TMU_RISING_EDGE); });
    StartTest("TC11:SetPeroidMeasure", [](PinML pins){ TMU.SetPeriodMeasure(pins, 20MHz, TMU_RISING_EDGE, 99); });
    StartTest("TC12:SetDutyCycleMeasure", [](PinML pins){ TMU.SetDutyCycleMeasure(pins, 20MHz, TMU_RISING_EDGE, 99); });
    StartTest("TC13:SetDeigitizeMeasure", [](PinML pins){ TMU.SetDigitizeMeasure(pins, 10MHz, 99, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE); });
    StartTest("TC14:GetStartComparator", [](PinML pins){ TMU.GetStartComparator(pins); });
    StartTest("TC15:GetStopComparator", [](PinML pins){ TMU.GetStopComparator(pins); });
    StartTest("TC16:GetMeasureRefPins", [](PinML pins){ TMU.GetMeasureRefPins(); });
    StartTest("TC17:GetMeasureTriggerPins", [](PinML pins){ TMU.GetMeasureTriggerPins(); });
    StartTest("TC18:GetMeasureRefPin", [](PinML pins){ TMU.GetMeasureRefPin(pins[0]); });
    StartTest("TC19:GetMeasureTriggerPin", [](PinML pins){ TMU.GetMeasureTriggerPin(pins[0]); });
    StartTest("TC20:GetStartEdge", [](PinML pins){ TMU.GetStartEdge(pins[0]); });
    StartTest("TC21:GetStopEdge", [](PinML pins){ TMU.GetStopEdge(pins[0]); });
    StartTest("TC22:GetDigitizeMode", [](PinML pins){ TMU.GetDigitizeMode(pins[0]); });
    StartTest("TC23:SetTimeout", [](PinML pins){ TMU.SetTimeout(3); });
    StartTest("TC24:GetTimeout", [](PinML pins){ TMU.GetTimeout(); });
    StartTest("TC25:Initialize", [](PinML pins){ TMU.Initialize(pins); });
    StartTest("TC26:GetMuxMode", [](PinML pins){ TMU.GetMuxMode(pins); });
}

TEST(MeasureStatements)
{
    PrintTestName();

    auto PreSetup = [](PinML pins)
    { 
        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
        TMU.SetVohVol( pins, 2.4, 0.4);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL); 
        VI.Gate(pins, VI_GATE_ON);
        VI.StartWaveform(pins);
        TIME.Wait(0.015);
    };
    
    auto PostSetup = [](PinML pins)
    { 
        VI.StopWaveform(pins);
        VI.Disconnect(pins); 
    };
    
    double       measVRange = 20.0;
    unsigned int wfSamples = 30;
    double       wfSampleRate = 3000.0;
    unsigned int wfLoopCount = 0;
    double       guardband = 0.1;
    double       dOffset = 8.0;
    double       dAmpl = 10.0;

    VI.DefineWaveform( "MyArbWave", PinML("AllPins"), VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) 
    {
        if( ii < wfSamples/3 ) 
        {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) 
        {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else 
        {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", PinML("AllPins"));
    VI.PrepareWaveform();
    VI.SetTimeout(5.0);

    StartTest("TC1:MeasureRiseTime", 
            [](PinML pins)
            { 
                FloatM1D results;
                TMU.MeasureRiseTime(pins, results, 0.9);
            },
            PreSetup,
            PostSetup);
    StartTest("TC2:MeasureFallTime",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.MeasureFallTime(pins, results, 0.9);
            },
            PreSetup,
            PostSetup);
    StartTest("TC3:MeasurePulseWidth",
            [](PinML pins)
            {
                FloatM2D results;   
                TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 99, results, 0.0);
            },
            PreSetup,
            PostSetup);
    StartTest("TC4:MeasureDelay",
            [](PinML pins)
            {
                FloatM2D results;
                TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 99, results, 0.0);
            });
    StartTest("TC5:MeasureFrequency",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.MeasureFrequency(pins, 20MHz, TMU_RISING_EDGE, 100, results, 0.0);
            });
    StartTest("TC6:MeasurePeroid",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.MeasurePeriod(pins, 9MHz, TMU_RISING_EDGE, 100, results, 0.0);
            });
    StartTest("TC7:MeasureDutyCycle",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.MeasureDutyCycle(pins, 9MHz, TMU_RISING_EDGE, 100, results, 0.0);
            });
    StartTest("TC8:MeasureDigitize",
            [](PinML pins)
            {
                FloatM2D results;
                TMU.MeasureDigitize(pins, 20MHz, 100, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, results, 0.0);
            });
    StartTest("TC9:GetMeasurementType", [](PinML pins){ TMU.GetMeasurementType(pins); });
    StartTest("TC10:Start", [](PinML pins){ TMU.Start(pins); });
    StartTest("TC11:Wait", [](PinML pins){ TMU.Wait(pins); });
    StartTest("TC12:ReadStatus",
            [](PinML pins)
            {
                TMUStatusM1D status;
                TMU.ReadStatus(pins, status, TMU_STATUS_BUSY);
            });
    StartTest("TC13:ReadMeasureSamples",
            [](PinML pins)
            {
                FloatM2D results;
                TMU.ReadMeasureSamples(pins, results, 0.9);
            });
    StartTest("TC14:ReadMeasureAverage",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.ReadMeasureAverage(pins, results, 0.9);
            });
}

TEST(FrequencyCounter)
{
    PrintTestName();

    StartTest("TC1:MeasureFrequencyByCount",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.MeasureFrequencyByCount(pins, 1000, 10MHz, results, 9.9MHz);
            });
    StartTest("TC2:ReadPulseCount",
            [](PinML pins)
            { 
                UnsignedM1D results;
                TMU.ReadPulseCount(pins, results, 9); 
            });
    StartTest("TC3:ReadGateTime",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.ReadGateTime(pins, results, 0.9);
            });
    StartTest("TC4:ReadResolution",
            [](PinML pins)
            {
                FloatM1D results;
                TMU.ReadResolution(pins, results, 0.9);
            });
}