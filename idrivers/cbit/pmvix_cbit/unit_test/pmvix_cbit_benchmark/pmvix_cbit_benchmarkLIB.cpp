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

TEST(Control)
{
    PrintTestName();

    StartTest("TC1:Open", [](PinML pins){ CBIT.Open(pins); }, [](PinML pins){ CBIT.Close(pins); });
    StartTest("TC2:Close", [](PinML pins){ CBIT.Close(pins); }, [](PinML pins){ CBIT.Open(pins); });
    StartTest("TC3:Set with list", 
            [](PinML pins)
            {
                CBIT.Set(pins, UnsignedML(pins.GetNumPins(), 0)); 
            }, [](PinML pins){ CBIT.Open(pins); });
    StartTest("TC4:Set with pin list", 
            [](PinML pins)
            { 
                CBIT.Set(pins, pins - pins[0]); 
            }, [](PinML pins){ CBIT.Open(pins); });
    StartTest("TC5:Set with mask", 
            [](PinML pins)
            { 
                CBIT.Set(pins, UnsignedM(1)); 
            }, [](PinML pins){ CBIT.Open(pins); });
}

TEST(OutputStatus)
{
    PrintTestName();
    
    StartTest("TC1:GetBooleanStatus", [](PinML pins){ CBIT.GetBooleanStatus(pins); });
    StartTest("TC2:GetUnsignedStatus", [](PinML pins){ CBIT.GetUnsignedStatus(pins); });
}
