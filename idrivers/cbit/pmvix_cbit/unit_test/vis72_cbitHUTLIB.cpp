/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 CBIT Unit test Physical driver                                      *
* 2014-04-24 NCO                                                          *
\*************************************************************************/

//-----------------------------------------------------------------------------
// vis72_cbitHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the vi functionality vis72 driver.
// The test should run on a simulated vis72 board.
//
// This is a 2 site program.
//
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "vis72.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include <iomanip>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "dev/UTLDriverSupport.h" // for serializer in RegWrite
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/UnitTestDebug.h"

#include <PHX_VIS72.h>
#include <map>

using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::UT_DEBUG;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

#define USE_DECORATOR 1

#ifdef UNUSED_CODE
    // return true is on simulator
    bool isSim()
    {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    bool isDebug()
    {
        static bool debug = !!::getenv("LOADBOARD_DEBUG");
        return debug;
    }
#endif

    /** @class OutputDecorator
     *  @brief Simple helper to generate entry- and exit debug statements
     */
    class OutputDecorator
    {
    public:
#ifdef USE_DECORATOR
        OutputDecorator(const char* label)
        {
            std::cout << std::endl << "TEST(" << label << ")" << std::endl << "[" << std::endl;
        }
        ~OutputDecorator()
        {
            std::cout << "]" <<std::endl;
        }
        void Print(const char* msg) const
        {
            std::cout << "   " << msg << std::endl;
        }
        template<typename T> void Print(const char* label, const T& value) const
        {
            std::cout << "   " << label << " ; " << value << std::endl;
        }
        void PrintOutlined(const char* msg, int width) const
        {
            std::ostringstream buffer;
            buffer << "***     " << std::left << std::setw(width) << msg << "***";
            Print(buffer.str().c_str());
        }
        void PrintOutlined(const char* msg) const
        {
            PrintOutlined(msg,40);
        }
#else
        OutputDecorator(const char*) {}
        void Print(const char*) const {}
        template<typename T> void Print(const char*, const T&) const {}
        void PrintOutlined(const char*, int width) const {}
        void PrintOutlined(const char* msg) const {}
#endif
    };

#ifdef UNUSED_CODE
    void ReadDMA(const utl_IPinML& pins, const unsigned int address, std::map<int,unsigned int>& resultmap, unsigned int offset=0)
    {
        // just to be sure...
        resultmap.clear();

        // Get the hardware context:
        LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

        // DMA access buffer for the HW transaction, sized for the max number of resources.
        // The buffer can auto-resize if necessary.
        LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());

        // Need to do one segment at a time in case MT is disabled:
        LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
        for(LTXC::Core::SegmentRsrcIter segiter(res); !segiter.atEnd(); ++segiter)
        {
            // Fix 167854
            // The first time through is redundant (since it is already clear) but harmless,
            // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
            // just that segment.
            dmabuff.clear();

            // Go through the individual resources and post a read in the DMA buffer:
            for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
            {
                // Select the RegisterBus object for the resource item
                dmabuff.setResource(*rsrciter);

                // Use absolute resource IDs for the map to not mix the segments.
                dmabuff.postRead (address, resultmap[rsrciter.getIterId()]);
            }

            // Process the buffer and wait for the DMA to finish.
            // Clear the buffer for the next segment after that.
            try 
            { 
                dmabuff.doDma();   
            } 
            catch (LTXC::Cosmos::BaseException &err) 
            { 
                std::cout << "Err caught in ReadDMA processing dmabuff:" << std::endl; 
                std::cout << err.what() << std::endl; 
            } 
            catch (std::exception &e) 
            { 
                std::cout << "Err caught in ReadDMA processing dmabuff:" << std::endl; 
                std::cout << e.what() << std::endl; 
            } 
        }
    }
    
    UTL::IntM1D RegRead(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& simvalue=UTL_VOID)
    {
        IntM1D results(pins.GetNumPins());

        //    if ((simvalue == UTL_VOID) || (false == IsSim()))
        if (simvalue == UTL_VOID)
        {
            //access registers in case we are running with hardware or when no simulated value is given
            unsigned int addressInt = (unsigned)address.GetScalarValue();
            utl_IPinML IPins = UTL_GetInternalPinML(pins);

            // Space where to DMA the raw results from the HW:
            std::map <int, unsigned int> resultmap;

            ReadDMA(IPins, address, resultmap);

            // put results into the user variable:
            utl_IPinMLIter piter;
            utl_IRWIntM1DIter results_iter (results, piter);
            for (piter = IPins.Begin(); !piter.End(); ++piter)
            {
                *results_iter = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];
            }
        }
        else
        {
            //return simulation value
            results = IntM1D(pins.GetNumPins(), simvalue.GetScalarValue());
        }
        return results;
    }

    void ReadDMA_Hydrant(const utl_IPinML& pins, const unsigned int address, const unsigned int elements, std::map<int,LTXC::Cosmos::ArrayOfInt>& resultmap)
    {
        // just to be sure...
        resultmap.clear();

        // Get the hardware context:
        LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

        // Need to do one segment at a time in case MT is disabled:
        LTXC::Core::Resource res;
        int numChannels = 0;

        numChannels = pins.GetNumSRecs();
        res = pins.GetFilteredTesterBusResource();

        // DMA access buffer for the HW transaction, sized for the max number of resources.
        // The buffer can auto-resize if necessary.
        LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), numChannels * elements);

        for(LTXC::Core::SegmentRsrcIter segiter(res); !segiter.atEnd(); ++segiter)
        {
            // Fix 167854
            // The first time through is redundant (since it is already clear) but harmless,
            // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
            // just that segment.
            dmabuff.clear();

            // Go through the individual resources and post a read in the DMA buffer:
            for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
            {
                // Select the RegisterBus object for the resource item:
                dmabuff.setResource(*rsrciter);
                // Use absolute resource IDs to not mix the segments:
                LTXC::Cosmos::ArrayOfInt& arr = resultmap[rsrciter.getIterId()];
                // Allocate space for the samples per resource:
                arr.alloc (elements);
                // Assuming each channel has its own FunctionADCMem hydrant
                // Register:
                dmabuff.postDmaRead (address, arr);
            }

            // Process the buffer and wait for the DMA to finish.
            // Clear the buffer for the next segment after that.
            try 
            { 
                dmabuff.doDma();   
            } 
            catch (LTXC::Cosmos::BaseException &err) 
            { 
                std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA_Hydrant processing dmabuff:" << std::endl; 
                std::cout << err.what() << std::endl; 
            } 
            catch (std::exception &e) 
            { 
                std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA_Hydrant processing dmabuff:" << std::endl; 
                std::cout << e.what() << std::endl; 
            } 
        }    
    }
#endif
    
    UTL_SERIALIZE_CRITERIA Criteria;    //Criteria object
    // Criteria IDs in the scope of the diag interface class:
    enum CRITERIA_ID
    {
        CRITERIA_ID_ALLWAYS
        // CRITERIA_ID_NUM_SLAVES
    };

#ifdef UNUSED_CODE
    void RegWrite(const utl_IPinML& pins, const UTL::IntS& address, const UTL::IntS& data)
    {
#ifdef DEBUG_VIS72_VI
        std::cout << "RegWrite" << std::endl;
#endif //DEBUG_VIS72_VI

        if(1 != Criteria.GetNumCriteria())
        {
            Criteria.AddInt((int)CRITERIA_ID_ALLWAYS, UTL_CRITERION_CONSTANT, NULL);
        }

        UTL_SERIALIZER serializer (pins, Criteria);
        IntM1D addressM1D(pins.GetNumPins(), address.GetScalarValue());

        serializer.SetInt(CRITERIA_ID_ALLWAYS, addressM1D);

        UTL_SERIALIZER_PHX_ITER iter(serializer);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            // Get values from the serializer iterator. The New values are the input
            // parameters and the Old values are the previous settings from the
            // property cache.
            int addressNew      = iter.GetNewIntValue(CRITERIA_ID_ALLWAYS);

            LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

#ifdef DEBUG_VIS72_VI
            std::cout << "RegWrite  Register:"<< HWregister.getRegisterBusName()<< std::endl;
            std::cout << "RegWrite  Register:"<< addressNew << " Data:" << data << std::endl;
#endif //DEBUG_VIS72_VI

            HWregister.write (addressNew, data.GetScalarValue());
        }
    }

    void RegWrite(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& data)
    {
        RegWrite(UTL_GetInternalPinML(pins), address, data);
    }

    void dumpCBITRegisters( const PinML &pins )
    {
        struct DUMP_REGISTER
        {
            unsigned int regAddr;
            char regName[30];
        };
        
        DUMP_REGISTER registerArray[] = {
            { FPGA_STATUS,    "FPGA_STATUS"    },
            { SWITCH_CONTROL, "SWITCH_CONTROL" },
        };

        std::cout << "dumpCBITRegisters" << std::endl;
        SITE firstSite = ActiveSites.Begin().GetValue();    

        for( SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
        {
            for (PinMLIter PinItter = pins.Begin(); !PinItter.End(); ++PinItter)
            {
                std::cout << "    Pin: " << (*PinItter).GetText() << ", Site: " << sp.GetText() << std::endl;
                for (int i=0; i<(sizeof(registerArray)/sizeof(registerArray[0])); i++)
                {
                    IntM registerValueIntM = RegRead(*PinItter, IntS(registerArray[i].regAddr))[0];
                    TIME.Wait( 50e-6 ); /* wait for 50uS */
                    int registerValueInt = registerValueIntM[firstSite];

                    std::ostringstream descr1("        ");
                    descr1 << registerArray[i].regName;
                    descr1 << std::setw(31 - descr1.str().length()) << " ";
                    descr1 << std::hex << std::setfill('0');
                    descr1 << "(0x" << std::setw(4) << registerArray[i].regAddr << "):";
                    descr1 << "0x" << std::setw(8) << registerValueInt;
                    std::cout << descr1.str() << std::endl;
                }
            }
        }
        std::cout << "" << std::endl;
    }
#endif
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    PrintTestName();
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 2014, 0, 100))); // SQA DxV Fixture #2
    }
    else
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    } 
    UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());
}

//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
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

    PinML pins("pinGroup1");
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

/** @brief CBIT Open and Close HUT check.*/
TEST(OpenClose)
{
    OutputDecorator decorator("OpenClose");

    PinML VI_Pins("pinGroup1_VI");
    PinML CBIT_Pins("pinGroup1");
    FloatM1D results(VI_Pins.GetNumPins());
    
    VI.Connect(VI_Pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(VI_Pins, VI_MODE_REMOTE);
    VI.Gate(VI_Pins, VI_GATE_ON);
    
    VI.ForceV(VI_Pins, 0.0, 20.0);
    VI.SetMeasureIRange(VI_Pins, 5.0e-6);
    VI.SetBandwidthV(VI_Pins, VI_COMP_MIN_OVERSHOOT, 20e-9);
    VI.SetSamplesAverageCount(VI_Pins, 1024);
    
    VI.ForceV(VI_Pins, 0.5, 20.0);

    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(0.5e-6, results, 50.0e-7);
    VI.ClearMeasurements(VI_Pins);
    
    CBIT.Close(CBIT_Pins);
    CHECK_EQUAL(true, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(0x1, CBIT.GetUnsignedStatus(CBIT_Pins));
    VI.SetMeasureIRange(VI_Pins, 25.0e-3);
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(4.7e-3, results, 0.5e-3);
    VI.ClearMeasurements(VI_Pins);
    
    CBIT.Open(CBIT_Pins);
    CHECK_EQUAL(false, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(0x0, CBIT.GetUnsignedStatus(CBIT_Pins));
    VI.SetMeasureIRange(VI_Pins, 5.0e-6);
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(0.5e-6, results, 50.0e-7);
    VI.ClearMeasurements(VI_Pins);
    
    VI.ForceV(VI_Pins, 0.0);
    VI.Gate(VI_Pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(VI_Pins);
}

/** @brief CBIT Set HUT check.*/
TEST(Set)
{
    OutputDecorator decorator("Set");

    PinML VI_Pins("pinGroup1_VI");
    PinML CBIT_Pins("pinGroup1");
    FloatM1D results(VI_Pins.GetNumPins());
    FloatM1D expected(VI_Pins.GetNumPins());
    
    UnsignedM set_mask(CBIT_Pins.GetNumPins());
    BoolM set_mask_bool(CBIT_Pins.GetNumPins());
    
    VI.Connect(VI_Pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(VI_Pins, VI_MODE_REMOTE);
    VI.Gate(VI_Pins, VI_GATE_ON);
    
    VI.ForceV(VI_Pins, 0.0, 20.0);
    VI.SetMeasureIRange(VI_Pins, 5.0e-6);
    VI.SetBandwidthV(VI_Pins, VI_COMP_MIN_OVERSHOOT, 20e-9);
    VI.SetSamplesAverageCount(VI_Pins, 1024);
    
    VI.ForceV(VI_Pins, 0.5, 20.0);

    // START FROM ALL OFF
    expected = 0.5e-6;
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(0.5e-6, results, 50.0e-7);
    VI.ClearMeasurements(VI_Pins);
    
    // ALL ON
    set_mask = 0x1;
    set_mask_bool = true;
    expected = 4.7e-3;
    
    CBIT.Set(CBIT_Pins, set_mask);
    CHECK_EQUAL(set_mask_bool, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(set_mask, CBIT.GetUnsignedStatus(CBIT_Pins));
    VI.SetMeasureIRange(VI_Pins, 25.0e-3);
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(expected, results, 0.5e-3);
    VI.ClearMeasurements(VI_Pins);
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    // firstSite ON, (SITE)(firstSite+1) OFF
    set_mask[firstSite] = 0x1;
    set_mask[(SITE)(firstSite+1)] = 0x0;
    set_mask_bool[firstSite] = true;
    set_mask_bool[(SITE)(firstSite+1)] = false;
    expected[firstSite] = 4.7e-3;
    expected[(SITE)(firstSite+1)] = 0.5e-6;
    
    CBIT.Set(CBIT_Pins, set_mask);
    VI.SetMeasureIRange(VI_Pins, 25.0e-3);
    CHECK_EQUAL(set_mask_bool, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(set_mask, CBIT.GetUnsignedStatus(CBIT_Pins));
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(expected, results, 0.5e-3);
    VI.ClearMeasurements(VI_Pins);
    
    // firstSite OFF, (SITE)(firstSite+1) ON
    set_mask[firstSite] = 0x0;
    set_mask[(SITE)(firstSite+1)] = 0x1;
    set_mask_bool[firstSite] = false;
    set_mask_bool[(SITE)(firstSite+1)] = true;
    expected[firstSite] = 0.5e-6;
    expected[(SITE)(firstSite+1)] = 4.7e-3;
    
    CBIT.Set(CBIT_Pins, set_mask);
    CHECK_EQUAL(set_mask_bool, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(set_mask, CBIT.GetUnsignedStatus(CBIT_Pins));
    VI.SetMeasureIRange(VI_Pins, 25.0e-3);
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(expected, results, 0.5e-3);
    VI.ClearMeasurements(VI_Pins);
    
    // ALL OFF
    set_mask = 0x0;
    set_mask_bool = false;
    expected = 0.5e-6;
   
    CBIT.Set(CBIT_Pins, set_mask);
    CHECK_EQUAL(set_mask_bool, CBIT.GetBooleanStatus(CBIT_Pins));
    CHECK_EQUAL(set_mask, CBIT.GetUnsignedStatus(CBIT_Pins));
    VI.SetMeasureIRange(VI_Pins, 5.0e-6);
    
    TIME.Wait(100.0e-3);
    VI.MeasureIAverage(VI_Pins, results, 0.0);
    CHECK_CLOSE(expected, results, 50.0e-7);
    VI.ClearMeasurements(VI_Pins);
    
    VI.ForceV(VI_Pins, 0.0);
    VI.Gate(VI_Pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(VI_Pins);
}

/** @brief CBIT Open and Close with ActiveSite control.*/
TEST(OpenCloseWithSiteControl)
{
    OutputDecorator decorator("OpenCloseWithSiteControl");

    // Note: pin2, pin2_swapped, pin2_s1_shared and pin2_s2_shared are related by Adapterboard resource assignment
    // PinName         Site 1          Site 2
    // -------------   --------------  --------------
    // pin2            @Slot0.CBIT_46  @Slot0.CBIT_52
    // vipin2          @Slot0.VI_46    @Slot0.VI_52
    // pin2_s1_shared  @Slot0.CBIT_46  @Slot0.CBIT_46
    // pin2_s2_shared  @Slot0.CBIT_52  @Slot0.CBIT_52
    // pin2_swapped    @Slot0.CBIT_52  @Slot0.CBIT_46

    PinML CBIT_Pin2("pin2");
    PinML CBIT_Pin2_s1_shared("pin2_s1_shared");
    PinML CBIT_Pin2_s2_shared("pin2_s2_shared");
    PinML CBIT_Pin2_swapped("pin2_swapped");
    PinML CBIT_NonShared("pin3_NonShared+pin4_NonShared");
    const unsigned int CBIT_MASK        = 0x10;
    const unsigned int CBIT_CLOSE_Value = 0x10;
    const unsigned int CBIT_OPEN_Value  = 0x00;
    SITE firstSite = ActiveSites.Begin().GetValue();

    if ((ActiveSites.IsSiteEnabled(firstSite) == true) && (ActiveSites.IsSiteEnabled((SITE)(firstSite+1)) == true)) {
        Sites SaveSites = ActiveSites;
        // Testing pins with shared sites (across pin)
        // ActiveSites: 1, 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (across pin), ActiveSites: " << (int)firstSite<<", "<<(int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            // RunTime.SetActiveSites(SaveSites);
            // CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            // CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CBIT.Close(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_swapped, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_swapped, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 1
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (across pin), ActiveSites: " << (int)firstSite;
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites(firstSite);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), false);

            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CBIT.Open(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (across pin), ActiveSites: " << (int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites((SITE)(firstSite+1));
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), false);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CBIT.Open(CBIT_Pin2_swapped);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // Testing pins with shared sites (on same pin)
        // ActiveSites: 1, 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (on same pin), ActiveSites: " << (int)firstSite<<", "<<(int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites(SaveSites);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CBIT.Close(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CBIT.Open(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 1
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (on same pin), ActiveSites: " << (int)firstSite;
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites(firstSite);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), false);

            CBIT.Close(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CBIT.Open(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with shared sites (on same pin), ActiveSites: " << (int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites((SITE)(firstSite+1));
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), false);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CBIT.Close(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CBIT.Open(CBIT_Pin2_s1_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);

            CBIT.Close(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_Pin2_s2_shared);
            CHECK_REGISTER(CBIT_Pin2_s1_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
            CHECK_REGISTER(CBIT_Pin2_s2_shared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // Testing pins with non-shared sites
        // ActiveSites: 1, 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with non-shared sites, ActiveSites: " << (int)(firstSite)<<", "<<(int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites(SaveSites);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CBIT.Close(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 1
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with non-shared sites, ActiveSites: " << (int)(firstSite);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites(firstSite);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), true);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), false);

            CBIT.Close(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // ActiveSites: 2
        {
            std::ostringstream cmdStr;        
            cmdStr << "Testing pins with non-shared sites, ActiveSites: " << (int)(firstSite+1);
            decorator.PrintOutlined(cmdStr.str().c_str(), 70);
            RunTime.SetActiveSites((SITE)(firstSite+1));
            CHECK_EQUAL(ActiveSites.IsSiteEnabled(firstSite), false);
            CHECK_EQUAL(ActiveSites.IsSiteEnabled((SITE)(firstSite+1)), true);

            CBIT.Close(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_CLOSE_Value);
            CBIT.Open(CBIT_NonShared);
            CHECK_REGISTER(CBIT_NonShared, SWITCH_CONTROL, CBIT_MASK, 0, CBIT_OPEN_Value);
        }

        // Restore the saved sites (1, 2)
        RunTime.SetActiveSites(SaveSites);
    }
    else {
        std::ostringstream cmdStr;        
        cmdStr<<"Skipping TEST(OpenCloseWithSiteControl). Must have SITE_"<<(int)firstSite<<" and SITE_"<<(int)(firstSite+1)<<" active." << std::endl;
        std::cout << cmdStr.str();
        CHECK_EQUAL(true, false);   // Force fail of UT run
    }
}
