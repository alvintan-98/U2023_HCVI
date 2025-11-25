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
#include <array>

#include <config/phx_gx1/GX1Globals.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <testerbus/resource/SitelessHwResource.h>
#include "testerbus/resource/SlotRsrcIter.h"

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

//------------------------------------------------------------------------------
static bool isHUT()
{
    static bool val = UTL::SYS.GetProgramFileName().Length() != 0;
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

static void getUnsignedM(BoolM& input, UnsignedM& output)
{
   for (UTL::SiteIter siteIter = UTL::ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
           output[*siteIter] = input[*siteIter] ? 1 : 0;
   }
}

static void getUnsignedM1D(BoolM1D& input, UnsignedM1D& output)
{
   for (UTL::SiteIter siteIter = UTL::ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
       for (int sz = 0; sz < input.GetSize(); ++sz) {
           output[*siteIter][sz] = input[*siteIter][sz] ? 1 : 0;
       }
   }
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
static uint32_t reverseBits(uint32_t x)
{
    x = ((x & 0x55555555) << 1) | ((x & 0xAAAAAAAA) >> 1);
    x = ((x & 0x33333333) << 2) | ((x & 0xCCCCCCCC) >> 2);
    x = ((x & 0x0F0F0F0F) << 4) | ((x & 0xF0F0F0F0) >> 4);
    x = ((x & 0x00FF00FF) << 8) | ((x & 0xFF00FF00) >> 8);
    x = ((x & 0x0000FFFF) << 16) | ((x & 0xFFFF0000) >> 16);
    return x;
}

////////////////////////////////////////////////////////////////////////////////
static uint32_t calcCrc(string str)
{
    uint8_t* ptr = (uint8_t *) str.c_str();
    uint32_t len = str.length();
    uint32_t crc = 0xFFFFFFFF;

    while (len--)
    {
        crc = crc ^ *ptr++;
        for (int i = 0; i < 8; i++)
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
    }

    return ~crc & 0xFF;
}


////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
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

                printf("  Prime   : %8s                   (DSPSOT_EN  = %08X)\n", (const char*[]
                        )
                        { "False", "True" } [vDSPSOT_EN], vDSPSOT_EN);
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

//      Breakpoint(file, line, func, string("DUMP::") + string(msg));
    }
}
#define HWDUMP(msg,pins) hwDump(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg,pins)

////////////////////////////////////////////////////////////////////////////////
static void dump(const char* file, int line, const char* func, const char* label, const char* burstDebugOpts, const char* dumpBurstInfoOpts, PinML pins="AllPins")
{
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(getHwAttr());

    char msg[512];
    char name[512];

    snprintf(name, 512, "%s::%s::%i", label, func, line);
    snprintf(msg, 512, "Breakpoint \"%s\" at %s:%i", label, func, line);

    loop:
    if (getBoolVariable("DUMP") || RunTime.BreakpointActive(name))
    {
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        for (LTXC::Core::SlotRsrcIter it(iPins.GetFilteredTesterBusResource()); !it.atEnd(); ++it)
        {

            uint32_t slot = it->getSlotId();

            stringstream cmd1;
            cmd1 << "/vobs/idrivers/digital/type_gx_digital/inhouse/BurstDebug.py" << " -slots=" << slot << " -folder=" << getIntVariable("folder")
                 << " "
                 << burstDebugOpts;
            if (isOnTester())
                system(cmd1.str().c_str());

            if (getBoolVariable("DUMP_SEG1") || RunTime.BreakpointActive(name))
            {
                stringstream cmd2;
                cmd2 << "/vobs/idrivers/digital/type_gx_digital/inhouse/DumpBurstInfo.py" << " -slot=" << slot << " -seg=1 " << dumpBurstInfoOpts;
                system(cmd2.str().c_str());
            }

            if (getBoolVariable("DUMP_SEG2"))
            {
                stringstream cmd2;
                cmd2 << "/vobs/idrivers/digital/type_gx_digital/inhouse/DumpBurstInfo.py" << " -slot=" << slot << " -seg=2 " << dumpBurstInfoOpts;
                system(cmd2.str().c_str());
            }

            if (getBoolVariable("DUMP_SEG3"))
            {
                stringstream cmd2;
                cmd2 << "/vobs/idrivers/digital/type_gx_digital/inhouse/DumpBurstInfo.py" << " -slot=" << slot << " -seg=3 " << dumpBurstInfoOpts;
                system(cmd2.str().c_str());
            }

            break;
        }

        if (RunTime.BreakpointActive(name))
        {
            RunTime.Breakpoint(name, msg);
            if (getBoolVariable("LOOP")) goto loop;
        }
    }
}


#define DUMP(burstDebugOpts,dumpBurstInfoOpts) dump(__FILE__,__LINE__,__CLASS_NAME__.c_str(),"DUMP",burstDebugOpts,dumpBurstInfoOpts)


////////////////////////////////////////////////////////////////////////////////
static string PFC_DEAD_DUTtoText(PinML allPins)
{

    stringstream txt;
    std::set<RegisterBus*> buses;
    utl_IPinML iPins = UTL_GetInternalPinML(allPins);
    iPins.SetFilter(getHwAttr());

    for (LTXC::Core::SegmentRsrcIter it = iPins.GetFilteredTesterBusResource(); !it.atEnd(); ++it)
    {
        buses.insert(it->currRegisterBus());
    }

    txt << setw(12) << "Segment" << setw(12) << "Unit" << setw(12) << "SEQF" << setw(12) << "DEAD" << setw(16) << "PFC_DEAD_DUT" << endl;
    txt << setw(12) << "-------" << setw(12) << "----" << setw(12) << "----" << setw(12) << "----" << setw(16) << "------------" << endl;

    uint32_t segmentNo = 1;

    for (std::set<RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++)
    {
        RegisterBus* bus = *it;
        int baseRscr = bus->getBaseRsrc();

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(*bus);
        uint32_t val = reg.read(PFC_DEAD_DUT);

        for (int uintNo = 0; uintNo < 8; uintNo++)
        {
            txt << setw(12) << segmentNo << setw(12) << uintNo << setw(12) << ((val >> (8 + uintNo)) & 1) << setw(12) << ((val >> (0 + uintNo)) & 1) << setw(16) << hex << val << dec << endl;
        }
        txt << endl;
        segmentNo++;
    }

    return txt.str();
}


////////////////////////////////////////////////////////////////////////////////
static string dumpFailCycles2(DigitalPackedFailsStruct& fails, DigitalPackModeS PackMode, PinML Pins = "AllPins")
{

    stringstream txt;
    int nPins = Pins.GetNumPins();

        txt << setw(12) << "   No" << setw(12) << "Cycle" << setw(8) << "Site" << setw(34) << "Pins" << endl;
    txt << setw(12) << "-----" << setw(12) << "-----" << setw(8) << "----" << setw(66) << "----------------------------------------------------------------" << endl;
    txt << setw(98) << "0000011100000111112222231122222333334444333344444555556645555566" << endl;
    txt << setw(98) << "0246802413579135680246807913579124680246357913578024680291357913" << endl;
    txt << setw(12) << "-----" << setw(12) << "-----" << setw(8) << "----" << setw(66) << "----------------------------------------------------------------" << endl;

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = *it;

        unsigned cycleCnt = fails.CycleCount[siteNo];
        unsigned recordSize = fails.DataWordSize[siteNo];

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++)
        {
            unsigned cycle = fails.FailCycles[siteNo].Valid() ? fails.FailCycles[siteNo][cyc] : cyc + 1;

            txt << setw(12) << (cyc + 1) << setw(12) << cycle << setw(8) << siteNo << setw(3);

            for (int pin = 0; pin < nPins; pin++)
            {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned idx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned mask = 0x80000000 >> (idx % 32);
                unsigned word = (idx / 32) + (recordIdx * recordSize);
                txt << ".F"[((fails.Data[siteNo][word] >> (31 - (idx % 32))) & 1)];
            }
            txt << endl;
        }
        txt << endl;
    }
    return txt.str();
}


////////////////////////////////////////////////////////////////////////////////
static string dumpFailCycles(DigitalPackedFailsStruct& fails, DigitalPackModeS PackMode, SITE siteNo, int cyc, int cyc1, PinML pins = "AllPins")
{
    stringstream txt;
    int nPins = pins.GetNumPins();
    unsigned cycleCnt = fails.CycleCount[siteNo];
    unsigned recordSize = fails.DataWordSize[siteNo];

    cyc = cyc - 1;
    if (cyc < cycleCnt)
    //for (unsigned cyc = 0; cyc < cycleCnt; cyc++)
    {
        unsigned cycle = fails.FailCycles[siteNo].Valid() ? fails.FailCycles[siteNo][cyc] : cyc + 1;

        // if (cyc1 == cycle)
        // if (cycle == cycle)
        {
            txt << "'";
            for (int pin = 0; pin < nPins; pin++)
            {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned idx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned mask = 0x80000000 >> (idx % 32);
                unsigned word = (idx / 32) + (recordIdx * recordSize);
                txt << ".F"[((fails.Data[siteNo][word] >> (31 - (idx % 32))) & 1)];
            }
            txt << "'";
        }
        // else txt<<"''";
    }

    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
static string dumpPatternInfo(SITE siteNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

    int globalNo = 1;
    txt << setw(18) << "   No" << setw(6) << "Cycle" << setw(8) << "Vector" << setw(8) << "Line" << setw(36) << "File" << endl;
    txt << setw(18) << "-----" << setw(6) << "-----" << setw(8) << "------" << setw(8) << "----" << setw(36) << "----" << endl;

    int numSiteRecords = patternInfo.NumRecords[siteNo];

    for (int no = 0; no < numSiteRecords; no++)
    {
        txt << setw(18) << no + 1
            << setw(6) << patternInfo.Count[siteNo][no]
            << setw(8) << patternInfo.VecOffset[siteNo][no]
            << setw(8) << patternInfo.SourceLine[siteNo][no]
            << setw(36) << patternInfo.SourceFile[siteNo][no]
            << endl;
    }
    return txt.str();
}


////////////////////////////////////////////////////////////////////////////////
static string dumpPatternPinInfo2(SITE siteNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

    txt << setw(96) << "0000000000111111111122222222223333333333444444444455555555556666" << endl;
    txt << setw(18) << "   No" << setw(6) << "Cycle" << setw(6) << "Count" << setw(66) << "0123456789012345678901234567890123456789012345678901234567890123" << endl;
    txt << setw(18) << "-----" << setw(6) << "-----" << setw(6) << "-----" << setw(66) << "----------------------------------------------------------------" << endl;

    {
        int NumRecords = patternPinInfo.NumRecords[siteNo];
        int NumPins = patternPinInfo.Pins.GetNumPins();

        for (int rec_index = 0; rec_index < NumRecords; rec_index++)
        {
            txt << setw(18) << rec_index + 1
                << setw(6) << patternInfo.Count[siteNo][rec_index]
                << setw(6) << patternPinInfo.FailingPinsCount[siteNo][rec_index];

            txt << setw(3);

            for (int pin_index = 0; pin_index < NumPins; pin_index++)
            {
                txt << patternPinInfo.DatalogChar[siteNo][rec_index][pin_index];
            }
            txt << endl;
        }
    }
    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
static string patternPinInfoRecord(SITE siteNo, uint32_t recNo, uint32_t failingPinCount, uint32_t cycleNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

    int NumRecords = patternPinInfo.NumRecords[siteNo];
    int NumPins = patternPinInfo.Pins.GetNumPins();

    recNo = recNo - 1;

    if (recNo < NumRecords && patternInfo.Count[siteNo][recNo] == cycleNo)
    {
        if (patternPinInfo.FailingPinsCount[siteNo][recNo] == failingPinCount || true)
        {
            txt << "'";
            for (int pin_index = 0; pin_index < NumPins; pin_index++)
            {
                txt << patternPinInfo.DatalogChar[siteNo][recNo][pin_index];
            }
            txt << "'";
        }
        else txt << "''";
    }
    else txt << "''";

    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
static string dumpPatternAndPinInfo()
{
    stringstream txt;
    string str;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = *it;
        txt << "Site " << siteNo << endl;
        txt << dumpPatternInfo(siteNo);
        txt <<  endl;
        txt << dumpPatternPinInfo2(siteNo);
    }
    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
enum ADAPTER_BORAD
{
    Auto_mixed  = 0,
    Auto_3x8x8  = 1,
    Auto_3x4x16 = 2,
    Auto_3x2x32 = 3,

} activeAdapterBoard;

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

    if (ActiveAdapterName == "Auto_3x8x8") activeAdapterBoard = Auto_3x8x8;
    else if (ActiveAdapterName == "Auto_3x4x16") activeAdapterBoard = Auto_3x4x16;
    else if (ActiveAdapterName == "Auto_3x2x32") activeAdapterBoard = Auto_3x2x32;
    else if (ActiveAdapterName == "Auto_mixed") activeAdapterBoard = Auto_mixed;
    else activeAdapterBoard = Auto_3x2x32;

    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Loaded  Sites = " << LoadedSites << endl;
    cout << endl;

}

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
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
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(PvpgSimple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 32;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        ////////////////////////////////////////////////////////////////////////
//        if (isOnTester())
//        {
//            {
//                string txt = dumpPatternAndPinInfo();
//                uint32_t crcActual = calcCrc(txt);
//                uint32_t crcExpect = 57315;
//                if (crcExpect != crcActual)
//                {
//                    cout << txt;
//                    cout << "CRC = " << crcActual << endl;
//                }
//            }
//        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();
        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgSingle)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());


        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 233;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgSingleSegLookup)
{
    string testName = className(__PRETTY_FUNCTION__);
    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        PrintEntryExitMessage();
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup1");
        CHECK (setup != NULL);
        if (setup == NULL) return;

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        double expectedTime = 1.0;    // guaranteed beyond end of pattern
        UTLDigitalSlice slice1(0, 1);
        EV_VSegData slice1Data;
        setup->GetSegmentInfo(slice1, expectedTime, slice1Data);

        // Cannot execute SegmentLookup on pattern with CEndLoop USBF; Had to change
        // the Loop , USEQWAIT to CLoop, USEQ_WAIT, because USEQ_WAIT is only valid with CLOOP.
        //int expectCycles = 12033;
        // CHECK_EQUAL (expectCycles, slice1Data.GetCount());
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMultiple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 442;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(Mspg156318)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_FAIL;

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 442;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            {
                string txt = dumpPatternAndPinInfo();
                uint32_t crcActual = calcCrc(txt);
                uint32_t crcExpect = std::array{ 55, 0, 0, 0, 0, 0 }[activeAdapterBoard];

                if (crcExpect != crcActual)
                {
                    cout << txt;
                    cout << "CRC = " << crcActual << endl;
                    CHECK(false);
                }
            }

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;

                CHECK_EQUAL("'...F............................................................'", patternPinInfoRecord(siteNo, 1, 1, 236));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log -fails");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMatchPass)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? 0 : -1;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 533;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            string txt = PFC_DEAD_DUTtoText("P000");
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 202, 36026, 0, 0, 0, 0 }[activeAdapterBoard];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
                CHECK(false);
            }

        }
        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMatchFail)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? 0 : -1;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_FAIL;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 2833;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            string txt = PFC_DEAD_DUTtoText("P000");
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 166, 0, 0, 0, 0, 0 }[activeAdapterBoard];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
                CHECK(false);
            }

        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgDeadDut)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_FAIL;


        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);


        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 643;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            string txt = PFC_DEAD_DUTtoText("P000");
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 166, 0, 0, 0, 0, 0 }[activeAdapterBoard];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
                CHECK(false);
            }

        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            {
                string txt = dumpPatternAndPinInfo();
                uint32_t crcActual = calcCrc(txt);
                uint32_t crcExpect = std::array{ 103, 0, 0, 0, 0, 0 }[activeAdapterBoard];

                if (crcExpect != crcActual)
                {
                    cout << txt;
                    cout << "CRC = " << crcActual << endl;
                }
            }

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;

                CHECK_EQUAL("'.F..............................................................'", patternPinInfoRecord(siteNo, 1, 1, 36));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(RspgSimple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 233;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(RspgMatchSingle)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        {
            ////////////////////////////////////////////////////////////////////////
            //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
            bool passingSites[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = ActiveSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value = i ? -1 : 0;
                    sendData[site][(i + site) % maxWords] = value;
                    compData[site][(i + site) % maxWords] = ~value;
                }
                if (passingSites[site])
                {
                    compData[site][site] = sendData[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.LoadSend("DspComp", compData);
            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.LoadSend("RegComp", compData);

            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !passingSites[site];
            }


            result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 1233 + 400 * ((ActiveSites.RBegin().GetValue()) / 4);
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                string txt = PFC_DEAD_DUTtoText("P000");
                uint32_t crcActual = calcCrc(txt);
                uint32_t crcExpect = std::array{ 202, 0, 0, 0, 0, 0 }[activeAdapterBoard];

                if (crcExpect != crcActual)
                {
                    cout << txt;
                    cout << "CRC = " << crcActual << endl;
                    CHECK(false);
                }

            }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        {
            ////////////////////////////////////////////////////////////////////////
            //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11
            bool passingSites[] = { 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = ActiveSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value = i ? -1 : 0;
                    sendData[site][(i + site) % maxWords] = value;
                    compData[site][(i + site) % maxWords] = ~value;
                }
                if (passingSites[site])
                {
                    compData[site][site] = sendData[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.LoadSend("DspComp", compData);
            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.LoadSend("RegComp", compData);

            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !passingSites[site];
            }


            result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 3233; // do not change
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                string txt = PFC_DEAD_DUTtoText("P000");
                uint32_t crcActual = calcCrc(txt);
                uint32_t crcExpect = std::array{ 229, 0, 0, 0, 0, 0 }[activeAdapterBoard];

                if (crcExpect != crcActual)
                {
                    cout << txt;
                    cout << "CRC = " << crcActual << endl;
                    CHECK(false);
                }

            }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 0
TEST(RspgMatchFail)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        ///////////////////////////////////////////////////////////////////////////////////////////////////
        //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
        bool passingSites[] = { 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 1 };


        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = ~value;
            }
            if (passingSites[site])
            {
                compData[site][site] = sendData[site][site];
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            expectResult[site] = (TM_RESULT) ! passingSites[site];
        }


        DIGITAL.SetTimeout(2);
        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
         CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 3233;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            string txt = PFC_DEAD_DUTtoText("P000");
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = activeAdapterBoard[(int[] ) { 249, 0, 0, 0, 0, 0 } ];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
                CHECK(false);
            }

        }
        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();

    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(RspgFailsOn)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
        bool passingSites[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = ~value;
            }
            if (passingSites[site])
            {
                compData[site][site] = sendData[site][site];
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;
        uint32_t loopLen   = 100;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            expectResult[site] = TM_FAIL;
        }


        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            //UnsignedM expectCycles = 394 + loopLen * ActiveSites.RBegin().GetValue();
            UnsignedM expectCycles = 1741;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            string txt = PFC_DEAD_DUTtoText("P000");
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 202, 0, 0, 0, 0, 0 }[activeAdapterBoard];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
                CHECK(false);
            }

        }
        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {

            string txt = dumpPatternAndPinInfo();
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 190, 0, 0, 0, 0, 0 }[activeAdapterBoard];
            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
            }

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                //             0000000000111111111122222222223333333333444444444455555555556666
                //             0123456789012345678901234567890123456789012345678901234567890123
                CHECK_EQUAL(("'.F..............................................................'"), patternPinInfoRecord( siteNo, 1, 1, 21));
                CHECK_EQUAL(("'...F............................................................'"), patternPinInfoRecord( siteNo, 2, 1, 258));
                CHECK_EQUAL(("'.F.F............................................................'"), patternPinInfoRecord( siteNo, 3, 2, 259));
                CHECK_EQUAL(("'.....F..........................................................'"), patternPinInfoRecord( siteNo, 4, 1, 260));
                CHECK_EQUAL(("'.F...F..........................................................'"), patternPinInfoRecord( siteNo, 5, 2, 457 + loopLen * siteNo));
                CHECK_EQUAL(("'...F.F..........................................................'"), patternPinInfoRecord( siteNo, 6, 2, 458 + loopLen * siteNo));
                CHECK_EQUAL(("'.F.F.F..........................................................'"), patternPinInfoRecord( siteNo, 7, 3, 1730));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-prime=1 -event=1 -setflag=0 -resetflag=0", "-fails -hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        ////////////////////////////////////////////////////////////////////////
        if (getBoolVariable("CaptureFailCycles"))
        {
            BREAKPOINT("BTP");

            if (isOnTester())
            {
                UnsignedS startCycle = 0;
                UnsignedS numCycles = 1024;
                UnsignedS maxExecs = 1;
                {

                    DigitalPackModeS packMode = DIGITAL_PACK_BY_PINS;
                    DigitalPackedFailsStruct failCycles = DIGITAL.CaptureFailCycles("AllPins", testName.c_str(), maxExecs, packMode, startCycle, numCycles);

                    ///////////////////////////////////////////////////////////////////////
                    {
                        string txt = dumpFailCycles2(failCycles, packMode);
                        uint32_t crcExpect = std::array{ 188, 0, 0, 0, 0, 0 }[activeAdapterBoard];
                        uint32_t crcActual = calcCrc(txt);
                        if (crcExpect != crcActual)
                        {
                            cout << txt;
                            cout << "CRC = " << crcActual << endl;
                        }
                    }

                    ///////////////////////////////////////////////////////////////////////
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = *it;

                        CHECK_EQUAL(("'........F.......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 1, 21));
                        CHECK_EQUAL(("'.........F......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 2, 258));
                        CHECK_EQUAL(("'........FF......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 3, 259));
                        CHECK_EQUAL(("'..........F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 4, 260));
                        CHECK_EQUAL(("'........F.F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 5, 457 + loopLen * siteNo));
                        CHECK_EQUAL(("'.........FF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 6, 458 + loopLen * siteNo));
                        CHECK_EQUAL(("'........FFF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 7, 1730));
                    }
                }
                ///////////////////////////////////////////////////////////////////////
                {
                    DigitalPackModeS packMode = DIGITAL_PACK_BY_CYCLE;
                    DigitalPackedFailsStruct failCycles = DIGITAL.CaptureFailCycles("AllPins", testName.c_str(), maxExecs, packMode, startCycle, numCycles);

                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = *it;

                        CHECK_EQUAL(("'........F.......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 1, 21));
                        CHECK_EQUAL(("'.........F......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 2, 258));
                        CHECK_EQUAL(("'........FF......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 3, 259));
                        CHECK_EQUAL(("'..........F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 4, 260));
                        CHECK_EQUAL(("'........F.F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 5, 457 + loopLen * siteNo));
                        CHECK_EQUAL(("'.........FF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 6, 458 + loopLen * siteNo));
                        CHECK_EQUAL(("'........FFF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 7, 1730));
                    }
                }
            }

            ///////////////////////////////////////////////////////////////////////
            DUMP("-prime=1 -event=1 -setflag=0 -resetflag=0", "-fails -hist_log");
            BREAKPOINT("ATP");

            ///////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }
        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(RspgFailsOff)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
        bool passingSites[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };


        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = ~value;
            }
            if (passingSites[site])
            {
                compData[site][site] = sendData[site][site];
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM result;
        TMResultM expectResult;
        uint32_t loopLen   = 100;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            expectResult[site] = TM_FAIL;
        }


        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {

            string txt = dumpPatternAndPinInfo();
            uint32_t crcActual = calcCrc(txt);
            uint32_t crcExpect = std::array{ 88, 0, 0, 0, 0, 0 }[activeAdapterBoard];

            if (crcExpect != crcActual)
            {
                cout << txt;
                cout << "CRC = " << crcActual << endl;
            }

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                //             0000000000111111111122222222223333333333444444444455555555556666
                //             0123456789012345678901234567890123456789012345678901234567890123
                CHECK_EQUAL(("'.F..............................................................'"), patternPinInfoRecord( siteNo, 1, 1, 21));
                CHECK_EQUAL(("'.F...F..........................................................'"), patternPinInfoRecord( siteNo, 2, 2, 457 + loopLen * siteNo));
                CHECK_EQUAL(("'...F.F..........................................................'"), patternPinInfoRecord( siteNo, 3, 2, 458 + loopLen * siteNo));
                CHECK_EQUAL(("'F...............................................................'"), patternPinInfoRecord( siteNo, 4, 1, 464 + loopLen * siteNo));
                CHECK_EQUAL(("'..F.............................................................'"), patternPinInfoRecord( siteNo, 5, 1, 465 + loopLen * siteNo));
                CHECK_EQUAL(("'.F.F.F..........................................................'"), patternPinInfoRecord( siteNo, 6, 3, 1730));
            }
        }

        ///////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            // UnsignedM expectCycles = 394 + loopLen * ActiveSites.RBegin().GetValue();
            UnsignedM expectCycles = 1741;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ///////////////////////////////////////////////////////////////////////
        DUMP("-prime=1 -event=1 -setflag=0 -resetflag=0", "-fails -hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();
        if (getBoolVariable("CaptureFailCycles"))
        {
            ////////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                UnsignedS startCycle = 0;
                UnsignedS numCycles = 1024;
                UnsignedS maxExecs = 1;
                {
                    DigitalPackModeS packMode = DIGITAL_PACK_BY_PINS;
                    DigitalPackedFailsStruct failCycles = DIGITAL.CaptureFailCycles("AllPins", testName.c_str(), maxExecs, packMode, startCycle, numCycles);

                    ///////////////////////////////////////////////////////////////////////

                    {
                        string txt = dumpFailCycles2(failCycles, packMode);
                        uint32_t crcExpect = std::array{ 209, 0, 0, 0, 0, 0 }[activeAdapterBoard];
                        uint32_t crcActual = calcCrc(txt);
                        if (crcExpect != crcActual)
                        {
                            cout << txt;
                            cout << "CRC = " << crcActual << endl;
                        }
                    }

                    ///////////////////////////////////////////////////////////////////////
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = *it;

                        CHECK_EQUAL(("'........F.......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 1, 21));
                        CHECK_EQUAL(("'........F.F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 2, 457 + loopLen * siteNo));
                        CHECK_EQUAL(("'.........FF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 3, 458 + loopLen * siteNo));
                        CHECK_EQUAL(("'F...............................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 4, 464 + loopLen * siteNo));
                        CHECK_EQUAL(("'.F..............................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 5, 465 + loopLen * siteNo));
                        CHECK_EQUAL(("'........FFF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 6, 1730));
                    }
                }

                ////////////////////////////////////////////////////////////////////////
                {
                    DigitalPackModeS packMode = DIGITAL_PACK_BY_CYCLE;
                    DigitalPackedFailsStruct failCycles = DIGITAL.CaptureFailCycles("AllPins", testName.c_str(), maxExecs, packMode, startCycle, numCycles);

                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = *it;

                        CHECK_EQUAL(("'........F.......................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 1, 21));
                        CHECK_EQUAL(("'........F.F.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 2, 457 + loopLen * siteNo));
                        CHECK_EQUAL(("'.........FF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 3, 458 + loopLen * siteNo));
                        CHECK_EQUAL(("'F...............................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 4, 464 + loopLen * siteNo));
                        CHECK_EQUAL(("'.F..............................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 5, 465 + loopLen * siteNo));
                        CHECK_EQUAL(("'........FFF.....................................................'"), dumpFailCycles(failCycles, packMode, siteNo, 6, 1730));
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-fails -hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }
        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}

#endif


////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspgSimple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        //postSetup("AllPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);




        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? 0 : -1;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.LoadSend("DspComp", compData);
        DIGITAL.LoadSend("RegSend", sendData);
        DIGITAL.LoadSend("RegComp", compData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 433;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        HWDUMP("HW","AllPins");
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#define RAND(seed) (~(seed))

#if 1
TEST(DspgSimpleLong)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && isHUT() && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t dspMaxWords = 16+ 80661*13;
        UnsignedM1D dspSendData(dspMaxWords);
        UnsignedM1D dspCompData(dspMaxWords);

        uint32_t rspMaxWords = 16;
        UnsignedM1D rspSendData(rspMaxWords);
        UnsignedM1D rspCompData(rspMaxWords);


        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < dspMaxWords; i++)
            {
                uint32_t value = reverseBits(i);
                dspSendData[site][(i + site) % dspMaxWords] = value;
                dspCompData[site][(i + site) % dspMaxWords] = value;
            }
        }

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < dspMaxWords - rspMaxWords; i++)
            {
                if ((i % 13) <= 7)
                {
                    dspSendData[site][(i) + rspMaxWords / 2] = 0;
                    dspCompData[site][(i) + rspMaxWords / 2] = 0;
                }
            }

        }

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < rspMaxWords / 2; i++)
            {
                rspSendData[site][i] = dspSendData[site][i];
                rspCompData[site][i] = dspCompData[site][i];
            }

            for (uint32_t i = 0; i < rspMaxWords / 2; i++)
            {
                rspSendData[site][i + rspMaxWords / 2] = dspSendData[site][dspMaxWords - rspMaxWords / 2 + i];
                rspCompData[site][i + rspMaxWords / 2] = dspCompData[site][dspMaxWords - rspMaxWords / 2 + i];
            }
        }


        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", dspMaxWords);
        DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", dspMaxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", rspMaxWords);
        DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", rspMaxWords);

        DIGITAL.LoadSend("DspSend", dspSendData);
        DIGITAL.LoadSend("DspComp", dspCompData);
        DIGITAL.LoadSend("RegSend", rspSendData);
        DIGITAL.LoadSend("RegComp", rspCompData);

        DIGITAL.StartSend("DspSend");
        DIGITAL.StartSend("RegComp");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 2178333;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        HWDUMP("HW","AllPins");
        DUMP("-logall=0 -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log -dsp_status=1 -fails ");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspgMatchSingle)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        {
            //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
            bool passingSites[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = ActiveSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value = i ? -1 : 0;
                    sendData[site][(i + site) % maxWords] = value;
                    compData[site][(i + site) % maxWords] = ~value;
                }
                if (passingSites[site])
                {
                    compData[site][site] = sendData[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.LoadSend("DspComp", compData);
            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.LoadSend("RegComp", compData);

            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !passingSites[site];
            }

            DIGITAL.SetTimeout(2);

            result = result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 1633 + 400 * (ActiveSites.RBegin().GetValue());
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
//             if (isOnTester())
//             {
//                 // Check for dead HUT's
//                 string txt = PFC_DEAD_DUTtoText("AllPins");
//                 uint32_t crcActual = calcCrc(txt);
//                 uint32_t crcExpect = (int[] ) { 202, 0, 0, 0, 0, 0, 0, 0 } [activeAdapterBoard];
//                 if (crcExpect != crcActual)
//                 {
//                     cout << txt;
//                 }
//                 CHECK_EQUAL(crcExpect, crcActual);
//             }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }

        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        {
            //  Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
            bool passingSites[] = { 0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = ActiveSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value = i ? -1 : 0;
                    sendData[site][(i + site) % maxWords] = value;
                    compData[site][(i + site) % maxWords] = ~value;
                }
                if (passingSites[site])
                {
                    compData[site][site] = sendData[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.LoadSend("DspComp", compData);
            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.LoadSend("RegComp", compData);

            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !passingSites[site];
            }

            DIGITAL.SetTimeout(2);

            result = result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 10833; // 1633 + 400 * (ActiveSites.RBegin().GetValue());
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
//             if (isOnTester())
//             {
//                 // Check for dead HUT's
//                 string txt = PFC_DEAD_DUTtoText("AllPins");
//                 uint32_t crcActual = calcCrc(txt);
//                 uint32_t crcExpect = (int[] ) { 96, 0, 0, 0, 0, 0, 0, 0 } [activeAdapterBoard];
//                 if (crcExpect != crcActual)
//                 {
//                     cout << txt;
//                 }
//                 CHECK_EQUAL(crcExpect, crcActual);
//             }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();
        }

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspgMatchMultiple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData1(maxWords);
        UnsignedM1D sendData2(maxWords);
        UnsignedM1D compData1(maxWords);
        UnsignedM1D compData2(maxWords);

        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        {
            //  Sites that  pass        1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
            bool passingSites1[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            bool passingSites2[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = LoadedSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value1 = i ? -1 : 0;
                    sendData1[site][(i + site) % maxWords] = value1;
                    compData1[site][(i + site) % maxWords] = ~value1;

                    uint32_t value2 = i ? 0 : -1;
                    sendData2[site][(i + site) % maxWords] = value2;
                    compData2[site][(i + site) % maxWords] = ~value2;
                }

                if (passingSites1[site])
                {
                    compData1[site][site] = sendData1[site][site];
                }
                if (passingSites2[site])
                {
                    compData2[site][site] = sendData2[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend1", "DspRef", "DspGroup1", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp1", "DspRef", "DspGroup1", maxWords);
            DIGITAL.DefineParallelSend("InPins", "DspSend2", "DspRef", "DspGroup2", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp2", "DspRef", "DspGroup2", maxWords);

            DIGITAL.LoadSend("DspSend1", sendData1);
            DIGITAL.LoadSend("DspComp1", compData1);
            DIGITAL.LoadSend("DspSend2", sendData2);
            DIGITAL.LoadSend("DspComp2", compData2);

            StringS1D dspSendNames(2);
            dspSendNames[0] = "DspSend1";
            dspSendNames[1] = "DspSend2";
            DIGITAL.StartSend(dspSendNames);

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !(passingSites1[site] & passingSites2[site]);
            }

            DIGITAL.SetTimeout(2);

            result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 3242 + 800 * ActiveSites.RBegin().GetValue();
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
//             if (isOnTester())
//             {
//                 // Check for dead HUT's
//                 string txt = PFC_DEAD_DUTtoText("AllPins");
//                 uint32_t crcActual = calcCrc(txt);
//                 uint32_t crcExpect = (int[] ) { 202, 0, 0, 0, 0, 0, 0, 0 } [activeAdapterBoard];
//                 if (crcExpect != crcActual)
//                 {
//                     cout << txt;
//                 }
//                 CHECK_EQUAL(crcExpect, crcActual);
//             }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            if (isSim()) DIGITAL.AbortPattern();
        }
#if 1
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        {
            //   Sites that  pass       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
            bool passingSites1[] = { 0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            bool passingSites2[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = LoadedSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value1 = i ? -1 : 0;
                    sendData1[site][(i + site) % maxWords] = value1;
                    compData1[site][(i + site) % maxWords] = ~value1;

                    uint32_t value2 = i ? 0 : -1;
                    sendData2[site][(i + site) % maxWords] = value2;
                    compData2[site][(i + site) % maxWords] = ~value2;
                }

                if (passingSites1[site])
                {
                    compData1[site][site] = sendData1[site][site];
                }
                if (passingSites2[site])
                {
                    compData2[site][site] = sendData2[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend1a", "DspRef", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp1a", "DspRef", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins", "DspSend2a", "DspRef", "DspGroup2a", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp2a", "DspRef", "DspGroup2a", maxWords);

            DIGITAL.LoadSend("DspSend1a", sendData1);
            DIGITAL.LoadSend("DspComp1a", compData1);
            DIGITAL.LoadSend("DspSend2a", sendData2);
            DIGITAL.LoadSend("DspComp2a", compData2);

            StringS1D dspSendNames(2);
            dspSendNames[0] = "DspSend1a";
            dspSendNames[1] = "DspSend2a";
            DIGITAL.StartSend(dspSendNames);

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !(passingSites1[site] & passingSites2[site]);
            }

            DIGITAL.SetTimeout(2);

            result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            ////////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(expectResult, result);

            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 16442; // 3242 + 800 * ActiveSites.RBegin().GetValue();
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                if (expectCycles != counter)
                {
                    printf("Cycle Counter isn't right\n");
                    CHECK_EQUAL(expectCycles, counter);
                }
            }

            ////////////////////////////////////////////////////////////////////////
//             if (isOnTester())
//             {
//                 // Check for dead HUT's
//                 string txt = PFC_DEAD_DUTtoText("AllPins");
//                 uint32_t crcActual = calcCrc(txt);
//                 uint32_t crcExpect = (int[] ) { 251, 0, 0, 0, 0, 0, 0, 0 } [activeAdapterBoard];
//                 if (crcExpect != crcActual)
//                 {
//                     cout << txt;
//                 }
//                 CHECK_EQUAL(crcExpect, crcActual);
//             }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            if (isSim()) DIGITAL.AbortPattern();
        }
#endif
        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMultipleFlag)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult(TM_PASS), result, local_result, test_result(TM_PASS);

        BoolM flagValue, flagValueSim;
        BoolM1D useqFlagValue;
        UnsignedM expValue, retValue;

        PinML dlogPins(RunTime.GetActivePatternSetup().GetPatternPins()[0]);
        UnsignedM1D expValueM1D(dlogPins.GetNumPins(), 0); 
        UnsignedM1D retValueM1D(dlogPins.GetNumPins(), 0);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.SetTimeout(2);
        
        DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F1), false);
        DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F2), false);
        DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F3), false);

        flagValueSim = false;  expValue = 0;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F1");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = false;  expValue = 0;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F2");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = false;  expValue = 0;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F3");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);
        local_result = DLOG.Value(result, expectResult, expectResult, "", "result = DIGITAL.TestPattern()");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = false;  expValue = 0;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F1");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = false;  expValue = 0;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F2");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = true;  expValue = 1;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValue, flagValueSim);
        getUnsignedM( flagValue, retValue);
        local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F3");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = true; expValueM1D = 1;
        DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F1, useqFlagValue, flagValueSim);
        getUnsignedM1D( useqFlagValue, retValueM1D);
        local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F1");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = true; expValueM1D = 1;
        DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F2, useqFlagValue, flagValueSim);
        getUnsignedM1D( useqFlagValue, retValueM1D);
        local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F2");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        flagValueSim = false; expValueM1D = 0;
        DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F3, useqFlagValue, flagValueSim);
        getUnsignedM1D( useqFlagValue, retValueM1D);
        local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F3");
        test_result = DLOG.AccumulateResults(test_result, local_result);
        CHECK_EQUAL(TM_PASS, local_result);

        ////////////////////////////////////////////////////////////////////////
        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 36;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            local_result = DLOG.Value(counter, expectCycles, expectCycles, "", "After Exec: DIGITAL_CYCLE_COUNTER");
            CHECK_EQUAL(TM_PASS, local_result);
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspgMatchSingleFlag)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);
        TMResultM test_result(TM_PASS);
        PinML dlogPins(RunTime.GetActivePatternSetup().GetPatternPins()[0]);
        bool passingSites[25] = {0};

        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
        for (int run = 0; run < 2; ++run)        
        {
            cout << "Run " << run << "...\n" << endl;

            if (run%2 == 0) {
                //  Sites that  pass   1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
                bool tmpSites[25] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
                std::copy(passingSites, passingSites + 25, tmpSites);
            }
            else {
                //  Sites that  pass   1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
                bool tmpSites[25] = { 0, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1 };
                std::copy(passingSites, passingSites + 25, tmpSites);
            }

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = ActiveSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value = i ? -1 : 0;
                    sendData[site][(i + site) % maxWords] = value;
                    compData[site][(i + site) % maxWords] = ~value;
                }
                if (passingSites[site])
                {
                    compData[site][site] = sendData[site][site];
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "DspComp", "DspRef", "DspGroup", maxWords);
            DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", "RegGroup", maxWords);
            DIGITAL.DefineParallelSend("OutPins", "RegComp", "RegRef", "RegGroup", maxWords);

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.LoadSend("DspComp", compData);
            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.LoadSend("RegComp", compData);

            DIGITAL.StartSend("DspSend");
            DIGITAL.StartSend("RegComp");

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult, result, local_result;

            BoolM flagValue(false), flagValueSim(false);
            BoolM1D useqFlagValue(false);
            UnsignedM expValue, retValue;

            UnsignedM1D retValueM1D(dlogPins.GetNumPins(), 0);
            UnsignedM1D expValueM1D(dlogPins.GetNumPins(), 0);

            ////////////////////////////////////////////////////////////////////////
            DIGITAL.SetTimeout(2);

            DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F1), false);
            DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F2), false);
            DIGITAL.SetFlag(DigitalFlagS(DIGITAL_FLAG_F3), false);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);            
            local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F1");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F2");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "Before Exec: DIGITAL_FLAG_F3");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("BTP");

            expectResult = TM_NOTEST;
            result = DIGITAL.TestPattern(testName.c_str(), false, TM_NOTEST);
            local_result = DLOG.Value(result, expectResult, expectResult, "", "result = DIGITAL.TestPattern()");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            BoolM timeoutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            getUnsignedM( timeoutStatus, retValue);
            expValue = 0;
            local_result = DLOG.Value(retValue, expValue, expValue, "", "TimeoutStatus = WaitForFlag(DIGITAL_FLAG_CPU, true)");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "In CPU Loop: DIGITAL_FLAG_F1");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "In CPU Loop: DIGITAL_FLAG_F2");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "In CPU Loop: DIGITAL_FLAG_F3");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = true; expValueM1D = 1;
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F1, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "In CPU Loop: DIGITAL_FLAG_USEQ_F1");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValueM1D = 0;
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F2, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "In CPU Loop: DIGITAL_FLAG_USEQ_F2");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                flagValueSim[site] = passingSites[site] ? true : false;
                expValueM1D[site] = passingSites[site] ? 1 : 0;
            }
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F3, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "In CPU Loop: DIGITAL_FLAG_USEQ_F3");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            ////////////////////////////////////////////////////////////////////////
            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 31;       
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                local_result = DLOG.Value(counter, expectCycles, expectCycles, "", "In CPU Loop: DIGITAL_CYCLE_COUNTER");
                test_result = DLOG.AccumulateResults(test_result, local_result);
                CHECK_EQUAL(TM_PASS, local_result);
            }

            ////////////////////////////////////////////////////////////////////////
            BREAKPOINT("CPU");

            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            expectResult = TM_PASS;
            result = DIGITAL.WaitForPatternResult(expectResult);
            local_result = DLOG.Value(result, expectResult, expectResult, "", "result = DIGITAL.WaitForPatternResult()");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F1");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValue = 0;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F2");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = true; expValue = 1;
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValue, flagValueSim);
            getUnsignedM( flagValue, retValue);
            local_result = DLOG.Value(retValue, expValue, expValue, "", "After Exec: DIGITAL_FLAG_F3");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = true; expValueM1D = 1;
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F1, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F1");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            flagValueSim = false; expValueM1D = 0;
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F2, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F2");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                flagValueSim[site] = passingSites[site] ? true : false;
                expValueM1D[site] = passingSites[site] ? 1 : 0;
            }
            DIGITAL.ReadFlag(dlogPins, DIGITAL_FLAG_USEQ_F3, useqFlagValue, flagValueSim);
            getUnsignedM1D( useqFlagValue, retValueM1D);
            local_result = DLOG.Value(dlogPins, retValueM1D, expValueM1D, expValueM1D, "", "After Exec: DIGITAL_FLAG_USEQ_F3");
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(TM_PASS, local_result);

            //////////////////////////////////////////////////////////////////////// 
            if (getBoolVariable("CHECK_CYCLE_COUNTER"))
            {
                UnsignedM expectCycles = 39;
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                local_result = DLOG.Value(counter, expectCycles, expectCycles, "", "After Exec: DIGITAL_CYCLE_COUNTER");
                test_result = DLOG.AccumulateResults(test_result, local_result);
                CHECK_EQUAL(TM_PASS, local_result);
            }

            ////////////////////////////////////////////////////////////////////////
            DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-hist_log");
            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////////
            if (isSim()) DIGITAL.AbortPattern();

            DIGITAL.ClearAllCaptures();
            DIGITAL.ClearAllSends();

        } // run
        
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
#if 0
TEST(Scratch)
{
    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        PrintEntryExitMessage();

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_FAIL;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        CHECK_EQUAL(expectResult, result);

        if (getBoolVariable("CHECK_CYCLE_COUNTER"))
        {
            UnsignedM expectCycles = 32;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            if (expectCycles != counter)
            {
                printf("Cycle Counter isn't right\n");
                CHECK_EQUAL(expectCycles, counter);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            {
                string txt = dumpPatternAndPinInfo();
                uint32_t crcActual = calcCrc(txt);
                uint32_t crcExpect = activeAdapterBoard[(int[] ) { 0, 0, 0, 0, 0, 0 } ];

                if (crcExpect != crcActual)
                {
                    cout << txt;
                    cout << "CRC = " << crcActual << endl;
                }
            }

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;

                CHECK_EQUAL("'.F..............................................................'", patternPinInfoRecord(siteNo, 1, 1, 17));
                CHECK_EQUAL("'...F............................................................'", patternPinInfoRecord(siteNo, 2, 1, 18));
                CHECK_EQUAL("'.F.F............................................................'", patternPinInfoRecord(siteNo, 3, 2, 19));
                CHECK_EQUAL("'.F.F.F..........................................................'", patternPinInfoRecord(siteNo, 4, 3, 20));
                CHECK_EQUAL("'.......F........................................................'", patternPinInfoRecord(siteNo, 5, 1, 24));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        DUMP("-logall -prime=1 -event=1 -setflag=0 -resetflag=0", "-fails -hist_log");
        BREAKPOINT("ATP");

        ////////////////////////////////////////////////////////////////////////
        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllSends();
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

