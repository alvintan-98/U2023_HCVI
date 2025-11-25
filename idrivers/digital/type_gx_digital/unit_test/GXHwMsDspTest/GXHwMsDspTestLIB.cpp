#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include <config/phx_gx1/GX1Globals.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <testerbus/resource/SitelessHwResource.h>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;
using namespace std;

////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

////////////////////////////////////////////////////////////////////////////////
static std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

//------------------------------------------------------------------------------
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////

namespace {
    bool systemFail = false;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}

//------------------------------------------------------------------------------
static bool isOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//------------------------------------------------------------------------------
static bool isSim()
{
    static bool val = LTXC::Core::TesterBusIf().isSimMode();
    return val;
}

////////////////////////////////////////////////////////////////////////////////
static bool getBoolVariable(const char* name)
{
    BoolM result(false);
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = expr.GetBoolValue();
        }
    }
    return result == true;
}

//------------------------------------------------------------------------------
static int getIntVariable(const char* name)
{
    IntM result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = expr.GetIntValue();
        }
    }
    return result[ActiveSites.Begin().GetValue()];
}

////////////////////////////////////////////////////////////////////////////////
static void Breakpoint(const char* file, int line, const char* func, const char* label)
{
    char msg[512];
    char name[512];

    snprintf(name, 512, "%s", label);
    snprintf(msg, 512, "Breakpoint \"%s\" at %s:%i", label, func, line);

    if (RunTime.BreakpointActive(name))
    {
        RunTime.Breakpoint(name, msg);
    }

    snprintf(name, 512, "%s:%s:%i", label, func, line);
    if (RunTime.BreakpointActive(name))
    {
        RunTime.Breakpoint(name, msg);
    }
}

//------------------------------------------------------------------------------
static void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

//------------------------------------------------------------------------------
#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name))

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if ((getBoolVariable(mTestName.c_str())) && (!systemFail))
        {
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (getBoolVariable(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
static void compare2Arrays(UnsignedM1D& array1, UnsignedM1D& array2, uint32_t mask = 0xFFFFFFFF)
{
    uint result = true;
    uint32_t numWords = min(array1.GetSize(), array2.GetSize());

    printf("\nComparing 2 arrays\n\n");

    printf("Site WordNo   array1                            array2                            diff\n");
    printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE site = *siteItr;

        for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
        {
            uint32_t expectWord = mask & array1[site][wordNo];
            uint32_t actualWord = mask & array2[site][wordNo];
            uint32_t diffWord = expectWord ^ actualWord;

            printf("%4d%7d   ", site, wordNo);

            for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
            {
                uint32_t bit = (expectWord >> (31 - bitNo)) & 0x00000001;
                printf("%d", bit);
            }
            printf("  ");

            for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
            {
                uint32_t bit = (actualWord >> (31 - bitNo)) & 0x00000001;
                printf("%d", bit);
            }
            printf("  ");

            for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
            {
                uint32_t bit = (diffWord >> (31 - bitNo)) & 0x00000001;
                printf("%c", bit[".F"]);
            }
            printf("\n");
        }
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static bool compareData(UnsignedM1D& expectData, UnsignedM1D& actualData, uint32_t mask = 0xFFFFFFFF)
{
    uint result = expectData.GetSize() == actualData.GetSize();

    uint32_t numWords = min(expectData.GetSize(), actualData.GetSize());
    if (!isSim())
    {
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()) && (result == true); ++siteItr)
        {
            uint32_t printLimit = 1024;
            SITE site = *siteItr;
            for (uint32_t wordNo = 0; (wordNo < numWords) && (result == true); wordNo++)
            {
                uint32_t expectWord = mask & expectData[site][wordNo];
                uint32_t actualWord = mask & actualData[site][wordNo];
                if (expectWord != actualWord)
                {
                    result = false;
                }
            }
        }
    }

    if (result == false)
    {
        printf("\nData Compare\n\n");

        printf("Site WordNo   expect                            actual                            diff\n");
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            uint32_t printLimit = 64;

            SITE site = *siteItr;

            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                uint32_t expectWord = mask & expectData[site][wordNo];
                uint32_t actualWord = mask & actualData[site][wordNo];
                uint32_t diffWord = expectWord ^ actualWord;

                if (!printLimit)
                {
                    printf("more ...\n");
                    break;
                }
                else
                {
                    if (expectWord != actualWord)
                    {
                        printf("%4d%7d   ", site, wordNo);

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (expectWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("  ");

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (actualWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("  ");

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (diffWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("\n");

                        printLimit--;
                    }
                }
            }
            printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
        }

    }

    return result;
}

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

////////////////////////////////////////////////////////////////////////////////
static uint32_t calculateBitMask(const PinML& pinML)
{

    uint32_t mask = 0;
    uint32_t bitNo = 0;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(getHwAttr());
    //iPins.DisableInvalidPins();

    SiteIter siteIter = ActiveSites.Begin();
    SITE siteNo = siteIter.GetValue();

    for (bitNo = 0; bitNo < numPins; bitNo++)
    {
        const utl_PinSRec& pinSrec = iPins.GetFilteredPinRec(siteNo, numPins - bitNo - 1);

        if (pinSrec.Valid())
        {
            mask |= (1 << bitNo);
        }
    }

    return mask;
}

////////////////////////////////////////////////////////////////////////////////
static void hwDump(const char* file, int line, const char* func, const char *msg, PinML allPins)
{
    std::set<RegisterBus*> buses;
    if (getBoolVariable("HWDUMP"))
    {
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(getHwAttr());

        for (LTXC::Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            buses.insert(segItr->currRegisterBus());
        }

        for (std::set<RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++)
        {
            RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();

            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(*bus);

            printf("\n");
            printf("+===================================================================================+\n");
            printf("|                   Hardware setup segment %3d at line %4d                         |\n", bus->getUid(), line);
            printf("+-----------------------------------------------------------------------------------+\n");
            printf(":                                                                                   :\n");

            if (getBoolVariable("DUMP_DSPG_SETUP"))
            {
                uint32_t vDSPSOT_PTR = (reg.read(DSPSOT_PTR) & DSPSOT_PTR_ADR);
                uint32_t vDSPSOT_LEN = (reg.read(DSPSOT_LEN) >> DSPSOT_LEN_LGTH_OFFSET) & DSPSOT_LEN_LGTH;
                uint32_t vDSPSOT_EN = (reg.read(DSPSOT_LEN) >> DSPSOT_LEN_EN_OFFSET) & 1;

                printf("  Prime   : %8s                   (DSPSOT_EN  = %08X)\n", vDSPSOT_EN ? "True" : "False", vDSPSOT_EN);
                printf("  Pointer : %8d  (0x%08X)     (DSPSOT_PTR = %08X)\n", vDSPSOT_PTR * 8, vDSPSOT_PTR * 8, vDSPSOT_PTR);
                printf("  Length  : %8d  (0x%08X)     (DSPSOT_LEN = %08X)\n", vDSPSOT_LEN * 4, vDSPSOT_LEN * 4, vDSPSOT_LEN);
                printf("\n");

                uint32_t numEntries = vDSPSOT_LEN;
                reg.write(VMEM_DAT_P, vDSPSOT_PTR * 8);

                printf("  DSPG Segment Order Table:\n");
                printf("  %4s %19s %16s %16s %16s %16s %8s %8s %-8s\n", "Type", "Vector Address", "Num Channels", "Num Modules", "Loop Count", "Loop Length", "Last", "", "Raw");
                printf("  %4s %19s %16s %16s %16s %16s %8s %8s %8s %8s %8s %8s\n", "----", "--------------", "------------", "------------", "----------", "-----------", "----", "", "--------", "--------",
                        "--------", "--------");

                for (uint32_t entryNo = 0; entryNo < numEntries; entryNo++)
                {
                    uint32_t val[4];
                    val[0] = reg.read(VMEM_DAT);
                    val[1] = reg.read(VMEM_DAT);
                    val[2] = reg.read(VMEM_DAT);
                    val[3] = reg.read(VMEM_DAT);

                    uint32_t start_address = (val[0] >> 0) & 0xFFFFFFFF;
                    //uint32_t num_channels = (val[1] >> 0) & 0x7F;
                    uint32_t type = (val[1] >> 24) & 0x3F;
                    uint32_t mode_no = 0;
                    uint32_t num_modules = 0;

                    if (type == 2)
                    {
                        mode_no = (val[1] >> 0) & 0x3;
                        num_modules = (val[1] >> 3) & 0xF;
                        //num_channels = num_modules * (1 << mode_no);
                    }

                    uint32_t loop_count = (val[2] >> 0) & 0xFFFFFFFF;
                    uint32_t loop_length = (val[3] >> 0) & 0x00FFFFFF;
                    uint32_t is_last = ((val[3] >> 24) & 0xFF) == 0xe;

                    printf("  %4d %6d (0x%08X) %16d %16d %16d %16d %8d %8s %08X %08X %08X %08X\n", type, start_address, start_address * 8, (1 << mode_no), num_modules, loop_count, loop_length, is_last, "",
                            val[0], val[1], val[2], val[3]);
                }
            }

            if (getBoolVariable("DUMP_MSPG_SETUP"))
            {
                printf("\n");
                printf("  DSPG  MSPG    ID   NCH (master MSPG for DSPG)\n");
                printf("  ----  ----  ----  ----\n");

                for (uint32_t unitNo = 0; unitNo < 8; unitNo++)
                {
                    SitelessHwResource sitelessHwResource;
                    sitelessHwResource |= ResourceManager::Reference().getResourceId(baseRscr + unitNo * 8);
                    reg.setResource(sitelessHwResource);

                    printf("  %4d %5d %5d %5d\n", unitNo, reg.read(DSP_CHN_CFG) & 7, (reg.read(MSP_CHN_CFG) & MSP_CHN_CFG_MSPID) >> MSP_CHN_CFG_MSPID_OFFSET, reg.read(MSP_CHN_CFG) & MSP_CHN_CFG_CHN);
                }

                printf("\n");
                printf("  RSPG  MSPG    ID   NCH (master MSPG for RSPG)\n");
                printf("  ----  ----  ----  ----\n");

                for (uint32_t unitNo = 0; unitNo < 8; unitNo++)
                {
                    SitelessHwResource sitelessHwResource;
                    sitelessHwResource |= ResourceManager::Reference().getResourceId(baseRscr + unitNo * 8);
                    reg.setResource(sitelessHwResource);
                    printf("  %4d %5d %5d %5d\n", unitNo, reg.read(RSP_CHN_CFG) & 7, (reg.read(MSP_CHN_CFG) & MSP_CHN_CFG_MSPID) >> MSP_CHN_CFG_MSPID_OFFSET, reg.read(MSP_CHN_CFG) & MSP_CHN_CFG_CHN);
                }
            }

            if (getBoolVariable("DUMP_MUX_SETUP"))
            {
                printf("\n");
                printf("  pin  module  channel          raw  (Multiplexer)\n");
                printf("  ---  ------  -------    ---------\n");
                for (uint32_t pinNo = 0; pinNo < 64; pinNo++)
                {

                    SitelessHwResource sitelessHwResource;
                    sitelessHwResource |= ResourceManager::Reference().getResourceId(baseRscr + pinNo);
                    reg.setResource(sitelessHwResource);

                    uint32_t regval = reg.read(DAT_SEL_CFG);
                    uint32_t moduleNo = (regval & DAT_SEL_CFG_DSPG) >> DAT_SEL_CFG_DSPG_OFFSET;
                    uint32_t channelNo = (regval & DAT_SEL_CFG_DSPC) >> DAT_SEL_CFG_DSPC_OFFSET;
                    if (moduleNo | channelNo)
                    {
                        printf("   %2d       %d        %d   0x%08X\n", pinNo, moduleNo, channelNo, regval);
                    }
                }
                printf("   any\n");
                printf(" other      %d        %d   0x%08X\n", 0, 0, 0);
            }

            if (getBoolVariable("DUMP_RSPG_SETUP"))
            {
                printf("\n");
                printf("              RSP_SOC       \n");
                printf("       ---------------------\n");
                printf("    No Enable Length Address RSP_IPTR RSP_STPC \n");
                printf("  ---- ------ ------ ------- -------- --------\n");

                for (uint32_t unitNo = 0; unitNo < 8; unitNo++)
                {
                    SitelessHwResource sitelessHwResource;
                    sitelessHwResource |= ResourceManager::Reference().getResourceId(baseRscr + unitNo * 8);
                    reg.setResource(sitelessHwResource);

                    uint32_t vRSP_SOC = reg.read(RSP_SOC);
                    uint32_t vRSP_IPTR = reg.read(RSP_IPTR);
                    uint32_t vRSP_STPC = reg.read(RSP_STPC);
                    uint32_t enable = (vRSP_SOC >> 30) & 1;
                    uint32_t segment_length = ((vRSP_SOC >> 16) & 0x3FF) + 1;
                    uint32_t pattern_start_address = (vRSP_SOC >> 0) & 0x3FF;
                    printf("  %4d %6s %6d %7d %8d %8d\n", unitNo, enable ? "Yes" : "No", segment_length, pattern_start_address, vRSP_IPTR, vRSP_STPC);
                }
            }

            if (getBoolVariable("DUMP_MISC"))
            {
                printf("\n");
                printf("%6s%10s%10s%10s%10s%10s%10s\n", "Unit", "MSP_IPTR", "DSP_IPTR", "DSP_ISEG", "DSP_STPC", "RSP_IPTR", "RSP_STPC");
                printf("%6s%10s%10s%10s%10s%10s%10s\n", "----", "--------", "--------", "--------", "--------", "--------", "--------");
                for (uint32_t unitNo = 0; unitNo < 8; unitNo++)
                {
                    SitelessHwResource sitelessHwResource;
                    sitelessHwResource |= ResourceManager::Reference().getResourceId(baseRscr + unitNo * 8);
                    reg.setResource(sitelessHwResource);
                    printf("%6d%10d%10d%10d%10d%10d%10d\n", unitNo, reg.read(MSP_IPTR), reg.read(DSP_IPTR), reg.read(DSP_ISEG), reg.read(DSP_STPC), reg.read(RSP_IPTR), reg.read(RSP_STPC));

                }
            }
            printf(":                                                                                   :\n");
            printf("|                        End of hardware setup segment %4d                         |\n", bus->getUid());
            printf("+-----------------------------------------------------------------------------------+\n");
        }

        Breakpoint(file, line, func, string("DUMP::") + string(msg));
    }
}
#define HWDUMP(msg,pins) hwDump(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg,pins)

////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Loaded  Sites = " << LoadedSites << endl;
    cout << endl;
}

////////////////////////////////////////////////////////////////////////////////
TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);
    if (getBoolVariable(testName.c_str()))
    {
        FloatM LoLimit(1), HiLimit(6);
        FloatS FI1(1 mA), FI2(25 mA);
        TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
        CHECK(CheckEven == TM_PASS);
        TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
        CHECK(CheckOdd == TM_PASS);
        if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
            systemFail = true;
        }
        ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    }
}

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(SimpleBurst)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.SetTimeout(2);
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        string burstName = testName;
        bool   persite = false;
        if (getBoolVariable("PerSite")) {
            burstName += "PerSite";
            persite = true;
        }

        DIGITAL.SetJSRIAddress(persite ? "pat1_ps.Stop" : "pat1.Stop");
        TMResultM expectResult = TM_PASS;


        BREAKPOINT("BTP");

        TMResultM result = DIGITAL.TestPattern(burstName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 258;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        BREAKPOINT("ATP");

        DIGITAL.ClearAllSends();
        ev_RunTime.Zap();
    }
}
#endif

/////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspRegCapt)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        UnsignedM expectCycles = 0;
        UnsignedM counter = 0;

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);
        UnsignedM1D captData(maxWords);

        uint32_t bitMask = calculateBitMask("InPins") & calculateBitMask("OutPins");

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? (1 << i) : -1;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelCapture("OutPins", "Capt", "CaptRef", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.StartCapture("Capt");
        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        StringM label;

        string burstName = testName;
        bool   persite = false;
        if (getBoolVariable("PerSite")) {
            burstName += "PerSite";
            persite = true;
        }

        if (getBoolVariable("Verbose")) cout<<"Burst " <<burstName <<endl;

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {

            SITE site = (*siteItr);

            switch (site)
            {
                case SITE_1:
                    expectCycles[site] = 333;
                    label[site] = (persite ? "pat3_ps.site1" : "pat3.site1");
                    break;
                case SITE_2:
                    expectCycles[site] = 325;
                    label[site] = (persite ? "pat3_ps.site2" : "pat3.site2");
                    break;
                case SITE_3:
                    expectCycles[site] = 317;
                    label[site] = (persite ? "pat3_ps.site3" : "pat3.site3");
                    break;
            }
        }

        Sites savedSites = ActiveSites;

        ////////////////////////////////////////////////////////////////////////////
        //  Permutations
        ////////////////////////////////////////////////////////////////////////////
        for (uint32_t combinationNo = 1; combinationNo < 8; combinationNo++)
        {
            ////////////////////////////////////////////////////////////////////////
            // Temporarily debugging
            if (!getBoolVariable("PerSite"))
            {
                RunTime.SetActiveSites(savedSites);
                if (combinationNo < 2)
                {
                    expectCycles = 333;
                    label = "pat3.site1";

                }
                else if (combinationNo < 4)
                {
                    expectCycles = 325;
                    label = "pat3.site2";
                }
                else if (combinationNo < 8)
                {
                    expectCycles = 317;
                    label = "pat3.site3";
                }
                // cout<< "Label: " << label <<endl;
            }

            ////////////////////////////////////////////////////////////////////////
            Sites sites;
            if (combinationNo & 1) sites += SITE_1;
            if (combinationNo & 2) sites += SITE_2;
            if (combinationNo & 4) sites += SITE_3;

            RunTime.SetActiveSites(sites);

            if (getBoolVariable("Verbose"))
            {
                cout << "________________________________________________" << endl;
                cout << "Active  Sites = " << sites << endl;
                cout << "Call          = " << label << endl;
                cout << "Expect Cycles = " << expectCycles << endl;
            }
            ////////////////////////////////////////////////////////////////////////
            DIGITAL.SetJSRIAddress(label);
            DIGITAL.StartCapture("Capt");
            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");


            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");
            TMResultM expectResult = TM_PASS;
            TMResultM result;

            DIGITAL.SetTimeout(4);
            result = DIGITAL.TestPattern(burstName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);
                // cout << "Counter = " << counter << endl;
            }

            ////////////////////////////////////////////////////////////////////////
            {
                BoolM timeout = DIGITAL.WaitForCapture("Capt");
                if (timeout.AnyEqual(true))
                {
                    cout<< "Timeout in DIGITAL.WaitForCapture: "<< timeout<<endl;
                    CHECK(false);
                }

            }

            {
                UnsignedM wordCount = 0;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, UTL_VOID);
                if (isOnTester()) CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("Capt", captData, UTL_VOID);
            CHECK_EQUAL(true, compareData(sendData, captData, bitMask));
            if (getBoolVariable("Verbose")) compare2Arrays(sendData, captData, bitMask);

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("ATP");
            HWDUMP("ATP", "AllPins");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }

        RunTime.SetActiveSites(savedSites);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

    }
}
#endif

/////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspRegCaptWithCpuLoop)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t numLoops = getIntVariable("NumLoops");
        uint32_t maxWords = 32;
        UnsignedM expectCycles = 0;
        UnsignedM numCyclesPerLoop = 0;
        UnsignedM counter = 0;

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);
        UnsignedM1D captData(maxWords);

        uint32_t bitMask = calculateBitMask("InPins") & calculateBitMask("OutPins");

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = ~(i ? (1 << i) : -1);
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelCapture("OutPins", "Capt", "CaptRef", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.StartCapture("Capt");
        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        string burstName = testName;
        bool   persite = false;
        if (getBoolVariable("PerSite")) {
            burstName += "PerSite";
            persite = true;
        }

        if (getBoolVariable("Verbose")) cout<<"Burst " <<burstName <<endl;

        StringM label;

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {

            SITE site = (*siteItr);

            switch (site)
            {
                case SITE_1:
                    expectCycles[site] = 313;
                    numCyclesPerLoop[site] = 64;
                    label[site] = (persite ? "pat2_ps.site1" : "pat2.site1");
                    break;
                case SITE_2:
                    expectCycles[site] = 305;
                    numCyclesPerLoop[site] = 56;
                    label[site] = (persite ? "pat2_ps.site2" : "pat2.site2");
                    break;
                case SITE_3:
                    expectCycles[site] = 297;
                    numCyclesPerLoop[site] = 48;
                    label[site] = (persite ? "pat2_ps.site3" : "pat2.site3");
                    break;
            }

        }

        Sites savedSites = LoadedSites;
        ////////////////////////////////////////////////////////////////////////////
        //  Permutations
        ////////////////////////////////////////////////////////////////////////////
        for (uint32_t combinationNo = 1; combinationNo < 8; combinationNo++)
        {
            ////////////////////////////////////////////////////////////////////////
            // Temporarily debugging
            RunTime.SetActiveSites(savedSites);

            if (getBoolVariable("PerSite"))
            {
                for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
                {

                    SITE site = (*siteItr);

                    switch (site)
                    {
                        case SITE_1:
                            expectCycles[site] = 313;
                            numCyclesPerLoop[site] = 64;
                            label[site] = "pat2_ps.site1";
                            break;
                        case SITE_2:
                            expectCycles[site] = 305;
                            numCyclesPerLoop[site] = 56;
                            label[site] = "pat2_ps.site2";
                            break;
                        case SITE_3:
                            expectCycles[site] = 297;
                            numCyclesPerLoop[site] = 48;
                            label[site] = "pat2_ps.site3";
                            break;
                    }

                }
            }
            else
            {
                if (combinationNo < 2)
                {
                    expectCycles = 313;
                    numCyclesPerLoop = 64;
                    label = "pat2.site1";

                }
                else if (combinationNo < 4)
                {
                    expectCycles = 305;
                    numCyclesPerLoop = 56;
                    label = "pat2.site2";
                }
                else if (combinationNo < 8)
                {
                    expectCycles = 297;
                    numCyclesPerLoop = 48;
                    label = "pat2.site3";
                }
            }

            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);

            ////////////////////////////////////////////////////////////////////////
            Sites sites;
            if (combinationNo & 1) sites += SITE_1;
            if (combinationNo & 2) sites += SITE_2;
            if (combinationNo & 4) sites += SITE_3;

            RunTime.SetActiveSites(sites);
            if (getBoolVariable("Verbose"))
            {
                cout <<"________________________________________________"<<endl;
                cout << "Active  Sites = " << sites << endl;
                cout << "Call          = " << label << endl;
                cout << "Expect Cycles = " << expectCycles << endl;
            }


            ////////////////////////////////////////////////////////////////////////
            DIGITAL.SetJSRIAddress(label);
            DIGITAL.StartCapture("Capt");
            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            TMResultM expectResult = TM_NOTEST;
            TMResultM result;

            DIGITAL.SetTimeout(2);
            result = DIGITAL.TestPattern(burstName.c_str(), false, expectResult);

            if (getBoolVariable("CHECK_BURST_RESULT"))
            {
                CHECK_EQUAL(expectResult, result);
            }

            ////////////////////////////////////////////////////////////////////////////
            // Loops
            ////////////////////////////////////////////////////////////////////////////
            for (uint32_t loopNo = 0; loopNo < numLoops; loopNo++)
            {
                if (getBoolVariable("Verbose"))
                {
                    cout << "----    loop " << (loopNo + 1) << " out of  " << numLoops << "    --------------------" << endl;
                }
                ////////////////////////////////////////////////////////////////////////
                if (isOnTester())
                {
                    BoolM flag = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                    BoolM expectFlag = false;
                    if (expectFlag != flag)
                    {
                        cerr << "Cpu Flag expected " << expectFlag << " but it was " << flag << endl;
                        CHECK(false);
                    };
                }

                ////////////////////////////////////////////////////////////////////////
                if (getBoolVariable("CHECK_CYCLE_COUNTER"))
                {
                    UnsignedM counter = 0;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                    CHECK_EQUAL(expectCycles, counter);
                }

                ////////////////////////////////////////////////////////////////////////
                BoolM timeout = DIGITAL.WaitForCapture("Capt");
                CHECK_EQUAL(false, timeout);

                {
                    UnsignedM wordCount = 0;
                    DIGITAL.ReadCaptureWordCount("Capt", wordCount, UTL_VOID);
                    if (isOnTester()) CHECK_EQUAL(maxWords, wordCount);
                }

                DIGITAL.ReadCapture("Capt", captData, UTL_VOID);
                CHECK_EQUAL(true, compareData(sendData, captData, bitMask));
                if (getBoolVariable("Verbose")) compare2Arrays(sendData, captData, bitMask);

                BREAKPOINT("CPULOOP");
                HWDUMP("CPULOOP", "AllPins");

                DIGITAL.StartCapture("Capt");
                DIGITAL.StartSend("RegComp");


                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                {
                    SITE site = (*siteItr);
                    expectCycles[site] += numCyclesPerLoop[site];
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            ////////////////////////////////////////////////////////////////////////
            // Epilogue
            ////////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                BoolM flag = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                BoolM expectFlag = false;
                if (expectFlag != flag)
                {
                    cout << "Cpu Flag Error:  expected " << expectFlag << " but it was " << flag << endl;
                    CHECK(false);
                };
            }

            DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);   // To end loops
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            ////////////////////////////////////////////////////////////////////////
            {
                TMResultM expectResult = TM_PASS;
                CHECK_EQUAL(expectResult, DIGITAL.WaitForPatternResult(expectResult));
            }

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);
            }

            ////////////////////////////////////////////////////////////////////////
            {
                BoolM timeout = DIGITAL.WaitForCapture("Capt");
                CHECK_EQUAL(false, timeout.AnyEqual(true));
            }

            {
                UnsignedM wordCount = 0;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, UTL_VOID);
                if (isOnTester()) CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("Capt", captData, UTL_VOID);
            CHECK_EQUAL(true, compareData(sendData, captData, bitMask));

            if (getBoolVariable("Verbose")) compare2Arrays(sendData, captData, bitMask);

            ////////////////////////////////////////////////////////////////////////

            BREAKPOINT("ATP");
            HWDUMP("ATP", "AllPins");

            if (isSim()) DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

/////////////////////////////////////////////////////////////////////////////////
#if 0
TEST(CleanUp)
{
}
#endif
/////////////////////////////// Done ///////////////////////////////////////////

