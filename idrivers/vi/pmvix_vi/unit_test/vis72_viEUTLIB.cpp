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
// vis72_viEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the vi functionality vis72 driver.
// The test should run on a simulated vis72 board.
//
// This is a 2 site program.
//
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "support_lib/include/vis72/vis72.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "dev/UTLConnectionManager.h"
#include "dev/UTLDriverSupport.h"
#include "unit_test/LtxUtso.h"
#include <cmath>       /* fabs */
#include <set>
#include <numeric>

#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"
#include "unit_test/UnitTestDebug.h"

using namespace VIS72::VI;
using namespace VIS72::VI::PCL;
using namespace VIS72::VI::AD5560;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

#define TEST_LOADBOARDCHECK 1
#define TEST_EXTENDED_VALIDATION 1
#define TEST_DEFAULTS 1
#define TEST_NOOP 1
#define TEST_CONSTRAINTS 1
#define TEST_NEGATIVE 1
#define TEST_ABUS_CONNECT 1
#define TEST_CONNECT_GATE 1
#define TEST_CONNECT 1
#define TEST_ANALOG_PINBASE 1
#define TEST_CONNECT_THROUGH 1
#define TEST_FORCE 1
#define TEST_FORCE_WITH_IRANGE_ICLAMP 1
#define TEST_ICLAMP 1
#define TEST_TIMEOUT 1
#define TEST_VFVM_CPU_TRIGGER 1
#define TEST_VFIM_CPU_TRIGGER 1
#define TEST_IFIM_CPU_TRIGGER 1
#define TEST_IFVM_CPU_TRIGGER 1
#define TEST_IF_RANGE_CHANGE 1
#define TEST_WAVEFORM 1
#define TEST_COMPENSATION 1 
#define TEST_MISCELLANEOUS 1
#define TEST_WAVEFORM_WITH_SCOPE 1
#define TEST_VFIM_SITE_SEQUENCE 1
#define TEST_MEASURE 1
#define TEST_MEASURE_DELAY 1
#define TEST_MEASURE_IRANGE_GANG 1
#define TEST_CONFIG 1
#define TEST_GANG_CONFIG 1
#define TEST_NON_SCALAR 1
#define TEST_SLAVE_BLOCKING 1
#define TEST_VFVM_DC_TEST 1
#define TEST_PROCESS_EVENT 1
#define TEST_SEQUENCER 1
#define TEST_CFM_NEGATIVE 1
#define TEST_VI_OPT_FVMV 1
#define TEST_VI_OPT_FVMI_NONGANGED 1
#define TEST_VI_OPT_FVMI_GANGED 1
#define TEST_VI_OPT_CHECK_AVERAGE 1
#define TEST_INITIALIZE 1
#define TEST_INITIALIZE_MEASURE 1
#define TEST_CFM_VFVM_CPU_TRIGGER 1
#define TEST_CFM_VFIM_CPU_TRIGGER 1
#define TEST_CFM_MEASURE_VAC 1
#define TEST_CFM_CONNECT 1
#define TEST_SWITCH_FROM_FORCEV_TO_FORCEI 1
#define TEST_SWITCH_FROM_FORCEI_TO_FORCEV 1
#define TEST_GET_HARDWARE_INFO 1
#define TEST_GCOV_IMPORVING 1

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
    bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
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
//----------------------------------------------------------------------------
// This must be the first test
#ifdef TEST_LOADBOARDCHECK
TEST(LoadBoardCheck)
{
    printf("!!! EUT !!!\n");
    printf("Start! TEST(LoadBoardCheck)\n");

    Adapterboard active_ab = TestProg.GetActiveAdapterboard ();
    PinML all_ab_pins = active_ab.GetPinList();
    UT_DEBUG::displayPins(all_ab_pins);
}
#endif

#ifdef TEST_EXTENDED_VALIDATION
// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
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
    }

    // Extended validation for measure delay less than minimum required time.
    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);
    PinML extendedValidationPins("pinGroupAll1+pinGroupGangBy2");
    double measureDelay = 90e-6;
    VI.SetSamplesAverageCount(extendedValidationPins, 4);
    VI.SetMeasureSamples(extendedValidationPins, 1);

    // Validation for PCL
    VI.ForceI(extendedValidationPins, 30_mA, 30_mA);
    VI.SetMeasureDelay(extendedValidationPins, measureDelay);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 30_mA, 4, measureDelay);
    VI.Wait(extendedValidationPins);
    // If the measure delay is UTL_VOID, the warning should be avoided.
    VI.SetMeasureDelay(extendedValidationPins, VI_MEASURE_I, FloatM(UTL_VOID));    
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 30_mA, 4, UTL_VOID);
    VI.Wait(extendedValidationPins);

    // Validation for DPS
    VI.ForceV(extendedValidationPins, 0_V, 5_V);
    VI.SetAccuracy(extendedValidationPins, VI_ACCURACY_LOW);
    VI.SetMeasureDelay(extendedValidationPins, measureDelay);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V, 4, measureDelay);
    VI.Wait(extendedValidationPins);
    // If the measure delay is UTL_VOID, the warning should be avoided.
    VI.SetMeasureDelay(extendedValidationPins, FloatM(UTL_VOID));
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V, 4, UTL_VOID);
    VI.Wait(extendedValidationPins);

    // Validation for PVM
    VI.SetAccuracy(extendedValidationPins, VI_ACCURACY_HIGH);
    VI.SetMeasureDelay(extendedValidationPins, measureDelay);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V, 4, measureDelay);
    VI.Wait(extendedValidationPins);
    // If the measure delay is UTL_VOID, the warning should be avoided.    
    VI.SetMeasureDelay(extendedValidationPins, FloatM(UTL_VOID));
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(extendedValidationPins);
    VI.StartMeasure(extendedValidationPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V, 4, UTL_VOID);
    VI.Wait(extendedValidationPins);

    EV_CURTP->SetExtendedValidationMode(false);
    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
    VI.Initialize(extendedValidationPins);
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
            result.measureIRange = result.iForceRange;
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
                    result.measureIRange = result.iForceRange;
                    result.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE;
                    break;
                case PCL_Q4LO:
                    result.configV = MAX_V_FI1;
                    result.configI = MIN_I_FI1 * gang;
                    result.iForceRange = VIS72::VI::MIN_I_FI1 * gang;
                    result.measureIRange = result.iForceRange;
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
    const char*        pinGroup;
    unsigned int const gangMultiplier;
    double             ConfigV;        /**< expected ConfigV            */
    double             ConfigI;        /**< expected ConfigI            */
    double             ClampImax;
    double             ClampImin;
    double             ForceVRange;
    double             ForceIRange;
    double             ForceI;
    double             MeasureVRange;
    double             MeasureIRange;
    VI_FORCE_TYPE      ForceType;
    QUADRANT_TYPE      quadrant;       /**< expected quadrant          */
    OUTPUT_TYPE        output;         /**< expected output type       */
    unsigned int       ClampImaxHex;
};

DEFAULT_VECTORS defVectors[] =
{
//    pinGroup,           gangMultiplier, ConfigV,   ConfigI,      ClampImax,    ClampImin,    ForceVRange, ForceIRange, ForceI,      MeasureVRange, MeasureIRange, ForceType   Quadrant Output
    { "pinGroupAll1",      1,             MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE,     0 } ,
    { "pinGroupQ1Fv2G16", 16,             MAX_V_FV2, MAX_I_FV2*16, MAX_I_FV2*16, MIN_I_FV2*16, MAX_V_FV2,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV1,  MAX_I_FV2*16,  VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G8",   8,             MAX_V_FV2, MAX_I_FV2*8,  MAX_I_FV2*8,  MIN_I_FV2*8,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*8,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G4",   4,             MAX_V_FV2, MAX_I_FV2*4,  MAX_I_FV2*4,  MIN_I_FV2*4,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*4,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G2",   2,             MAX_V_FV2, MAX_I_FV2*2,  MAX_I_FV2*2,  MIN_I_FV2*2,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*2,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G1",   1,             MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G1_1", 1,             MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv2G1_2", 1,             MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1Fv1G16", 16,             MAX_V_FV1, MAX_I_FV1*16, MAX_I_FV1*16, MIN_I_FV*16,  MAX_V_FV1,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FV1*16,  VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ1Fv1G8",   8,             MAX_V_FV1, MAX_I_FV1*8,  MAX_I_FV1*8,  MIN_I_FV*8,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*8,   VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ1Fv1G4",   4,             MAX_V_FV1, MAX_I_FV1*4,  MAX_I_FV1*4,  MIN_I_FV*4,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*4,   VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },//10
    { "pinGroupQ1Fv1G2",   2,             MAX_V_FV1, MAX_I_FV1*2,  MAX_I_FV1*2,  MIN_I_FV*2,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*2,   VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ1Fv1G1",   1,             MAX_V_FV1, MAX_I_FV1*1,  MAX_I_FV1*1,  MIN_I_FV*1,   MAX_V_FV1,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV0,  MAX_I_FV1*1,   VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ1Fv1G1_1", 1,             MAX_V_FV1, MAX_I_FV1*1,  MAX_I_FV1*1,  MIN_I_FV*1,   MAX_V_FV1,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV0,  MAX_I_FV1*1,   VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ1Fv0G16", 16,             MAX_V_FV0, MAX_I_FV0*16, MAX_I_FV0*16, MIN_I_FV*16,  MAX_V_FV0,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FV0*16,  VI_FORCE_V, Q1,   DPS_EXTFORCE1, 0 },
    { "pinGroupQ1Fv0G8",   8,             MAX_V_FV0, MAX_I_FV0*8,  MAX_I_FV0*8,  MIN_I_FV*8,   MAX_V_FV0,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV0*8,   VI_FORCE_V, Q1,   DPS_EXTFORCE1, 0 },
    { "pinGroupQ1Fv0G4",   4,             MAX_V_FV0, MAX_I_FV0*4,  MAX_I_FV0*4,  MIN_I_FV*4,   MAX_V_FV0,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV0*4,   VI_FORCE_V, Q1,   DPS_EXTFORCE1, 0 },
    { "pinGroupQ1Fv0G2",   2,             MAX_V_FV0, MAX_I_FV0*2,  MAX_I_FV0*2,  MIN_I_FV*2,   MAX_V_FV0,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV0*2,   VI_FORCE_V, Q1,   DPS_EXTFORCE1, 0 },
    { "pinGroupQ1Fv0G1",   1,             MAX_V_FV0, MAX_I_FV0*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV0,  MAX_I_FV0*1,   VI_FORCE_V, Q1,   DPS_EXTFORCE1, 0 },
    { "pinGroupQ1FvxG16", 16,             MAX_V_FV2, MAX_I_FV2*16, MAX_I_FV2*16, MIN_I_FV2*16, MAX_V_FV2,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV1,  MAX_I_FV2*16,  VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1FvxG8",   8,             MAX_V_FV2, MAX_I_FV2*8,  MAX_I_FV2*8,  MIN_I_FV2*8,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*8,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1FvxG4",   4,             MAX_V_FV2, MAX_I_FV2*4,  MAX_I_FV2*4,  MIN_I_FV2*4,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*4,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1FvxG2",   2,             MAX_V_FV2, MAX_I_FV2*2,  MAX_I_FV2*2,  MIN_I_FV2*2,  MAX_V_FV2,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV1,  MAX_I_FV2*2,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ1FvxG1",   1,             MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   DPS_FORCE,     0 },
    { "pinGroupQ2G4",      4,             MIN_V_FI,  MAX_I_FI*4,   0.8,          MIN_I_FV*4,   MAX_V_FV0,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FI*4,    VI_FORCE_I, Q2,   PCL_Q2,        38394 },
    { "pinGroupQ2G2",      2,             MIN_V_FI,  MAX_I_FI*2,   0.4,          MIN_I_FV*2,   MAX_V_FV0,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FI*2,    VI_FORCE_I, Q2,   PCL_Q2,        38394 },//20
    { "pinGroupQ2G1",      1,             MIN_V_FI,  MAX_I_FI*1,   0.2,          MIN_I_FV*1,   MAX_V_FV0,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV0,  MAX_I_FI*1,    VI_FORCE_I, Q2,   PCL_Q2,        38394 },
    { "pinGroupQ3Fv1G16", 16,             MIN_V_FV,  MIN_I_FV*16,  MAX_I_FV1*16, MIN_I_FV*16,  MAX_V_FV1,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FV1*16,  VI_FORCE_V, Q3,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ3Fv1G8",   8,             MIN_V_FV,  MIN_I_FV*8,   MAX_I_FV1*8,  MIN_I_FV*8,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*8,   VI_FORCE_V, Q3,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ3Fv1G4",   4,             MIN_V_FV,  MIN_I_FV*4,   MAX_I_FV1*4,  MIN_I_FV*4,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*4,   VI_FORCE_V, Q3,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ3Fv1G2",   2,             MIN_V_FV,  MIN_I_FV*2,   MAX_I_FV1*2,  MIN_I_FV*2,   MAX_V_FV1,   MAX_I_FI*2,  MIN_I_FI2*2,  MAX_V_PVMMV0,  MAX_I_FV1*2,   VI_FORCE_V, Q3,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ3Fv1G1",   1,             MIN_V_FV,  MIN_I_FV*1,   MAX_I_FV1*1,  MIN_I_FV*1,   MAX_V_FV1,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV0,  MAX_I_FV1*1,   VI_FORCE_V, Q3,   DPS_EXTFORCE2, 0 },
    { "pinGroupQ13Fv2G16",16,             MAX_V_FV2, MAX_I_FV2*16, 0.025,        MIN_I_FV2*16, MAX_V_FV2,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV1,  MAX_I_FV2*16,  VI_FORCE_V, Q3,   DPS_FORCE,     34526 },
    { "pinGroupQ13Fv0G16",16,             MAX_V_FV0, MAX_I_FV0*16, 1,            MIN_I_FV*16,  MAX_V_FV0,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FV0*16,  VI_FORCE_V, Q3,   DPS_EXTFORCE1, 34526 },
    { "pinGroupQ4Fi0G4",   4,             MAX_V_FI0, MIN_I_FI0*4,  MAX_I_FV0*4,  MIN_I_FV*4,   MAX_V_FV0,   MIN_I_FI0*4, MAX_I_FI0*4,  MAX_V_PVMMV0,  MIN_I_PCLMI0*4,VI_FORCE_I, Q4,   PCL_Q4HI,      0 },
    { "pinGroupQ4Fi0G2",   2,             MAX_V_FI0, MIN_I_FI0*2,  MAX_I_FV0*2,  MIN_I_FV*2,   MAX_V_FV0,   MIN_I_FI0*2, MAX_I_FI0*2,  MAX_V_PVMMV0,  MIN_I_PCLMI0*2,VI_FORCE_I, Q4,   PCL_Q4HI,      0 },//30
    { "pinGroupQ4Fi0G1",   1,             MAX_V_FI0, MIN_I_FI0*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MIN_I_FI0*1, MAX_I_FI0*1,  MAX_V_PVMMV0,  MIN_I_PCLMI0*1,VI_FORCE_I, Q4,   PCL_Q4HI,      0 },
    { "pinGroupQ4Fi1G4",   4,             MAX_V_FI1, MIN_I_FI1*4,  MAX_I_FV0*4,  MIN_I_FV*4,   MAX_V_FV0,   MIN_I_FI1*4, MAX_I_FI1*4,  MAX_V_PVMMV1,  MIN_I_PCLMI1*4,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4Fi1G2",   2,             MAX_V_FI1, MIN_I_FI1*2,  MAX_I_FV0*2,  MIN_I_FV*2,   MAX_V_FV0,   MIN_I_FI1*2, MAX_I_FI1*2,  MAX_V_PVMMV1,  MIN_I_PCLMI1*2,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4Fi1G1",   1,             MAX_V_FI1, MIN_I_FI1*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MIN_I_FI1*1, MAX_I_FI1*1,  MAX_V_PVMMV1,  MIN_I_PCLMI1*1,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4Fi1G1_1", 1,             MAX_V_FI1, MIN_I_FI1*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MIN_I_FI1*1, MAX_I_FI1*1,  MAX_V_PVMMV1,  MIN_I_PCLMI1*1,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4FixG4",   4,             MAX_V_FI1, MIN_I_FI1*4,  MAX_I_FV0*4,  MIN_I_FV*4,   MAX_V_FV0,   MIN_I_FI1*4, MAX_I_FI1*4,  MAX_V_PVMMV1,  MIN_I_PCLMI1*4,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4FixG2",   2,             MAX_V_FI1, MIN_I_FI1*2,  MAX_I_FV0*2,  MIN_I_FV*2,   MAX_V_FV0,   MIN_I_FI1*2, MAX_I_FI1*2,  MAX_V_PVMMV1,  MIN_I_PCLMI1*2,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    { "pinGroupQ4FixG1",   1,             MAX_V_FI1, MIN_I_FI1*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MIN_I_FI1*1, MAX_I_FI1*1,  MAX_V_PVMMV1,  MIN_I_PCLMI1*1,VI_FORCE_I, Q4,   PCL_Q4LO,      0 },
    //Invalid situations so the values are still default  0  
    { "pinGroupQ1Fv2InvCurrent", 1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ1Fv1InvCurrent",16,       MAX_V_FV1, MAX_I_FV1*16, MAX_I_FV1*16, MIN_I_FV*16,  MAX_V_FV1,   MAX_I_FI*4,  MIN_I_FI2*4,  MAX_V_PVMMV0,  MAX_I_FV1*16,  VI_FORCE_V, Q1,   DPS_EXTFORCE2, 0 }, //is FV1 G16 
    { "pinGroupQ1Fv0InvCurrent", 1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ2InvCurrent",    1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ3Fv1InvCurrent", 1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },//40
    { "pinGroupQ13Fv2InvCurrent",1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ13Fv0InvCurrent",1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ4Fi0InvCurrent", 1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ4Fi1InvCurrent", 1,       MAX_V_FI1, MIN_I_FI1*1,  MAX_I_FV0*1,  MIN_I_FV*1,   MAX_V_FV0,   MIN_I_FI1*1, MAX_I_FI1*1,  MAX_V_PVMMV1,  MIN_I_PCLMI1*1,VI_FORCE_I, Q4,   PCL_Q4LO,      0 }, // if Q4Lo G1
    { "pinGroupQ1InvVoltage",    1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ2InvVoltage",    1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ3InvVoltage",    1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
    { "pinGroupQ4InvVoltage",    1,       MAX_V_FV2, MAX_I_FV2*1,  MAX_I_FV2*1,  MIN_I_FV2*1,  MAX_V_FV2,   MAX_I_FI*1,  MIN_I_FI2*1,  MAX_V_PVMMV1,  MAX_I_FV2*1,   VI_FORCE_V, Q1,   OT_UNKNOWN,    0 },
};


// Test the default status values
// Defaults are tested after testprogram load and again after start-of-testTEST(Defaults)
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
            CHECK_EQUAL(defVectors[i].ForceI, VI.GetForceI(pins));
            unsigned int gang = gangMultiplier;
            if ((defVectors[i].quadrant == Q1)||(defVectors[i].quadrant == Q3))
            {
                // in case of DPS gang convert to gang of PCL
                gang = GetPclGangMultiplier(gangMultiplier);
            }
            double forceI = defVectors[i].ForceI;
            if (forceI<0)
            {
                forceI = -forceI;
            }
            unsigned int hexVal = FORCEI2HEX(forceI/gang);
            CHECK_EQUAL(hexVal, RegRead(pins, PCL_SET_CURRENT));
            if (defVectors[i].ForceVRange != VI.GetForceVRange(pins))
            {
                std::cout << defVectors[i].pinGroup << std::endl;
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
                if (defVectors[i].ClampImaxHex == 0)
                {
                    CHECK_EQUAL(expected.regAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                }
                else
                {
                    CHECK_EQUAL(defVectors[i].ClampImaxHex, RegRead(pins, AD5560_CLH_DAC_X1));
                }
                CHECK_EQUAL(expected.regPCL_CONNECT, RegRead(pins, PCL_CONNECT));
            }
            CHECK_EQUAL(1 << GATE_EVENT_CONFIG_M_CNT_OFFSET, RegRead(pins, GATE_EVENT_CONFIG));

            // test again after sot
            dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
        }

        // no need to test using single pin to test get default values
        // test using single pin performed when testing get API's

        VI.Disconnect(pins);
    }
}
#endif // TEST_DEFAULTS


#ifdef TEST_NOOP
// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
    printf("Start! TEST(NoOp)\n");
    
    enum {gangSize = 4};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

    PinML const pin13dupe("pin13dupe");
    VI.SetConfigIndependent(pin13dupe); //This enable pin13(pinGroupGangBy8) to config again

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

        // MeasureFilter
        VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 1.0);
        CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
        CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
        
        VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
        CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
        CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
        
        // SetSwitchMode
        VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
        VI.SetSwitchMode(pins, VI_SWITCH_HOT);
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
        
        // SetClampsV
        VI.SetClampsV(pins, 10, -10);
        CHECK_CLOSE(VIS72::VI::MAX_V_FI, VI.GetClampVmax(pins), 1e-10);
        CHECK_CLOSE(VIS72::VI::MIN_V_FI, VI.GetClampVmin(pins), 1e-10);
        
        // Miscellaneous
        CHECK_EQUAL(false, VI.WaitForCharge(pins));
        CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
        CHECK_EQUAL(0.0, VI.ReadOutputResistance(pins));
        
        VI.SetRailsV(pins, MAX_VOLTAGE/2, MIN_VOLTAGE/2);
        CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
        CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
        VI.SetRailsV(pins, MAX_VOLTAGE/3, MIN_VOLTAGE/3, VI_RAILS_POSITIVE);
        CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
        CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
        VI.SetRailsV(pins, MAX_VOLTAGE/4, MIN_VOLTAGE/4, VI_RAILS_NEGATIVE);
        CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
        CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
        VI.SetRailsV(pins, MAX_VOLTAGE/5, MIN_VOLTAGE/5, VI_RAILS_BALANCED);
        CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
        CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
        
        //check VI_CONFIG_PULSED
        double configV = 2.5;
        double configI = 1 * gangMultiplier;
        if (0 == gangIdx)
        {
            configV = 20;
            configI = 0.025;
        }
        VI.SetConfigIndependent(pins);
        VI.SetConfig(pins, configV, configI, VI_CONFIG_PULSED);
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
        CHECK_EQUAL(configV, VI.GetConfigV(pins));
        CHECK_EQUAL(configI, VI.GetConfigI(pins));

        VI.SetConfigIndependent(pins);
        VI.SetConfig(pins, configV, configI, VI_CONFIG_CONTINUOUS);
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
        CHECK_EQUAL(configV, VI.GetConfigV(pins));
        CHECK_EQUAL(configI, VI.GetConfigI(pins));
    }
}
#endif //TEST_NOOP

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
        { "pinGroupQ1Fv0G16",  16, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 4, MIN_I_FI * 4},                                               //IForce
            {MAX_I_FV * 16,  0.0},                                                      //IClampMax
            {0.0, MIN_I_FV * 16},                                                       //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_IRANGE * 16, MIN_IRANGE * 16},                                         //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_DPS(1)}                                         //MeasureDelay
        },
        { "pinGroupQ2G1",     1, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 1, MIN_I_FI * 1},                                               //IForce
            {MAX_I_FV * 1,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV},                                                            //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_I_FI * 1, MIN_I_FI * 1},                                               //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_PCL(1)}                                         //MeasureDelay
        },
        { "pinGroupQ2G2",  2, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 2, MIN_I_FI * 2},                                               //IForce
            {MAX_I_FV * 2,  0.0},                                                       //IClampMax
            {0.0, MIN_I_FV*2},                                                          //IClampMin 
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_I_FI * 2, MIN_I_FI * 2},                                               //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_PCL(1)}                                         //MeasureDelay
        },
        { "pinGroupQ2G4",  4, 
            {MAX_VOLTAGE, MIN_VOLTAGE},                                                 //ConfigV 
            {MAX_I_FV * MAX_GANGED_CHANNELS_DPS, MIN_I_FI * MAX_GANGED_CHANNELS_PCL},   //ConfigI
            {MAX_VRANGE, MIN_VRANGE},                                                   //VForce
            {MAX_I_FI * 4, MIN_I_FI * 4},                                               //IForce
            {MAX_I_FV * 16,  0.0},                                                      //IClampMax
            {0.0, MIN_I_FV * 16},                                                       //IClampMin
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMax
            {MAX_VCLAMP, MIN_VCLAMP},                                                   //VClampMin
            {MAX_VRANGE, MIN_VRANGE},                                                   //VMeasure
            {MAX_I_FI * 4, MIN_I_FI * 4},                                               //IMeasure
            {MAX_MEASURE_SAMPLES, MIN_MEASURE_SAMPLES},                                 //MeasureSamples
            {MAX_MEAS_DELAY, MEAS_DELAY_PCL(1)}                                         //MeasureDelay
        },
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
  }

    PinML pinGroup("pinGroupGangBy2");
    FloatS1D fmin, fmax;
    // GetConstraints for CLOAD
    VI.GetConstraints(pinGroup, VI_CONSTR_CLOAD, fmax, fmin);
    CHECK_EQUAL(DBL_MAX, fmax);
    CHECK_EQUAL(0, fmin);

    // GetConstraints for Unsupported Properties
    VI.GetConstraints(pinGroup, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
    VI.GetConstraints(pinGroup, VI_CONSTR_GATE_TIME, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
    VI.GetConstraints(pinGroup, VI_CONSTR_RIPPLE_GAIN, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
    VI.GetConstraints(pinGroup, VI_CONSTR_COMP_T1, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
    VI.GetConstraints(pinGroup, VI_CONSTR_COMP_T2, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);                        
    VI.GetConstraints(pinGroup, VI_CONSTR_COMP_GAIN, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);   
    VI.GetConstraints(pinGroup, VI_CONSTR_CHARGE_WAIT_THRESHOLD, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);   
    VI.GetConstraints(pinGroup, VI_CONSTR_BANDWIDTH_FREQUENCY, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);   
    VI.GetConstraints(pinGroup, VI_CONSTR_KELVIN_ALARM_THRESHOLD, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);        
    VI.GetConstraints(pinGroup, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
    VI.GetConstraints(pinGroup, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
    CHECK(fmax == (double)UTL_VOID_VALUE);
    CHECK(fmin == (double)UTL_VOID_VALUE);
}
#endif // TEST_CONSTRAINTS


#ifdef TEST_NEGATIVE
// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
TEST(NegativeTests)
{
    printf("Start! TEST(NegativeTests)\n");

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    {
        return;
    }

    enum { gangSize = 4, VIConnectModeSize = 1, VIGateModeSize = 3 };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    const char* pinGroupsFI[gangSize] = {"pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ2G4"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    const double measIRange[] = {1.0, 0.5, 0.000005};
    const double clampIMin[] = {-0.1, -0.1, -0.000005};
    PinML const pin1("pin1");

    VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_REMOTE_HIZ };

    PinM dvmPin = "dvmpin";
#ifdef TEST_ABUS_CONNECT
    CHECK( dvmPin.Valid() );

    /* The next test need to be done without ganging on one site only
     * Sys.Connect can connect only one channel
     */

    //Test SYS disconnecting while gate is on
    Sites SavedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);

    VI.Gate("pin1", VI_GATE_OFF_HIZ);
    VI.Disconnect("pin1");
    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    VI.Gate("pin1", VI_GATE_ON);
    SYS.Disconnect("pin1", dvmPin);
    VI.Gate("pin1", VI_GATE_OFF_HIZ);
    SYS.Disconnect("pin1", dvmPin);

    //Test connecting sys connect while gate is on
    VI.Disconnect("pin1");
    VI.Gate("pin1", VI_GATE_ON);
    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    VI.Gate("pin1", VI_GATE_OFF_HIZ);

    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );  

    SYS.DisconnectAll();

    RunTime.SetActiveSites(SavedSites);
#endif // TEST_ABUS_CONNECT

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        PinML const pinsFI(pinGroupsFI[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        CHECK( pins.Valid() );
        CHECK( pinsFI.Valid() );

        // Config - none
        VI.SetConfig(pins, 20.1, 0.025); // Property Config V
        VI.SetConfig(pins, -2.6, 0.025); // Property Config V
        VI.SetConfig(pins, 20.0, 16.1);  // Property Config I
        VI.SetConfig(pins, 20.0, -16.1); // Property Config I
        VI.SetConfig(pins, 20.0, (0.025*16) + 0.001);   // Not valid combination of MaxV and MaxI
        VI.SetConfig(pins, 20.0, (-0.025*16) - 0.001);  // Not valid combination of MaxV and MaxI
        
        // Config independent if connected or gate_on
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.SetConfigIndependent(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetConfigIndependent(pins);
        VI.Disconnect(pins);

        // ForceV outside range
        VI.ForceV(pins, 20.1);
        VI.ForceV(pins, -2.6);
        
        // ForceV range outside range
        VI.ForceV(pins, 0.0, VIS72::VI::MAX_V_FV2 + 0.01);
        VI.ForceV(pins, 0.0, VIS72::VI::MIN_V_FV - 0.01);
        VI.ForceV(pins, 2.0, -1.9); // must comply with force <= range, imitate user constraints test
        VI.ForceV(pins, 2.8, 2.0); // force voltage > constraint range
        {
            FloatM1D value(pins.GetNumPins(), 1.0);
            value[SITE_1][0] = 2.0;
            VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), -1.9)); // must comply with force <= range, imitate user constraints test
            CHECK_EQUAL(0.0, VI.GetForceV(pins));
        }

        // ForceV while in VoltMeter mode
        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
        VI.ForceV(pins, 5.0);

        // ForceV while connected in FI mode
        VI.Connect(pinsFI, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pinsFI, 5.0);
        VI.Disconnect(pinsFI);
        
        // ForceI Range outside range
        if (gangMultiplier < 8)
        {
            VI.ForceI(pinsFI, MIN_I_FI2 * gangMultiplier, (MAX_I_FI2 * gangMultiplier) + 0.01);
        }

        // Not allowed connection path for this method
        VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
        VI.Connect(pins, VI_TO_ABUS, VI_MODE_LOCAL);
        VI.Connect(pins, VI_DISCONNECTED, VI_MODE_LOCAL);
        VI.Connect(pins, VI_LOOPBACK, VI_MODE_THROUGH);
        VI.Connect(pins, VI_TO_ABUS, VI_MODE_THROUGH);
        VI.Connect(pins, VI_DISCONNECTED, VI_MODE_THROUGH);
        VI.Connect(pins, VI_TO_DUT , VI_MODE_REMOTE_HIZ); // VI_MODE_REMOTE_HIZ not supported
        VI.Connect(pins, VI_LOOPBACK, VI_MODE_REMOTE_HIZ);
        VI.Connect(pins, VI_TO_ABUS, VI_MODE_REMOTE_HIZ);
        VI.Connect(pins, VI_DISCONNECTED, VI_MODE_REMOTE_HIZ);
        
        //Connect in VI_MODE_THROUGH -> gate is not allowed
        VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
        VI.Gate(pins, VI_GATE_ON);
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.Gate(pins, VI_GATE_OFF_HIZ);

        // Test multiple site values -> VI_TO_ABUS (only SITE_2)
        VIConnectPathM1D pathM1D(pins.GetNumPins());
        VIConnectModeM1D hsModeM1D(pins.GetNumPins());
        pathM1D[SITE_1] = VI_TO_DUT;
        pathM1D[SITE_2] = VI_TO_ABUS;
        hsModeM1D[SITE_1] = VI_MODE_LOCAL;
        hsModeM1D[SITE_2] = VI_MODE_LOCAL;
        VI.Connect(pins, pathM1D, hsModeM1D);

        //Test connecting while gate is on
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);

        //Set to normal state
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pins);

        // not supported because these are multiple pins
        SYS.Connect(pins, SYS_PATH_DUT  , SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Connect(pins, SYS_PATH_RIPPLE , SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Connect(pins, SYS_PATH_LOCAL    , SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );

        // Connect
        VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
        for (int mdx = 0; mdx < VIConnectModeSize; ++mdx)
        {
          VI.Connect(pins, VI_TO_DUT, modes[mdx]);
        }

        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.ConnectMS(pins, VI_CONNECT_MS_HS);
        VI.ConnectMS(pins, VI_CONNECT_MS_LS);
        VI.ConnectMS(pins, VI_CONNECT_MS_BOTH);
        VI.ConnectMS(pins);
        ConnectStateM1D csv = VI.GetMSState(pins);
        CHECK(csv == (int)UTL_VOID_VALUE);
        VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
        CHECK(cmsv == (int)UTL_VOID_VALUE);
        VI.DisconnectMS(pins);
        VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
        for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
        {
            VI.SetGateMode(pins, gateModes[gdx]);
        }
        VIGateModeM1D gmv = VI.GetGateMode(pins);
        CHECK(gmv == (int)UTL_VOID_VALUE);
        VI.SetGateTime(pins, 1.0);
        FloatM1D fv = VI.GetGateTime(pins);
        CHECK(fv == UTL_VOID_VALUE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1",
          "P30",
          DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
          DIGITAL_TRIGGER_PULSE);

        VI.ConnectSourceTrigger(pins, VI_TRIGGER_GATE, "Sync1");
        // Unsupported API: VI.SetMeasureTriggerDelay, VI.GetMeasureTriggerDelay
        VI.SetMeasureTriggerDelay(pins, 5_usec);
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(pins));
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
        csv = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE);
        CHECK(csv == (int)UTL_VOID_VALUE);
        StringS1D sv = VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE);
        CHECK(sv == "");

        DIGITAL.DisconnectSyncRef("Sync1");

        // Clamp/Force - none

        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
        VI.ForceV(pins, 0.1);
        VI.ForceI(pins, 0.01);
        VI.ForceI(pins, 0.3, 0.2);  // force current > constraint range
        VI.ForceI(pins, 0.01, -0.15);  // force current > user current range

        VI.Disconnect(pins);
        
        // Clamp range check
        for (int i=0; i<(sizeof(measIRange)/sizeof(measIRange[0])); ++i )
        {
            double biggestValuePosClamp(measIRange[i] * gangMultiplier);
            double smallestValuePosClamp((measIRange[i]/10) * gangMultiplier);
            double biggestValueNegClamp(clampIMin[i] * gangMultiplier);
            double smallestValueNegClamp(-smallestValuePosClamp);
            double offset(biggestValuePosClamp/100);

            VI.SetMeasureIRange(pins, -1.1);  // invalid IMeasueRange < min
            VI.SetMeasureIRange(pins, 0.3);   // invalid IMeasueRange > max

            VI.SetMeasureIRange(pins, biggestValuePosClamp);
            //test max clamp
            VI.SetClampsI(pins, biggestValuePosClamp+offset, biggestValueNegClamp);
            VI.SetClampsI(pins, smallestValuePosClamp-offset, biggestValueNegClamp);
            //test min clamp
            VI.SetClampsI(pins, biggestValuePosClamp, biggestValueNegClamp-offset);
            VI.SetClampsI(pins, biggestValuePosClamp, smallestValueNegClamp+offset);
        }

        VI.SetMeasureVRange(pins, -2.51);  // invalid VMemsureRange < min
        VI.SetMeasureVRange(pins, 20.01);  // invalid VMemsureRange > max

        // Measure
        unsigned int const measureSamples[] = {0, 1025, 4000}; // invalid values for MeasureSamples
        for (int iMeasureSamples=0; iMeasureSamples < (sizeof(measureSamples)/sizeof(measureSamples[0])); ++iMeasureSamples)
        {
            VI.SetMeasureSamples(pins, measureSamples[iMeasureSamples]);
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, measureSamples[iMeasureSamples], 100e-6);
        }

        float const measureDelay[] = {1e-6, 85.9};
        for (int iMeasureDelay=0; iMeasureDelay < (sizeof(measureDelay)/sizeof(measureDelay[0])); ++iMeasureDelay)
        {
            VI.SetMeasureDelay(pins, measureDelay[iMeasureDelay]);
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, 1, measureDelay[iMeasureDelay]);
        }

        unsigned int const samplesAverageCount[] = {0, 32769}; // invalid values for MeasureSamples
        for (int iSamplesAverageCount=0; iSamplesAverageCount < (sizeof(samplesAverageCount)/sizeof(samplesAverageCount[0])); ++iSamplesAverageCount)
        {
            VI.SetSamplesAverageCount(pins, samplesAverageCount[iSamplesAverageCount]);
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, 1, 100.0e-6, samplesAverageCount[iSamplesAverageCount]);
        }

        // rail and other negative test
        enum { VIMeasTypeSize = 5 };
        VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = 
        {
            VI_MEASURE_RAIL_MAX,
            VI_MEASURE_RAIL_MIN,
            VI_MEASURE_MS_HS,
            VI_MEASURE_MS_LS,
            VI_MEASURE_VCHARGE 
        };
        for (int tdx = 0; tdx < VIMeasTypeSize; ++tdx) 
        {
            VI.StartMeasure(pins, measTypes[tdx], VI_MEASURE_AVERAGE, 7.0, 1, 1.0);
        }

        // Ripple
        enum { VIRippleConnectPathSize = 5 };
        VI_RIPPLE_CONNECT_PATH  rippleConnPaths[VIRippleConnectPathSize] = 
        {
            VI_RIPPLE_TO_DUT,
            VI_RIPPLE_TO_DUT_DIFF,
            VI_RIPPLE_TO_ABUS,
            VI_RIPPLE_TO_ABUS_DIFF,
            VI_RIPPLE_SOURCE
        };
        for (int rdx = 0; rdx < VIRippleConnectPathSize; ++rdx) 
        {
            VI.ConnectRipple(pins, rippleConnPaths[rdx], VI_RIPPLE_NONINVERTED);
            VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
            CHECK(rcpv == (int)UTL_VOID_VALUE);
        }
        VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED);
        VI.DisconnectRipple(pins);
        VI.SetRippleGain(pins, 1.0);
        fv = VI.GetRippleGain(pins);
        CHECK(fv == UTL_VOID_VALUE);
        VIRippleModeM1D rmv = VI.GetRippleMode(pins);
        CHECK(rmv == (int)UTL_VOID_VALUE);

        // Compensation
        VI.SetBandwidth(pins, 1.0);
        VI.SetAmmeterCompensation(pins, true);
        VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
        fv = VI.GetBandwidth(pins);
        CHECK(fv == UTL_VOID_VALUE);
        BoolM1D bv = VI.GetAmmeterCompensationState(pins);
        CHECK(bv == (int)UTL_VOID_VALUE);
        int numPins(pins.GetNumPins());
        FloatM1D time1(numPins);
        FloatM1D time2(numPins);
        FloatM1D gain(numPins);
        VI.GetBandwidthFactors(pins, time1, time2, gain);
        CHECK(time1 == UTL_VOID_VALUE);
        CHECK(time2 == UTL_VOID_VALUE);
        CHECK(gain == UTL_VOID_VALUE);
       
        VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, -1.0); // Invalid CLOAD
        VI.SetBandwidthV(pins, VI_COMP_MIN_RESISTANCE, CLOAD_50uF); // Invalid Type

        // Miscellaneous
        VI.EnableAutomaticRails(pins);
        bv = VI.GetAutoRailsState(pins);
        CHECK(bv == (int)UTL_VOID_VALUE);

        // Waveform
        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
        double const startLevel(0.0);
        double const stopLevel(3.4);
        unsigned int const samples(100);
        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        VI.SetWaveformSampleRate("RampWaveform", 1); //Valid
        VI.LoadWaveform("RampWaveform");
        VI.SelectWaveform("RampWaveform", pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);
        VI.StopWaveform(pins);
        VI.DeleteWaveform("RampWaveform");

        // Waveform
        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        VI.SetWaveformLoopCount("RampWaveform", -1); //Not valid
        VI.SetWaveformSampleRate("RampWaveform", 1); //Valid
        VI.LoadWaveform("RampWaveform");
        VI.SelectWaveform("RampWaveform", pins);
        VI.PrepareWaveform();
        VI.StopWaveform(pins);
        VI.DeleteWaveform("RampWaveform");

        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        VI.SetWaveformLoopCount("RampWaveform", 256); //Not valid
        VI.SetWaveformSampleRate("RampWaveform", 1); //Valid
        VI.LoadWaveform("RampWaveform");
        VI.SelectWaveform("RampWaveform", pins);
        VI.PrepareWaveform();
        VI.StopWaveform(pins);
        VI.DeleteWaveform("RampWaveform");

        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        VI.SetWaveformLoopCount("RampWaveform", 1); // Valid
        VI.SetWaveformSampleRate("RampWaveform", 1/5.11e-6); //Not valid
        VI.LoadWaveform("RampWaveform");
        VI.SelectWaveform("RampWaveform", pins);
        VI.PrepareWaveform();
        VI.StopWaveform(pins);
        VI.DeleteWaveform("RampWaveform");

        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        VI.SetWaveformLoopCount("RampWaveform", 1); // Valid
        VI.SetWaveformSampleRate("RampWaveform", 1/86.0); //Not valid
        VI.LoadWaveform("RampWaveform");
        VI.SelectWaveform("RampWaveform", pins);
        VI.PrepareWaveform();
        VI.StopWaveform(pins);
        VI.DeleteWaveform("RampWaveform");

        VI.Disconnect(pins);

        // FI Ramp Waveform
        unsigned int const trigSamples(16);
        {
            StringS const waveformName("RampWaveform");
            double const startLevel(-0.100);
            double const stopLevel(-0.125);
            unsigned int const waveformSamples(trigSamples);
            VI.DefineRampWaveform(waveformName, pins, startLevel, stopLevel, waveformSamples, VI_FORCE_I);
            VI.LoadWaveform(waveformName);
            VI.DeleteWaveform(waveformName);
        }

        // FI Triangle Waveform
        {
            StringS const waveformName("TriangleWaveform");
            double const startLevel(-0.100);
            double const peakLevel(-0.125);
            unsigned int const waveformSamples(trigSamples);
            VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, waveformSamples, VI_FORCE_I);
            VI.LoadWaveform(waveformName);
            VI.DeleteWaveform(waveformName);
        }
        
        // FI Sine Waveform
        {
            StringS const waveformName("SineWaveform");
            double const amplitude(0.025);
            double const offset(0.100);
            double const freq(1000);
            double const phase(0.15);
            unsigned int const waveformSamples(trigSamples);
            VI.DefineSineWaveform(
                waveformName,
                pins,
                amplitude,
                offset,
                freq,
                phase,
                waveformSamples,
                VI_FORCE_I);
            VI.LoadWaveform(waveformName);
            VI.DeleteWaveform(waveformName);
        }
        
        // FI Waveform
        {
            FloatS1D dataS1D(trigSamples);
            RWFloatS1DIter dataS1DItr(dataS1D.Begin());
            for (unsigned int i = 0; i < trigSamples; ++i, ++dataS1DItr) 
            {
                (*dataS1DItr) = 0.1 + i * (0.027/trigSamples);
            }
            StringS const waveformName("Waveform");
            unsigned int const waveformSamples(trigSamples);
            VI.DefineWaveform (waveformName, pins, VI_FORCE_I);
            VI.LoadWaveform(waveformName, dataS1D);
            VI.DeleteWaveform(waveformName);
        }
        VIRailsModeM1D rlmv = VI.GetRailsMode(pins);
        CHECK(rlmv == (int)UTL_VOID_VALUE);
        
        //Differential measurements
        FloatM1D diffresults_avg(pins.GetNumPins());
        FloatM2D diffresults_spl(pins.GetNumPins());
        VI.MeasureVdiffAverage(pins, pins, diffresults_avg, 0.0);
        VI.MeasureVdiffSamples(pins, pins, diffresults_spl, 0.0);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 20.0, 1, 10e-6);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 20.0, 1, 10e-6);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 20.0, 1, 10e-6);
        VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 20.0, 1, 10e-6);
        CHECK_EQUAL(pins, VI.GetMeasureRefPins());
        
        //SetGuardDisconnectMode
        VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING);
        VI.SetGuardDisconnectMode(pins, VI_GUARD_GROUNDED);
        VI.SetGuardDisconnectMode(pins, VI_GUARD_DRIVEN);
        VIGuardModeM1D resultGuardDisconnect = VI.GetGuardDisconnectMode(pins);
        CHECK(resultGuardDisconnect == (int)UTL_VOID_VALUE);
       
        //VI.SetChargeWaitThreshold
        VI.SetChargeWaitThreshold(pins, 0);
        VI.SetChargeWaitThreshold(pins, 1);
        FloatM1D resultThreshold = VI.GetChargeWaitThreshold(pins);
        CHECK(resultThreshold == UTL_VOID_VALUE);
        
        //VI.SetSource
        VI.SetSource(pins, VI_SOURCE_VIS);
        VI.SetSource(pins, VI_SOURCE_PAS);
        VISourceM1D resultSource = VI.GetSource(pins);
        CHECK(resultSource == (int)UTL_VOID_VALUE);
        
        //Invalid measure range switch
        VI.ForceV(pins, 3.0, 20.0);
        VI.SetMeasureIRange(pins, 1.0 * gangMultiplier);
        VI.ForceV(pins, 7.0, 20.0);
        VI.SetMeasureIRange(pins, 0.5 * gangMultiplier);
        
        //SetMeasureIRange while in ForceI
        if (gangMultiplier < 8)
        {
            VI.SetMeasureIRange(pinsFI, -0.20 * gangMultiplier);
        }
        
        VI.Gate(pins, VI_GATE_OFF_LOZ);

        VI.Disconnect(pins);
        VI.Disconnect(pinsFI);
        // Non scalar over different force type FORCEI/FORCEV
        Sites savedSites(ActiveSites);
        RunTime.SetActiveSites(SITE_1);
        VI.ForceV(pins, 1.0, 2.5);
        RunTime.SetActiveSites(SITE_2);
        VI.ForceI(pins, 0.050 * GetPclGangMultiplier(gangMultiplier));
        RunTime.SetActiveSites(savedSites);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.005, 1, 1e-3, 1);
        VI.Wait(pins);

        RunTime.SetActiveSites(SITE_2);
        VI.ForceV(pins, 0.0, 2.5);
        RunTime.SetActiveSites(savedSites);
        VI.ForceV(pins, 0.0, 20);

        //negative test sequencer
        FloatM utlVoidM(UTL_VOID);
        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM ResultsM;
        FloatM1D ResultsM1D;
        FloatM2D ResultsM2D;
        UnsignedM1D CountM1D;
        
        SEQ.DeleteAll();
        SEQ.BeginRecording("MySeq_vi_NegTest");
        {
            // Non supported sequence commands
            VI.MeasureIAverage(pins, ResultsM1D, utlVoidM1D);
            VI.MeasureISamples(pins, ResultsM2D, utlVoidM2D);
            VI.MeasureVAverage(pins, ResultsM1D, utlVoidM1D);
            VI.MeasureVSamples(pins, ResultsM2D, utlVoidM2D);
            VI.ReadMeasureAverage(pins, ResultsM1D, utlVoidM1D);
            VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
            VI.ReadMeasureCount(pins, CountM1D, utlVoidM1D);
            VI.ReadMeasureGanged(pins, ResultsM, utlVoidM);
            VI.Wait(pins);
            VI.WaitForCharge(pins);
        }
        SEQ.EndRecording();
        
    }
    //Check if error is returned if two channels which share the same PCL are connected at the same time.
    const char* pinGroupsFIG1[gangSize] = {"pinGroupQ2G1", "pinGroupQ4Fi0G1", "pinGroupQ4Fi1G1"};
    const char* pinGroupsFIG4[gangSize] = {"pinGroupQ2G4", "pinGroupQ4Fi0G4", "pinGroupQ4Fi1G4"};

    for (int i=0; i<(sizeof(pinGroupsFIG1)/sizeof(pinGroupsFIG1[0])); ++i)
    {
        PinML pinG1 = pinGroupsFIG1[i];
        PinML pinG4 = pinGroupsFIG4[i];
        VI.Connect(pinG1, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Connect(pinG4, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Disconnect(pinG1);
        VI.Connect(pinG4, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Connect(pinG1, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Disconnect(pinG1);
        VI.Disconnect(pinG4);
    }
    
    // check illegal site sharing where one of the slave channels has a different site config as the master
    PinML CheckSitePin;
    CheckSitePin = "pin_site_check_A1";
    // pin_site_check_A2 site 1 has a channel shared as slave on site 2 (ch4))
    VI.SetConfig(CheckSitePin, 2.5, 8.0, VI_CONFIG_CONTINUOUS); 
    
    CheckSitePin = "pin_site_check_B1";
    // pin_site_check_B2 site 2 has a channel shared as slave on site 1 (ch35)
    // this also includes pin_site_check_B3 (ch34) which uses site sharing which should not give an error
    VI.SetConfig(CheckSitePin, 2.5, 8.0, VI_CONFIG_CONTINUOUS); 

    // Unsupported APIs: DynamicGanging Negative Test
    PinML pinGroup("pinGroupGangBy2");
    VI.EnableDynamicGanging(pinGroup);
    VI.DisableDynamicGanging(pinGroup);
    BoolM1D dynamicGangingEnableM1D(VI.GetDynamicGangingEnable(pinGroup));
    CHECK(dynamicGangingEnableM1D == (int)UTL_VOID_VALUE);

    // Unsupported APIs: Transient Detect Negative Test
    VI.EnableTransientDetect(pinGroup);
    VI.DisableTransientDetect(pinGroup);
    BoolM1D transientEnableM1D(VI.GetTransientEnable(pinGroup));
    CHECK(transientEnableM1D == (int)UTL_VOID_VALUE);
    FloatM1D transientHLimitM1D(VI.GetTransientHighLimit(pinGroup));
    CHECK(transientHLimitM1D == (double)UTL_VOID_VALUE);
    FloatM1D transientLLimitM1D(VI.GetTransientLowLimit(pinGroup));
    CHECK(transientLLimitM1D == (double)UTL_VOID_VALUE);
    VITransientStatusM1D transientStatusM1D(VI.GetTransientMode(pinGroup));
    CHECK(transientStatusM1D == (int)UTL_VOID_VALUE);
    VIMeasureTypeM1D transientTypeM1D(VI.GetTransientType(pinGroup));
    CHECK(transientTypeM1D == (int)UTL_VOID_VALUE);    
    VI.SetTransientLimits(pinGroup, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 0.003, -0.003);    

    // Unsupported APIs: Get/Set KelvinAlarmThreshold Negative Test
    BoolM1D kelvinThSetResultM1D = VI.SetKelvinAlarmThreshold(pinGroup, 1.0);
    CHECK_EQUAL(false, kelvinThSetResultM1D);
    FloatM1D kelvinThGetM1D(VI.GetKelvinAlarmThreshold(pinGroup));
    CHECK(kelvinThGetM1D == (double)UTL_VOID_VALUE);

    // Unsupported APIs: SetRailsV Negative Test
    VI.SetRailsV(pinGroup, MAX_VOLTAGE+1, MIN_VOLTAGE-1);
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pinGroup));
    CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pinGroup));

    // SetTimeout Negative Test
    VI.SetTimeout(-1.0);         

    // Unsupported parameter isMinDelay=true in GetMeasureDelay()
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetMeasureDelay(pin1, true));

    // Unsupported API: ReadLeakageResults()
    VILeakageResultStruct Results;
    VILeakageResultStruct SimulatedValue(pin1.GetNumPins(), TM_PASS, UTL_VOID, UTL_VOID, UTL_VOID, 1_mA, UTL_VOID, UTL_VOID);
    VI.ReadLeakageResults(pin1, Results, SimulatedValue);
    CHECK_EQUAL(UTL_VOID, Results.ForcedVoltage);

    // Unsupported API: ReadMeasureWaveform()
    FloatS WFDataSampleRate;
    FloatM2D WFData;
    VI.ReadMeasureWaveform(pin1, WFDataSampleRate, WFData, FloatM2D(UTL_VOID));
    CHECK_EQUAL(0, WFDataSampleRate);
    CHECK_EQUAL(0, WFData.GetSize(1));

    // Unsupported API: ReadMeasureWaveformCount()
    UnsignedM1D WFCount;
    VI.ReadMeasureWaveformCount(pin1, WFCount, 100); 
    CHECK_EQUAL(0, WFCount);
}
#endif //TEST_NEGATIVE

#ifdef TEST_ABUS_CONNECT
struct ABUS_CONNECT_VECTORS {
    const char*                     pinGroup;
    SYS_CONNECT_PATH                sysConnectPath;
    SYS_CONNECT_MODE                sysConnectMode;
    CONNECT_STATE                   expSysConnectState;
    VI_CONNECT_PATH                 expConnectPath;
    VI_CONNECT_MODE                 expConnectMode;
    VI_CONNECT_MODE                 expConnectDZMode;
    CONNECT_STATE                   expSysConnectStateDis;
    VI_CONNECT_PATH                 expConnectPathDis;
    VI_CONNECT_MODE                 expConnectModeDis;
    VI_CONNECT_MODE                 expConnectDZModeDis;
    unsigned int                    expCalRelays;
    unsigned int                    expCalRelaysDis;
    unsigned int                    expSWITCH_CONTROL;
    unsigned int                    expSWITCH_CONTROLDis;
    unsigned int                    expDPSReg2;
    unsigned int                    expDPSReg2Dis;
    unsigned int                    expPCL_CONNECT;
    unsigned int                    expPCL_CONNECTDis;
};

// Test the ABUS Connect routines
// This test contains also exceptions which can be found in the vis72_viEUT.err file
TEST(ABUSConnect)
{
    ABUS_CONNECT_VECTORS vectors[] =
    {
    //    pinGroup,       sysConnectPath,      sysConnectMode,     expSysConnectState, expConnectPath, expConnectMode,  expConnectDZMode, expSysConnectStateDis, expConnectPathDis, expConnectModeDis,  expConnectDZModeDis
        { "pinGroupAll1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,  CONNECT_ON,         VI_TO_ABUS,     VI_MODE_LOCAL,   VI_MODE_REMOTE,    CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE
                ,VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                SWITCH_CONTROL_CAL_MOS, 0x00, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                0x00, 0x00
         },
        { "pinGroupAll1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, CONNECT_ON,         VI_TO_ABUS,     VI_MODE_REMOTE,  VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE
                ,VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                SWITCH_CONTROL_CAL_MOS, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                0x00, 0x00
        },
        // { "pinGroupAll1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM,     CONNECT_ON,         VI_TO_ABUS,     VI_MODE_VM,      VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE
        //         ,VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
        //         SWITCH_CONTROL_CAL_MOS, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
        //         0x00, 0x00
        // },
        { "pinGroupQ2G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,  CONNECT_ON,         VI_TO_ABUS,     VI_MODE_LOCAL,   VI_MODE_REMOTE,    CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE
        },
        { "pinGroupQ2G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, CONNECT_ON,         VI_TO_ABUS,     VI_MODE_REMOTE,  VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE
        },
        // { "pinGroupQ2G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM,     CONNECT_ON,         VI_TO_ABUS,     VI_MODE_VM,      VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
        //         VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
        //         0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
        //         PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE
        // },
        { "pinGroupQ4Fi0G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,  CONNECT_ON,         VI_TO_ABUS,     VI_MODE_LOCAL,   VI_MODE_REMOTE,    CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE
        },
        { "pinGroupQ4Fi0G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, CONNECT_ON,         VI_TO_ABUS,     VI_MODE_REMOTE,  VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE
        },
        // { "pinGroupQ4Fi0G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM,     CONNECT_ON,         VI_TO_ABUS,     VI_MODE_VM,      VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
        //         VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
        //         0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
        //         PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE
        // },
        { "pinGroupQ4Fi1G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,  CONNECT_ON,         VI_TO_ABUS,     VI_MODE_LOCAL,   VI_MODE_REMOTE,    CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE
        },
        { "pinGroupQ4Fi1G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, CONNECT_ON,         VI_TO_ABUS,     VI_MODE_REMOTE,  VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
                VIS72::CPIN_CALBUS_RELAYS_HF | VIS72::CPIN_CALBUS_RELAYS_LF | VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
                0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
                PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE
        },
        // { "pinGroupQ4Fi1G1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM,     CONNECT_ON,         VI_TO_ABUS,     VI_MODE_VM,      VI_MODE_REMOTE,   CONNECT_OFF,           VI_DISCONNECTED,     VI_MODE_LOCAL,   VI_MODE_REMOTE ,
        //         VIS72::CPIN_CALBUS_RELAYS_HS | VIS72::CPIN_CALBUS_RELAYS_LS | VIS72::CPIN_CALBUS_RELAYS_GS, 0x00,
        //         0x00, 0x00, AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_GUARD, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_GUARD,
        //         PCL_CONNECT_CON_FRC | VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE, VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE
        // }
    };

    VIConnectPathM connect_path;
    VIConnectModeM connect_mode;
    ConnectStateM  sys_connect_state;

    printf("Start! TEST(ABUSConnect)\n");

    PinM dvmPin = "dvmpin";
    CHECK( dvmPin.Valid() );

    // Setup measure
    DMM.Initialize                       (dvmPin);
    DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmPin, 10);

    //Check the connections pin for pin
    for (int i=0; i< (sizeof(vectors)/sizeof(vectors[0])); i++)
    {
        PinML const pins(vectors[i].pinGroup);
        CHECK( pins.Valid() );

        for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
        {
            PinM pin(*pItr);
            Sites SavedSites = ActiveSites;
            for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
            {
                SITE current_site = site_iter.GetValue();// GetValue returns the current SITE
                RunTime.SetActiveSites(current_site);
                SYS.Connect(pin, vectors[i].sysConnectPath, vectors[i].sysConnectMode, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );

                connect_path = VI.GetConnectPath (pin);
                CHECK_EQUAL(vectors[i].expConnectPath, connect_path);
                connect_mode = VI.GetConnectMode (pin);
                CHECK_EQUAL(vectors[i].expConnectMode, connect_mode);
                connect_mode = VI.GetConnectDZMode (pin);
                CHECK_EQUAL(vectors[i].expConnectDZMode, connect_mode);

                sys_connect_state = SYS.GetConnectState(pin);
                CHECK_EQUAL(vectors[i].expSysConnectState, sys_connect_state);

                // Not possible to check CPIN_CALBUS_RELAYS because its segment 0
                CHECK_MASK(vectors[i].expSWITCH_CONTROL, RegRead(pin, SWITCH_CONTROL), 0xFFFF);
                CHECK_MASK(vectors[i].expDPSReg2, RegRead(pin, AD5560_DPS_REG2), 0x8FFF);
                CHECK_MASK(vectors[i].expPCL_CONNECT, RegRead(pin, PCL_CONNECT), 0xFFFF);

                CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

                SYS.Disconnect(pin, dvmPin);
                connect_path = VI.GetConnectPath (pin);
                CHECK_EQUAL(vectors[i].expConnectPathDis, connect_path);
                connect_mode = VI.GetConnectMode (pin);
                CHECK_EQUAL(vectors[i].expConnectModeDis, connect_mode);
                connect_mode = VI.GetConnectDZMode (pin);
                CHECK_EQUAL(vectors[i].expConnectDZModeDis, connect_mode);

                sys_connect_state = SYS.GetConnectState(pin);
                CHECK_EQUAL(vectors[i].expSysConnectStateDis, sys_connect_state);

                CHECK_MASK(0x00, RegRead(pin, VIS72::CPIN_CALBUS_RELAYS), VIS72::CPIN_CALBUS_RELAYS_MASK);
                CHECK_MASK(vectors[i].expSWITCH_CONTROLDis, RegRead(pin, SWITCH_CONTROL), 0xFFFF);
                CHECK_MASK(vectors[i].expDPSReg2Dis, RegRead(pin, AD5560_DPS_REG2), 0x8FFF);
                CHECK_MASK(vectors[i].expPCL_CONNECTDis, RegRead(pin, PCL_CONNECT), 0xFFFF);
            }
            RunTime.SetActiveSites(SavedSites);
        }

        CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 0 connections
    }

    //Check the connections for pingroups per site
    //Connect multiple pins to a meter is not allowed, so after a connect statement
    //all pins should be disconnected.
    for (int i=0; i< (sizeof(vectors)/sizeof(vectors[0])); i++)
    {
        PinML const pins(vectors[i].pinGroup);
        CHECK( pins.Valid() );

        if (1 < pins.GetNumPins()) // if number of pins = 1 this test doesn't make sense
        {
            Sites SavedSites = ActiveSites;
            for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
            {
                SITE current_site = site_iter.GetValue();// GetValue returns the current SITE
                RunTime.SetActiveSites(current_site);
                SYS.Connect(pins, vectors[i].sysConnectPath, vectors[i].sysConnectMode, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );

                for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
                {
                    PinM pin(*pItr);

                    VIConnectPathM connect_path = VI.GetConnectPath (pin);
                    CHECK_EQUAL(vectors[i].expConnectPathDis, connect_path);
                    VIConnectModeM connect_mode = VI.GetConnectMode (pin);
                    CHECK_EQUAL(vectors[i].expConnectModeDis, connect_mode);
                    connect_mode = VI.GetConnectDZMode (pin);
                    CHECK_EQUAL(vectors[i].expConnectDZModeDis, connect_mode);

                    ConnectStateM  sys_connect_state = SYS.GetConnectState(pin);
                    // current state: no pins are connected according the sys driver.
                    CHECK_EQUAL(vectors[i].expSysConnectStateDis, sys_connect_state);

                    // current state: because the ConnectionPoints are 0 no CAL relays are switched.
                    CHECK_MASK(vectors[i].expCalRelaysDis, RegRead(pins, VIS72::CPIN_CALBUS_RELAYS), VIS72::CPIN_CALBUS_RELAYS_MASK);
                }

                CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // No connections
            }
            RunTime.SetActiveSites(SavedSites);

            CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 0 connections
        }
    }

    //Check the connections pin for multi-site pin
    //Connect multiple pins to a meter is not allowed, so after a connect statement
    //all pins should be disconnected.
    for (int i=0; i< (sizeof(vectors)/sizeof(vectors[0])); i++)
    {
        PinML const pins(vectors[i].pinGroup);
        CHECK( pins.Valid() );
        for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
        {
            PinM pin(*pItr);
            //current state: A error is generated in the log because the sys write can't connect.
            SYS.Connect(pin, vectors[i].sysConnectPath, vectors[i].sysConnectMode, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );

            connect_path = VI.GetConnectPath (pin);
            CHECK_EQUAL(vectors[i].expConnectPathDis, connect_path);
            connect_mode = VI.GetConnectMode (pin);
            CHECK_EQUAL(vectors[i].expConnectModeDis, connect_mode);
            connect_mode = VI.GetConnectDZMode (pin);
            CHECK_EQUAL(vectors[i].expConnectDZModeDis, connect_mode);

            sys_connect_state = SYS.GetConnectState(pin);
            CHECK_EQUAL(vectors[i].expSysConnectStateDis, sys_connect_state);

            CHECK_MASK(vectors[i].expCalRelaysDis, RegRead(pins, VIS72::CPIN_CALBUS_RELAYS), VIS72::CPIN_CALBUS_RELAYS_MASK);

            CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // No connections
        }

        CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 0 connections
    }

    Sites SavedSites = ActiveSites;
    SITE current_site = SITE_1; // GetValue returns the current SITE
    RunTime.SetActiveSites(current_site);

    // Test what happen when connecting two times the same pin.
    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Disconnect("pin1", dvmPin);
    CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 0 connections

    // Test what happen when connecting before disconnecting
    SYS.Connect("pin1", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Connect("pin2", SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Disconnect("pin3", dvmPin);
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Disconnect("pin2", dvmPin);
    CHECK_EQUAL(1, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 1 connection

    SYS.Disconnect("pin1", dvmPin);
    CHECK_EQUAL(0, UTL_SYS_CONNECTION_MANAGER::GetInstance()->GetConnectionNum()); // 0 connections

    // Test DisconnectAll
    PinML testpin("pin1");
    SYS.Connect(testpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(testpin));
    SYS.DisconnectAll();
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(testpin));

    RunTime.SetActiveSites(SavedSites);
}
#endif //TEST_ABUS_CONNECT

#ifdef TEST_CONNECT_GATE
// Test the Connect and gate routines together
TEST(ConnectGate)
{
    printf("Start! TEST(ConnectGate)\n");

    enum { DPS=0, PCL_Q2, PCL_Q4_LC, PCL_Q4_HC };
    enum { pinGroupSizeEUT = 13, pinGroupTypeSize = 4};
    const char* pinGroups[pinGroupSizeEUT] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};
    const int gangSize[pinGroupSizeEUT] = {1,2,4,8, 1, 2, 4, 1, 2, 4, 1, 2, 4};
    const int pinGroupTypes[pinGroupSizeEUT] = { DPS, DPS, DPS, DPS, PCL_Q2, PCL_Q2, PCL_Q2, PCL_Q4_LC, PCL_Q4_LC, PCL_Q4_LC, PCL_Q4_HC, PCL_Q4_HC, PCL_Q4_HC };

    // test using pinlist
    for (int pinGroupIdx = 0; pinGroupIdx < pinGroupSizeEUT; ++pinGroupIdx)
    {
        PinML const pins(pinGroups[pinGroupIdx]);
        int gangNum = gangSize[pinGroupIdx];
        int pinGroupType = pinGroupTypes[pinGroupIdx];

        // VI_DISCONNECTED, VI_GATE_OFF_LOZ
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
        }

        // VI_CONNECTED, VI_GATE_OFF_LOZ
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
        }

        // VI_CONNECTED, VI_GATE_ON
        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            
        }

        // VI_DISCONNECTED, VI_GATE_OFF_LOZ (done implicit)
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            
        }

        // VI_DISCONNECTED, VI_GATE_OFF_HIZ 
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            
        }

        // VI_TO_DUT, VI_GATE_OFF_HIZ 
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
        }
        
        // back to intial state VI_DISCONNECTED, VI_GATE_OFF_LOZ
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        if (DPS == pinGroupType)
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            CHECK_MASK(0, RegRead(pins, PCL_CONNECT), 0xFFFFFFFF); 
        }
        else
        {
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); //AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); //AD5560_SYS_CTRL_FINGND
            
        }
    }
}
#endif //TEST_CONNECT_GATE

#ifdef TEST_ANALOG_PINBASE
// Analog pins are one-based
TEST(AnalogPinBase)
{
  printf("Start! TEST(AnalogPinBase)\n");

  int pinIdx(0);
  int adapterChanExpect[2][2] = { {45, 51}, {46, 52} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "PMVIx GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "PMVIx GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {44, 50, 45, 51};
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
#endif

#ifdef TEST_CONNECT
// Test the Connect routines
TEST(Connect)
{
    printf("Start! TEST(Connect)\n");

    enum { DPS=0, PCL_Q2, PCL_Q4_LC, PCL_Q4_HC };
    enum { VIConnectPathSize = 1, VIConnectHsModeSize = 4, pinGroupSizeEUT = 13, pinGroupTypeSize = 4};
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
    for (int pinGroupIdx = 0; pinGroupIdx < pinGroupSizeEUT; ++pinGroupIdx)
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

        for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) 
        {
            for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx) 
            {
                // test VI.Connect(PinML, path, mode)
                // test VI.ConnectDZ(PinML, mode)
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
                    CHECK_MASK(expAD5560_DPS_REG2_CONNECTED[pinGroupType][mdx], RegRead(pins, AD5560_DPS_REG2), 0xFFFF8FFF);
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
                    // VM only allowed in VI_GATE_OFF_HIZ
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
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
        unsigned int expAD5560_DPS_REG1 = expAD5560_DPS_REG1_GATE_OFF_LOZ[pinGroupType] & (~AD5560_DPS_REG1_SW_INH);
        CHECK_MASK(expAD5560_DPS_REG1, RegRead(pins, AD5560_DPS_REG1), 0xFFFFC1FF); //without AD5560_DPS_REG1_SW_INH
        CHECK_MASK(expAD5560_SYS_CTRL_GATE_OFF_LOZ[pinGroupType], RegRead(pins, AD5560_SYS_CTRL), 0xFFFFFFFF); //AD5560_SYS_CTRL_FINGND
        CHECK_MASK(expPCL_CONNECT_GATE_OFF_LOZ[pinGroupType], RegRead(pins, PCL_CONNECT), 0xFFFFFFFF);

        // VI_MODE_THROUGH requires gate in HIZ
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        // Test multiple site values
        VIConnectPathM1D pathM1D(pins.GetNumPins());
        VIConnectModeM1D hsModeM1D(pins.GetNumPins());
        VIConnectModeM1D lsModeM1D(pins.GetNumPins());
        pathM1D[SITE_1] = VI_TO_DUT;
        pathM1D[SITE_2] = VI_TO_DUT;
        hsModeM1D[SITE_1] = VI_MODE_LOCAL;
        hsModeM1D[SITE_2] = VI_MODE_THROUGH;
        lsModeM1D[SITE_1] = VI_MODE_LOCAL;
        lsModeM1D[SITE_2] = VI_MODE_REMOTE;

        // test VI.Connect(PinM, path, mode)
        VI.Connect(pins, pathM1D, hsModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(hsModeM1D, VI.GetConnectMode(pins));

        // test VI.ConnectDZ(PinM, path, mode)
        VI.ConnectDZ(pins, lsModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(lsModeM1D, VI.GetConnectDZMode(pins));

        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_OFF_HIZ);

        // test Disconnect to restore the pin's setup to default
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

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
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), (AD5560_DPS_REG1_SW_INH));
        CHECK_MASK(0, RegRead(pins, PCL_CONNECT), (PCL_CONNECT_ENABLE | PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_FRC | PCL_CONNECT_CONNECT));
        VI.ForceV(pins, 0, 20);
    }
}
#endif //TEST_CONNECT

#ifdef TEST_CONNECT_THROUGH
// Test the bypass connect: VI_MODE_THROUGH
TEST(ConnectThrough)
{
    printf("Start! TEST(ConnectThrough)\n");

    const char* pinGroups[] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    VI_GATE_STATE gateStates[] = { VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ};
    
    for (int pinIdx=0; pinIdx < (sizeof(pinGroups)/sizeof(pinGroups[0])); ++pinIdx)
    {
        PinML const pins(pinGroups[pinIdx]);
        CHECK(pins.Valid());
        for (int gateStateIdx=0; gateStateIdx < (sizeof(gateStates)/sizeof(gateStates[0])); ++gateStateIdx)
        {
            VI_GATE_STATE gateState = gateStates[gateStateIdx];

            VI.Gate(pins, gateState);
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // AD5560_SYS_CTRL_FINGND

            VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);

            CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins)); // connected through so gate HIZ
            CHECK_EQUAL(VI_MODE_THROUGH, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));

            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND

            VI.Disconnect(pins);

            CHECK_EQUAL(gateState, VI.GetGateState(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));

            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // AD5560_SYS_CTRL_FINGND
            
            // Test from connected
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK_EQUAL(gateState, VI.GetGateState(pins));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            if (VI_GATE_OFF_LOZ == gateState)
            {
                CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // AD5560_DPS_REG1_SW_INH
                CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // AD5560_SYS_CTRL_FINGND
            }
            else
            {
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
                CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND
            }

            VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
            CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins)); // connected through so gate HIZ
            CHECK_EQUAL(VI_MODE_THROUGH, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND

            VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
            CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins)); // connected through so gate HIZ
            CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND
            
            VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
            CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins)); // connected through so gate HIZ
            CHECK_EQUAL(VI_MODE_THROUGH, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
            CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND
            
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK_EQUAL(gateState, VI.GetGateState(pins));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
            if (VI_GATE_OFF_LOZ == gateState)
            {
                CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // AD5560_DPS_REG1_SW_INH
                CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // AD5560_SYS_CTRL_FINGND
            }
            else
            {
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
                CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND
            }
            
            if (VI_GATE_OFF_LOZ != gateState)
            {
                VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
                CHECK_EQUAL(gateState, VI.GetGateState(pins)); // connected through so gate HIZ
                CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
                CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
                CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // not AD5560_DPS_REG1_SW_INH
                CHECK_MASK(0, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // not AD5560_SYS_CTRL_FINGND
            }

            VI.Disconnect(pins);
            CHECK_EQUAL(gateState, VI.GetGateState(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH); // AD5560_DPS_REG1_SW_INH
            CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(pins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // AD5560_SYS_CTRL_FINGND
        }
    }
}
#endif //TEST_CONNECT_THROUGH

#ifdef TEST_FORCE
// Test the Clamp/Force routines
TEST(Force)
{
    printf("Start! TEST(Force)\n");

    enum {gangSizeEUT = 14};
    const char* pinGroups[gangSizeEUT] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};
    //pinGroupAll4 doesn't share same PCL
    unsigned int const gangMultipliers[gangSizeEUT] = {1, 2, 4, 8, 16, 1, 2, 16, 1, 2, 16, 1, 2, 16};
    bool ForceV[gangSizeEUT] = {true, true, true, true, true, false, false, false, false, false, false, false, false, false, };
    double ForceValueDefault[gangSizeEUT] = {2.5, 2.5, 2.5, 2.5, 2.5, 0.01, 0.02, 0.04, -0.01, -0.02, -0.04, -0.02, -0.04, -0.08 };

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSizeEUT; ++gangIdx)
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
            // For the lower current ranges there is no ganging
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

        // Non scalar test
        VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
        for (int sdx = 0; sdx < numSiteVectors; ++sdx)
        {
            unsigned int idxSite1(siteVectorTable[sdx][0]);
            unsigned int idxSite2(siteVectorTable[sdx][1]);

            FloatM force = vforces[idxSite1];
            FloatM rangehw = vrangeshw[idxSite1];
            // For the lower current ranges there is no ganging
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[SITE_2] = vforces[idxSite2];
            rangehw[SITE_2] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging
            iclampMax[SITE_2] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[SITE_2] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[SITE_2] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[SITE_2] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[SITE_2] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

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
            // For the lower current ranges there is no ganging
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
            // For the lower current ranges there is no ganging
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[SITE_2] = vforces[idxSite2];
            rangehw[SITE_2] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging
            iclampMax[SITE_2] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[SITE_2] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[SITE_2] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[SITE_2] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[SITE_2] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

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
            // For the lower current ranges there is no ganging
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
            // For the lower current ranges there is no ganging
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[SITE_2] = vforces[idxSite2];
            rangehw[SITE_2] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging
            iclampMax[SITE_2] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[SITE_2] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[SITE_2] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[SITE_2] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[SITE_2] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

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
            // For the lower current ranges there is no ganging
            double iclampMax((vdx < 7) ? (iclampsMax[vdx] * gangMultiplier) : iclampsMax[vdx]);
            double iclampMin((vdx < 7) ? (iclampsMin[vdx] * gangMultiplier) : iclampsMin[vdx]);
            double imRange  ((vdx < 7) ? (imRanges[vdx] * gangMultiplier)   : imRanges[vdx]);

            int expAD5560_FIN_DAC_X1 = FORCEV2HEX(force);
            int expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[vdx] ;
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
        VI.SetMeasureIRange(pins, 0.025*gangMultiplier); //Take high current position as start.
        for (int sdx = 0; sdx < numSiteVectors; ++sdx)
        {
            unsigned int idxSite1(siteVectorTable[sdx][0]);
            unsigned int idxSite2(siteVectorTable[sdx][1]);

            FloatM force = vforces[idxSite1];
            FloatM rangehw = vrangeshw[idxSite1];
            // For the lower current ranges there is no ganging
            FloatM iclampMax((idxSite1 < 7) ? (iclampsMax[idxSite1] * gangMultiplier) : iclampsMax[idxSite1]);
            FloatM iclampMin((idxSite1 < 7) ? (iclampsMin[idxSite1] * gangMultiplier) : iclampsMin[idxSite1]);
            FloatM imRange  ((idxSite1 < 7) ? (imRanges[idxSite1] * gangMultiplier)   : imRanges[idxSite1]);

            IntM expAD5560_FIN_DAC_X1 = FORCEV2HEX(vforces[idxSite1]);
            IntM expAD5560_DPS_REG1 = expectedAD5560_DPS_REG1[idxSite1];
            IntM expAD5560_CLL_DAC_X1 = ICLAMP2HEX(iclampsMinHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);
            IntM expAD5560_CLH_DAC_X1 = ICLAMP2HEX(iclampsMaxHW[idxSite1],RSENSE[(expectedAD5560_DPS_REG1[idxSite1] & AD5560_DPS_REG1_I)>>11]);

            force[SITE_2] = vforces[idxSite2];
            rangehw[SITE_2] = vrangeshw[idxSite2];
            // For the lower current ranges there is no ganging
            iclampMax[SITE_2] = (idxSite2 < 7) ? (iclampsMax[idxSite2] * gangMultiplier) : iclampsMax[idxSite2];
            iclampMin[SITE_2] = (idxSite2 < 7) ? (iclampsMin[idxSite2] * gangMultiplier) : iclampsMin[idxSite2];
            imRange[SITE_2] = (idxSite2 < 7) ? (imRanges[idxSite2] * gangMultiplier)   : imRanges[idxSite2];

            expAD5560_FIN_DAC_X1[SITE_2] = FORCEV2HEX(vforces[idxSite2]);
            expAD5560_DPS_REG1[SITE_2] = expectedAD5560_DPS_REG1[idxSite2];
            expAD5560_CLL_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMinHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);
            expAD5560_CLH_DAC_X1[SITE_2] = ICLAMP2HEX(iclampsMaxHW[idxSite2],RSENSE[(expectedAD5560_DPS_REG1[idxSite2] & AD5560_DPS_REG1_I)>>11]);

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

        // test forcing current doesn't work for gang2 because pinmap doesn't support this
        // channels for multiple sites use same physical PCL channels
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

                force[SITE_2] = (iforces[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                range[SITE_2] = (iranges[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                rangehw[SITE_2] = (irangeshw[idxSite2] * GetPclGangMultiplier(gangMultiplier));
                expPCL_CONNECT[SITE_2] = expectedPCL_CONNECT[idxSite2];
                expPCL_SET_CURRENT[SITE_2] = expectedPCL_SET_CURRENT[idxSite2];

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
        VI.ForceV(pins, 0, 20);

        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH);
        CHECK_MASK(0, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
    }
}
#endif //TEST_FORCE

#ifdef TEST_FORCE_WITH_IRANGE_ICLAMP
// Test the Force routines with measIRange and IClamps. 
TEST(ForceWithIRangeIClamp)
{
    printf("Start! TEST(Force with IRange and IClamp)\n");
    
    double const iranges[] =   {5e-6, 25e-6, 250e-6, 2.5e-3, 25e-3};
    const char* pinGroups[] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};

    for (int gangIdx = 0; gangIdx < sizeof(pinGroups)/sizeof(pinGroups[0]); ++gangIdx)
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
        VI.ForceV(pins, 0, 20);
    }
}
#endif //TEST_FORCE_WITH_IRANGE_ICLAMP

#ifdef TEST_ICLAMP
// IClamp test of routines
TEST(IClamp)
{
    printf("Start! TEST(IClamp)\n");

    enum { gangSize = 4 };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    const double measIRange[] = {1.0, 0.5, 0.025, 0.0025, 0.00025, 0.000025, 0.000005};
    const double forceVRange[] = {2.5, 6.0, 20.0, 20.0, 20.0, 20.0, 20.0};
    const double clampIMin[] = {-0.1, -0.1, -0.025, -0.0025, -0.00025, -0.000025, -0.000005};
    
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        CHECK( pins.Valid() );

        double biggestValuePosClamp(1.0 * gangMultiplier);
        double biggestValueNegClamp(-0.1 * gangMultiplier);
        double smallestValuePosClamp(500.0e-7 * gangMultiplier);
        double smallestValueNegClamp(-smallestValuePosClamp);
            
        // Clamp range check
        for (int i=0; i<(sizeof(measIRange)/sizeof(measIRange[0])); ++i )
        {
            double irange = (measIRange[i] > MAX_I_FV2) ? (measIRange[i] * gangMultiplier) : measIRange[i];
            double range_min_clamp_pos = (measIRange[i] > MAX_I_FV2) ? (0.1 * measIRange[i] * gangMultiplier) : 0.1 * measIRange[i];
            double range_max_clamp_pos = (measIRange[i] > MAX_I_FV2) ? (measIRange[i] * gangMultiplier) : measIRange[i];
            double range_min_clamp_neg = -range_max_clamp_pos;
            double range_max_clamp_neg = -range_min_clamp_pos;
            if(biggestValueNegClamp > range_min_clamp_neg)
            {
                range_min_clamp_neg = biggestValueNegClamp;
            }
            
            // set the current range
            VI.SetMeasureIRange(pins, irange);
            
            // test smallest clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, smallestValuePosClamp, smallestValueNegClamp));
                
            //test 50% biggest clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, 0.5 * biggestValuePosClamp, 0.5* biggestValueNegClamp));
            
            // test biggest clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, biggestValuePosClamp, biggestValueNegClamp));
            
            // test min range clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, range_min_clamp_pos, range_max_clamp_neg));
            
            // test 50% range pos clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, 0.5 * range_max_clamp_pos, range_min_clamp_neg));
            
            // test 50% range neg clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, 0.5 * range_max_clamp_pos, range_min_clamp_neg));
            
            // test max range clamp
            CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, range_max_clamp_pos, range_min_clamp_neg));
            
            // Do the same using the Force command
            // test smallest clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], smallestValuePosClamp, smallestValueNegClamp));
                
            //test 50% biggest clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], 0.5 * biggestValuePosClamp, 0.5* biggestValueNegClamp));
            
            // test biggest clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], biggestValuePosClamp, biggestValueNegClamp));
            
            // test min range clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], range_min_clamp_pos, range_max_clamp_neg));
            
            // test 50% range pos clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], 0.5 * range_max_clamp_pos, range_min_clamp_neg));
            
            // test 50% range neg clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], range_max_clamp_pos, 0.5 * range_min_clamp_neg));
            
            // test max range clamp
            CHECK_EQUAL(UTL_VOID, VI.Force(pins, VI_FORCE_V, 0, forceVRange[i], range_max_clamp_pos, range_min_clamp_neg));
        }
    }
}
#endif //TEST_ICLAMP

#ifdef TEST_VFVM_CPU_TRIGGER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMCpuTrigger)
{
    printf("Start! TEST(VFVMCpuTrigger)\n");

    enum { vforceSize = 7, measMethodSize = 2, gangSize = 5, accModeSize = 2 };
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 12.0, 3.1, 1.0, 12.0 };
    double vfRanges[vforceSize] =       { 2.5, 2.5, 6.0, 20.0, 6.0, 2.5, 20.0 };
    double vmRanges[vforceSize] =       {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 };
    double vmRangesChange[vforceSize] = { 10.0, 20.0, 20.0, 10.0, 10.0,  6.0, 10.0 };
    double vmRangesChange_NEG[vforceSize] = { -2.5, -2.5, -2.5, 11.0, -2.5, -2.5, 11.0 };
    double iClampsMax[vforceSize] =     { 1.000, 1.000, 0.500, 0.025, 0.500, 1.000, 0.025};
    double iClampsMin[vforceSize] =     { -0.100, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025 };
    VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[vforceSize] =       { 1, 1, 4, 4, 4, 1, 4 };
    int measSamplesChange[vforceSize] = { 1, 1, 6, 6, 6, 1, 6 };

    double vmRangesExp[accModeSize][vforceSize] =  
        {{ 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 },
         {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 }};
    double vmRangesChangeExp[accModeSize][vforceSize] =  
        {{ 10.0, 20.0, 20.0, 10.0, 10.0, 10.0, 10.0 },
         { 20.0, 20.0, 20.0, 20.0, 20.0, 6.0, 20.0 }};

    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {2000.0, 8.0, 4.0, 2.0, 1.0};

    VI_ACCURACY_MODE accModes[accModeSize] = { VI_ACCURACY_LOW, VI_ACCURACY_HIGH };

    const unsigned int exp_PVM_SETTLING_DELAY[vforceSize] = { PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE, 
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE };

    const unsigned int exp_DPS_SETTLING_DELAY[vforceSize] = { DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT | DPS_SETTLING_DELAY_RANGE, 
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT | DPS_SETTLING_DELAY_RANGE};

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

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
                    VI.ClearMeasurements(pins);

                    VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(MEASURE_BUFFER_CLEAR, UnsignedResults);

                    // start measure
                    VI.StartMeasure(
                        pins,
                        VI_MEASURE_V,
                        measModes[forceIdx],
                        vmRanges[forceIdx],
                        measSamples[forceIdx],
                        UTL_VOID);
                    CHECK_EQUAL(vfRanges[forceIdx],                 VI.GetForceVRange(pins));
                    CHECK_EQUAL(false,                              VI.Wait(pins));
                    CHECK_EQUAL(VI_MEASURE_V,                       VI.GetMeasureType(pins));
                    CHECK_EQUAL(measModes[forceIdx],                VI.GetMeasureMode(pins));
                    CHECK_EQUAL(vmRangesExp[accModeIdx][forceIdx],  VI.GetMeasureVRange(pins));
                    CHECK_EQUAL(measSamples[forceIdx],              VI.GetMeasureSamples(pins));
                    CHECK_EQUAL(MEAS_DELAY_DPS(1),                  VI.GetMeasureDelay(pins));
                    CHECK_EQUAL(1,                                  VI.GetSamplesAverageCount(pins));

                    //Check HW registers
                    if(VI_ACCURACY_HIGH == accMode)
                    {
                        if (1 < measSamples[forceIdx])
                        {
                            CHECK_CLOSE((MEAS_DELAY_PVM(1) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);
                        }
                        CHECK_EQUAL(
                                exp_PVM_SETTLING_DELAY[forceIdx],
                                RegRead(pins, PVM_SETTLING_DELAY));
                    }
                    else
                    {
                        if (1 < measSamples[forceIdx])
                        {
                            CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                        }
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
                        FloatM1D M1DResults;
                        VI.ReadMeasureAverage(pins, M1DResults, utlVoidM1D);
                        CHECK_CLOSE(expectedVal, M1DResults, resolutionVal);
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

                    VI.ClearMeasurements(pins);
                    // start auto measure
                    VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
                    CHECK_EQUAL(false, VI.Wait(pins));

                    // read measure
                    if(VI_MEASURE_AVERAGE == measModes[forceIdx])
                    {
                        FloatM1D M1DResults;
                        VI.ReadMeasureAverage(pins, M1DResults, utlVoidM1D);
                        CHECK_CLOSE(expectedVal, M1DResults , resolutionVal);
                    }
                    else
                    {
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                        VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
                        CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
                    }

                    // start auto measure
                    if((0 == gangIdx) && (VI_MEASURE_AVERAGE == measModes[forceIdx]))
                    {
                        VI.ClearMeasurements(pins);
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
                    if(VI_MEASURE_AVERAGE == measModes[forceIdx])
                    {
                        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                        FloatM1D M1DResults;
                        VI.MeasureVAverage(pins, M1DResults, utlVoidM1D);
                        CHECK_CLOSE(expectedVal, M1DResults, resolutionVal);
                    }
                    else
                    {
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                        FloatM2D M2DResults;
                        VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
                        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
                    }
                }
            }
        }
        VI.SetAccuracy(pins, VI_ACCURACY_LOW); //Restore to default setting
        VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
    }
}
#endif // TEST_VFVM_CPU_TRIGGER

#ifdef TEST_VFIM_CPU_TRIGGER
// Test the Measure Routines: force voltage and measure current with CPU trigger
TEST(VFIMCpuTrigger)
{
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
    const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0 ,1};

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);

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
                double const resolution(isSim() ? 1e-9 : (expectedVal * 0.1)); // 10% of expected value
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
                            UTL_VOID);
                        CHECK_EQUAL(false, VI.Wait(pins));
                        CHECK_EQUAL(VI_MEASURE_I,           VI.GetMeasureType(pins));
                        CHECK_EQUAL(measModes[modeIdx],     VI.GetMeasureMode(pins));
                        CHECK_EQUAL(imRange,                VI.GetMeasureIRange(pins));
                        CHECK_EQUAL(measSamples[sampleIdx], VI.GetMeasureSamples(pins));
                        CHECK_EQUAL(MEAS_DELAY_DPS(1),      VI.GetMeasureDelay(pins));
                        CHECK_EQUAL(1,                      VI.GetSamplesAverageCount(pins));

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
                            VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
                            CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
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
                            VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
                            CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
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
        VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
    }
}
#endif // TEST_VFIM_CPU_TRIGGER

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
    
    IFIM_CONFIG vectors[] = {
        {"pinGroupQ2G1",2.5,-1,"pinGroupAll1",2.5,1.0, 8, 2.5, {-0.1, -0.35, -0.6}}, //Q4hi
        {"pinGroupQ2G1",8,-0.2,"pinGroupAll1",6.0,0.5, 8, 3.0, {-0.01, -0.05, -0.1}},//Q4Lo
        {"pinGroupQ2G1",-2.5,0.2,"pinGroupAll1",-2.5,-0.1, 8, -0.4, {0.01, 0.025, 0.05}},//Q2
        {"pinGroupQ2G2",2.5,-2,"pinGroupGangBy4",2.5,4.0, 2, 2.5, {-0.2, -1.00, -2.0}}, //Q4hi
        {"pinGroupQ2G2",8,-0.4,"pinGroupGangBy4",6.0,2.0, 2, 3.2, {-0.02, -0.10, -0.4}},//Q4Lo
        {"pinGroupQ2G2",-2.5,0.4,"pinGroupGangBy4",-2.5,-0.4, 2, -0.4, {0.02, 0.05, 0.2}},//Q2
        {"pinGroupQ2G4",2.5,-4,"pinGroupGangBy4",2.5,4.0, 1, 2.5, {-0.4, -1.40, -2.4}}, //Q4hi
        {"pinGroupQ2G4",8,-0.8,"pinGroupGangBy4",6.0,2.0, 1, 1.6, {-0.04, -0.20, -0.4}},//Q4Lo
        {"pinGroupQ2G4",-2.5,0.8,"pinGroupGangBy4",-2.5,-0.4, 1, -0.4, {0.04, 0.10, 0.20}},//Q2
    };

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2};
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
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

        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution(isSim() ? 1e-9 : (fabs(expectedIwithoutPcl) * 0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV);

        TIME.Wait(0.1); //Wait for 0.1 sec

        VI.ClearMeasurements(pinsDps);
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

        for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx)
        {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) 
            {
                double const iForce(vectors[vectorIdx].forceI[forceIdx]);
                double const ifRange(vectors[vectorIdx].configIPcl);
                double const imRange(ifRange);
                // Clamp/Force setup
                VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
                CHECK_EQUAL(ifRange, VI.GetForceIRange(pinsPcl));
                CHECK_EQUAL(imRange, VI.GetMeasureIRange(pinsPcl));
                double const expectedVal(isSim() ? 0.0 : iForce);
                double const resolution((expectedVal>0) ? (expectedVal * 0.1) : (expectedVal * -0.1)); // 10% of expected value
                
                CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsPcl));
                CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinsDps));

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) 
                {
                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
                    {
                        VI.ClearMeasurements(pinsPcl);
                        // start measure
                        VI.StartMeasure(
                            pinsPcl,
                            VI_MEASURE_I,
                            measModes[modeIdx],
                            imRange,
                            measSamples[sampleIdx],
                            UTL_VOID);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));
                        CHECK_EQUAL(VI_MEASURE_I,           VI.GetMeasureType(pinsPcl));
                        CHECK_EQUAL(measModes[modeIdx],     VI.GetMeasureMode(pinsPcl));
                        CHECK_EQUAL(imRange,                VI.GetMeasureIRange(pinsPcl));
                        CHECK_EQUAL(measSamples[sampleIdx], VI.GetMeasureSamples(pinsPcl));
                        CHECK_EQUAL(MEAS_DELAY_PCL(1),      VI.GetMeasureDelay(pinsPcl)); 
                        CHECK_EQUAL(1,                      VI.GetSamplesAverageCount(pinsPcl));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            FloatM1D M1DResults;
                            VI.ReadMeasureAverage(pinsPcl, M1DResults, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, M1DResults, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureCount(pinsPcl, UnsignedResults,  utlVoidM1D);
                            CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults, resolution);
                        }

                        //Check current on dps
                        VI.ClearMeasurements(pinsDps);
                        VI.StartMeasure(pinsDps, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                        CHECK_EQUAL(false, VI.Wait(pinsDps));

                        // read measure
                        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(pinsDps, M2DResults, utlVoidM2D);
                        double const expectedI(isSim() ? 0.0 : expectedIwithoutPcl - iForce);
                        double const resolution(isSim() ? 1e-9 : (fabs(expectedI) * 0.1)); // 10% of expected value
                        CHECK_CLOSE(expectedI, M2DResults, resolution);

                        VI.ClearMeasurements(pinsPcl);
                        // start auto measure
                        VI.StartMeasure(pinsPcl, VI_MEASURE_I, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            FloatM1D M1DResults;
                            VI.ReadMeasureAverage(pinsPcl, M1DResults,  utlVoidM1D);
                            CHECK_CLOSE(expectedVal, M1DResults , resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            VI.ReadMeasureCount(pinsPcl, UnsignedResults,  utlVoidM1D);
                            CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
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
                            FloatM1D M1DResults;
                            VI.MeasureIAverage(pinsPcl, M1DResults, utlVoidM1D);
                            CHECK_CLOSE(expectedVal, M1DResults, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.MeasureISamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedVal, M2DResults , resolution);
                        }
                    }
                }
            }
        }
        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
    }
}
#endif //TEST_IFIM_CPU_TRIGGER

#ifdef TEST_IFVM_CPU_TRIGGER
// Test the Measure Routines: force current and measure voltage with CPU trigger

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

    IFVM_CONFIG vectors[] = {
        {"pinGroupQ2G1",2.5,-1,"pinGroupAll1",2.5,1.0, 8, 2.5, {-0.1, -0.35, -0.6}, {10.0,10.0,10.0}, {0.0, 0.15, 0.55}}, //Q4hi
        {"pinGroupQ2G1",8,-0.2,"pinGroupAll1",6.0,0.5, 8, 3.0, {-0.01, -0.05, -0.1}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pinGroupQ2G1",-2.5,0.2,"pinGroupAll1",-2.5,-0.1, 8, -0.4, {0.01, 0.025, 0.05}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pinGroupQ2G2",2.5,-2,"pinGroupGangBy4",2.5,4.0, 2, 2.5, {-0.2, -1.00, -2.0}, {10.0,10.0,10.0}, {0.0, 0.13, 0.28}}, //Q4hi
        {"pinGroupQ2G2",8,-0.4,"pinGroupGangBy4",6.0,2.0, 2, 3.2, {-0.02, -0.10, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pinGroupQ2G2",-2.5,0.4,"pinGroupGangBy4",-2.5,-0.4, 2, -0.4, {0.02, 0.05, 0.2}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
        {"pinGroupQ2G4",2.5,-4,"pinGroupGangBy4",2.5,4.0, 1, 2.5, {-0.4, -1.40, -1.6}, {10.0,10.0,10.0}, {0.0, 0.08, 0.02}}, //Q4hi
        {"pinGroupQ2G4",8,-0.8,"pinGroupGangBy4",6.0,2.0, 1, 1.6, {-0.04, -0.20, -0.4}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q4Lo
        {"pinGroupQ2G4",-2.5,0.8,"pinGroupGangBy4",-2.5,-0.4, 1, -0.4, {0.04, 0.10, 0.20}, {10.0,10.0,10.0}, {0.0, 0.0, 0.0}},//Q2
    };

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };

    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    
    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    for (int vectorIdx = 0; vectorIdx < (sizeof(vectors)/sizeof(vectors[0])); ++vectorIdx) 
    {
        PinML const pinsPcl(vectors[vectorIdx].pinPcl);
        PinML const pinsDps(vectors[vectorIdx].pinDps);

        FloatM1D utlVoidM1D(pinsPcl.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pinsPcl.GetNumPins());
        utlVoidM2D = UTL_VOID;
        FloatM FloatMResults;
        UnsignedM1D UnsignedResults;

        VI.SetConfigIndependent(pinsDps);
        VI.SetConfigIndependent(pinsPcl);
        
        VI.SetConfig(pinsPcl, vectors[vectorIdx].configVPcl, vectors[vectorIdx].configIPcl);
        VI.SetConfig(pinsDps, vectors[vectorIdx].configVDps, vectors[vectorIdx].configIDps);
        VI.SetAccuracy(pinsDps+pinsPcl, VI_ACCURACY_LOW);

        VI.Connect(pinsDps, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
        VI.Gate(pinsDps, VI_GATE_ON);

        VI.InitializeMeasure(pinsDps);

        double const expectedIwithoutPcl(isSim() ? 0.0 : vectors[vectorIdx].forceV/vectors[vectorIdx].resistorVal);
        double const resolution(isSim() ? 1e-9 : (fabs(expectedIwithoutPcl) * 0.1)); // 10% of expected value
        
        VI.ForceV(pinsDps, vectors[vectorIdx].forceV);

        TIME.Wait(0.1); //Wait for 0.1 sec

        VI.ClearMeasurements(pinsDps);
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
                        VI.ClearMeasurements(pinsPcl);
                        // start measure
                        VI.StartMeasure(
                            pinsPcl,
                            VI_MEASURE_V,
                            measModes[modeIdx],
                            vectors[vectorIdx].vmRanges[forceIdx],
                            measSamples[sampleIdx],
                            UTL_VOID);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));
                        CHECK_EQUAL(VI_MEASURE_V,                           VI.GetMeasureType(pinsPcl));
                        CHECK_EQUAL(measModes[modeIdx],                     VI.GetMeasureMode(pinsPcl));
                        CHECK_EQUAL(vectors[vectorIdx].vmRanges[forceIdx],  VI.GetMeasureVRange(pinsPcl));
                        CHECK_EQUAL(measSamples[sampleIdx],                 VI.GetMeasureSamples(pinsPcl));
                        CHECK_EQUAL(MEAS_DELAY_DPS(1),                      VI.GetMeasureDelay(pinsPcl));
                        CHECK_EQUAL(1,                                      VI.GetSamplesAverageCount(pinsPcl));
                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            FloatM1D M1DResults;
                            VI.ReadMeasureAverage(pinsPcl, M1DResults, utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, M1DResults, resolution);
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

                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            FloatM1D M1DResults;
                            VI.ReadMeasureAverage(pinsDps, M1DResults, utlVoidM1D);
                            CHECK_CLOSE(expectedValDps, M1DResults, resolution);
                        }
                        else 
                        {
                            // read measure on DPS
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps));
                            FloatM2D M2DResultsMv;
                            VI.ReadMeasureSamples(pinsDps, M2DResultsMv, utlVoidM2D);
                            CHECK_CLOSE(expectedValDps, M2DResultsMv, resolution);
                        }

                        VI.ClearMeasurements(pinsPcl);
                        // start auto measure
                        VI.StartMeasure(pinsPcl, VI_MEASURE_V, measModes[modeIdx]);
                        CHECK_EQUAL(false, VI.Wait(pinsPcl));

                        // read measure
                        if (measModes[modeIdx] == VI_MEASURE_AVERAGE) 
                        {
                            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsPcl));
                            FloatM1D M1DResults;
                            VI.ReadMeasureAverage(pinsPcl, M1DResults,  utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, M1DResults , resolution);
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
                            FloatM1D M1DResults;
                            VI.MeasureVAverage(pinsPcl, M1DResults, utlVoidM1D);
                            CHECK_CLOSE(expectedValPcl, M1DResults, resolution);
                        }
                        else 
                        {
                            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsPcl));
                            FloatM2D M2DResults;
                            VI.MeasureVSamples(pinsPcl, M2DResults, utlVoidM2D);
                            CHECK_CLOSE(expectedValPcl, M2DResults , resolution);
                        }
                    }
                }
            }
        }
        double const iForce(vectors[vectorIdx].forceI[0]);
        double const ifRange(vectors[vectorIdx].configIPcl);
        VI.Force(pinsPcl, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        VI.Gate(pinsPcl, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsPcl);
        VI.ConnectDZ(pinsPcl, VI_MODE_REMOTE);
        
        VI.Gate(pinsDps, VI_GATE_OFF_HIZ); 
        VI.Disconnect(pinsDps);
        VI.ConnectDZ(pinsDps, VI_MODE_REMOTE);
    }
}
#endif // TEST_IFVM_CPU_TRIGGER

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
    
    const char* pinGroups[] = {"pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4"};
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
        VI.Disconnect(pins);
    }
}
#endif //TEST_IF_RANGE_CHANGE

#ifdef TEST_WAVEFORM
// Test the Measure routines
TEST(Waveform)
{
    printf("Start! TEST(Waveform)\n");

    enum { gangSize = 5 };
    const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    const char* pinNames[gangSize] = {"pin7", "pin9", "pin11", "pin13", "pin_q1_fv0_g16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {3920.0, 8.0, 4.0, 2.0, 1.0};

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        PinM const pin(pinNames[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);
        unsigned int freeMemPosition=0;

        VI.DeleteAllWaveforms();
        // all waveforms deleted so freeMemPosition starts at 0
        freeMemPosition = 0;

        // Test Sine waveform
        {
            FloatM amplitudeM;
            amplitudeM[SITE_1] = 2.3;
            amplitudeM[SITE_2] = 2.6;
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
        std::set<std::string> setOfOutputWaveformName;
	std::set<std::string> setOfWaveformName;
	for(int i = 0; i < 3; i++)
	{
		setOfOutputWaveformName.insert(std::string(outputWaveformNames[i]));
		setOfWaveformName.insert(waveformNames[i]);
	}
	CHECK(setOfWaveformName == setOfOutputWaveformName);
        VI.DeleteAllWaveforms();
        // all waveforms deleted so freeMemPosition starts at 0
        freeMemPosition = 0;
    }
}
#endif // TEST_WAVEFORM

#ifdef TEST_COMPENSATION
struct FORCE_MODE {
    double          forceV;         /**< force voltage range            */
    double          measureI;       /**< measure current range          */
};
// Test the Measure routines
TEST(Compensation)
{
    printf("Start! TEST(Compensation)\n");

    enum { gangSize = 4 };
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    FORCE_MODE forceMode[] = 
    {
        {MAX_V_FV0, MAX_I_FV0}, //FV0
        {MAX_V_FV1, MAX_I_FV1}, //FV1
        {MAX_V_FV2, MAX_I_FV2}, //FV2
        {MAX_V_FV2, MAX_I_FV3}, //FV3
        {MAX_V_FV2, MAX_I_FV4}, //FV4
        {MAX_V_FV2, MAX_I_FV5}, //FV5
        {MAX_V_FV2, MAX_I_FV6}, //FV6
    };
    double cLoadValues[] = { 0, 10e-9, 100e-9, 500e-9, 1.0e-6, 10.0e-6 };
    VI_COMPENSATION_TYPE compTypes[] = {VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_RISE_TIME};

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
            // 1A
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
        else
        {
            // 25mA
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
            // 1A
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
        else
        {
            // 25mA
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
            // 1A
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
        else
        {
            // 25mA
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
            // 1A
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
        else
        {
            // 25mA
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
        //do a loop through all parameters
        for (int forceModeIndex=0; forceModeIndex < (sizeof(forceMode)/sizeof(forceMode[0])); ++forceModeIndex)
        {
            VI.InitializeMeasure(pins);
            VI.ForceV(pins, 0, forceMode[forceModeIndex].forceV);
            VI.SetMeasureIRange(pins, forceMode[forceModeIndex].measureI);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            for (int cLoadValueIndex=0; cLoadValueIndex < (sizeof(cLoadValues)/sizeof(cLoadValues[0])); ++cLoadValueIndex)
            {
                for (int compTypeIndex=0; compTypeIndex < (sizeof(compTypes)/sizeof(compTypes[0])); ++compTypeIndex)
                {
                    VI.SetBandwidthV(pins, compTypes[compTypeIndex], cLoadValues[cLoadValueIndex]);
                    
                    unsigned int gm(2);
                    unsigned int cf(1);
                    unsigned int cc3(0), cc2(0), cc1(0);
                    
                    if (0==forceModeIndex) // 1A range
                    {
                        gm=1;
                    }
                    if ((0!=gangIdx) && ((1==forceModeIndex) ||(2==forceModeIndex))) // if channel is ganged and 25mA or 500mA
                    {
                        gm=1;
                    }
                    
                    if (forceModeIndex > 3)
                    {
                        cc3 = 1; cc2 = 1; cc1 = 1;
                        if ( cLoadValues[cLoadValueIndex] <= 1e-9)
                        {
                            cf = (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex]) ? 2 : 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 50e-9)
                        {
                            cf = (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex]) ? 3 : 2;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 2.9e-6)
                        {
                            cf = (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex]) ? 4 : 3;
                        }
                        else
                        {
                            cf = 5;
                        }
                    }
                    else if (0 == forceModeIndex) // 1A
                    {
                        if ( cLoadValues[cLoadValueIndex] <= 50e-9)
                        {
                            if (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex])
                            {
                                cc1 = 1;
                            }
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 138e-9)
                        {
                            cf=2;
                            cc1 = 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 630e-9)
                        {
                            cf=3;
                            cc1 = 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 2.9e-6)
                        {
                            cf = 4;
                            cc1 = 1;
                            if (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex])
                            {
                                cc2 = 1;
                            }
                        }
                        else
                        {
                            cf = 5;
                            cc1 = 1;
                            cc2 = 1;
                            if (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex])
                            {
                                cc3 = 1;
                            }
                        }
                    }
                    else // 2.5 mA, 25 mA, 500 mA
                    {
                        if ( cLoadValues[cLoadValueIndex] <= 50e-9)
                        {
                            cf = 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 138e-9)
                        {
                            cf = 2;
                            cc1 = 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 630e-9)
                        {
                            cf = 3;
                            cc1 = 1;
                        }
                        else if ( cLoadValues[cLoadValueIndex] <= 2.9e-6)
                        {
                            cf = 4;
                            cc1 = 1;
                        }
                        else //if ( cLoadValues[cLoadValueIndex] > 2.9e-6)
                        {
                            cf = 5;
                            cc1 = 1;
                            cc2 = 1;
                        }
                        if (VI_COMP_MIN_OVERSHOOT == compTypes[compTypeIndex])
                        {
                            cc1 = 1;
                            if ( cLoadValues[cLoadValueIndex] > 630e-9)
                            {
                                cc2 = 1;
                            }
                            if ( cLoadValues[cLoadValueIndex] > 2.9e-6)
                            {
                                cc3 = 1;
                            }
                        }
                    }
                    
                    unsigned int expCOMP_REG2 = AD5560_COMP_REG2_MC | 
                                                (gm << AD5560_COMP_REG2_GM_OFFSET) |
                                                (cf << AD5560_COMP_REG2_CF_OFFSET) |
                                                (cc3 << AD5560_COMP_REG2_CC3_OFFSET) |
                                                (cc2 << AD5560_COMP_REG2_CC2_OFFSET) |
                                                (cc1 << AD5560_COMP_REG2_CC1_OFFSET);
                    
                    CHECK_EQUAL(AD5560_COMP_REG1_SAFEMODE, RegRead(pins, AD5560_COMP_REG1));
                    CHECK_EQUAL(expCOMP_REG2, (RegRead(pins, AD5560_COMP_REG2) /*& 0xFF8F*/));
                    CHECK_MASK((7 << AD5560_DPS_REG2_SR_OFFSET), RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SR);
                }
            }
        }
    }
}
#endif //TEST_COMPENSATION

#ifdef TEST_MISCELLANEOUS
// Test the miscellaneous routines
TEST(Miscellaneous)
{
    printf("Start! TEST(Miscellaneous)\n");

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

        VI.SetRailsV(pins, MAX_VOLTAGE-1, MIN_VOLTAGE+1);

        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    }
}
#endif //TEST_MISCELLANEOUS

#ifdef TEST_WAVEFORM_WITH_SCOPE
// Use scope to look at waveforms since the external trigger is not supported yet
TEST(WaveformWithScope)
{
    printf("Start! TEST(WaveformWithScope)\n");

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
            double const freq(1000);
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
            double sampleDelay(1/(freq*samples));
            CHECK_CLOSE((sampleDelay / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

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
            double sampleRate(100.0);
            VI.SetWaveformSampleRate("RampWaveform", sampleRate);
            CHECK_EQUAL(sampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
            VI.SelectWaveform("RampWaveform", pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Check waveform registers
            CHECK_MASK(1, RegRead(pins, WAVE_CONFIG), WAVE_CONFIG_LOOPCOUNT);
            double sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

            VI.StopWaveform(pins);

            VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClampMax, iClampMin);
            TIME.Wait(0.001);

            VI.DeleteWaveform("RampWaveform");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }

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
            double sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

            VI.StopWaveform(pins);

            VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClampMax, iClampMin);

            VI.DeleteWaveform("TriangleWaveform");

            VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(pins);
        }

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
            double sampleDelay(1/sampleRate);
            CHECK_CLOSE((sampleDelay / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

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

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    Sites saved_sites = ActiveSites;
    int gangIdx = 3;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites (*siter);
        PinML const pins("pin13");
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);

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
                double const resolution(isSim() ? 1e-9 : expectedVal * 0.1); // 10% of expected value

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
                            UTL_VOID);
                        CHECK_EQUAL(false, VI.Wait(pins));
                        CHECK_EQUAL(VI_MEASURE_I,                           VI.GetMeasureType(pins));
                        CHECK_EQUAL(measModes[modeIdx],                     VI.GetMeasureMode(pins));
                        CHECK_EQUAL(imRange,                                VI.GetMeasureIRange(pins));
                        CHECK_EQUAL(measSamples[sampleIdx],                 VI.GetMeasureSamples(pins));
                        CHECK_EQUAL(MEAS_DELAY_DPS(1),                      VI.GetMeasureDelay(pins));
                        CHECK_EQUAL(1,                                      VI.GetSamplesAverageCount(pins));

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
    enum { DPS=0, PVM, PCL, NUM_TYPES };

    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const measureDelay[] = {5.13e-6, 1e-5, 1e-4, 1e-3, 1, 85.8993};
    unsigned int const measureSamples[] = {1, 10, 100, 1000, 1023, 1024};
    unsigned int const samplesAverageCount[] = {1, 2, 4, 32, 256, 512, 1024, 32768};
    unsigned int const expSamplesAverageCount[] = {0, 1, 2, 5, 8, 9, 10, 15};
    
    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        unsigned int gangMultiplier(gangMultipliers[gangIdx]);
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );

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

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 5e-6, gangMultiplier * 100e-3, gangMultiplier * -100e-3, UTL_VOID);

        VI.SetSamplesAverageCount(pins, 16);
        VI.SetMeasureSamples(pins, 2);
        for (int iMeasureDelay=0; iMeasureDelay < (sizeof(measureDelay)/sizeof(measureDelay[0])); ++iMeasureDelay)
        {
            if (MEAS_DELAY_DPS(16)<measureDelay[iMeasureDelay])
            {
                VI.SetMeasureDelay(pins, measureDelay[iMeasureDelay]);
                IntM1D regEventTimer = RegRead(pins, EVENT_TIMER);
                CHECK_EQUAL(measureDelay[iMeasureDelay], VI.GetMeasureDelay(pins));
                CHECK_EQUAL(regEventTimer, RegRead(pins, EVENT_TIMER));
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                CHECK_CLOSE((measureDelay[iMeasureDelay] / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);
            }
            else
            {
                //Pass UTL_VOID so automatic delay time
                FloatM delay(UTL_VOID);
                VI.SetMeasureDelay(pins, delay);
                IntM1D regEventTimer = RegRead(pins, EVENT_TIMER);
                CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                CHECK_EQUAL(regEventTimer, RegRead(pins, EVENT_TIMER));
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                CHECK_CLOSE((MEAS_DELAY_DPS(16) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);
            }
        }
            
        for (int iMeasureSamples=0; iMeasureSamples < (sizeof(measureSamples)/sizeof(measureSamples[0])); ++iMeasureSamples)
        {
            VI.SetMeasureSamples(pins, measureSamples[iMeasureSamples]);
            CHECK_EQUAL(measureSamples[iMeasureSamples], VI.GetMeasureSamples(pins));
            CHECK_MASK(measureSamples[iMeasureSamples]<<GATE_EVENT_CONFIG_M_CNT_OFFSET, RegRead(pins, GATE_EVENT_CONFIG), GATE_EVENT_CONFIG_M_CNT);

            VI.ClearMeasurements(pins);
            
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            if (1 < measureSamples[iMeasureSamples])
            {
                CHECK_EQUAL(measureSamples[iMeasureSamples] << GATE_EVENT_CONFIG_M_CNT_OFFSET, RegRead(pins, GATE_EVENT_CONFIG));
                CHECK_MASK(MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_DPS_ENABLE, 
                        RegRead(pins, MEASURE_EVENTS_CONFIG), MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_DPS_ENABLE);
            }
            VI.Wait(pins);
            VI.ReadMeasureCount(pins, numMeasurements, utlVoidM1D);
            CHECK_EQUAL(measureSamples[iMeasureSamples], numMeasurements);
        }

        for (int iMeasureType=0; iMeasureType<NUM_TYPES; ++iMeasureType)
        {
            VI_MEASURE_TYPE measureType(VI_MEASURE_V);
            switch (iMeasureType)
            {
                case DPS:
                    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
                    measureType  = VI_MEASURE_V;
                    VI.ForceV(pins, 0, 20);
                    break;
                case PVM:
                    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
                    measureType  = VI_MEASURE_V;
                    VI.ForceV(pins, 0, 20);
                    break;
                case PCL:
                    measureType  = VI_MEASURE_I;
                    VI.ForceI(pins, (gangMultiplier * -0.01), (gangMultiplier * -0.20));
                    break;
            }
            for (int iSamplesAverageCount=0; iSamplesAverageCount < (sizeof(samplesAverageCount)/sizeof(samplesAverageCount[0])); ++iSamplesAverageCount)
            {
                UTL::IntM1D startRegDps = RegRead(pins, DPS_MEASURE_CONFIG);
                UTL::IntM1D startRegPvm = RegRead(pins, PVM_MEASURE_CONFIG);
                UTL::IntM1D startRegPcl = RegRead(pins, PCL_MEASURE_CONFIG);
                
                VI.SetSamplesAverageCount(pins, samplesAverageCount[iSamplesAverageCount]);

                CHECK_EQUAL(samplesAverageCount[iSamplesAverageCount], VI.GetSamplesAverageCount(pins));
                switch (iMeasureType)
                {
                    case DPS:
                        CHECK_EQUAL(startRegDps, RegRead(pins, DPS_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPcl, RegRead(pins, PCL_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPvm, RegRead(pins, PVM_MEASURE_CONFIG));
                        break;
                    case PVM:
                        CHECK_EQUAL(startRegDps, RegRead(pins, DPS_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPcl, RegRead(pins, PCL_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPvm, RegRead(pins, PVM_MEASURE_CONFIG));
                        break;
                    case PCL:
                        CHECK_EQUAL(startRegDps, RegRead(pins, DPS_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPcl, RegRead(pins, PCL_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPvm, RegRead(pins, PVM_MEASURE_CONFIG));
                        break;
                }
                
                VI.StartMeasure(pins, measureType, VI_MEASURE_SAMPLES);

                CHECK_EQUAL(samplesAverageCount[iSamplesAverageCount], VI.GetSamplesAverageCount(pins));
                switch (iMeasureType)
                {
                    case DPS:
                        CHECK_MASK(expSamplesAverageCount[iSamplesAverageCount] << DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET, RegRead(pins, DPS_MEASURE_CONFIG), DPS_MEASURE_CONFIG_AVG_COUNT);
                        CHECK_EQUAL(startRegPcl, RegRead(pins, PCL_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPvm, RegRead(pins, PVM_MEASURE_CONFIG));
                        break;
                    case PVM:
                        CHECK_MASK(expSamplesAverageCount[iSamplesAverageCount] << PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET, RegRead(pins, PVM_MEASURE_CONFIG), PVM_MEASURE_CONFIG_AVG_COUNT);
                        CHECK_EQUAL(startRegDps, RegRead(pins, DPS_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPcl, RegRead(pins, PCL_MEASURE_CONFIG));
                        break;
                    case PCL:
                        CHECK_MASK(expSamplesAverageCount[iSamplesAverageCount] << PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET, RegRead(pins, PCL_MEASURE_CONFIG), PCL_MEASURE_CONFIG_AVG_COUNT);
                        CHECK_EQUAL(startRegDps, RegRead(pins, DPS_MEASURE_CONFIG));
                        CHECK_EQUAL(startRegPvm, RegRead(pins, PVM_MEASURE_CONFIG));
                        break;
                }
            }
            VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        }
        
        if(1 < pins.GetNumPins())
        {
            FloatM2D resultsSamples(pins.GetNumPins());
            
            // no error, mixing average counts
            VI.SetSamplesAverageCount(pins, 8);
            VI.SetSamplesAverageCount(pins[0], 1);
            VI.SetSamplesAverageCount(pins[pins.GetNumPins()-1], 1);
            VI.SetMeasureSamples(pins, 8);
            VI.MeasureVSamples(pins, resultsSamples, 0.0);
            
            // error, mixing singe sample and multi sample
            VI.SetSamplesAverageCount(pins, 8);
            VI.SetMeasureSamples(pins, 8);
            VI.SetMeasureSamples(pins[0], 1);
            VI.MeasureVSamples(pins, resultsSamples, 0.0);
            
            // same applies to mixing with triggers
            // but this cannot be tested in the EUT
        }
        VI.ForceV(pins, 0, 20);
    }
    
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
}
#endif // TEST_MEASURE

#ifdef TEST_MEASURE_DELAY
// Test the Measure routines
TEST(MeasureDelay)
{
    printf("Start! TEST(MeasureDelay)\n");

    enum {gangSize = 5};
    enum { DPS=0, PVM, PCL, NUM_TYPES };

    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const measureDelay[] = {5.13e-6, 1e-5, 1e-4, 1e-3, 1, 85.8993};
    unsigned int const measureSamples[] = {1, 10, 100, 1000, 1023, 1024};
    unsigned int const samplesAverageCount[] = {1, 2, 4, 32, 256, 512, 1024, 32768};
    unsigned int const expSamplesAverageCount[] = {0, 1, 2, 5, 8, 9, 10, 15};
    
    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        unsigned int gangMultiplier(gangMultipliers[gangIdx]);
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        UnsignedM1D numMeasurements;

        VI.SetAccuracy(pins, VI_ACCURACY_LOW);
        
        VI.InitializeMeasure(pins);
        VI.ClearMeasurements(pins);
        VI.ReadMeasureCount(pins, numMeasurements, utlVoidM1D);
        CHECK_EQUAL(0, numMeasurements);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        VI.SetInvalidMeasureValue(pins, 18.5);
        CHECK_EQUAL(18.5, VI.GetInvalidMeasureValue(pins));
        VI.InitializeMeasure(pins);
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 5e-6, gangMultiplier * 100e-3, gangMultiplier * -100e-3, UTL_VOID);

        VI.SetSamplesAverageCount(pins, 16);
        VI.SetMeasureSamples(pins, 2);
        for (int iMeasureDelay=0; iMeasureDelay < (sizeof(measureDelay)/sizeof(measureDelay[0])); ++iMeasureDelay)
        {
            if (MEAS_DELAY_DPS(16)<measureDelay[iMeasureDelay])
            {
                VI.SetMeasureDelay(pins, measureDelay[iMeasureDelay]);
                IntM1D regEventTimer = RegRead(pins, EVENT_TIMER);
                CHECK_EQUAL(measureDelay[iMeasureDelay], VI.GetMeasureDelay(pins));
                CHECK_EQUAL(regEventTimer, RegRead(pins, EVENT_TIMER));
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                CHECK_CLOSE((measureDelay[iMeasureDelay] / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);
            }
            else
            {
                //Pass UTL_VOID so automatic delay time
                FloatM delay(UTL_VOID);
                VI.SetMeasureDelay(pins, delay);
                IntM1D regEventTimer = RegRead(pins, EVENT_TIMER);
                CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                CHECK_EQUAL(regEventTimer, RegRead(pins, EVENT_TIMER));
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                CHECK_CLOSE((MEAS_DELAY_DPS(16) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 20, 10, UTL_VOID, 32);
                CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                CHECK_CLOSE((MEAS_DELAY_DPS(32) / EVENT_TIMER_LSB), RegReadUnsigned(pins, EVENT_TIMER), 1);

                //Set average count back to 16;
                VI.SetSamplesAverageCount(pins, 16);
            }
        }
        VI.ForceV(pins, 0, 20);
    }
    
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
}
#endif // TEST_MEASURE_DELAY

#ifdef TEST_MEASURE_IRANGE_GANG
// Test the Measure ranges in ganged mode. The lowest current ranges should be unganged.
TEST(MeasureIRangeGang)
{
    printf("Start! TEST(MeasureIRangeGang)\n");

    unsigned int const gangMultipliers[] = {1, 2, 4, 8, 16};
    double const measureIRanges[] = { 1.0,  0.5,  0.025,  0.025,  0.0025,  0.00025,  0.000025,  0.000005};
    double const negIClamps[]     = {-0.1, -0.1, -0.025, -0.025, -0.0025, -0.00025, -0.000025, -0.000005};
    
    unsigned int const expI_DPS_REG1[] ={AD5560_DPS_REG1_I_1A, AD5560_DPS_REG1_I_500MA, AD5560_DPS_REG1_I_25MA, AD5560_DPS_REG1_I_25MA, AD5560_DPS_REG1_I_2_5MA, AD5560_DPS_REG1_I_250UA, AD5560_DPS_REG1_I_25UA, AD5560_DPS_REG1_I_5UA};
    
    // test using pinlist
    unsigned int channel(1);
    std::ostringstream newNumber("");
    newNumber << "channel_VI_" << channel;

    PinML pins(newNumber.str().c_str());
    CHECK_EQUAL(true, pins.Valid());
        
    for (int gangIdx = 0; gangIdx < (sizeof(gangMultipliers)/sizeof(gangMultipliers[0])); ++gangIdx)
    {
        unsigned int gangMultiplier = gangMultipliers[gangIdx];
        //do a loop over the configuration ganging modes.
        double configV = 20;
        double configI = 0.025 * gangMultiplier;
        VI.SetConfig(pins, configV, configI);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetClampsI(pins, MAX_I_FV0 * gangMultiplier, MIN_I_FV * gangMultiplier); // Set Clamp on max values
        
        CHECK_EQUAL(configV, VI.GetConfigV(pins));
        CHECK_EQUAL(configI, VI.GetConfigI(pins));

        //Check Slave registers
        PinML slavePins;
        for (unsigned int iSlave=1; iSlave < gangMultiplier; ++iSlave)
        {
            std::ostringstream slaveNumber("");
            slaveNumber << "channel_VI_" << channel + iSlave;

            PinM slavePin(slaveNumber.str().c_str());
            slavePins += slavePin;
            CHECK_EQUAL(true, slavePin.Valid());
            CHECK_EQUAL(true, slavePins.Valid());
        }
        
        // Change currentrange while ganged
        for (int iBackToGanged=0; iBackToGanged < 2; ++iBackToGanged)
        {
            //Test the next steps two times. Second time use ForceV to go back to ganged
            for (int irangeIdx = 0; irangeIdx < (sizeof(measureIRanges)/sizeof(measureIRanges[0])); ++irangeIdx)
            {
                bool gangedRange((irangeIdx<3)&&(gangMultiplier>1));
                double measureIRange(gangedRange ? (measureIRanges[irangeIdx] * gangMultiplier) : measureIRanges[irangeIdx]);
                unsigned int expRegAD5560_CLL_DAC_X1 = ICLAMP2HEX(negIClamps[irangeIdx], RSENSE[expI_DPS_REG1[irangeIdx]>>11]);
                unsigned int expRegAD5560_CLH_DAC_X1 = ICLAMP2HEX(measureIRanges[irangeIdx], RSENSE[expI_DPS_REG1[irangeIdx]>>11]);

                VI.SetMeasureIRange(pins, measureIRange);

                CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pins));
                CHECK_MASK(AD5560_DPS_REG1_SW_INH | expI_DPS_REG1[irangeIdx], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
                CHECK_MASK(gangedRange ? AD5560_DPS_REG2_SLAVE_MASTER_MI : AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
                //if ganged or 1A range GM1 otherwise GM2
                unsigned int expGMLowCurrent(((gangedRange || (0 == irangeIdx)) ? 1 : 2)<<AD5560_COMP_REG2_GM_OFFSET);
                CHECK_MASK(expGMLowCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
                CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                if (gangMultiplier > 1)
                {
                    unsigned int expDPS_REG1 = expI_DPS_REG1[irangeIdx] | (gangedRange ? AD5560_DPS_REG1_SW_INH : 0);
                    CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(gangedRange ? AD5560_DPS_REG2_SLAVE_SLAVE_FI : AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
                }

                //Back to ganged
                expRegAD5560_CLL_DAC_X1 = ICLAMP2HEX(negIClamps[0], RSENSE[expI_DPS_REG1[0]>>11]);
                expRegAD5560_CLH_DAC_X1 = ICLAMP2HEX(measureIRanges[0], RSENSE[expI_DPS_REG1[0]>>11]);
                if (0 == iBackToGanged)
                {
                    VI.SetMeasureIRange(pins, measureIRanges[0] * gangMultiplier);
                }
                else
                {
                    VI.ForceV(pins, 0, 2.5);
                }

                CHECK_EQUAL(measureIRanges[0] * gangMultiplier, VI.GetMeasureIRange(pins));
                CHECK_MASK(AD5560_DPS_REG1_SW_INH | expI_DPS_REG1[0], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
                CHECK_MASK((gangMultiplier > 1) ? AD5560_DPS_REG2_SLAVE_MASTER_MI : AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
                //Back to 1A(or multiple 1A) so always GM1
                unsigned int expGMHighCurrent(1 << AD5560_COMP_REG2_GM_OFFSET);
                CHECK_MASK(expGMHighCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
                CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
                if (gangMultiplier > 1)
                {
                    unsigned int expDPS_REG1 = expI_DPS_REG1[0] | AD5560_DPS_REG1_SW_INH ;
                    CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(AD5560_DPS_REG2_SLAVE_SLAVE_FI, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
                }
            }
        }
        VI.Disconnect(pins);
        
        // Test what happens if we first select a low unganged current range and afterwards gate on.
        for (int irangeIdx = 0; irangeIdx < (sizeof(measureIRanges)/sizeof(measureIRanges[0])); ++irangeIdx)
        {
            bool gangedRange((irangeIdx<3)&&(gangMultiplier>1));
            double measureIRange(gangedRange ? (measureIRanges[irangeIdx] * gangMultiplier) : measureIRanges[irangeIdx]);
            unsigned int expRegAD5560_CLL_DAC_X1 = ICLAMP2HEX(negIClamps[irangeIdx], RSENSE[expI_DPS_REG1[irangeIdx]>>11]);
            unsigned int expRegAD5560_CLH_DAC_X1 = ICLAMP2HEX(measureIRanges[irangeIdx], RSENSE[expI_DPS_REG1[irangeIdx]>>11]);
            
            // Set measure range while GATE_OFF
            VI.SetMeasureIRange(pins, measureIRange);
            CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pins));
            CHECK_MASK(expI_DPS_REG1[irangeIdx], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
            CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            //if ganged or 1A range GM1 otherwise GM2
            unsigned int expGMLowCurrent(((gangedRange || (0 == irangeIdx)) ? 1 : 2)<<AD5560_COMP_REG2_GM_OFFSET);
            CHECK_MASK(expGMLowCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
            CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            if (gangMultiplier > 1)
            {
                unsigned int expDPS_REG1 = expI_DPS_REG1[irangeIdx];
                CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }

            // Gate on now
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pins));
            CHECK_MASK(AD5560_DPS_REG1_SW_INH | expI_DPS_REG1[irangeIdx], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
            CHECK_MASK(gangedRange ? AD5560_DPS_REG2_SLAVE_MASTER_MI : AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            //if ganged or 1A range GM1 otherwise GM2
            CHECK_MASK(expGMLowCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
            CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            if (gangMultiplier > 1)
            {
                unsigned int expDPS_REG1 = expI_DPS_REG1[irangeIdx] | (gangedRange ? AD5560_DPS_REG1_SW_INH : 0);
                CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                CHECK_MASK(gangedRange ? AD5560_DPS_REG2_SLAVE_SLAVE_FI : AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }
            
            // Gate off now
            VI.Disconnect(pins);
            CHECK_EQUAL(measureIRange, VI.GetMeasureIRange(pins));
            CHECK_MASK(expI_DPS_REG1[irangeIdx], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
            CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            //if ganged or 1A range GM1 otherwise GM2
            CHECK_MASK(expGMLowCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
            CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            if (gangMultiplier > 1)
            {
                unsigned int expDPS_REG1 = expI_DPS_REG1[irangeIdx];
                CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }

            //Back to ganged current range (while GATE_OFF))
            expRegAD5560_CLL_DAC_X1 = ICLAMP2HEX(negIClamps[0], RSENSE[expI_DPS_REG1[0]>>11]);
            expRegAD5560_CLH_DAC_X1 = ICLAMP2HEX(measureIRanges[0], RSENSE[expI_DPS_REG1[0]>>11]);
            VI.SetMeasureIRange(pins, measureIRanges[0] * gangMultiplier);
            
            CHECK_EQUAL(measureIRanges[0] * gangMultiplier, VI.GetMeasureIRange(pins));
            CHECK_MASK(expI_DPS_REG1[0], RegRead(pins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I);
            CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(pins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            //Back to 1A so always GM1
            unsigned int expGMHighCurrent(1 << AD5560_COMP_REG2_GM_OFFSET);
            CHECK_MASK(expGMHighCurrent, RegRead(pins, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
            CHECK_EQUAL(expRegAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
            CHECK_EQUAL(expRegAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
            if (gangMultiplier > 1)
            {
                unsigned int expDPS_REG1 = expI_DPS_REG1[0];
                CHECK_MASK(expDPS_REG1, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_I | AD5560_DPS_REG1_CLEN);
                CHECK_MASK(AD5560_DPS_REG2_SLAVE_MASTER_EXT, RegRead(slavePins, AD5560_DPS_REG2), AD5560_DPS_REG2_SLAVE);
            }
        }
        VI.Disconnect(pins);
        VI.SetConfigIndependent(pins);
        VI.ForceV(pins, 0, 20);
    }
    
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
}
#endif // TEST_MEASURE_IRANGE_GANG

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

    // TBD: To make the EUT work for HDVI, the two calls are needed.
    // Need to investigate this.
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

    enum {gangSize = 5};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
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
//            std::cout << "pins:" << pins << " i:" << i << std::endl;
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
    }
}
#endif // TEST_CONFIG

enum GANG_TYPE
{
    _DPS1=0,
    _DPS2,
    _DPS4,
    _DPS8,
    _DPS16,
    _PCL1,
    _PCL2,
    _PCL4,
};

struct GANG_CONFIG {
    double          configV;       /**< output maxVoltage           */
    double          configI;       /**< output maxCurrent           */
    unsigned int    gang;          /**< ganging                     */
    bool            dps;           /**< true = dps, false = pcl     */
    GANG_TYPE       gangType;      /**< type of ganging             */
    unsigned int    gmMaster;
    unsigned int    compReg2Slave;
};

#ifdef TEST_GANG_CONFIG
/* This test check all possible ganging configurations on all channels of one
 * board. This test causes exceptions for all situations which are not allowed.
 */

// Test the Config routines
TEST(GangConfig)
{
    GANG_CONFIG gangConfig[] = {
        {20.0,  0.025,  1, true,  _DPS1 , 2, AD5560_COMP_REG2_MC}, // gang1 _DPS
        {20.0,  0.050,  2, true,  _DPS2 , 1, AD5560_COMP_REG2_MC}, // gang2 _DPS
        {20.0,  0.100,  4, true,  _DPS4 , 1, AD5560_COMP_REG2_MC}, // gang4 _DPS
        {20.0,  0.200,  8, true,  _DPS8 , 1, AD5560_COMP_REG2_MC}, // gang8 _DPS
        {20.0,  0.400, 16, true,  _DPS16, 1, AD5560_COMP_REG2_MC}, // gang16 _DPS
        { 6.0,  0.500,  1, true,  _DPS1 , 2, AD5560_COMP_REG2_MC}, // gang1 _DPS
        { 6.0,  1.000,  2, true,  _DPS2 , 1, AD5560_COMP_REG2_MC}, // gang2 _DPS
        { 6.0,  2.000,  4, true,  _DPS4 , 1, AD5560_COMP_REG2_MC}, // gang4 _DPS
        { 6.0,  4.000,  8, true,  _DPS8 , 1, AD5560_COMP_REG2_MC}, // gang8 _DPS
        { 6.0,  8.000, 16, true,  _DPS16, 1, AD5560_COMP_REG2_MC}, // gang16 _DPS
        { 2.5,  1.000,  1, true,  _DPS1 , 1, AD5560_COMP_REG2_MC}, // gang1 _DPS
        { 2.5,  2.000,  2, true,  _DPS2 , 1, AD5560_COMP_REG2_MC}, // gang2 _DPS
        { 2.5,  4.000,  4, true,  _DPS4 , 1, AD5560_COMP_REG2_MC}, // gang4 _DPS
        { 2.5,  8.000,  8, true,  _DPS8 , 1, AD5560_COMP_REG2_MC}, // gang8 _DPS
        { 2.5, 16.000, 16, true,  _DPS16, 1, AD5560_COMP_REG2_MC}, // gang16 _DPS
        {-2.5,  0.200,  1, false, _PCL1 , 0, AD5560_COMP_REG2_MC}, // gang1 _PCL Q2
        {-2.5,  0.400,  2, false, _PCL2 , 0, AD5560_COMP_REG2_MC}, // gang2 _PCL Q2
        {-2.5,  0.800,  4, false, _PCL4 , 0, AD5560_COMP_REG2_MC}, // gang4 _PCL Q2
        { 8.0, -0.200,  1, false, _PCL1 , 0, AD5560_COMP_REG2_MC}, // gang1 _PCL Q4 lo
        { 8.0, -0.400,  2, false, _PCL2 , 0, AD5560_COMP_REG2_MC}, // gang2 _PCL Q4 lo
        { 8.0, -0.800,  4, false, _PCL4 , 0, AD5560_COMP_REG2_MC}, // gang4 _PCL Q4 lo
        { 2.5, -1.000,  1, false, _PCL1 , 0, AD5560_COMP_REG2_MC}, // gang1 _PCL Q4 hi
        { 2.5, -2.000,  2, false, _PCL2 , 0, AD5560_COMP_REG2_MC}, // gang2 _PCL Q4 hi
        { 2.5, -4.000,  4, false, _PCL4 , 0, AD5560_COMP_REG2_MC}, // gang4 _PCL Q4 hi
    };
    
    bool gangPosible[][8] =
    {
        //_DPS1,  _DPS2,  _DPS4,  _DPS8,  _DPS16, _PCL1,  _PCL2,  _PCL4
        { true,  true,  true,  true,  true,  true,  true,  true }, // VI_1,  VI_25, VI_49,
        { true,  false, false, false, false, true,  false, false}, // VI_2,  VI_26, VI_50,
        { true,  true,  false, false, false, true,  true,  true }, // VI_3,  VI_27, VI_51,
        { true,  false, false, false, false, true,  false, false}, // VI_4,  VI_28, VI_52,
        { true,  true,  true,  false, false, true,  true,  true }, // VI_5,  VI_29, VI_53,
        { true,  false, false, false, false, true,  false, false}, // VI_6,  VI_30, VI_54,
        { true,  true,  false, false, false, true,  true,  true }, // VI_7,  VI_31, VI_55,
        { true,  false, false, false, false, true,  false, false}, // VI_8,  VI_32, VI_56,
        
        { true,  true,  true,  true,  false, true,  true,  false}, // VI_9,  VI_33, VI_57,
        { true,  false, false, false, false, true,  false, false}, // VI_10, VI_34, VI_58,
        { true,  true,  false, false, false, true,  true,  false}, // VI_11, VI_35, VI_59,
        { true,  false, false, false, false, true,  false, false}, // VI_12, VI_36, VI_60,
        { true,  true,  true,  false, false, true,  true,  false}, // VI_13, VI_37, VI_61,
        { true,  false, false, false, false, true,  false, false}, // VI_14, VI_38, VI_62,
        { true,  true,  false, false, false, true,  true,  false}, // VI_15, VI_39, VI_63,
        { true,  false, false, false, false, true,  false, false}, // VI_16, VI_40, VI_64,
        
        { true,  true,  true,  true,  false, true,  true,  false}, // VI_17, VI_41, VI_65,
        { true,  false, false, false, false, true,  false, false}, // VI_18, VI_42, VI_66,
        { true,  true,  false, false, false, true,  true,  false}, // VI_19, VI_43, VI_67,
        { true,  false, false, false, false, true,  false, false}, // VI_20, VI_44, VI_68,
        { true,  true,  true,  false, false, true,  true,  false}, // VI_21, VI_45, VI_69,
        { true,  false, false, false, false, true,  false, false}, // VI_22, VI_46, VI_70,
        { true,  true,  false, false, false, true,  true,  false}, // VI_23, VI_47, VI_71,
        { true,  false, false, false, false, true,  false, false}, // VI_24, VI_48, VI_72,
    };
    
    printf("Start! TEST(GangConfig)\n");

    //do a loop through the channels
    for (int channel=1; channel <= VIS72::MAX_CHANNELS_PER_BOARD; ++channel)
    {
        std::ostringstream newNumber("");
        newNumber << "channel_VI_" << channel;

        PinML channelPin(newNumber.str().c_str());
        CHECK_EQUAL(true, channelPin.Valid());
        
        //do a loop over the configuration ganging modes.
        for (int configIndex=0; configIndex < (sizeof(gangConfig)/sizeof(gangConfig[0])); ++configIndex)
        {
            VI.SetConfig(channelPin, gangConfig[configIndex].configV, gangConfig[configIndex].configI);
            if (gangPosible[(channel-1)%24][gangConfig[configIndex].gangType])
            {
                CHECK_EQUAL(gangConfig[configIndex].configV, VI.GetConfigV(channelPin));
                CHECK_EQUAL(gangConfig[configIndex].configI, VI.GetConfigI(channelPin));
                
                if (gangConfig[configIndex].dps)
                {
                    //Check Clamp enable bits
                    
                    PinML slavePins;
                    for (unsigned int iSlave=1; iSlave < gangConfig[configIndex].gang; ++iSlave)
                    {
                        std::ostringstream slaveNumber("");
                        slaveNumber << "channel_VI_" << channel + iSlave;

                        PinM slavePin(slaveNumber.str().c_str());
                        slavePins += slavePin;
                        CHECK_EQUAL(true, slavePin.Valid());
                        CHECK_EQUAL(true, slavePins.Valid());
                    }

                    // Check register PCL_SET_CURRENT
                    CHECK_EQUAL(FORCEI2HEX(MIN_I_FI2), RegRead(channelPin, PCL_SET_CURRENT));
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_EQUAL(FORCEI2HEX(MIN_I_FI2), RegRead(slavePins, PCL_SET_CURRENT));
                    }

                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(gangConfig[configIndex].gmMaster<<AD5560_COMP_REG2_GM_OFFSET, RegRead(channelPin, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                        CHECK_MASK(gangConfig[configIndex].compReg2Slave, RegRead(slavePins, AD5560_COMP_REG2), 0xFFFF);
                    }
                    
                    VI.ForceV(channelPin, 0, 6);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(channelPin));
                    /* calculate reference index in table for corresponding VoltageRange */
                    unsigned int index2V = (configIndex%5)+ 10;
                    unsigned int index6V = (configIndex%5)+ 5;
                    unsigned int index20V = (configIndex%5)+ 0;
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==0 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    CHECK_MASK(gangConfig[index6V].gmMaster<<AD5560_COMP_REG2_GM_OFFSET, RegRead(channelPin, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                        CHECK_MASK(gangConfig[index6V].compReg2Slave, RegRead(slavePins, AD5560_COMP_REG2), 0xFFFF);
                    }
                    
                    VI.SetMeasureIRange(channelPin, gangConfig[configIndex].gang * 0.5);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    }
                    
                    VI.ForceV(channelPin, 0, 2.5);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(gangConfig[index2V].gmMaster<<AD5560_COMP_REG2_GM_OFFSET, RegRead(channelPin, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                        CHECK_MASK(gangConfig[index2V].compReg2Slave, RegRead(slavePins, AD5560_COMP_REG2), 0xFFFF);
                    }

                    VI.SetMeasureIRange(channelPin, gangConfig[configIndex].gang * 1);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    }
                    
                    VI.ForceV(channelPin, 0, 20);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(gangConfig[index20V].gmMaster<<AD5560_COMP_REG2_GM_OFFSET, RegRead(channelPin, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                        CHECK_MASK(gangConfig[index20V].compReg2Slave, RegRead(slavePins, AD5560_COMP_REG2), 0xFFFF);
                    }

                    VI.SetMeasureIRange(channelPin, gangConfig[configIndex].gang * 0.025);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    }

                    VI.ForceV(channelPin, 0, 6);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    CHECK_MASK(gangConfig[index6V].gmMaster<<AD5560_COMP_REG2_GM_OFFSET, RegRead(channelPin, AD5560_COMP_REG2), AD5560_COMP_REG2_GM);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                        CHECK_MASK(gangConfig[index6V].compReg2Slave, RegRead(slavePins, AD5560_COMP_REG2), 0xFFFF);
                    }
                    
                    VI.SetMeasureIRange(channelPin, gangConfig[configIndex].gang * 0.5);
                    
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN);
                    }
                    
                    VI.Connect(channelPin, VI_TO_DUT, VI_MODE_REMOTE);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        //In case of connected and LOZ the master should be LOZ, slaves should be HIZ
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Gate(channelPin, VI_GATE_ON);
                    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(0, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==1
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Gate(channelPin, VI_GATE_OFF_HIZ);
                    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==0
                    CHECK_MASK(0, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }

                    VI.Gate(channelPin, VI_GATE_OFF_LOZ);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        //In case of connected and LOZ the master should be LOZ, slaves should be HIZ
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Gate(channelPin, VI_GATE_ON);
                    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(0, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==1
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Gate(channelPin, VI_GATE_OFF_LOZ);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        //In case of connected and LOZ the master should be LOZ, slaves should be HIZ
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Gate(channelPin, VI_GATE_ON);
                    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(0, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(AD5560_DPS_REG1_SW_INH, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==1
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Disconnect(channelPin);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==0 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    }
                    
                    VI.Connect(channelPin, VI_TO_DUT, VI_MODE_REMOTE);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==1 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        //In case of connected and LOZ the master should be LOZ, slaves should be HIZ
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(0, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==0
                    }
                    
                    VI.Disconnect(channelPin);
                    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(channelPin));
                    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(channelPin));
                    CHECK_MASK(AD5560_DPS_REG1_CLEN, RegRead(channelPin, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==1, SW_INH==0 
                    CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(channelPin, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_MASK(0, RegRead(slavePins, AD5560_DPS_REG1), AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_SW_INH); //CLEN==0, SW_INH==0
                        CHECK_MASK(AD5560_SYS_CTRL_FINGND, RegRead(slavePins, AD5560_SYS_CTRL), AD5560_SYS_CTRL_FINGND); // FINGND==1
                    }
                    
                }
                else
                {
                    // PCL channel
                    PinML slavePins;
                    for (unsigned int iSlave=1; iSlave < gangConfig[configIndex].gang; ++iSlave)
                    {
                        std::ostringstream slaveNumber("");
                        if (iSlave < 2)
                        {
                            slaveNumber << "channel_VI_" << channel + iSlave;
                        }
                        else
                        {
                            slaveNumber << "channel_VI_" << channel + iSlave + 6;
                        }

                        PinM slavePin(slaveNumber.str().c_str());
                        slavePins += slavePin;
                        CHECK_EQUAL(true, slavePin.Valid());
                        CHECK_EQUAL(true, slavePins.Valid());
                    }
                    
                    // Check register PCL_SET_CURRENT
                    double forceI = MIN_I_FI2;
                    if (gangConfig[configIndex].configI/gangConfig[configIndex].gang <= MIN_I_FI0)
                    {
                        forceI = -MAX_I_FI0;
                    }
                    else if (gangConfig[configIndex].configI/gangConfig[configIndex].gang <= MIN_I_FI1)
                    {
                        forceI = -MAX_I_FI1;
                    }
                    CHECK_EQUAL(FORCEI2HEX(forceI), RegRead(channelPin, PCL_SET_CURRENT));
                    if (gangConfig[configIndex].gang > 1)
                    {
                        CHECK_EQUAL(FORCEI2HEX(forceI), RegRead(slavePins, PCL_SET_CURRENT));
                    }
                }
            }
            else
            {
                // Set Config not allowed so check on non ganged values
                if (gangConfig[configIndex].dps)
                {
                    // DPS default
                    int defaultIndex((configIndex/5)*5); // Calculate the reference index(gang1) 
                    CHECK_EQUAL(gangConfig[defaultIndex].configV, VI.GetConfigV(channelPin));
                    CHECK_EQUAL(gangConfig[defaultIndex].configI, VI.GetConfigI(channelPin));
                }
                else
                {
                    // PCL default
                    int defaultIndex((((configIndex-15)/3)*3)+15); // Calculate the reference index(gang1) 
                    CHECK_EQUAL(gangConfig[defaultIndex].configV, VI.GetConfigV(channelPin));
                    CHECK_EQUAL(gangConfig[defaultIndex].configI, VI.GetConfigI(channelPin));
                }
            }
            VI.SetConfigIndependent(channelPin);
        }
    }
}
#endif // TEST_GANG_CONFIG

#ifdef TEST_NON_SCALAR
// Test the Config and gate routine non scalar, so both sites has different configuration.
TEST(NonScalar)
{
    printf("Start! TEST(NonScalar)\n");

    enum {gangSize = 5};
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        
        VI.SetConfigIndependent(pins);
        VI.SetSamplesAverageCount(pins, 1);
        
        FloatM configVM(0.0);
        FloatM configIM(0.0);

        VIForceTypeM1D  expForceType(pins.GetNumPins());
        FloatM1D        expIClampMin(pins.GetNumPins());
        FloatM1D        expIClampMax(pins.GetNumPins());
        FloatM1D        expVForceRange(pins.GetNumPins());
        FloatM1D        expIForceRange(pins.GetNumPins());
        FloatM1D        expMeasureVRange(pins.GetNumPins());
        FloatM1D        expMeasureIRange(pins.GetNumPins());
        IntM1D          expAD5560_SYS_CTRL(pins.GetNumPins());
        IntM1D          expAD5560_DPS_REG1(pins.GetNumPins());
        IntM1D          expAD5560_DPS_REG2(pins.GetNumPins());
        IntM1D          expAD5560_FIN_DAC_X1(pins.GetNumPins());
        IntM1D          expAD5560_CLL_DAC_X1(pins.GetNumPins());
        IntM1D          expAD5560_CLH_DAC_X1(pins.GetNumPins());
        IntM1D          expPCL_CONNECT(pins.GetNumPins());
        
        configVM[SITE_1] = 2.5;
        configVM[SITE_2] = 6.0;
        configIM[SITE_1] = 1.0*gangMultiplier;
        configIM[SITE_2] = 0.5*gangMultiplier;
        
        for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
        {
            EXP_CONFIG expected;
            if (SITE_1 == *site_iter)
            {
                expected = getExpected (Q1, DPS_EXTFORCE1, gangMultiplier);
            }
            else
            {
                expected = getExpected (Q1, DPS_EXTFORCE2, gangMultiplier);
            }
            expForceType[*site_iter] = expected.forceType;
            expIClampMin[*site_iter] = expected.iClampMin;
            expIClampMax[*site_iter] = expected.iClampMax;
            expVForceRange[*site_iter] = expected.vForceRange;
            expIForceRange[*site_iter] = expected.iForceRange;
            expMeasureVRange[*site_iter] = expected.measureVRange;
            expMeasureIRange[*site_iter] = expected.measureIRange;
            expAD5560_SYS_CTRL[*site_iter] = expected.regAD5560_SYS_CTRL;
            expAD5560_DPS_REG1[*site_iter] = expected.regAD5560_DPS_REG1;
            expAD5560_DPS_REG2[*site_iter] = expected.regAD5560_DPS_REG2;
            expAD5560_FIN_DAC_X1[*site_iter] = expected.regAD5560_FIN_DAC_X1;
            expAD5560_CLL_DAC_X1[*site_iter] = expected.regAD5560_CLL_DAC_X1;
            expAD5560_CLH_DAC_X1[*site_iter] = expected.regAD5560_CLH_DAC_X1;
            expPCL_CONNECT[*site_iter] = expected.regPCL_CONNECT;
        }

        
        // Configure multi site
        VI.SetConfig(pins, configVM, configIM);
        
        CHECK_EQUAL(configVM, VI.GetConfigV(pins));
        CHECK_EQUAL(configIM, VI.GetConfigI(pins));
        
        CHECK_EQUAL(expForceType,         VI.GetForceType(pins));
        CHECK_EQUAL(expIClampMin,         VI.GetClampImin(pins));
        CHECK_EQUAL(expIClampMax,         VI.GetClampImax(pins));
        CHECK_EQUAL(expVForceRange,       VI.GetForceVRange(pins));
        CHECK_EQUAL(expIForceRange,       VI.GetForceIRange(pins));
        CHECK_EQUAL(expMeasureVRange,     VI.GetMeasureVRange(pins));
        CHECK_EQUAL(expMeasureIRange,     VI.GetMeasureIRange(pins));
        CHECK_EQUAL(expAD5560_SYS_CTRL,   RegRead(pins, AD5560_SYS_CTRL));
        CHECK_EQUAL(expAD5560_DPS_REG1,   RegRead(pins, AD5560_DPS_REG1));
        CHECK_EQUAL(expAD5560_DPS_REG2,   RegRead(pins, AD5560_DPS_REG2));
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(expAD5560_CLL_DAC_X1, RegRead(pins, AD5560_CLL_DAC_X1));
        CHECK_EQUAL(expAD5560_CLH_DAC_X1, RegRead(pins, AD5560_CLH_DAC_X1));
        CHECK_EQUAL(expPCL_CONNECT,       RegRead(pins, PCL_CONNECT));
        
        // Gate non scalar behavior
        FloatM forceV(0.0);
        forceV[SITE_1] = 1.0;
        forceV[SITE_2] = 5.0;
        expAD5560_FIN_DAC_X1[SITE_1] = FORCEV2HEX(forceV[SITE_1]);
        expAD5560_FIN_DAC_X1[SITE_2] = FORCEV2HEX(forceV[SITE_2]);
        
        VI.ForceV(pins, forceV);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));

        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));
        
        CHECK_EQUAL(expVForceRange,       VI.GetForceVRange(pins));
        double measureDelay(MEAS_DELAY_DPS(1));
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.005, 1, measureDelay, 1);
        VI.Wait(pins);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.Wait(pins);

        CHECK_EQUAL(20, VI.GetForceVRange(pins)); // 20V because measure I range is now 25mA
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.005, 1, 1e-3, 1);
        VI.Wait(pins);
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.Wait(pins);

        // non scalar measure mode
        VIMeasureModeM measureMode(pins.GetNumPins());
        measureMode[SITE_1] = VI_MEASURE_AVERAGE;
        measureMode[SITE_2] = VI_MEASURE_SAMPLES;
        VI.StartMeasure(pins, VI_MEASURE_I, measureMode, 0.005, 1, 1e-3, 1);
        VI.Wait(pins);
        CHECK_EQUAL(measureMode, VI.GetMeasureMode(pins));
        
        VI.Disconnect(pins);
        
        // Non scalar over different force type FORCEI Q2/Q4
        FloatM forceI = 0.0;
        forceI[SITE_1] =  0.050 * GetPclGangMultiplier(gangMultiplier); // Q2
        forceI[SITE_2] = -0.050 * GetPclGangMultiplier(gangMultiplier); // Q4
        VI.ForceI(pins, forceI);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, forceI, 1, 1e-3, 1);
        VI.Wait(pins);
        expMeasureIRange[SITE_1] = 0.200 * GetPclGangMultiplier(gangMultiplier);
        expMeasureIRange[SITE_2] = -0.200 * GetPclGangMultiplier(gangMultiplier); 
        CHECK_EQUAL(expMeasureIRange, VI.GetMeasureIRange(pins));

        // Gate scalar behavior
        // Turn to ganged status again: scalar
        VI.SetConfigIndependent(pins);
        VI.SetConfig(pins, MAX_V_FV2, MAX_I_FV2 * gangMultiplier);
        
        forceV = 10;
        expAD5560_FIN_DAC_X1 = FORCEV2HEX(10);

        VI.ForceV(pins, forceV);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));

        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(expAD5560_FIN_DAC_X1, RegRead(pins, AD5560_FIN_DAC_X1));
        CHECK_EQUAL(forceV, VI.GetForceV(pins));

        VI.Disconnect(pins);
    }
}
#endif // TEST_NON_SCALAR

#ifdef TEST_SLAVE_BLOCKING
/* This test check command blocking on slave channels.
 * This test causes exceptions for all situations which are not allowed.
 * Not able to test in EUT:
 *   VI.ConnectMeasureTrigger(slavePins, VI_TRIGGER_START, "TRIG1");
 *   VI.ConnectSourceTrigger(slavePins, VI_TRIGGER_START, "TRIG1");
 *
 */
void TestBlockedCommands(PinML slavePins)
{
    VI.Initialize(slavePins);
    VI.SetConfig(slavePins, 20, 0.025);
    VI.SetConfigIndependent(slavePins);
    VI.Connect(slavePins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(slavePins, VI_MODE_REMOTE);
    VI.Disconnect(slavePins);

    VI.SetClampsI(slavePins, 0.025);
    VI.Force(slavePins, VI_FORCE_V, 0, 20, 0.025);
    VI.ForceV(slavePins, 0);
    VI.ForceI(slavePins, 0.02);
    VI.SetBandwidthV(slavePins, VI_COMP_MIN_RISE_TIME, 0);
    VI.SetDefaultBandwidth(slavePins);
    VI.DefineTriangleWaveform("MyWave", slavePins, 0, 0.2, 100); //Will not cause error
    VI.SetWaveformSampleRate("MyWave", 1000); //Will not cause error
    VI.LoadWaveform("MyWave");
    VI.SelectWaveform("MyWave", slavePins); //Will not cause error
    VI.PrepareWaveform();
    VI.StartWaveform(slavePins);
    VI.StopWaveform(slavePins);
    VI.DeleteWaveform("MyWave");
    VI.ReadAlarms(slavePins);
}

// Test the SlaveBlocking of routines
TEST(SlaveBlocking)
{
    GANG_CONFIG gangConfig[] = {
        {20.0,  0.025,  1, true,  _DPS1 , 2, AD5560_COMP_REG2_MC}, // gang1 _DPS
        {20.0,  0.050,  2, true,  _DPS2 , 1, AD5560_COMP_REG2_MC}, // gang2 _DPS
        {20.0,  0.100,  4, true,  _DPS4 , 1, AD5560_COMP_REG2_MC}, // gang4 _DPS
        {20.0,  0.200,  8, true,  _DPS8 , 1, AD5560_COMP_REG2_MC}, // gang8 _DPS
        {20.0,  0.400, 16, true,  _DPS16, 1, AD5560_COMP_REG2_MC}, // gang16 _DPS
        {-2.5,  0.200,  1, false, _PCL1 , 0, AD5560_COMP_REG2_MC}, // gang1 _PCL Q2
        {-2.5,  0.400,  2, false, _PCL2 , 0, AD5560_COMP_REG2_MC}, // gang2 _PCL Q2
        {-2.5,  0.800,  4, false, _PCL4 , 0, AD5560_COMP_REG2_MC}, // gang4 _PCL Q2
    };
    
    bool gangPosible[][8] =
    {
        //_DPS1,  _DPS2,  _DPS4,  _DPS8,  _DPS16, _PCL1,  _PCL2,  _PCL4
        { true,  true,  true,  true,  true,  true,  true,  true }, // VI_1,  VI_25, VI_49,
        { true,  false, false, false, false, true,  false, false}, // VI_2,  VI_26, VI_50,
        { true,  true,  false, false, false, true,  true,  true }, // VI_3,  VI_27, VI_51,
        { true,  false, false, false, false, true,  false, false}, // VI_4,  VI_28, VI_52,
        { true,  true,  true,  false, false, true,  true,  true }, // VI_5,  VI_29, VI_53,
        { true,  false, false, false, false, true,  false, false}, // VI_6,  VI_30, VI_54,
        { true,  true,  false, false, false, true,  true,  true }, // VI_7,  VI_31, VI_55,
        { true,  false, false, false, false, true,  false, false}, // VI_8,  VI_32, VI_56,
        
        { true,  true,  true,  true,  false, true,  true,  false}, // VI_9,  VI_33, VI_57,
        { true,  false, false, false, false, true,  false, false}, // VI_10, VI_34, VI_58,
        { true,  true,  false, false, false, true,  true,  false}, // VI_11, VI_35, VI_59,
        { true,  false, false, false, false, true,  false, false}, // VI_12, VI_36, VI_60,
        { true,  true,  true,  false, false, true,  true,  false}, // VI_13, VI_37, VI_61,
        { true,  false, false, false, false, true,  false, false}, // VI_14, VI_38, VI_62,
        { true,  true,  false, false, false, true,  true,  false}, // VI_15, VI_39, VI_63,
        { true,  false, false, false, false, true,  false, false}, // VI_16, VI_40, VI_64,
        
        { true,  true,  true,  true,  false, true,  true,  false}, // VI_17, VI_41, VI_65,
        { true,  false, false, false, false, true,  false, false}, // VI_18, VI_42, VI_66,
        { true,  true,  false, false, false, true,  true,  false}, // VI_19, VI_43, VI_67,
        { true,  false, false, false, false, true,  false, false}, // VI_20, VI_44, VI_68,
        { true,  true,  true,  false, false, true,  true,  false}, // VI_21, VI_45, VI_69,
        { true,  false, false, false, false, true,  false, false}, // VI_22, VI_46, VI_70,
        { true,  true,  false, false, false, true,  true,  false}, // VI_23, VI_47, VI_71,
        { true,  false, false, false, false, true,  false, false}, // VI_24, VI_48, VI_72,
    };
    
    printf("Start! TEST(SlaveBlocking)\n");

    //test only for channel 1
    int channel=1;
    {
        std::ostringstream newNumber("");
        newNumber << "channel_VI_" << channel;

        PinML channelPin(newNumber.str().c_str());
        CHECK_EQUAL(true, channelPin.Valid());
        
        //do a loop over the configuration ganging modes.
        for (int configIndex=0; configIndex < (sizeof(gangConfig)/sizeof(gangConfig[0])); ++configIndex)
        {
            if (gangPosible[(channel-1)%24][gangConfig[configIndex].gangType])
            {
                VI.SetConfig(channelPin, gangConfig[configIndex].configV, gangConfig[configIndex].configI);
                CHECK_EQUAL(gangConfig[configIndex].configV, VI.GetConfigV(channelPin));
                CHECK_EQUAL(gangConfig[configIndex].configI, VI.GetConfigI(channelPin));
                
                if (gangConfig[configIndex].dps)
                {
                    for (unsigned int iSlave=1; iSlave < gangConfig[configIndex].gang; ++iSlave)
                    {
                        std::ostringstream slaveNumber("");
                        slaveNumber << "channel_VI_" << channel + iSlave;

                        PinM slavePin(slaveNumber.str().c_str());
                        PinML slavePins = slavePin;
                        CHECK_EQUAL(true, slavePin.Valid());
                        CHECK_EQUAL(true, slavePins.Valid());
                        
                        TestBlockedCommands(slavePins);
                    }
                }
                else
                {
                    // PCL channel
                    for (unsigned int iSlave=1; iSlave < gangConfig[configIndex].gang; ++iSlave)
                    {
                        std::ostringstream slaveNumber("");
                        if (iSlave < 2)
                        {
                            slaveNumber << "channel_VI_" << channel + iSlave;
                        }
                        else
                        {
                            slaveNumber << "channel_VI_" << channel + iSlave + 6;
                        }

                        PinM slavePin(slaveNumber.str().c_str());
                        PinML slavePins = slavePin;
                        CHECK_EQUAL(true, slavePin.Valid());
                        CHECK_EQUAL(true, slavePins.Valid());

                        TestBlockedCommands(slavePins);
                    }
                }
            }
            VI.SetConfigIndependent(channelPin);
        }
    }
}
#endif // TEST_SLAVE_BLOCKING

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
        UTL_VOID,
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
        UTL_VOID,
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
}
#endif // TEST_VFVM_DC_TEST

#ifdef TEST_SEQUENCER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(Sequencer)
{
    printf("Start! TEST(Sequencer)\n");
    const char * pinNames[]  = {"pin1", "pin2" };
    double const resVals[]   = {1e6,    2e5};
    double const vForces[]   = {5.0,    5.0};
    double const vfRanges[]  = {20.0,   20.0};
    double const imRanges[]  = {5e-6,   25e-6};
    double const iClMaxs[]   = {5e-6,   25e-6};
    double const iClMins[]   = {-5e-6,  -25e-6};
    int const samples[]      = {4,      4};
    int const gangs[]        = {1,      1};
    double const setTimes[]  = {0.3,    0.001};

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
            SEQ.Wait(0.001);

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
                UTL_VOID,
                samplesAverageCount);
            SEQ.Wait(0.001);
            
            //MI
            VI.StartMeasure(
                pin,
                VI_MEASURE_I,
                measMode);
            SEQ.Wait(0.001);

            VI.Gate(pin, VI_GATE_OFF_HIZ); // include force 0V
            VI.Disconnect(pin);
            VI.ConnectDZ(pin, VI_MODE_REMOTE);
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

        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin));
    }
}
#endif // TEST_SEQUENCER

#ifdef TEST_PROCESS_EVENT
// Test the Initialize function. 
TEST(ProcessEvent)
{
    const char* pinGroups[] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};

    printf("Start! TEST(ProcessEvent)\n");
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    
    for (int pinIdx=0; pinIdx < (sizeof(pinGroups)/sizeof(pinGroups[0])); ++pinIdx)
    {
        PinML const pins(pinGroups[pinIdx]);
        CHECK(pins.Valid());
        RegWrite(pins, FPGA_STATUS, FPGA_STATUS_PWR_OVLD_LATCHED | FPGA_STATUS_PWR_OVLD | FPGA_STATUS_PWR_OVLD_LATCHED_WE);
    }
    
    dvrMgr->ProcessEvent(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED);
    
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD); // Todo: check if initialize is done
}
#endif // TEST_PROCESS_EVENT

#ifdef TEST_CFM_NEGATIVE
TEST(CFM_NEGATIVE)
{
    printf("Start! TEST(CFM_NEGATIVE)\n");

    PinML Pins = "pin1";
    FloatM1D Result;
    FloatM SimulatedValue(UTL_VOID);

    VI.Initialize(Pins);

    //             PinML VI_FORCE_TYPE double     double     double        double        VI_MEASURE_TYPE   double       unsigned double        VI_CONNECT_SEQUENCE        FloatM1D FloatM           <- DCTEST.Measure types
    //             Pins  ForceType     ForceValue ForceRange ClampMaxValue ClampMinValue MeasureType       MeasureRange Samples  SettlingDelay Sequence                   Result   SimulatedValue   <- DCTEST.Measure arguments
    //                   ForceType     ForceValue ForceRange ClampMax      ClampMin      MeasType          MeasRange    Samples  SettlingTime  ConnectSequence                                      <- UTL_VI_CFM_STRUCT members
    //             ----- ------------- ---------- ---------- ------------- ------------- ----------------- ------------ -------- ------------- -------------------------- -------- ---------------  ----------------------------
    // Generic
    DCTEST.Measure(Pins, VI_FORCE_R,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Unsupported Force Type
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,      VI_MEASURE_VDIFF,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Unsupported Measure Type
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_MAKE_BEFORE_BREAK,      Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_BREAK_BEFORE_MAKE,      Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_NO_BREAK,               Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           0,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Samples out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,        1025,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Samples out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,     8.8e-05,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Delay out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,       1.0,         -0.1,          VI_MEASURE_V,       0,           1,     85.8994,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Delay out of range

    // FVMV
    DCTEST.Measure(Pins, VI_FORCE_V,   20.01,      20.0,       1.0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V out of range
    DCTEST.Measure(Pins, VI_FORCE_V,    20.0,      20.1,       1.0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,    20.0,    -2.501,       1.0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       1.9,       1.0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of constrained range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,     1.001,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // I Clamp Max out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         1,       -0.101,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // I Clamp Min out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         1,         -0.1,          VI_MEASURE_V,   20.01,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         1,         -0.1,          VI_MEASURE_V,  -2.501,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0.0000004, -0.0000003,    VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range

    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,      -1.9,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of constrained range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.8,       2.0,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of range

    // FVMI
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         1,         -0.1,          VI_MEASURE_I,  -0.101,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure I Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         1,         -0.1,          VI_MEASURE_I,   1.001,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure I Range out of range

    // FIMV
    DCTEST.Measure(Pins, VI_FORCE_I,   0.201,     0.200,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I out of range
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.201,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I Range out of range
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.199,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force current value out of constrained range
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.009,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // This force current range is invalid
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,    -99999,       +99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // FI: VClamps are ignored so no error expected

    DCTEST.Measure(Pins, VI_FORCE_I,   0.300,     0.200,    -99999,       +99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I out of range
    DCTEST.Measure(Pins, VI_FORCE_I,   0.010,    -0.150,    -99999,       +99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force current value out of range

    // FIMI
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,         0,            0,          VI_MEASURE_I,  -0.101,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // No error: Measure current range ignored when in ForceI mode
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,         0,            0,          VI_MEASURE_I,   1.001,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // No error: Measure current range ignored when in ForceI mode

    // Test for "Cannot switch from ForceI to ForceV while connected"
    VI.ForceI(Pins, 0.01);
    VI.Connect(Pins, VI_TO_DUT, VI_MODE_LOCAL);
    DCTEST.Measure(Pins, VI_FORCE_V,     1.0,       2.5,       1.0,         -0.1,          VI_MEASURE_V,    10.0,           1,         0.1,          VI_CONNECT_AND_DISCONNECT,  Result,  SimulatedValue); // "Cannot switch from ForceI to ForceV while connected"

    VI.Gate(Pins,VI_GATE_OFF_LOZ);
    VI.Disconnect(Pins);

    // Test for "Cannot switch from ForceV to ForceI while connected"
    VI.ForceV(Pins, 2_V);
    VI.Connect(Pins, VI_TO_DUT, VI_MODE_LOCAL);
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,         0,            0,          VI_MEASURE_I,   1.001,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // "Cannot switch from ForceV to ForceI while connected"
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
          ExpectedValue = 0.0; // Always 0 in simulation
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
          LTXC::Cosmos::CpuTickTime startTime;
          StartTime = startTime;
      }

      // Stop timer after timed test execution
      void StopTimer()
      {
          assert(Count < LoopCount);
          ElapsedTimes[Count] = LTXC::Cosmos::CpuTickTime().time(StartTime);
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

      // Workaround. See SPR174484 "PMVIx: VI.Initialize and VI.InitializeMeasure do not initialize samples average count"
      VI.SetSamplesAverageCount(vo.Pins, 1);
      VI.Disconnect(vo.Pins);

      VI.ForceV(vo.Pins, vo.ForceValue*1.01); // A slightly different value to force the SERIALIZER to iterate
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

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins); // called internally by VI.MeasureVAverage

          // Timed Connection
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
          VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);
          TIME.Wait(vo.SettlingDelay);

          // Timed Measure setup
          VI.SetMeasureSamples(vo.Pins, vo.Samples );
          if(vo.MeasureType == VI_MEASURE_V)
              VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
          else
              VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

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

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure

          // Timed Connection
          // Performed by DCTEST.Measure

          // Timed Force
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

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure

          // Timed Connection
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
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
    PinML pins("pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8"); // all use my_pt 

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
              0.1,                        // SettlingDelay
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
    PinML pins("pinGroupOdd3");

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
              0.1,                        // SettlingDelay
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
    PinML pins("pinGroupGangBy2");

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
              0.1,                        // SettlingDelay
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

#ifdef TEST_INITIALIZE
// Test the Initialize function. 
TEST(Initialize)
{
    printf("Start! TEST(Initialize)\n");
    enum {gangSize = 14};
    const char* pinGroups[gangSize] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};
    unsigned int const gangMultipliers[gangSize]     = {1, 2, 4, 8, 16, 1, 2, 16, 1, 2, 16, 1, 2, 16};
    unsigned int const gangMultipliersPCL[gangSize]  = {1, 2, 2, 2, 4,  1, 2,  4, 1, 2,  4, 1, 2,  4};
    unsigned int const forcetype[gangSize]           = {0, 0, 0, 0, 0,  1, 1,  1, 1, 1,  1, 1, 1,  1};
    double const measIRange[gangSize]                = {MAX_I_MI4, MAX_I_MI4, MAX_I_MI4, MAX_I_MI4, MAX_I_MI4,  MAX_I_FI2, MAX_I_FI2,  MAX_I_FI2, MIN_I_FI1, MIN_I_FI1,  MIN_I_FI1, MIN_I_FI1, MIN_I_FI1,  MIN_I_FI1};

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
        VIConnectModeM1D connectDZMode(VI.GetConnectDZMode(pins));
        // Clamp/Force
        FloatM1D clampVmax(VI.GetClampVmax(pins));
        FloatM1D clampVmin(VI.GetClampVmin(pins));
        VIForceTypeM1D forceType(pins.GetNumPins(), VI_FORCE_V);
        FloatM1D forceVRange(pins.GetNumPins(), MAX_V_FV2);
        FloatM1D forceIRange(pins.GetNumPins());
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

            VI.SetMeasureSamples(pins, 2);
            VI.SetSamplesAverageCount(pins, 2);
            CHECK_EQUAL(2, VI.GetMeasureSamples(pins));
            CHECK_EQUAL(2, VI.GetSamplesAverageCount(pins));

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
            expMeasureVRange = MAX_V_PVMMV1;
            
            if(0 == forcetype[gangIdx]) // FV
            {
                expMeasureIRange = measIRange[gangIdx] * gangMultiplier;
                expForceI = MIN_I_FI2 * gangMultiplierPCL;
                forceIRange = MAX_I_FI2 * gangMultiplierPCL;
            }
            else // FI
            {
                expMeasureIRange = measIRange[gangIdx] * gangMultiplierPCL;
                forceIRange = expMeasureIRange;
                if(measIRange[gangIdx] > 0.0)
                {
                    expForceI = MIN_I_FI2 * gangMultiplierPCL;
                }
                else
                {
                    expForceI = MAX_I_FI1 * gangMultiplierPCL;
                }
            }

            CHECK_EQUAL(forcetype[gangIdx], VI.GetForceType(pins));
            CHECK_EQUAL(expClampImax, VI.GetClampImax(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(expClampImin, VI.GetClampImin(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins)); //Voltage and current clamps - maximum open
            CHECK_EQUAL(expForceI, VI.GetForceI(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range
            CHECK_EQUAL(0.0, VI.GetForceV(pins)); //Force value - 0A or 0V (if there is no force current capability) in the minimum range

            CHECK_MASK(AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_CLEN, RegRead(pins, AD5560_DPS_REG1), 0xFF9F);

            //CHECK how to get value specified in Package tool
            CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins)); //Bandwidth - as specified in Package Tool; minimum overshoot otherwise
            CHECK_EQUAL(VIS72::VI::DEFAULT_CLOAD, VI.GetCompensationVCload(pins)); //Load capacitance - as specified in Package Tool; 0F otherwise

            CHECK_EQUAL(expMeasureIRange, VI.GetMeasureIRange(pins)); //Measure range - maximum open
            CHECK_EQUAL(1, VI.GetMeasureSamples(pins)); //Number of measure samples - 1
            CHECK_EQUAL(1, VI.GetSamplesAverageCount(pins)); //Number of averages per sample - minimum
            CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins)); //Inter-sample measure delay - minimum constraint value

            // assumption that this should be VI_FILTER_LOW_PASS for the vis72
            CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins)); //Measure filter mode - VI_FILTER_BYPASS
            CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins)); //Invalid measure value - UTL_FAIL_VALUE
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins)); //Alarm status - cleared
            
            CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins)); //Accuracy mode - VI_ACCURACY_HIGH
            CHECK_EQUAL(expMeasureVRange, VI.GetMeasureVRange(pins)); //Measure range - maximum open
            //VI.SetAccuracy(pins, VI_ACCURACY_LOW);
            CHECK_EQUAL(expMeasureVRange, VI.GetMeasureVRange(pins)); //Measure range - maximum open

            //Check unchanged properties
            // Config
            CHECK_CLOSE(configV, VI.GetConfigV(pins), 1e-10);
            CHECK_CLOSE(configI, VI.GetConfigI(pins), 1e-10);
            // Connect
            CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));
            CHECK_EQUAL(connectDZMode, VI.GetConnectDZMode(pins));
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
        }
    }
}
#endif //TEST_INITIALIZE

#ifdef TEST_INITIALIZE_MEASURE
// Test the InitializeMeasure function. 
TEST(InitializeMeasure)
{
    printf("Start! TEST(InitializeMeasure)\n");
    enum {gangSize = 14};
    const char* pinGroups[gangSize] = {"pinGroupAll4", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16", "pinGroupQ2G1", "pinGroupQ2G2", "pinGroupQ2G4", "pinGroupQ4Fi1G1", "pinGroupQ4Fi1G2", "pinGroupQ4Fi1G4", "pinGroupQ4Fi0G1", "pinGroupQ4Fi0G2", "pinGroupQ4Fi0G4"};

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        CHECK( pins.Valid() );
        VI.ReadAlarms(pins); // Dummy read back to reset alarms
        FloatM1D expMeasureVRange(pins.GetNumPins(), MAX_V_PVMMV1);

        VI.SetMeasureSamples(pins, 2);
        VI.SetMeasureDelay(pins, 1e-3);
        VI.SetSamplesAverageCount(pins, 4);
        VI.SetInvalidMeasureValue(pins, 8888.8);
        CHECK_EQUAL(2, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(4, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(1e-3, VI.GetMeasureDelay(pins), 1e-9);
        CHECK_CLOSE(8888.8, VI.GetInvalidMeasureValue(pins), 1e-9);

        VI.InitializeMeasure(pins);

        CHECK_EQUAL(expMeasureVRange, VI.GetMeasureVRange(pins)); // Measure range - maximum open
        CHECK_EQUAL(1, VI.GetMeasureSamples(pins));               // Number of measure samples - 1
        CHECK_EQUAL(1, VI.GetSamplesAverageCount(pins));          // Number of averages per sample - minimum
        CHECK_CLOSE(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins), 1e-9); // Inter-sample measure delay - minimum constraint value
        CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-9); //Invalid measure value - UTL_FAIL_VALUE
    }
}
#endif //TEST_INITIALIZE_MEASURE

#ifdef TEST_CFM_VFVM_CPU_TRIGGER
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(CFM_VFVMCpuTrigger)
{
    printf("Start! TEST(VFVMCpuTrigger)\n");

    FloatM SimulatedValueM(UTL_VOID);
    FloatS SettlingDelay = 0.1;

    enum { vforceSize = 3, measMethodSize = 2, gangSize = 5, accModeSize = 2 };
    double vForces[vforceSize]  =       { 1.0, 1.2,  1.0 };
    double vfRanges[vforceSize] =       { 2.5, 2.5,  2.5 };
    double vmRanges[vforceSize] =       {  6.0,  6.0, 6.0 };
    double vmRangesChange[vforceSize] = { 10.0, 20.0, 6.0 };
    double vmRangesChange_NEG[vforceSize] = { -2.5, -2.5, -2.5 };
    double iClampsMax[vforceSize] =     { 1.000, 1.000,  1.000};
    double iClampsMin[vforceSize] =     { -0.100, -0.100, -0.100 };
    VI_MEASURE_MODE measMode = VI_MEASURE_AVERAGE;
    int measSamples[vforceSize] =       { 1, 1, 1 };
    int measSamplesChange[vforceSize] = { 1, 1, 1 };

    // the CFM driver only runs in VI_ACCURACY_LOW mode, thus the ranges are for LOW mode
    int accModeLowIdx = 0;
    double vmRangesExp[accModeSize][vforceSize] =  
        {{ 10.0, 10.0, 10.0},
         {  6.0,  6.0, 6.0 }};
    // the CFM driver only runs in VI_ACCURACY_LOW mode, thus the ranges are for LOW mode
    double vmRangesChangeExp[accModeSize][vforceSize] =  
        {{ 10.0, 20.0, 10.0 },
         { 20.0, 20.0, 6.0 }};

    MEASURE_METHOD measMethod = MEASURE_PARALLEL;
    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {2000.0, 8.0, 4.0, 2.0, 1.0};

    VI_ACCURACY_MODE accModes[accModeSize] = { VI_ACCURACY_LOW, VI_ACCURACY_HIGH };

    const int exp_PVM_SETTLING_DELAY[vforceSize] = { PVM_SETTLING_DELAY_DEFAULT,
                                                     PVM_SETTLING_DELAY_DEFAULT,
                                                     PVM_SETTLING_DELAY_DEFAULT};

    const int exp_DPS_SETTLING_DELAY[vforceSize] = { DPS_SETTLING_DELAY_DEFAULT,
                                                     DPS_SETTLING_DELAY_DEFAULT,
                                                     DPS_SETTLING_DELAY_DEFAULT};

    VI.SetTimeout(0.002); // 2 msec
    CHECK_EQUAL(0.002, VI.GetTimeout());

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx)
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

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

                if (forceIdx == 0)
                {
                    VI.InitializeMeasure(pins);
                }
                VI.ClearMeasurements(pins);
                
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(MEASURE_BUFFER_CLEAR, UnsignedResults);

                double vForce = vForces[forceIdx];
                double iClampMax = iClampsMax[forceIdx] * gangMultiplier;
                double iClampMin = iClampsMin[forceIdx] * gangMultiplier;
                
                // Clamp/Force setup
                // VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin);
                double const expectedVal(isSim() ? 0.0 : vForce);
                double const resolutionVal(expectedVal * 0.1); // 10% of expected value
                double const expectedGangVal(expectedVal * 4); // 4 pins per site
                double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
                
                // start measure
//                VI.StartMeasure(
//                                 pins,
//                                 VI_MEASURE_V,
//                                 measMode,
//                                 vmRanges[forceIdx],
//                                 measSamples[forceIdx],
//                                 UTL_VOID);

                FloatM1D MeasM1DResults;
                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                VI_MEASURE_V, vmRanges[forceIdx], measSamples[forceIdx], SettlingDelay, VI_CONNECT_AND_DISCONNECT, MeasM1DResults, SimulatedValueM);


                CHECK_EQUAL(vfRanges[forceIdx],                 VI.GetForceVRange(pins));
                CHECK_EQUAL(false,                              VI.Wait(pins));
                CHECK_EQUAL(VI_MEASURE_V,                       VI.GetMeasureType(pins));
                CHECK_EQUAL(measMode,                           VI.GetMeasureMode(pins));
                CHECK_EQUAL(vmRangesExp[accModeLowIdx][forceIdx],  VI.GetMeasureVRange(pins));
                CHECK_EQUAL(measSamples[forceIdx],              VI.GetMeasureSamples(pins));
                CHECK_EQUAL(MEAS_DELAY_DPS(1),                  VI.GetMeasureDelay(pins));
                CHECK_EQUAL(1,                                  VI.GetSamplesAverageCount(pins));
                
                //Check HW registers, the CFM driver only uses VI_ACCURACY_LOW mode
                
                if (1 < measSamples[forceIdx])
                {
                    CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                }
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
                CHECK_EQUAL(1, UnsignedResults);
                FloatM1D M1DResults;
                VI.ReadMeasureAverage(pins, M1DResults, utlVoidM1D);
                CHECK_CLOSE(expectedVal, M1DResults, resolutionVal);
                
                VI.ClearMeasurements(pins);
                // start auto measure
                VI.StartMeasure(pins, VI_MEASURE_V, measMode);
                CHECK_EQUAL(false, VI.Wait(pins));
                
                // read measure
                VI.ReadMeasureAverage(pins, M1DResults, utlVoidM1D);
                CHECK_CLOSE(expectedVal, M1DResults , resolutionVal);
                
                // start auto measure
                if(0 == gangIdx)
                {
                    VI.ClearMeasurements(pins);
                    VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(0, UnsignedResults);
                    
                    VI.StartMeasure(pins, VI_MEASURE_V, measMode);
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
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.MeasureVAverage(pins, M1DResults, utlVoidM1D);
                CHECK_CLOSE(expectedVal, M1DResults, resolutionVal);

                // check the current Accuracy mode for the hardware, this should be the correct mode
                // even though the CFM driver only uses VI_ACCURACY_LOW mode;
                CHECK_EQUAL(accModes[accModeIdx], VI.GetAccuracy(pins));
            }
        }
        VI.SetAccuracy(pins, VI_ACCURACY_LOW); //Restore to default setting
        VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
    }
}
#endif // TEST_CFM_VFVM_CPU_TRIGGER

#ifdef TEST_CFM_VFIM_CPU_TRIGGER
// Test the Measure Routines: force voltage and measure current with CPU trigger
TEST(CFM_VFIMCpuTrigger)
{
    printf("Start! TEST(CFM_VFIMCpuTrigger)\n");

    FloatM1D MeasM1DResults;
    FloatM SimulatedValueM(UTL_VOID);
    FloatS SettlingDelay = 0.1;

    enum { vforceSize = 1, measModeSize = 1, measSampleSize = 2, gangSize = 5 };
    double vForce  =           2.5;
    double vfRange =           2.5; // use the same range for non-gang and gang
    double imRange =           1.000;
    double imRangeChange =     0.500;
    double iClampsMax =        1.000;
    double iClampsMin =        -0.100;

    double vGangForce  =       2.0;
    double imGangRange =       1.000;
    double imGangRangeChange = 0.500;

    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8, 16};
    double const resistorVals[gangSize] = {16.0, 8.0, 4.0, 2.0 ,1};

    VI.SetTimeout(0.002);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        PinML const pins(pinGroups[gangIdx]);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistorVal(resistorVals[gangIdx]);

        // Pin specific initialization
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.InitializeMeasure(pins);
        VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

        // Clamp/Force setup
        double const vForceG(gangIdx == 0 ? vForce: vGangForce);
        double const iClampMax(vForceG/resistorVal);
        double const iClampMin((iClampsMin) * gangMultiplier);

        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) 
        {
            VI.ClearMeasurements(pins);
            double const imRangeG(((gangIdx == 0) ? imRange : imGangRange) * gangMultiplier);
            double const imRangeChangeG(((gangIdx == 0) ? imRangeChange : imGangRangeChange) * gangMultiplier);

            // Measure
            DCTEST.Measure (pins,  VI_FORCE_V, vForceG, vfRange, iClampMax, iClampMin, 
                            VI_MEASURE_I, imRangeG, measSamples[sampleIdx], SettlingDelay, 
                            VI_CONNECT_AND_DISCONNECT, MeasM1DResults, SimulatedValueM);

            // Measure again with different measure I range and samples
            DCTEST.Measure (pins,  VI_FORCE_V, vForceG, vfRange, iClampMax, iClampMin, 
                            VI_MEASURE_I, imRangeChangeG, measSamplesChange[sampleIdx], SettlingDelay, 
                            VI_CONNECT_AND_DISCONNECT, MeasM1DResults, SimulatedValueM);

        }
        VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0V
        VI.Disconnect(pins);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
    }
}
#endif // TEST_CFM_VFIM_CPU_TRIGGER

#ifdef TEST_CFM_MEASURE_VAC

// Test the DCTEST.Measure Rountines: force voltage and measure voltage with CPU trigger
// when the accuray mode is different on some of the pins.
TEST(CFM_VFVM_VAC)
{
    printf("Start! TEST(CFM_VFVM_VAC)\n");

    FloatM SimulatedValueM(UTL_VOID);
    FloatS SettlingDelay = 0.1;

    enum { vforceSize = 7, measMethodSize = 2, gangSize = 5, accModeSize = 2 };
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 12.0, 3.1, 1.0, 12.0 };
    double vfRanges[vforceSize] =       { 2.5, 2.5, 6.0, 20.0, 6.0, 2.5, 20.0 };
    double vmRanges[vforceSize] =       {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 };
    double vmRangesChange[vforceSize] = { 10.0, 20.0, 20.0, 10.0, 10.0,  6.0, 10.0 };
    double vmRangesChange_NEG[vforceSize] = { -2.5, -2.5, -2.5, 11.0, -2.5, -2.5, 11.0 };
    double iClampsMax[vforceSize] =     { 1.000, 1.000, 0.500, 0.025, 0.500, 1.000, 0.025};
    double iClampsMin[vforceSize] =     { -0.100, -0.100, -0.100, -0.025, -0.100, -0.100, -0.025 };
    int measSamples[vforceSize] =       { 1, 1, 4, 4, 4, 1, 4 };
    int measSamplesChange[vforceSize] = { 1, 1, 6, 6, 6, 1, 6 };

    const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8", "pinGroupQ1Fv0G16"};

    const unsigned int exp_PVM_SETTLING_DELAY[vforceSize] = { PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE, 
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT,
                                                              PVM_SETTLING_DELAY_DEFAULT | PVM_SETTLING_DELAY_RANGE };

    const unsigned int exp_DPS_SETTLING_DELAY[vforceSize] = { DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT | DPS_SETTLING_DELAY_RANGE, 
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT,
                                                              DPS_SETTLING_DELAY_DEFAULT | DPS_SETTLING_DELAY_RANGE};

    double vmRangesExpLow[vforceSize] =  { 10.0, 10.0, 10.0, 20.0, 10.0, 10.0, 20.0 };
    double vmRangesExpHigh[vforceSize] = {  6.0,  6.0,  6.0, 20.0,  6.0,  6.0, 20.0 };
    const int averageCountLow = 4;
    const int averageCountHigh = 1;

    VI.SetTimeout(0.002);

    // test using pinlist
    PinML const pins("pinGroupAll1");
    PinML const pinsHighAcc("pinGroupEven1");
    PinML const pinsLowAcc("pinGroupOdd1");

    unsigned int const gangMultiplier(1);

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
    FloatM MResults;
    UnsignedM1D UnsignedResults;

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

    UnsignedM1D AverageCountLow (pinsLowAcc.GetNumPins(), averageCountLow);
    UnsignedM1D AverageCountHigh (pinsHighAcc.GetNumPins(), averageCountHigh);

    for (int dcMeasMode = 0; dcMeasMode < 2; ++dcMeasMode)
    {
        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx)
        {
            if (forceIdx == 0)
            {
                VI.InitializeMeasure(pins);
            }
            VI.ClearMeasurements(pins);

            // set differnt accuracy modes on even/odd pins
            VI.SetAccuracy(pinsLowAcc, VI_ACCURACY_LOW);
            VI.SetAccuracy(pinsHighAcc, VI_ACCURACY_HIGH);
            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pinsLowAcc));
            CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinsHighAcc));

            VI.SetSamplesAverageCount(pinsLowAcc, averageCountLow);

            UnsignedM1D AvgCountLow (pinsLowAcc.GetNumPins(), 0);
            UnsignedM1D AvgCountHigh (pinsHighAcc.GetNumPins(), 0);

            AvgCountLow = VI.GetSamplesAverageCount(pinsLowAcc);
            CHECK_EQUAL(AverageCountLow,  AvgCountLow);

            VI.SetSamplesAverageCount(pinsHighAcc, averageCountHigh);

            AvgCountHigh = VI.GetSamplesAverageCount(pinsHighAcc);
            CHECK_EQUAL(AverageCountHigh,  AvgCountHigh);

            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(MEASURE_BUFFER_CLEAR, UnsignedResults);

            double vForce = vForces[forceIdx];
            double iClampMax = iClampsMax[forceIdx] * gangMultiplier;
            double iClampMin = iClampsMin[forceIdx] * gangMultiplier;

            double const expectedVal(isSim() ? 0.0 : vForce);
            double const resolutionVal(expectedVal * 0.1); // 10% of expected value
            double const expectedGangVal(expectedVal * 4); // 4 pins per site
            double const resolutionGangVal(resolutionVal * 4); // 4 pins per site

            FloatM1D MeasM1DResults;
            if (dcMeasMode == 0) 
            {
                DCTEST.Measure (pins,  VI_FORCE_V, vForce, vfRanges[forceIdx], iClampMax, iClampMin, 
                                VI_MEASURE_V, vmRanges[forceIdx], measSamples[forceIdx], SettlingDelay, VI_CONNECT_AND_DISCONNECT, MeasM1DResults, SimulatedValueM);

                CHECK_EQUAL(measSamples[forceIdx], VI.GetMeasureSamples(pins));
                CHECK_EQUAL(MEAS_DELAY_DPS(1),     VI.GetMeasureDelay(pinsLowAcc));   
            }
            else 
            {
                FloatM1D            SimulatedValueM1D  (pins.GetNumPins(), SimulatedValueM);
                VIForceTypeS        ForceType          (VI_FORCE_V);
                FloatM1D            ForceValue         (pins.GetNumPins(), vForce);
                FloatM1D            ForceRange         (pins.GetNumPins(), vfRanges[forceIdx]);
                VIMeasureTypeS      MeasureType        (VI_MEASURE_V);
                FloatM1D            MeasureRange       (pins.GetNumPins(), vmRanges[forceIdx]);
                FloatM1D            ClampMaxValue      (pins.GetNumPins(), iClampMax);
                FloatM1D            ClampMinValue      (pins.GetNumPins(), iClampMin);
                MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
                OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
                VIConnectSequenceS  Sequence           (VI_NO_BREAK);
                FloatS              SettlingDelay      (SettlingDelay);
                FloatM1D            MeasureDelay       (pins.GetNumPins(), 8.804e-05); // min delay
                UnsignedM1D         Average            (pins.GetNumPins(), measSamples[forceIdx]);

                DCTEST.Setup(pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);
                DCTEST.Measure(pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, MeasM1DResults, SimulatedValueM1D);

                CHECK_EQUAL(Average,              VI.GetMeasureSamples(pins));

                FloatM1D MeasureDelayLow       (pinsLowAcc.GetNumPins(), 8.804e-05); // min delay
                CHECK_EQUAL(MeasureDelayLow,         VI.GetMeasureDelay(pinsLowAcc));
            }

            AvgCountLow = VI.GetSamplesAverageCount(pinsLowAcc);
            CHECK_EQUAL(AverageCountLow,  AvgCountLow);

            AvgCountHigh = VI.GetSamplesAverageCount(pinsHighAcc);
            CHECK_EQUAL(AverageCountHigh,  AvgCountHigh);

            CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
            CHECK_EQUAL(false,              VI.Wait(pins));
            CHECK_EQUAL(VI_MEASURE_V,       VI.GetMeasureType(pins));
            if(dcMeasMode == 0)
                CHECK_EQUAL(vmRangesExpLow[forceIdx], VI.GetMeasureVRange(pins));
            else
                CHECK_EQUAL(vmRangesExpLow[forceIdx], VI.GetMeasureVRange(pinsLowAcc));
            
            //Check HW registers
            //Check (VI_ACCURACY_LOW mode pins (all pins are run in VI_ACCURACY_LOW mode in the CFM driver

            if(dcMeasMode == 1)
            {
                // CHECK the High Accuracy Mode pins, only check for old DCTEST.Measure, all pins are in VI_ACCURACY_LOW for CFM driver
                if (1 < measSamples[forceIdx])
                {
                    CHECK_CLOSE((MEAS_DELAY_PVM(1) / EVENT_TIMER_LSB), RegReadUnsigned(pinsHighAcc, EVENT_TIMER), 1);
                }
                CHECK_EQUAL(exp_PVM_SETTLING_DELAY[forceIdx],RegRead(pinsHighAcc, PVM_SETTLING_DELAY));
            }

            // CHECK the Low Accuracy Mode pins
            if (1 < measSamples[forceIdx])
            {
                if (dcMeasMode == 0)
                    // for CFM driver all pins are in VI_ACCURACY_LOW mode
                    CHECK_EQUAL(MEAS_DELAY_DPS(1), VI.GetMeasureDelay(pins));
                else 
                {
                    // for old DCTEST.Measure only the pinsLowAcc are in VI_ACCURACY_LOW mode
                    FloatM1D            MeasureDelay       (pinsLowAcc.GetNumPins(), 8.804e-05); // min delay
                    CHECK_EQUAL(MeasureDelay, VI.GetMeasureDelay(pinsLowAcc));
                }
            }

            if(10.0 < vmRanges[forceIdx])
            {
                if (dcMeasMode == 0)
                    // for CFM driver all pins are in VI_ACCURACY_LOW mode
                    CHECK_MASK(AD5560::AD5560_SYS_CTRL_GAIN_2, RegRead(pins, AD5560_SYS_CTRL), AD5560::AD5560_SYS_CTRL_GAIN_2);
                else
                    // for old DCTEST.Measure only the pinsLowAcc are in VI_ACCURACY_LOW mode
                    CHECK_MASK(AD5560::AD5560_SYS_CTRL_GAIN_2, RegRead(pinsLowAcc, AD5560_SYS_CTRL), AD5560::AD5560_SYS_CTRL_GAIN_2);
            }
            else
            {
                if (dcMeasMode == 0)
                    // for CFM driver all pins are in VI_ACCURACY_LOW mode
                    CHECK_MASK(AD5560::AD5560_SYS_CTRL_GAIN_0, RegRead(pins, AD5560_SYS_CTRL), AD5560::AD5560_SYS_CTRL_GAIN_0);
                else
                    // for old DCTEST.Measure only the pinsLowAcc are in VI_ACCURACY_LOW mode
                    CHECK_MASK(AD5560::AD5560_SYS_CTRL_GAIN_0, RegRead(pinsLowAcc, AD5560_SYS_CTRL), AD5560::AD5560_SYS_CTRL_GAIN_0);
            }

            if (dcMeasMode == 0)
            {
                // for CFM driver all pins are in VI_ACCURACY_LOW mode
                CHECK_MASK(AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE, RegRead(pins, AD5560_DPS_REG1),
                           AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE);
                CHECK_EQUAL(exp_DPS_SETTLING_DELAY[forceIdx], RegRead(pins, DPS_SETTLING_DELAY));
            }
            else
            {
                // for old DCTEST.Measure only the pinsLowAcc are in VI_ACCURACY_LOW mode
                CHECK_MASK(AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE, RegRead(pinsLowAcc, AD5560_DPS_REG1),
                           AD5560::AD5560_DPS_REG1_ME_ENABLE | AD5560::AD5560_DPS_REG1_ME_V_SENSE);
                CHECK_EQUAL(exp_DPS_SETTLING_DELAY[forceIdx], RegRead(pinsLowAcc, DPS_SETTLING_DELAY));
            }

            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pinsLowAcc));
            CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinsHighAcc));
        }
    }
    
    VI.SetAccuracy(pins, VI_ACCURACY_LOW); // Restore to default setting
    VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0V
    VI.Disconnect(pins);
}
#endif // TEST_CFM_MEASURE_VAC

#ifdef TEST_CFM_CONNECT
TEST(CFM_Connect)
{
    printf("Start! TEST(CFM_Connect)\n");

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");
    PinML allPins(pin1+pin2+pin3+pin4);

    FloatM1D M1DResults;    
    FloatM SimulatedValueM(UTL_VOID);

    VI.Initialize(allPins);

    // Make different connections per pin.
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pin1, VI_GATE_ON);

    VI.Gate(pin2, VI_GATE_OFF_LOZ);
    VI.Connect(pin2, VI_TO_DUT, VI_MODE_REMOTE); 
    VI.Gate(pin2, VI_GATE_ON);

    VI.Gate(pin3, VI_GATE_OFF_HIZ);
    VI.Connect(pin3, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Gate(pin3, VI_GATE_OFF_HIZ);

    VI.Gate(pin4, VI_GATE_OFF_HIZ);
    VI.Connect(pin4, VI_TO_DUT, VI_MODE_VM);
    VI.Gate(pin4, VI_GATE_OFF_HIZ);

    // Expect error "Not allowed to gate connect as VI_MODE_THROUGH or VI_MODE_VM."
    DCTEST.Measure(allPins, VI_FORCE_V, 1.0,2.5,1.0,-0.1,VI_MEASURE_V,10.0,1,0.1,VI_CONNECT_AND_DISCONNECT,M1DResults,SimulatedValueM);

    VI.Disconnect(allPins);

    DCTEST.Measure(allPins, VI_FORCE_V, 1.0,2.5,1.0,-0.1,VI_MEASURE_V,10.0,1,0.1,VI_CONNECT_AND_DISCONNECT,M1DResults,SimulatedValueM);

    /* Gcov Improving (SPR 185841) */

    // Validate SetForceIWithRange failed in VIS72_VI_CFM::Write
    // Cannot switch from ForceV to ForceI while connected (PMVI_VI/FORCEI_SETUP)
    VI.Connect(pin4, VI_TO_DUT, VI_MODE_LOCAL);
    DCTEST.Measure(allPins, VI_FORCE_I, 0.03,0.1,0.1,0,VI_MEASURE_I,0.3,1,0.1,VI_CONNECT_BEFORE,M1DResults,SimulatedValueM);

    // Validate SetMeasureIRange failed in VIS72_VI_CFM::Write
    // While setting the new IMeasure range of 500mA, the VForce range is automatically adjusted. This causes the programmed VForce value to be outside the new VForce range
    DCTEST.Measure(allPins, VI_FORCE_V, 18,18.3,1.0,-0.1,VI_MEASURE_I,0.2,1,0.1,VI_CONNECT_AND_DISCONNECT,M1DResults,SimulatedValueM);

    // Validate WriteGateState failed in VIS72_VI_CFM::Write
    // Not allowed to gate while VI_DISCONNECTED.
    DCTEST.Measure(allPins, VI_FORCE_V, 5,5.3,1.0,-0.1,VI_MEASURE_I,0.2,1,0.1,VI_DISCONNECT_AFTER,M1DResults,SimulatedValueM);
}
#endif // TEST_CFM_CONNECT

#ifdef TEST_SWITCH_FROM_FORCEV_TO_FORCEI
TEST(Switch_From_ForceV_To_ForceI)
{
    printf("Start! TEST(Switch_From_ForceV_To_ForceI)\n");

    PinML const pin1("pin1");
    // Connect first
    VI.Force(pin1, VI_FORCE_V, 2_V, 2_V, 1_A, 1_A, 0_mA, VI_FORCE_APPLY);

    // For transitioning from ForceV to ForceI, do gate off and disconnect
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);

    // NOTE: Additional call required on PMVIx while in GateOff/Disconnect state to transition from FORCE_V to FORCE_I (or vice-versa)
    VI.Force(pin1, VI_FORCE_I, 15_mA, 15_mA, -2.5_V, -2.5_V, 0_V, UTL_VOID);
    VI.Force(pin1, VI_FORCE_I, 15_mA, 15_mA, -2.5_V, -2.5_V, 0_V, VI_FORCE_APPLY);

    // Restore
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);
}
#endif // TEST_SWITCH_FROM_FORCEV_TO_FORCEI

#ifdef TEST_SWITCH_FROM_FORCEI_TO_FORCEV
TEST(Switch_From_ForceI_To_ForceV)
{
    printf("Start! TEST(Switch_From_ForceI_To_ForceV)\n");

    PinML const pin1("pin1");
    // Connect first
    VI.Force(pin1, VI_FORCE_I, 15_mA, 15_mA, -2.5_V, -2.5_V, 0_V, VI_FORCE_APPLY);

    // For transitioning from ForceI to ForceV, do gate off and disconnect
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);

    // NOTE: Additional call required on PMVIx while in GateOff/Disconnect state to transition from FORCE_I to FORCE_V (or vice-versa)
    VI.Force(pin1, VI_FORCE_V, 2_V, 2_V, 1_A, 1_A, 0_mA, UTL_VOID);
    VI.Force(pin1, VI_FORCE_V, 2_V, 2_V, 1_A, 1_A, 0_mA, VI_FORCE_APPLY);

    // Restore
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pin1);
}
#endif // TEST_SWITCH_FROM_FORCEI_TO_FORCEV

#ifdef TEST_GET_HARDWARE_INFO
TEST(GetHardwareInfo)
{
    printf("Start! TEST(GetHardwareInfo)\n");

    int slot = 7;
    BoolS slotValid;

    // Test SYS.GetHardwareType
    StringS1D hwtype = SYS.GetHardwareType(slot, slotValid);
    std::cout << hwtype << ": HardwareType 'PMVIxCBIT,PMVIx'" << std::endl;
    std::string _hwtype1(hwtype[0]);

    // Test SYS.TesterBoardInfo
    BoardInfoStruct boardInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);

    CHECK_EQUAL(true,        slotValid);
    CHECK_EQUAL(1534,        boardInfo.PartNumber);
    CHECK_EQUAL("",          boardInfo.Revision);
    CHECK_EQUAL("PHX_PMVIx", boardInfo.PartName);
}
#endif // TEST_GET_HARDWARE_INFO

#ifdef TEST_GCOV_IMPORVING
TEST(GcovImproving)
{
    printf("Start! TEST(GcovImproving)\n");

    PinML const pin2("pin2");
    PinML const pin4("pin4");
    PinML const pins_g_1("pinGroupAll1");
    PinML const pins("pinGroupAll4");
    PinML const Odd1pins("pinGroupOdd1");
    PinML const ch1pin("channel_VI_1");
    PinML const ch2pin("channel_VI_2");

    /* force */
    // PrVForce->Validate in VIS72_VI_FORCEV_SETUP::Validate
    // Value out of range
    VI.Force(pins, VI_FORCE_V, 20.1, 20, 0.025, -0.025);

    // ValidateVForceAgainstVRange in VIS72_VI_FORCEV_SETUP::Validate
    // Force voltage value out of constrained range
    VI.Force(pins, VI_FORCE_V, 2.0, -1.9, 0.025, -0.025);

    // PrIClampMin->Validate in VIS72_VI_FORCEV_SETUP::Validate
    // Value out of range
    VI.Force(pins, VI_FORCE_V, 2.0, 2.1, 0.025, 0.05);

    // ValidateIClamps in VIS72_VI_FORCEV_SETUP::Validate
    // PMVIx: VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.
    VI.Force(pins, VI_FORCE_V, 2.0, 2.1, 0.0000005, -0.0000001); 

    {
        // VIS72_VI_FORCEV_SETUP::ValidateVForceAgainstVRange
        // Force voltage value out of range
        FloatM1D force(pins.GetNumPins(), 2.8);
        force[SITE_1][0] = 2.7;
        FloatM1D range(pins.GetNumPins(), 2.0);
        range[SITE_1][0] = 1.9;
        VI.ForceV(pins, force, range);
    }

    // ValidateIClamps in VIS72_VI_FORCEV_SETUP::Validate with UTL_VI_SET_ICLAMPS_TASK
    // VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.
    double biggestValuePosClamp(0.0000003);
    double biggestValueNegClamp(-0.0000003);
    double offset(biggestValuePosClamp/100);

    FloatM1D maxclamp(pins.GetNumPins(), biggestValuePosClamp);
    maxclamp[SITE_1][0] = biggestValuePosClamp + offset;
    FloatM1D minclamp(pins.GetNumPins(), biggestValueNegClamp+offset);
    minclamp[SITE_1][0] = biggestValueNegClamp + offset*2;
    VI.SetClampsI(pins, maxclamp, minclamp);

    /* measure */
    {
        // VIS72_VI_MEASURE_SETUP::Validate VI_PR_MEASURE_MODE
        // Value out of range
        VIMeasureModeM mode(2);
        VI.StartMeasure(pins, VI_MEASURE_I, mode, 0.08, 1, 1e-3, 1);
    }

    // VIS72_VI_MEASURE_SETUP::Validate VI_PR_MEASURE_VRANGE
    // Value out of range
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 26, 1, 1e-3);

    {
        // VIS72_VI_MEASURE_SETUP::Validate VI_PR_MEASURE_MODE 
        // Inconsistent pin and data sizes 
        VIMeasureModeM mode(2);
        VI.StartMeasure(pins, VI_MEASURE_V, mode);
    }

    // VIS72_VI_MEASURE_SETUP::Write
    // Measure current range outside force current range.
    VI.ForceI(pins, 0.08);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, -0.005, 1, 1e-3, 1);

    {
        // CheckValues_SetMeasureIRange
        // Measure current range outside allowed range.
        FloatM1D range(pins.GetNumPins(), 0.02);
        range[SITE_1][1] = 2.0;
        VI.SetMeasureIRange(pins, range);
    }

    {
        // Test StartMeasure using different value of meas_conf/avt_count/range between first one and second one
        UnsignedM1D sampleavgcount(pins.GetNumPins(), 4);
        sampleavgcount[SITE_1][1] = 16;
        FloatM1D range(pins.GetNumPins(), 0.06);
        range[SITE_1][1] = 20;
        VI.StartMeasure(pins, VI_MEASURE_V, VIMeasureModeM1D(pins.GetNumPins(), VI_MEASURE_SAMPLES), range, UnsignedM1D(pins.GetNumPins(), UTL_VOID), FloatM1D(pins.GetNumPins(), 1e-3), sampleavgcount);
    }

    // Test SetSamplesAverageCount with non-scalar SamplesAverageCount
    UnsignedM1D sampleavgcount(pins_g_1.GetNumPins(), 1);
    sampleavgcount[SITE_1][1] = 16;
    VI.SetSamplesAverageCount(pins_g_1, sampleavgcount);
    
    // Test StartMeasure with tmp_goal is GOAL_MULTI_SAMPLE and sample_goal is GOAL_SINGLE_SAMPLE 
    FloatM1D range(pins_g_1.GetNumPins(), 0.02);
    FloatM1D delay(pins_g_1.GetNumPins(), 1e-3);
    VIMeasureModeM1D meas_mode(pins_g_1.GetNumPins(), VI_MEASURE_SAMPLES);
    UnsignedM1D samples(pins_g_1.GetNumPins(), 1);
    samples[SITE_1][1] = 20;
    VI.SetMeasureSamples(pins_g_1, samples);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, meas_mode, range, samples, delay, sampleavgcount);

    // Test StartMeasure with triggerStart=CONNECT_ON
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS syncRefName("Sync1");
    PinML trigpin("sysTrigOut12");
    SYS.ConnectSyncRef(trigpin, syncRefName);
 
    VI.ConnectMeasureTrigger(pin4, VI_TRIGGER_START, syncRefName);
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pin4, VI_TRIGGER_START));
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(pin4));
    CHECK_EQUAL(syncRefName, VI.GetMeasureTriggerSyncRef(pin4, VI_TRIGGER_START));

    // PCL
    VI.ForceI(pin4, 0.08);
    VI.StartMeasure(pin4, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    // PVM
    VI.StartMeasure(pin4, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    // DPS
    VI.SetAccuracy(pin4, VI_ACCURACY_LOW);
    VI.StartMeasure(pin4, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 1, 1e-3);
    VI.ClearMeasurements(pin4);
    
    // Test StartMeasure with tmp_goal is GOAL_XMORF_SAMPLE; sample_goal is GOAL_TRIGGER
    sampleavgcount[SITE_1][1] = 1;
    VI.SetSamplesAverageCount(pins_g_1, sampleavgcount);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, meas_mode, range, samples, delay, sampleavgcount);

    // Test StartMeasure with tmp_goal is GOAL_SINGLE_SAMPLE; sample_goal is GOAL_TRIGGER
    samples[SITE_1][1] = 1;
    VI.SetMeasureSamples(pins_g_1, samples);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, meas_mode, range, samples, delay, sampleavgcount);

    // Test StartMeasure with triggerStep=CONNECT_ON
    VI.ConnectMeasureTrigger(pin4, VI_TRIGGER_STEP, syncRefName);
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pin4, VI_TRIGGER_STEP));
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(pin4));
    CHECK_EQUAL(syncRefName, VI.GetMeasureTriggerSyncRef(pin4, VI_TRIGGER_STEP));

    // PCL 
    VI.StartMeasure(pin4, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    // DPS
    VI.StartMeasure(pin4, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    // PVM
    VI.SetAccuracy(pin4, VI_ACCURACY_HIGH);
    VI.StartMeasure(pin4, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 1, 1e-3);
    VI.DisconnectMeasureTrigger(pin4, VI_TRIGGER_STEP);
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pin4, VI_TRIGGER_STEP));
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pin4, VI_TRIGGER_START));
    VI.ClearMeasurements(pin4);

    // Test StartMeasure with tmp_goal is GOAL_TRIGGER; sample_goal is GOAL_SINGLE_SAMPLE
    VI.ConnectMeasureTrigger(pin2, VI_TRIGGER_START, syncRefName);
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pin2, VI_TRIGGER_START));
    CHECK_EQUAL(syncRefName, VI.GetMeasureTriggerSyncRef(pin2, VI_TRIGGER_START));

    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    // Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.
    VI.StartMeasure(pins_g_1, VI_MEASURE_V, meas_mode, range, samples, delay, sampleavgcount);
    VI.DisconnectMeasureTrigger(pin2, VI_TRIGGER_START);
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pin2, VI_TRIGGER_STEP));
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pin2, VI_TRIGGER_START));
    VI.ClearMeasurements(pins_g_1);

    /* support */
    // Test getFvSettlingTime
    const double       CLOAD_80nF(80.0e-9);   // 80 nF
    const double       CLOAD_500uF(500.0e-9); // 500 nF
    // cloadIndex = 1
    VI.SetBandwidthV (pins, VI_COMP_MIN_OVERSHOOT,CLOAD_80nF);
    VI.ForceV(pins, 2.8, 2.81);
    // cloadIndex = 2
    VI.SetBandwidthV (pins, VI_COMP_MIN_OVERSHOOT, CLOAD_500uF);
    VI.ForceV(pins, 2.7, 2.71);
    // cloadIndex = 3
    VI.SetBandwidthV (pins, VI_COMP_MIN_OVERSHOOT, CLOAD_1uF);
    VI.ForceV(pins, 2.6, 2.61);

    //*****Improve vis72_vi_connect GCOV*****//
    // UTL_VI_CONNECT_DZ_TASK:propMgr->ValidateProperty failure case in VIS72_VI_CONNECT_SETUP::Validate
    // Value out of range
    VI.ConnectDZ(pins, VI_MODE_REMOTE_HIZ); 

    // PinIter CheckValues_Connect failure case in VIS72_VI_CONNECT_SETUP::Connect
    // Invalid parameter
    VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_TO_DUT);
    VIConnectModeM1D modeM1D(pins.GetNumPins());
    modeM1D[SITE_1] = VI_MODE_LOCAL;
    modeM1D[SITE_2] = VI_MODE_VM;
    VI.Connect(pins, pathM1D, modeM1D);
    VI.Disconnect(pins);

    // connectHsModeNew != VI_MODE_THROUGH && gateState is GATE_ON in VIS72_VI_CONNECT_SETUP::ConnectDps
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Disconnect(pins);

    // pclInUse = true in VIS72_VI_CONNECT_SETUP::ConnectPcl
    // Connect same PCL to multiple channels.  
    VI.ForceI(Odd1pins, 0.01);    
    VI.Connect(Odd1pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Disconnect(Odd1pins);

    // For case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK/UTL_VI_SOURCE_TRIGGER_CONNECT_TASK
    // type is not VI_TRIGGER_START and VI_TRIGGER_STEP in VIS72_VI_TRIGGER_CONNECT::Validate
    // Unsupported Trigger Type: VI_TRIGGER_GATE
    VI.ConnectSourceTrigger(pins, VI_TRIGGER_GATE, syncRefName);
    CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE));
    CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE));
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_GATE, syncRefName);

    // For case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, 
    // type is not VI_TRIGGER_START and VI_TRIGGER_STEP in VIS72_VI_TRIGGER_CONNECT::Validate
    // Unsupported Trigger Type: VI_TRIGGER_GATE  
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
    CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE));
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_GATE);


    // For case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK/UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK in VIS72_VI_TRIGGER_CONNECT::Write
    VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, syncRefName);
    CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL(syncRefName, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START));

    VI.ConnectSourceTrigger(pins, VI_TRIGGER_STEP, syncRefName);
    CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL(syncRefName, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);
    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP));

    // ((boardChannel%24)/8) = 1 in VIS72_VI_ABUS_CONNECT_SETUP::Write
    PinM dvmPin = "dvmpin";
    CHECK( dvmPin.Valid() );
    PinM pin("channel_VI_9");
    Sites SavedSites = ActiveSites;

    DMM.Initialize                       (dvmPin);
    DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmPin, 10);

    for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
    {
        SITE current_site = site_iter.GetValue();// GetValue returns the current SITE
        RunTime.SetActiveSites(current_site);
        SYS.Connect(pin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        VI.Gate(pin, VI_GATE_ON);
        // For (connectPathOld != connectPath) && (VI_GATE_ON == gate_state) in VIS72_VI_CONNECT_SETUP::CheckValues_Connect
        // It is not allowed to connect when gate is ON 
        VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pin, VI_GATE_OFF_HIZ);
        VI.Disconnect(pin);
        SYS.Disconnect(pin, dvmPin);
    }
    RunTime.SetActiveSites(SavedSites);

    // case UTL_ABUS_CONNECT_TASK, gatestate is VI_GATE_ON in VIS72_VI_ABUS_CONNECT_SETUP::Write
    // query.Mode is not SYS_VI_MODE_LOCAL, SYS_VI_MODE_REMOTE, SYS_VI_MODE_VM in VIS72_VI_ABUS_CONNECT_QUERY::Read
    for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
    {
        VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pin, VI_GATE_ON);
        SITE current_site = site_iter.GetValue();// GetValue returns the current SITE
        RunTime.SetActiveSites(current_site);
        // It is not allowed to do SYS.Connect when gate is ON
        SYS.Connect(pin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect(pin, dvmPin);
        // Invalid connect mode specified
        SYS.Connect(pin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect(pin, dvmPin);
        VI.Gate(pin, VI_GATE_OFF_HIZ);
        VI.Disconnect(pin);
    }
    RunTime.SetActiveSites(SavedSites);    

    // UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() is true in VIS72_VI_GATE_STATE::GateOnDpsGanged
    SEQ.DeleteAll();
    SEQ.BeginRecording("MySeq_vi_GCOVTest");
    {
        VI.SetConfig(ch1pin, 6.0, 1.0);
        VI.Connect(ch1pin, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(ch1pin, VI_GATE_ON);
        VI.Disconnect(ch1pin);
    }
    SEQ.EndRecording();   
    SEQ.DeleteAll(); 

    //*****Improve vis72_vi_config GCOV*****//
    // if (VI_GATE_ON == gateState) is true in VIS72_VI_CONFIG_SETUP::WriteConfig
    // It is not allowed to config when gate is ON.    
    VI.Connect(ch1pin, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(ch1pin, VI_GATE_ON);
    VI.SetConfig(ch1pin, 6.0, 1.0);
    VI.Disconnect(ch1pin);

    // if (VI_DISCONNECTED != connectPath) is true in VIS72_VI_CONFIG_SETUP::WriteConfig
    // It is not allowed to config when not disconnected.
    VI.Gate(ch1pin, VI_GATE_OFF_HIZ);
    VI.Connect(ch1pin, VI_TO_DUT, VI_MODE_LOCAL);
    VI.SetConfig(ch1pin, 6.0, 1.0);
    VI.Disconnect(ch1pin);

    // VI_ACCURACY_LOW for slave in VIS72_VI_CONFIG_SETUP::WriteConfig
    VI.SetAccuracy(ch1pin, VI_ACCURACY_LOW);
    VI.SetAccuracy(ch2pin, VI_ACCURACY_LOW);
    VI.SetConfig(ch1pin, 6.0, 2.0);
    // if (0 != numSlavesOld) is true in VIS72_VI_CONFIG_SETUP::WriteConfig
    // It is not allowed to config if currently ganged.
    VI.SetConfig(ch1pin, 6.0, 1.0);
    VI.SetConfigIndependent(ch1pin);    
}
#endif // TEST_GCOV_IMPORVING
