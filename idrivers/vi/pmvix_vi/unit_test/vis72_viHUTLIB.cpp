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
// vis72_viHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the vi functionality vis72 driver.
// The test should run on a vis72 board.
//
// This is a 2 site program.
//
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "vis72.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterItf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include "dev/UTLDriverSupport.h"
#include <iomanip>      // std::setfill, std::setw
#include <numeric>
#include <math.h>       /* pow */
#include "PHX_VIS72.h"
#include "unit_test/UnitTestDebug.h"

using namespace LTXC;
using namespace VIS72::VI;
using namespace VIS72::VI::PCL;
using namespace VIS72::VI::AD5560;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

#define ENABLE_LOADBOARD_CHECK 1
#define ENABLE_INSTRUMENT_INFO 1
#define TEST_EXTENDED_VALIDATION 1
#define TEST_DEFAULTS 1
#define TEST_CONSTRAINTS 1
#define TEST_ANALOG_PIN_BASE 1
#define TEST_CONNECT 1
#define TEST_FORCE 1
#define TEST_FORCE_WITH_IRANGE_ICLAMP 1
#define TEST_LOADBOARD 1
#define TEST_LOADBOARD_CLAMP 1
#define TEST_SEQUENCER 1
#define TEST_VFVM_CPU_TRIGGER 1
#define TEST_VFIM_CPU_TRIGGER 1
#define TEST_WAVEFORM 1
#define TEST_COMPENSATION 1 
#define TEST_MISCELLANEOUS 1
#define TEST_WAVEFORM_WITH_SCOPE 1
#define TEST_VFIM_SITE_SEQUENCE 1
#define TEST_MEASURE 1 
#define TEST_INVALID_MEASURE 1
#define TEST_ALARMS_DPS 1
#define TEST_CONFIG_INDEPENDENT 1
#define TEST_ADC_ERROR 1
#define TEST_BYPASS 1
#define TEST_START_MEASURE_ASYNCHRONOUS 1
#define TEST_WAVE_MEAS_WITH_INTERNAL_TRIGGER 1
#define TEST_CONFIG 1
#define TEST_VFVM_DC_TEST 1
#define TEST_MEASURE_DELAY 1
#define TEST_INITIALIZE 1
#define TEST_POWER_OVERLOAD 1
#define TEST_FORCEV_WITH_RANGE_CHANGE_ON_SITE2_PIN1
#define TEST_VI_OPT_FVMV 1
#define TEST_VI_OPT_FVMI_NONGANGED 1
#define TEST_VI_OPT_FVMI_GANGED 1
#define TEST_VI_OPT_CHECK_AVERAGE 1
#define TEST_CFM_VFVM_CPU_TRIGGER 1
#define TEST_CFM_VFIM_CPU_TRIGGER 1
#define TEST_ABUS 1
#define TEST_SPR190060 1
#define TEST_CONTINUOUS_MEASURE 1
#define TEST_LAST 1

double const delayPerSample(18e-6);

unsigned int ICLAMP2HEX(double IClamp, double rSense)
{
    return ((unsigned int)((((IClamp * DPS_ICLAMP_MULTIPLIER * rSense * MI_AMP_GAIN * BITS_16)/(AD5560_V_FSR)) + 0x8000) + 0.5));
}
unsigned int FORCEV2HEX(double ForceV) 
{
    return ((unsigned int)((((ForceV + 2.5)/(22.5)) * 0xFFFF) + 0.5));
}
unsigned int FORCEI2HEX(double ForceI)
{
    return ((unsigned int)(((ForceI - 10e-3)/16e-6) + 0x280));
}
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

/* Convert the gangMultiplier(DPS) to the PCL variant
 */
unsigned int GetPclGangMultiplier(unsigned int gangMultiplier)
{
    if (gangMultiplier<=2) 
    {
        return gangMultiplier;
    } 
    else if (gangMultiplier<16) 
    {
        return 2;
    } 
    else if (gangMultiplier==16)
    {
        return 4;
    } 
    return 0;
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

UTL::UnsignedM1D RegReadUnsigned(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& simvalue=UTL_VOID)
{
    UnsignedM1D results(pins.GetNumPins());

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
        utl_IRWUnsignedM1DIter results_iter (results, piter);
        for (piter = IPins.Begin(); !piter.End(); ++piter)
        {
            *results_iter = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        }
    }
    else
    {
        //return simulation value
        results = UnsignedM1D(pins.GetNumPins(), simvalue.GetScalarValue());
    }
    return results;
}

UTL_SERIALIZE_CRITERIA Criteria;    //Criteria object
// Criteria IDs in the scope of the diag interface class:
enum CRITERIA_ID
{
    CRITERIA_ID_ALLWAYS
//    CRITERIA_ID_NUM_SLAVES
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

    bool isDebug() 
    {
        static bool debug = !!::getenv("PMVIx_DEBUG");
        return debug;
    }

    const double MAX_VOLTAGE(VIS72::VI::MAX_V_FV);      //
    const double MIN_VOLTAGE(VIS72::VI::MIN_V_FV);      //
    const double MAX_IRANGE(VIS72::VI::MAX_I_FV);     // max current range for none ganged mode
    const double MIN_IRANGE(VIS72::VI::MIN_I_FV);     // mix current range for none ganged mode
    const double MAX_VRANGE(VIS72::VI::MAX_V_FV);     // +20.0 V
    const double MIN_VRANGE(VIS72::VI::MIN_V_FV);     // -2.5 V
    const double MAX_VCLAMP(VIS72::VI::MAX_V_FI);     // +8.0 V
    const double MIN_VCLAMP(VIS72::VI::MIN_V_FI);     // -2.5 V
    const double DEFAULT_MAX_VCLAMP(VIS72::VI::MAX_V_FI);
    const double DEFAULT_MIN_VCLAMP(VIS72::VI::MIN_V_FI);
    const double DEFAULT_VOLTAGE(0.0);
    const double DEFAULT_CURRENT(0.01);
    const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
    const double DEFAULT_FILTER_FREQUENCY(VIS72::VI::MEASURE_FILTER_FREQUENCY);

    const unsigned int MAX_MEASURE_SAMPLES(VIS72::VI::MAX_SAMPLES);  // max capture memory: 1024
    const unsigned int MIN_MEASURE_SAMPLES(VIS72::VI::MIN_SAMPLES); // min average sample count
    const unsigned int DEFAULT_MEASURE_SAMPLES(1); // default average sample count

    const double       CLOAD_50uF(50.0e-6); // 50 uF
    const double       CLOAD_1uF(1.0e-6);   // 1 uF
    const double       CLOAD_20nF(20.0e-9); // 20 nF
    const VI_COMPENSATION_TYPE DEFAULT_COMP_TYPE(VI_COMP_MIN_OVERSHOOT); 

    const double       DEFAULT_TIMEOUT(VIS72::VI::MAX_TIMEOUT);
    const double       DEFAULT_DUTY_CYCLE_CREDIT(1.0);
}

#ifdef ENABLE_LOADBOARD_CHECK
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    Adapterboard active_ab = TestProg.GetActiveAdapterboard ();
    PinML all_ab_pins = active_ab.GetPinList();
    UT_DEBUG::displayPins(all_ab_pins);    
    
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 2014, 0, 100))); // SQA DxV Fixture #2
    }
    else
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    }
    
}
#endif // ENABLE_LOADBOARD_CHECK

#ifdef ENABLE_INSTRUMENT_INFO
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

    PinML pins("pinGroupAll1");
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
#endif // ENABLE_INSTRUMENT_INFO

#ifdef TEST_EXTENDED_VALIDATION
// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
    printf("!!! HUT !!!\n");

    printf("Start! TEST(ExtendedValidation)\n");

    enum {gangSize = 4};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        std::string const pinName(pinGroups[gangIdx]);

        PinML pins(pinName.c_str());
        int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME);
        bool resultOfAddValidationTypes = UTL_AddValidationTypes(pinName.c_str(), &hwType, 1);
        CHECK(resultOfAddValidationTypes);
        dvrMgr->GetDriver(PHYSICAL_DRIVERNAME_PMVIx)->GetPropertyManager()->SetExtendedValidation(true);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_EXTENDED_VALIDATION

struct EXP_CONFIG {
    double          configV;       /**< output maxVoltage           */
    double          configI;       /**< output maxCurrent           */
    VI_FORCE_TYPE   forceType;     /**< output forceType            */
    double          iClampMin;
    double          iClampMax;
    double          vForceRange;
    double          iForceRange;
    double          measureVRange;
    double          measureIRange;
    unsigned int    regAD5560_SYS_CTRL  ;/**< output register value for AD5560_SYS_CTRL */
    unsigned int    regAD5560_DPS_REG1  ;/**< output register value for AD5560_DPS_REG1 */
    unsigned int    regAD5560_DPS_REG2  ;/**< output register value for AD5560_DPS_REG2 */
    unsigned int    regAD5560_FIN_DAC_X1;/**< output register value for AD5560_FIN_DAC_X1 */
    unsigned int    regAD5560_CLL_DAC_X1;/**< output register value for AD5560_CLL_DAC_X1 */
    unsigned int    regAD5560_CLH_DAC_X1;/**< output register value for AD5560_CLH_DAC_X1 */
    unsigned int    regPCL_CONNECT;/**< output register value for PCL_CONNECT  */
};

EXP_CONFIG getExpected(QUADRANT_TYPE quadrant,
                       OUTPUT_TYPE output,
                       unsigned int gang)
{
    EXP_CONFIG result;

    switch (quadrant)
    {
        case Q1:
        {
            result.forceType = VI_FORCE_V;
            result.iForceRange = (VIS72::VI::MAX_I_FI * GetPclGangMultiplier(gang));
            result.regAD5560_SYS_CTRL   = AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_GAIN_2;
            result.regAD5560_DPS_REG1   = AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE;
            result.regAD5560_DPS_REG2   = (7 << AD5560_DPS_REG2_SR_OFFSET) | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_INT10K;
            result.regAD5560_FIN_DAC_X1 = FORCEV2HEX(0.0);
            result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_DISABLE;
            switch (output)
            {
                case DPS_FORCE:
                    result.configV = MAX_V_FV2;
                    result.configI = MAX_I_FV2 * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV2 * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV2 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV2;
                    result.measureIRange = VIS72::VI::MAX_I_FV2 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV1;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_25MA;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    break;
                case DPS_EXTFORCE1:
                    result.configV = MAX_V_FV0;
                    result.configI = MAX_I_FV0 * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV0 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV0;
                    result.measureIRange = VIS72::VI::MAX_I_FV0 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV0;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_1A;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV0, RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    break;
                case DPS_EXTFORCE2:
                    result.configV = MAX_V_FV1;
                    result.configI = MAX_I_FV1 * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV1 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV1;
                    result.measureIRange = VIS72::VI::MAX_I_FV1 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV0;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_500MA;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV1, RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    break;
                default:
                    result.configV = 0;
                    result.configI = 0;
                    result.iClampMin = 0;
                    result.iClampMax = 0;
                    result.vForceRange = 0;
                    result.measureIRange = 0;
                    result.measureVRange = 0;
                    result.regAD5560_CLL_DAC_X1 = 0;
                    result.regAD5560_CLH_DAC_X1 = 0;
                    result.regAD5560_DPS_REG1   = 0;
                    break;
            }
            break;
        }
        case Q2:
        {
            result.forceType = VI_FORCE_I;
            result.iClampMin = VIS72::VI::MIN_I_FV * gang;
            result.iClampMax = VIS72::VI::MAX_I_FV * gang;
            result.vForceRange = VIS72::VI::MAX_V_FV0;
            result.iForceRange = VIS72::VI::MAX_I_FI * gang;
            result.measureIRange = VIS72::VI::MAX_I_FI * gang;
            result.measureVRange = VIS72::VI::MAX_V_MV0;
            result.regAD5560_SYS_CTRL   = AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD;
            result.regAD5560_DPS_REG2   = (7 << AD5560_DPS_REG2_SR_OFFSET) | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_INT10K;
            result.regAD5560_FIN_DAC_X1 = FORCEV2HEX(0.0);
            result.regAD5560_DPS_REG1   = AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE;
            result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
            result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
            result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q2_ENABLE;
            switch (output)
            {
                case PCL_Q2:
                    result.configV = MIN_V_FI;
                    result.configI = MAX_I_FI * gang;
                    break;
                default:
                    result.configV = 0;
                    result.configI = 0;
                    break;
            }
            break;
        }
        case Q3:
        {
            result.forceType = VI_FORCE_V;
            result.iForceRange = (VIS72::VI::MAX_I_FI * GetPclGangMultiplier(gang));
            result.regAD5560_SYS_CTRL   = AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_GAIN_2;
            result.regAD5560_DPS_REG1   = AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE;
            result.regAD5560_DPS_REG2   = (7 << AD5560_DPS_REG2_SR_OFFSET) | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_INT10K;
            result.regAD5560_FIN_DAC_X1 = FORCEV2HEX(0.0);
            result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_DISABLE;
            switch (output)
            {
                case DPS_FORCE:
                    result.configV = MIN_V_FV;
                    result.configI = MIN_I_FV2 * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV2 * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV2 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV2;
                    result.measureIRange = VIS72::VI::MAX_I_FV2 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV1;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_25MA;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    break;
                case DPS_EXTFORCE1:
                    result.configV = MIN_V_FV;
                    result.configI = MIN_I_FV * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV0 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV0;
                    result.measureIRange = VIS72::VI::MAX_I_FV0 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV0;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_1A;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV0, RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    break;
                case DPS_EXTFORCE2:
                    result.configV = MIN_V_FV;
                    result.configI = MIN_I_FV * gang;
                    result.iClampMin = VIS72::VI::MIN_I_FV * gang;
                    result.iClampMax = VIS72::VI::MAX_I_FV1 * gang;
                    result.vForceRange = VIS72::VI::MAX_V_FV1;
                    result.measureIRange = VIS72::VI::MAX_I_FV1 * gang;
                    result.measureVRange = VIS72::VI::MAX_V_MV0;
                    result.regAD5560_DPS_REG1 |= AD5560_DPS_REG1_I_500MA;
                    result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV1, RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    break;
                default:
                    result.configV = 0;
                    result.configI = 0;
                    result.iClampMin = 0;
                    result.iClampMax = 0;
                    result.vForceRange = 0;
                    result.measureIRange = 0;
                    result.measureVRange = 0;
                    result.regAD5560_CLL_DAC_X1 = 0;
                    result.regAD5560_CLH_DAC_X1 = 0;
                    result.regAD5560_DPS_REG1   = 0;
                    break;
            }
            break;
        }
        case Q4:
        {
            result.forceType = VI_FORCE_I;
            result.iClampMin = VIS72::VI::MIN_I_FV * gang;
            result.iClampMax = VIS72::VI::MAX_I_FV * gang;
            result.measureVRange = VIS72::VI::MAX_V_MV0;
            result.vForceRange = VIS72::VI::MAX_V_FV0;
            result.regAD5560_SYS_CTRL   = AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD;
            result.regAD5560_DPS_REG2   = (7 << AD5560_DPS_REG2_SR_OFFSET) | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_INT10K;
            result.regAD5560_FIN_DAC_X1 = FORCEV2HEX(0.0);
            result.regAD5560_DPS_REG1   = AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE;
            result.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
            result.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
            switch (output)
            {
                case PCL_Q4HI:
                    result.configV = MAX_V_FI0;
                    result.configI = MIN_I_FI0 * gang;
                    result.iForceRange = VIS72::VI::MIN_I_FI0 * gang;
                    result.measureIRange = VIS72::VI::MIN_I_PCLMI0 * gang;
                    result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE;
                    break;
                case PCL_Q4LO:
                    result.configV = MAX_V_FI1;
                    result.configI = MIN_I_FI1 * gang;
                    result.iForceRange = VIS72::VI::MIN_I_FI1 * gang;
                    result.measureIRange = VIS72::VI::MIN_I_PCLMI1 * gang;
                    result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE;
                    break;
                default:
                    result.configV = 0;
                    result.configI = 0;
                    result.iForceRange = 0;
                    result.measureIRange = 0;
                    result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_DISABLE;
                    break;
            }
            break;
        }
        default:
            {
                result.configV = 0;
                result.configI = 0;
                result.iForceRange = 0;
                result.measureIRange = 0;
                result.forceType = VI_FORCE_V;
                break;
            }
    }
    return result;
}

#ifdef TEST_DEFAULTS
/*!
 * Defines the test vectors for ChannelConfigurationSupport.
 */
struct DEFAULT_VECTORS 
{
    const char*                     pinGroup;
    unsigned int const              gangMultiplier;
    double                          ConfigV;        /**< expected ConfigV            */
    double                          ConfigI;        /**< expected ConfigI            */
    double                          ClampImax;
    double                          ClampImin;
    double                          ForceVRange;
    double                          ForceIRange;
    double                          MeasureVRange;
    double                          MeasureIRange;
    VI_FORCE_TYPE                   ForceType;
    QUADRANT_TYPE quadrant;       /**< expected quadrant          */
    OUTPUT_TYPE   output;         /**< expected output type       */
};



// Test the default status values
// Defaults are tested after testprogram load and again after start-of-testTEST(Defaults)
DEFAULT_VECTORS defVectors[] =
{
//    pinGroup,           gangMultiplier, ConfigV,   ConfigI,      ClampImax,    ClampImin,    ForceVRange, ForceIRange, MeasureVRange, MeasureIRange, ForceType   Quadrant                Output
    { "pinGroupAll1",           1,        MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE},
    { "pinGroupGangBy2",        2,        MAX_V_FV2, MAX_I_FV2*2,  MAX_I_FV2*2,  MIN_I_FV2*2,  MAX_V_FV2,   MAX_I_FI*2,  MAX_V_PVMMV1,  MAX_I_FV2*2,   VI_FORCE_V, Q1,   DPS_FORCE},
    { "pinGroupGangBy4",        4,        MAX_V_FV2, MAX_I_FV2*4,  MAX_I_FV2*4,  MIN_I_FV2*4,  MAX_V_FV2,   MAX_I_FI*2,  MAX_V_PVMMV1,  MAX_I_FV2*4,   VI_FORCE_V, Q1,   DPS_FORCE},
    { "pinGroupGangBy8",        8,        MAX_V_FV2, MAX_I_FV2*8,  MAX_I_FV2*8,  MIN_I_FV2*8,  MAX_V_FV2,   MAX_I_FI*2,  MAX_V_PVMMV1,  MAX_I_FV2*8,   VI_FORCE_V, Q1,   DPS_FORCE},
    { "pinGroupGangBy16",      16,        MAX_V_FV2, MAX_I_FV2*16, MAX_I_FV2*16, MIN_I_FV2*16, MAX_V_FV2,   MAX_I_FI*4,  MAX_V_PVMMV1,  MAX_I_FV2*16,  VI_FORCE_V, Q1,   DPS_FORCE},
};

TEST(Defaults)
{
    printf("Start! TEST(Defaults)\n");
    // test using pinlist
    for (int i=0; i< (sizeof(defVectors)/sizeof(defVectors[0])); i++)
    {
        PinML const pins(defVectors[i].pinGroup);
        unsigned int const gangMultiplier(defVectors[i].gangMultiplier);

        CHECK(pins.Valid());
        
        // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
        for (int cnt = 0; cnt < 2; ++cnt)
        {
            // Config
            CHECK_EQUAL(defVectors[i].ConfigV, VI.GetConfigV(pins));
            CHECK_CLOSE(defVectors[i].ConfigI, VI.GetConfigI(pins), 1e-10);
            CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

            // Connect
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
            CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START));
            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));

            // Clamp/Force
            CHECK_CLOSE(defVectors[i].ClampImax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(defVectors[i].ClampImin, VI.GetClampImin(pins), 1e-10);
            CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
            CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));
            CHECK_EQUAL(defVectors[i].ForceType, VI.GetForceType(pins));
            CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
            if (VI_FORCE_V == defVectors[i].ForceType)
            {
                CHECK_EQUAL(DEFAULT_CURRENT * GetPclGangMultiplier(defVectors[i].gangMultiplier), VI.GetForceI(pins));
            }
            else
            {
                CHECK_EQUAL(DEFAULT_CURRENT * defVectors[i].gangMultiplier, VI.GetForceI(pins));
            }
            CHECK_EQUAL(defVectors[i].ForceVRange, VI.GetForceVRange(pins));
            CHECK_CLOSE(defVectors[i].ForceIRange, VI.GetForceIRange(pins), 1e-10);

            // Measure
            CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
            CHECK_EQUAL(defVectors[i].MeasureVRange, VI.GetMeasureVRange(pins));
            CHECK_CLOSE(defVectors[i].MeasureIRange, VI.GetMeasureIRange(pins), 1e-10);
            CHECK_EQUAL(DEFAULT_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
            CHECK_CLOSE(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins), 1e-10);
            CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
            CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
            CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

            // Misc
            CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
            CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
            CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
            CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
            CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

            if (OT_UNKNOWN != defVectors[i].output)
            {
                EXP_CONFIG expected = getExpected (defVectors[i].quadrant, defVectors[i].output, gangMultiplier);
                CHECK_EQUAL(expected.regAD5560_SYS_CTRL, RegRead(pins, AD5560_SYS_CTRL));
                CHECK_EQUAL(expected.regAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1));
                CHECK_EQUAL(expected.regAD5560_DPS_REG2, RegRead(pins, AD5560_DPS_REG2));
                CHECK_EQUAL(expected.regAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
                CHECK_EQUAL(expected.regAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
                CHECK_EQUAL(expected.regAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                CHECK_EQUAL(expected.regPCL_CONNECT, RegRead(pins, PCL_CONNECT));
            }

            // test again after sot
            dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
        }

        // no need to test using single pin to test get default values
        // test using single pin performed when testing get API's

        VI.Disconnect(pins);
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_DEFAULTS

#ifdef TEST_CONSTRAINTS
// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries

struct CONSTR_VAL 
{
    double        max;       /**< input maxVoltage           */
    double        min;       /**< input maxCurrent           */
};
struct CONSTRAINTS_VECTORS {
    const char*         pinGroups;
    const unsigned int  gang;
    CONSTR_VAL          ConfigV;
    CONSTR_VAL          ConfigI;
    CONSTR_VAL          VForce;
    CONSTR_VAL          IForce;
    CONSTR_VAL          IClampMax;
    CONSTR_VAL          IClampMin;
    CONSTR_VAL          VClampMax;
    CONSTR_VAL          VClampMin;
    CONSTR_VAL          VMeasure;
    CONSTR_VAL          IMeasure;
    CONSTR_VAL          MeasureSamples;
    CONSTR_VAL          MeasureDelay;
};

TEST(Constraints)
{
    printf("Start! TEST(Constraints)\n");

    CONSTRAINTS_VECTORS vectors[] = {
        { "pinGroupAll1",     1, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 1, MIN_I_FI * 1},                                               //IForce
            {MAX_I_FV * 1,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV},                                                            //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 1, MIN_IRANGE * 1},                                           //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        },
        { "pinGroupGangBy2",  2, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 2, MIN_I_FI * 2},                                               //IForce
            {MAX_I_FV * 2,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV*2},                                                          //IClampMin 
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 2, MIN_IRANGE * 2},                                           //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        },
        { "pinGroupGangBy4",  4, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 2, MIN_I_FI * 2},                                               //IForce
            {MAX_I_FV * 4,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV * 4},                                                        //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 4, MIN_IRANGE * 4},                                           //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        },
        { "pinGroupGangBy8",  8, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 2, MIN_I_FI * 2},                                               //IForce
            {MAX_I_FV * 8,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV * 8},                                                        //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 8, MIN_IRANGE * 8},                                           //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        },
        { "pinGroupGangBy16",16, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 4, MIN_I_FI * 4},                                               //IForce
            {MAX_I_FV * 16,  0.0},                                                      //IClampMax
            {0.0, MIN_I_FV*16},                                                         //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 16, MIN_IRANGE * 16},                                         //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        }
    };

    // test using pinlist
    for (int gangIdx = 0; gangIdx < (sizeof(vectors)/sizeof(vectors[0])); ++gangIdx)
    {
        PinML const pins(vectors[gangIdx].pinGroups);
        unsigned int const gangMultipliers(vectors[gangIdx].gang);

        FloatS1D fmin, fmax;
        UnsignedS1D umin, umax;

        // Config/Connect

        VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].ConfigV.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].ConfigV.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].ConfigI.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].ConfigI.min, fmin);

        // Clamp/Force

        VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].VForce.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].VForce.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].IForce.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].IForce.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].IClampMax.max, fmax);
        CHECK_CLOSE(vectors[gangIdx].IClampMax.min, fmin, 0.000000001); //1 nano tolerance

        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
        CHECK_CLOSE(vectors[gangIdx].IClampMin.max, fmax, 0.000000001); //1 nano tolerance
        CHECK_EQUAL(vectors[gangIdx].IClampMin.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].VClampMax.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].VClampMax.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].VClampMin.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].VClampMin.min, fmin);

        // Measure

        VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].VMeasure.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].VMeasure.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].IMeasure.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].IMeasure.min, fmin);

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
        CHECK_EQUAL(vectors[gangIdx].MeasureSamples.max, umax);
        CHECK_EQUAL(vectors[gangIdx].MeasureSamples.min, umin);

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
        CHECK_EQUAL(vectors[gangIdx].MeasureDelay.max, fmax);
        CHECK_EQUAL(vectors[gangIdx].MeasureDelay.min, fmin);

        // Waveform
        VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin);
        CHECK_EQUAL(MAX_WAVEFORM_SIZE, umax);
        CHECK_EQUAL(MIN_WAVEFORM_SIZE, umin);
        VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, umax, umin);
        CHECK_EQUAL(MAX_WAVEFORM_LOOP_COUNT, umax);
        CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, umin);
        VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin);
        CHECK_EQUAL(MAX_SAMPLE_RATE, fmax);
        CHECK_EQUAL(MIN_SAMPLE_RATE, fmin);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CONSTRAINTS

// Analog pins are one-based
#ifdef TEST_ANALOG_PIN_BASE
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {51, 45}, {52, 46} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);   
  
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[(SITE)startSite]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[(SITE)(startSite + 1)]);
  //std::cout << "PMVIx GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[(SITE)startSite]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[(SITE)(startSite + 1)]);
    //std::cout << "PMVIx GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {50, 44, 51, 45};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "PMVIx GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif // TEST_ANALOG_PIN_BASE

#ifdef TEST_CONNECT
// Test the Connect routines
TEST(Connect)
{
    printf("Start! TEST(Connect)\n");

    // run both on simulator and tester

    enum { DPS=0, PCL_Q2, PCL_Q4_LC, PCL_Q4_HC };
    enum { VIConnectPathSize = 1, VIConnectHsModeSize = 4, pinGroupSizeEUT = 13, pinGroupSizeHUT = 4, pinGroupTypeSize = 4};
    const char* pinGroups[pinGroupSizeEUT] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};
    const int gangSize[pinGroupSizeEUT] = {1,2,4,8, 1, 2, 4, 1, 2, 4, 1, 2, 4};
    const int pinGroupTypes[pinGroupSizeEUT] = { DPS, DPS, DPS, DPS, PCL_Q2, PCL_Q2, PCL_Q2, PCL_Q4_LC, PCL_Q4_LC, PCL_Q4_LC, PCL_Q4_HC, PCL_Q4_HC, PCL_Q4_HC };
    VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
    VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_THROUGH };
    VI_CONNECT_MODE lsModes[VIConnectHsModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_REMOTE, VI_MODE_LOCAL };

    const unsigned int expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupTypeSize] = {AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE};
    const unsigned int expAD5560_SYS_CTRL_GATE_OFF_LOZ[pinGroupTypeSize] = {AD5560_SYS_CTRL_GAIN_2 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD};
    const unsigned int expPCL_CONNECT_GATE_OFF_LOZ[pinGroupTypeSize] = {0, PCL_CONNECT_PCL_MODE_Q2_ENABLE, PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE};
    const unsigned int expAD5560_DPS_REG1_GATE_ON[pinGroupTypeSize] = {AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE,
                                                                       AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                       AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                       AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE};
    const unsigned int expAD5560_SYS_CTRL_GATE_ON[pinGroupTypeSize] = { AD5560_SYS_CTRL_GAIN_2 | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD};
    const unsigned int expPCL_CONNECT_GATE_ON[pinGroupTypeSize] = {0, PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_PCL_MODE_Q2_ENABLE, PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE};
    const unsigned int expAD5560_DPS_REG1_GATE_OFF_HIZ[pinGroupTypeSize] = {AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE,
                                                                            AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE};
    const unsigned int expAD5560_SYS_CTRL_GATE_OFF_HIZ[pinGroupTypeSize] = {AD5560_SYS_CTRL_GAIN_2 | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD, AD5560_SYS_CTRL_GAIN_0 | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_PD};
    const unsigned int expPCL_CONNECT_GATE_OFF_HIZ[pinGroupTypeSize] = {0, PCL_CONNECT_PCL_MODE_Q2_ENABLE, PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE};

    const unsigned int expAD5560_DPS_REG2_CONNECTED[pinGroupTypeSize][VIConnectHsModeSize] = {
                          // VI_MODE_LOCAL,                                                       VI_MODE_REMOTE,        VI_MODE_VM,                                     VI_MODE_THROUGH
                          { AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO, AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO},  // DPS
                          { AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO, AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO},  // PCL_Q2
                          { AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO, AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO},  // PCL_Q4_LC
                          { AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO, AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GPO}}; // PCL_Q4_HC
    const unsigned int expSWITCH_CONTROL_CONNECTED[pinGroupTypeSize][VIConnectHsModeSize] = {
                          { 0, 0, 0, SWITCH_CONTROL_BYPASS},  // DPS
                          { 0, 0, 0, SWITCH_CONTROL_BYPASS},  // PCL_Q2
                          { 0, 0, 0, SWITCH_CONTROL_BYPASS},  // PCL_Q4_LC
                          { 0, 0, 0, SWITCH_CONTROL_BYPASS}}; // PCL_Q4_HC
    const unsigned int expPCL_CONNECT_CONNECTED[pinGroupTypeSize][VIConnectHsModeSize] = {
                          { 0, 0, 0, 0},  // DPS
                          { PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q2_ENABLE,                       // PCL_Q2, VI_MODE_LOCAL
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q2_ENABLE, // PCL_Q2, VI_MODE_REMOTE
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q2_ENABLE, // PCL_Q2, VI_MODE_VM
                            PCL_CONNECT_PCL_MODE_Q2_ENABLE},                      // PCL_Q2, VI_MODE_THROUGH
                          { PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE,
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE,
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE,
                            PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE},  // PCL_Q4_LC
                          { PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE,
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE,
                            PCL_CONNECT_CON_FRC | PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE,
                            PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE}}; // PCL_Q4_HC

    // test using pinlist
    for (int pinGroupIdx = 0; pinGroupIdx < pinGroupSizeHUT; ++pinGroupIdx)
    {
        PinML const pins(pinGroups[pinGroupIdx]);
        int gangNum = gangSize[pinGroupIdx];
        int pinGroupType = pinGroupTypes[pinGroupIdx];
        
        // have to test connect before disconnect, because of cached defaults
        // testing pin iteration
        for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
        {
            PinM pin(*pItr);
            VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin));
        }

        // test VI.Connect(PinML, path, mode)
        // test VI.ConnectDZ(PinML, mode)
        for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) 
        {
            for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx) 
            {
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
                if (VI.GetConnectPath(pins).AnyEqual(VI_TO_DUT))
                {
                    CHECK_MASK(expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                }
                else
                {
                    //disconnected
                    unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
                    CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
                }
                CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_LOZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                if ((VI_MODE_VM != hsModes[mdx]) && (VI_MODE_THROUGH != hsModes[mdx]))
                {
                    VI.Connect(pins, paths[pdx], hsModes[mdx]);
                    VI.ConnectDZ(pins, lsModes[mdx]);

                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_DPS_REG2_CONNECTED[pinGroupType][mdx], RegRead(pins, AD5560_DPS_REG2), 0xFFFF8FFF);                CHECK_MASK(expPCL_CONNECT_CONNECTED[pinGroupType][mdx], RegRead(pins, PCL_CONNECT), 0xFFFFFFFF);
                    CHECK_MASK(expPCL_CONNECT_CONNECTED[pinGroupType][mdx], RegRead(pins, PCL_CONNECT), 0xFFFFFFFF);
                    CHECK_MASK(expSWITCH_CONTROL_CONNECTED[pinGroupType][mdx], RegRead(pins, SWITCH_CONTROL), 0xFFFFFFFF);

                    VI.SetSwitchMode(pins, VI_SWITCH_HOT);
                    VI.Gate(pins, VI_GATE_ON);
                    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_ON[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                    CHECK_MASK(expPCL_CONNECT_GATE_ON[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                    CHECK_MASK(expAD5560_DPS_REG1_GATE_ON[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                }
                else
                {
                    // VM or THROUGH only allowed in VI_GATE_OFF_HIZ
                    VI.Gate(pins, VI_GATE_OFF_HIZ);
                    VI.Connect(pins, paths[pdx], hsModes[mdx]);
                    VI.ConnectDZ(pins, lsModes[mdx]);

                    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                    CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                    if (VI.GetConnectPath(pins).AnyEqual(VI_TO_DUT))
                    {
                        CHECK_MASK(expAD5560_DPS_REG1_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                    }
                    else
                    {
                        //disconnected
                        unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
                        CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
                    }
                }
                CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
                CHECK_EQUAL(hsModes[mdx], VI.GetConnectMode(pins));
                CHECK_EQUAL(lsModes[mdx], VI.GetConnectDZMode(pins));
                CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
                if ((VI_MODE_VM != hsModes[mdx]) && (VI_MODE_THROUGH != hsModes[mdx]))
                {
                    VI.Gate(pins, VI_GATE_OFF_HIZ);
                    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_DPS_REG1_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                }
                else
                {
                    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                    CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                    if (VI.GetConnectPath(pins).AnyEqual(VI_TO_DUT))
                    {
                        CHECK_MASK(expAD5560_DPS_REG1_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                    }
                    else
                    {
                        //disconnected
                        unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
                        CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
                    }
                }

                VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
                CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
            
                CHECK_MASK(expPCL_CONNECT_GATE_OFF_HIZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                if ((VI_MODE_VM != hsModes[mdx]) && (VI_MODE_THROUGH != hsModes[mdx]))
                {
                    VI.Gate(pins, VI_GATE_ON);
                    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_ON[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                    CHECK_MASK(expPCL_CONNECT_GATE_ON[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                    CHECK_MASK(expAD5560_DPS_REG1_GATE_ON[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                }
                else
                {
                    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
                    CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
                    CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFF3); // Do not look to connect
                    if (VI.GetConnectPath(pins).AnyEqual(VI_TO_DUT))
                    {
                        CHECK_MASK(expAD5560_DPS_REG1_GATE_OFF_HIZ[pinGroupType], RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //AD5560_DPS_REG1_SW_INH
                    }
                    else
                    {
                        //disconnected
                        unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
                        CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
                    }
                    VI.Disconnect(pins); // Otherwise we can not change the gate setting in the next loop
                }
            }
        }

        // test Disconnect
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
        CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
        CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_LOZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
        CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFFF);

        // Test multiple site values
        VIConnectPathM1D pathM1D(pins.GetNumPins());
        VIConnectModeM1D hsModeM1D(pins.GetNumPins());
        VIConnectModeM1D lsModeM1D(pins.GetNumPins());
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);   
        
        pathM1D[(SITE)startSite] = VI_TO_DUT;
        pathM1D[(SITE)(startSite + 1)] = VI_TO_DUT;
        hsModeM1D[(SITE)startSite] = VI_MODE_LOCAL;
        hsModeM1D[(SITE)(startSite + 1)] = VI_MODE_THROUGH;
        lsModeM1D[(SITE)startSite] = VI_MODE_LOCAL;
        lsModeM1D[(SITE)(startSite + 1)] = VI_MODE_REMOTE;

        // test VI.Connect(PinM, path, mode)
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Connect(pins, pathM1D, hsModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(hsModeM1D, VI.GetConnectMode(pins));

        // test VI.ConnectDZ(PinM, path, mode)
        VI.ConnectDZ(pins, lsModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(lsModeM1D, VI.GetConnectDZMode(pins));

        // test Disconnect to restore the pin's setup to default
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);

        //Check if gate off is done automatically on a disconnect.
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), (AD5560_DPS_REG1_SW_INH));
        CHECK_MASK(0, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT));

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_CONNECT

#ifdef TEST_FORCE
// Test the Clamp/Force routines
TEST(Force)
{
    printf("Start! TEST(Force)\n");
    // run both on simulator and tester

    enum {gangSizeHUT = 5};
    const char* pinGroups[gangSizeHUT] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSizeHUT] = {1, 2, 4, 8, 16};
    bool ForceV[gangSizeHUT] = {true, true, true, true, true};
    double ForceValueDefault[gangSizeHUT] = {2.5, 2.5, 2.5, 2.5, 2.5};

    /* test using pinlist 
     * Gang16 is not executed here because it exceeds the maximal power consumption
     */
    for (int gangIdx = 0; gangIdx < gangSizeHUT-1; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

        int const forceControlLen(6);
        VIForceControlS forceControls[forceControlLen] = {
            VI_FORCE_APPLY,
            VI_FORCE_CONNECT,
            VI_FORCE_ENABLE,
            VI_FORCE_DISABLE,
            UTL_VOID,
            VI_FORCE_REMOVE};
        unsigned int expPclGateConnect[forceControlLen] = {
            PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT,
            PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT,
            PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT,
            PCL_CONNECT_CON_FRC,
            PCL_CONNECT_CON_FRC,
            0};

        // test forcing voltage for VIS mode
        int const vrangeLen(12);
        double const vforces[vrangeLen]     =   {  18.0,    1.0,    2.6,    6.1,    0.0,    2.6,    6.1, 18.0,   18.0,    18.0,     18.0,      18.0};
        double const vrangeshw[vrangeLen]   =   {  20.0,    2.5,    6.0,   20.0,    2.5,    6.0,   20.0, 20.0,   20.0,    20.0,     20.0,      20.0};
        double const iclampsMax[vrangeLen]  =   { 0.025,   1.00,  0.500,  0.025,  0.100,   0.50,  0.025,  0.025,  0.0025,  0.00025,  0.000025,  0.000005};
        double const iclampsMin[vrangeLen]  =   {-0.025, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025, -0.025, -0.0025, -0.00025, -0.000025, -0.000005};
        // The values for the IClamp in HW are different from the properties
        double const iclampsMaxHW[vrangeLen] =  { 0.025,   1.00,  0.500,  0.025,  0.100,   0.50,  0.025,  0.025,  0.0025,  0.00025,  0.000025,  0.000005};
        double const iclampsMinHW[vrangeLen] =  {-0.025, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025, -0.025, -0.0025, -0.00025, -0.000025, -0.000005};
        double const imRanges[vrangeLen]     =  { 0.025,   1.00,  0.500,  0.025,   1.00,   0.50,  0.025,  0.025,  0.0025,  0.00025,  0.000025,  0.000005};
        int const expectedAD5560_DPS_REG1[vrangeLen] = {VIS72::VI::AD5560::AD5560_DPS_REG1_I_25MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_1A,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_500MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_25MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_1A,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_500MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_25MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_25MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_2_5MA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_250UA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_25UA,
                                                        VIS72::VI::AD5560::AD5560_DPS_REG1_I_5UA};
        int const expectedPCL_CONNECT_FORCEV = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_DISABLE;
        unsigned int siteVectorTable[][2]={{0,1},{1,2}}; // list of indexes of above tables, to access sites non scalar.
        unsigned int numSiteVectors = sizeof(siteVectorTable)/sizeof(siteVectorTable[0]);

        for (int vdx = 0; vdx < vrangeLen; ++vdx)
        {
            double force = vforces[vdx];
            double rangehw = vrangeshw[vdx];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            double iclampMax((vdx < 7) ? (iclampsMax[vdx] * gangMultiplier) : iclampsMax[vdx]);
            double iclampMin((vdx < 7) ? (iclampsMin[vdx] * gangMultiplier) : iclampsMin[vdx]);
            double imRange  ((vdx < 7) ? (imRanges[vdx] * gangMultiplier)   : imRanges[vdx]);

            int expAD5560_FIN_DAC_X1 = FORCEV2HEX(force);
            int expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[vdx];
            int expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);
            int expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);

            if (vdx == 0)
            {
                //when using new channel: Force to FORCEV and fixed im range
                VI.ForceV(pins, force);
                VI.SetMeasureIRange(pins, imRange);
            }

            VI.ForceV(pins, force);

            if (vdx >= 7)
            {
                // apply the low current ranges
                VI.SetMeasureIRange(pins, imRange);
            }
            VI.SetClampsI (pins, iclampMax, iclampMin);

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT |PCL_CONNECT_PCL_MODE));
        }
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);   

        // Non scalar test
        VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
        for (int sdx = 0; sdx < numSiteVectors; ++sdx)
        {
            unsigned int idxSite1(siteVectorTable[sdx][0]);
            unsigned int idxSite2(siteVectorTable[sdx][1]);

            FloatM force = vforces[idxSite1];
            FloatM rangehw = vrangeshw[idxSite1];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[(SITE)(startSite + 1)] = vforces[idxSite2];
            rangehw[(SITE)(startSite + 1)] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            iclampMax[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[(SITE)(startSite + 1)] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[(SITE)(startSite + 1)] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

            // Test ForceV(PinML, FloatM1D)
            VI.SetClampsI (pins, iclampMax, iclampMin);
            VI.ForceV(pins, force);

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT |PCL_CONNECT_PCL_MODE));
        }

        for (int vdx = 0; vdx < vrangeLen; ++vdx)
        {
            double force = vforces[vdx];
            double rangehw = vrangeshw[vdx];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            double iclampMax((vdx < 7) ? (iclampsMax[vdx] * gangMultiplier) : iclampsMax[vdx]);
            double iclampMin((vdx < 7) ? (iclampsMin[vdx] * gangMultiplier) : iclampsMin[vdx]);
            double imRange  ((vdx < 7) ? (imRanges[vdx] * gangMultiplier)   : imRanges[vdx]);

            int expAD5560_FIN_DAC_X1 = FORCEV2HEX(force);
            int expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[vdx];
            int expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);
            int expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);

            if (vdx == 0)
            {
                VI.SetMeasureIRange(pins, imRange);
            }

            // Test ForceV(PinML, FloatM1D, FloatM1D)
            VI.ForceV(pins, force, force + 0.5);
            VI.SetClampsI (pins, iclampMax, iclampMin);

            if (vdx >= 7)
            {
                // apply the low current ranges
                VI.SetMeasureIRange(pins, imRange);
            }

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
        }

        // Non scalar test
        VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
        for (int sdx = 0; sdx < numSiteVectors; ++sdx)
        {
            unsigned int idxSite1(siteVectorTable[sdx][0]);
            unsigned int idxSite2(siteVectorTable[sdx][1]);

            FloatM force = vforces[idxSite1];
            FloatM rangehw = vrangeshw[idxSite1];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[(SITE)(startSite + 1)] = vforces[idxSite2];
            rangehw[(SITE)(startSite + 1)] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging
            iclampMax[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[(SITE)(startSite + 1)] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[(SITE)(startSite + 1)] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

            VI.SetClampsI (pins, iclampMax, iclampMin);

            // Test ForceV(PinML, FloatM1D, FloatM1D)
            VI.ForceV(pins, force, force + 0.5);

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT |PCL_CONNECT_PCL_MODE));
        }

        for (int vdx = 0; vdx < vrangeLen; ++vdx)
        {
            double force = vforces[vdx];
            double rangehw = vrangeshw[vdx];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            double iclampMax((vdx < 7) ? (iclampsMax[vdx] * gangMultiplier) : iclampsMax[vdx]);
            double iclampMin((vdx < 7) ? (iclampsMin[vdx] * gangMultiplier) : iclampsMin[vdx]);
            double imRange  ((vdx < 7) ? (imRanges[vdx] * gangMultiplier)   : imRanges[vdx]);

            int expAD5560_FIN_DAC_X1 = FORCEV2HEX(force);
            int expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[vdx];
            int expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);
            int expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I)>>11]);

            if (vdx == 0)
            {
                VI.SetMeasureIRange(pins, imRange);
            }

            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclampMax, iclampMin);
            if (vdx >= 7)
            {
                // apply the low current ranges
                VI.SetMeasureIRange(pins, imRange);
            }

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
        }

        // Non scalar test
        VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
        for (int sdx = 0; sdx < numSiteVectors; ++sdx)
        {
            unsigned int idxSite1(siteVectorTable[sdx][0]);
            unsigned int idxSite2(siteVectorTable[sdx][1]);

            FloatM force = vforces[idxSite1];
            FloatM rangehw = vrangeshw[idxSite1];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[(SITE)(startSite + 1)] = vforces[idxSite2];
            rangehw[(SITE)(startSite + 1)] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            iclampMax[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[(SITE)(startSite + 1)] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[(SITE)(startSite + 1)] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclampMax, iclampMin);

            //Check properties
            CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
            CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
            CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

            //Check HW registers
            CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I | AD5560_DPS_REG1_SW_INH);
            CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
            CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT |PCL_CONNECT_PCL_MODE));
        }

        for (int vdx = 0; vdx < vrangeLen; ++vdx)
        {
            double force = vforces[vdx];
            double rangehw = vrangeshw[vdx];
            // For the lower current ranges there is no ganging specified, to improve measure accuracy.
            double iclampMax((vdx < 7) ? (iclampsMax[vdx] * gangMultiplier) : iclampsMax[vdx]);
            double iclampMin((vdx < 7) ? (iclampsMin[vdx] * gangMultiplier) : iclampsMin[vdx]);
            double imRange  ((vdx < 7) ? (imRanges[vdx] * gangMultiplier)   : imRanges[vdx]);

            int expAD5560_FIN_DAC_X1 = FORCEV2HEX(force);
            int expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[vdx];
            int expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I) >>11]);
            int expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[vdx],RSENSE[(expAD5560_DPS_REG1 & AD5560_DPS_REG1_I) >>11]);

            if (vdx == 0)
            {
                VI.SetMeasureIRange(pins, imRange);
            }

            for (int kdx = 0; kdx < forceControlLen; ++kdx)
            {
                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                VI.Force(
                    pins,
                    VI_FORCE_V,
                    force,
                    force + 0.5, // voltage force range
                    imRange, // current measure range
                    iclampMax,
                    iclampMin,
                    forceControls[kdx]);

                CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
                CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
                CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
                CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I);
                CHECK_MASK((kdx==5) ? 0 : AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
                if((VI_FORCE_DISABLE != forceControls[kdx]) && (VI_FORCE_REMOVE != forceControls[kdx]) && (UTL_VOID != forceControls[kdx]))
                {
                    CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
                }
                CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
                CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
            }
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);

            VI.Gate(pins, VI_GATE_OFF_LOZ);
            VI.Disconnect(pins);

            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
        }

        // Non scalar test
        if (gangMultiplier<8) // gang 8 results in power overload
        {
            VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
            for (int sdx = 0; sdx < numSiteVectors; ++sdx)
            {
                unsigned int idxSite1(siteVectorTable[sdx][0]);
                unsigned int idxSite2(siteVectorTable[sdx][1]);

                FloatM force = vforces[idxSite1];
                FloatM rangehw = vrangeshw[idxSite1];
                // For the lower current ranges there is no ganging specified, to improve measure accuracy.
                FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
                FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
                FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

                IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
                IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
                IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
                IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

                force[(SITE)(startSite + 1)] = vforces[idxSite2];
                rangehw[(SITE)(startSite + 1)] = vrangeshw[idxSite2];
                // For thelower current ranges there is no ganging specified, to improve measure accuracy.
                iclampMax[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
                iclampMin[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
                imRange[(SITE)(startSite + 1)] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

                expAD5560_FIN_DAC_X1[(SITE)(startSite + 1)] = FORCEV2HEX(vforces[idxSite2]);
                expAD5560_DPS_REG1[(SITE)(startSite + 1)] = expectedAD5560_DPS_REG1[idxSite2];
                expAD5560_CLL_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
                expAD5560_CLH_DAC_X1[(SITE)(startSite + 1)] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

                for (int kdx = 0; kdx < forceControlLen; ++kdx)
                {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                    VI.Force(
                        pins,
                        VI_FORCE_V,
                        force,
                        force + 0.5, // voltage force range
                        imRange, // current measure range
                        iclampMax,
                        iclampMin,
                        forceControls[kdx]);

                    //Check properties
                    CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
                    CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
                    CHECK_CLOSE(iclampMax, VI.GetClampImax(pins), 1e-10);
                    CHECK_CLOSE(iclampMin, VI.GetClampImin(pins), 1e-10);
                    CHECK_CLOSE(imRange, VI.GetMeasureIRange(pins), 1e-10);

                    //Check HW registers
                    CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_I);
                    CHECK_MASK((kdx==5) ? 0 : AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
                    if((VI_FORCE_DISABLE != forceControls[kdx]) && (VI_FORCE_REMOVE != forceControls[kdx]) && (UTL_VOID != forceControls[kdx]))
                    {
                        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
                    }
                    CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
                    CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                    CHECK_MASK(expectedPCL_CONNECT_FORCEV, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT |PCL_CONNECT_PCL_MODE));
                }
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);

                VI.Gate(pins, VI_GATE_OFF_LOZ);
                VI.Disconnect(pins);

                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }
        }

        /* test forcing current doesn't work for gang2 because pinmap doesn't support this
         * channels for multiple sites use same physical PCL channels
         * ie: pinGroupGangBy2  ->  site1:@Slot0.VI_41  site2:@Slot0.VI_43
         *      site 1 in gang2 uses ch41 and ch42 and both pcl channels of that group.
         *      site 1 in gang2 uses ch43 and ch42 and both pcl channels of that group.
         * 2 pcl channels are shared with 8 dps channels. So the pinmap for the hut
         * is not suitable to do PCL gang 2 on 2 sites.
         */
        if (gangMultiplier < 2)
        {
            int const irangeLen(3);
            double const iforces[irangeLen] =   {0.01, -0.01, -0.201};
            double const iranges[irangeLen] =   {0.011, -0.011, -0.202};
            double const irangeshw[irangeLen] = {0.2,  -0.2,  -1.0};
            double const vclamp(MAX_VOLTAGE);
            double const vclamphw(MAX_VOLTAGE);
            double const expVclampMax(VIS72::VI::MAX_V_FI);
            double const expVclampMin(VIS72::VI::MIN_V_FI);

            const unsigned int PCL_CONNECT_PCL_MODE_Q2_ENABLE = 0x00000001;
            const unsigned int PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE = 0x00000002;
            const unsigned int PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE = 0x00000003;

            const int expectedPCL_CONNECT[irangeLen] = {PCL_CONNECT_PCL_MODE_Q2_ENABLE,
                                                        PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE,
                                                        PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE};
            const unsigned int expectedPCL_SET_CURRENT[irangeLen] = {0x280, 0x280, 0x3121};

            for (int idx = 0; idx < irangeLen; ++idx)
            {
                double const force(iforces[idx] * GetPclGangMultiplier(gangMultiplier));
                double const range(iranges[idx] * GetPclGangMultiplier(gangMultiplier));
                double const rangehw(irangeshw[idx] * GetPclGangMultiplier(gangMultiplier));
                // Test ForceI(PinML, FloatM1D)
                VI.SetClampsV(pins, vclamp, -vclamp);
                VI.ForceI(pins, force);
                CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expectedPCL_CONNECT[idx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expectedPCL_SET_CURRENT[idx], RegRead(pins, PCL_SET_CURRENT));

                // Test ForceI(PinML, FloatM1D, FloatM1D)
                VI.ForceI(pins, force, range);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expectedPCL_CONNECT[idx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expectedPCL_SET_CURRENT[idx], RegRead(pins, PCL_SET_CURRENT));
                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_I, force, range, vclamp);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expectedPCL_CONNECT[idx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expectedPCL_SET_CURRENT[idx], RegRead(pins, PCL_SET_CURRENT));
                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_I, force, range, vclamp, -vclamp);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expectedPCL_CONNECT[idx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expectedPCL_SET_CURRENT[idx], RegRead(pins, PCL_SET_CURRENT));

                for (int kdx = 0; kdx < forceControlLen; ++kdx)
                {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                    VI.Force(
                      pins,
                      VI_FORCE_I,
                      force,
                      range, // current force range
                      3.6,           // voltage measure range
                      vclamp,
                      -vclamp,
                      forceControls[kdx]);

                    // wait for the force to settle 
                    TIME.Wait(0.020); //Wait for 20 mSec. 1mS Fail. 10mS Passed. 5mS Failed.
                    CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                    CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                    CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                    CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                    //Check HW registers
                    CHECK_MASK(expectedPCL_CONNECT[idx] | expPclGateConnect[kdx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                    CHECK_EQUAL(expectedPCL_SET_CURRENT[idx], RegRead(pins, PCL_SET_CURRENT));
                }
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                VI.Disconnect(pins);
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);

            }
            
            // Non scalar test
            for (int sdx = 0; sdx < numSiteVectors; ++sdx)
            {
                unsigned int idxSite1(siteVectorTable[sdx][0]);
                unsigned int idxSite2(siteVectorTable[sdx][1]);

                FloatM force(iforces[idxSite1] * GetPclGangMultiplier(gangMultiplier));
                FloatM range(iranges[idxSite1] * GetPclGangMultiplier(gangMultiplier));
                FloatM rangehw(irangeshw[idxSite1] * GetPclGangMultiplier(gangMultiplier));
                IntM expPCL_CONNECT = expectedPCL_CONNECT[idxSite1];
                IntM expPCL_SET_CURRENT = expectedPCL_SET_CURRENT[idxSite1];

                force[(SITE)(startSite + 1)] = (iforces[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                range[(SITE)(startSite + 1)] = (iranges[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                rangehw[(SITE)(startSite + 1)] = (irangeshw[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                expPCL_CONNECT[(SITE)(startSite + 1)] = expectedPCL_CONNECT[idxSite2];
                expPCL_SET_CURRENT[(SITE)(startSite + 1)] = expectedPCL_SET_CURRENT[idxSite2];

                // Test ForceI(PinML, FloatM1D)
                VI.SetClampsV(pins, vclamp, -vclamp);
                VI.ForceI(pins, force);
                CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expPCL_CONNECT, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expPCL_SET_CURRENT, RegRead(pins, PCL_SET_CURRENT));


                // Test ForceI(PinML, FloatM1D, FloatM1D)
                VI.ForceI(pins, force, range);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expPCL_CONNECT, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expPCL_SET_CURRENT, RegRead(pins, PCL_SET_CURRENT));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_I, force, range, vclamp);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expPCL_CONNECT, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expPCL_SET_CURRENT, RegRead(pins, PCL_SET_CURRENT));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_I, force, range, vclamp, -vclamp);
                CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                //Check HW registers
                CHECK_MASK(expPCL_CONNECT, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                CHECK_EQUAL(expPCL_SET_CURRENT, RegRead(pins, PCL_SET_CURRENT));

                for (int kdx = 0; kdx < forceControlLen; ++kdx)
                {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                    VI.Force(
                      pins,
                      VI_FORCE_I,
                      force,
                      range, // current force range
                      3.6,           // voltage measure range
                      vclamp,
                      -vclamp,
                      forceControls[kdx]);

                    CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
                    CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
                    CHECK_CLOSE(expVclampMax, VI.GetClampVmax(pins), 1e-10);
                    CHECK_CLOSE(expVclampMin, VI.GetClampVmin(pins), 1e-10);

                    //Check HW registers
                    CHECK_MASK(expPCL_CONNECT | expPclGateConnect[kdx], RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT | PCL_CONNECT_PCL_MODE));
                    CHECK_EQUAL(expPCL_SET_CURRENT, RegRead(pins, PCL_SET_CURRENT));
                }
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                VI.Disconnect(pins);
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }
        }
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
        //configure channel for default value
        if (ForceV[gangIdx])
        {
            VI.Force(pins, VI_FORCE_V, ForceValueDefault[gangIdx], ForceValueDefault[gangIdx], 1.0 * gangMultiplier, -0.1 * gangMultiplier);
        }
        else
        {
            VI.ForceI(pins, ForceValueDefault[gangIdx]);
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.SetMeasureVRange(pins, 10); // To get MV in  10V

        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_FORCE

#ifdef TEST_FORCE_WITH_IRANGE_ICLAMP
// Test the Force routines with measIRange and IClamps. 
TEST(ForceWithIRangeIClamp)
{
    printf("Start! TEST(Force with IRange and IClamp)\n");
    // run both on simulator and tester
    
    double const iranges[] =   {5e-6, 25e-6, 250e-6, 2.5e-3, 25e-3};
    const char* pinGroups[] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};

    for (int gangIdx = 0; gangIdx < (sizeof(pinGroups)/sizeof(pinGroups[0])); ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);

        for (int rangeIdx = 0; rangeIdx < sizeof(iranges)/sizeof(iranges[0]); ++rangeIdx)
        {
            double imRange = iranges[rangeIdx];
            
            VI.Force(pins, VI_FORCE_V, 0, 20, imRange, imRange, -imRange, UTL_VOID);
            CHECK_EQUAL(imRange, VI.GetMeasureIRange(pins));
            CHECK_EQUAL(imRange, VI.GetClampImax(pins));
            CHECK_EQUAL(-imRange, VI.GetClampImin(pins));
            CHECK_EQUAL(20, VI.GetForceVRange(pins));
        }
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_FORCE_WITH_IRANGE_ICLAMP

#ifdef TEST_LOADBOARD
// Test the Measure Routines: force voltage and measure current to test each resistor
TEST(Loadboard)
{
    printf("Start! TEST(Loadboard)\n");

    // run both on simulator and tester

    /* The Clamp current for Pin14 6V Range is set to 323mA, this is the max value possible. Otherwise a pwr alarm will be raised!
     */
    enum { size = 15 };
    const char * pinNames[size]  = {"pin1", "pin2", "pin3", "pin4", "pin5", "pin6",  "pin6",  "pin9",  "pin9",  "pin11", "pin11", "pin13", "pin13", "pin14", "pin14" };
    const char * hawkChans[size] = {"44,50","45,51","46,52","47,53","48,54","49,55", "49,55", "40,42", "40,42", "16,20", "16,20", "56,64", "56,64", "0,24",  "0,24"  };
    double const resVals[size]   = {1e6,    2e5,    2e4,    2e3,    200.0,  16.0,    16.0,    8.0,     8.0,     4.0,     4.0,     2.0,     2.0,     1.0,     1.0     };
    double const vForces[size]   = {5.0,    5.0,    5.0,    5.0,    5.0,    6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5     };
    double const vfRanges[size]  = {20.0,   20.0,   20.0,   20.0,   20,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5     };
    double const imRanges[size]  = {5e-6,   25e-6,  250e-6, 2.5e-3, 25e-3,  0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0     };
    double const iClMaxs[size]   = {5e-6,   25e-6,  250e-6, 2.5e-3, 25e-3,  0.5,     1.0,     0.375,   0.375,   0.375,   0.375,   0.375,   0.375,   0.323,   0.375   };
    double const iClMins[size]   = {-5e-6,  -25e-6, -250e-6,-2.5e-3,-25e-3, -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1    };
    int const samples[size]      = {64,     64,     4,      4,      4,      4,       4,       4,       4,       4,       4,       4,       4,       4,       4       };
    int const gangs[size]        = {1,      1,      1,      1,      1,      1,       1,       2,       2,       4,       4,       8,       8,       16,      16      };
    const char * resNames[size]  = {"R7",   "R8",   "R9",   "R10",  "R11",  "R12,13","R12,13","R6",    "R6",    "R5",    "R5",    "R4",    "R4",    "R2, R3","R2, R3"};

    VI_MEASURE_MODE const measMode(VI_MEASURE_AVERAGE);
    MEASURE_METHOD const measMethod(MEASURE_PARALLEL);
    
    double const loadBoardTimeOut = 1.0;

    VI.SetTimeout(loadBoardTimeOut); // 1.0 sec
    CHECK_EQUAL(loadBoardTimeOut, VI.GetTimeout());

    // test using pinlist
    for (int idx = 0; idx < size; ++idx) 
    {
        std::string const pinName(pinNames[idx]);
        PinM const pin(pinNames[idx]);
        unsigned int const gangMultiplier(gangs[idx]);
        double const vForce(vForces[idx]);
        double const vfRange(vfRanges[idx]);
        double const imRange(imRanges[idx] * gangMultiplier);
        double const iClMax(iClMaxs[idx] * gangMultiplier);
        double const iClMin(iClMins[idx] * gangMultiplier);
        double const resistorVal(resVals[idx]);
        int const measSample(samples[idx]);
        int const samplesAverageCount(1024);
        double const expectedValMV(vForce);
        double const resolutionMV(expectedValMV * 0.1); // 10% of expected value
        double const expectedVal(vForce/resistorVal);
        double const resolution(expectedVal * 0.1); // 10% of expected value

        if (isDebug())
        {
            std::cout << std::endl << "pin= " << pinNames[idx]
                << ", hawkChan= " << hawkChans[idx]
                << ", vForce= " << vForce
                << " V, ResistorName= " << resNames[idx]
                << ", ResistorVal= " << resistorVal
                << " Ohm, expectedVal= " << expectedVal
                << " A, ganging= " << gangMultiplier
                << ", vfRange= " << vfRange
                << " V, imRange= " << imRange
                << " A" << std::endl;
        }
        
        FloatS1D max;
        FloatS1D min;

        VI.InitializeMeasure(pin);
        VI.SetAccuracy(pin, VI_ACCURACY_LOW);
        
        VI.ForceV(pin, vForce, vfRange);
        VI.SetMeasureIRange(pin, imRange);
        VI.SetClampsI(pin, iClMax, iClMin);
        TIME.Wait(0.1); //Wait for 0.1 sec

        VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pin, VI_MODE_REMOTE);
        VI.Gate(pin, VI_GATE_ON);

        VI.SetMeasureMethod(measMethod);

        VI.ForceV(pin, vForce, vfRange);
        CHECK_EQUAL(vForce, VI.GetForceV(pin));

//MV
        {
            if (loadBoardTimeOut < (delayPerSample * samplesAverageCount * measSample))
            {
                VI.SetTimeout(delayPerSample * samplesAverageCount * measSample * 1.1); // depends on samples and average count
            }
            
            VI.ClearMeasurements(pin);
            VI.SetMeasureSamples(pin, measSample);
            FloatM delay(UTL_VOID);
            VI.SetSamplesAverageCount(pin, samplesAverageCount);
            VI.SetMeasureDelay(pin, delay);
            CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pin));
            // start measure
            VI.StartMeasure(
                pin,
                VI_MEASURE_V,
                measMode,
                vfRange,
                measSample,
                delayPerSample * samplesAverageCount,
                samplesAverageCount);
            CHECK_EQUAL(false, VI.Wait(pin));
            CHECK_EQUAL(delayPerSample * samplesAverageCount, VI.GetMeasureDelay(pin));
            VI.SetTimeout(loadBoardTimeOut);

            // read measure count and average
            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pin));
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pin));
            FloatM1D utlVoidM1D(1);
            utlVoidM1D = UTL_VOID;
            FloatM1D simValues(1);
            simValues = expectedValMV;
            FloatM1D Results;
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pin, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(measSample, UnsignedResults);
            VI.ReadMeasureAverage(pin, Results, simValues);
            CHECK_CLOSE(expectedValMV, Results, resolutionMV);
            VI.ClearMeasurements(pin);
        }
        
        LTXC::Cosmos::MicroSecDelay::wait(2500); // wait for 0.0025s

//MI
        {
            if (loadBoardTimeOut < (delayPerSample * samplesAverageCount * measSample))
            {
                VI.SetTimeout(delayPerSample * samplesAverageCount * measSample * 1.1); // depends on samples and average count
            }
            
            VI.ClearMeasurements(pin);
            VI.SetMeasureSamples(pin, measSample);
            VI.SetSamplesAverageCount(pin, samplesAverageCount);
            VI.SetMeasureDelay(pin, delayPerSample * samplesAverageCount);
            // start measure
            VI.StartMeasure(
                pin,
                VI_MEASURE_I,
                measMode);
            CHECK_EQUAL(false, VI.Wait(pin));
            VI.SetTimeout(loadBoardTimeOut);
            CHECK_EQUAL(imRange, VI.GetMeasureIRange(pin));

            // read measure count and average
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pin));
            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pin));
            FloatM1D utlVoidM1D(1);
            utlVoidM1D = UTL_VOID;
            FloatM1D simValues(1);
            simValues = expectedVal;
            FloatM1D Results;
            UnsignedM1D UnsignedResultsMI;
            VI.ReadMeasureCount(pin, UnsignedResultsMI, utlVoidM1D);
            CHECK_EQUAL(measSample, UnsignedResultsMI);
            VI.ReadMeasureAverage(pin, Results, simValues);
            CHECK_CLOSE(expectedVal, Results, resolution);
            VI.ClearMeasurements(pin);
        }

        // In case of high current ranges, switch back to low current ranges and check current
        if (imRange > MAX_I_FV2)
        {
            double const lowCurrentRanges[]  = {5e-6,   25e-6,  250e-6, 2.5e-3, 25e-3};
            
            for (int iLowCurrentRange=0; iLowCurrentRange < (sizeof(lowCurrentRanges)/sizeof(lowCurrentRanges[0]));++iLowCurrentRange)
            {
                for (int iLowHigh=0; iLowHigh<2; ++iLowHigh)
                {
                    // iLowHigh==0 means do the low current range
                    // iLowHigh==1 means go back to ganged current range
                    double measureIRange(iLowHigh==0 ? lowCurrentRanges[iLowCurrentRange] : imRange);
                    
                    VI.SetMeasureIRange(pin, measureIRange);
                    CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pin));

                    LTXC::Cosmos::MicroSecDelay::wait(2500); // wait for 0.0025s

                    //MI
                    {
                        if (loadBoardTimeOut < (delayPerSample * samplesAverageCount * measSample))
                        {
                            VI.SetTimeout(delayPerSample * samplesAverageCount * measSample * 1.1); // depends on samples and average count
                        }

                        VI.ClearMeasurements(pin);
                        VI.SetMeasureSamples(pin, measSample);
                        VI.SetMeasureDelay(pin, delayPerSample * samplesAverageCount);
                        VI.SetSamplesAverageCount(pin, samplesAverageCount);
                        // start measure
                        VI.StartMeasure(
                            pin,
                            VI_MEASURE_I,
                            measMode
                        );
                        CHECK_EQUAL(false, VI.Wait(pin));
                        VI.SetTimeout(loadBoardTimeOut);
                        CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pin));

                        // read measure count and average
                        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pin));
                        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pin));
                        FloatM1D utlVoidM1D(1);
                        utlVoidM1D = UTL_VOID;
                        FloatM1D simValues(1);
                        simValues = expectedVal;
                        FloatM1D Results;
                        UnsignedM1D UnsignedResultsMI;
                        VI.ReadMeasureCount(pin, UnsignedResultsMI, utlVoidM1D);
                        CHECK_EQUAL(measSample, UnsignedResultsMI);
                        VI.ReadMeasureAverage(pin, Results, simValues);
                        if (iLowHigh==0)
                        {
                            double expLowCurrent = measureIRange * 1.1;
                            double tolerance = expLowCurrent *.05;
                            CHECK_CLOSE(expLowCurrent, Results, tolerance);
                        }
                        else
                        {
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        VI.ClearMeasurements(pin);
                    }
                }
            }
        }

        VI.Gate(pin, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pin);
        VI.ConnectDZ(pin, VI_MODE_LOCAL);

        CHECK_MASK( 0, RegRead(pin, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pin, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pin, ADC_EVENTS_SKIPPED));
        RegWrite(pin, EVENTS_SKIPPED, 0);
        RegWrite(pin, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pin, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_LOADBOARD

#ifdef TEST_LOADBOARD_CLAMP
// Test the Measure Routines: force voltage and measure current to test each resistor
TEST(LoadboardClamp)
{
    printf("Start! TEST(LoadboardClamp)\n");

    // run on tester

    /* The Clamp current for Pin14 6V Range is set to 323mA, this is the max value possible. Otherwise a pwr alarm will be raised!
     */
    enum { size = 11 };
    const char * pinNames[size]  = {"pin5", "pin6",  "pin6",  "pin9",  "pin9",  "pin11", "pin11", "pin13", "pin13", "pin14", "pin14" };
    const char * hawkChans[size] = {"48,54","49,55", "49,55", "40,42", "40,42", "16,20", "16,20", "56,64", "56,64", "0,24",  "0,24"  };
    double const resVals[size]   = {200.0,  16.0,    16.0,    8.0,     8.0,     4.0,     4.0,     2.0,     2.0,     1.0,     1.0     };
    double const vForces[size]   = {5.0,    6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5     };
    double const vfRanges[size]  = {20,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5     };
    double const imRanges[size]  = {25e-3,  0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0     };
    double const iClMaxs[size]   = {25e-3,  0.5,     1.0,     0.375,   0.375,   0.375,   0.375,   0.375,   0.375,   0.323,   0.375   };
    double const iClMins[size]   = {-25e-3, -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1    };
    int const samples[size]      = {4,      4,       4,       4,       4,       4,       4,       4,       4,       4,       4       };
    int const gangs[size]        = {1,      1,       1,       2,       2,       4,       4,       8,       8,       16,      16      };
    const char * resNames[size]  = {"R11",  "R12,13","R12,13","R6",    "R6",    "R5",    "R5",    "R4",    "R4",    "R2, R3","R2, R3"};

    VI_MEASURE_MODE const measMode(VI_MEASURE_AVERAGE);
    MEASURE_METHOD const measMethod(MEASURE_PARALLEL);
    
    double const loadBoardTimeOut = 1.0;

    VI.SetTimeout(loadBoardTimeOut); // 1.0 sec
    CHECK_EQUAL(loadBoardTimeOut, VI.GetTimeout());
    
    PinML const pin13dupe("pin13dupe");
    VI.SetConfigIndependent(pin13dupe); //This enable pin13(pinGroupGangBy8) to config again
    PinML const pin13("pin13");
    VI.SetConfigIndependent(pin13); 
    VI.SetConfig(pin13, 20, 0.2);

    // test using pinlist
    for (int idx = 0; idx < size; ++idx) 
    {
        std::string const pinName(pinNames[idx]);
        PinM const pin(pinNames[idx]);
        unsigned int const gangMultiplier(gangs[idx]);
        double const vForce(20);
        double const vfRange(20);
        double const imRange(0.025);
        double const iClMax(iClMaxs[idx]);
        double const iClMin(iClMins[idx]);
        double const resistorVal(resVals[idx]);
        int const measSample(samples[idx]);
        int const samplesAverageCount(1024);
        double const expectedValMI(imRange*1.1);
        double const resolutionMI(expectedValMI * 0.05); // 5% of expected value

        if (isDebug())
        {
            std::cout << std::endl << "pin= " << pinNames[idx]
                << ", hawkChan= " << hawkChans[idx]
                << ", vForce= " << vForce
                << " V, ResistorName= " << resNames[idx]
                << ", ResistorVal= " << resistorVal
                << " Ohm, expectedValMI= " << expectedValMI
                << " A, ganging= " << gangMultiplier
                << ", vfRange= " << vfRange
                << " V, imRange= " << imRange
                << " A" << std::endl;
        }
        
        FloatS1D max;
        FloatS1D min;

        VI.SetConfigIndependent(pin);
        VI.SetConfig(pin, 20, 0.025);
        VI.InitializeMeasure(pin);
        VI.SetAccuracy(pin, VI_ACCURACY_LOW);
        
        VI.ForceV(pin, vForce, vfRange);
        VI.SetMeasureIRange(pin, imRange);
        VI.SetClampsI(pin, iClMax, iClMin);
        TIME.Wait(0.1); //Wait for 0.1 sec

        VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pin, VI_MODE_REMOTE);
        VI.Gate(pin, VI_GATE_ON);

        VI.SetMeasureMethod(measMethod);

        VI.ForceV(pin, vForce, vfRange);
        CHECK_EQUAL(vForce, VI.GetForceV(pin));

//MI
        {
            if (loadBoardTimeOut < (delayPerSample * samplesAverageCount * measSample))
            {
                VI.SetTimeout(delayPerSample * samplesAverageCount * measSample * 1.1); // depends on samples and average count
            }
            
            VI.ClearMeasurements(pin);
            VI.SetMeasureSamples(pin, measSample);
            VI.SetMeasureDelay(pin, delayPerSample * samplesAverageCount);
            VI.SetSamplesAverageCount(pin, samplesAverageCount);
            // start measure
            VI.StartMeasure(
                pin,
                VI_MEASURE_I,
                measMode
            );
            CHECK_EQUAL(false, VI.Wait(pin));
            VI.SetTimeout(loadBoardTimeOut);
            CHECK_EQUAL(imRange, VI.GetMeasureIRange(pin));

            // read measure count and average
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pin));
            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pin));
            FloatM1D utlVoidM1D(1);
            utlVoidM1D = UTL_VOID;
            FloatM1D simValues(1);
            simValues = expectedValMI;
            FloatM1D Results;
            UnsignedM1D UnsignedResultsMI;
            VI.ReadMeasureCount(pin, UnsignedResultsMI, utlVoidM1D);
            CHECK_EQUAL(measSample, UnsignedResultsMI);
            VI.ReadMeasureAverage(pin, Results, simValues);
            CHECK_CLOSE(expectedValMI, Results, resolutionMI);
            VI.ClearMeasurements(pin);
        }
        
        VI.Gate(pin, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pin);
        VI.ConnectDZ(pin, VI_MODE_LOCAL);
        
        VI.SetConfigIndependent(pin);
        VI.SetConfig(pin, 20, 0.025 * gangMultiplier);
        
        CHECK_MASK( 0, RegRead(pin, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pin, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pin, ADC_EVENTS_SKIPPED));
        RegWrite(pin, EVENTS_SKIPPED, 0);
        RegWrite(pin, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pin, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_LOADBOARD_CLAMP

#ifdef TEST_SEQUENCER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(Sequencer)
{
    printf("Start! TEST(Sequencer)\n");
    const char * pinNames[]  = {"pin1", "pin2", "pin3", "pin4", "pin5", "pin6",  "pin6",  "pin9",  "pin9",  "pin11", "pin11", "pin13", "pin13", "pin14", "pin14", "pin9",  };
    double const resVals[]   = {1e6,    2e5,    2e4,    2e3,    200.0,  16.0,    16.0,    8.0,     8.0,     4.0,     4.0,     2.0,     2.0,     1.0,     1.0,     8.0,     };
    double const vForces[]   = {5.0,    5.0,    5.0,    5.0,    5.0,    6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     };
    double const vfRanges[]  = {20.0,   20.0,   20.0,   20.0,   20,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     2.5,     6.0,     };
    double const imRanges[]  = {5e-6,   25e-6,  250e-6, 2.5e-3, 25e-3,  0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     1.0,     0.5,     };
    double const iClMaxs[]   = {5e-6,   25e-6,  250e-6, 2.5e-3, 25e-3,  0.5,     1.0,     0.375,   0.375,   0.375,   0.375,   0.375,   0.375,   0.323,   0.375,   0.375,   };
    double const iClMins[]   = {-5e-6,  -25e-6, -250e-6,-2.5e-3,-25e-3, -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    -0.1,    };
    int const samples[]      = {4,      4,      4,      4,      4,      4,       4,       4,       4,       4,       4,       4,       4,       4,       4,       4,       };
    int const gangs[]        = {1,      1,      1,      1,      1,      1,       1,       2,       2,       4,       4,       8,       8,       16,      16,      2,       };
    double const setTimes[]  = {0.3,    0.001,  0.001,  0.001,  0.001,  0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   0.001,   };

    VI_MEASURE_MODE const measMode(VI_MEASURE_AVERAGE);
    MEASURE_METHOD const measMethod(MEASURE_PARALLEL);
    
    double const loadBoardTimeOut = 1.0;

    VI.SetTimeout(loadBoardTimeOut); // 1.0 sec
    CHECK_EQUAL(loadBoardTimeOut, VI.GetTimeout());
    
    CHECK((sizeof(pinNames)/sizeof(pinNames[0]))==(sizeof(resVals)/sizeof(resVals[0])));

    for (int idx = 0; idx < sizeof(pinNames)/sizeof(pinNames[0]); ++idx) 
    {
        PinM const pin(pinNames[idx]);
        unsigned int const gangMultiplier(gangs[idx]);
        double const vForce(vForces[idx]);
        double const vfRange(vfRanges[idx]);
        double const imRange(imRanges[idx] * gangMultiplier);
        double const iClMax(iClMaxs[idx] * gangMultiplier);
        double const iClMin(iClMins[idx] * gangMultiplier);
        double const resistorVal(resVals[idx]);
        int const measSample(samples[idx]);
        int const samplesAverageCount(1024);
        double const expectedValMV(vForce);
        double const resolutionMV(expectedValMV * 0.1); // 10% of expected value
        double const expectedVal(vForce/resistorVal);
        double const resolution(expectedVal * 0.1); // 10% of expected value
        double const setlingTime(setTimes[idx]);
        
        FloatM2D simValues(1, measSample*2);
        simValues = expectedValMV;
        FloatM2D Results(1, measSample*2);

        VI.InitializeMeasure(pin);
        
        SEQ.DeleteAll();
        SEQ.BeginRecording("MySeq_vi");
        {
            FloatS1D max;
            FloatS1D min;

            VI.SetAccuracy(pin, VI_ACCURACY_LOW);

            VI.ForceV(pin, vForce, vfRange);
            VI.SetMeasureIRange(pin, imRange);
            VI.SetClampsI(pin, iClMax, iClMin);
            SEQ.Wait(0.1); //Wait for 0.1 sec

            VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ConnectDZ(pin, VI_MODE_REMOTE);
            VI.Gate(pin, VI_GATE_ON);

            //MV
            SEQ.Wait(setlingTime); //Wait
            VI.ClearMeasurements(pin);
            VI.StartMeasure(
                pin,
                VI_MEASURE_V,
                measMode,
                vfRange,
                measSample,
                delayPerSample * samplesAverageCount,
                samplesAverageCount);
            SEQ.Wait(delayPerSample * samplesAverageCount * (measSample+1) * 1.1);
            
            //MI
            VI.StartMeasure(
                pin,
                VI_MEASURE_I,
                measMode);
            SEQ.Wait(delayPerSample * samplesAverageCount * (measSample+1) * 1.1);

            VI.Gate(pin, VI_GATE_OFF_HIZ); // include force 0V
            VI.Disconnect(pin);
            VI.ConnectDZ(pin, VI_MODE_LOCAL);
        }
        SEQ.EndRecording();
        
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin));
        
        VI.ClearMeasurements(pin);
        SEQ.Start("MySeq_vi");
        if (SEQ.Wait())
        {
            SEQ.Stop();
        }

        VI.ReadMeasureSamples(pin, Results, simValues);

        VI.ClearMeasurements(pin);
        for (int i=0; i < measSample*2; ++i)
        {
            if (i < measSample)
            {
                //MV samples
                CHECK_CLOSE(expectedValMV, Results[0][i], resolutionMV);
            }
            else
            {
                //MI samples
                CHECK_CLOSE(expectedVal, Results[0][i], resolution);
            }
        }
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin));

        CHECK_MASK( 0, RegRead(pin, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pin, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pin, ADC_EVENTS_SKIPPED));
        RegWrite(pin, EVENTS_SKIPPED, 0);
        RegWrite(pin, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pin, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_SEQUENCER

#ifdef TEST_VFVM_CPU_TRIGGER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMCpuTrigger)
{
    printf("Start! TEST(VFVMCpuTrigger)\n");
    // run both on simulator and tester

    enum { vforceSize = 7, measMethodSize = 2, gangSize = 5, accModeSize = 2 };
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 12.0, 3.1, 1.0, 12.0 };
    double vfRanges[vforceSize] =       { 2.5, 2.5, 6.0, 20.0, 6.0, 2.5, 20.0 };
    double vmRanges[vforceSize] =       { 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 };
    double vmRangesChange[vforceSize] = { 10.0, 20.0, 20.0, 10.0, 10.0, 6.0, 10.0 };
    double vmRangesChange_NEG[vforceSize] = { -2.5, -2.5, -2.5, 11.0, -2.5, -2.5, 11.0 };
    double iClampsMax[vforceSize] =     { 1.000, 1.000, 0.500, 0.025, 0.500, 1.000, 0.025};
    double iClampsMin[vforceSize] =     { -0.100, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025 };
    VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[vforceSize] =       { 1, 1, 4, 4, 4, 1, 4 };
    int measSamplesChange[vforceSize] = { 1, 1, 6, 6, 6, 1, 6 };
    const int averageCount = 4;

    double vmRangesExp[accModeSize][vforceSize] =  
        {{ 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 },
         {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 }};
    double vmRangesChangeExp[accModeSize][vforceSize] =  
        {{ 10.0, 20.0, 20.0, 10.0, 10.0, 10.0, 10.0 },
         { 20.0, 20.0, 20.0, 20.0, 20.0, 6.0, 20.0 }};

    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {2000.0, 8.0, 4.0, 2.0, 1.0};

    VI_ACCURACY_MODE accModes[accModeSize] = { VI_ACCURACY_LOW, VI_ACCURACY_HIGH };
    double delay[accModeSize] = { 130e-6, 25e-3 };

    const unsigned int exp_PVM_SETTLING_DELAY[vforceSize] = { PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE, 
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE };

    const unsigned int exp_DPS_SETTLING_DELAY[vforceSize]    = { DPS_SETTLING_DELAY_DEFAULT,
                                                                 DPS_SETTLING_DELAY_DEFAULT,
                                                                 DPS_SETTLING_DELAY_DEFAULT,
                                                                 DPS_SETTLING_DELAY_DEFAULT, 
                                                                 DPS_SETTLING_DELAY_DEFAULT,
                                                                 DPS_SETTLING_DELAY_DEFAULT,
                                                                 DPS_SETTLING_DELAY_DEFAULT };

    VI.SetTimeout(0.200); // 200 msec
    CHECK_EQUAL(0.200, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

        VI.SetSamplesAverageCount(pins, averageCount);

        // Measure Trigger setup
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
        
        VI.ClearMeasurements(pins);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM MResults;
        UnsignedM1D UnsignedResults;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx)
        {
            MEASURE_METHOD const measMethod(measMethods[methodIdx]);
            VI.SetMeasureMethod(measMethod);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int accModeIdx = 0; accModeIdx < accModeSize; ++accModeIdx)
            {
                VI_ACCURACY_MODE const accMode = accModes[accModeIdx];
                VI.SetAccuracy(pins, accMode);
                CHECK_EQUAL(accModes[accModeIdx], VI.GetAccuracy(pins));

                for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx)
                {
                    double vForce = vForces[forceIdx];
                    double iClampMax = iClampsMax[forceIdx] * gangMultiplier;
                    double iClampMin = iClampsMin[forceIdx] * gangMultiplier;
                    if ((gangMultiplier==16) && (iClampMax > (0.321 * gangMultiplier)))
                    {
                        iClampMax = 0.321 *gangMultiplier;
                    }
                    //Calculate max value to force
                    if ((vForces[forceIdx]/resistorVals[gangIdx]) > (iClampMax))
                    {
                        //expected current is higher than allowed
                        vForce = resistorVals[gangIdx] * iClampMax;
                    }
                    // Clamp/Force setup
                    VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin);
                    double const expectedVal(isSim() ? 0.0 : vForce);
                    double const resolutionVal(expectedVal * 0.1); // 10% of expected value
                    double const expectedGangVal(expectedVal * 4); // 4 pins per site
                    double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
                    if (forceIdx == 0)
                    {
                        VI.InitializeMeasure(pins);
                    }
                    else
                    {
                        VI.ClearMeasurements(pins);
                    }

                    VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(MEASURE_BUFFER_CLEAR, UnsignedResults);

                    // start measure
                    VI.StartMeasure(
                        pins,
                        VI_MEASURE_V,
                        measModes[forceIdx],
                        vmRanges[forceIdx],
                        measSamples[forceIdx],
                        delay[accModeIdx]);
                    CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
                    CHECK_EQUAL(false, VI.Wait(pins));
                    CHECK_EQUAL(measSamples[forceIdx], RegRead(pins, MEAS_BUF_POINTER));

                    //Check HW registers
                    if(VI_ACCURACY_HIGH == accMode)
                    {
                        CHECK_EQUAL(
                                exp_PVM_SETTLING_DELAY[forceIdx],
                                RegRead(pins, PVM_SETTLING_DELAY));
                    }
                    else
                    {
                        if(10.0 < vmRanges[forceIdx])
                        {
                            CHECK_MASK(
                                AD5560::AD5560_SYS_CTRL_GAIN_2,
                                RegRead(pins, AD5560_SYS_CTRL),
                                AD5560::AD5560_SYS_CTRL_GAIN_2);
                        }
                        else
                        {
                            CHECK_MASK(
                                    AD5560::AD5560_SYS_CTRL_GAIN_0,
                                    RegRead(pins, AD5560_SYS_CTRL),
                                    AD5560::AD5560_SYS_CTRL_GAIN_0);
                        }
                        CHECK_MASK(
                            AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE,
                            RegRead(pins, AD5560_DPS_REG1),
                            AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE);
                        CHECK_EQUAL(
                            exp_DPS_SETTLING_DELAY[forceIdx],
                            RegRead(pins, DPS_SETTLING_DELAY));
                    }

                    // read measure
                    if(VI_MEASURE_AVERAGE == measModes[forceIdx])
                    {
                        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(1, UnsignedResults);
                        VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                        CHECK_CLOSE(expectedVal, Results, resolutionVal);
                    }
                    else
                    {
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                        VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
                        CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                        CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                    }

                    // start auto measure
                    VI.ClearMeasurements(pins);
                    VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
                    CHECK_EQUAL(false, VI.Wait(pins));
                    CHECK_EQUAL(measSamples[forceIdx], RegRead(pins, MEAS_BUF_POINTER));

                    // read measure
                    if(VI_MEASURE_AVERAGE == measModes[forceIdx])
                    {
                        VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                        CHECK_CLOSE(expectedVal, Results , resolutionVal);
                        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(1, UnsignedResults);
                    }
                    else
                    {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
                        VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
                        CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                    }

                    // start auto measure
                    VI.ClearMeasurements(pins);
                    if((0 == gangIdx) && (VI_MEASURE_AVERAGE == measModes[forceIdx]))
                    {
                        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(0, UnsignedResults);

                        VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
                        CHECK_EQUAL(false, VI.Wait(pins));
                        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(1, UnsignedResults);

                        VI.ReadMeasureGanged(pins, MResults, expectedVal);
                        CHECK_CLOSE(expectedGangVal, MResults , resolutionGangVal);
                    }

                    // change measure range
                    VI.SetMeasureVRange(pins, vmRangesChange[forceIdx]);
                    CHECK_EQUAL(vmRangesChangeExp[accModeIdx][forceIdx], VI.GetMeasureVRange(pins));

                    VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
                    CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));

                    // change measure range (negative voltage range)
                    VI.SetMeasureVRange(pins, vmRangesChange_NEG[forceIdx]);
                    CHECK_EQUAL(vmRangesExp[accModeIdx][forceIdx], VI.GetMeasureVRange(pins));

                    VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
                    CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));

                    // start and read measure
                    VI.ClearMeasurements(pins);
                    if(VI_MEASURE_AVERAGE == measModes[forceIdx])
                    {
                        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                        VI.MeasureVAverage(pins, Results, utlVoidM1D);
                        CHECK_EQUAL(measSamples[forceIdx], RegRead(pins, MEAS_BUF_POINTER));
                        CHECK_CLOSE(expectedVal, Results, resolutionVal);
                    }
                    else
                    {
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                        FloatM2D M2DResults;
                        VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
                        CHECK_EQUAL(measSamplesChange[forceIdx], RegRead(pins, MEAS_BUF_POINTER));
                        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
                    }
                }
            }
        }
        VI.SetAccuracy(pins, VI_ACCURACY_LOW); //Restore to default setting
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_VFVM_CPU_TRIGGER

#ifdef TEST_VFIM_CPU_TRIGGER
// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(VFIMCpuTrigger)
{
    // run both on simulator and tester
    printf("Start! TEST(VFIMCpuTrigger)\n");

    enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 5 };
    double vForces[vforceSize]  =           { 2.5,   6.0   };
    double vfRanges[vforceSize] =           { 2.5,   6.0   }; // use the same range for non-gang and gang
    double imRanges[vforceSize] =           { 1.000, 0.500 };
    double imRangesChange[vforceSize] =     { 0.500, 0.500 };
    double iClampsMax[vforceSize] =         { 1.000, 0.500 };
    double iClampsMin[vforceSize] =         { -0.100, -0.100 };

    double vGangForces[vforceSize]  =       { 2.0,   2.4   };
    double imGangRanges[vforceSize] =       { 1.000, 0.500 };
    double imGangRangesChange[vforceSize] = { 0.500, 1.000 };

    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pin6", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0 ,1};
    const int averageCount = 4;
    const double delay = 500e-6;

    VI.SetTimeout(0.005); // 2 msec
    CHECK_EQUAL(0.005, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);

        VI.SetSamplesAverageCount(pins, averageCount);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.InitializeMeasure(pins);

        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) 
        {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) 
            {
                // Clamp/Force setup
                double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
                double const iClampMax(vForce/resistorVal);
                double const iClampMin((iClampsMin[forceIdx]) * gangMultiplier);
                VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin);
                double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
                double const resolution(expectedVal * 0.1); // 10% of expected value
                TIME.Wait(0.1); //Wait for 0.1 sec

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) 
                {
                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
                    {
                        VI.ClearMeasurements(pins);
                        double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
                        double const imRangeChange((gangIdx == 0 ? imRangesChange[forceIdx] : imGangRangesChange[forceIdx]) * gangMultiplier);
                        // start measure
                        VI.StartMeasure(
                            pins,
                            VI_MEASURE_I,
                            measModes[modeIdx],
                            imRange,
                            measSamples[sampleIdx],
                            delay);
                        CHECK_EQUAL(false, VI.Wait(pins));
                        
                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        // start auto measure
                        VI.ClearMeasurements(pins);
                        VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pins));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                            VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results , resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        VI.ClearMeasurements(pins);
                        // change measure range
                        VI.SetMeasureIRange(pins, imRangeChange);
                        CHECK_EQUAL(imRangeChange, VI.GetMeasureIRange(pins));

                        // change measure samples
                        VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
                        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

                        // start and read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            VI.MeasureIAverage(pins, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        else 
                        {
                            FloatM2D M2DResults;
                            VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults , resolution);
                        }
                    }
                }
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_VFIM_CPU_TRIGGER

#ifdef TEST_WAVEFORM
// Test the Measure routines

int GetOutputWaveformIndex(std::string waveformName, StringS1D outputWaveformNames, int defaultIndex)
{
    for (int i = 0; i < outputWaveformNames.GetSize(); ++i)
    {
        if (waveformName == std::string(outputWaveformNames[i]))
            return i;
    }
    return defaultIndex;
}

TEST(Waveform)
{
    printf("Start! TEST(Waveform)\n");
    // run both on simulator and tester

    enum { gangSize = 5 };
    const char* pinGroups[gangSize] = {"pinGroupEven2", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    const char* pinNames[gangSize] = {"pin6", "pin9", "pin11", "pin13", "pin14"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0, 1.0};
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);   

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        PinM const pin(pinNames[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);
        unsigned int freeMemPosition=0;


        // Test Sine waveform
        {
            FloatM amplitudeM;
            amplitudeM[(SITE)startSite] = 2.3;
            amplitudeM[(SITE)(startSite + 1)]= 2.6;
            double const offset(0.5);
            double const freq(10);
            double const phase(0.15);
            unsigned int samples(1024);
            double const vForce(0.0);
            double const vfRange(3.6);
            double const iClampMax(0.2 * gangMultiplier);
            double const iClampMin(-0.1 * gangMultiplier);
            VI.DefineSineWaveform("SineWaveform", pins, amplitudeM, offset, freq, phase, samples, VI_FORCE_V);
            CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
            CHECK_EQUAL(amplitudeM, VI.GetSineWaveformAmplitude("SineWaveform"));
            CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
            CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
            CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
            // set the force range to match the waveform range before starting waveform
            VI.Force(pins, VI_FORCE_V, vForce, vfRange, iClampMax, iClampMin);
            VI.LoadWaveform("SineWaveform");
            VI.SelectWaveform("SineWaveform", pins);
            VI.PrepareWaveform();
            CHECK_EQUAL(freeMemPosition, RegRead(pins, WAVE_BUF_START));
            CHECK_EQUAL(freeMemPosition + samples-1, RegRead(pins, WAVE_BUF_END));
            VI.StartWaveform(pins);
            VI.StopWaveform(pins);
            VI.DeleteWaveform("SineWaveform");
            // waveform deleted so freeMemPosition unchanged
        }

        std::vector<std::string> waveformNames;

        // Test Ramp waveform
        {
            double const startLevel(0.0);
            double const stopLevel(3.4);
            unsigned int const samples(100);
            waveformNames.push_back("RampWaveform");
            VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
            CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
            CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
            CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
            VI.LoadWaveform("RampWaveform");
            double sampleRate(100.0);
            VI.SetWaveformSampleRate("RampWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
            VI.SelectWaveform("RampWaveform", pins);
            VI.PrepareWaveform();
            CHECK_EQUAL(freeMemPosition, RegRead(pins, WAVE_BUF_START));
            CHECK_EQUAL(freeMemPosition + samples-1, RegRead(pins, WAVE_BUF_END));
            VI.StartWaveform(pins);
            VI.StopWaveform(pins);
            // waveform not deleted so freeMemPosition changed
            freeMemPosition += samples;
        }

        // Test Triangle waveform
        {
            double const startLevel(0.0);
            double const peakLevel(3.2);
            unsigned int samples(100);
            waveformNames.push_back("TriangleWaveform");
            VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
            CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
            CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
            CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
            VI.LoadWaveform("TriangleWaveform");
            double sampleRate(100.0);
            VI.SetWaveformSampleRate("TriangleWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("TriangleWaveform", pins));
            VI.SelectWaveform("TriangleWaveform", pins);
            VI.PrepareWaveform();
            CHECK_EQUAL(freeMemPosition, RegRead(pins, WAVE_BUF_START));
            CHECK_EQUAL(freeMemPosition + samples-1, RegRead(pins, WAVE_BUF_END));
            VI.StartWaveform(pins);
            VI.StopWaveform(pins);
            // waveform not deleted so freeMemPosition changed
            freeMemPosition += samples;
        }

        // Test Arbitrary waveform
        {
            waveformNames.push_back("ArbitraryWaveform");
            VI.ForceV(pins, 0.0, 7.0);
            VI.DefineWaveform ("ArbitraryWaveform", pins);
            CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform"));
            VI.SetWaveformRange("ArbitraryWaveform", 7.0);
            unsigned int const samples(16);
            FloatS1D dataS1D(samples);
            RWFloatS1DIter dataS1DItr(dataS1D.Begin());
            for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
              (*dataS1DItr) = -2.5 + i * (9.5/(samples-1));
            }
            FloatM1D dataM1D(dataS1D);
            VI.LoadWaveform("ArbitraryWaveform", dataM1D);
            double sampleRate(100.0);
            VI.SetWaveformSampleRate("ArbitraryWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("ArbitraryWaveform", pins));
            CHECK_EQUAL(7.0, VI.GetWaveformRange("ArbitraryWaveform", pins));
            VI.SelectWaveform("ArbitraryWaveform", pins);
            VI.PrepareWaveform();
            CHECK_EQUAL(freeMemPosition, RegRead(pins, WAVE_BUF_START));
            CHECK_EQUAL(freeMemPosition + samples-1, RegRead(pins, WAVE_BUF_END));
            VI.StartWaveform(pins);
            VI.StopWaveform(pins);
            // waveform not deleted so freeMemPosition changed
            freeMemPosition += samples;
        }

        StringS1D outputWaveformNames = VI.GetWaveformNames(pin);
        // The returned names are not in the same order so compare by value.
        //SPR164266
        int index = GetOutputWaveformIndex(waveformNames[0], outputWaveformNames, 2);
        CHECK_EQUAL(waveformNames[0], std::string(outputWaveformNames[index]));
        index = GetOutputWaveformIndex(waveformNames[1], outputWaveformNames, 0);
        CHECK_EQUAL(waveformNames[1], std::string(outputWaveformNames[index]));
        index = GetOutputWaveformIndex(waveformNames[2], outputWaveformNames, 1);
        CHECK_EQUAL(waveformNames[2], std::string(outputWaveformNames[index]));
        VI.DeleteAllWaveforms();
        // all waveforms deleted so freeMemPosition starts at 0
        freeMemPosition = 0;

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_WAVEFORM

#ifdef TEST_COMPENSATION
// Test the Measure routines
TEST(Compensation)
{
    printf("Start! TEST(Compensation)\n");
    // run both on simulator and tester

    enum { gangSize = 4 };
    const char* pinGroups[gangSize] = {"pinGroupEven2", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);

        VI.SetDefaultBandwidth(pins);
        CHECK_EQUAL(DEFAULT_COMP_TYPE, VI.GetCompensationVType(pins));
        CHECK_EQUAL(DEFAULT_CLOAD, VI.GetCompensationVCload(pins));
        CHECK_MASK(7 << AD5560_DPS_REG2_SR_OFFSET, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
        CHECK_EQUAL(AD5560_COMP_REG1_SAFEMODE, RegRead(pins, AD5560_COMP_REG1));
        if (0 == gangIdx)
        {
            // 25 mA unganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        2 << AD5560_COMP_REG2_GM_OFFSET |
                        1 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        0 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }
        else
        {
            // 25 mA ganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        1 << AD5560_COMP_REG2_GM_OFFSET |
                        1 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        0 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }

        VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, CLOAD_50uF);
        CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
        CHECK_EQUAL(CLOAD_50uF, VI.GetCompensationVCload(pins));
        CHECK_MASK(7 << AD5560_DPS_REG2_SR_OFFSET, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
        CHECK_EQUAL(AD5560_COMP_REG1_SAFEMODE, RegRead(pins, AD5560_COMP_REG1));
        if (0 == gangIdx)
        {
            // 25 mA unganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        2 << AD5560_COMP_REG2_GM_OFFSET |
                        5 << AD5560_COMP_REG2_CF_OFFSET |
                        1 << AD5560_COMP_REG2_CC3_OFFSET |
                        1 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }
        else
        {
            // 25 mA ganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        1 << AD5560_COMP_REG2_GM_OFFSET |
                        5 << AD5560_COMP_REG2_CF_OFFSET |
                        1 << AD5560_COMP_REG2_CC3_OFFSET |
                        1 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }

        VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, CLOAD_1uF);
        CHECK_EQUAL(VI_COMP_MIN_RISE_TIME, VI.GetCompensationVType(pins));
        CHECK_EQUAL(CLOAD_1uF, VI.GetCompensationVCload(pins));
        CHECK_MASK(7 << AD5560_DPS_REG2_SR_OFFSET, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
        CHECK_EQUAL(AD5560_COMP_REG1_SAFEMODE, RegRead(pins, AD5560_COMP_REG1));
        if (0 == gangIdx)
        {
            // 25 mA unganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        2 << AD5560_COMP_REG2_GM_OFFSET |
                        4 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        0 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }
        else
        {
            // 25 mA ganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        1 << AD5560_COMP_REG2_GM_OFFSET |
                        4 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        0 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }

        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_50uF);
        CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pins));
        CHECK_EQUAL(CLOAD_50uF, VI.GetCompensationVCload(pins));
        CHECK_MASK(7 << AD5560_DPS_REG2_SR_OFFSET, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
        CHECK_EQUAL(AD5560_COMP_REG1_SAFEMODE, RegRead(pins, AD5560_COMP_REG1));
        if (0 == gangIdx)
        {
            // 25 mA unganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        2 << AD5560_COMP_REG2_GM_OFFSET |
                        5 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        1 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }
        else
        {
            // 25 mA ganged
            CHECK_EQUAL(1 << AD5560_COMP_REG2_MC_OFFSET |
                        0 << AD5560_COMP_REG2_RZ_OFFSET |
                        0 << AD5560_COMP_REG2_RP_OFFSET |
                        1 << AD5560_COMP_REG2_GM_OFFSET |
                        5 << AD5560_COMP_REG2_CF_OFFSET |
                        0 << AD5560_COMP_REG2_CC3_OFFSET |
                        1 << AD5560_COMP_REG2_CC2_OFFSET |
                        1 << AD5560_COMP_REG2_CC1_OFFSET, 
                        RegRead(pins, AD5560_COMP_REG2));
        }

        VI.SetDefaultBandwidth(pins);
        CHECK_EQUAL(DEFAULT_COMP_TYPE, VI.GetCompensationVType(pins));
        CHECK_EQUAL(DEFAULT_CLOAD, VI.GetCompensationVCload(pins));
        CHECK_MASK(7 << AD5560_DPS_REG2_SR_OFFSET, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 0.0);
        
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_COMPENSATION

#ifdef TEST_MISCELLANEOUS
// Test the miscellaneous routines
TEST(Miscellaneous)
{
    printf("Start! TEST(Miscellaneous)\n");

    // run both on simulator and tester
    enum { gangSize = 4 };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

    // test using UnsignedM
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);

        // Set with different values per pin and site

        VI.SetTimeout(0.001);
        CHECK_EQUAL(0.001, VI.GetTimeout());
        VI.Wait(pins);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_CLAMP));

        CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));

        CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
        CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));

        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_MISCELLANEOUS

#ifdef TEST_WAVEFORM_WITH_SCOPE
TEST(WaveformWithScope)
{
    printf("Start! TEST(WaveformWithScope)\n");
    // run both on simulator and tester

    enum { gangSize = 4 };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        
        double const iClampMax(0.2 * gangMultiplier);
        double const iClampMin(-0.1 * gangMultiplier);
        { // Test Sine waveform in VIS mode
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.SetMeasureVRange(pins, 3.6);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001); // needed to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
#endif

            double const amplitude(2.7);
            double const offset(0.3);
            double const freq(700);
            double const phase(0.15);
            unsigned int samples(16);
            VI.DefineSineWaveform("SineWaveform", pins, amplitude, offset, freq, phase, samples, VI_FORCE_V);
            CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
            CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform"));
            CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
            CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
            CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
            VI.LoadWaveform("SineWaveform");
            CHECK_EQUAL(freq*samples, VI.GetWaveformSampleRate("SineWaveform", pins));
            CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, VI.GetWaveformLoopCount("SineWaveform"));
            VI.SetWaveformLoopCount("SineWaveform", 0);
            CHECK_EQUAL(0, VI.GetWaveformLoopCount("SineWaveform"));
            VI.SelectWaveform("SineWaveform", pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Check waveform registers
            CHECK_MASK(0, RegRead(pins, WAVE_CONFIG), WAVE_CONFIG_LOOPCOUNT);
            float sampleDelay(1/(freq*samples));
            CHECK_CLOSE((sampleDelay / 20e-9), RegReadUnsigned(pins, EVENT_TIMER), 1);

            VI.StopWaveform(pins);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001); // need to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
#endif

            VI.DeleteWaveform("SineWaveform");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        // Test Ramp waveform in VIS mode
        {
            VI.Gate(pins, VI_GATE_OFF_LOZ);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.SetMeasureVRange(pins, 3.6);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);

            double const startLevel(1.0);
            double const stopLevel(2.6);
            unsigned int const samples(16);
            double const waveformRange(3.6);
            VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
            CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
            CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
            CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
            VI.SetWaveformRange("RampWaveform", waveformRange);
            VI.LoadWaveform("RampWaveform");
            CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, VI.GetWaveformLoopCount("RampWaveform"));
            CHECK_EQUAL(waveformRange, VI.GetWaveformRange("RampWaveform", pins));
            VI.SetWaveformLoopCount("RampWaveform", 1);
            CHECK_EQUAL(1, VI.GetWaveformLoopCount("RampWaveform"));
            double sampleRate(700.0 * 16);
            VI.SetWaveformSampleRate("RampWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
            VI.SelectWaveform("RampWaveform", pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            // Check waveform registers
            CHECK_MASK(1, RegRead(pins, WAVE_CONFIG), WAVE_CONFIG_LOOPCOUNT);
            float sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / 20e-9), RegReadUnsigned(pins, EVENT_TIMER), 1);

            VI.StopWaveform(pins);

            VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001);

            VI.DeleteWaveform("RampWaveform");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        // Test Triangle waveform in VIS mode
        {
            VI.Gate(pins, VI_GATE_OFF_LOZ);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);

            double const startLevel(0.2);
            double const peakLevel(2.7);
            unsigned int const samples(16);
            double const waveformRange(3.6);
            VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
            CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
            CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
            CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
            CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
            VI.SetWaveformRange("TriangleWaveform", waveformRange);
            VI.LoadWaveform("TriangleWaveform");
            CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, VI.GetWaveformLoopCount("TriangleWaveform"));
            CHECK_EQUAL(waveformRange, VI.GetWaveformRange("TriangleWaveform", pins));
            VI.SetWaveformLoopCount("TriangleWaveform", 10);
            CHECK_EQUAL(10, VI.GetWaveformLoopCount("TriangleWaveform"));
            double sampleRate(2.0);
            VI.SetWaveformSampleRate("TriangleWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("TriangleWaveform", pins));
            VI.SelectWaveform("TriangleWaveform", pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Check waveform registers
            CHECK_MASK(10, RegRead(pins, WAVE_CONFIG), WAVE_CONFIG_LOOPCOUNT);
            float sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / 20e-9), RegReadUnsigned(pins, EVENT_TIMER), 1);

            VI.StopWaveform(pins);

            VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClampMax, iClampMin);

            VI.DeleteWaveform("TriangleWaveform");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        // Test Arbitrary waveform in VIS mode
        {
            VI.Gate(pins, VI_GATE_OFF_LOZ);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.SetMeasureVRange(pins, 3.6);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001); // needed it to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
#endif

            double const waveformRange(3.6);

            VI.DefineWaveform ("ArbitraryWaveformVis", pins);
            CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveformVis"));
            VI.SetWaveformRange("ArbitraryWaveformVis", waveformRange);
            unsigned int const samples(16);
            FloatS1D dataS1D(samples);
            RWFloatS1DIter dataS1DItr(dataS1D.Begin());
            for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) 
            {
                if (i == 0)
                {
                    (*dataS1DItr) = -1.0;
                }
                else if (i == 1)
                {
                    (*dataS1DItr) = 2.0;
                }
                else if (i == 14)
                {
                    (*dataS1DItr) = 0.0;
                }
                else if (i == 15)
                {
                    (*dataS1DItr) = -2.0;
                }
                else
                {
                    (*dataS1DItr) = -2.5 + i * (3.0/samples);
                }
            }
            VI.LoadWaveform("ArbitraryWaveformVis", dataS1D);
            CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, VI.GetWaveformLoopCount("ArbitraryWaveformVis"));
            CHECK_EQUAL(waveformRange, VI.GetWaveformRange("ArbitraryWaveformVis", pins));
            VI.SetWaveformLoopCount("ArbitraryWaveformVis", 100);
            CHECK_EQUAL(100, VI.GetWaveformLoopCount("ArbitraryWaveformVis"));
            double sampleRate(1.0);
            VI.SetWaveformSampleRate("ArbitraryWaveformVis", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("ArbitraryWaveformVis", pins));

            VI.SelectWaveform("ArbitraryWaveformVis", pins, 1, 15);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Check waveform registers
            CHECK_MASK(100, RegRead(pins, WAVE_CONFIG), WAVE_CONFIG_LOOPCOUNT);
            float sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / 20e-9), RegReadUnsigned(pins, EVENT_TIMER), 1);

            TIME.Wait(0.100);

            VI.StopWaveform(pins);

            TIME.Wait(0.005);

            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001); // needed it to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
            TIME.Wait(0.001);
            VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
            //TIME.Wait(0.001);
#endif
            VI.DeleteWaveform("ArbitraryWaveformVis");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }
#if 1        
        {
            const FloatS DPS_V = 1.0;

            VI.SetBandwidthV( pins,VI_COMP_MIN_RISE_TIME, 0.0 );
            VI.Connect( pins, VI_TO_DUT, VI_MODE_LOCAL );
            VI.ForceV( pins, DPS_V/2, 6.0 );
            VI.Gate( pins, VI_GATE_ON );

            const unsigned Bin = 103;
            const FloatS Ftone = 9.765625 * 1.0e3;
            const FloatS Fres = Ftone / Bin;
            const unsigned N = 2048;
            const FloatS Fs = N * Fres / 2;
            const FloatS Vrms = 160  * 1.0e-3;
            const FloatS Vpp = Vrms *2 / MATH.Sqrt(2);

            FloatS1D SineWave = MATH.SineFrequency( Fs, N, Vpp, Ftone ) + DPS_V;

            VI.DefineWaveform( "Sine_9_76kHz",  pins );
            VI.SetWaveformSampleRate( "Sine_9_76kHz", Fs );
            VI.SetWaveformRange( "Sine_9_76kHz",  5.0 );
            VI.SetWaveformLoopCount( "Sine_9_76kHz", 0 );
            VI.LoadWaveform( "Sine_9_76kHz", SineWave );

            VI.SelectWaveform( "Sine_9_76kHz", pins );
            
            CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("Sine_9_76kHz"));
            CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("Sine_9_76kHz"));
            CHECK_EQUAL(N, VI.GetWaveformSamples("Sine_9_76kHz"));
            CHECK_EQUAL(Fs, VI.GetWaveformSampleRate("Sine_9_76kHz", pins));
            CHECK_EQUAL(0, VI.GetWaveformLoopCount("Sine_9_76kHz"));
            
            VI.PrepareWaveform(); 
            
            TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
            TMU.SetVohVol(pins, DPS_V + (Vrms / 2.0) , DPS_V - (Vrms / 2.0));
            FloatM1D tmu_freq_results;
            
            VI.StartWaveform( pins );
            
            TIME.Wait( 0.1 );
            
            TMU.MeasureFrequencyByCount(pins, N+Bin, Ftone, tmu_freq_results, Ftone);
            CHECK_CLOSE(Ftone, tmu_freq_results, 1e3);
            
            VI.StopWaveform( pins );
            
            VI.DeleteWaveform("Sine_9_76kHz");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }
#endif        
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_WAVEFORM_WITH_SCOPE

#ifdef TEST_VFIM_SITE_SEQUENCE
// Site sequencing test
TEST(VFIMSiteSequence)
{
    printf("Start! TEST(VFIMSiteSequence)\n");
    
    enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 5 };
    double vForces[vforceSize]  =           { 2.4,   4.8   };
    double vfRanges[vforceSize] =           { 2.5,   6.0   }; // use the same range for non-gang and gang
    double imRanges[vforceSize] =           { 0.025, 0.5 };
    double imRangesChange[vforceSize] =     { 0.5,   0.5 };
    double iClMins[vforceSize] =            { -0.025, -0.1 };

    double vGangForces[vforceSize]  =       { 2.0,   3.8   };
    double imGangRanges[vforceSize] =       { 1.0,   0.5 };
    double imGangRangesChange[vforceSize] = { 1.0,   0.5 };
    double iGangClMins[vforceSize] =        { -0.1, -0.1 };

    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pin6", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0, 1.0};
    const int averageCount = 4;
    const double delay = 500e-6;

    VI.SetTimeout(0.005); // 5 msec
    CHECK_EQUAL(0.005, VI.GetTimeout());

    // test using pinlist
    Sites saved_sites = ActiveSites;
    int gangIdx = 3;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites (*siter);
        PinML const pins("pin13");
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);
        
        VI.SetSamplesAverageCount(pins, averageCount);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.InitializeMeasure(pins);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) 
        {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) 
            {
                // Clamp/Force setup
                double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
                double const iClampMax((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
                double const iClampMin((gangIdx == 0 ? iClMins[forceIdx] : iGangClMins[forceIdx]) * gangMultiplier);
                VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin);
                double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
                double const resolution(expectedVal * 0.1); // 10% of expected value

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) 
                {
                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
                    {
                        double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
                        double const imRangeChange((gangIdx == 0 ? imRangesChange[forceIdx] : imGangRangesChange[forceIdx]) * gangMultiplier);

                        VI.ClearMeasurements(pins);
                        // start measure
                        VI.StartMeasure(
                            pins,
                            VI_MEASURE_I,
                            measModes[modeIdx],
                            imRange,
                            measSamples[sampleIdx],
                            delay);
                        CHECK_EQUAL(false, VI.Wait(pins));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        VI.ClearMeasurements(pins);
                        // start auto measure
                        VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pins));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                            VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results , resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        // change measure range
                        VI.SetMeasureIRange(pins, imRangeChange);
                        CHECK_EQUAL(imRangeChange, VI.GetMeasureIRange(pins));

                        // change measure samples
                        VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
                        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

                        // start and read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            VI.MeasureIAverage(pins, Results, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, Results, resolution);
                        }
                        else 
                        {
                            FloatM2D M2DResults;
                            VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults , resolution);
                        }
                    }
                }
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
    RunTime.SetActiveSites (saved_sites);
}
#endif //TEST_VFIM_SITE_SEQUENCE

#ifdef TEST_MEASURE
// Test the Measure routines
TEST(Measure)
{
    printf("Start! TEST(Measure)\n");

    enum {gangSize = 5};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};

    UnsignedM1D res;

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        unsigned int gangMultiplier(gangMultipliers[gangIdx]);
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );

        VI.SetMeasureSamples (pins, 100);
        VI.SetMeasureDelay (pins, 50);
        VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, 10);
        VI.SetInvalidMeasureValue(pins, -9999);
        VI.SetMeasureIRange(pins, 0.0);
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        VI.SetMeasureVRange(pins, 0.0);
        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        VI.SetMeasureVRange(pins, 0.0);
        VI.InitializeMeasure(pins);

        CHECK_EQUAL(1, VI.GetMeasureSamples(pins)); // Number of samples - 1
        CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins)); // Measure filter type - VI_FILTER_LOW_PASS silent support
        if (VI.GetForceType(pins) == VI_FORCE_V)
        {
            FloatM1D forceVRange = VI.GetForceVRange(pins);
            double measureIRange = 0.0;
            if (forceVRange == MAX_V_FV2)
            {
                measureIRange = MAX_I_FV2 * gangMultiplier;
            }
            else if (forceVRange == MAX_V_FV1)
            {
                measureIRange = MAX_I_FV1 * gangMultiplier;
            }
            else if (forceVRange == MAX_V_FV0)
            {
                measureIRange = MAX_I_FV0 * gangMultiplier;
            }
            CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pins)); // Measure range - maximum open
        }
        else // VI_FORCE_I
        {
            FloatM1D forceIRange = VI.GetForceIRange(pins);
            /*double measureVRange = 0.0;
            if ((forceIRange / gangMultiplier) == MAX_I_FI2)
            {
                measureVRange = MAX_V_FI2;
            }
            else if ((forceIRange / gangMultiplier) == MAX_I_FI1)
            {
                measureVRange = MAX_V_FI1;
            }
            else if ((forceIRange / gangMultiplier) == MAX_I_FI0)
            {
                measureVRange = MAX_V_FI0;
            }*/
            CHECK_EQUAL(1, VI.GetMeasureIRange(pins)); // Measure range - maximum open
        }
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins)); // Invalid measure value - UTL_FAIL_VALUE
        CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins)); // MeasureDelay minimum constraint value.
        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        CHECK_EQUAL(MAX_V_MV1, VI.GetMeasureVRange(pins));
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        CHECK_EQUAL(MAX_V_PVMMV1, VI.GetMeasureVRange(pins));

        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, res, 0);
        VI.SetMeasureDelay (pins, 500e-6);

        CHECK_EQUAL(0, res);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        VI.SetInvalidMeasureValue(pins, 18.5);
        CHECK_EQUAL(18.5, VI.GetInvalidMeasureValue(pins));
        VI.InitializeMeasure(pins);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 5e-6, gangMultiplier * 100e-3, gangMultiplier * -100e-3, UTL_VOID);
        
        VI.ClearMeasurements(pins);
        VI.SetTimeout(0.5);
        UnsignedM1D measCount(pins.GetNumPins());

        {
            FloatM1D resultsAvg(pins.GetNumPins());
            // check that average count is used when measure average is used instead of multiple samples
            // This also checks if the measure average functions clear the measurements automatically
            VI.SetSamplesAverageCount(pins, 1);
            VI.SetMeasureSamples(pins, 10);
            VI.MeasureVAverage(pins, resultsAvg, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(1, measCount);                  // should be 1 samples (with avg 16))
        }

        VI.SetMeasureDelay (pins, gangMultiplier*2000e-6);
        {
            FloatM1D resultsAvg(pins.GetNumPins());
            VI.SetSamplesAverageCount(pins, 4);
            VI.SetMeasureSamples(pins, 10);
            VI.MeasureVAverage(pins, resultsAvg, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(10, measCount);                 // should be 10 samples (with avg 4))
        }

        {
            FloatM1D resultsAvg(pins.GetNumPins());
            VI.SetSamplesAverageCount(pins, 1);
            VI.SetMeasureSamples(pins, 10);
            VI.MeasureIAverage(pins, resultsAvg, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(1, measCount);                  // should be 1 samples (with avg 16))
        }

        {
            FloatM1D resultsAvg(pins.GetNumPins());
            VI.SetSamplesAverageCount(pins, 4);
            VI.SetMeasureSamples(pins, 10);
            VI.MeasureIAverage(pins, resultsAvg, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(10, measCount);                 // should be 10 samples (with avg 4))
        }

        {
            FloatM2D resultsSamples(pins.GetNumPins());
            // Check that measure samples also clears the measurement samples automatically
            VI.SetSamplesAverageCount(pins, 4);
            VI.SetMeasureSamples(pins, 6);
            VI.MeasureVSamples(pins, resultsSamples, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(6, measCount);                 // should be 6 samples
        }

        {
            FloatM2D resultsSamples(pins.GetNumPins());
            VI.SetSamplesAverageCount(pins, 4);
            VI.SetMeasureSamples(pins, 8);
            VI.MeasureISamples(pins, resultsSamples, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(8, measCount);                 // should be 8 samples
        }

        if(1 < pins.GetNumPins())
        {
            FloatM2D resultsSamples(pins.GetNumPins());
            FloatM1D resultsAvg(pins.GetNumPins());
            VI.SetSamplesAverageCount(pins, 4);
            // ERT 159309
            // set the average count to 1 on a subset of pins
            // old behavior would be to exchange samples and average count (ie 8 samples with 1 avg => 1 sample with 8avg)
            // but now when mixed with other pins in the same statement that are multi sample and higher average count the exchange is skipped
            VI.SetSamplesAverageCount(pins[0], 1);
            VI.SetSamplesAverageCount(pins[pins.GetNumPins()-1], 1);
            VI.SetMeasureSamples(pins, 8);
            VI.MeasureISamples(pins, resultsSamples, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(8, measCount);                 // should be 8 samples
            VI.MeasureIAverage(pins, resultsAvg, 0.0);
            VI.ReadMeasureCount(pins, measCount, 0);
            CHECK_EQUAL(8, measCount);                 // should be 8 samples
        }
    }
    
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
}
#endif // TEST_MEASURE

#ifdef TEST_INVALID_MEASURE
// Test the Invalid Measure, should return InvalidMeasureValue
TEST(InvalidMeasure)
{
    printf("Start! TEST(InvalidMeasure)\n");
    
    const VI_MEASURE_MODE MeasureMode[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    const double InvalidValues[] = {UTL_FAIL_VALUE, 0, 1e+10};
    const VI_ACCURACY_MODE AccModes[] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW};
    const double ForceValues[] = {7.0, 11.0};
    const double MeasureRanges[] = {6.0, 10.0};
    const int numberOfSamples = 5;
    const int avgCount = 4;

    PinML const pins("pinGroupAll1"); // pin1, pin2, pin3, pin4 (all pins allow 20V)
    
    CHECK_EQUAL(true, pins.Valid());
    
    VI.ReadAlarms(pins);
    
    VI.SetAccuracy(pins, VI_ACCURACY_LOW );
    VI.ForceV(pins, 0, 20);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    // Setup measurement
    VI.InitializeMeasure(pins);
    VI.ClearMeasurements(pins);
    
    VI.SetMeasureSamples(pins, numberOfSamples);
    VI.SetSamplesAverageCount(pins, avgCount);
    
    VI.ForceV(pins, 0, 20);
    TIME.Wait(0.01);
    
    FloatM1D result;
    FloatM2D resultM2D;

    VI.SetMeasureDelay(pins, 2000e-6);

    for (int iMeasMode = 0; iMeasMode<(sizeof(MeasureMode)/sizeof(MeasureMode[0])); ++iMeasMode)
    {
        for (int iAccMode = 0; iAccMode<(sizeof(AccModes)/sizeof(AccModes[0])); ++iAccMode)
        {
            double forceValue = ForceValues[iAccMode];
            double measureRange = MeasureRanges[iAccMode];
            VI_ACCURACY_MODE accMode = AccModes[iAccMode];
            VI_MEASURE_MODE measureMode = MeasureMode[iMeasMode];
            for(int iInvalidValues = 0; iInvalidValues<sizeof(InvalidValues)/sizeof(InvalidValues[0]); ++iInvalidValues)
            {
                CHECK_EQUAL(0, VI.ReadAlarms(pins));

                double invalidValue = InvalidValues[iInvalidValues];

                VI.SetInvalidMeasureValue(pins, invalidValue);

                VI.ForceV(pins, forceValue, 20);
                VI.SetMeasureIRange(pins, 0.025);
                VI.SetClampsI(pins, 0.025, -0.025);
                TIME.Wait(0.01);

                CHECK_EQUAL(0.025, VI.GetClampImax(pins));
                CHECK_EQUAL(0.025, VI.GetMeasureIRange(pins));

                //Overload range
                VI.SetAccuracy(pins, accMode );
                VI.SetMeasureIRange(pins, 0.025);
                VI.ClearMeasurements(pins);
                VI.SetMeasureVRange(pins, measureRange);

                if(VI_MEASURE_AVERAGE == measureMode)
                {
                    VI.MeasureVAverage(pins, result, 0.0);
                    CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
                    CHECK_EQUAL(invalidValue, result);
                }
                else
                {
                    VI.MeasureVSamples(pins, resultM2D, 0.0);
                    CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
                    CHECK_EQUAL(invalidValue, resultM2D);
                }

                //No overload range
                VI.SetAccuracy(pins, accMode );
                VI.SetMeasureIRange(pins, 0.025);
                VI.ClearMeasurements(pins);
                VI.SetMeasureVRange(pins, 20);

                if(VI_MEASURE_AVERAGE == measureMode)
                {
                    VI.MeasureVAverage(pins, result, 0.0);
                    CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
                    CHECK_CLOSE(forceValue, result, 0.01);
                }
                else
                {
                    VI.MeasureVSamples(pins, resultM2D, 0.0);
                    CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
                    CHECK_CLOSE(forceValue, resultM2D, 0.01);
                }
            }
        }
    }

    VI.ForceV(pins, 0, 20);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
    VI.SetMeasureSamples(pins, 1);
    VI.SetSamplesAverageCount(pins, 1);

    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
    RegWrite(pins, EVENTS_SKIPPED, 0);
    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif // TEST_INVALID_MEASURE

#ifdef TEST_ALARMS_DPS
// Test the readAlarms for FV
TEST(AlarmsDps)
{
    printf("Start! TEST(AlarmsDps)\n");
    
    const VI_MEASURE_MODE MeasureMode[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    const double InvalidValues[] = {UTL_FAIL_VALUE, 0, 1e+10};
    const VI_ACCURACY_MODE AccModes[] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW};
    const double ForceValue = 5.0;
    const double clampI = 0.340;
    const double MeasureRanges[] = {6.0, 10.0};
    const int numberOfSamples = 1;

    const char* pinGroups[]    = {"pin6", "pin9", "pin11", "pin13", "pin14"};
    const double resistors[]   = {16.0, 8.0, 4.0, 2.0, 1.0};
    const int gangMultipliers[]= {1, 2, 4, 8, 16};
    
    for (int pinGroupIndex = 0; pinGroupIndex < (sizeof(pinGroups)/sizeof(pinGroups[0])); ++pinGroupIndex)
    {
        PinML const pins(pinGroups[pinGroupIndex]);
        double resistor = resistors[pinGroupIndex];
        int gangMultiplier = gangMultipliers[pinGroupIndex];
        double expI = ForceValue / resistor;
        double expIClamp = (expI/2) * 1.2; /* Clamp is 20% further */
        double tolI = expI * 0.1;

        CHECK_EQUAL(true, pins.Valid());

        VI.ReadAlarms(pins);

        VI.SetAccuracy(pins, VI_ACCURACY_LOW );
        VI.SetClampsI(pins, (clampI * gangMultiplier), (-0.100 * gangMultiplier));
        VI.ForceV(pins, 0, 6);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        // Setup measurement
        VI.InitializeMeasure(pins);
        VI.ClearMeasurements(pins);

        VI.SetMeasureSamples(pins, numberOfSamples);

        VI.ForceV(pins, ForceValue, 6);

        TIME.Wait(0.01);
        
        // clear any setup alarms
        VI.ReadAlarms(pins);

        FloatM1D result;
        FloatM2D resultM2D;
        
        VI.MeasureIAverage(pins, result, 0.0);
        CHECK_CLOSE(expI, result, tolI);

        TIME.Wait(0.01);
        VI.ReadAlarms(pins);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));

        //Activate  IClamp
        VI.SetClampsI(pins, expI/2, -0.100);
        VI.MeasureIAverage(pins, result, 0.0);
        CHECK_CLOSE(expIClamp, result, tolI);
        CHECK_EQUAL(VI_ALARM_CLAMP, VI.ReadAlarms(pins));
        CHECK_EQUAL(VI_ALARM_CLAMP, VI.ReadAlarms(pins));

        TIME.Wait(0.01);
        VI.MeasureIAverage(pins, result, 0.0);
        CHECK_CLOSE(expIClamp, result, tolI);
        TIME.Wait(0.01);
        CHECK_EQUAL(VI_ALARM_CLAMP, VI.ReadAlarms(pins));
        CHECK_EQUAL(VI_ALARM_CLAMP, VI.ReadAlarms(pins));
        TIME.Wait(0.01);

        //Release Clamp
        VI.SetClampsI(pins, (clampI * gangMultiplier), (-0.100 * gangMultiplier));
        TIME.Wait(0.01);
        VI.ReadAlarms(pins);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));

        VI.ForceV(pins, 0, 20);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
        VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
        VI.SetMeasureSamples(pins, 1);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_ALARMS_DPS 


#ifdef TEST_CONFIG_INDEPENDENT
// Test is made to test ERT154955
// Unable to measure current or voltage on Individual channel after calling VI.SetConfigIndependent
// loop though 4 states
//  gang2 as configured by PT, SetConfigIndependent, SetConfig(gang1), SetConfig(gang2)
TEST(ConfigIndependent)
{
    printf("Start! TEST(ConfigIndependent)\n");
    enum {GANG_2 = 0, INDEP, CONFIG_1, CONFIG_2};
    
    const VI_MEASURE_MODE MeasureMode[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    const double InvalidValues[] = {UTL_FAIL_VALUE, 0, 1e+10};
    const VI_ACCURACY_MODE AccModes[] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW};
    const double ForceValues[] = {7.0, 11.0};
    const double MeasureRanges[] = {6.0, 10.0};
    const int numberOfSamples = 1;

    const double forceValueRange = 6.0;
    const double resistor = 8.0;

    PinML const pins("pinGroupGangBy2"); 
    
    CHECK_EQUAL(true, pins.Valid());
    
    VI.ReadAlarms(pins);
    
    // Setup measurement
    VI.InitializeMeasure(pins);
    VI.ClearMeasurements(pins);
    VI.SetAccuracy(pins, VI_ACCURACY_LOW );
    VI.ForceV(pins, 0, forceValueRange);

    for (unsigned int iConfig=0; iConfig <= CONFIG_2; ++iConfig)
    {
        FloatM1D result;
        unsigned int gang = 1;
        double forceValue = forceValueRange;
        
        switch (iConfig)
        {
            case GANG_2:
                gang = 2;
                break;
            case INDEP:
                gang = 1;
                VI.SetConfigIndependent(pins);
                break;
            case CONFIG_1:
                gang = 1;
                VI.SetConfig(pins, 6.0, 0.5);
                break;
            case CONFIG_2:
                gang = 2;
                VI.SetConfig(pins, 6.0, 1.0);
                break;
            default:
                break;
        }
        if (1 == gang)
        {
            forceValue = resistor * 0.5;
        }
        const double expCurrent = forceValue / resistor;
        const double tolCurrent = expCurrent/10;
        const double tolVoltage = forceValue/10;

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetMeasureSamples(pins, numberOfSamples);

        VI.ForceV(pins, forceValue, forceValueRange);
        CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, (0.5*gang), (-0.100*gang)));
        TIME.Wait(0.01);

        VI.SetMeasureVRange(pins, forceValueRange);
        VI.MeasureVAverage(pins, result, 0.0);
        CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
        CHECK_CLOSE(forceValue, result, tolVoltage);

        VI.SetMeasureIRange(pins, (0.5*gang));
        VI.MeasureIAverage(pins, result, 0.0);
        CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
        CHECK_CLOSE(expCurrent, result, tolCurrent);
        
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pins);
    }
    VI.ForceV(pins, 0, 20);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
    VI.SetMeasureSamples(pins, 1);
    VI.SetConfigIndependent(pins);
    VI.SetConfig(pins, 20, 0.05);

    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
    RegWrite(pins, EVENTS_SKIPPED, 0);
    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif // TEST_CONFIG_INDEPENDENT

#ifdef TEST_ADC_ERROR
// Until Firmware version 4.1 there was a ADC_ERROR to indicate if parameters
// for the measurement are not the same inside a group of 8.
// The functionality is changed, so the flag does not longer exist.
// This test makes sure that this flag is not available, so the test will fail
// on FW 4.1 and lower
TEST(AdcError)
{
    printf("Start! TEST(AdcError)\n");
    
    const int numberOfSamples = 5;

    PinML const pins("pinGroupAll2"); 
    
    CHECK_EQUAL(true, pins.Valid());
    
    VI.ReadAlarms(pins);
    VI.SetTimeout(0.5);
    
    // Setup measurement
    VI.InitializeMeasure(pins);
    VI.ClearMeasurements(pins);
    VI.SetAccuracy(pins, VI_ACCURACY_LOW );
    VI.ForceV(pins, 0, 6);

    VI.SetSamplesAverageCount(PinML("pin5"),4); // AVG_COUNT 0x2
    VI.SetSamplesAverageCount(PinML("pin6"),1024); // AVG_COUNT 0xA

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.SetMeasureSamples(pins, numberOfSamples);
    VI.SetMeasureDelay(pins, 15e-3); //15ms
    
    VI.ForceV(pins, 6, 6);
    TIME.Wait(0.01);
    
    FloatM1D result;
    IntS1D expDpsMeasureConfig(pins.GetNumPins(), (0x2 << DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET) | (0 << DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET));
    expDpsMeasureConfig[1] = (0xA << DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET) | (0 << DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET);

    VI.MeasureVAverage(pins, result, 0.0);
    CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
    CHECK_EQUAL(expDpsMeasureConfig, RegRead(pins, DPS_MEASURE_CONFIG));
    CHECK_MASK(0, RegRead(pins, MEASURED_VALUE), 0x07000000); // No error bits set
    
    CHECK_CLOSE(6.0, result, 0.006);
            
    VI.ForceV(pins, 0, 20);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetMeasureSamples(pins, 1);

    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
    RegWrite(pins, EVENTS_SKIPPED, 0);
    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif // TEST_ADC_ERROR

#ifdef TEST_BYPASS
// Test the Bypass function. 
/* On the HUT board two additional resistors of 180K are placed. 
 * The resistors are placed between pin2 Bypass and pin 1 HiForce.
 * So the HiForce of pin 1 can be used to test the bypass input of pin2.
 */
TEST(Bypass)
{
    const double loadResistor = 200e3;
    const double bypassResistor = 180e3;
    const double forceVMax = 10.0;
    double resolution = forceVMax * (loadResistor / (loadResistor + bypassResistor)) * 0.14;
    double resolutionNotConnected = 50e-3; //50mV
    const int maxSteps = 5;
    
    VI_GATE_STATE gateStates[] = {VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ};

    printf("Start! TEST(BypassVM)\n");
    FloatM1D result;
    FloatM simValue = 0.0;
    // run both on simulator and tester
    
    PinML const pins("pin2");
    PinML const helpPins("pin1");
    UnsignedM1D res(pins.GetNumPins(), 0);

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    //Setup test pin
    VI.ForceV(pins, 5, 20);
    VI.InitializeMeasure (pins);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(pins, 1);
    VI.SetSamplesAverageCount(pins, 4);
    FloatM delay(UTL_VOID);
    VI.SetMeasureDelay(pins, delay);
    
    for (int gateStateIdx=0; gateStateIdx < (sizeof(gateStates)/sizeof(gateStates[0])); ++gateStateIdx)
    {
        VI_GATE_STATE gateState = gateStates[gateStateIdx];

        VI.Gate(pins, gateState);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);

        //Measure without help pin connected
        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, res, 0);
        CHECK_EQUAL(0, res);
        VI.MeasureVAverage(pins, result, simValue);
        CHECK_CLOSE(0, result, resolution);

        //Connect help pin and force 2.5V
        VI.SetMeasureIRange(helpPins, 0.025);
        VI.ForceV(helpPins, 0, 20.0);
        VI.Connect(helpPins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(helpPins, VI_MODE_REMOTE);
        VI.Gate(helpPins, VI_GATE_ON);
        TIME.Wait(0.1);

        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_THROUGH, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
        CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND);
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);

        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(helpPins));
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(helpPins));
        CHECK_MASK(0, RegRead(helpPins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND);
        CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(helpPins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);

        for (int iStep=0; iStep<maxSteps; ++iStep)
        {
            double forceVValue = forceVMax - ((forceVMax / (maxSteps - 1)) * iStep);
            double expBypassValue = forceVValue * (loadResistor / (loadResistor + bypassResistor));

            VI.ForceV(helpPins, forceVValue, 20.0);
            TIME.Wait(0.1);

            //Measure with help pin connected and force 10V
            VI.ClearMeasurements(pins);
            VI.ReadMeasureCount(pins, res, 0);
            CHECK_EQUAL(0, res);

            VI.MeasureVAverage(pins, result, expBypassValue);
            CHECK_CLOSE(expBypassValue, result, resolution);
        }
    }

    //Disconnect help pin
    VI.Gate(helpPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(helpPins);
    TIME.Wait(0.1);
    
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    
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
#endif //TEST_BYPASS

#ifdef TEST_START_MEASURE_ASYNCHRONOUS
// Test the behaviour of asynchronous measurements. If measurements are done
// direct after each other. Each pin should have a measurement. 
TEST(MeasureAsynchronous)
{
    printf("Start! TEST(MeasureAsynchronous)\n");
    enum {DPS = 0, PVM, PCL, MAX_TYPE};
    
    PinM pin1("pin1");
    PinM pin2("pin2");
    PinM pin3("pin3");
    PinM pin4("pin4");
    PinM pin5("pin5");
    PinM pin6("pin6");
    PinML allPins = pin1 + pin2 + pin3 + pin4 + pin5 + pin6;
    CHECK( allPins.Valid() );
    
    double const loadBoardTimeOut = 1.0;

    VI.SetTimeout(loadBoardTimeOut); // 1.0 sec
    CHECK_EQUAL(loadBoardTimeOut, VI.GetTimeout());
    
    for (unsigned typeIndex = 0; typeIndex < MAX_TYPE; ++typeIndex)
    {
        VI_MEASURE_TYPE measureType;
        unsigned int startCommand;
        switch (typeIndex)
        {
            case DPS:
                VI.SetAccuracy(allPins, VI_ACCURACY_LOW);
                VI.ForceV(allPins, 0.0);
                measureType = VI_MEASURE_V;
                startCommand = START_MEASUREMENT_DPS | START_MEASUREMENT_DPS_WE;
                break;
            case PVM:
                VI.SetAccuracy(allPins, VI_ACCURACY_HIGH);
                VI.ForceV(allPins, 0.0);
                measureType = VI_MEASURE_V;
                startCommand = START_MEASUREMENT_PVM | START_MEASUREMENT_PVM_WE;
                break;
            case PCL:
                VI.SetAccuracy(allPins, VI_ACCURACY_LOW);
                VI.ForceI(allPins, MIN_I_FI2);
                measureType = VI_MEASURE_I;
                startCommand = START_MEASUREMENT_PCL | START_MEASUREMENT_PCL_WE;
                break;
            default:
                break;
        }
        VI.InitializeMeasure(allPins);
        VI.ClearMeasurements(allPins);
        CHECK_EQUAL(1, VI.GetMeasureSamples(allPins));
        VI.SetMeasureSamples(allPins, 1);
        CHECK_EQUAL(1, VI.GetMeasureSamples(allPins));
        VI.SetSamplesAverageCount(allPins, 4);

        CHECK_EQUAL(0, RegRead(pin1, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin2, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin3, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin4, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin5, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin6, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(allPins, MEAS_BUF_POINTER));

        VI.StartMeasure(pin1, measureType, VI_MEASURE_AVERAGE);
        VI.StartMeasure(pin2, measureType, VI_MEASURE_AVERAGE);
        VI.StartMeasure(pin3, measureType, VI_MEASURE_AVERAGE);
        VI.StartMeasure(pin4, measureType, VI_MEASURE_AVERAGE);
        VI.StartMeasure(pin5, measureType, VI_MEASURE_AVERAGE);
        VI.StartMeasure(pin6, measureType, VI_MEASURE_AVERAGE);

        CHECK_EQUAL(false, VI.Wait(allPins));

        CHECK_EQUAL(1, RegRead(pin1, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin2, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin3, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin4, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin5, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin6, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(allPins, MEAS_BUF_POINTER));

        // Do a lowlevel asynchronous start on the channels
        VI.ClearMeasurements(allPins);

        CHECK_EQUAL(0, RegRead(pin1, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin2, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin3, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin4, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin5, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pin6, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(allPins, MEAS_BUF_POINTER));

        
        RegWrite(pin1, START_MEASUREMENT, startCommand);
        RegWrite(pin2, START_MEASUREMENT, startCommand);
        RegWrite(pin3, START_MEASUREMENT, startCommand);
        RegWrite(pin4, START_MEASUREMENT, startCommand);
        RegWrite(pin5, START_MEASUREMENT, startCommand);
        RegWrite(pin6, START_MEASUREMENT, startCommand);
        
        CHECK_EQUAL(false, VI.Wait(allPins));

        CHECK_EQUAL(1, RegRead(pin1, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin2, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin3, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin4, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin5, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(pin6, MEAS_BUF_POINTER));
        CHECK_EQUAL(1, RegRead(allPins, MEAS_BUF_POINTER));
    }
    VI.ForceV(allPins, 0.0); // switch back to ForceV
    CHECK_MASK( 0, RegRead(allPins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(allPins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(allPins, ADC_EVENTS_SKIPPED));
    RegWrite(allPins, EVENTS_SKIPPED, 0);
    RegWrite(allPins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(allPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif //TEST_START_MEASURE_ASYNCHRONOUS

#ifdef TEST_WAVE_MEAS_WITH_INTERNAL_TRIGGER

struct WAVE_MEAS_VECTOR {
    char        pinName[20];
    int         gang;
    float       resistor;
    float       startLevel;
    float       stopLevel;
    int         samples;
    float       error;
    float       sampleRate;
    int         loopCount;
};

// Test the wafeform and measurement with the internal timer.
TEST(WaveMeasWithInternalTrigger)
{
    printf("Start! TEST(WaveMeasWithInternalTrigger)\n");
    
    WAVE_MEAS_VECTOR vectors[] = 
    {
        {"pin1",        1,      1000000.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin2",        1,       200000.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin3",        1,        20000.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin4",        1,         2000.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin5",        1,          200.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin6",        1,           16.0, 0.0, 5.0, 100, 0.0075, 500, 1},
        {"pin9",        2,            8.0, 0.0, 5.0, 100, 0.015 , 500, 1}, // For ganged channels use wider limits to allow for some overshoot from last sample to first sample
        {"pin11",       4,            4.0, 0.0, 5.0, 100, 0.015 , 500, 1},
        {"pin13",       8,            2.0, 0.0, 5.0, 100, 0.015 , 500, 1},
        {"pin14",      16,            1.0, 0.0, 5.0, 100, 0.015 , 500, 1}, 
        {"pin1",        1,      1000000.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin2",        1,       200000.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin3",        1,        20000.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin4",        1,         2000.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin5",        1,          200.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin6",        1,           16.0, 0.0, 5.0, 10, 0.0075, 500, 3},
        {"pin9",        2,            8.0, 0.0, 5.0, 10, 0.015 , 500, 3},
        {"pin11",       4,            4.0, 0.0, 5.0, 10, 0.015 , 500, 3},
        {"pin13",       8,            2.0, 0.0, 5.0, 10, 0.015 , 500, 3},
        {"pin14",      16,            1.0, 0.0, 5.0, 10, 0.015 , 500, 3}, 
        {"pin1",        1,      1000000.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin2",        1,       200000.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin3",        1,        20000.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin4",        1,         2000.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin5",        1,          200.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin6",        1,           16.0, 0.0, 5.0, 10, 0.0075, 250, 1},
        {"pin9",        2,            8.0, 0.0, 5.0, 10, 0.015 , 250, 1},
        {"pin11",       4,            4.0, 0.0, 5.0, 10, 0.015 , 250, 1},
        {"pin13",       8,            2.0, 0.0, 5.0, 10, 0.015 , 250, 1},
        {"pin14",      16,            1.0, 0.0, 5.0, 10, 0.015 , 250, 1}, 
    };
    
    VI.SetTimeout(1.0);
    
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx)
    {
        PinML pins (vectors[vectorIdx].pinName); 
        CHECK( pins.Valid() );
        
        int numberOfSamples = ((vectors[vectorIdx].samples * vectors[vectorIdx].loopCount) + 1);
        
        VI.InitializeMeasure(pins);
        VI.SetAccuracy(pins, VI_ACCURACY_LOW );
        VI.SetSamplesAverageCount(pins, 4);

        VI.ForceV(pins, 0, vectors[vectorIdx].stopLevel); // Set force voltage range
        
        VI.DefineRampWaveform("MyWaveform", pins, vectors[vectorIdx].startLevel, vectors[vectorIdx].stopLevel, vectors[vectorIdx].samples);
        VI.SetWaveformSampleRate("MyWaveform", vectors[vectorIdx].sampleRate);
        VI.SetWaveformLoopCount("MyWaveform", vectors[vectorIdx].loopCount);
        VI.LoadWaveform("MyWaveform");
        VI.SelectWaveform("MyWaveform", pins);
        VI.PrepareWaveform();
        CHECK_CLOSE(vectors[vectorIdx].stopLevel, VI.GetWaveformRange("MyWaveform", pins), 0.001);
        
        CHECK_EQUAL(vectors[vectorIdx].sampleRate, VI.GetWaveformSampleRate("MyWaveform", pins));
        CHECK_EQUAL(vectors[vectorIdx].loopCount, VI.GetWaveformLoopCount("MyWaveform"));
        
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        
        // Setup measurement
        VI.ClearMeasurements(pins);
        VI.SetMeasureVRange(pins, vectors[vectorIdx].stopLevel);
        VI.SetMeasureSamples(pins, numberOfSamples);
        float sampleDelay(1/((float)vectors[vectorIdx].sampleRate));
        VI.SetMeasureDelay(pins, sampleDelay);
        FloatM2D result;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        int gang(vectors[vectorIdx].gang); 
        
        VI.SetClampsI(pins, 0.300 * gang, -0.1 * gang);
        
        VI.ForceV(pins, (vectors[vectorIdx].stopLevel/2), vectors[vectorIdx].stopLevel);
        
        VI.SetTimeout((vectors[vectorIdx].samples + 1)*sampleDelay*vectors[vectorIdx].loopCount * 1.05); //Total time + 5%

        //Start multiple measurement only (without wave)
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        TIME.StartTimer();
        CHECK_EQUAL(0, RegRead(pins, MEAS_BUF_POINTER));
        CHECK_EQUAL(MEASURE_EVENTS_COUNT_GATE_EN, RegRead(pins, MEASURE_EVENTS_COUNT));
        CHECK_EQUAL(false, VI.Wait(pins));
        CHECK_CLOSE(numberOfSamples*sampleDelay, TIME.StopTimer(), 0.0025);
        CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
        CHECK_EQUAL(numberOfSamples, RegRead(pins, MEASURE_EVENTS_COUNT));
        //Check content
        VI.ReadMeasureSamples(pins, result, 0.0);
        CHECK_CLOSE((vectors[vectorIdx].stopLevel/2), result, (vectors[vectorIdx].stopLevel/2) * 0.05);
        
        VI.ClearMeasurements(pins);
        
        //Start Waveform only
        VI.StartWaveform(pins);
        //SPR164266
        CHECK_CLOSE((unsigned int)(sampleDelay/EVENT_TIMER_LSB) ,RegRead(pins, EVENT_TIMER),1);
        TIME.StartTimer();
        CHECK_EQUAL(false, VI.Wait(pins));
        CHECK_CLOSE(numberOfSamples * sampleDelay, TIME.StopTimer(), 0.0025);
        CHECK_EQUAL(vectors[vectorIdx].samples - 1, RegRead(pins, WAVE_BUF_POINTER));

        // Extend sample period to avoid undershoot issue. It should be recovered after this test.
        RegWrite(pins, DPS_MEASURE_CONFIG, DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 1);
        
        //Start Waveform and Measurement in parallel. so the measure measures the wave
        VI.StartWaveform(pins);
        CHECK_CLOSE((unsigned int)(sampleDelay/EVENT_TIMER_LSB) ,RegRead(pins, EVENT_TIMER),1);
        CHECK_EQUAL(0, RegRead(pins, WAVE_BUF_POINTER));
        TIME.StartTimer();
        VI.MeasureVSamples(pins, result, 0.0);

        // Recover the sample period.
        RegWrite(pins, DPS_MEASURE_CONFIG, DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE);

        CHECK_CLOSE((unsigned int)(sampleDelay/EVENT_TIMER_LSB) ,RegRead(pins, EVENT_TIMER),1);
        CHECK_EQUAL(false, VI.Wait(pins));
        //Check if the elapsed time is correct
        CHECK_CLOSE(numberOfSamples*sampleDelay, TIME.StopTimer(), 0.005);
        
        //check all internal pointers
        CHECK_EQUAL(numberOfSamples, RegRead(pins, MEAS_BUF_POINTER));
        CHECK_EQUAL(0, RegRead(pins, MEASURE_EVENTS_COUNT));
        CHECK_EQUAL(vectors[vectorIdx].samples - 1, RegRead(pins, WAVE_BUF_POINTER));
        
        // Check the result values
        for (int i=0; i< numberOfSamples; ++i)
        {
            if (i < (numberOfSamples - 1))
            {
                int waveIndex = i % vectors[vectorIdx].samples;
                double step = ((vectors[vectorIdx].stopLevel-vectors[vectorIdx].startLevel)/(vectors[vectorIdx].samples-1));
                double expected = vectors[vectorIdx].startLevel + (waveIndex*((vectors[vectorIdx].stopLevel-vectors[vectorIdx].startLevel)/(vectors[vectorIdx].samples-1)));
                CHECK_CLOSE(expected, result[0][i], vectors[vectorIdx].error);
            }
            else
            {
                CHECK_CLOSE(vectors[vectorIdx].stopLevel, result[0][i], vectors[vectorIdx].error);
            }
        }

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
        VI.StopWaveform(pins);
        VI.DeleteAllWaveforms ();
        VI.ForceV(pins, 0, 20); // switch to 20V Range
        VI.SetMeasureIRange(pins, 0.025 * gang);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        VI.Wait(pins);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //TEST_WAVE_MEAS_WITH_INTERNAL_TRIGGER

#ifdef TEST_CONFIG
/* This test uses the vectors for a configuration test.
 * If the vector is valid depends on the pin we try to use it. The function vectorApplicable
 * checks if the vector will result in an error or will be succesful.
 */
struct CHAN_CONFIG_VECTORS {
    double        maxV;       /**< input maxVoltage           */
    double        maxI;       /**< input maxCurrent           */
    bool          result;     /**< expected result            */
    QUADRANT_TYPE quadrant;   /**< expected quadrant          */
    OUTPUT_TYPE   output;     /**< expected output type       */
    unsigned int  gang;       /**< expected number of ganging */
};

CHAN_CONFIG_VECTORS vectors[] =
{
//    maxV, maxI,   result, quadrant,     output,        gang
    { 20.1, 0,      false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },//0
    { 20.1, 0.200,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 20.0, 0.401,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 20.0, 0.400,  true,   Q1,           DPS_FORCE,     16 },
    { 20.0, 0.399,  true,   Q1,           DPS_FORCE,     16 },
    { 20.0, 0.201,  true,   Q1,           DPS_FORCE,     16 },
    { 20.0, 0.200,  true,   Q1,           DPS_FORCE,      8 },
    { 20.0, 0.199,  true,   Q1,           DPS_FORCE,      8 },
    { 20.0, 0.101,  true,   Q1,           DPS_FORCE,      8 },
    { 20.0, 0.100,  true,   Q1,           DPS_FORCE,      4 },
    { 20.0, 0.099,  true,   Q1,           DPS_FORCE,      4 },//10
    { 20.0, 0.051,  true,   Q1,           DPS_FORCE,      4 },//11
    { 20.0, 0.050,  true,   Q1,           DPS_FORCE,      2 },//12
    { 20.0, 0.049,  true,   Q1,           DPS_FORCE,      2 },//13
    { 20.0, 0.026,  true,   Q1,           DPS_FORCE,      2 },//14
    { 20.0, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 20.0, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 20.0, 0.001,  true,   Q1,           DPS_FORCE,      1 },
    { 6.01, 0.401,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 6.01, 0.400,  true,   Q1,           DPS_FORCE,     16 },
    { 6.01, 0.399,  true,   Q1,           DPS_FORCE,     16 },//20
    { 6.01, 0.201,  true,   Q1,           DPS_FORCE,     16 },
    { 6.01, 0.200,  true,   Q1,           DPS_FORCE,      8 },
    { 6.01, 0.199,  true,   Q1,           DPS_FORCE,      8 },
    { 6.01, 0.101,  true,   Q1,           DPS_FORCE,      8 },
    { 6.01, 0.100,  true,   Q1,           DPS_FORCE,      4 },
    { 6.01, 0.099,  true,   Q1,           DPS_FORCE,      4 },
    { 6.01, 0.051,  true,   Q1,           DPS_FORCE,      4 },
    { 6.01, 0.050,  true,   Q1,           DPS_FORCE,      2 },
    { 6.01, 0.049,  true,   Q1,           DPS_FORCE,      2 },
    { 6.01, 0.026,  true,   Q1,           DPS_FORCE,      2 },//30
    { 6.01, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 6.01, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 6.01, 0.001,  true,   Q1,           DPS_FORCE,      1 },
    { 6.00, 8.001,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 6.00, 8.000,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 6.00, 7.999,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 6.00, 4.001,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 6.00, 4.000,  true,   Q1,           DPS_EXTFORCE2,  8 },
    { 6.00, 3.999,  true,   Q1,           DPS_EXTFORCE2,  8 },
    { 6.00, 2.001,  true,   Q1,           DPS_EXTFORCE2,  8 },//40
    { 6.00, 2.000,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 6.00, 1.999,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 6.00, 1.001,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 6.00, 1.000,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 6.00, 0.999,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 6.00, 0.501,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 6.00, 0.500,  true,   Q1,           DPS_EXTFORCE2,  1 },//47
    { 6.00, 0.499,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 6.00, 0.026,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 6.00, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 6.00, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 6.00, 0.001,  true,   Q1,           DPS_FORCE,      1 },
    { 2.51, 8.001,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 2.51, 8.000,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 2.51, 7.999,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 2.51, 4.001,  true,   Q1,           DPS_EXTFORCE2, 16 },
    { 2.51, 4.000,  true,   Q1,           DPS_EXTFORCE2,  8 },
    { 2.51, 3.999,  true,   Q1,           DPS_EXTFORCE2,  8 },
    { 2.51, 2.001,  true,   Q1,           DPS_EXTFORCE2,  8 },
    { 2.51, 2.000,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 2.51, 1.999,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 2.51, 1.001,  true,   Q1,           DPS_EXTFORCE2,  4 },
    { 2.51, 1.000,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 2.51, 0.999,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 2.51, 0.501,  true,   Q1,           DPS_EXTFORCE2,  2 },
    { 2.51, 0.500,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.51, 0.499,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.51, 0.026,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.51, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 2.51, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 2.51, 0.001,  true,   Q1,           DPS_FORCE,      1 },
    { 2.50, 16.01,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 2.50, 16.00,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 2.50, 15.99,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 2.50, 8.001,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 2.50, 8.000,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 2.50, 7.999,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 2.50, 4.001,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 2.50, 4.000,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 2.50, 3.999,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 2.50, 2.001,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 2.50, 2.000,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 2.50, 1.999,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 2.50, 1.001,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 2.50, 1.000,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 2.50, 0.999,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 2.50, 0.501,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 2.50, 0.500,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.50, 0.499,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.50, 0.026,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 2.50, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 2.50, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 2.50, 0.001,  true,   Q1,           DPS_FORCE,      1 },
    { 0.01, 16.01,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 0.01, 16.00,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 0.01, 15.99,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 0.01, 8.001,  true,   Q1,           DPS_EXTFORCE1, 16 },
    { 0.01, 8.000,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 0.01, 7.999,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 0.01, 4.001,  true,   Q1,           DPS_EXTFORCE1,  8 },
    { 0.01, 4.000,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 0.01, 3.999,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 0.01, 2.001,  true,   Q1,           DPS_EXTFORCE1,  4 },
    { 0.01, 2.000,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 0.01, 1.999,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 0.01, 1.001,  true,   Q1,           DPS_EXTFORCE1,  2 },
    { 0.01, 1.000,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 0.01, 0.999,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 0.01, 0.501,  true,   Q1,           DPS_EXTFORCE1,  1 },
    { 0.01, 0.500,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 0.01, 0.499,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 0.01, 0.026,  true,   Q1,           DPS_EXTFORCE2,  1 },
    { 0.01, 0.025,  true,   Q1,           DPS_FORCE,      1 },
    { 0.01, 0.024,  true,   Q1,           DPS_FORCE,      1 },
    { 0.01, 0.001,  true,   Q1,           DPS_FORCE,      1 },
// Q2
    {-2.51, 0,      false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.51, 0.500,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.50, 0.801,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.50, 0.800,  true,   Q2,           PCL_Q2,         4 },
    {-2.50, 0.799,  true,   Q2,           PCL_Q2,         4 },
    {-2.50, 0.401,  true,   Q2,           PCL_Q2,         4 },
    {-2.50, 0.400,  true,   Q2,           PCL_Q2,         2 },
    {-2.50, 0.399,  true,   Q2,           PCL_Q2,         2 },
    {-2.50, 0.201,  true,   Q2,           PCL_Q2,         2 },
    {-2.50, 0.200,  true,   Q2,           PCL_Q2,         1 },
    {-2.50, 0.199,  true,   Q2,           PCL_Q2,         1 },
    {-2.50, 0.001,  true,   Q2,           PCL_Q2,         1 },
    {-0.01, 0.801,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-0.01, 0.800,  true,   Q2,           PCL_Q2,         4 },
    {-0.01, 0.799,  true,   Q2,           PCL_Q2,         4 },
    {-0.01, 0.401,  true,   Q2,           PCL_Q2,         4 },
    {-0.01, 0.400,  true,   Q2,           PCL_Q2,         2 },
    {-0.01, 0.399,  true,   Q2,           PCL_Q2,         2 },
    {-0.01, 0.201,  true,   Q2,           PCL_Q2,         2 },
    {-0.01, 0.200,  true,   Q2,           PCL_Q2,         1 },
    {-0.01, 0.199,  true,   Q2,           PCL_Q2,         1 },
    {-0.01, 0.001,  true,   Q2,           PCL_Q2,         1 },
// Q3
    {-2.51, 0,      false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.51,-1.000,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.50,-1.601,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-2.50,-1.600,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-2.50,-1.599,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-2.50,-0.801,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-2.50,-0.800,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-2.50,-0.799,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-2.50,-0.401,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-2.50,-0.400,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-2.50,-0.399,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-2.50,-0.201,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-2.50,-0.200,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-2.50,-0.199,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-2.50,-0.101,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-2.50,-0.100,  true,   Q3,           DPS_EXTFORCE2,  1 },
    {-2.50,-0.099,  true,   Q3,           DPS_EXTFORCE2,  1 },
    {-2.50,-0.001,  true,   Q3,           DPS_EXTFORCE2,  1 },
    {-0.01,-1.601,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    {-0.01,-1.600,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-0.01,-1.599,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-0.01,-0.801,  true,   Q3,           DPS_EXTFORCE2, 16 },
    {-0.01,-0.800,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-0.01,-0.799,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-0.01,-0.401,  true,   Q3,           DPS_EXTFORCE2,  8 },
    {-0.01,-0.400,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-0.01,-0.399,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-0.01,-0.201,  true,   Q3,           DPS_EXTFORCE2,  4 },
    {-0.01,-0.200,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-0.01,-0.199,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-0.01,-0.101,  true,   Q3,           DPS_EXTFORCE2,  2 },
    {-0.01,-0.100,  true,   Q3,           DPS_EXTFORCE2,  1 },
    {-0.01,-0.099,  true,   Q3,           DPS_EXTFORCE2,  1 },
    {-0.01,-0.001,  true,   Q3,           DPS_EXTFORCE2,  1 },
// Q4
    { 8.01, 0,      false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 8.01, 0.500,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 8.00,-0.801,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 8.00,-0.800,  true,   Q4,           PCL_Q4LO,       4 },
    { 8.00,-0.799,  true,   Q4,           PCL_Q4LO,       4 },
    { 8.00,-0.401,  true,   Q4,           PCL_Q4LO,       4 },
    { 8.00,-0.400,  true,   Q4,           PCL_Q4LO,       2 },
    { 8.00,-0.399,  true,   Q4,           PCL_Q4LO,       2 },
    { 8.00,-0.201,  true,   Q4,           PCL_Q4LO,       2 },
    { 8.00,-0.200,  true,   Q4,           PCL_Q4LO,       1 },
    { 8.00,-0.199,  true,   Q4,           PCL_Q4LO,       1 },
    { 8.00,-0.001,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.51,-0.801,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 2.51,-0.800,  true,   Q4,           PCL_Q4LO,       4 },
    { 2.51,-0.799,  true,   Q4,           PCL_Q4LO,       4 },
    { 2.51,-0.401,  true,   Q4,           PCL_Q4LO,       4 },
    { 2.51,-0.400,  true,   Q4,           PCL_Q4LO,       2 },
    { 2.51,-0.399,  true,   Q4,           PCL_Q4LO,       2 },
    { 2.51,-0.201,  true,   Q4,           PCL_Q4LO,       2 },
    { 2.51,-0.200,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.51,-0.199,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.51,-0.001,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.50,-4.001,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 2.50,-4.000,  true,   Q4,           PCL_Q4HI,       4 },
    { 2.50,-3.999,  true,   Q4,           PCL_Q4HI,       4 },
    { 2.50,-2.001,  true,   Q4,           PCL_Q4HI,       4 },
    { 2.50,-2.000,  true,   Q4,           PCL_Q4HI,       2 },
    { 2.50,-1.999,  true,   Q4,           PCL_Q4HI,       2 },
    { 2.50,-1.001,  true,   Q4,           PCL_Q4HI,       2 },
    { 2.50,-1.000,  true,   Q4,           PCL_Q4HI,       1 },
    { 2.50,-0.999,  true,   Q4,           PCL_Q4HI,       1 },
    { 2.50,-0.201,  true,   Q4,           PCL_Q4HI,       1 },
    { 2.50,-0.200,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.50,-0.199,  true,   Q4,           PCL_Q4LO,       1 },
    { 2.50,-0.001,  true,   Q4,           PCL_Q4LO,       1 },
    { 0.01,-4.001,  false,  Q_UNKNOWN,    OT_UNKNOWN,     0 },
    { 0.01,-4.000,  true,   Q4,           PCL_Q4HI,       4 },
    { 0.01,-3.999,  true,   Q4,           PCL_Q4HI,       4 },
    { 0.01,-2.001,  true,   Q4,           PCL_Q4HI,       4 },
    { 0.01,-2.000,  true,   Q4,           PCL_Q4HI,       2 },
    { 0.01,-1.999,  true,   Q4,           PCL_Q4HI,       2 },
    { 0.01,-1.001,  true,   Q4,           PCL_Q4HI,       2 },
    { 0.01,-1.000,  true,   Q4,           PCL_Q4HI,       1 },
    { 0.01,-0.999,  true,   Q4,           PCL_Q4HI,       1 },
    { 0.01,-0.201,  true,   Q4,           PCL_Q4HI,       1 },
    { 0.01,-0.200,  true,   Q4,           PCL_Q4LO,       1 },
    { 0.01,-0.199,  true,   Q4,           PCL_Q4LO,       1 },
    { 0.01,-0.001,  true,   Q4,           PCL_Q4LO,       1 },
};

bool vectorApplicable(CHAN_CONFIG_VECTORS vector, int gangMultiplier)
{
    bool result = false;

    if ((vector.quadrant == Q1)||(vector.quadrant == Q3))
    {
        /* in case of Q1 and Q3 the vector is applicable if the gang of the vector can map on the
         * gang of the configured pin
         */
        if (vector.gang <= gangMultiplier)
        {
            result = vector.result;
        }
    }
    else
    {
        /* in case of Q2 and Q4 the vector is applicable if the gang of the vector can map on the
         * gang of the configured pin
         * configuration.gang     vector.gang   applicable
         *   1                      1             true
         *   1                      >1            false
         *   2                      1 or 2        true
         *   2                      >2            false
         *   4                      1 or 2        true
         *   4                      >2            false
         *   8                      1 or 2        true
         *   8                      >2            false
         *   16                     all           true
         */
        if (gangMultiplier == 1)
        {
            if (vector.gang == 1)
            {
                result = vector.result;
            }
        }
        else if (gangMultiplier < 16)
        {
            if (vector.gang <= 2)
            {
                result = vector.result;
            }
        }
        else
        {
            result = vector.result;
        }
    }
    return result;
};

// Test the Config routines
TEST(Config)
{
    printf("Start! TEST(Config)\n");
    // run both on simulator and tester

    enum {gangSize = 5};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};

    PinML const pin13dupe("pin13dupe");
    VI.SetConfigIndependent(pin13dupe); //This enable pin13(pinGroupGangBy8) to config again
    PinML const pin13("pin13");
    VI.SetConfigIndependent(pin13); 
    VI.SetConfig(pin13, 20, 0.2);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

        FloatM1D        oldConfigV      = VI.GetConfigV(pins);
        FloatM1D        oldConfigI      = VI.GetConfigI(pins);
        VIForceTypeM1D  oldForceType    = VI.GetForceType(pins);
        FloatM1D        oldIClampMin    = VI.GetClampImin(pins);
        FloatM1D        oldIClampMax    = VI.GetClampImax(pins);
        FloatM1D        oldVForceRange  = VI.GetForceVRange(pins);
        FloatM1D        oldIForceRange  = VI.GetForceIRange(pins);
        FloatM1D        oldMeasureVRange = VI.GetMeasureVRange(pins);
        FloatM1D        oldMeasureIRange = VI.GetMeasureIRange(pins);
        IntM1D          oldPCL_CONNECT  = RegRead(pins, PCL_CONNECT);

        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.SetDefaultBandwidth(pins);
        int oldGang=gangMultiplier;
        for (int i=0; i < (sizeof(vectors)/sizeof(vectors[0])); i++ )
        {
            FloatM1D        newConfigV = VI.GetConfigV(pins);
            FloatM1D        newConfigI = VI.GetConfigI(pins);
            VIForceTypeM1D  newForceType = VI.GetForceType(pins);
            FloatM1D        newIClampMin    = VI.GetClampImin(pins);
            FloatM1D        newIClampMax    = VI.GetClampImax(pins);
            FloatM1D        newVForceRange  = VI.GetForceVRange(pins);
            FloatM1D        newIForceRange  = VI.GetForceIRange(pins);
            FloatM1D        newMeasureVRange = VI.GetMeasureVRange(pins);
            FloatM1D        newMeasureIRange = VI.GetMeasureIRange(pins);
            IntM1D    newAD5560_SYS_CTRL      = RegRead(pins, AD5560_SYS_CTRL);
            IntM1D    newAD5560_DPS_REG1      = RegRead(pins, AD5560_DPS_REG1);
            IntM1D    newAD5560_DPS_REG2      = RegRead(pins, AD5560_DPS_REG2);
            IntM1D    newAD5560_FIN_DAC_X1    = RegRead(pins, AD5560_FIN_DAC_X1);
            IntM1D    newAD5560_CLL_DAC_X1    = RegRead(pins, AD5560_CLL_DAC_X1);
            IntM1D    newAD5560_CLH_DAC_X1    = RegRead(pins, AD5560_CLH_DAC_X1);
            IntM1D    newPCL_CONNECT  = RegRead(pins, PCL_CONNECT);
            if (vectorApplicable(vectors[i], gangMultiplier))
            {
                //Ungang the channel
                VI.SetConfigIndependent(pins);
                newConfigV = VI.GetConfigV(pins);
                newConfigI = VI.GetConfigI(pins);
                newForceType = VI.GetForceType(pins);
                newIClampMin    = VI.GetClampImin(pins);
                newIClampMax    = VI.GetClampImax(pins);
                newVForceRange  = VI.GetForceVRange(pins);
                newIForceRange  = VI.GetForceIRange(pins);
                newMeasureVRange = VI.GetMeasureVRange(pins);
                newMeasureIRange = VI.GetMeasureIRange(pins);
                newAD5560_SYS_CTRL      = RegRead(pins, AD5560_SYS_CTRL);
                newAD5560_DPS_REG1      = RegRead(pins, AD5560_DPS_REG1);
                newAD5560_DPS_REG2      = RegRead(pins, AD5560_DPS_REG2);
                newAD5560_FIN_DAC_X1    = RegRead(pins, AD5560_FIN_DAC_X1);
                newAD5560_CLL_DAC_X1    = RegRead(pins, AD5560_CLL_DAC_X1);
                newAD5560_CLH_DAC_X1    = RegRead(pins, AD5560_CLH_DAC_X1);
                newPCL_CONNECT  = RegRead(pins, PCL_CONNECT);

                CHECK_EQUAL(oldConfigV, newConfigV);
                CHECK_EQUAL(oldConfigI/oldGang, newConfigI);
                CHECK_EQUAL(oldForceType, newForceType);
                CHECK_EQUAL(oldIClampMin/oldGang, newIClampMin);
                CHECK_EQUAL(oldIClampMax/oldGang, newIClampMax);
                CHECK_EQUAL(oldVForceRange, newVForceRange);
                if (oldForceType == VI_FORCE_V)
                {
                    // DPS
                    CHECK_EQUAL(oldIForceRange/GetPclGangMultiplier(oldGang), newIForceRange);
                }
                else
                {
                    // PCL
                    CHECK_EQUAL(oldIForceRange/oldGang, newIForceRange);
                }
                CHECK_EQUAL(oldMeasureVRange, newMeasureVRange);
                CHECK_EQUAL(oldMeasureIRange/oldGang, newMeasureIRange);
                CHECK_EQUAL(oldPCL_CONNECT, newPCL_CONNECT);

                oldGang = 1;
                oldConfigV = newConfigV;
                oldConfigI = newConfigI;
                oldForceType = newForceType;
                oldIClampMin =      newIClampMin;
                oldIClampMax =      newIClampMax;
                oldVForceRange =    newVForceRange;
                oldIForceRange =    newIForceRange;
                oldMeasureVRange =  newMeasureVRange;
                oldMeasureIRange =  newMeasureIRange;
                oldPCL_CONNECT = newPCL_CONNECT;

                //Config the channel with new values
                VI.SetConfig(pins, vectors[i].maxV, vectors[i].maxI);
                newConfigV = VI.GetConfigV(pins);
                newConfigI = VI.GetConfigI(pins);
                newForceType = VI.GetForceType(pins);
                newIClampMin    = VI.GetClampImin(pins);
                newIClampMax    = VI.GetClampImax(pins);
                newVForceRange  = VI.GetForceVRange(pins);
                newIForceRange  = VI.GetForceIRange(pins);
                newMeasureVRange = VI.GetMeasureVRange(pins);
                newMeasureIRange = VI.GetMeasureIRange(pins);
                newAD5560_SYS_CTRL      = RegRead(pins, AD5560_SYS_CTRL);
                newAD5560_DPS_REG1      = RegRead(pins, AD5560_DPS_REG1);
                newAD5560_DPS_REG2      = RegRead(pins, AD5560_DPS_REG2);
                newAD5560_FIN_DAC_X1    = RegRead(pins, AD5560_FIN_DAC_X1);
                newAD5560_CLL_DAC_X1    = RegRead(pins, AD5560_CLL_DAC_X1);
                newAD5560_CLH_DAC_X1    = RegRead(pins, AD5560_CLH_DAC_X1);
                newPCL_CONNECT          = RegRead(pins, PCL_CONNECT);

                // SetConfig should be successful
                EXP_CONFIG expected = getExpected (vectors[i].quadrant, vectors[i].output, vectors[i].gang);
                CHECK_EQUAL(expected.configV,           newConfigV);
                CHECK_EQUAL(expected.configI,           newConfigI);
                CHECK_EQUAL(expected.forceType,         newForceType);
                CHECK_EQUAL(expected.iClampMin,         newIClampMin    );
                CHECK_EQUAL(expected.iClampMax,         newIClampMax    );
                CHECK_EQUAL(expected.vForceRange,       newVForceRange  );
                CHECK_EQUAL(expected.iForceRange,       newIForceRange  );
                CHECK_EQUAL(expected.measureVRange,     newMeasureVRange);
                CHECK_EQUAL(expected.measureIRange,     newMeasureIRange);
                CHECK_EQUAL(expected.regAD5560_SYS_CTRL  ,    newAD5560_SYS_CTRL  );
                CHECK_EQUAL(expected.regAD5560_DPS_REG1  ,    newAD5560_DPS_REG1  );
                CHECK_EQUAL(expected.regAD5560_DPS_REG2  ,    newAD5560_DPS_REG2  );
                CHECK_EQUAL(expected.regAD5560_FIN_DAC_X1,    newAD5560_FIN_DAC_X1);
                CHECK_EQUAL(expected.regAD5560_CLL_DAC_X1,    newAD5560_CLL_DAC_X1);
                CHECK_EQUAL(expected.regAD5560_CLH_DAC_X1,    newAD5560_CLH_DAC_X1);
                CHECK_EQUAL(expected.regPCL_CONNECT,    newPCL_CONNECT);

                oldGang = vectors[i].gang;
            }
            else
            {
                // SetConfig failed so values should be unchanged
                CHECK_EQUAL(oldConfigV,         newConfigV);
                CHECK_EQUAL(oldConfigI,         newConfigI);
                CHECK_EQUAL(oldForceType,       newForceType);
                CHECK_EQUAL(oldIClampMin,       newIClampMin);
                CHECK_EQUAL(oldIClampMax,       newIClampMax);
                CHECK_EQUAL(oldVForceRange,     newVForceRange);
                CHECK_EQUAL(oldIForceRange,     newIForceRange);
                CHECK_EQUAL(oldMeasureVRange,   newMeasureVRange);
                CHECK_EQUAL(oldMeasureIRange,   newMeasureIRange);
                CHECK_EQUAL(oldPCL_CONNECT,     newPCL_CONNECT);
            }
            oldConfigV = newConfigV;
            oldConfigI = newConfigI;
            oldForceType = newForceType;
            oldIClampMin = newIClampMin;
            oldIClampMax = newIClampMax;
            oldVForceRange = newVForceRange;
            oldIForceRange = newIForceRange;
            oldMeasureVRange = newMeasureVRange;
            oldMeasureIRange = newMeasureIRange;
            oldPCL_CONNECT = newPCL_CONNECT;
        }
        // Turn to ganged status again.
        VI.SetConfig(pins, MAX_V_FV2, MAX_I_FV2 * gangMultiplier);
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CONFIG

#ifdef TEST_VFVM_DC_TEST
TEST(VFVMDCTest) 
{
    printf("Start! TEST(VFVM DC Test)\n");

    PinML pins("pin1+pin2");
    int   numPins = pins.GetNumPins();

    // Setup an initial condition
    VI.ForceV(pins, 0);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

    double const vForce(1.2);
    double const percent(0.25);
    double const highLimit(vForce + vForce * percent);
    double const lowLimit(vForce - vForce * percent);

    // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, 
    //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
    DCTEST.Setup (
        pins,
        VI_FORCE_V, 
        vForce,
        2.5, 
        VI_MEASURE_V,
        10,
        0.100,
        -0.100, 
        highLimit,
        lowLimit);

    // Test parallel:
    // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, 
    //             MeasureDelay, Average, Results, SimulatedValue
    FloatM1D measurements;
    DCTEST.Measure (
        pins,
        MEASURE_PARALLEL,
        OPTIMIZE_FOR_SPEED,
        VI_NO_BREAK, 
        1e-6,
        1e-3,
        256,
        measurements,
        vForce);                  

//    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.2), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
        measurements < DCTEST.GetHighLimits(pins));

    // Test serial: 
    DCTEST.Measure (
        pins,
        MEASURE_SERIAL,
        OPTIMIZE_FOR_ACCURACY,
        VI_NO_BREAK, 
        1e-6,
        1e-3,
        256,
        measurements,
        vForce);                  

//    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.2), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
        measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);

    VI.Disconnect (pins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(1.2, info.ForceValues, 1e-6);
    CHECK_CLOSE(2.5, info.ForceRanges, 1e-6);
    CHECK_CLOSE(10, info.MeasureRanges, 1e-6);
    CHECK_CLOSE(-100e-3, info.ClampMinValues, 1e-6);
    CHECK_CLOSE(100e-3, info.ClampMaxValues, 1e-6);
    CHECK_CLOSE(1e-6, info.SettlingDelay, 0.1e-6);
    CHECK(info.MeasureDelays >= 0);
    
    VI.ForceV(pins, 0, 20);

    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
    RegWrite(pins, EVENTS_SKIPPED, 0);
    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif // TEST_VFVM_DC_TEST

#ifdef TEST_MEASURE_DELAY
// Test the Measure routines
TEST(MeasureDelay)
{
    printf("Start! TEST(MeasureDelay)\n");

    enum {gangSize = 5};
    enum { DPS=0, PVM, PCL, NUM_TYPES };

    const char* pinGroups[gangSize] = {"pin1", "pin9", "pin11", "pin13", "pin14"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    unsigned int const samplesAverageCount[] = {1, 2, 4, 32, 256, 512, 1024};
    unsigned int const expSamplesAverageCount[] = {0, 1, 2, 5, 8, 9, 10};
    VI_ACCURACY_MODE const accuracys[] = {VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    
    FloatS helpTimeout(VI.GetTimeout());
    VI.SetTimeout(5.0);
    
    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        unsigned int gangMultiplier(gangMultipliers[gangIdx]);
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );

        UnsignedM1D backupAverageCount(VI.GetSamplesAverageCount(pins));
        UnsignedM1D backupSamples(VI.GetMeasureSamples(pins));

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        UnsignedM1D numMeasurements;

        VI.InitializeMeasure(pins);
        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, numMeasurements, utlVoidM1D);
        CHECK_EQUAL(0, numMeasurements);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        VI.SetInvalidMeasureValue(pins, 18.5);
        CHECK_EQUAL(18.5, VI.GetInvalidMeasureValue(pins));
        VI.InitializeMeasure(pins);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));

        FloatM delay(UTL_VOID);

        VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 5e-6, gangMultiplier * 100e-3, gangMultiplier * -100e-3, UTL_VOID);

        for (int iAccuracy=0; iAccuracy < (sizeof(accuracys)/sizeof(accuracys[0])); ++iAccuracy)
        {
            VI_ACCURACY_MODE accuracy (accuracys[iAccuracy]);
            if ((VI_ACCURACY_HIGH== accuracy) && (gangIdx > 0))
            {
                // Problem with ganged channels and multiple channels in the same group for PVM measurements
                break;
            }
            for (int iSamplesAverageCount=0; iSamplesAverageCount < (sizeof(samplesAverageCount)/sizeof(samplesAverageCount[0])); ++iSamplesAverageCount)
            {
                unsigned int averageCount(samplesAverageCount[iSamplesAverageCount]);

                VI.SetAccuracy(pins, accuracy);
                VI.SetMeasureDelay(pins, delay);
                VI.SetSamplesAverageCount(pins, averageCount);
                VI.SetMeasureSamples(pins, 2);

                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                CHECK_EQUAL(false, VI.Wait(pins));

                //double measureDelay;
                if(VI_ACCURACY_LOW== accuracy)
                {   
                    CHECK_CLOSE((MEAS_DELAY_DPS(averageCount) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1.4);
                    //measureDelay = MEAS_DELAY_DPS(averageCount);
                }
                else
                {
                    CHECK_CLOSE((MEAS_DELAY_PVM(averageCount) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1.4);
                    //measureDelay = MEAS_DELAY_PVM(averageCount);
                }
                CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins)); 
                
                // Todo if finished ->Next code is used to find the correct measure delay.
//                while (FPGA_STATUS_EVNT_OVLD == (RegRead(pins, FPGA_STATUS) & FPGA_STATUS_EVNT_OVLD))
//                {
//                    CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
//                    CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
//                    CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
//                    RegWrite(pins, EVENTS_SKIPPED, 0);
//                    RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
//                    RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
//
//                    if(VI_ACCURACY_LOW== accuracy)
//                    {
//                        measureDelay += 1e-6;
//                    }
//                    else
//                    {
//                        measureDelay += 1e-5;
//                    }
//                        
//                    std::cout << "measureDelay:" << measureDelay << std::endl;
//                    VI.SetMeasureDelay(pins, measureDelay);
//
//                    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
//                    CHECK_EQUAL(false, VI.Wait(pins));
//
//                    CHECK_CLOSE((measureDelay / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);
//                    CHECK_EQUAL(measureDelay, VI.GetMeasureDelay(pins)); 
//                }
                CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
                CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
                CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
                RegWrite(pins, EVENTS_SKIPPED, 0);
                RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
                RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
            }
        }

        VI.SetMeasureDelay(pins, delay);
        VI.ForceV(pins, 0, 20);
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        
        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        
        VI.SetSamplesAverageCount(pins, backupAverageCount);
        VI.SetMeasureSamples(pins, backupSamples);

        VI.InitializeMeasure(pins);
        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, numMeasurements, utlVoidM1D);
        CHECK_EQUAL(0, numMeasurements);
    }
    
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    
    VI.SetTimeout(helpTimeout);
}
#endif // TEST_MEASURE_DELAY

#ifdef TEST_INITIALIZE
// Test the Initialize function. 
TEST(Initialize)
{
    printf("Start! TEST(Initialize)\n");
    enum {gangSize = 5};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    unsigned int const gangMultipliersPCL[gangSize] = {1, 2, 2, 2, 4};

    UnsignedM1D res;

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        unsigned int gangMultiplier(gangMultipliers[gangIdx]);
        unsigned int gangMultiplierPCL(gangMultipliersPCL[gangIdx]);
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );
        VI.ReadAlarms(pins); // Dummy read back to reset alarms
        
        //Read out unchanged properties for later check
        
        // Config
        FloatM1D configV(VI.GetConfigV(pins));
        FloatM1D configI(VI.GetConfigI(pins));
        // Connect
        VIConnectModeM1D connectMode(VI.GetConnectMode(pins));
        // Clamp/Force
        FloatM1D clampVmax(VI.GetClampVmax(pins));
        FloatM1D clampVmin(VI.GetClampVmin(pins));
        VIForceTypeM1D forceType(pins.GetNumPins(), VI_FORCE_V);
        FloatM1D forceVRange(pins.GetNumPins(), MAX_V_FV2);
        FloatM1D forceIRange(pins.GetNumPins(), MAX_I_FI2 * gangMultiplierPCL);
        // Measure
        FloatM1D measureFilterFrequency(VI.GetMeasureFilterFrequency(pins));
        VIMeasureTypeM1D measureType(pins.GetNumPins(), VI_MEASURE_I);
        
        // Misc
        FloatM1D dutyCycleCredit(VI.ReadDutyCycleCredit(pins));
        
        for(int index = 0; index < 2; ++index)
        {
            // mess up the settings
            if(0 == index)
            {
                VI.Force(pins, VI_FORCE_V, 0.5, 6.0, 80.0e-3);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Gate(pins, VI_GATE_ON);                
            }
            else
            {
                VI.Force(pins, VI_FORCE_I, MAX_I_FI1 * gangMultiplierPCL, MIN_I_FI1 * gangMultiplierPCL, 0.0);
                //cannot connect here due to pcl sharing
            }
            
            VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(pins, 1.0);
            VI.SetAccuracy(pins, VI_ACCURACY_LOW);
            VI.SetMeasureVRange(pins, 1.0);
            VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 2.0e-6);

            //Initialize
            VI.Initialize(pins);

            //Check Registers
            CHECK_EQUAL(AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_GAIN_2, RegRead(pins, AD5560_SYS_CTRL));

            //Check influenced properties
            CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins)); //Configuration mode
            CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
            CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins)); //Connect path
            // assumption that this should be VI_SWITCH_HOT for the vis72
            CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins)); //Switch mode - VI_SWITCH_AUTO

            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins)); //Gate state - VI_GATE_OFF_LOZ
            
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)); //Trigger connection - disconnected
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP )); //Trigger connection - disconnected
            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)); //Trigger connection - disconnected
            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP )); //Trigger connection - disconnected
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
            FloatM1D expClampImax(pins.GetNumPins(),0.0);
            FloatM1D expClampImin(pins.GetNumPins(),0.0);
            FloatM1D expMeasureIRange(pins.GetNumPins(),0.0);
            FloatM1D expMeasureVRange(pins.GetNumPins(),0.0);
            FloatM1D expForceI(pins.GetNumPins(),0.0);

            expClampImax = MAX_I_FV2 * gangMultiplier;
            expClampImin = MIN_I_FV2 * gangMultiplier;
            expMeasureIRange = MAX_I_MI4 * gangMultiplier;
            expMeasureVRange = MAX_V_PVMMV1;
            expForceI = MIN_I_FI2 * gangMultiplierPCL;

            CHECK_EQUAL(expClampImax, VI.GetClampImax(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(expClampImin, VI.GetClampImin(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(expForceI, VI.GetForceI(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range
            CHECK_EQUAL(0.0, VI.GetForceV(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range

            CHECK_MASK(AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_CLEN, RegRead(pins, AD5560_DPS_REG1), 0xFF9F);

            //CHECK how to get value specified in Package tool
            CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins)); //Bandwidth - as specified in Package Tool; minimum overshoot otherwise
            CHECK_EQUAL(VIS72::VI::DEFAULT_CLOAD, VI. GetCompensationVCload(pins)); //Load capacitance - as specified in Package Tool; 0F otherwise

            CHECK_EQUAL(expMeasureIRange, VI.GetMeasureIRange(pins)); //Measure range - maximum open
            CHECK_EQUAL(1, VI.GetMeasureSamples(pins)); //Number of measure samples - 1
            CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins)); //Inter-sample measure delay - minimum constraint value

            // assumption that this should be VI_FILTER_LOW_PASS for the vis72
            CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins)); //Measure filter mode - VI_FILTER_BYPASS
            CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins)); //Invalid measure value - UTL_FAIL_VALUE
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins)); //Alarm status - cleared
            
            CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins)); //Accuracy mode - VI_ACCURACY_HIGH
            CHECK_EQUAL(expMeasureVRange, VI.GetMeasureVRange(pins)); //Measure range - maximum open
            VI.SetAccuracy(pins, VI_ACCURACY_LOW);
            CHECK_EQUAL(expMeasureVRange, VI.GetMeasureVRange(pins)); //Measure range - maximum open
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

            //Check unchanged properties
            // Config
            CHECK_CLOSE(configV, VI.GetConfigV(pins), 1e-10);
            CHECK_CLOSE(configI, VI.GetConfigI(pins), 1e-10);
            // Connect
            CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));
            // Clamp/Force
            CHECK_CLOSE(clampVmax, VI.GetClampVmax(pins), 1e-10);
            CHECK_CLOSE(clampVmin, VI.GetClampVmin(pins), 1e-10);
            CHECK_CLOSE(forceVRange, VI.GetForceVRange(pins), 1e-10);
            CHECK_CLOSE(forceIRange, VI.GetForceIRange(pins), 1e-10);
            // Measure
            CHECK_EQUAL(measureFilterFrequency, VI.GetMeasureFilterFrequency(pins));
            CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
            CHECK_EQUAL(measureType, VI.GetMeasureType(pins));
            // Misc
            CHECK_EQUAL(1.0, VI.GetTimeout()); // Set by generic driver to 1
            CHECK_EQUAL(dutyCycleCredit, VI.ReadDutyCycleCredit(pins));

            //Check Registers
            CHECK_EQUAL(AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_GAIN_2, RegRead(pins, AD5560_SYS_CTRL));

            //Extra check if bypass relay will be switched off during initialize
            VI.Gate(pins, VI_GATE_OFF_HIZ);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_MODE_THROUGH , VI.GetConnectMode(pins));
            CHECK_MASK(SWITCH_CONTROL_BYPASS, RegRead(pins, SWITCH_CONTROL), SWITCH_CONTROL_BYPASS);
            VI.Initialize(pins);
            CHECK_MASK(0, RegRead(pins, SWITCH_CONTROL), SWITCH_CONTROL_BYPASS);
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
            CHECK_EQUAL(AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_GAIN_2, RegRead(pins, AD5560_SYS_CTRL));
            CHECK_MASK(AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_CLEN, RegRead(pins, AD5560_DPS_REG1), 0xFF9F);

            CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
            RegWrite(pins, EVENTS_SKIPPED, 0);
            RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        }
    }
}
#endif //TEST_INITIALIZE

#ifdef TEST_POWER_OVERLOAD
// Test Power overload
/* This test will generate a power overload in two ways. 
 * It also checks the status after the power overload. (same as after VI.Initialize)
 */
void checkChannelStatusAfterOverload(UnitTest::TestResults& testResults_, UnitTest::TestDetails const& m_details, PinML pins, int gangMultiplier)
{
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins)); //Connect path
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins)); //Gate state - VI_GATE_OFF_LOZ
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    int gangMultiplierPCL = GetPclGangMultiplier(gangMultiplier);
    double expClampImax = MAX_I_FV2 * gangMultiplier;
    double expClampImin = MIN_I_FV2 * gangMultiplier;
    double expMeasureIRange = MAX_I_MI4 * gangMultiplier;
    double expMeasureVRange = MAX_V_PVMMV1;
    double expForceI = MIN_I_FI2 * gangMultiplierPCL;

    CHECK_EQUAL(expClampImax, VI.GetClampImax(pins)); //Voltage and current clamps - maximum open
    CHECK_EQUAL(expClampImin, VI.GetClampImin(pins)); //Voltage and current clamps - maximum open
    CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins)); //Voltage and current clamps - maximum open
    CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins)); //Voltage and current clamps - maximum open
    CHECK_EQUAL(expForceI, VI.GetForceI(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range
    CHECK_EQUAL(0.0, VI.GetForceV(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range
            
    CHECK_EQUAL(expMeasureIRange, VI.GetMeasureIRange(pins)); //Measure range - maximum open

    // Clamp/Force
    CHECK_CLOSE(MAX_V_FI, VI.GetClampVmax(pins), 1e-10);
    CHECK_CLOSE(MIN_V_FI, VI.GetClampVmin(pins), 1e-10);
    CHECK_CLOSE(MAX_V_FV, VI.GetForceVRange(pins), 1e-10);
    CHECK_CLOSE(MAX_I_FI * gangMultiplierPCL, VI.GetForceIRange(pins), 1e-10);

// Fix SPR 160682, add bit mask for PCL bits when disconnected.
// On a connect the PCL mode is always set therefore while a channel is disconnected these bits can safely be ignored. 
//    CHECK_EQUAL(0, RegRead(pins, PCL_CONNECT));
    CHECK_EQUAL(0, RegRead(pins, PCL_CONNECT) & 0xFFFC); 
    
}

TEST(PowerOverload)
{
    printf("Start! TEST(PowerOverload)\n");

    PinML const pinsG8("pin13");
    PinML const pinsG16("pin14");

    /* 
     * Force Power overload on SetGate
     */
    VI.ForceV(pinsG16, 0, 2.5);
    VI.SetClampsI(pinsG16, 1.6);
    VI.SetClampsI(pinsG16, 16, -1.6);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pinsG16, VI_MODE_REMOTE);

    // Generates and power overload exception
    VI.Gate(pinsG16, VI_GATE_ON);

    checkChannelStatusAfterOverload(testResults_, m_details, pinsG16, 16);

    /* 
     * Force Power overload on ForceV
     */
    VI.ForceV(pinsG16, 0, 20);
    VI.SetClampsI(pinsG16, 16, -1.6);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pinsG16, VI_MODE_REMOTE);
    VI.Gate(pinsG16, VI_GATE_ON);
    
    // Generates and power overload exception
    VI.ForceV(pinsG16, 0, 2.5);

    checkChannelStatusAfterOverload(testResults_, m_details, pinsG16, 16);

    /* 
     * Force Power overload on SetConfig
     */
    VI.ForceV(pinsG16, 0, 2.5);
    VI.SetClampsI(pinsG16, 8.3, -0.83);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pinsG16, VI_MODE_REMOTE);
    VI.Gate(pinsG16, VI_GATE_ON);
    VI.SetConfigIndependent(pinsG8);
    
    // Generates and power overload exception
    VI.SetConfig(pinsG8, 2.5, 8.0);
    
    checkChannelStatusAfterOverload(testResults_, m_details, pinsG8, 8);
    
    /* 
     * Force Power overload on Connect
     */
    VI.SetClampsI(pinsG16, 7.0, -0.7);
    VI.SetConfigIndependent(pinsG8);
    VI.SetConfig(pinsG8, 2.5, 8);
    VI.SetClampsI(pinsG8, 8.0, -0.8);

    // Generates and power overload exception
    VI.Connect(pinsG8, VI_TO_DUT, VI_MODE_REMOTE);

    checkChannelStatusAfterOverload(testResults_, m_details, pinsG8, 8);
    
    /* 
     * Force Power overload on ClampI
     */
    // Generates and power overload exception
    VI.SetClampsI(pinsG16, 16.0, -1.6);

    checkChannelStatusAfterOverload(testResults_, m_details, pinsG16, 16);

    
    /* 
     * Force Power overload on ForceI
     */
    VI.ForceV(pinsG16, 0, 2.5);
    VI.SetClampsI(pinsG16, 8.3, -0.83);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsG16, VI_GATE_ON);
    VI.SetConfigIndependent(pinsG8);
    VI.SetConfig(pinsG8, 2.5, -2.0);
    VI.ForceI(pinsG8, -0.02, -0.4);
    VI.Connect(pinsG8, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsG8, VI_GATE_ON);

    // Generates and power overload exception
    VI.ForceI(pinsG8, -0.15, -0.4);
    
    checkChannelStatusAfterOverload(testResults_, m_details, pinsG8, 2);

    /* 
     * Force Power overload during sequencer (recovered by sequencer)
     */
    VI.Disconnect(pinsG16);
    VI.ForceV(pinsG16, 0, 2.5);
    VI.SetClampsI(pinsG16, 16, -1.6);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pinsG16, VI_MODE_REMOTE);

    SEQ.DeleteAll();
    SEQ.BeginRecording("MySeq_vi");
    {
        VI.Gate(pinsG16, VI_GATE_ON);
        VI.Disconnect(pinsG16);
    }
    SEQ.EndRecording();
    
    // Generates and power overload exception
    SEQ.Start("MySeq_vi");
    if (SEQ.Wait())
    {
        SEQ.Stop();
    }
    
    CHECK_MASK(0, RegRead(pinsG16, FPGA_STATUS), FPGA_STATUS_PWR_OVLD);

//TODO: Status of channels is different from other recovered channels so skip next test
//    checkChannelStatusAfterOverload(testResults_, m_details, pinsG16, 16);

    /* 
     * Force Power overload during sequencer (not recovered by sequencer)
     */
    VI.Gate(pinsG16, VI_GATE_OFF_LOZ);
    VI.Connect(pinsG16, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pinsG16, VI_MODE_REMOTE);
    SEQ.DeleteAll();
    SEQ.BeginRecording("MySeq_vi");
    {
        VI.Gate(pinsG16, VI_GATE_ON);
        SEQ.Wait(10e-6);
    }
    SEQ.EndRecording();
    TIME.Wait(1e-2);
    
    // Generates and power overload exception
    SEQ.Start("MySeq_vi");
    if (SEQ.Wait())
    {
        SEQ.Stop();
    }

//TODO: Status of channels is different from other recovered channels so skip next test
//    checkChannelStatusAfterOverload(testResults_, m_details, pinsG16, 16);

    //Status flags should be away and channels should be disconnected
    CHECK_MASK(0, RegRead(pinsG16, FPGA_STATUS), FPGA_STATUS_PWR_OVLD | FPGA_STATUS_PWR_OVLD_LATCHED);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pinsG16));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinsG16));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinsG16));
            
    VI.Disconnect(pinsG16);
    VI.Disconnect(pinsG8);
    VI.Gate(pinsG16, VI_GATE_OFF_LOZ);
    VI.Gate(pinsG8, VI_GATE_OFF_LOZ);
    VI.SetConfigIndependent(pinsG8);
    VI.SetConfig(pinsG8, 20, 0.200);
    
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsG8));
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsG16));
}
#endif //TEST_POWER_OVERLOAD

IntM1D checkPinState(PinML pins, StringS sCom)
{
    int const numOfPins(pins.GetNumPins());
    IntM1D irangeHwM1D(numOfPins);

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    
    if (isDebug()) {
        std::cout<<std::setfill(' ');
        std::cout.setf(std::ios::fixed, std::ios::floatfield);
        std::cout.precision(3);
    }
    Sites savedSites = ActiveSites;
    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
        RunTime.SetActiveSites (*siter);
        utl_IPinMLIter ipinIter(ipins.Begin());
        int pinIdx(0);
        for(PinMLIter pinIter(pins.Begin()); !pinIter.End() && !ipinIter.End(); ++pinIter, ++ipinIter, ++pinIdx) {
            Core::Resource rsrc(ipinIter->GetTesterBusResourceItem());
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            unsigned int const irangeHw(reg.read(AD5560_DPS_REG1) & AD5560_DPS_REG1_I);

            if (isDebug()) {
                std::cout<<"State at "<<sCom<<" , ";
                std::cout<<"Site"<<std::setw(1)<<(*siter);
                std::cout<<", "<<*pinIter;
                std::cout.precision(0);
                std::cout<<std::setfill(' ')<<", "<<std::setw(3)<<VI.GetForceV(*pinIter)<<"[V], "
                    <<VI.GetForceVRange(*pinIter)<<"[V]";
                std::cout.precision(2);               
                std::cout<<", "<<std::setw(4)<<VI.GetForceIRange(*pinIter)*1000<<"[mA]";
                std::cout<<", "<<VI.GetMeasureIRange(*pinIter)*1000<<"[mA]";
                std::cout <<", 0x"<<std::hex<<irangeHw<<std::dec;
                std::cout<<",    ";
            }
            irangeHwM1D[*siter][pinIdx] = irangeHw;
        }
        if (isDebug())
            std::cout<<std::endl;
    }
    RunTime.SetActiveSites(savedSites);
    if (isDebug())
        std::cout<<std::endl;

    return irangeHwM1D;
}

// This test is added to verify the fix for SPR168482
#ifdef TEST_FORCEV_WITH_RANGE_CHANGE_ON_SITE2_PIN1
TEST(ForcevWithRangeChangeOnSite2Pin1) 
{
    printf("Start! TEST(ForcevWithRangeChangeOnSite2Pin1)\n");
    PinM pin1("pin1");
    PinM pin2("pin2");
    PinML pins(pin1+pin2);
    int const numOfPins(pins.GetNumPins());
    IntM1D expectM1D(numOfPins);

    Sites savedSites=ActiveSites;
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);   
    
    VI.Gate(pins,VI_GATE_OFF_LOZ);
    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);   
    VI.SetMeasureIRange(pins, 100e-3);
    VI.Gate(pins,VI_GATE_ON);    
    
    VI.Force(pins,VI_FORCE_V,0.0,6.0,100e-3,-50e-3);      

    // State at Step1 , Site1, pin1,   0[V], 6[V], 200.00[e-3], 500.00[e-3]    
    // State at Step1 , Site2, pin1,   0[V], 6[V], 200.00[e-3], 500.00[e-3]  
    IntM1D irangeHwM1D(checkPinState(pins, "Step1"));
    expectM1D = AD5560_DPS_REG1_I_500MA;
    CHECK_EQUAL(expectM1D, irangeHwM1D);

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
        if(*siter==(startSite + 1)) {    
            RunTime.SetActiveSites(*siter);
            VI.SetMeasureIRange(pin1,30e-6);
            RunTime.SetActiveSites(savedSites);
        }
    }
    
    // State at Step2 , Site1, Pin1_PV,   0[V], 6[V], 200.00[e-3], 500.00[e-3]   
    // State at Step2 , Site2, Pin1_PV,   0[V], 20[V], 200.00[e-3], 0.25[e-3]   <== Site2 Vrange=20, Irange=0.25e-3 
    irangeHwM1D = checkPinState(pins, "Step2");
    expectM1D = AD5560_DPS_REG1_I_500MA;
    expectM1D[(SITE)(startSite + 1)][0] = AD5560_DPS_REG1_I_250UA;
    CHECK_EQUAL(expectM1D, irangeHwM1D);
 
    VI.Force(pins,VI_FORCE_V,0.0,6.0,100e-3,-50e-3);
    // State at Step3 , Site1, Pin1_PV,   0[V], 6[V], 200.00[mA], 500.00[mA]    
    // State at Step3 , Site2, Pin1_PV,   0[V], 6[V], 200.00[mA], 500.00[mA]  <== Looks good but HW state is different.
    // e.g. Terminate output with 1kohm (>10mA current) and check the output voltage.      
    // Breakpoint1 at here to check HW state
    irangeHwM1D = checkPinState(pins, "Step3");
    expectM1D = AD5560_DPS_REG1_I_500MA;
    CHECK_EQUAL(expectM1D, irangeHwM1D);
      
    VI.Force(pins,VI_FORCE_V,0.0,20.0,100e-3,-50e-3);            
    VI.Force(pins,VI_FORCE_V,0.0,6.0,100e-3,-50e-3);
    // State at Step4 , Site1, Pin1_PV,   0[V], 6[V], 200.00[mA], 500.00[mA]   
    // State at Step4 , Site2, Pin1_PV,   0[V], 6[V], 200.00[mA], 500.00[mA]   
    // e.g. Terminate output with 1kohm (>10mA current) and check the output voltage.   
    // Breakpoint2 at here to check HW state
    irangeHwM1D = checkPinState(pins, "Step4");
    expectM1D = AD5560_DPS_REG1_I_500MA;
    CHECK_EQUAL(expectM1D, irangeHwM1D);

    VI.Gate(pins,VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);      
}
#endif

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
      PinML               Pins;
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
      VI_OPT(std::string testName, PinML pins, 
             VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMaxValue, double clampMinValue, 
             VI_MEASURE_TYPE measureType,double measureRange, unsigned samples, double settlingDelay, 
             double expectedValue, double tolerance, VI_CONNECT_SEQUENCE sequence) 
          :
          TestName(testName), TestType(VI_OPT_TEST_NONE), Pins(pins),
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
          VI.SetSamplesAverageCount(pins, 1);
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
                    << " Pins " << Pins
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
      VI.Initialize(vo.Pins);
      VI.InitializeMeasure(vo.Pins);
      VI.Disconnect(vo.Pins);
      VI.ForceV(vo.Pins, vo.ForceValue*1.01); // A slightly different value to force the SERIALIZER to iterate
  }

  //--------------------------------------------------------------------------
  // Run the VI_OPT tests
  void Execute(VI_OPT &vo)
  {
      IMPORT_UT_CONTEXT();

      vo.Display();

      FloatM SimulatedValueM(UTL_VOID);

      // Use these for DCTEST NONSCALAR APIs
      FloatM1D            SimulatedValueM1D  (vo.Pins.GetNumPins(), SimulatedValueM);
      VIForceTypeS        ForceType          (vo.ForceType);
      FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
      FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
      VIMeasureTypeS      MeasureType        (vo.MeasureType);
      FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
      FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
      FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
      MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
      OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
      VIConnectSequenceS  Sequence           (VI_NO_BREAK);
      FloatS              SettlingDelay      (vo.SettlingDelay);
      FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 8.804e-05); // min delay
      UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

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
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
          VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

          // Timed Wait
          TIME.Wait(vo.SettlingDelay);

          // Timed Measure setup
          VI.SetMeasureSamples(vo.Pins, vo.Samples );
          if(vo.MeasureType == VI_MEASURE_V)
              VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
          else
              ; // Measure current range can not be changed while in ForceI mode, change the ForceI range instead.

          // Timed Measure
          if(vo.MeasureType == VI_MEASURE_V)
              VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
          else
              VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

          // Timed Disconnect
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.Pins);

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

          // Timed Wait
          // Performed by DCTEST.Measure

          // Timed Measure setup
          // Performed by DCTEST.Measure

          // Timed Measure
          // Performed by DCTEST.Measure

          // Timed CFM
          DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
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
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
          // Performed by DCTEST.Measure

          // Timed Wait
          // Performed by DCTEST.Measure

          // Timed Measure setup
          DCTEST.Setup   (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

          // Timed Measure
          DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

          // Timed Disconnect
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.Pins);

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
      }

      g_vo_checker.AddAndClear(vo);

      // Initialize
      VI.Initialize(vo.Pins);
  }

}; // namespace

#if TEST_VI_OPT_FVMV
TEST(VI_OPT_FVMV)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin2+pin3+pin4+pin5+pin6"); // all use my_pt 

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              2.5,                        // ForceValue
              2.5,                        // ForceRange
              1.0,                        // ClampMaxValue
              -0.001,                     // ClampMinValue
              VI_MEASURE_V,               // MeasureType
              2.5,                        // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              2.5,                        // ExpectedValue
              0.25,                       // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FVMV

#if TEST_VI_OPT_FVMI_NONGANGED
TEST(VI_OPT_FVMI_NONGANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin6");

    double resistance(16.0);
    double vForce(2.5);
    double expectedValue(vForce/resistance);
    double tolerance(expectedValue * 0.1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // ForceValue
              vForce,                     // ForceRange
              1.0,                        // ClampMaxValue
              -0.1,                       // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              1.0,                        // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FVMI_NONGANGED

#if TEST_VI_OPT_FVMI_GANGED
TEST(VI_OPT_FVMI_GANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin9");

    double resistance(8.0);
    double vForce(2.5);
    double expectedValue(vForce/resistance);
    double tolerance(expectedValue * 0.1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // ForceValue
              6.0,                        // ForceRange
              1.0,                        // ClampMaxValue
              -0.1,                       // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              1.0,                        // MeasureRange
              10,                         // Samples
              8.804e-05,                  // SettlingDelay smallest allowed
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}
#endif // TEST_VI_OPT_FVMI_GANGED

#if TEST_VI_OPT_CHECK_AVERAGE
TEST(VI_OPT_CHECK_AVERAGE)
{
    printf("Start! TEST(VI_OPT_CHECK_AVERAGE)\n");
    g_vo_checker.CheckAverage();
}
#endif

#ifdef TEST_CFM_VFVM_CPU_TRIGGER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(CFM_VFVMCpuTrigger)
{
    printf("Start! TEST(CFM_VFVMCpuTrigger)\n");
    // run both on simulator and tester
    FloatM SimulatedValueM(UTL_VOID);

    enum { vforceSize = 7, gangSize = 5, accModeSize = 2 };
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 12.0, 3.1, 1.0, 12.0 };
    double vfRanges[vforceSize] =       { 2.5, 2.5, 6.0, 20.0, 6.0, 2.5, 20.0 };
    double vmRanges[vforceSize] =       { 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 };
    double vmRangesChange[vforceSize] = { 10.0, 20.0, 20.0, 10.0, 10.0, 6.0, 10.0 };
    double vmRangesChange_NEG[vforceSize] = { -2.5, -2.5, -2.5, 11.0, -2.5, -2.5, 11.0 };
    double iClampsMax[vforceSize] =     { 1.000, 1.000, 0.500, 0.025, 0.500, 1.000, 0.025};
    double iClampsMin[vforceSize] =     { -0.100, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025 };

    VI_MEASURE_MODE measMode = VI_MEASURE_AVERAGE;
    int measSamples[vforceSize] =       { 1, 1, 4, 4, 4, 1, 4 };
    int measSamplesChange[vforceSize] = { 1, 1, 6, 6, 6, 1, 6 };
    const int averageCount = 4;

    // the CFM driver only runs in VI_ACCURACY_LOW mode, thus the ranges are for LOW mode
    int accModeLowIdx = 0;
    double vmRangesExp[accModeSize][vforceSize] =  
        {{ 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 },
         {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 }};
    double vmRangesChangeExp[accModeSize][vforceSize] =  
        {{ 10.0, 20.0, 20.0, 10.0, 10.0, 10.0, 10.0 },
         { 20.0, 20.0, 20.0, 20.0, 20.0, 6.0, 20.0 }};

    MEASURE_METHOD measMethod = MEASURE_PARALLEL;
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {2000.0, 8.0, 4.0, 2.0, 1.0};

    VI_ACCURACY_MODE accModes[accModeSize] = { VI_ACCURACY_LOW, VI_ACCURACY_HIGH };
    double delay[accModeSize] = { 130e-6, 25e-3 };

    const unsigned int exp_PVM_SETTLING_DELAY[vforceSize] = { PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE, 
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE };

    const unsigned int exp_DPS_SETTLING_DELAY[vforceSize] = { DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT, 
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT };

    VI.SetTimeout(0.200); // 200 msec
    CHECK_EQUAL(0.200, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        VI.Initialize(pins);

        // Measure Trigger setup
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
        
        VI.ClearMeasurements(pins);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM MResults;
        UnsignedM1D UnsignedResults;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethod, VI.GetMeasureMethod());
        
        for (int accModeIdx = 0; accModeIdx < accModeSize; ++accModeIdx)
        {
            VI_ACCURACY_MODE const accMode = accModes[accModeIdx];
            VI.SetAccuracy(pins, accMode);
            CHECK_EQUAL(accModes[accModeIdx], VI.GetAccuracy(pins));
            
            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx)
            {
                double vForce = vForces[forceIdx];
                double iClampMax = iClampsMax[forceIdx] * gangMultiplier;
                double iClampMin = iClampsMin[forceIdx] * gangMultiplier;
                if ((gangMultiplier==16) && (iClampMax > (0.321 * gangMultiplier)))
                {
                    iClampMax = 0.321 *gangMultiplier;
                }
                //Calculate max value to force
                if ((vForces[forceIdx]/resistorVals[gangIdx]) > (iClampMax))
                {
                    //expected current is higher than allowed
                    vForce = resistorVals[gangIdx] * iClampMax;
                }

                double const expectedVal(isSim() ? 0.0 : vForce);
                double const resolutionVal(expectedVal * 0.1); // 10% of expected value
                double const expectedGangVal(expectedVal * 4); // 4 pins per site
                double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
                if (forceIdx == 0)
                {
                    VI.InitializeMeasure(pins);
                }
                else
                {
                    VI.ClearMeasurements(pins);
                }
                
                VI.SetSamplesAverageCount(pins, averageCount);

                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(MEASURE_BUFFER_CLEAR, UnsignedResults);
                
                // start measure
                FloatM1D MeasM1DResults;
                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                    VI_MEASURE_V, vmRanges[forceIdx], measSamples[forceIdx], delay[accModeIdx], VI_NO_CONNECT, MeasM1DResults, SimulatedValueM);

                CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
                CHECK_EQUAL(false, VI.Wait(pins));
                CHECK_EQUAL(measSamples[forceIdx], RegRead(pins, MEAS_BUF_POINTER));
                
                //Check HW registers, the CFM driver only uses VI_ACCURACY_LOW mode
                
                if(10.0 < vmRanges[forceIdx])
                {
                    CHECK_MASK(
                               AD5560::AD5560_SYS_CTRL_GAIN_2,
                               RegRead(pins, AD5560_SYS_CTRL),
                               AD5560::AD5560_SYS_CTRL_GAIN_2);
                }
                else
                {
                    CHECK_MASK(
                               AD5560::AD5560_SYS_CTRL_GAIN_0,
                               RegRead(pins, AD5560_SYS_CTRL),
                               AD5560::AD5560_SYS_CTRL_GAIN_0);
                }
                CHECK_MASK(
                           AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE,
                           RegRead(pins, AD5560_DPS_REG1),
                           AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE);
                CHECK_EQUAL(
                            exp_DPS_SETTLING_DELAY[forceIdx],
                            RegRead(pins, DPS_SETTLING_DELAY));
                
                // read measure
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
                
                // start auto measure
                VI.ClearMeasurements(pins);

                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                    VI_MEASURE_V, vmRanges[forceIdx], measSamples[forceIdx], delay[accModeIdx], VI_NO_CONNECT, MeasM1DResults, SimulatedValueM);

                CHECK_EQUAL(false, VI.Wait(pins));
                CHECK_EQUAL(measSamples[forceIdx], RegRead(pins, MEAS_BUF_POINTER));
                
                // read measure
                VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolutionVal);
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                
                // start auto measure
                VI.ClearMeasurements(pins);
                if(0 == gangIdx)
                {
                    VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(0, UnsignedResults);
                    
                    DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                    VI_MEASURE_V, vmRanges[forceIdx], measSamples[forceIdx], delay[accModeIdx], VI_NO_CONNECT, MeasM1DResults, SimulatedValueM);

                    CHECK_EQUAL(false, VI.Wait(pins));
                    VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                    //                        CHECK_EQUAL(1, UnsignedResults);
                    CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                    
                    VI.ReadMeasureGanged(pins, MResults, expectedVal);
                    CHECK_CLOSE(expectedGangVal, MResults , resolutionGangVal);
                }
                
                // change measure range
                VI.SetMeasureVRange(pins, vmRangesChange[forceIdx]);
                CHECK_EQUAL(vmRangesChangeExp[accModeIdx][forceIdx], VI.GetMeasureVRange(pins));
                
                VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
                CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));
                
                // change measure range (negative voltage range)
                VI.SetMeasureVRange(pins, vmRangesChange_NEG[forceIdx]);
                CHECK_EQUAL(vmRangesExp[accModeIdx][forceIdx], VI.GetMeasureVRange(pins));
                
                VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
                CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));
                
                // start and read measure
                VI.ClearMeasurements(pins);
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.MeasureVAverage(pins, Results, utlVoidM1D);
                CHECK_EQUAL(measSamplesChange[forceIdx], RegRead(pins, MEAS_BUF_POINTER));
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
        }
        VI.SetAccuracy(pins, VI_ACCURACY_LOW); //Restore to default setting
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);

        // FIXME CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC); // Expected 0 but was 8
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        // FIXME CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED)); // Expected 0 but was 168 or 132 or 284

        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CFM_VFVM_CPU_TRIGGER

#ifdef TEST_CFM_VFIM_CPU_TRIGGER
// Test the Measure Routines: force voltage and measure current with CPU trigger
TEST(CFM_VFIMCpuTrigger)
{
    // run both on simulator and tester
    printf("Start! TEST(CFM_VFIMCpuTrigger)\n");
    FloatM SimulatedValueM(UTL_VOID);

    enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, gangSize = 5 };
    double vForces[vforceSize]  =           { 2.5,   6.0   };
    double vfRanges[vforceSize] =           { 2.5,   6.0   }; // use the same range for non-gang and gang
    double imRanges[vforceSize] =           { 1.000, 0.500 };
    double imRangesChange[vforceSize] =     { 0.500, 0.500 };
    double iClampsMax[vforceSize] =         { 1.000, 0.500 };
    double iClampsMin[vforceSize] =         { -0.100, -0.100 };

    double vGangForces[vforceSize]  =       { 2.0,   2.4   };
    double imGangRanges[vforceSize] =       { 1.000, 0.500 };
    double imGangRangesChange[vforceSize] = { 0.500, 1.000 };

    VI_MEASURE_MODE measMode = VI_MEASURE_AVERAGE;
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethod = MEASURE_PARALLEL;
    const char* pinGroups[gangSize] = {"pin6", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupGangBy16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0 ,1};
    const int averageCount = 4;
    const double delay = 500e-6;

    VI.SetTimeout(0.005); // 2 msec
    CHECK_EQUAL(0.005, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);

        VI.SetSamplesAverageCount(pins, averageCount);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM1D Results;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.InitializeMeasure(pins);
        
        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethod, VI.GetMeasureMethod());

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) 
        {
            // Clamp/Force setup
            double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
            double const iClampMax(vForce/resistorVal);
            double const iClampMin((iClampsMin[forceIdx]) * gangMultiplier);
            double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
            double const resolution(expectedVal * 0.1); // 10% of expected value
            TIME.Wait(0.1); //Wait for 0.1 sec
            
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
            {
                VI.ClearMeasurements(pins);
                double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
                double const imRangeChange((gangIdx == 0 ? imRangesChange[forceIdx] : imGangRangesChange[forceIdx]) * gangMultiplier);
                // start measure

                FloatM1D MeasM1DResults;
                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                VI_MEASURE_I, imRange, measSamples[sampleIdx], delay, VI_NO_CONNECT, MeasM1DResults, SimulatedValueM);

                CHECK_EQUAL(false, VI.Wait(pins));
                
                // read measure
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolution);
                
                // start auto measure
                VI.ClearMeasurements(pins);
                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                VI_MEASURE_I, imRange, measSamples[sampleIdx], delay, VI_NO_CONNECT, MeasM1DResults, SimulatedValueM);

                CHECK_EQUAL(false, VI.Wait(pins));
                
                // read measure
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolution);
                
                VI.ClearMeasurements(pins);
                // change measure range
                VI.SetMeasureIRange(pins, imRangeChange);
                CHECK_EQUAL(imRangeChange, VI.GetMeasureIRange(pins));
                
                // change measure samples
                VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
                CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));
                
                // start and read measure
                VI.MeasureIAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolution);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_CFM_VFIM_CPU_TRIGGER

#ifdef TEST_ABUS
struct ABUS_CONNECT_VECTORS {
    PinM                pins1;
    SYS_CONNECT_MODE    sysConnectMode1;
    PinM                pins2;
    SYS_CONNECT_MODE    sysConnectMode2;
    VI_CONNECT_MODE     expConnectMode;
};

TEST(ABUSConnection)
{
    printf("Start! TEST(ABUSConnection)\n");

    PinM pmvipin("pin3");
    PinM dvmpin("dvmpin");    

    ABUS_CONNECT_VECTORS vectors[] =
    {
        //pins1   sysConnectMode1    pins2   sysConnectMode2         expConnectMode
        {pmvipin, SYS_VI_MODE_LOCAL, dvmpin, SYS_DMM_MODE_MEASURE_V, VI_MODE_LOCAL},
        {pmvipin, SYS_VI_MODE_REMOTE, dvmpin, SYS_DMM_MODE_MEASURE_V, VI_MODE_REMOTE},
        {dvmpin, SYS_DMM_MODE_MEASURE_V, pmvipin, SYS_VI_MODE_LOCAL, VI_MODE_LOCAL},
        {dvmpin, SYS_DMM_MODE_MEASURE_V, pmvipin, SYS_VI_MODE_REMOTE, VI_MODE_REMOTE},
    };

    // Setup source:
    float vforce = 1.0;

    // Setup measure
    DMM.Initialize(dvmpin);
    DMM.SetMeasureMode(dvmpin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dvmpin, 10);

    Sites saved_sites = ActiveSites;

    for (int i = 0; i < (sizeof(vectors)/sizeof(vectors[0])); i++)
    {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
        {
            RunTime.SetActiveSites (*siter);

            // Connect cal bus - pin to DVM --------------------------------------    
            SYS.Connect ( vectors[i].pins1, SYS_PATH_INSTRUMENT, vectors[i].sysConnectMode1, vectors[i].pins2, SYS_PATH_INSTRUMENT, vectors[i].sysConnectMode2 );
            VI.ForceV(pmvipin, vforce);
            CHECK_CLOSE(vforce, VI.GetForceV(pmvipin), 1e-10);            
            VI.Gate(pmvipin, VI_GATE_ON);
            TIME.Wait(0.001);

            VIConnectPathM connect_path = VI.GetConnectPath (pmvipin);
            CHECK_EQUAL(VI_TO_ABUS, connect_path);
            VIConnectModeM connect_mode = VI.GetConnectMode (pmvipin);
            CHECK_EQUAL(vectors[i].expConnectMode, connect_mode);

            // Do a DVM measure:
            FloatM res;
            DMM.Measure(dvmpin, 6.0, 0.0001, res, vforce);
            CHECK_CLOSE(vforce, res, vforce * 0.15);
            IO.Print(IO.Stdout, " V Exp: %8.4f V,   Meas: %8.4f V\n", FloatS(vforce), res);

            VI.Gate(pmvipin, VI_GATE_OFF_LOZ);
            TIME.Wait(0.001);
            SYS.Disconnect(vectors[i].pins1, vectors[i].pins2);
            connect_path = VI.GetConnectPath(pmvipin);
            CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
        }
    }

    RunTime.SetActiveSites (saved_sites);
}
#endif

#ifdef TEST_SPR190060
TEST(SPR190060)
{
    printf("Start! TEST(SPR190060)\n");
    TMResultM   acc = TM_PASS;
    PinM const pin1("pin1");

    FloatM      mi_1, mi_2;
    FloatM      mv_1, mv_2;
    FloatM1D    mv_ary;
    FloatM expV(10e-3);
    FloatM tolV(expV * 0.2);  // 20%
    FloatM expI(0);
    FloatM tolI(10e-6);

    VI.Force    ( pin1 , VI_FORCE_V , 0.0 , 20.0 , 25e-3 , 20e-3 , -20e-3 , UTL_VOID );
    VI.Connect  ( pin1 , VI_TO_DUT , VI_MODE_LOCAL );
    VI.Gate     ( pin1 , VI_GATE_ON );
    VI.Force    ( pin1 , VI_FORCE_V , 10e-3 , 20.0 , 25e-3 , 20e-3 , -20e-3 , UTL_VOID );
    VI.SetAccuracy              ( pin1 , VI_ACCURACY_LOW );
    VI.SetMeasureVRange         ( pin1 , 10.0 );
    VI.SetMeasureIRange         ( pin1 , 20e-3 );
    VI.SetMeasureDelay          ( pin1 , 100e-6 );
    VI.SetMeasureSamples        ( pin1 , 1 );
    VI.SetSamplesAverageCount   ( pin1 , 1 );
    VI.MeasureIAverage          ( pin1 , mi_1 , 0.0 );
    VI.MeasureVAverage          ( pin1 , mv_1 , 0.0 );
    VI.MeasureVAverage          ( pin1 , mv_2 , 0.0 );
#if 0    
    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
        std::cout << "mi_1 = " << mi_1[*site]  << " mv_1 = " << mv_1[*site] << " mv_2 = " << mv_2[*site] << std::endl;
#endif        
    CHECK_CLOSE(mi_1, expI, tolI);
    CHECK_CLOSE(mv_1, expV, tolV);
    CHECK_CLOSE(mv_2, expV, tolV);
    VI.SetAccuracy              ( pin1 , VI_ACCURACY_HIGH );
    VI.MeasureIAverage          ( pin1 , mi_1 , 0.0 );
    VI.MeasureVAverage          ( pin1 , mv_1 , 0.0 );
    VI.MeasureVAverage          ( pin1 , mv_2 , 0.0 );
#if 0    
    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
        std::cout << "mi_1 = " << mi_1[*site]  << " mv_1 = " << mv_1[*site] << " mv_2 = " << mv_2[*site] << std::endl;
#endif        
    CHECK_CLOSE(mi_1, expI, tolI);
    CHECK_CLOSE(mv_1, expV, tolV);
    CHECK_CLOSE(mv_2, expV, tolV);
    
    VI.Force    ( pin1 , VI_FORCE_V , 0.0 , 10.0 , 20e-3 , 20e-3 , -20e-3 , VI_FORCE_REMOVE );
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);
}
#endif

#ifdef TEST_CONTINUOUS_MEASURE
TEST(ContinuousStartMeasure)
{
    printf("Start! TEST(ContinuousStartMeasure)\n");

    PinM const pin1("pin1");
    int const measure_sample_cnt = 5;

    VI.InitializeMeasure(pin1);
    VI.ClearMeasurements(pin1);
    //read 5 samples each time
    VI.SetMeasureSamples(pin1, measure_sample_cnt);

    float const vForce[] = {2.0, 3.0, 4.0};
    int const force_level_cnt = sizeof(vForce)/sizeof(vForce[0]);
    VI.Connect(pin1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pin1, VI_MODE_REMOTE);
    VI.Gate(pin1, VI_GATE_ON);

    //force 2V -> start measure -> force 3V -> start measure -> force 4V -> start measure
    for (int i = 0; i < force_level_cnt; i++)
    {
        VI.ForceV(pin1, vForce[i]);     
        VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        VI.Wait(pin1);
    }

    //check total read measure count
    FloatM1D utlVoidM1D(1);
    utlVoidM1D = UTL_VOID;    
    UnsignedM1D UnsignedResults;
    VI.ReadMeasureCount(pin1, UnsignedResults, utlVoidM1D);
    CHECK_EQUAL(measure_sample_cnt*force_level_cnt, UnsignedResults);

    //read all samples and compare
    int total_sample_cnt = measure_sample_cnt * force_level_cnt;
    FloatM1D Results(total_sample_cnt);
    FloatM1D expectedVal(total_sample_cnt);    

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
        for (int iloop = 0; iloop < measure_sample_cnt; iloop++) {
            for (int f = 0; f < force_level_cnt; f++) {
                expectedVal[*si1][iloop+f*measure_sample_cnt] = vForce[f];
            }
        }
    }

    VI.ReadMeasureSamples(pin1, Results, expectedVal);
    CHECK_ARRAY_CLOSE(expectedVal, Results, total_sample_cnt, 0.1);

    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);
}
#endif

#ifdef TEST_LAST
TEST(Last)
{
    printf("Start! TEST(Last)\n");
    // test using pinlist
    for (int i=0; i< (sizeof(defVectors)/sizeof(defVectors[0])); i++)
    {
        PinML const pins(defVectors[i].pinGroup);
        unsigned int const gangMultiplier(defVectors[i].gangMultiplier);

        CHECK(pins.Valid());
        
        //Set parameter which are not set by initialize
        VI.ForceI(pins, defVectors[i].ForceIRange, defVectors[i].ForceIRange);
        VI.ForceV(pins, defVectors[i].ForceVRange, defVectors[i].ForceVRange);
        VI.SetSamplesAverageCount(pins, 1);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.Wait(pins);
        VI.Initialize(pins);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));

        CHECK_MASK( 0, RegRead(pins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(pins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(pins, ADC_EVENTS_SKIPPED));
        RegWrite(pins, EVENTS_SKIPPED, 0);
        RegWrite(pins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif // TEST_LAST
