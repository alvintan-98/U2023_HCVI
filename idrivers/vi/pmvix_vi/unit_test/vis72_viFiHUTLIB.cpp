/*************************************************************************\
* (c) Copyright 2012-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Unit test Physical driver                                      *
* 2013-12-02 ADo                                                          *
\*************************************************************************/

//-----------------------------------------------------------------------------
// vis72_viFiHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the vi functionality vis72 driver for FI (Force Current).
// The test should run on a simulated vis72 board.
//
// This is a 2 site program.
//
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "vis72.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/UTLDriverSupport.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "unit_test/UnitTestDebug.h"

#include "PHX_VIS72.h"

#include <iostream>
#include <iomanip>
#include <math.h>
#include <sstream>
#include <fstream>
#include <numeric>
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;

#define TEST_LOADBOARD_CHECK 1
#define TEST_INSTRUMENT_INFO 1
#define TEST_GATE_DISABLE 1
#define TEST_CONNECT_VM 1
#define TEST_IF_RANGE_CHANGE 1
#define TEST_DPS_DISABLE 1
#define TEST_IFIM_CPU_TRIGGER 1
#define TEST_IFVM_CPU_TRIGGER 1
#define TEST_ALARMS_CHECK
#define TEST_ALARMS_PCL
#define TEST_VI_OPT_FIMI_NONGANGED 1
#define TEST_VI_OPT_FIMI_GANGED 1
#define TEST_VI_OPT_FIMV_NONGANGED 1
#define TEST_VI_OPT_FIMV_GANGED 1
#define TEST_VI_OPT_CHECK_AVERAGE 1
#define TEST_CFM_IFIM_CPU_TRIGGER 1
#define TEST_CFM_IFVM_CPU_TRIGGER 1

double const delayPerSample(18e-6);

inline double MEAS_DELAY(unsigned int os, unsigned int sample, unsigned int delay, unsigned int avg) 
{
    return ((((0x01<<os) * 5.04e-6) + (sample) * 0.96e-6) * (delay + 1 + avg) + 18.8e-6);
}
inline double MEAS_DELAY_DPS(unsigned int avg) 
{
    return MEAS_DELAY(DPS_OS, DPS_MEASURE_CONFIG_DEFAULT, (DPS_SETTLING_DELAY_DEFAULT&DPS_SETTLING_DELAY_DELAY), avg);
}
inline double MEAS_DELAY_PCL(unsigned int avg)
{
    return MEAS_DELAY(PCL_OS, PCL_MEASURE_CONFIG_DEFAULT, (PCL_SETTLING_DELAY_DEFAULT&PCL_SETTLING_DELAY_VAL), avg);
}
inline double MEAS_DELAY_PVM(unsigned int avg)
{
    return ((((PVM_SETTLING_DELAY_DEFAULT & PVM_SETTLING_DELAY_VAL) * 16) + avg + 1) * (4 + (PVM_MEASURE_CONFIG_DEFAULT & PVM_MEASURE_CONFIG_SAMPLE_PERIOD))*1e-6) + 18.4e-6;
}

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace 
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() 
    {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    const double MAX_VCLAMP(VIS72::VI::MAX_V_FI);     // +8.0 V
    const double CLOAD_20nF(20.0e-9);                 // 20 nF
}

UTL::IntM1D MaskIntM1D(UTL::IntM1D input, UTL::IntS mask)
{

    UTL::IntM1D result(input.GetSize());

    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
    {
        RWIntS1DIter resultIndex = result[*site].Begin();
        for (RIntS1DIter inputIndex = input[*site].Begin(); !inputIndex.End(); ++inputIndex)
        {
            *resultIndex = (*inputIndex)&mask;
            ++resultIndex;
        }
    }
    return result;
}

// it is not possible to convert to inline funcion because CHECK_EQUAL is also a macro.
#define CHECK_MASK(expected,actual,mask) CHECK_EQUAL(expected, MaskIntM1D(actual,mask))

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

UTL_SERIALIZE_CRITERIA Criteria;    //Criteria object
// Criteria IDs in the scope of the diag interface class:
enum CRITERIA_ID
{
    CRITERIA_ID_ALLWAYS
};

void RegWrite(const utl_IPinML& pins, const UTL::IntS& address, const UTL::IntS& data)
{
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

        HWregister.write (addressNew, data.GetScalarValue());
    }
}

void RegWrite(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& data)
{
    RegWrite(UTL_GetInternalPinML(pins), address, data);
}

#ifdef TEST_LOADBOARD_CHECK
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 2014, 0, 100))); // SQA DxV Fixture #2
    }
    else
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    }
    
    std::string adapterName("my_lb");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }
    Adapterboard active_ab = TestProg.GetActiveAdapterboard ();
    PinML all_ab_pins = active_ab.GetPinList();
    UT_DEBUG::displayPins(all_ab_pins);
}
#endif // TEST_LOADBOARD_CHECK

#ifdef TEST_INSTRUMENT_INFO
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

    PinML pins("pcl1");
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
#endif // TEST_INSTRUMENT_INFO

#ifdef TEST_GATE_DISABLE
TEST(GateDisable)
{
    //Test the gate disable funtion of the FW 
    printf("Start! TEST(GateDisable)\n");
    
    const char* pinGroups[] = {"dps1", "pcl1", "dps2", "pcl2", "dps4", "pcl4"};
    for (int gangIdx = 0; gangIdx < sizeof(pinGroups)/sizeof(pinGroups[0]); ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        if (MEASURE_EVENTS_COUNT_GATE_EN == (RegRead(pins, MEASURE_EVENTS_COUNT) & MEASURE_EVENTS_COUNT_GATE_EN))
        {
            // Alarm is set now Try to clear
            VI.InitializeMeasure(pins);
            CHECK_MASK(0, RegRead(pins, MEASURE_EVENTS_COUNT), MEASURE_EVENTS_COUNT_GATE_EN);
        }
        else
        {
            // Alarm is not set, set it and try to clear
            RegWrite (pins, MEASURE_EVENTS_COUNT, MEASURE_EVENTS_COUNT_GATE_EN);
            VI.InitializeMeasure(pins);
            CHECK_MASK(0, RegRead(pins, MEASURE_EVENTS_COUNT), MEASURE_EVENTS_COUNT_GATE_EN);
        }
    }
}
#endif //TEST_GATE_DISABLE

// Test the VM function. 
/* The Gang4 channels of the HUT board are used for this test. 
 * dpsVm is defined on the master channel and dpsTest on the first slave channel.
 * So the dpsTest pin is used to force a voltage which will be measured by dpsVM.
 */
#ifdef TEST_CONNECT_VM
TEST(ConnectVM)
{
    const double forceVMax = 2.5;
    const double resolution = forceVMax * 0.1;
    const double resolutionNotConnected = 50e-3; //50mV
    const int maxSteps = 5;
    const double loadResistor = 4.0;

    printf("Start! TEST(ConnectVM)\n");
    // run both on simulator and tester
    
    FloatM1D result;
    FloatM simValue = 0.0;
    // run both on simulator and tester
    
    PinML const pins("dpsVm");
    PinML const helpPins("dpsTest");
    UnsignedM1D res(pins.GetNumPins(), 0);

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    VI.Gate(pins + helpPins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins + helpPins);
    
    //Setup test pin
    VI.InitializeMeasure (pins);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(pins, 1);
    VI.SetSamplesAverageCount(pins, 4);
    FloatM delay(UTL_VOID);
    VI.SetMeasureDelay(pins, delay);
    CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
    
    //Setup test helpPins
    VI.InitializeMeasure (helpPins);
    VI.SetMeasureSamples(helpPins, 1);
    VI.SetSamplesAverageCount(helpPins, 4);
    VI.SetMeasureDelay(helpPins, delay);
    CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
    
    VI.SetMeasureVRange(pins, forceVMax);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);

    //Measure without help pin connected
    VI.ClearMeasurements(pins);
    VI.ReadMeasureCount(pins, res, 0);
    CHECK_EQUAL(0, res);
    VI.MeasureVAverage(pins, result, simValue);
    CHECK_CLOSE(0, result, resolution);

    //Connect help pin
    VI.SetMeasureIRange(helpPins, 1.0);
    VI.SetClampsI(helpPins, 1.0, -0.1);
    VI.SetMeasureVRange(helpPins, forceVMax);
    VI.ForceV(helpPins, 0, forceVMax);
    VI.Connect(helpPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(helpPins, VI_MODE_LOCAL);
    VI.Gate(helpPins, VI_GATE_ON);
    TIME.Wait(0.1);
    
    for (int iStep=0; iStep < maxSteps; ++iStep)
    {
        double forceVValue = forceVMax - ((forceVMax / (maxSteps - 1)) * iStep);
        double expVmValue = forceVValue;
        
        VI.ForceV(helpPins, forceVValue, forceVMax);
        TIME.Wait(0.1);
        
        //Measure with help pin connected and force 10V
        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, res, 0);
        CHECK_EQUAL(0, res);

        VI.MeasureVAverage(pins, result, simValue);
        CHECK_CLOSE(expVmValue, result, resolution);

        VI.MeasureVAverage(helpPins, result, simValue);
        CHECK_CLOSE(expVmValue, result, resolution);

        VI.MeasureIAverage(helpPins, result, simValue);
        CHECK_CLOSE(expVmValue/loadResistor, result, resolution/loadResistor);
    }

    //Disconnect help pin
    VI.Gate(helpPins, VI_GATE_OFF_HIZ);
    VI.Disconnect(helpPins);
    TIME.Wait(0.1);
    
    VI.Disconnect(pins);
    
    VI.ClearMeasurements(pins);
    VI.ReadMeasureCount(pins, res, 0);
    CHECK_EQUAL(0, res);
    VI.MeasureVAverage(pins, result, simValue);
    CHECK_CLOSE(0, result, resolution);

    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
    RegWrite(pins, EVENTS_SKIPPED, 0);
    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif // TEST_CONNECT_VM

#ifdef TEST_IF_RANGE_CHANGE
// Test the IF range change without disconnecting
TEST(IFRangeChange)
{
    printf("Start! TEST(IFRangeChange)\n");
    
    const int num_tests = 4;
    const double range_start[num_tests]  = {-200.0e-3, -1000.0e-3,  -200.0e-3, -200.0e-3};
    const double value_start[num_tests]  = { -10.0e-3,  -250.0e-3,   -10.0e-3,  -10.0e-3};
    const double range_end[num_tests]    = { 200.0e-3,   200.0e-3, -1000.0e-3,-1000.0e-3};
    const double value_end[num_tests]    = { 100.0e-3,   100.0e-3, -1000.0e-3, -300.0e-3};
    const double tollerance = 1.0e-12;
    
    const char* pinGroups[] = {"pcl1", "pcl2", "pcl4"};
    unsigned int const gangMultipliers[] = {1, 2, 4};

    for (unsigned int pinIndex=0; pinIndex<((sizeof(pinGroups))/(sizeof(pinGroups[0]))); ++pinIndex)
    {
        PinML pins = pinGroups[pinIndex];
        unsigned int gang = gangMultipliers[pinIndex];
        CHECK_EQUAL (((sizeof(pinGroups))/(sizeof(pinGroups[0]))),((sizeof(gangMultipliers))/(sizeof(gangMultipliers[0]))));
        CHECK( pins.Valid() );

        VI.Disconnect(pins);
        VI.ForceI(pins, value_start[0]*gang, range_start[0]*gang);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        for(int index = 0; index < num_tests; ++index)
        {
            for(int fi_method = 0; fi_method < 2; ++fi_method)
            {
                if(0 == fi_method)
                {
                    VI.ForceI(pins, value_start[index]*gang, range_start[index]*gang);
                }
                else
                {
                    VI.ForceI(pins, value_start[index]*gang);
                }

                CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
                CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
                CHECK_CLOSE(range_start[index]*gang, VI.GetForceIRange(pins), tollerance*gang);
                CHECK_CLOSE(value_start[index]*gang, VI.GetForceI(pins), tollerance*gang);

                if(0 == fi_method)
                {
                    VI.ForceI(pins, value_end[index]*gang, range_end[index]*gang);
                }
                else
                {
                    VI.ForceI(pins, value_end[index]*gang);
                }
                CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
                CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
                CHECK_CLOSE(range_end[index]*gang, VI.GetForceIRange(pins), tollerance*gang);
                CHECK_CLOSE(value_end[index]*gang, VI.GetForceI(pins), tollerance*gang);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pins);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_IF_RANGE_CHANGE

#ifdef TEST_DPS_DISABLE
// Test the IF range change without disconnecting
TEST(DPSDisable)
{
    printf("Start! TEST(DPSDisable)\n");
    
    const char* pclGroups[] = {"pcl1", "pcl2", "pcl4"};
    const char* dpsGroups[] = {"dps1", "dps2", "dps4"};
    unsigned int const gangMultipliers[] = {1, 2, 4};
    
    double pcl_forceI[]     = { -50.0e-3, -100.0e-3, -200.0e-3 };
    double dps_forceV[]     = { 0.5, 0.5, 0.5 };
    double res_value[]      = { 8.0, 2.0, 1.0 };
    
    const double pcl_range = -200.0e-3;
    const double pcl_minval = -10.0e-3;
    const double dps_range = 2.5;
    const double mi_tollerance = 10.0e-3;
    const double mv_tollerance = 50.0e-3;

    for (unsigned int pinIndex=0; pinIndex<((sizeof(pclGroups))/(sizeof(pclGroups[0]))); ++pinIndex)
    {
        PinML pcl_pins = pclGroups[pinIndex];
        PinML dps_pins = dpsGroups[pinIndex];
        FloatM1D measI(pcl_pins.GetNumPins());
        FloatM1D measV(pcl_pins.GetNumPins());
        
        const double dps_mi_expected = (dps_forceV[pinIndex] / res_value[pinIndex]) - pcl_forceI[pinIndex];
                
        unsigned int gang = gangMultipliers[pinIndex];
        CHECK_EQUAL (((sizeof(pclGroups))/(sizeof(pclGroups[0]))),((sizeof(gangMultipliers))/(sizeof(gangMultipliers[0]))));
        CHECK( pcl_pins.Valid() );
        CHECK( dps_pins.Valid() );
        
        VI.ConnectDZ(pcl_pins + dps_pins, VI_MODE_REMOTE);
        VI.Disconnect(pcl_pins + dps_pins);
        VI.Force(pcl_pins + dps_pins, VI_FORCE_V, 0.0, 20.0, 25.0e-3);
        
        VI.SetBandwidthV(pcl_pins, VI_COMP_MIN_OVERSHOOT, CLOAD_20nF);
        VI.SetBandwidthV(dps_pins, VI_COMP_MIN_OVERSHOOT, CLOAD_20nF);
        
        VI.SetAccuracy(pcl_pins, VI_ACCURACY_HIGH);
        VI.SetSamplesAverageCount(pcl_pins, 1);
        VI.SetMeasureSamples(pcl_pins, 1);
        VI.SetAccuracy(dps_pins, VI_ACCURACY_HIGH);
        VI.SetSamplesAverageCount(dps_pins, 1);
        VI.SetMeasureSamples(dps_pins, 1);
        
        VI.Gate(pcl_pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pcl_pins);
                
        VI.ForceI(pcl_pins, pcl_minval*gang, pcl_range);
        VI.Connect(dps_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(dps_pins, VI_GATE_ON);
        VI.Connect(pcl_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pcl_pins, VI_GATE_ON);
        
        VI.SetClampsI(dps_pins, 0.2*gang, -0.1*gang);
        VI.ForceI(pcl_pins, pcl_forceI[pinIndex], pcl_range);
        VI.ForceV(dps_pins, dps_forceV[pinIndex], dps_range);
        
        TIME.Wait(5.0e-3);
        
        VI.MeasureIAverage(pcl_pins, measI, pcl_forceI[pinIndex]);
        VI.MeasureVAverage(pcl_pins, measV, dps_forceV[pinIndex]);
        
        CHECK_CLOSE(pcl_forceI[pinIndex], measI, mi_tollerance*gang);
        CHECK_CLOSE(dps_forceV[pinIndex], measV, mv_tollerance);
        
        VI.MeasureIAverage(dps_pins, measI, pcl_forceI[pinIndex]);
        VI.MeasureVAverage(dps_pins, measV, dps_forceV[pinIndex]);
        
        CHECK_CLOSE(dps_mi_expected, measI, mi_tollerance*gang);
        CHECK_CLOSE(dps_forceV[pinIndex], measV, mv_tollerance);

        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pcl_pins));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(dps_pins));
        
        VI.Force(dps_pins, VI_FORCE_V, 0.0, 20.0, 25.0e-3);
        VI.ForceI(pcl_pins, pcl_minval*gang, pcl_range);
        
        VI.Gate(pcl_pins + dps_pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pcl_pins + dps_pins);

        VI.Wait(pcl_pins);
        CHECK_MASK( 0, RegRead(pcl_pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pcl_pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pcl_pins, ADC_EVENTS_SKIPPED));
        RegWrite(pcl_pins, EVENTS_SKIPPED, 0);
        RegWrite(pcl_pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pcl_pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(dps_pins);
        CHECK_MASK( 0, RegRead(dps_pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(dps_pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(dps_pins, ADC_EVENTS_SKIPPED));
        RegWrite(dps_pins, EVENTS_SKIPPED, 0);
        RegWrite(dps_pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(dps_pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}

#endif //TEST_DPS_DISABLE

#ifdef TEST_IFIM_CPU_TRIGGER

struct IFIM_CONFIG {
    const char*     pinPcl;
    double          configVPcl;       /**< output maxVoltage           */
    double          configIPcl;       /**< output maxCurrent           */
    const char*     pinDps;
    double          configVDps;       /**< output maxVoltage           */
    double          configIDps;       /**< output maxCurrent           */
    double          resistorVal;      /* resistor value */
    double          forceV;
    double          forceI[3];
};

// Test the Measure Rountines: force current and measure current with CPU trigger
TEST(IFIMCpuTrigger)
{
    printf("Start! TEST(IFIMCpuTrigger)\n");
    // run both on simulator and tester
    
    IFIM_CONFIG vectors[] = {
        //pinPcl  VPcl  IPcl pinDps  VDps  IDps  R    FV     FI_1   FI_2    FI_3
        {"pcl1",  2.5, -1  , "dps1",  2.5,  1.0, 8,  2.0, { -0.1 , -0.35 , -0.6  }}, //Q4hi
        {"pcl1",  8  , -0.2, "dps1",  6.0,  0.5, 8,  3.0, { -0.01, -0.05 , -0.1  }}, //Q4Lo
        {"pcl1", -2.5,  0.2, "dps1", -2.5, -0.1, 8, -0.4, {  0.01,  0.025,  0.05 }}, //Q2
        {"pcl2",  2.5, -2  , "dps2",  2.5,  4.0, 2,  2.5, { -0.2 , -1.00 , -2.0  }}, //Q4hi
        {"pcl2",  8  , -0.4, "dps2",  6.0,  2.0, 2,  3.2, { -0.02, -0.10 , -0.4  }}, //Q4Lo
        {"pcl2", -2.5,  0.4, "dps2", -2.5, -0.4, 2, -0.4, {  0.02,  0.05 ,  0.2  }}, //Q2
        {"pcl4",  2.5, -4  , "dps4",  2.5,  4.0, 1,  2.0, { -0.4 , -1.40 , -2.0  }}, //Q4hi
        {"pcl4",  8  , -0.8, "dps4",  6.0,  2.0, 1,  1.6, { -0.04, -0.20 , -0.4  }}, //Q4Lo
        {"pcl4", -2.5,  0.8, "dps4", -2.5, -0.4, 1, -0.2, {  0.04,  0.10 ,  0.20 }}, //Q2
    };

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2};
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    int const samplesAverageCount(16);

    VI.SetTimeout(0.02); // 20 msec
    CHECK_EQUAL(0.020, VI.GetTimeout());

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);
        
        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;
        
        VI.InitializeMeasure(pinsDps);
        VI.InitializeMeasure(pinsPcl);
        VI.ClearMeasurements(pinsDps);
        VI.ClearMeasurements(pinsPcl);

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);

        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);

        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        VI.InitializeMeasure(pinsDps);
        VI.SetSamplesAverageCount(pinsPcl, samplesAverageCount);
        VI.SetMeasureSamples(pinsPcl, 1);
        VI.SetSamplesAverageCount(pinsDps, samplesAverageCount);
        VI.SetMeasureSamples(pinsDps, 1);
        
        FloatM delay(UTL_VOID);
        VI.SetMeasureDelay(pinsDps, delay);
        
        CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pinsDps));
        
        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV);

        TIME.Wait(0.1); //Wait for 0.1 sec

        //Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolution);

        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        VI.InitializeMeasure(pinsPcl);

        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        
        for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx)
        {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) 
            {
                double const iForce(vectors[vectorIdx].forceI[forceIdx]);
                double const ifRange(vectors[vectorIdx].configIPcl);
                double const imRange(iForce);
                // Clamp/Force setup
                CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
                VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
                TIME.Wait(100e-6); // Wait for 100 usec to settle

                double const expectedVal(isSim() ? 0.0 : iForce);
                double const resolution((expectedVal>0) ? (expectedVal * 0.1) : (expectedVal * -0.1)); // 10% of expected value

                CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
                VI.ReadAlarms(pinsDps);
                CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps));

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) 
                {
                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
                    {
                        VI.ClearMeasurements(pinsPcl);
                        VI.SetSamplesAverageCount(pinsPcl, samplesAverageCount);
                        // start measure
                        VI.StartMeasure(
                            pinsPcl,
                            VI_MEASURE_I,
                            measModes[modeIdx],
                            imRange,
                            measSamples[sampleIdx],
                            600e-6);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureAverage(pinsPcl, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);

#if 0
                            std::cout << "TEST(IFIMCpuTrigger)"
                                      << " pinsPcl " << pinsPcl
                                      << " pinsDps " << pinsDps
                                      << " resistorVal " << vectors[vectorIdx].resistorVal
                                      << " configVPcl " << vectors[vectorIdx].configVPcl
                                      << " configIPcl " << vectors[vectorIdx].configIPcl
                                      << " configVDps " << vectors[vectorIdx].configVDps
                                      << " configIDps " << vectors[vectorIdx].configIDps
                                      << " expectedIwithoutPcl " << expectedIwithoutPcl
                                      << " pinsDps forceV " << vectors[vectorIdx].forceV
                                      << " pinsDps measureI " << M2DResults
                                      << " measMethod " << measMethods[methodIdx]
                                      << " iForce " << iForce
                                      << " ifRange " << ifRange
                                      << " imRange " << imRange
                                      << " pinsPcl exp I avg " << expectedVal
                                      << " pinsPcl meas I avg " <<  Results
                                      << std::endl;
#endif
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        //Check current on dps
                        VI.ClearMeasurements(pinsDps);
                        VI.SetSamplesAverageCount(pinsDps, samplesAverageCount);
                        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                        CHECK_EQUAL(false, VI.Wait(pinsDps));
                        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));

                        // read measure
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
                        double const expectedI(isSim() ? 0.0 : (expectedIwithoutPcl - iForce));
                        double const resolution((expectedI > 0) ? (expectedI * 0.15) : (expectedI * -0.15)); // 15% of expected value
                        CHECK_CLOSE(expectedI, M2DResults, resolution);

                        VI.ClearMeasurements(pinsPcl);
                        // start auto measure
                        VI.StartMeasure(pinsPcl, VI_MEASURE_I, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureAverage(pinsPcl, Results,  utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results , resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        // change measure samples
                        VI.SetMeasureSamples(pinsPcl, measSamplesChange[sampleIdx]);
                        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pinsPcl));

                        // start and read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.MeasureIAverage(pinsPcl, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.MeasureISamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults , resolution);
                        }
                        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
                        
                    }
                }
            }
        }
        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_IFIM_CPU_TRIGGER

#ifdef TEST_IFVM_CPU_TRIGGER
// Test the Measure Rountines: force current and measure voltage with CPU trigger

struct IFVM_CONFIG {
    const char*     pinPcl;
    double          configVPcl;       /**< output maxVoltage           */
    double          configIPcl;       /**< output maxCurrent           */
    const char*     pinDps;
    double          configVDps;       /**< output maxVoltage           */
    double          configIDps;       /**< output maxCurrent           */
    double          resistorVal;      /* resistor value */
    double          forceV;
    double          forceI[3];
    double          vmRanges[3];
    double          expVoltageDrop[3];
};

TEST(IFVMCpuTrigger)
{
    printf("Start! TEST(IFVMCpuTrigger)\n");
    // run both on simulator and tester

    IFVM_CONFIG vectors[] = 
    {
        {"pcl1",2.5,-1,"dps1",2.5,1.0, 8, 2.0, {-0.1, -0.35, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl1",8,-0.2,"dps1",6.0,0.5, 8, 3.0, {-0.01, -0.05, -0.1}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl1",-2.5,0.2,"dps1",-2.5,-0.1, 8, -0.4, {0.01, 0.025, 0.05}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pcl2",2.5,-2,"dps2",2.5,4.0, 2, 2.5, {-0.2, -1.00, -2.0}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl2",8,-0.4,"dps2",6.0,2.0, 2, 3.2, {-0.02, -0.10, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl2",-2.5,0.4,"dps2",-2.5,-0.4, 2, -0.4, {0.02, 0.05, 0.2}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pcl4",2.5,-4,"dps4",2.5,4.0, 1, 2.5, {-0.4, -1.40, -1.6}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl4",8,-0.8,"dps4",6.0,2.0, 1, 1.6, {-0.04, -0.20, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl4",-2.5,0.8,"dps4",-2.5,-0.4, 1, -0.4, {0.04, 0.10, 0.20}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
    };

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };

    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    
    VI.SetTimeout(0.02); // 20 msec
    CHECK_EQUAL(0.02, VI.GetTimeout());

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM1D ResultsMv;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);
        
        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);

        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        VI.InitializeMeasure(pinsDps);
        FloatM delay(UTL_VOID);
        VI.SetMeasureDelay(pinsDps, delay);
        CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pinsDps));

        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV);

        TIME.Wait(0.1); //Wait for 0.1 sec

        //Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolution);

        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        VI.InitializeMeasure(pinsPcl);

        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) 
        {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) 
            {
                double const iForce(vectors[vectorIdx].forceI[forceIdx]);
                double const ifRange(vectors[vectorIdx].configIPcl);
                // Clamp/Force setup
                VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
                double const expectedValDps(isSim() ? 0.0 : vectors[vectorIdx].forceV); // resistor based non-gang/gang
                double const expectedValPcl(isSim() ? 0.0 : (vectors[vectorIdx].forceV - vectors[vectorIdx].expVoltageDrop[forceIdx]) /*+ vectors[vectorIdx].forceI[forceIdx] * (PATH_RESISTANCE/vectors[vectorIdx].gang)*/); // resistor based non-gang/gang
                double const resolution((expectedValDps>0) ? (expectedValDps * 0.1) : (expectedValDps * -0.1)); // 10% of expected value
                
                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) 
                {
                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
                    {
                        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
                        VI.ClearMeasurements(pinsPcl);
                        // start measure
                        VI.StartMeasure(
                            pinsPcl,
                            VI_MEASURE_V,
                            measModes[modeIdx],
                            vectors[vectorIdx].vmRanges[forceIdx],
                            measSamples[sampleIdx],
                            1200e-6);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));
                        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureAverage(pinsPcl, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, Results, resolution);

#if 0
                            std::cout << "TEST(IFVMCpuTrigger)"
                                      << " pinsPcl " << pinsPcl
                                      << " pinsDps " << pinsDps
                                      << " resistorVal " << vectors[vectorIdx].resistorVal
                                      << " configVPcl " << vectors[vectorIdx].configVPcl
                                      << " configIPcl " << vectors[vectorIdx].configIPcl
                                      << " configVDps " << vectors[vectorIdx].configVDps
                                      << " configIDps " << vectors[vectorIdx].configIDps
                                      << " expectedIwithoutPcl " << expectedIwithoutPcl
                                      << " pinsDps forceV " << vectors[vectorIdx].forceV
                                      << " pinsDps measureI " << M2DResults
                                      << " measMethod " << measMethods[methodIdx]
                                      << " iForce " << iForce
                                      << " ifRange " << ifRange
                                      << " vmRange " << vectors[vectorIdx].vmRanges[forceIdx]
                                      << " pinsPcl exp V avg " << expectedValPcl
                                      << " pinsPcl meas V avg " <<  Results
                                      << std::endl;
#endif
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedValPcl, M2DResults, resolution);
                        }
                        
                        //Do MV measurement on DPS
                        VI.ClearMeasurements(pinsDps);
                        VI.StartMeasure(pinsDps, VI_MEASURE_V, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pinsDps));
                        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));

                        // In case of DPS1 and high current take higher resolution because 
                        // sense of DPS site 1 is not connected
                        double const resolutionDps = ((0==vectorIdx)&&(2==forceIdx)) ? (resolution * 1.5) : resolution;

                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureAverage(pinsDps, ResultsMv, utlVoidM1D);
                            CHECK_CLOSE(expectedValDps, ResultsMv, resolutionDps);
                        }
                        else 
                        {
                            // read measure on DPS
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
                            FloatM2D M2DResultsMv;
                            VI.ReadMeasureSamples(pinsDps, M2DResultsMv, utlVoidM2D);
                            CHECK_CLOSE(expectedValDps, M2DResultsMv, resolutionDps);
                        }

                        VI.ClearMeasurements(pinsPcl);
                        // start auto measure
                        VI.StartMeasure(pinsPcl, VI_MEASURE_V, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));
                        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureAverage(pinsPcl, Results,  utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, Results , resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedValPcl, M2DResults, resolution);
                        }

                        // change measure samples
                        VI.SetMeasureSamples(pinsPcl, measSamplesChange[sampleIdx]);
                        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pinsPcl));

                        // start and read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            VI.MeasureVAverage(pinsPcl, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, Results, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.MeasureVSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedValPcl, M2DResults , resolution);
                        }
                        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
                    }
                }
            }
        }
        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_LOCAL);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_LOCAL);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_IFVM_CPU_TRIGGER

struct ALARMS_CONFIG {
    const char*     pinPcl;
    double          configVPcl;       /**< output maxVoltage           */
    double          configIPcl;       /**< output maxCurrent           */
    const char*     pinDps;
    double          configVDps;       /**< output maxVoltage           */
    double          configIDps;       /**< output maxCurrent           */
    double          resistorVal;      /* resistor value */
    double          forceV;
    double          forceI;
    int             gangPcl;
    int             gangDps;
};

#ifdef TEST_ALARMS_CHECK
/* If no readAlarms is done, the end of test event should generate an error message
 */
TEST(AlarmsCheck)
{
    printf("Start! TEST(AlarmsCheck)\n");
    
    // execute End of test to see if there are turned off channels
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    
    ALARMS_CONFIG vectors[] = {
        {"pcl1",2.5,-1,"dps1", 6.0, 0.5, 8, 2.0, -0.1, 1, 1}, //Q4hi
        {"pcl2",2.5,-2,"dps2", 6.0, 2.0, 2, 2.0, -0.2, 2, 4}, //Q4hi
    };
    // Its only possible to test above modes.
    // Q4lo not possible because we cant reach 8V (due to the current in the load resistor)
    // Q2 not possible because we cant for less than -2.5V
    // Q4hi Gang4 not possible because we cant reach 2.5V with dpsGang 4(due to the current in the load resistor)

    const VI_MEASURE_MODE MeasureMode[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    const double InvalidValues[] = {UTL_FAIL_VALUE, 0, 1e+10};
    const VI_ACCURACY_MODE AccModes[] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW};
    const double ForceValue = 5.0;
    const double clampI = 0.340;
    const double MeasureRanges[] = {6.0, 10.0};
    const int numberOfSamples = 1;

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        CHECK_EQUAL(true, pinsDps.Valid());
        CHECK_EQUAL(true, pinsPcl.Valid());

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM1D ResultsMv;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);

        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);

        VI.InitializeMeasure(pinsDps);
        VI.InitializeMeasure(pinsPcl);
        
        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        VI.ForceV(pinsDps, 0, vectors[vectorIdx].configVDps);
        VI.SetClampsI(pinsDps, (0.5 * vectors[vectorIdx].gangDps), (-0.1 * vectors[vectorIdx].gangDps));
        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV, vectors[vectorIdx].configVDps);
        TIME.Wait(0.1); //Wait for 0.1 sec
        
        //Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolution);
        
        VI.ForceI(pinsPcl, -0.020 * vectors[vectorIdx].gangPcl, vectors[vectorIdx].configIPcl);
        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        // execute End of test to see if there are turned off channels
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

        VI.ForceV(pinsDps, 3.2 ,vectors[vectorIdx].configVDps);

        std::cout << "Row below should contain an error message" << std::endl;
        // execute End of test to see if there are turned off channels
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
        std::cout << "Row above should contain an error message" << std::endl;

        double const iForce(-0.1 * vectors[vectorIdx].gangPcl);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_LOCAL);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_LOCAL);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_ALARMS_CHECK


#ifdef TEST_ALARMS_PCL
// Test the readAlarms function for the FI
TEST(AlarmsPcl)
{
    printf("Start! TEST(AlarmsPcl)\n");
    
    ALARMS_CONFIG vectors[] = {
        {"pcl1",2.5,-1,"dps1", 6.0, 0.5, 8, 2.0, -0.1, 1, 1}, //Q4hi
        {"pcl2",2.5,-2,"dps2", 6.0, 2.0, 2, 2.0, -0.2, 2, 4}, //Q4hi
    };
    // Its only possible to test above modes.
    // Q4lo not possible because we cant reach 8V (due to the current in the load resistor)
    // Q2 not possible because we cant for less than -2.5V
    // Q4hi Gang4 not possible because we cant reach 2.5V with dpsGang 4(due to the current in the load resistor)

    const VI_MEASURE_MODE MeasureMode[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    const double InvalidValues[] = {UTL_FAIL_VALUE, 0, 1e+10};
    const VI_ACCURACY_MODE AccModes[] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW};
    const double ForceValue = 5.0;
    const double clampI = 0.340;
    const double MeasureRanges[] = {6.0, 10.0};
    const int numberOfSamples = 1;

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        CHECK_EQUAL(true, pinsDps.Valid());
        CHECK_EQUAL(true, pinsPcl.Valid());
        VI.ReadAlarms(pinsDps); // Clear alarms
        VI.ReadAlarms(pinsPcl);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM1D ResultsMv;

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);

        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);
        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);

        VI.InitializeMeasure(pinsDps);
        VI.InitializeMeasure(pinsPcl);
        
        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        VI.ForceV(pinsDps, 0, vectors[vectorIdx].configVDps);
        VI.SetClampsI(pinsDps, (0.5 * vectors[vectorIdx].gangDps), (-0.1 * vectors[vectorIdx].gangDps));
        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV, vectors[vectorIdx].configVDps);
        TIME.Wait(0.1); //Wait for 0.1 sec
        
        VI.ReadAlarms(pinsDps); // Clear alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        //Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolution);
        
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        /* First test. DPS inside PCL range
         * Force minimal current, so no alarms
         */
        double forceImin(-0.020 * vectors[vectorIdx].gangPcl);
        VI.ForceI(pinsPcl, forceImin , vectors[vectorIdx].configIPcl);
        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        VI.ReadAlarms(pinsDps); // Maybe there was a spike.There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no standing alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        const double expI = (vectors[vectorIdx].forceV / vectors[vectorIdx].resistorVal);
        
        VI.MeasureVAverage(pinsDps, ResultsMv, 0.0);
        CHECK_CLOSE(vectors[vectorIdx].forceV, ResultsMv, vectors[vectorIdx].forceV*0.05);
        VI.MeasureIAverage(pinsDps, Results, 0.0);
        CHECK_CLOSE((expI - forceImin), Results, expI*0.05);
        VI.MeasureVAverage(pinsPcl, ResultsMv, 0.0);
        CHECK_CLOSE(vectors[vectorIdx].forceV, ResultsMv, vectors[vectorIdx].forceV*0.05);
        VI.MeasureIAverage(pinsPcl, Results, 0.0);
        CHECK_CLOSE(forceImin, Results, fabs(forceImin*0.05));
        CHECK_MASK(VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE | PCL_CONNECT_CONNECT | PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_SNS | PCL_CONNECT_ENABLE, RegRead(pinsPcl, PCL_CONNECT), 0x003F);
        CHECK_EQUAL(0, RegRead(pinsPcl, PCL_STATUS));
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinsPcl));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinsPcl));
        
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

        /* Second test. DPS inside PCL range
         * Force more current, so no alarms
         */
        VI.ForceI(pinsPcl, vectors[vectorIdx].forceI, vectors[vectorIdx].configIPcl);
        VI.ReadAlarms(pinsDps); // Maybe there was a spike.There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no standing alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
        
        VI.MeasureVAverage(pinsDps, ResultsMv, 0.0);
        CHECK_CLOSE(vectors[vectorIdx].forceV, ResultsMv, vectors[vectorIdx].forceV*0.05);
        VI.MeasureIAverage(pinsDps, Results, 0.0);
        CHECK_CLOSE((expI - vectors[vectorIdx].forceI), Results, expI*0.05);
        VI.MeasureVAverage(pinsPcl, ResultsMv, 0.0);
        CHECK_CLOSE(vectors[vectorIdx].forceV, ResultsMv, vectors[vectorIdx].forceV*0.05);
        VI.MeasureIAverage(pinsPcl, Results, 0.0);
        CHECK_CLOSE(vectors[vectorIdx].forceI, Results, fabs(vectors[vectorIdx].forceI*0.05));
        CHECK_MASK(VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE | PCL_CONNECT_CONNECT | PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_SNS | PCL_CONNECT_ENABLE, RegRead(pinsPcl, PCL_CONNECT), 0x003F);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinsPcl));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinsPcl));
        CHECK_EQUAL(0, RegRead(pinsPcl, PCL_STATUS)); 

        /* Third test. DPS outside PCL range (Introduce PCL Clamp)
         * Force more current, so no alarms
         */
        double forceVoutOfPcl(3.2);
        double expIoutOfPcl(forceVoutOfPcl/vectors[vectorIdx].resistorVal);
        VI.ForceV(pinsDps, forceVoutOfPcl ,vectors[vectorIdx].configVDps);
        VI.ReadAlarms(pinsDps); // Maybe there was a spike.There should be no alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps)); // There should be no standing alarm
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps));
        CHECK_EQUAL(VI_ALARM_CLAMP | VI_ALARM_GATE, VI.ReadAlarms(pinsPcl));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl)); // PCL is turned off, so no alarm anymore
        
        VI.MeasureVAverage(pinsDps, ResultsMv, 0.0);
        CHECK_CLOSE(forceVoutOfPcl, ResultsMv, forceVoutOfPcl*0.05);
        VI.MeasureIAverage(pinsDps, Results, 0.0);
        CHECK_CLOSE(expIoutOfPcl, Results, expIoutOfPcl*0.05);
        VI.MeasureVAverage(pinsPcl, ResultsMv, 0.0);
        CHECK_CLOSE(forceVoutOfPcl, ResultsMv, forceVoutOfPcl*0.05);
        VI.MeasureIAverage(pinsPcl, Results, 0.0);
        CHECK_CLOSE(0, Results, fabs(forceImin*0.05));
        TIME.Wait(0.01); // wait 10ms
        CHECK_EQUAL(0x00, RegRead(pinsPcl, PCL_CONNECT));
        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pinsPcl));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinsPcl));
        //SPR158783. removed following line due to it being a floating line once disconnected
        //CHECK_EQUAL(PCL_STATUS_PCL_OLVD_LEV, RegRead(pinsPcl, PCL_STATUS) & PCL_STATUS_PCL_OLVD_LEV); 
        CHECK_EQUAL(FPGA_STATUS_DPS_ALM, RegRead(pinsPcl, FPGA_STATUS) & FPGA_STATUS_DPS_ALM); 

        double const iForce(-0.1 * vectors[vectorIdx].gangPcl);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_LOCAL);

        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_LOCAL);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_ALARMS_DPS 

namespace {

  //--------------------------------------------------------------------------
  std::string TestName(const std::string& prettyFunction)
  {
      size_t colons = prettyFunction.find("::");
      if (colons == std::string::npos)
          return "::";
      size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
      size_t end = colons - begin;
      return prettyFunction.substr(begin, end);
  }

  //--------------------------------------------------------------------------
  class TestMsg 
  {
  private:
      const std::string _test;

  public:
      TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
          std::cout << "Start! TEST(" << _test << ")" << std::endl;
      }
  };

  //--------------------------------------------------------------------------
  class CoutPrecision
  {
  private:
      std::streamsize oldPrec;
  public:

      CoutPrecision(int newPrec)
      {
          oldPrec = std::cout.precision(); // Save precision
          std::cout.precision(newPrec);
      }

      ~CoutPrecision()
      {
          std::cout.precision(oldPrec);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT
  {
  private:
      // Class controls these private members
      LTXC::Cosmos::CpuTickTime StartTime;
      std::vector<FloatM1D> M1DResults;
      std::vector<double> ElapsedTimes;
      unsigned int Count;

  public:
      // Public definitions
      enum VI_OPT_TEST  { 
          VI_OPT_TEST_NONE, 
          VI_OPT_TEST_ATOMIC, 
          VI_OPT_TEST_DCTEST_SCALAR, 
          VI_OPT_TEST_DCTEST_NONSCALAR
      };

      std::vector<std::string> VI_OPT_TEST_NAMES = { 
          "VI_OPT_TEST_NONE", 
          "VI_OPT_TEST_ATOMIC", 
          "VI_OPT_TEST_DCTEST_SCALAR",
          "VI_OPT_TEST_DCTEST_NONSCALAR"
      };

      typedef std::pair<VI_OPT_TEST, double> TestTime;

      // Caller TEST(TestName) sets these public members
      std::string         TestName;
      VI_OPT_TEST         TestType;
      PinML               PinsPcl;
      PinML               PinsDps;
      double              PinsDpsForceV;
      double              ConfigVPcl;
      double              ConfigIPcl;
      double              ConfigVDps;
      double              ConfigIDps;
      VI_FORCE_TYPE       ForceType;
      double              ForceValue;
      double              ForceRange;
      double              ClampMaxValue;
      double              ClampMinValue;
      VI_MEASURE_TYPE     MeasureType;
      double              MeasureRange;
      unsigned int        Samples;
      double              SettlingDelay;
      double              ExpectedValue;
      double              Tolerance;
      VI_CONNECT_SEQUENCE Sequence;

      // Class sets these public members
      unsigned int        LoopCount;
      unsigned int        ThrowAwayCount;
      bool                IsDebug;

      //----------------------------------------------------------------------
      // The following are called by TEST(TestName)
      //----------------------------------------------------------------------

      // Constructor
      VI_OPT(std::string testName, PinML pinsPcl, PinML pinsDps,
             double pinsDpsForceV, double configVPcl, double configIPcl, double configVDps, double configIDps,
             VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMaxValue, double clampMinValue, 
             VI_MEASURE_TYPE measureType,double measureRange, unsigned samples, double settlingDelay, 
             double expectedValue, double tolerance, VI_CONNECT_SEQUENCE sequence) 
          :
          TestName(testName), TestType(VI_OPT_TEST_NONE),
          PinsPcl(pinsPcl), PinsDps(pinsDps), 
          PinsDpsForceV(pinsDpsForceV), ConfigVPcl(configVPcl), ConfigIPcl(configIPcl), ConfigVDps(configVDps), ConfigIDps(configIDps),
          ForceType(forceType), ForceValue(forceValue), ForceRange(forceRange),
          ClampMaxValue(clampMaxValue), ClampMinValue(clampMinValue), MeasureType(measureType),
          MeasureRange(measureRange), Samples(samples), SettlingDelay(settlingDelay), 
          ExpectedValue(expectedValue), Tolerance(tolerance), Sequence(sequence),
          Count(0), LoopCount(9), ThrowAwayCount(2)
      {
          IsDebug = !!::getenv("VI_OPT_DEBUG");
          M1DResults.resize(LoopCount);
          ElapsedTimes.resize(LoopCount);
          // Workaround. See SPR174484 "PMVIx: VI.Initialize and VI.InitializeMeasure do not initialize samples average count"
          VI.SetSamplesAverageCount(pinsPcl, 1);
          VI.SetSamplesAverageCount(pinsDps, 1);
          if(isSim())
              ExpectedValue = 0;
      }

      // Destructor
      ~VI_OPT() {}

      // Get a reference to test result container
      FloatM1D &GetResultsContainer(unsigned int count)
      {
          assert(count < LoopCount);
          return M1DResults[count];
      }

      // Start timer after untimed test initialization
      void StartTimer()
      {
          if(IsDebug) std::cout << "----------- StartTimer()" << std::endl;
          LTXC::Cosmos::CpuTickTime startTime;
          StartTime = startTime;
      }

      // Stop timer after timed test execution
      void StopTimer()
      {
          assert(Count < LoopCount);
          ElapsedTimes[Count] = LTXC::Cosmos::CpuTickTime().time(StartTime);
          if(IsDebug) std::cout << "----------- StopTimer() ElapsedTime " << ElapsedTimes[Count] << std::endl;
          ++Count;
      }

      // Display for debug
      void Display()
      {
          if(!IsDebug) return;

          std::cout << "VI_OPT::Display"
                    << " TestName " << TestName
                    << " TestType " << VI_OPT_TEST_NAMES[TestType]
                    << " PinsPcl " << PinsPcl
                    << " PinsDps " << PinsDps
                    << " PinsDpsForceV " << PinsDpsForceV
                    << " ConfigVPcl " << ConfigVPcl
                    << " ConfigIPcl " << ConfigIPcl
                    << " ConfigVDps " << ConfigVDps
                    << " ConfigIDps " << ConfigIDps
                    << " ForceType " << ForceType
                    << " ForceValue " << ForceValue
                    << " ForceRange " << ForceRange
                    << " ClampMaxValue " << ClampMaxValue
                    << " ClampMinValue " << ClampMinValue
                    << " MeasureType " << MeasureType
                    << " MeasureRange " << MeasureRange
                    << " Samples " << Samples
                    << " SettlingDelay " << SettlingDelay
                    << " ExpectedValue " << ExpectedValue
                    << " Tolerance " << Tolerance
                    << " Sequence " << Sequence
                    << " LoopCount " << LoopCount
                    << " ThrowAwayCount " << ThrowAwayCount
                    << std::endl;
      }

      //----------------------------------------------------------------------
      // The following are called by VI_OPT_Checker
      //----------------------------------------------------------------------

      // Clear results between VI_OPT_TEST calls
      void Clear()
      {
          M1DResults.clear();
          M1DResults.resize(LoopCount);
          ElapsedTimes.clear();
          ElapsedTimes.resize(LoopCount);
          Count = 0;
      }

      // 1. Compute adjusted elapsed times after throwing away ThrowAwayCount measurements
      // 2. Compute average and standard deviation of the non-thrown-away adjusted elapsed times (for debug only)
      // 3. Compute median of the non-thrown-away adjusted elapsed times as testTime return value
      void Check(TestTime &testTime)
      {
          assert(TestType != VI_OPT_TEST_NONE);

          if(IsDebug) std::cout << "  VI_OPT::Check() TestName \"" << TestName << "\" TestType " << VI_OPT_TEST_NAMES[TestType] << std::endl;

          double AdjustedElapsedTimesAverage, AdjustedElapsedTimesMedian, AdjustedElapsedTimesStDev;
          std::vector<double> AdjustedElapsedTimes;

          CoutPrecision cop(3);
          for(int i(0); i < Count; ++i) {
              bool throwAway(i < ThrowAwayCount);
              double AdjustedElapsedTime = ElapsedTimes[i] - SettlingDelay;
              if(IsDebug) {
                  M1DResults[i].SetUnits("");
                  std::cout << "    Loop " << i
                            << std::scientific // sticky
                            << " ElapsedTime = " << ElapsedTimes[i]
                            << " AdjustedElapsedTime = " << AdjustedElapsedTime
                            << (throwAway ? " Throwing away results" : " Using results        ")
                            << " M1DResults = " << M1DResults[i]
                            << std::endl;

                  std::cout.unsetf(std::ios_base::floatfield);
              }

              if(throwAway)
                  continue;

              AdjustedElapsedTimes.push_back(AdjustedElapsedTime);
          }
          assert(AdjustedElapsedTimes.size() > 1);

          double sum = std::accumulate(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), 0.0);
          AdjustedElapsedTimesAverage = sum / AdjustedElapsedTimes.size();
          std::vector<double> diff(AdjustedElapsedTimes.size());
          std::transform(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), diff.begin(), std::bind2nd(std::minus<double>(), AdjustedElapsedTimesAverage));
          double sq_sum = std::inner_product(diff.begin(), diff.end(), diff.begin(), 0.0);
          AdjustedElapsedTimesStDev = std::sqrt(sq_sum / (AdjustedElapsedTimes.size()-1)); // Uses Bessel's correction (denominator = (n-1) instead of n) to match Excel StDev
          AdjustedElapsedTimesMedian = FindMedian(AdjustedElapsedTimes);

          if(IsDebug) {
              std::cout
                  << std::scientific  // sticky
                  << "    " << TestName << " AdjustedElapsedTimesAverage = " << AdjustedElapsedTimesAverage << std::endl
                  << "    " << TestName << " AdjustedElapsedTimesMedian  = " << AdjustedElapsedTimesMedian << std::endl
                  << "    " << TestName << " AdjustedElapsedTimesStDev   = " << AdjustedElapsedTimesStDev << std::endl
                  << std::endl;

              std::cout.unsetf(std::ios_base::floatfield);
          }

          testTime.first  = TestType;
          testTime.second = AdjustedElapsedTimesMedian;
      }

  private:

      double FindMedian(std::vector<double> v) // pass by value to leave original vector unmodified
      {
          const auto b = v.begin();
          const auto e = v.end();

          // Find the two middle positions (they will be the same if size is odd)
          const auto i1 = b + (v.size()-1) / 2;
          const auto i2 = b +  v.size()    / 2;

          // Partial sort to place the correct elements at those indexes (it's okay to modify the vector,
          // as we've been given a copy; otherwise, we could use std::partial_sort_copy to populate a
          // temporary vector).
          std::nth_element(b, i1, e);
          std::nth_element(i1, i2, e);
          
          return 0.5 * (*i1 + *i2);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT_Checker
  {
  private:
      std::vector<VI_OPT> VI_OPTs;

      struct NamedTestResult
      {
          std::string TestName;
          double PerCentImprovement;

          NamedTestResult(std::string testName, double perCentImprovement)
              : TestName(testName), PerCentImprovement(perCentImprovement)
          {}
      };
      std::vector<NamedTestResult> NamedTestResults;

  public:
      VI_OPT_Checker() {}

      void AddAndClear(VI_OPT &vo)
      {
          VI_OPTs.push_back(vo); // Save copy
          vo.Clear();
      }
      
      void CheckAndClear()
      {
          // Check
          assert(VI_OPTs.size() == 3);

          std::string testName(VI_OPTs.begin()->TestName);
          double VIAtomicElapsedTime(-1.0), DCTestScalarElapsedTime(-1.0)/*, DCTestNonScalarElapsedTime(-1)*/;

          for(auto itr(VI_OPTs.begin()), etr(VI_OPTs.end()); itr != etr; ++itr) {
              VI_OPT::TestTime testTime;
              itr->Check(testTime);
              switch(testTime.first) {
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC :
                  VIAtomicElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR :
                  DCTestScalarElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR :
                  //DCTestNonScalarElapsedTime = testTime.second;
                  break;
              default :
                  assert(false);
              }
          }

          assert(VIAtomicElapsedTime > 0.0);
          assert(DCTestScalarElapsedTime > 0.0);
          //assert(DCTestNonScalarElapsedTime > 0.0);

          double perCentImprovement = 100.0*(VIAtomicElapsedTime-DCTestScalarElapsedTime)/VIAtomicElapsedTime;
          std::cout << "Elapsed time improvement = " << perCentImprovement << "%" << std::endl;

          NamedTestResults.push_back(NamedTestResult(testName, perCentImprovement)); 

          // Clear
          VI_OPTs.clear();
      }

      void CheckAverage()
      {
          IMPORT_UT_CONTEXT();
          assert(NamedTestResults.size() > 0);

          int numTests(NamedTestResults.size());

          std::stringstream tests;
          double perCentImprovementAverage(0.0);
          for(auto itr(NamedTestResults.begin()), etr(NamedTestResults.end()); itr != etr; ++itr) {
              tests  << "  " << itr->TestName << " (" << itr->PerCentImprovement << "%)" << std::endl;
              perCentImprovementAverage += itr->PerCentImprovement;
          }
          perCentImprovementAverage /= numTests;

          std::stringstream ss;
          std::cout << "Average test time improvement of the following " << numTests << " tests is " << perCentImprovementAverage << "%" << std::endl
                    << tests.str()
                    << std::endl;
          
          if(!isSim())
              CHECK(perCentImprovementAverage >= 25.0);

          NamedTestResults.clear();
          VI_OPTs.clear();
      }
  };

  VI_OPT_Checker g_vo_checker;

  //--------------------------------------------------------------------------
  void UntimedInitialization(VI_OPT &vo)
  {
      // Initialize to default
      VI.Initialize(vo.PinsPcl);
      VI.Initialize(vo.PinsDps);

      VI.InitializeMeasure(vo.PinsPcl);
      VI.InitializeMeasure(vo.PinsDps);

      // Initialize to test start state
      VI.SetConfigIndependent(vo.PinsPcl);
      VI.SetConfigIndependent(vo.PinsDps);

      VI.SetConfig(vo.PinsPcl, vo.ConfigVPcl, vo.ConfigIPcl);
      VI.SetConfig(vo.PinsDps, vo.ConfigVDps, vo.ConfigIDps);

      VI.SetBandwidthV(vo.PinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

      VI.Disconnect(vo.PinsPcl);

      VI.Connect(vo.PinsDps, VI_TO_DUT, VI_MODE_REMOTE);
      VI.ConnectDZ(vo.PinsDps, VI_MODE_REMOTE);
      VI.Gate(vo.PinsDps, VI_GATE_ON);

      VI.ForceV(vo.PinsDps, vo.PinsDpsForceV);
      VI.StartMeasure(vo.PinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);

      VI.ForceI(vo.PinsPcl, vo.ForceValue*1.01); // A slightly different value to force the SERIALIZER to iterate
  }

  //--------------------------------------------------------------------------
  // Run the VI_OPT tests
  void Execute(VI_OPT &vo)
  {
      IMPORT_UT_CONTEXT();

      vo.Display();

      // Shared variables
      FloatM SimulatedValueM(UTL_VOID);

      // Use these for DCTEST NONSCALAR APIs
      FloatM1D            SimulatedValueM1D  (vo.PinsPcl.GetNumPins(), SimulatedValueM);
      VIForceTypeS        ForceType          (vo.ForceType);
      FloatM1D            ForceValue         (vo.PinsPcl.GetNumPins(), vo.ForceValue);
      FloatM1D            ForceRange         (vo.PinsPcl.GetNumPins(), vo.ForceRange);
      VIMeasureTypeS      MeasureType        (vo.MeasureType);
      FloatM1D            MeasureRange       (vo.PinsPcl.GetNumPins(), vo.MeasureRange);
      FloatM1D            ClampMaxValue      (vo.PinsPcl.GetNumPins(), vo.ClampMaxValue);
      FloatM1D            ClampMinValue      (vo.PinsPcl.GetNumPins(), vo.ClampMinValue);
      MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
      OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
      VIConnectSequenceS  Sequence           (VI_NO_BREAK);
      FloatS              SettlingDelay      (vo.SettlingDelay);
      FloatM1D            MeasureDelay       (vo.PinsPcl.GetNumPins(), 8.804e-05); // min delay
      UnsignedM1D         Average            (vo.PinsPcl.GetNumPins(), vo.Samples);

      // Test VI atomic commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed Connection
          VI.Gate(vo.PinsPcl, VI_GATE_OFF_LOZ);
          VI.Connect(vo.PinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.PinsPcl, VI_GATE_ON);

          // Timed Force
          VI.Force(vo.PinsPcl, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

          // Timed Wait
          TIME.Wait(vo.SettlingDelay);

          // Timed Measure setup
          VI.SetMeasureSamples(vo.PinsPcl, vo.Samples );
          if(vo.MeasureType == VI_MEASURE_V)
              VI.SetMeasureVRange(vo.PinsPcl, vo.MeasureRange);
          else
              ; // Measure current range can not be changed while in ForceI mode, change the ForceI range instead.

          // Timed Measure
          if(vo.MeasureType == VI_MEASURE_V)
              VI.MeasureVAverage(vo.PinsPcl, M1DResults, SimulatedValueM);
          else
              VI.MeasureIAverage(vo.PinsPcl, M1DResults, SimulatedValueM);

          // Timed Disconnect
          VI.Gate(vo.PinsPcl, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.PinsPcl);

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
      }

      g_vo_checker.AddAndClear(vo);

      // Test DCTEST SCALAR commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed Connection
          // Performed by DCTEST.Measure

          // Timed Force
          // Performed by DCTEST.Measure

          // Timed Measure setup
          // Performed by DCTEST.Measure

          // Timed Measure
          // Performed by DCTEST.Measure

          // Timed CFM
          DCTEST.Measure (vo.PinsPcl, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                          vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM); 

          // Timed Disconnect
          // Performed by DCTEST.Measure

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
      }

      g_vo_checker.AddAndClear(vo);

      // Test DCTEST NONSCALAR commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed Connection
          VI.Gate(vo.PinsPcl, VI_GATE_OFF_LOZ);
          VI.Connect(vo.PinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.PinsPcl, VI_GATE_ON);

          // Timed Force
          // Performed by DCTEST.Measure

          // Timed Measure setup
          DCTEST.Setup   (vo.PinsPcl, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

          // Timed Measure
          DCTEST.Measure (vo.PinsPcl, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

          // Timed Disconnect
          VI.Gate(vo.PinsPcl, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.PinsPcl);

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
      }

      g_vo_checker.AddAndClear(vo);

      // Initialize
      VI.Initialize(vo.PinsPcl);
      VI.Initialize(vo.PinsDps);
  }

}; // namespace

#if TEST_VI_OPT_FIMI_NONGANGED
TEST(VI_OPT_FIMI_NONGANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Use this test as a model
    // TEST(IFIMCpuTrigger) 
    // pinsPcl pcl1
    // pinsDps dps1
    // resistorVal 8 
    // configVPcl 2.5 
    // configIPcl -1 
    // configVDps 2.5 
    // configIDps 1 
    // expectedIwithoutPcl 0.25 
    // pinsDps forceV 2 
    // pinsDps measureI S2D[1][1] = 0.247376, S2D[1][1] = 0.249257 
    // measMethod 1 
    // iForce -0.1 
    // ifRange -1 
    // imRange -0.1 
    // pinsPcl exp I avg -0.1 
    // pinsPcl meas I avg S1D[1] = -0.102954, S1D[1] = -0.103111

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              "pcl1",                     // Pins
              "dps1",                     // pinsDps.
              2.0,                        // pinsDpsForceV
              2.5,                        // configVPcl
              -1.0,                       // configIPcl
              2.5,                        // configVDps
              1.0,                        // configIDps
              VI_FORCE_I,                 // ForceType
              -0.1,                       // ForceValue
              -1.0,                       // ForceRange
              999,                        // ClampMaxValue ignored
              999,                        // ClampMinValue ignored
              VI_MEASURE_I,               // MeasureType
              -1.0,                       // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              -0.1,                       // ExpectedValue
              0.01,                       // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FIMI_NONGANGED

#if TEST_VI_OPT_FIMI_GANGED
TEST(VI_OPT_FIMI_GANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Use this test as a model
    // TEST(IFIMCpuTrigger) 
    // pinsPcl pcl4: PinML[1] = pcl4 // my_pcl4_pt Max { PinVoltage = "8V"; } Min { PinCurrent =  "-4A"; }
    // pinsDps dps4: PinML[1] = dps4 // my_dps4_pt Max { PinVoltage = "20V"; PinCurrent = "4A"; }
    // resistorVal 1 
    // configVPcl -2.5 
    // configIPcl 0.8 
    // configVDps -2.5 
    // configIDps -0.4 
    // expectedIwithoutPcl -0.2 
    // pinsDps forceV -0.2 
    // pinsDps measureI S2D[1][1] = -0.20955, S2D[1][1] = -0.195283 
    // measMethod 1 
    // iForce 0.04 
    // ifRange 0.8 
    // imRange 0.04 
    // pinsPcl exp I avg 0.04 
    // pinsPcl meas I avg S1D[1] = 0.0426155, S1D[1] = 0.0417222

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              "pcl4",                     // Pins
              "dps4",                     // pinsDps.
              -0.2,                       // pinsDpsForceV
              -2.5,                       // configVPcl
              0.8,                        // configIPcl
              -2.5,                       // configVDps
              -0.4,                       // configIDps
              VI_FORCE_I,                 // ForceType
              0.04,                       // ForceValue
              0.8,                        // ForceRange
              999,                        // ClampMaxValue ignored
              999,                        // ClampMinValue ignored
              VI_MEASURE_I,               // MeasureType
              0.04,                       // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              0.04,                       // ExpectedValue
              0.004,                      // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FIMI_GANGED

#if TEST_VI_OPT_FIMV_NONGANGED
TEST(VI_OPT_FIMV_NONGANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Use this test as a model
    // TEST(IFVMCpuTrigger) 
    // pinsPcl pcl1: PinML[1] = pcl1
    // pinsDps dps1: PinML[1] = dps1
    // resistorVal 8
    // configVPcl 8
    // configIPcl -0.2
    // configVDps 6
    // configIDps 0.5
    // expectedIwithoutPcl 0.375
    // pinsDps forceV 3
    // pinsDps measureI S2D[1][1] = 0.371181, S2D[1][1] = 0.372592
    // measMethod 1
    // iForce -0.01
    // ifRange -0.2
    // vmRange 10
    // pinsPcl exp V avg 3
    // pinsPcl meas V avg S1D[1] = 2.99435, S1D[1] = 2.99053

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              "pcl1",                     // Pins
              "dps1",                     // pinsDps.
              3.0,                        // pinsDpsForceV
              8.0,                        // configVPcl
              -0.2,                       // configIPcl
              6,                          // configVDps
              0.5,                        // configIDps
              VI_FORCE_I,                 // ForceType
              -0.01,                      // ForceValue
              -0.2,                       // ForceRange
              999,                        // ClampMaxValue ignored
              999,                        // ClampMinValue ignored
              VI_MEASURE_V,               // MeasureType
              10.0,                       // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              3.0,                        // ExpectedValue
              0.3,                        // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FIMV_NONGANGED

#if TEST_VI_OPT_FIMV_GANGED
TEST(VI_OPT_FIMV_GANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Use this test as a model
    // TEST(IFVMCpuTrigger) 
    // pinsPcl pcl2: PinML[1] = pcl2  
    // pinsDps dps2: PinML[1] = dps2  
    // resistorVal 2  
    // configVPcl 8  
    // configIPcl -0.4  
    // configVDps 6  
    // configIDps 2  
    // expectedIwithoutPcl 1.6 
    // pinsDps forceV 3.2  
    // pinsDps measureI S2D[1][1] = 1.58295, S2D[1][1] = 1.58783  
    // measMethod 1  
    // iForce -0.02  
    // ifRange -0.4  
    // vmRange 10  
    // pinsPcl exp V avg 3.2  
    // pinsPcl meas V avg S1D[1] = 3.19118V, S1D[1] = 3.19815V

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              "pcl2",                     // Pins
              "dps2",                     // pinsDps.
              3.2,                        // pinsDpsForceV
              8.0,                        // configVPcl
              -0.4,                       // configIPcl
              6.0,                        // configVDps
              2.0,                        // configIDps
              VI_FORCE_I,                 // ForceType
              -0.02,                      // ForceValue
              -0.4,                       // ForceRange
              999,                        // ClampMaxValue ignored
              999,                        // ClampMinValue ignored
              VI_MEASURE_V,               // MeasureType
              10.0,                       // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              3.2,                        // ExpectedValue
              0.32,                       // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FIMV_GANGED

#if TEST_VI_OPT_CHECK_AVERAGE
TEST(VI_OPT_CHECK_AVERAGE)
{
    printf("Start! TEST(VI_OPT_CHECK_AVERAGE)\n");
    g_vo_checker.CheckAverage();
}
#endif

#ifdef TEST_CFM_IFIM_CPU_TRIGGER

struct CFM_IFIM_CONFIG {
    const char*     pinPcl;
    double          configVPcl;       /**< output maxVoltage           */
    double          configIPcl;       /**< output maxCurrent           */
    const char*     pinDps;
    double          configVDps;       /**< output maxVoltage           */
    double          configIDps;       /**< output maxCurrent           */
    double          resistorVal;      /* resistor value */
    double          forceV;
    double          forceI[3];
};

// Test the Measure Rountines: force current and measure current with CPU trigger
TEST(CFM_IFIMCpuTrigger)
{
    printf("Start! TEST(CFM_IFIMCpuTrigger)\n");
    
    CFM_IFIM_CONFIG vectors[] = {
        {"pcl1",2.5,-1,"dps1",2.5,1.0, 8, 2.0, {-0.1, -0.35, -0.6}}, //Q4hi
        {"pcl1",8,-0.2,"dps1",6.0,0.5, 8, 3.0, {-0.01, -0.05, -0.1}},//Q4Lo
        {"pcl1",-2.5,0.2,"dps1",-2.5,-0.1, 8, -0.4, {0.01, 0.025, 0.05}},//Q2
        {"pcl2",2.5,-2,"dps2",2.5,4.0, 2, 2.5, {-0.2, -1.00, -2.0}}, //Q4hi
        {"pcl2",8,-0.4,"dps2",6.0,2.0, 2, 3.2, {-0.02, -0.10, -0.4}},//Q4Lo
        {"pcl2",-2.5,0.4,"dps2",-2.5,-0.4, 2, -0.4, {0.02, 0.05, 0.2}},//Q2
        {"pcl4",2.5,-4,"dps4",2.5,4.0, 1, 2.0, {-0.4, -1.40, -2.0}}, //Q4hi
        {"pcl4",8,-0.8,"dps4",6.0,2.0, 1, 1.6, {-0.04, -0.20, -0.4}},//Q4Lo
        {"pcl4",-2.5,0.8,"dps4",-2.5,-0.4, 1, -0.2, {0.04, 0.10, 0.20}},//Q2
    };

    enum { iforceSize = 3};
    int const samplesAverageCount(16);
    double clampMaxValue(999), clampMinValue(999); // ignored
    double settlingDelay(0.1);

    FloatM delay(UTL_VOID);
    FloatM1D M1DResults;    
    FloatM SimulatedValueM(UTL_VOID);

    VI.SetTimeout(0.02);

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) {

        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;

        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Initialize(pinsPcl);
        VI.Initialize(pinsDps);
        
        VI.InitializeMeasure(pinsDps);
        VI.InitializeMeasure(pinsPcl);

        VI.ClearMeasurements(pinsDps);
        VI.ClearMeasurements(pinsPcl);

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);

        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);

        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        VI.SetSamplesAverageCount(pinsPcl, samplesAverageCount);
        VI.SetMeasureSamples(pinsPcl, 1);
        VI.SetSamplesAverageCount(pinsDps, samplesAverageCount);
        VI.SetMeasureSamples(pinsDps, 1);
        
        VI.SetMeasureDelay(pinsDps, delay);
        
        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV);
        TIME.Wait(0.1);

        // Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolution);

        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        
        for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {

            double const iForce(vectors[vectorIdx].forceI[forceIdx]);
            double const ifRange(vectors[vectorIdx].configIPcl);
            double const imRange(iForce);
            // Clamp/Force setup
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

            double const expectedVal(isSim() ? 0.0 : iForce);
            double const resolution((expectedVal>0) ? (expectedVal * 0.1) : (expectedVal * -0.1)); // 10% of expected value

            DCTEST.Measure(pinsPcl, VI_FORCE_I, iForce, ifRange, clampMaxValue, clampMinValue,
                           VI_MEASURE_I, imRange, samplesAverageCount, settlingDelay, VI_NO_CONNECT, M1DResults, SimulatedValueM);
#if 0
            std::cout << "TEST(CFM_IFIMCpuTrigger)"
                      << " pinsPcl " << pinsPcl
                      << " pinsDps " << pinsDps
                      << " resistorVal " << vectors[vectorIdx].resistorVal
                      << " configVPcl " << vectors[vectorIdx].configVPcl
                      << " configIPcl " << vectors[vectorIdx].configIPcl
                      << " configVDps " << vectors[vectorIdx].configVDps
                      << " configIDps " << vectors[vectorIdx].configIDps
                      << " expectedIwithoutPcl " << expectedIwithoutPcl
                      << " pinsDps forceV " << vectors[vectorIdx].forceV
                      << " pinsDps measureI " << M2DResults
                      << " iForce " << iForce
                      << " ifRange " << ifRange
                      << " imRange " << imRange
                      << " pinsPcl exp I avg " << expectedVal
                      << " pinsPcl meas I avg " <<  M1DResults
                      << std::endl;
#endif

            CHECK_CLOSE(expectedVal, M1DResults, resolution);
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));

            // Check current on dps
            VI.ClearMeasurements(pinsDps);
            VI.SetSamplesAverageCount(pinsDps, samplesAverageCount);
            VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
            CHECK_EQUAL(false, VI.Wait(pinsDps));
            CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));

            // read measure
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
            double const expectedI(isSim() ? 0.0 : (expectedIwithoutPcl - iForce));
            double const resolutionI((expectedI > 0) ? (expectedI * 0.15) : (expectedI * -0.15)); // 15% of expected value
            CHECK_CLOSE(expectedI, M2DResults, resolutionI);

            VI.ClearMeasurements(pinsPcl);
            // start auto measure
            VI.StartMeasure(pinsPcl, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            CHECK_EQUAL(false, VI.Wait(pinsPcl));

            // read measure
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
            VI.ReadMeasureAverage(pinsPcl, M1DResults,  utlVoidM1D);
            CHECK_CLOSE(expectedVal, M1DResults, resolutionI);
        }

        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CFM_IFIM_CPU_TRIGGER

#ifdef TEST_IFVM_CPU_TRIGGER
// Test the Measure Rountines: force current and measure voltage with CPU trigger

struct CFM_IFVM_CONFIG {
    const char*     pinPcl;
    double          configVPcl;       /**< output maxVoltage           */
    double          configIPcl;       /**< output maxCurrent           */
    const char*     pinDps;
    double          configVDps;       /**< output maxVoltage           */
    double          configIDps;       /**< output maxCurrent           */
    double          resistorVal;      /* resistor value */
    double          forceV;
    double          forceI[3];
    double          vmRanges[3];
    double          expVoltageDrop[3];
};

TEST(CFM_IFVMCpuTrigger)
{
    printf("Start! TEST(CFM_IFVMCpuTrigger)\n");

    IFVM_CONFIG vectors[] = 
    {
        {"pcl1",2.5,-1,"dps1",2.5,1.0, 8, 2.0, {-0.1, -0.35, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl1",8,-0.2,"dps1",6.0,0.5, 8, 3.0, {-0.01, -0.05, -0.1}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl1",-2.5,0.2,"dps1",-2.5,-0.1, 8, -0.4, {0.01, 0.025, 0.05}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pcl2",2.5,-2,"dps2",2.5,4.0, 2, 2.5, {-0.2, -1.00, -2.0}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl2",8,-0.4,"dps2",6.0,2.0, 2, 3.2, {-0.02, -0.10, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl2",-2.5,0.4,"dps2",-2.5,-0.4, 2, -0.4, {0.02, 0.05, 0.2}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pcl4",2.5,-4,"dps4",2.5,4.0, 1, 2.5, {-0.4, -1.40, -1.6}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}}, //Q4hi
        {"pcl4",8,-0.8,"dps4",6.0,2.0, 1, 1.6, {-0.04, -0.20, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pcl4",-2.5,0.8,"dps4",-2.5,-0.4, 1, -0.4, {0.04, 0.10, 0.20}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
    };

    enum { iforceSize = 3, measSampleSize = 2 };

    int measSamples[measSampleSize] = { 1, 4 };
    double clampMaxValue(999), clampMinValue(999); // ignored
    double settlingDelay(0.1);
    FloatM delay(UTL_VOID);
    FloatM1D M1DResults;    
    FloatM SimulatedValueM(UTL_VOID);
    
    VI.SetTimeout(0.02);

    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) {

        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);
        double dpsforceV(vectors[vectorIdx].forceV);

        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);
        
        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);

        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        VI.InitializeMeasure(pinsDps);
        VI.SetMeasureDelay(pinsDps, delay);

        VI.SetSamplesAverageCount(pinsPcl, 1);
        VI.SetSamplesAverageCount(pinsDps, 1);

        double const expectedIwithoutPcl(isSim() ? 0.0 : dpsforceV/vectors[vectorIdx].resistorVal);
        double const resolutionI((expectedIwithoutPcl>0) ? (expectedIwithoutPcl * 0.1) : (expectedIwithoutPcl * -0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, dpsforceV);

        TIME.Wait(0.1);

        //Do measurement on DPS only
        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pinsDps));

        // read measure
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedIwithoutPcl, M2DResults, resolutionI);

        VI.Connect(pinsPcl, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        VI.Gate(pinsPcl, VI_GATE_ON);

        VI.InitializeMeasure(pinsPcl);

        VI.SetBandwidthV(pinsPcl, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);
        VI.SetBandwidthV(pinsDps, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {

            double const iForce(vectors[vectorIdx].forceI[forceIdx]);
            double const ifRange(vectors[vectorIdx].configIPcl);
            double const vmRange(vectors[vectorIdx].vmRanges[forceIdx]);

            double const expectedValDps(isSim() ? 0.0 : dpsforceV); // resistor based non-gang/gang
            double const expectedValPcl(isSim() ? 0.0 : (dpsforceV - vectors[vectorIdx].expVoltageDrop[forceIdx]) /*+ vectors[vectorIdx].forceI[forceIdx] * (PATH_RESISTANCE/vectors[vectorIdx].gang)*/); // resistor based non-gang/gang
            double const resolution((expectedValDps>0) ? (expectedValDps * 0.1) : (expectedValDps * -0.1)); // 10% of expected value
                
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {

                int samples(measSamples[sampleIdx]);
                DCTEST.Measure(pinsPcl, VI_FORCE_I, iForce, ifRange, clampMaxValue, clampMinValue,
                               VI_MEASURE_V, vmRange, samples, settlingDelay, VI_NO_CONNECT, M1DResults, SimulatedValueM);
                CHECK_CLOSE(expectedValPcl, M1DResults, resolution);

#if 0
                std::cout << "TEST(CFM_IFVMCpuTrigger)"
                          << " pinsPcl " << pinsPcl
                          << " pinsDps " << pinsDps
                          << " resistorVal " << vectors[vectorIdx].resistorVal
                          << " configVPcl " << vectors[vectorIdx].configVPcl
                          << " configIPcl " << vectors[vectorIdx].configIPcl
                          << " configVDps " << vectors[vectorIdx].configVDps
                          << " configIDps " << vectors[vectorIdx].configIDps
                          << " expectedIwithoutPcl " << expectedIwithoutPcl
                          << " dpsforceV " << dpsforceV
                          << " M2DResults " << M2DResults
                          << " iForce " << iForce
                          << " ifRange " << ifRange
                          << " vmRange " << vmRange
                          << " samples " << samples
                          << " expectedValPcl " << expectedValPcl
                          << " M1DResults " <<  M1DResults
                          << std::endl;
#endif
            }
        }

        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_LOCAL);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_LOCAL);

        VI.Wait(pinsPcl);
        CHECK_MASK( 0, RegRead(pinsPcl, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsPcl, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsPcl, ADC_EVENTS_SKIPPED));
        RegWrite(pinsPcl, EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsPcl, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        VI.Wait(pinsDps);
        CHECK_MASK( 0, RegRead(pinsDps, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pinsDps, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pinsDps, ADC_EVENTS_SKIPPED));
        RegWrite(pinsDps, EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pinsDps, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CFM_IFVM_CPU_TRIGGER
