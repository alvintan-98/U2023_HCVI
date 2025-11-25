////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Alfred Doorn
//              Niek COlijn
// Module:      vis72_viSysTrigSSiteLIB.cpp
//
// Description:
//      Hardware unit test for testing VIS72 SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "support_lib/include/vis72/vis72.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"

#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include <stdlib.h>

#include "dev/UTLDriverSupport.h" // for serializer in RegWrite

#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"
#include <iomanip>
#include "unit_test/UnitTestDebug.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;

#define ENABLE_LOADBOARD_CHECK 1
#define ENABLE_INSTRUMENT_INFO 1
#define SOURCE_TRIGGER_EVENT_TIMER 1
#define VFVM_RAMP_WAVEFORM 1
#define VFVM_TRIANGLE_WAVEFORM 1
#define VFVM_SINE_WAVEFORM 1
#define VFVM_ARBITRARY_WAVEFORM 1
#define VFVMIM_STATIC_SYNC 1
#define FVMVCPUTRIGGER_FV_DURING_MV 1
#define MEASURE_TRIGGER_TEST 1
#define MEASURE_TRIGGERSTEP_TEST 1 
#define TEST_SPR192412 1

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

    const double MAX_CURRENT(VIS72::VI::MAX_I_FV);    // +1000 mA
    const double MIN_CURRENT(VIS72::VI::MIN_I_FV);    // -100 mA
    const double MAX_VCLAMP(VIS72::VI::MAX_V_FV);     // +20.0 V
    const double MIN_VCLAMP(VIS72::VI::MIN_V_FI);     // -2.5 V
    const double MAX_ICLAMP(VIS72::VI::MAX_I_FV);     // +1000 mA
    const double MIN_ICLAMP(VIS72::VI::MIN_I_FV);     // -100 mA
    const double tolerancePercent(0.15);
    const double toleranceOffset(0.1);

    unsigned int const trigSamples(16);
    const double triggerDelay = 500e-6;
    const double rampDelay = 500e-6;
    const double defaultTimeout = 2.0; 

    PinML const sysTrigOut1Pin("CPUTrigger0");
    PinML const sysTrigOut2Pin("CPUTrigger1");

    StringS const mySyncVis72S("mySyncVis72S");
    StringS const mySyncVis72M("mySyncVis72M");

    #define WaitMacro() \
        TIME.StartTimer();\
        while ( VI.Wait(measPins) == true  )\
        {\
            if ( TIME.GetTimer() > defaultTimeout )\
            { \
                TIME.StopTimer();\
                break; \
            } \
        }

      // <add local helpers here>

      // ***************************************************************************** 

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) 
        {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    //--------------------------------------------------------------------------
    void DisplayEventConfig(int line)
    {
        std::cout << "-- DisplayEventConfig line " << line << std::endl;
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    }

    //--------------------------------------------------------------------------
    void DisplayEvents(int line)
    {
        std::cout << "-- DisplayEvents line " << line << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }    

    //----------------------------------------------------------------------------
    class KillCout
    {
    public:
        KillCout() { std::cout.setstate(std::ios_base::badbit); }
        ~KillCout() { std::cout.clear(); }
    };

    //----------------------------------------------------------------------------
    void ClearEvents()
    {
        KillCout kc;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }    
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

// ***************************************************************************** 
struct EXP_EVENT_REG {
    unsigned int expGateEvents;
    unsigned int expMeasureEvents;
    unsigned int expForceEvents;
};

#ifdef ENABLE_LOADBOARD_CHECK
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    printf("Start! TEST(LoadBoardCheck)\n");
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 2014, 0, 100))); // SQA DxV Fixture #2
    }
    else
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    }

    std::string adapterName("Site1_Slot0");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));  
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }

    Adapterboard active_ab = TestProg.GetActiveAdapterboard ();
    PinML all_ab_pins = active_ab.GetPinList();
    UT_DEBUG::displayPins(all_ab_pins);
}
#endif // ENABLE_LOADBOARD_CHECK

#ifdef ENABLE_INSTRUMENT_INFO
//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    printf("Start! TEST(InstrumentBoardInfo)\n");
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

    PinML pins("PwrPinM1");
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

#ifdef SOURCE_TRIGGER_EVENT_TIMER
// This test must go at the beginning to ensure the EVENT_TIMER register does not get written by a different event
TEST (SourceTriggerEventTimerTest)
{
    std::cout << "Start! TEST(SourceTriggerEventTimer)" << std::endl;
    // run on tester only
    if (isSim())
        return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
        return;

    StringS const waveformName("RampWaveform");
    double const vfRange(1.8);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClampMax(MAX_CURRENT * 0.5); // to prevent power overload
    double const iClampMin(MIN_CURRENT * 0.5); // to prevent power overload
    double const waveformRange(1.8);

    PinML const sourcePins("SourcePins");
    PinML const measPins("MeasurePins");
    PinML const allPins(sourcePins + measPins);
    unsigned int const gangMultiplier(1);
    
    unsigned int const numPins(measPins.GetNumPins());
    VI.SetAccuracy(measPins, VI_ACCURACY_LOW);
    VI.Gate(allPins, VI_GATE_OFF_HIZ);

    VI.SetInvalidMeasureValue(measPins, 2e32);
    VI.InitializeMeasure(measPins);
    VI.ClearMeasurements(measPins);
    VI.SetMeasureVRange (measPins, 2.0);
    VI.SetMeasureSamples(measPins, 100);

    VI.Force(sourcePins, VI_FORCE_V, 1.0, vfRange, iClampMax*gangMultiplier, iClampMin*gangMultiplier);

    VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(sourcePins, VI_MODE_REMOTE);
    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
    VI.ConnectDZ(measPins, VI_MODE_REMOTE);
    VI.Gate(sourcePins, VI_GATE_ON);
    TIME.Wait(0.002); // wait 2 msec

    double startLevel(0.1);
    double stopLevel(1.6);

    unsigned int const waveformSamples(trigSamples);
    double const waveformSampleRate(10000.0);
    VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
    VI.SetWaveformRange(waveformName, waveformRange);
    VI.LoadWaveform(waveformName);
    VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
    VI.SetWaveformLoopCount(waveformName, 1);

    SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
    VI.ConnectSourceTrigger(sourcePins, VI_TRIGGER_START, mySyncVis72S);

    CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, VI_TRIGGER_START));
    CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, VI_TRIGGER_START));

    VI.SelectWaveform(waveformName, sourcePins);
    VI.PrepareWaveform();

    // SPR172932[FIXED]: After starting waveform, EVENT_TIMER register was not set. If we measure
    // the waveform with a pin on the same segment, the EVENT_TIMER does get set so the problem is masked.
    // Verify here that the register is being set after StartWaveform(), BEFORE StartMeasure().
    // Clear EVENT_TIMER before starting the waveform to ensure StartWaveform() sets this register
    RegWrite(sourcePins, EVENT_TIMER, 0x0);
    CHECK_EQUAL(0x0, RegRead(sourcePins, EVENT_TIMER));
    VI.StartWaveform(sourcePins);
    double eventTimerValue = (1 / waveformSampleRate) / 20e-9; // (EVENT_TIMER_LSB: 20e-9)
    CHECK_EQUAL(eventTimerValue, RegRead(sourcePins, EVENT_TIMER));

    // Before the trigger is sent, we should not measure any waveform
    TIME.Wait(100e-3);
    FloatM1D Vout;
    VI.MeasureVAverage (measPins, Vout, 0.94);
    CHECK_CLOSE(0.94, Vout, 0.1); // expect 1.0 but there is some offset

    SYS.GenerateTrigger(sysTrigOut1Pin);
    TIME.Wait(100e-3);
    // After the trigger is sent, we should now measure the waveform stop value
    VI.MeasureVAverage (measPins, Vout, 1.51);
    CHECK_CLOSE(1.51, Vout, 0.15); // expect 1.6 but there is some offset

    VI.StopWaveform(sourcePins);
    VI.DisconnectSourceTrigger(sourcePins, VI_TRIGGER_START);
    SYS.DisconnectSyncRef(sysTrigOut1Pin);

    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, VI_TRIGGER_START));

    VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);
    VI.Gate(sourcePins, VI_GATE_OFF_HIZ); // include force 0V
    VI.Disconnect(sourcePins);
    VI.Disconnect(measPins);

    VI.DeleteWaveform(waveformName);
}
#endif //SOURCE_TRIGGER_EVENT_TIMER


// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Ramp waveform
#ifdef VFVM_RAMP_WAVEFORM
TEST(VFVMRampWaveform)
{
    std::cout << "Start! TEST(VFVMRampWaveform)" << std::endl;
    // run on tester only
    if (isSim())
        return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
        return;

        StringS StartSyncBurst("Th2");
        StringS StepSyncBurst("Th3");

        enum { notConnected=0, Configured, Enabled };
        enum { trigTypeSize = 2, gangSize = 4, connectedSize = 3 };
        VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
        VI_MEASURE_MODE measureModes[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
        unsigned int SampleAverageCounts[] = {1, 2};
        const char* sourcePinGroups[gangSize] = {"SourcePins", "SourceGangBy2Pins", "SourceGangBy4Pins", "SourceGangBy8Pins"};
        const char* measPinGroups[gangSize] = {"MeasurePins", "MeasGangBy2Pins", "MeasGangBy4Pins", "MeasGangBy8Pins"};
        unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

        StringS const waveformName("RampWaveform");
        double const vfRange(1.8);
        double const vmRange(1.8);
        double const vClamp(6.0);
        double const iClampMax(MAX_CURRENT * 0.5); // to prevent power overload
        double const iClampMin(MIN_CURRENT * 0.5); // to prevent power overload
        double const waveformRange(1.8);

        enum {sourceEvent=1, measureEvent=2};

        EXP_EVENT_REG expRegsSource[trigTypeSize][connectedSize] = 
        {
            {
                // step
                {0x0010, 0x0000, 0x0000}, // not connected
                {0x0010, 0x0000, sourceEvent}, // Configured
                {0x0010, 0x0000, sourceEvent | FORCE_EVENTS_CONFIG_EVNT_EN} // Enabled
            },
            {
                // start
                {0x0010, 0x0000, 0x0000}, // not connected
                {0x0010, 0x0000, (sourceEvent<<FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET) | FORCE_EVENTS_CONFIG_INTERNAL_TIMER }, // Configured
                {0x0010, 0x0000, (sourceEvent<<FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET) | FORCE_EVENTS_CONFIG_INTERNAL_TIMER | FORCE_EVENTS_CONFIG_EVNT1_EN | FORCE_EVENTS_CONFIG_EVNT_EN} // Enabled
            }
        };
        EXP_EVENT_REG expRegsMeasure[trigTypeSize][connectedSize] = 
        {
            {
                // step
                {0x0010, 0x0000, 0x0000}, // not connected
                {0x0010, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                         (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                         (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET),
                                0x0000}, // Configured
                {0x0100, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                         (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                         (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET) |
                         MEASURE_EVENTS_CONFIG_DPS_ENABLE,
                                0x0000} // Enabled
            },
            {
                // start
                {0x0010, 0x0000, 0x0000}, // not connected
                {0x0010 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET), 
                        (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                        (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                        (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER), 
                            0x0000}, // Configured
                {0x0100 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET), 
                        (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                        (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                        (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER) |
                        (MEASURE_EVENTS_CONFIG_DPS_ENABLE), 
                            0x0000} // Enabled
            }
        };

        // expected sample results
        double const expectedSamples[2][16] = 
        {
            {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6},
            {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6}
        };
        FloatM2D const expectedSampleM2D(expectedSamples);
        FloatM2D const toleranceSampleM2D(expectedSampleM2D * tolerancePercent + toleranceOffset);

        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetTimeout(defaultTimeout); // 2 sec timeout

        SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
        SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);

        for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
        {
            PinML const sourcePins(sourcePinGroups[gangIdx]);
            PinML const measPins(measPinGroups[gangIdx]);
            PinML const allPins(sourcePins + measPins);
            unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
            
            unsigned int const numPins(measPins.GetNumPins());
            FloatM1D utlVoidM1D(numPins);
            utlVoidM1D = UTL_VOID; 
            FloatM2D utlVoidM2D(numPins);
            utlVoidM2D = UTL_VOID;
            
            VI.SetAccuracy(measPins, VI_ACCURACY_LOW);

            // expected average results
            FloatS1D expectedAvgS1D(numPins);
            expectedAvgS1D[0] = 0.8;
            for (unsigned int j = 1; j < numPins; ++j)
            {
                expectedAvgS1D[j] = expectedAvgS1D[0];
            }
            double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
            FloatM1D const expectedAvgM1D(expectedAvgS1D);

            //for (int sampleAvgCountIdx = 0; sampleAvgCountIdx < sizeof(SampleAverageCounts)/sizeof(SampleAverageCounts[0]); ++sampleAvgCountIdx)
            int sampleAvgCountIdx = 0;
            {
                unsigned int SampleAverageCount = SampleAverageCounts[sampleAvgCountIdx];
                VI.SetSamplesAverageCount(measPins, SampleAverageCount);
                
                for (int measModeIdx = 0; measModeIdx < sizeof(measureModes)/sizeof(measureModes[0]); ++measModeIdx)
                {
                    VI_MEASURE_MODE measureMode(measureModes[measModeIdx]);
                    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) 
                    {
                        CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
                        CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
                        CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));

                        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
                        VI.Gate(allPins, VI_GATE_OFF_HIZ);

                        VI.SetInvalidMeasureValue(measPins, 2e32);
                        VI.InitializeMeasure(measPins);
                        VI.ClearMeasurements(measPins);

                        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax*gangMultiplier, iClampMin*gangMultiplier);

                        VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_LOCAL);
                        VI.ConnectDZ(sourcePins, VI_MODE_REMOTE);
                        VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
                        VI.ConnectDZ(measPins, VI_MODE_REMOTE);
                        VI.Gate(sourcePins, VI_GATE_ON);
                        TIME.Wait(0.002); // wait 2 msec

                        double startLevel(0.1);
                        double stopLevel(1.6);  // 1.6

                        unsigned int const waveformSamples(trigSamples);
                        double const waveformSampleRate(10000.0);   // 10000.0  max 100000.0
                        VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
                        VI.SetWaveformRange(waveformName, waveformRange);
                        VI.LoadWaveform(waveformName);
                        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

                        //Check before connected
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expGateEvents,  RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expMeasureEvents,  RegRead(sourcePins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expForceEvents,  RegRead(sourcePins, FORCE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));
                        // only check the bits that matter. The actual measure event lines can be set to anything at this point
                        CHECK_MASK(     expRegsMeasure[trigTypeIdx][notConnected].expMeasureEvents,  
                                        RegRead(measPins, MEASURE_EVENTS_CONFIG),
                                        MEASURE_EVENTS_CONFIG_DPS_ENABLE | MEASURE_EVENTS_CONFIG_PCL_ENABLE | MEASURE_EVENTS_CONFIG_PVM_ENABLE);
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                        VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                        VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                        CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                        CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                        CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                        CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expGateEvents,  RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expMeasureEvents,  RegRead(sourcePins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expForceEvents,  RegRead(sourcePins, FORCE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                        VI.SelectWaveform(waveformName, sourcePins);
                        VI.PrepareWaveform();
                        VI.StartWaveform(sourcePins);

                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));

                        // start measure
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_V,
                            measureMode,
                            vmRange,
                            trigSamples,
                            triggerDelay);

                        //Check after connected
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Enabled].expGateEvents,  RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Enabled].expMeasureEvents,  RegRead(sourcePins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Enabled].expForceEvents,  RegRead(sourcePins, FORCE_EVENTS_CONFIG));

                        if(1 == trigTypeIdx)
                        {
                            CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expGateEvents | GATE_EVENT_CONFIG_EVNT_EN,  RegRead(measPins, GATE_EVENT_CONFIG));
                        }
                        else
                        {
                            CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));
                        }

                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));
                        CHECK_EQUAL((trigType == VI_TRIGGER_STEP ? WAVE_CONFIG_START_WAVE : 0),  RegRead(sourcePins, WAVE_CONFIG) & 0x3FF);

                        CHECK_EQUAL(0, RegRead(sourcePins, WAVE_BUF_POINTER));
                        CHECK_EQUAL(0, RegRead(sourcePins, WAVE_BUF_START));
                        CHECK_EQUAL(trigSamples-1, RegRead(sourcePins, WAVE_BUF_END));

                        if (trigType == VI_TRIGGER_STEP) 
                        {
                            for( unsigned int x=0; x <trigSamples; x++)     // 16 triggering
                            {
                                SYS.GenerateTrigger(sysTrigOut1Pin);
                                TIME.Wait(rampDelay);
                                CHECK_EQUAL(x, RegRead(sourcePins, WAVE_BUF_POINTER));
                                CHECK_EQUAL(x, RegRead(measPins, MEAS_BUF_POINTER));

                                SYS.GenerateTrigger(sysTrigOut2Pin);
                                TIME.Wait(rampDelay);
                                CHECK_EQUAL(x, RegRead(sourcePins, WAVE_BUF_POINTER));
                                CHECK_EQUAL(x+1, RegRead(measPins, MEAS_BUF_POINTER));
                            }
                            WaitMacro();
                            UnsignedM1D UnsignedResults;
                            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                            CHECK_EQUAL(trigSamples, UnsignedResults);
                            FloatM2D resultsM2D;
                            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                            for( unsigned int y=0; y <numPins; y++) 
                            {
                                for( unsigned int x=0; x <trigSamples; x++) 
                                {
                                    CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                                }
                            }
                        } 
                        else 
                        {
                            SYS.GenerateTrigger(sysTrigOut1Pin);
                            TIME.Wait(85e-6); // Reduced by 15us as SPR186879 increases SYS.GenerateTrigger() time enough to desync src/msr by one step
                            SYS.GenerateTrigger(sysTrigOut2Pin);
                            TIME.Wait(triggerDelay);
                            WaitMacro();
                            CHECK_EQUAL(false, VI.Wait(measPins));
                            UnsignedM1D UnsignedResults;
                            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                            CHECK_EQUAL(trigSamples, UnsignedResults);
                            
                            if (VI_MEASURE_SAMPLES == measureMode)
                            {
                                FloatM2D resultsM2D;
                                VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                                CHECK_CLOSE(expectedSampleM2D, resultsM2D, toleranceAvg);
                            }
                            else
                            {
                                FloatM1D resultsM1D;
                                VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
                                CHECK_CLOSE(expectedAvgM1D, resultsM1D, toleranceAvg);
                            }
                        }
                        VI.ClearMeasurements(measPins);

                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Enabled].expGateEvents, RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expGateEvents, RegRead(measPins, GATE_EVENT_CONFIG));

                        if (trigType == VI_TRIGGER_STEP) 
                        {
                            VI.ClearMeasurements(measPins);

                            VI.DisconnectSourceTrigger(sourcePins, trigType);
                            VI.DisconnectMeasureTrigger(measPins, trigType);

                            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                            VI.StopWaveform(sourcePins);

                            VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                            VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                            CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                            CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                            CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                            CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                            VI.SelectWaveform(waveformName, sourcePins);
                            VI.PrepareWaveform();
                            VI.StartWaveform(sourcePins);

                            // start measure
                            VI.StartMeasure(
                                measPins,
                                VI_MEASURE_V,
                                VI_MEASURE_SAMPLES,
                                vmRange,
                                trigSamples,
                                triggerDelay);
                            //Temp enable measure
                            RegWrite(measPins, MEASURE_EVENTS_CONFIG, MEASURE_EVENTS_CONFIG_DPS_ENABLE);

                            {
                                for( unsigned int x=0; x <trigSamples; x++) 
                                {
                                    SYS.GenerateTrigger(sysTrigOut1Pin);
                                    TIME.Wait(100e-6); // Wait 10 uSec to avoid missed events
                                    SYS.GenerateTrigger(sysTrigOut2Pin);
                                    TIME.Wait(rampDelay);
                                }
                                WaitMacro();
                                CHECK_EQUAL(false, VI.Wait(measPins));
                                UnsignedM1D UnsignedResults;
                                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                                CHECK_EQUAL(trigSamples, UnsignedResults);
                                FloatM2D resultsM2D;
                                if (trigSamples == UnsignedResults)
                                {
                                    VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                                    for( unsigned int y=0; y <numPins; y++) 
                                    {
                                        for( unsigned int x=1; x <trigSamples; x++) 
                                        {
                                            CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                                        }
                                    }
                                }
                            }
                            VI.ClearMeasurements(measPins);
                        }

                        VI.StopWaveform(sourcePins);

                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expGateEvents,  RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expMeasureEvents,  RegRead(sourcePins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][Configured].expForceEvents,  RegRead(sourcePins, FORCE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));

                        VI.DisconnectSourceTrigger(sourcePins, trigType);
                        VI.DisconnectMeasureTrigger(measPins, trigType);

                        //Check after disconnected connected
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expGateEvents,  RegRead(sourcePins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expMeasureEvents,  RegRead(sourcePins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsSource[trigTypeIdx][notConnected].expForceEvents,  RegRead(sourcePins, FORCE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expGateEvents & 0xff0,  RegRead(measPins, GATE_EVENT_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                        CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                        CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                        CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

                        VI.Gate(sourcePins, VI_GATE_OFF_HIZ); // include force 0V
                        VI.Disconnect(sourcePins);
                        VI.Disconnect(measPins);

                        VI.DeleteWaveform(waveformName);
                    }
                    CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
                    CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
                    CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));
                    RegWrite(sourcePins, EVENTS_SKIPPED, 0);
                    RegWrite(sourcePins, ADC_EVENTS_SKIPPED, 0);
                    RegWrite(sourcePins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

                    CHECK_MASK( 0, RegRead(measPins, FPGA_STATUS), 0xFFFC);
                    CHECK_EQUAL( 0, RegRead(measPins, EVENTS_SKIPPED));
                    CHECK_EQUAL( 0, RegRead(measPins, ADC_EVENTS_SKIPPED));
                    RegWrite(measPins, EVENTS_SKIPPED, 0);
                    RegWrite(measPins, ADC_EVENTS_SKIPPED, 0);
                    RegWrite(measPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
            }
        }
        VI.SetSamplesAverageCount(measPins, 1);
    }
    SYS.DisconnectSyncRef(sysTrigOut1Pin);
    SYS.DisconnectSyncRef(sysTrigOut2Pin);
}
#endif //VFVM_RAMP_WAVEFORM

#ifdef VFVM_TRIANGLE_WAVEFORM
/******************  New ******************************/
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveform)
{
    std::cout << "Start! TEST(VFVMTriangleWaveform)" << std::endl;
    // run on tester only
    if (isSim())
    {
          return;
    }

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        StringS StartSyncBurst("Th2");
        StringS StepSyncBurst("Th3");

        enum { trigTypeSize = 2 };
        VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

        PinML const sourcePins("SourcePins");
        PinML const measPins("MeasurePins");
        PinML const allPins(sourcePins + measPins);
        StringS const waveformName("TriangleWaveform");
        double const vfRange(1.8);
        double const vmRange(1.8);
        double const vClamp(6.0);
        double const iClampMax(MAX_CURRENT);
        double const iClampMin(MIN_CURRENT);
        double const waveformRange(1.8);

        unsigned int const numPins(measPins.GetNumPins());
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        // expected sample results
        double const expectedSamples[2][16] = 
        {
            {0.1, 0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875},
            {0.1, 0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875},
        };
        FloatM2D const expectedSampleM2D(expectedSamples);
        FloatM2D const toleranceSampleM2D(expectedSampleM2D * tolerancePercent + toleranceOffset);
        // expected average results
        FloatS1D expectedAvgS1D(numPins);
        expectedAvgS1D[0] = 0.1005;
        for (unsigned int j = 1; j < numPins; ++j)
        {
            expectedAvgS1D[j] = expectedAvgS1D[0];
        }
        double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
        FloatM1D const expectedAvgM1D(expectedAvgS1D);

        VI.SetAccuracy(measPins, VI_ACCURACY_HIGH);
        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);

        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetTimeout(defaultTimeout); // 2 sec timeout

        for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) 
        {
            VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

            VI.Gate(allPins, VI_GATE_OFF_HIZ);

            VI.SetInvalidMeasureValue(measPins, 2e32);
            VI.InitializeMeasure(measPins);

            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

            VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(allPins, VI_GATE_ON);
            TIME.Wait(0.002); // wait 2 msec

            double startLevel(0.1);
            double peakLevel(1.6);
            unsigned int const waveformSamples(trigSamples);
            double const waveformSampleRate(10000.0);
            VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, waveformSamples);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

            // CPU Trigger
            SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
            SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
            VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
            VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

            CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
            CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
            CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
            CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);

            // start measure
            VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                vmRange,
                (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                triggerDelay);

            if (trigType == VI_TRIGGER_STEP) 
            {
                for( unsigned int x=0; x <trigSamples; x++) 
                {
                    SYS.GenerateTrigger(sysTrigOut1Pin);
                    TIME.Wait(triggerDelay/2);
                    SYS.GenerateTrigger(sysTrigOut2Pin);
                    TIME.Wait(triggerDelay/2);
                }
                WaitMacro();
                CHECK_EQUAL(false, VI.Wait(measPins));
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(trigSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                for( unsigned int y=0; y <numPins; y++) 
                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                    }
                }
            } 
            else 
            {
                SYS.GenerateTrigger(sysTrigOut1Pin);
                SYS.GenerateTrigger(sysTrigOut2Pin);
                TIME.Wait(triggerDelay);
                WaitMacro();
                CHECK_EQUAL(false, VI.Wait(measPins));
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults);
                FloatM1D resultsM1D;
                VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
                CHECK_CLOSE(expectedAvgM1D, resultsM1D, toleranceAvg);
            }
            VI.ClearMeasurements(measPins);

            if (trigType == VI_TRIGGER_STEP) 
            {
                // start measure
                VI.StartMeasure(
                    measPins,
                    VI_MEASURE_V,
                    (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                    vmRange,
                    (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                    triggerDelay);
                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        SYS.GenerateTrigger(sysTrigOut1Pin);
                        TIME.Wait(6e-6); // Wait 6 u to avoid missed events
                        SYS.GenerateTrigger(sysTrigOut2Pin);
                        TIME.Wait(rampDelay);
                    }
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(trigSamples, UnsignedResults);
                    if (UnsignedResults > 0)
                    {
                        FloatM2D resultsM2D;
                        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                        for( unsigned int y=0; y <numPins; y++) 
                        {
                            for( unsigned int x=0; x <trigSamples; x++) 
                            {
                                CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                            }
                        }
                    }
                }
                VI.ClearMeasurements(measPins);

                VI.DisconnectSourceTrigger(sourcePins, trigType);
                VI.DisconnectMeasureTrigger(measPins, trigType);

                CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                // Since this is a negative test to test the time,
                // reduce the timeout to be faster
                VI.SetTimeout(0.1); // 100 mili sec timeout

                SYS.GenerateTrigger(sysTrigOut1Pin);
                SYS.GenerateTrigger(sysTrigOut2Pin);

                // Triggers are disconnected so the triggers will not cause busy
                CHECK_EQUAL(false, VI.Wait(measPins));

                {
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(0, UnsignedResults);
                }
                VI.ClearMeasurements(measPins);

                // After done with a negative test, restore back the 2 second timeout
                VI.SetTimeout(defaultTimeout); // 2 sec timeout

                VI.StopWaveform(sourcePins);

                VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                VI.SelectWaveform(waveformName, sourcePins);
                VI.PrepareWaveform();
                VI.StartWaveform(sourcePins);

                // start measure
                VI.StartMeasure(
                    measPins,
                    VI_MEASURE_V,
                    VI_MEASURE_SAMPLES,
                    vmRange,
                    trigSamples,
                    UTL_VOID);

                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        SYS.GenerateTrigger(sysTrigOut1Pin);
                        TIME.Wait(triggerDelay/2);
                        SYS.GenerateTrigger(sysTrigOut2Pin);
                        TIME.Wait(triggerDelay/2);
                    }
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(trigSamples, UnsignedResults);
                    FloatM2D resultsM2D;
                    VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                    for( unsigned int y=0; y <numPins; y++) 
                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                        }
                    }
                }
                VI.ClearMeasurements(measPins);
            }

            VI.StopWaveform(sourcePins);

            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);
            SYS.DisconnectSyncRef(sysTrigOut1Pin);
            SYS.DisconnectSyncRef(sysTrigOut2Pin);

            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

            VI.Gate(allPins, VI_GATE_OFF_HIZ); // include force 0V
            VI.Disconnect(allPins);

            VI.DeleteWaveform(waveformName);

            CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));
            RegWrite(sourcePins, EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

            CHECK_MASK( 0, RegRead(measPins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(measPins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(measPins, ADC_EVENTS_SKIPPED));
            RegWrite(measPins, EVENTS_SKIPPED, 0);
            RegWrite(measPins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(measPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        }
    }
}
#endif //VFVM_TRIANGLE_WAVEFORM

#ifdef VFVM_SINE_WAVEFORM
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Sine waveform
TEST(VFVMSineWaveform)
{
    std::cout << "Start! TEST(VFVMSineWaveform)" << std::endl;
    // run on tester only
    if (isSim())
    {
          return;
    }

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        StringS StartSyncBurst("Th2");
        StringS StepSyncBurst("Th3");

        enum { trigTypeSize = 2 };
        VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

        PinML const sourcePins("SourcePins");
        PinML const measPins("MeasurePins");
        PinML const allPins(sourcePins + measPins);
        StringS const waveformName("SineWaveform");
        double const vfRange(1.8);
        double const vmRange(1.8);
        double const vClamp(6.0);
        double const iClampMax(MAX_CURRENT);
        double const iClampMin(MIN_CURRENT);
        double const waveformRange(1.8);

        unsigned int const numPins(measPins.GetNumPins());
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        // expected sample results
        double const expectedSamples[2][16] = 
        {
            {1.01955, 1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741 },
            {1.01955, 1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741 },
        };
        FloatM2D const expectedSampleM2D(expectedSamples);
        FloatM2D const toleranceSampleM2D(expectedSampleM2D * 0.20);
        // expected average results
        FloatS1D expectedAvgS1D(numPins);
        expectedAvgS1D[0] = 0.45;
        for (unsigned int j = 1; j < numPins; ++j)
        {
            expectedAvgS1D[j] = expectedAvgS1D[0];
        }
        double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
        FloatM1D const expectedAvgM1D(expectedAvgS1D);

        VI.ForceV( measPins, 0.0 );
        VI.ForceV( sourcePins, 0.0 );
        
        VI.SetAccuracy(measPins, VI_ACCURACY_HIGH);
        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);

        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetTimeout(defaultTimeout); // 2 sec timeout

        for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) 
        {
            VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

            FloatM1D utlVoidM1D(measPins.GetNumPins());
            utlVoidM1D = UTL_VOID; 
            FloatM2D utlVoidM2D(measPins.GetNumPins());
            utlVoidM2D = UTL_VOID; 

            VI.Gate(allPins, VI_GATE_OFF_HIZ);

            VI.SetInvalidMeasureValue(measPins, 2e32);
            VI.InitializeMeasure(measPins);

            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

            VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(allPins, VI_GATE_ON);
            TIME.Wait(0.002); // wait 2 msec

            double amplitude(0.8);
            double offset(0.9);
            double const freq(1000);
            double const phase(0.15);
            unsigned int const waveformSamples(trigSamples);
            double const waveformSampleRate(10000.0);
            VI.DefineSineWaveform(
                waveformName,
                sourcePins,
                amplitude,
                offset,
                freq,
                phase,
                waveformSamples,
                VI_FORCE_V);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

            SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
            SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
            VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
            VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

            CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
            CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
            CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
            CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);

            VI.ClearMeasurements(measPins);

            // start measure
            VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                vmRange,
                (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                UTL_VOID);

            if (trigType == VI_TRIGGER_STEP) 
            {  
                for( unsigned int x=0; x <trigSamples; x++) 
                {
                    SYS.GenerateTrigger(sysTrigOut1Pin);
                    TIME.Wait(triggerDelay/2);
                    SYS.GenerateTrigger(sysTrigOut2Pin);
                    TIME.Wait(triggerDelay/2);
                }
                WaitMacro();
                CHECK_EQUAL(false, VI.Wait(measPins));
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(trigSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedSampleM2D, resultsM2D, toleranceSampleM2D);
                for( unsigned int y=0; y <numPins; y++) 
                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                    }
                }
            } 
            else 
            {
                SYS.GenerateTrigger(sysTrigOut1Pin);
                SYS.GenerateTrigger(sysTrigOut2Pin);
                TIME.Wait(triggerDelay);
                WaitMacro();
                CHECK_EQUAL(false, VI.Wait(measPins));
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults);
                FloatM1D resultsM1D;
                VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
            }
            VI.ClearMeasurements(measPins);

            if (trigType == VI_TRIGGER_STEP) 
            {
                // start measure
                VI.StartMeasure(
                    measPins,
                    VI_MEASURE_V,
                    (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                    vmRange,
                    (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                    UTL_VOID);
                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        SYS.GenerateTrigger(sysTrigOut1Pin);
                        TIME.Wait(triggerDelay/2);
                        SYS.GenerateTrigger(sysTrigOut2Pin);
                        TIME.Wait(triggerDelay/2);
                    }
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(trigSamples, UnsignedResults);
                    FloatM2D resultsM2D;
                    if (UnsignedResults > 0)
                    {
                        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                    }
                    for( unsigned int y=0; y <numPins; y++) 
                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                        }
                    }
                }
                VI.ClearMeasurements(measPins);

                VI.DisconnectSourceTrigger(sourcePins, trigType);
                VI.DisconnectMeasureTrigger(measPins, trigType);

                CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                // Since this is a negative test to test the time,
                // reduce the timeout to be faster
                VI.SetTimeout(0.1); // 100 mili sec timeout

                SYS.GenerateTrigger(sysTrigOut1Pin);
                SYS.GenerateTrigger(sysTrigOut2Pin);
                // Triggers are disconnected so the triggers will not cause busy
                CHECK_EQUAL(false, VI.Wait(measPins));

                {
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(0, UnsignedResults);
                }
                VI.ClearMeasurements(measPins);

                // After done with a negative test, restore back the 2 second timeout
                VI.SetTimeout(defaultTimeout); // 2 sec timeout

                VI.StopWaveform(sourcePins);

                VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                VI.SelectWaveform(waveformName, sourcePins);
                VI.PrepareWaveform();
                VI.StartWaveform(sourcePins);

                // start measure
                VI.StartMeasure(
                    measPins,
                    VI_MEASURE_V,
                    VI_MEASURE_SAMPLES,
                    vmRange,
                    trigSamples,
                    UTL_VOID);

                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        SYS.GenerateTrigger(sysTrigOut1Pin);
                        TIME.Wait(triggerDelay/2);
                        SYS.GenerateTrigger(sysTrigOut2Pin);
                        TIME.Wait(triggerDelay/2);
                    }
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(trigSamples, UnsignedResults);
                    FloatM2D resultsM2D;
                    VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                    for( unsigned int y=0; y <numPins; y++) 
                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                        }
                    }
                }
                VI.ClearMeasurements(measPins);
            }
            VI.StopWaveform(sourcePins);

            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);
            SYS.DisconnectSyncRef(sysTrigOut1Pin);
            SYS.DisconnectSyncRef(sysTrigOut2Pin);

            CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
            CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

            VI.Gate(allPins, VI_GATE_OFF_HIZ); // include force 0V
            VI.Disconnect(allPins);

            VI.DeleteWaveform(waveformName);

            CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));
            RegWrite(sourcePins, EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

            CHECK_MASK( 0, RegRead(measPins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(measPins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(measPins, ADC_EVENTS_SKIPPED));
            RegWrite(measPins, EVENTS_SKIPPED, 0);
            RegWrite(measPins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(measPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        }
    }
}
#endif //VFVM_SINE_WAVEFORM

#ifdef VFVM_ARBITRARY_WAVEFORM
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveform)
{
    std::cout << "Start! TEST(VFVMArbitraryWaveform)" << std::endl;
    // run on tester only
    if (isSim())
    {
      return;
    }

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        StringS StartSyncBurst("Th2");
        StringS StepSyncBurst("Th3");

        enum { trigTypeSize = 2 };
        VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

        PinML const sourcePins("SourcePins");
        PinML const measPins("MeasurePins");
        PinML const allPins(sourcePins + measPins);
        StringS const waveformName("ArbitraryWaveform");
        double const vfRange(1.8);
        double const vmRange(1.8);
        double const vClamp(6.0);
        double const iClampMax(MAX_CURRENT);
        double const iClampMin(MIN_CURRENT);
        double const waveformRange(1.8);

        unsigned int const numPins(measPins.GetNumPins());
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        // expected sample results
        double const expectedSamples[2][16] = 
        {
            {0.1, 0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375},
            {0.1, 0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375},
        };
        FloatM2D const expectedSampleM2D(expectedSamples);
        FloatM2D const toleranceSampleM2D(expectedSampleM2D * tolerancePercent + toleranceOffset);
        // expected average results
        FloatS1D expectedAvgS1D(numPins);
        expectedAvgS1D[0] = 0.0980;
        for (unsigned int j = 1; j < numPins; ++j)
        {
            expectedAvgS1D[j] = expectedAvgS1D[0];
        }
        double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
        FloatM1D const expectedAvgM1D(expectedAvgS1D);

        VI.SetAccuracy(measPins, VI_ACCURACY_HIGH);
        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);

        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetTimeout(defaultTimeout); // 2 sec timeout

        FloatS1D dataS1D(trigSamples);
        RWFloatS1DIter dataS1DItr(dataS1D.Begin());
        for (unsigned int i = 0; i < trigSamples; ++i, ++dataS1DItr) 
        {
            (*dataS1DItr) = 0.1 + i * (1.7/trigSamples);
        }
        
        FloatM1D dataM1D(trigSamples, 0.0);
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) 
        {
            dataM1D[*s1] = dataS1D;
        }
        
        for (int data_per_site = 0; data_per_site < 2; ++data_per_site)
        {
            for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) 
            {
                VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

                FloatM1D utlVoidM1D(measPins.GetNumPins());
                utlVoidM1D = UTL_VOID; 
                FloatM2D utlVoidM2D(measPins.GetNumPins());
                utlVoidM2D = UTL_VOID; 

                VI.Gate(allPins, VI_GATE_OFF_HIZ);

                VI.SetInvalidMeasureValue(measPins, 2e32);
                VI.InitializeMeasure(measPins);

                VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

                VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Gate(allPins, VI_GATE_ON);
                TIME.Wait(0.002); // wait 2 msec

                unsigned int const waveformSamples(trigSamples);
                double const waveformSampleRate(10000.0);
                VI.DefineWaveform (waveformName, sourcePins);
                VI.SetWaveformRange(waveformName, waveformRange);
                if(1 == data_per_site)
                {
                    VI.LoadWaveform(waveformName, dataM1D);
                }
                else
                {
                    VI.LoadWaveform(waveformName, dataS1D);
                }
                VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

                SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
                SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
                VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                VI.SelectWaveform(waveformName, sourcePins);
                VI.PrepareWaveform();
                VI.StartWaveform(sourcePins);

                // start measure
                VI.StartMeasure(
                    measPins,
                    VI_MEASURE_V,
                    (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                    vmRange,
                    (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                    UTL_VOID);

                if (trigType == VI_TRIGGER_STEP) 
                {
                    for( unsigned int x=0; x <trigSamples; x++) 
                    {
                        SYS.GenerateTrigger(sysTrigOut1Pin);
                        TIME.Wait(triggerDelay/2);
                        SYS.GenerateTrigger(sysTrigOut2Pin);
                        TIME.Wait(triggerDelay/2);
                    }
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(trigSamples, UnsignedResults);
                    FloatM2D resultsM2D;
                    if (UnsignedResults > 0)
                    {
                        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                    }
                    for( unsigned int y=0; y <numPins; y++) 
                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                        }
                    }
                } 
                else 
                {
                    SYS.GenerateTrigger(sysTrigOut1Pin);
                    SYS.GenerateTrigger(sysTrigOut2Pin);
                    TIME.Wait(triggerDelay);
                    WaitMacro();
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, UnsignedResults);
                    FloatM1D resultsM1D;
                    VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
                }
                VI.ClearMeasurements(measPins);

                if (trigType == VI_TRIGGER_STEP) 
                {
                    // start measure
                    VI.StartMeasure(
                        measPins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
                        UTL_VOID);
                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            SYS.GenerateTrigger(sysTrigOut1Pin);
                            TIME.Wait(triggerDelay/2);
                            SYS.GenerateTrigger(sysTrigOut2Pin);
                            TIME.Wait(triggerDelay/2);
                        }
                        WaitMacro();
                        CHECK_EQUAL(false, VI.Wait(measPins));
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(trigSamples, UnsignedResults);
                        FloatM2D resultsM2D;
                        if (UnsignedResults > 0)
                        {
                            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                            for( unsigned int y=0; y <2; y++) 
                            {
                                for( unsigned int x=1; x <trigSamples; x++) 
                                {
                                    CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                                }
                            }
                        }
                    }
                    VI.ClearMeasurements(measPins);

                    VI.DisconnectSourceTrigger(sourcePins, trigType);
                    VI.DisconnectMeasureTrigger(measPins, trigType);

                    CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                    CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                    // Since this is a negative test to test the time,
                    // reduce the timeout to be faster
                    VI.SetTimeout(0.1); // 100 mili sec timeout

                    SYS.GenerateTrigger(sysTrigOut1Pin);
                    SYS.GenerateTrigger(sysTrigOut2Pin);
                    // Triggers are disconnected so the triggers will not cause busy
                    CHECK_EQUAL(false, VI.Wait(measPins));

                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(0, UnsignedResults);
                    }
                    VI.ClearMeasurements(measPins);

                    // After done with a negative test, restore back the 2 second timeout
                    VI.SetTimeout(defaultTimeout); // 2 sec timeout

                    VI.StopWaveform(sourcePins);

                    VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
                    VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                    CHECK_EQUAL(CONNECT_ON, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                    CHECK_EQUAL(mySyncVis72S, VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                    CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                    VI.SelectWaveform(waveformName, sourcePins);
                    VI.PrepareWaveform();
                    VI.StartWaveform(sourcePins);

                    // start measure
                    VI.StartMeasure(
                        measPins,
                        VI_MEASURE_V,
                        VI_MEASURE_SAMPLES,
                        vmRange,
                        trigSamples,
                        UTL_VOID);

                    {
                        for( unsigned int x=0; x <trigSamples; x++) 
                        {
                            SYS.GenerateTrigger(sysTrigOut1Pin);
                            TIME.Wait(triggerDelay/2);
                            SYS.GenerateTrigger(sysTrigOut2Pin);
                            TIME.Wait(triggerDelay/2);
                        }
                        WaitMacro();
                        CHECK_EQUAL(false, VI.Wait(measPins));
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                        CHECK_EQUAL(trigSamples, UnsignedResults);
                        FloatM2D resultsM2D;
                        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                        for( unsigned int y=0; y <2; y++) 
                        {
                            for( unsigned int x=1; (x <trigSamples)&&(x <UnsignedResults); x++) 
                            {
                                CHECK_CLOSE(expectedSampleM2D[y][x], resultsM2D[y][x], toleranceSampleM2D[y][x] );
                            }
                        }
                    }
                    VI.ClearMeasurements(measPins);
                }

                VI.StopWaveform(sourcePins);

                VI.DisconnectSourceTrigger(sourcePins, trigType);
                VI.DisconnectMeasureTrigger(measPins, trigType);
                SYS.DisconnectSyncRef(sysTrigOut1Pin);
                SYS.DisconnectSyncRef(sysTrigOut2Pin);

                CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(sourcePins, trigType));
                CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(sourcePins, trigType));
                CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

                VI.Gate(allPins, VI_GATE_OFF_HIZ); // include force 0V
                VI.Disconnect(allPins);

                VI.DeleteWaveform(waveformName);
            }
        }
        CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));
        RegWrite(sourcePins, EVENTS_SKIPPED, 0);
        RegWrite(sourcePins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(sourcePins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

        CHECK_MASK( 0, RegRead(measPins, FPGA_STATUS), 0xFFFC);
        CHECK_EQUAL( 0, RegRead(measPins, EVENTS_SKIPPED));
        CHECK_EQUAL( 0, RegRead(measPins, ADC_EVENTS_SKIPPED));
        RegWrite(measPins, EVENTS_SKIPPED, 0);
        RegWrite(measPins, ADC_EVENTS_SKIPPED, 0);
        RegWrite(measPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
    }
}
#endif //VFVM_ARBITRARY_WAVEFORM

// Test: 1 syncs, static voltage, 2 Meas pins
#ifdef VFVMIM_STATIC_SYNC
TEST(VFVMIMStaticSyncEventTimer)
{
    std::cout << "Start! TEST(VFVMIMStaticSyncEventTimer)" << std::endl;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
    {
        return;
    }

    enum { notConnected=0, Configured, Enabled };
    enum { trigTypeSize = 2, gangSize = 4, connectedSize = 3 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    const char* sourcePinGroups[gangSize] = {"SourcePins", "SourceGangBy2Pins", "SourceGangBy4Pins", "SourceGangBy8Pins"};
    const char* measPinGroups[gangSize] = {"MeasurePins", "MeasGangBy2Pins", "MeasGangBy4Pins", "MeasGangBy8Pins"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

    double const vfRange(2.5);
    double const imRange(25.0e-3);
    double const vmRange(6.0);
    double const iClampMax(MAX_CURRENT * 0.5); // to prevent power overload
    double const iClampMin(MIN_CURRENT * 0.5); // to prevent power overload

    enum {sourceEvent=1, measureEvent=2};
    EXP_EVENT_REG expRegsMeasure[trigTypeSize][connectedSize] = 
    {
        {
            // step
            {0x0010, 0x0000, 0x0000}, // not connected
            {0x0010, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET),
                            0x0000}, // Configured
            {0x0100, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET) |
                     MEASURE_EVENTS_CONFIG_DPS_ENABLE,
                            0x0000} // Enabled
        },
        {
            // start
            {0x0010, 0x0000, 0x0000}, // not connected
            {0x0010 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET), 
                    (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER), 
                        0x0000}, // Configured
            {0x0010 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET) | GATE_EVENT_CONFIG_EVNT_EN, 
                    (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_DPS_ENABLE), 
                        0x0000} // Enabled
        }
    };
    
    EXP_EVENT_REG expRegsMeasurePVM[trigTypeSize][connectedSize] = 
    {
        {
            // step
            {0x0010, 0x0000, 0x0000}, // not connected
            {0x0010, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET),
                            0x0000}, // Configured
            {0x0100, (measureEvent << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | 
                     (measureEvent << MEASURE_EVENTS_CONFIG_PVM_OFFSET) |
                     MEASURE_EVENTS_CONFIG_PVM_ENABLE,
                            0x0000} // Enabled
        },
        {
            // start
            {0x0010, 0x0000, 0x0000}, // not connected
            {0x0010 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET), 
                    (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER), 
                        0x0000}, // Configured
            {0x0010 | (measureEvent << GATE_EVENT_CONFIG_EVNT_NO_OFFSET) | GATE_EVENT_CONFIG_EVNT_EN, 
                    (MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER) |
                    (MEASURE_EVENTS_CONFIG_PVM_ENABLE), 
                        0x0000} // Enabled
        }
    };

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
        for(int i = 0; i < 5; ++i)
        {
            PinML const sourcePins(sourcePinGroups[gangIdx]);
            PinML const measPins(measPinGroups[gangIdx]);
            PinML const allPins(sourcePins + measPins);
            unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
            
            unsigned int const numPins(measPins.GetNumPins());
            FloatM1D utlVoidM1D(numPins);
            utlVoidM1D = UTL_VOID; 
            FloatM2D utlVoidM2D(numPins);
            utlVoidM2D = UTL_VOID;

            VI.SetAccuracy(measPins, VI_ACCURACY_HIGH);
            VI.SetAccuracy(measPins, VI_ACCURACY_LOW);

            // expected average results
            double const vForceValue = 0.5;
            double const expectedAvg = vForceValue;
            double const toleranceAvg = 0.2 * vForceValue; // x% of expected value

            for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) 
            {
                VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
                VI.Gate(allPins, VI_GATE_OFF_HIZ);
                int expEventsConfig;
                if(0 == trigTypeIdx)
                {
                    expEventsConfig = 0x10;
                }
                else
                {
                    expEventsConfig = 0x12;
                }

                // stop the event timer
                // the problem was that with samples = 1, the event timer was not started
                // so make sure the timer is stopped by writing an illegal value
                RegWrite(measPins, EVENT_TIMER, 0x0);
            
                VI.SetInvalidMeasureValue(measPins, 2e32);
                VI.InitializeMeasure(measPins);
                
                VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax*gangMultiplier, iClampMin*gangMultiplier);

                VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ConnectDZ(sourcePins, VI_MODE_REMOTE);
                VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
                VI.ConnectDZ(measPins, VI_MODE_REMOTE);
                VI.Gate(sourcePins, VI_GATE_ON);
                TIME.Wait(0.002); // wait 2 msec

                //Check before connected
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
                VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

                CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL(mySyncVis72M, VI.GetMeasureTriggerSyncRef(measPins, trigType));

                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Configured].expGateEvents,  RegRead(measPins, GATE_EVENT_CONFIG));

                VI.ClearMeasurements(measPins);
                VI.Force(sourcePins, VI_FORCE_V, vForceValue, vfRange, iClampMax*gangMultiplier, iClampMin*gangMultiplier);
                VI.SetMeasureDelay(measPins, 1.0e-3);
                bool isIM;

                // start measure
                switch(i)
                {
                    case 0:
                        isIM = false;
                        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_V,
                            VI_MEASURE_AVERAGE,
                            vmRange,
                            1,
                            1.0e-3);
                        break;
                    case 1:
                        isIM = true;
                        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_I,
                            VI_MEASURE_AVERAGE,
                            imRange,
                            1,
                            1.0e-3);
                        break;
                    case 2:
                        isIM = false;
                        VI.SetMeasureSamples(measPins, 1);
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_V,
                            VI_MEASURE_AVERAGE);
                        break;
                    case 3:
                        isIM = true;
                        VI.SetMeasureSamples(measPins, 1);
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_I,
                            VI_MEASURE_AVERAGE);
                        break;
                    case 4:
                        isIM = false;
                        VI.SetAccuracy(measPins, VI_ACCURACY_HIGH);
                        VI.StartMeasure(
                            measPins,
                            VI_MEASURE_V,
                            VI_MEASURE_AVERAGE,
                            vmRange,
                            1,
                            1.0e-3);
                        break;
                    default:
                        break;
                }

                //Check after connected
                if(1 == trigTypeIdx)
                {
                    CHECK_EQUAL(expEventsConfig | GATE_EVENT_CONFIG_EVNT_EN, RegRead(measPins, GATE_EVENT_CONFIG));
                }
                else
                {
                    CHECK_EQUAL(expEventsConfig,  RegRead(measPins, GATE_EVENT_CONFIG));
                }
                
                if(i < 4)
                {
                    CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                }
                else
                {
                    // replace DPS with PVM
                    CHECK_EQUAL(expRegsMeasurePVM[trigTypeIdx][Enabled].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                }
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][Enabled].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                SYS.GenerateTrigger(sysTrigOut2Pin);
                TIME.Wait(triggerDelay);
                WaitMacro();
                CHECK_EQUAL(false, VI.Wait(measPins));

                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults);
                FloatM1D resultsM1D;
                VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);

                if(isIM)
                {
                    CHECK_CLOSE(0.0, resultsM1D, toleranceAvg);
                }
                else
                {
                    CHECK_CLOSE(expectedAvg, resultsM1D, toleranceAvg);
                }

                VI.ClearMeasurements(measPins);

                CHECK_EQUAL(expEventsConfig, RegRead(measPins, GATE_EVENT_CONFIG));

                VI.DisconnectMeasureTrigger(measPins, trigType);
                SYS.DisconnectSyncRef(sysTrigOut2Pin);

                //Check after disconnected connected
                CHECK_EQUAL(expEventsConfig & 0xFF0,  RegRead(measPins, GATE_EVENT_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expMeasureEvents,  RegRead(measPins, MEASURE_EVENTS_CONFIG));
                CHECK_EQUAL(expRegsMeasure[trigTypeIdx][notConnected].expForceEvents,  RegRead(measPins, FORCE_EVENTS_CONFIG));

                CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(measPins, trigType));
                CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(measPins, trigType));

                VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

                VI.Gate(sourcePins, VI_GATE_OFF_HIZ); // include force 0V
                VI.Disconnect(sourcePins);
                VI.Disconnect(measPins);
            }
            CHECK_MASK( 0, RegRead(sourcePins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(sourcePins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(sourcePins, ADC_EVENTS_SKIPPED));
            RegWrite(sourcePins, EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(sourcePins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);

            CHECK_MASK( 0, RegRead(measPins, FPGA_STATUS), 0xFFFC);
            CHECK_EQUAL( 0, RegRead(measPins, EVENTS_SKIPPED));
            CHECK_EQUAL( 0, RegRead(measPins, ADC_EVENTS_SKIPPED));
            RegWrite(measPins, EVENTS_SKIPPED, 0);
            RegWrite(measPins, ADC_EVENTS_SKIPPED, 0);
            RegWrite(measPins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
        }
    }
}
#endif //VFVM_STATIC_SYNC

#ifdef FVMVCPUTRIGGER_FV_DURING_MV
TEST(FVMVCpuTrigger_FV_During_MV)
{
    std::cout << "Start! TEST(FVMVCpuTrigger_FV_During_MV)" << std::endl;
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
    {
        return;
    }

    const int NUMAVERAGE = 1;
    const int NUMSAMPLES = 16;

    // Pins definition from AdapterBoard
    PinML       vi_pins    = ("MeasurePins");

    const FloatM Vstart( 0 );
    const FloatM Vstop( 1 );

    VI.SetTimeout( 500e-3 );

    SYS.ConnectSyncRef( sysTrigOut2Pin, mySyncVis72M, SYNC_REF_SOURCE_CPU );
    
    VI.Gate( vi_pins, VI_GATE_OFF_LOZ );
    VI.Force( vi_pins, VI_FORCE_V, Vstart, 6, 100e-6 );
    VI.SetBandwidthV( vi_pins, VI_COMP_MIN_SETTLING_TIME, 100e-12 );
    VI.Connect( vi_pins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate( vi_pins, VI_GATE_ON );

    // VI measure setup
    VI.ConnectMeasureTrigger( vi_pins, VI_TRIGGER_STEP, mySyncVis72M );
              
    VI.SetAccuracy(vi_pins, VI_ACCURACY_LOW);
    VI.StartMeasure( vi_pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, Vstop, NUMSAMPLES, FloatS( UTL_VOID ), NUMAVERAGE );
    for( int i = 0; i < NUMSAMPLES; ++i ) 
    {
        TIME.StartTimer();
        VI.ForceV( vi_pins, Vstart + i * 100e-3 ); // ramp
        CHECK_RANGE(0.0, 0.001, TIME.StopTimer());
        TIME.Wait( 50e-6 );  // Settling time
        SYS.GenerateTrigger( sysTrigOut2Pin );
        TIME.Wait( 74e-6 + 14e-6 * NUMSAMPLES );   // retrigger time for 1 sample
    }
    
    UnsignedM1D sample_count;
    VI.ReadMeasureCount(vi_pins, sample_count, NUMSAMPLES);
    CHECK_EQUAL(NUMSAMPLES, sample_count);

    VI.Wait( vi_pins );
    
    VI.ForceV( vi_pins, 0.0 );
    
    // Disconnect analog triggers before reading back capture status
    VI.DisconnectSourceTrigger( vi_pins, VI_TRIGGER_STEP );
    VI.DisconnectMeasureTrigger( vi_pins, VI_TRIGGER_STEP );
    // Disconnect digital triggers
    SYS.DisconnectSyncRef( sysTrigOut2Pin );
    
    // Clear and disconnect VI
    VI.ClearMeasurements( vi_pins );
    VI.DeleteAllWaveforms();
    VI.Gate( vi_pins, VI_GATE_OFF_LOZ );
    VI.Disconnect( vi_pins );

    CHECK_MASK( 0, RegRead(vi_pins, FPGA_STATUS), 0xFFFC);
    CHECK_EQUAL( 0, RegRead(vi_pins, EVENTS_SKIPPED));
    CHECK_EQUAL( 0, RegRead(vi_pins, ADC_EVENTS_SKIPPED));
    RegWrite(vi_pins, EVENTS_SKIPPED, 0);
    RegWrite(vi_pins, ADC_EVENTS_SKIPPED, 0);
    RegWrite(vi_pins, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
}
#endif //FVMVCPUTRIGGER_FV_DURING_MV


#ifdef MEASURE_TRIGGER_TEST
void VITriggeredTest ( UnitTest::TestResults& testResults_, UnitTest::TestDetails const& m_details, const PinM TestPin, const BoolS UseTrigger, const VITriggerTypeS TriggerType, const VIMeasureModeS MeasureMode, const UnsignedS Samples, const UnsignedS Averages )
{
    // Variables declaration
    FloatM1D Idd( Samples, 0 );
    FloatM RangeI( 0.025 );
    
    // VI setup
    VI.SetTimeout( 0.500 ); // 500ms
    VI.InitializeMeasure( TestPin );
    VI.SetInvalidMeasureValue( TestPin, 0.999 ); //999mA

    // Connect intruments
    if( UseTrigger ) 
    {
        SYS.ConnectSyncRef( sysTrigOut2Pin, mySyncVis72M, SYNC_REF_SOURCE_CPU );
        VI.ConnectMeasureTrigger( TestPin, TriggerType, mySyncVis72M );  
    }    
    VI.SetAccuracy( TestPin, VI_ACCURACY_LOW );

    // Run measurements
    VI.StartMeasure( TestPin, VI_MEASURE_I, MeasureMode, RangeI, Samples, FloatS( 200e-6 ), Averages );
    if( UseTrigger )
    {
        if (VI_TRIGGER_START== TriggerType)
        {
            SYS.GenerateTrigger( sysTrigOut2Pin );
        }
        else
        {
            // generate a trigger for each step
            for (int i=0; i<Samples; ++i)
            {
                SYS.GenerateTrigger( sysTrigOut2Pin );
                TIME.Wait(1e-3); // wait 1ms
            }
        }
    }

    // Wait for capture
    CHECK_EQUAL(false, VI.Wait(TestPin));
 
    // Disconnect intruments before reading back data (make sure that triggers are disconnected before returning)
    if( UseTrigger ) { 
        VI.DisconnectMeasureTrigger( TestPin, TriggerType );
        SYS.DisconnectSyncRef( sysTrigOut2Pin );
    }
    UnsignedM UnsignedResult;
    VI.ReadMeasureCount(TestPin, UnsignedResult, UTL_VOID);
    if ((VI_MEASURE_AVERAGE == MeasureMode) && !UseTrigger && (1 == Averages))
    {
        //exception for average done by firmware average
        CHECK_EQUAL(1, UnsignedResult);
    }
    else
    {
        CHECK_EQUAL(Samples, UnsignedResult);
    }
    if( MeasureMode == VI_MEASURE_SAMPLES )
    {
        VI.ReadMeasureSamples( TestPin, Idd, 0 ); // 0A
    }
    else if( MeasureMode == VI_MEASURE_AVERAGE )
    {
        VI.ReadMeasureAverage( TestPin, Idd, 0 ); // 0A
    }
    CHECK_CLOSE(0, Idd, 50e-6);
    CHECK_EQUAL(Samples, Idd.GetSize(0));
    CHECK_EQUAL(Samples, Idd.GetSize(1));
}

TEST(MeasureTriggerTest)
{
    std::cout << "Start! TEST(MeasureTriggerTest)" << std::endl;
    
    const char* measPinGroups[] = {"PwrPinM1", "PwrPinM3", "PwrPinM5", "PwrPinM7"};
    VI_TRIGGER_TYPE trigTypes[] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    VI_MEASURE_MODE measureModes[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    unsigned int SampleAverageCounts[] = {1, 2};

    for (int gangIdx = 0; gangIdx < (sizeof(measPinGroups)/sizeof(measPinGroups[0])); ++gangIdx) 
    {
        PinM const measPin(measPinGroups[gangIdx]);
        CHECK(measPin.Valid());
        VI.Wait(measPin);
        VI.SetAccuracy(measPin, VI_ACCURACY_LOW);
        
        for (int sampleAvgCountIdx = 0; sampleAvgCountIdx < sizeof(SampleAverageCounts)/sizeof(SampleAverageCounts[0]); ++sampleAvgCountIdx)
        {
            unsigned int SampleAverageCount = SampleAverageCounts[sampleAvgCountIdx];
            VI.SetSamplesAverageCount(measPin, SampleAverageCount);

            for (int measModeIdx = 0; measModeIdx < sizeof(measureModes)/sizeof(measureModes[0]); ++measModeIdx)
            {
                VI_MEASURE_MODE measureMode(measureModes[measModeIdx]);
                for (int trigTypeIdx = 0; trigTypeIdx < sizeof(trigTypes)/sizeof(trigTypes[0]); ++trigTypeIdx) 
                {
                    VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
                    for (int trigIdx = 0; trigIdx < 2; ++trigIdx) 
                    {
                        bool trigger(0==trigIdx ? true : false);
                        VITriggeredTest(testResults_, m_details, measPin, trigger, trigType, measureMode, 10, SampleAverageCount);
                        CHECK_MASK( 0, RegRead(measPin, FPGA_STATUS), 0xFFFC);
                        CHECK_EQUAL( 0, RegRead(measPin, EVENTS_SKIPPED));
                        CHECK_EQUAL( 0, RegRead(measPin, ADC_EVENTS_SKIPPED));
                        RegWrite(measPin, EVENTS_SKIPPED, 0);
                        RegWrite(measPin, ADC_EVENTS_SKIPPED, 0);
                        RegWrite(measPin, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
                    }
                }
            }
        }

        //Test if measure counter does not restart if START_TRIGGER is given
        //While measurement is already started. START_TRIGGER should be single shot.
        //related to ERT157154
        int Samples(10);
        FloatM RangeI( 0.025 );
        int Averages(2);
        
        // Connect intruments
        SYS.ConnectSyncRef( sysTrigOut2Pin, mySyncVis72M, SYNC_REF_SOURCE_CPU );
        VI.ConnectMeasureTrigger( measPin, VI_TRIGGER_START, mySyncVis72M );  
        VI.SetAccuracy( measPin, VI_ACCURACY_LOW );
        VI.ClearMeasurements(measPin);

        // Run measurements
        VI.StartMeasure( measPin, VI_MEASURE_I, VI_MEASURE_SAMPLES, RangeI, Samples, FloatS( 200e-6 ), Averages );
        
        // generate multiple start triggers within 10 x 200e-6
        // only the first trigger will cause a start measure.
        for (int i=0; i<10; ++i)
        {
            SYS.GenerateTrigger( sysTrigOut2Pin );
            TIME.Wait(1e-4); // wait 0.1ms
        }

        // Wait for capture
        CHECK_EQUAL(false, VI.Wait(measPin));

        // Disconnect intruments before reading back data (make sure that triggers are disconnected before returning)
        VI.DisconnectMeasureTrigger( measPin, VI_TRIGGER_START );
        SYS.DisconnectSyncRef( sysTrigOut2Pin );

        UnsignedM UnsignedResult;
        VI.ReadMeasureCount(measPin, UnsignedResult, UTL_VOID);
        
        //Only 10 samples should me made.
        CHECK_EQUAL(Samples, UnsignedResult);

        VI.SetAccuracy(measPin, VI_ACCURACY_HIGH);
    }
}
#endif //MEASURE_TRIGGER_TEST


#ifdef MEASURE_TRIGGERSTEP_TEST
void VITriggeredStepTest ( UnitTest::TestResults& testResults_, UnitTest::TestDetails const& m_details, const PinM TestPin, /*const BoolS UseTrigger, const VITriggerTypeS TriggerType,*/ const VIMeasureModeS MeasureMode, const UnsignedS Samples, const UnsignedS Averages )
{
    // Variables declaration
    FloatM RangeI( 0.025 );
    
    // VI setup
    VI.SetTimeout( 0.0100 ); // 10ms
    VI.InitializeMeasure( TestPin );

    // Connect instruments
    SYS.ConnectSyncRef( sysTrigOut2Pin, mySyncVis72M, SYNC_REF_SOURCE_CPU );
    VI.ConnectMeasureTrigger( TestPin, VI_TRIGGER_STEP, mySyncVis72M );  
    VI.SetAccuracy( TestPin, VI_ACCURACY_LOW );

    // Run measurements
    VI.StartMeasure( TestPin, VI_MEASURE_I, MeasureMode, RangeI, Samples, FloatS( 200e-6 ), Averages );

    SYS.GenerateTrigger( sysTrigOut2Pin );
    TIME.Wait(1e-3); // wait 1ms

    // Wait for capture -> this will result in a timeout.
    CHECK_EQUAL(true, VI.Wait(TestPin));

    UnsignedM UnsignedResult;
    VI.ReadMeasureCount(TestPin, UnsignedResult, UTL_VOID);
    CHECK_EQUAL(1, UnsignedResult);

    FloatM1D IddM1D;
    FloatM IddM;
    FloatM FirstSample(0.0);
    VI.ReadMeasureSamples( TestPin, IddM1D, 0 ); // 0A

    CHECK_EQUAL(Samples, IddM1D.GetSize(0));
    CHECK_EQUAL(Samples, IddM1D.GetSize(1));
    for (int i=0; i<IddM1D.GetSize(0); ++i)
    {
//        std::cout << "i:" << i << " Result:" << IddM1D[i] << std::endl;
        if (0 == i)
        {
            CHECK_CLOSE(0, IddM1D[i], 50e-6);
            FirstSample = IddM1D[i];
        }
        else
        {
            CHECK_CLOSE(VI.GetInvalidMeasureValue(TestPin), IddM1D[i], 50e-6);
        }
    }

    //Check read measure Average -> should be the same as the first sample.
    VI.ReadMeasureAverage(TestPin, IddM, 0);
    CHECK_CLOSE(FirstSample, IddM, 1e-9);
//    std::cout << "IddM:" << IddM << std::endl;

    // Disconnect intruments before reading back data (make sure that triggers are disconnected before returning)
    VI.DisconnectMeasureTrigger( TestPin, VI_TRIGGER_STEP );
    SYS.DisconnectSyncRef( sysTrigOut2Pin );
}

TEST(MeasureTriggerStepTest)
{
    std::cout << "Start! TEST(MeasureTriggerStepTest)" << std::endl;
    
    const char* measPinGroups[] = {"PwrPinM1", "PwrPinM3", "PwrPinM5", "PwrPinM7"};
    VI_MEASURE_MODE measureModes[] = {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    unsigned int SampleAverageCounts[] = {1, 10};

    for (int gangIdx = 0; gangIdx < (sizeof(measPinGroups)/sizeof(measPinGroups[0])); ++gangIdx) 
    {
        PinM const measPin(measPinGroups[gangIdx]);
        CHECK(measPin.Valid());
        CHECK_EQUAL(false, VI.Wait(measPin));
        VI.SetAccuracy(measPin, VI_ACCURACY_LOW);
        
        for (int sampleAvgCountIdx = 0; sampleAvgCountIdx < sizeof(SampleAverageCounts)/sizeof(SampleAverageCounts[0]); ++sampleAvgCountIdx)
        {
            unsigned int SampleAverageCount = SampleAverageCounts[sampleAvgCountIdx];
            VI.SetSamplesAverageCount(measPin, SampleAverageCount);

            for (int measModeIdx = 0; measModeIdx < sizeof(measureModes)/sizeof(measureModes[0]); ++measModeIdx)
            {
                VI_MEASURE_MODE measureMode(measureModes[measModeIdx]);
                VITriggeredStepTest(testResults_, m_details, measPin, measureMode, 10, SampleAverageCount);
                CHECK_MASK( 0, RegRead(measPin, FPGA_STATUS), 0xFFFC);
                CHECK_EQUAL( 0, RegRead(measPin, EVENTS_SKIPPED));
                CHECK_EQUAL( 0, RegRead(measPin, ADC_EVENTS_SKIPPED));
                RegWrite(measPin, EVENTS_SKIPPED, 0);
                RegWrite(measPin, ADC_EVENTS_SKIPPED, 0);
                RegWrite(measPin, FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
            }
        }
    }
    VI.SetTimeout(defaultTimeout); // 2 sec timeout
}
#endif //MEASURE_TRIGGERSTEP_TEST

TEST(ForceVAfterWaveformStopped)
{
    std::cout << "Start! TEST(ForceVAfterWaveformStopped)" << std::endl;

    // run on tester only
    if (isSim())
        return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
    CHECK(setupObjects.Valid());

    PinML sourcePins("SourcePins");
    PinML measPins("MeasurePins");
    PinML pins("SourcePins+MeasurePins");
    int const numPins(measPins.GetNumPins());

    enum { waveformTypeSize = 4 };
    VI_WAVEFORM_TYPE waveformTypes[waveformTypeSize] = { VI_WAVEFORM_ARBITRARY, VI_WAVEFORM_SINE, VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE };
    StringS const waveformNames[waveformTypeSize]    = { "ArbitraryWaveform",   "SineWaveform",   "RameWaveform",   "TriangleWaveform"   };
    double const vForce(0.5); // this value is used to confirm ForceV before and after StopWaveform
    double const vfRange(1.8);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClampMax(MAX_CURRENT);
    double const iClampMin(MIN_CURRENT);
    double const waveformRange(1.8);
    VI_TRIGGER_TYPE const trigType(VI_TRIGGER_START);
    VI_MEASURE_MODE const measureMode(VI_MEASURE_AVERAGE);
    unsigned int const sampleAverageCount(1);
    unsigned int const gangMultiplier(1);

    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 

    VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClampMax, iClampMin);

    // Test for each waveform type
    for (int waveformTypeIdx = 0; waveformTypeIdx < waveformTypeSize; ++waveformTypeIdx) {
        VI_WAVEFORM_TYPE const waveformType(waveformTypes[waveformTypeIdx]);
        StringS const waveformName(waveformNames[waveformTypeIdx]);
        // keep for debug
        //std::cout << "waveformName=" << waveformName << std::endl;
        // expected average results
        FloatS1D expectedAvgS1D(numPins);
        double const waveformSampleRate(10000.0);   // 10000.0  max 100000.0
        unsigned int const waveformSamples(trigSamples);

        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetTimeout(defaultTimeout); // 2 sec timeout
        VI.SetAccuracy(measPins, VI_ACCURACY_LOW);
        VI.SetSamplesAverageCount(measPins, sampleAverageCount);
        VI.Gate(pins, VI_GATE_OFF_HIZ);

        VI.SetInvalidMeasureValue(measPins, 2e32);
        VI.InitializeMeasure(measPins);
        VI.ClearMeasurements(measPins);

        // To verify this fix, we need to force 0.5A before generate waveform and re-force 0.5A after stop waveform
        VI.ForceV(sourcePins, vForce, vfRange);

        VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ConnectDZ(sourcePins, VI_MODE_REMOTE);
        VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
        VI.ConnectDZ(measPins, VI_MODE_REMOTE);
        VI.Gate(sourcePins, VI_GATE_ON);
        TIME.Wait(0.002); // wait 2 msec

        switch (waveformType) {
        case VI_WAVEFORM_ARBITRARY: {
            double const waveformStartLevel(1.5); // 1.5V
            expectedAvgS1D[0] = waveformStartLevel;
            FloatS1D dataS1D(waveformSamples, waveformStartLevel);
            VI.DefineWaveform(waveformName, sourcePins, VI_FORCE_V);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName, dataS1D);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
            break;
        }
        case VI_WAVEFORM_SINE: {
            expectedAvgS1D[0] = 0.85;
            double amplitude(0.8);
            double offset(0.9);
            double const freq(1000);
            double const phase(0.15);
            VI.DefineSineWaveform(
                waveformName,
                sourcePins,
                amplitude,
                offset,
                freq,
                phase,
                waveformSamples,
                VI_FORCE_V);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
            break;
        }
        case VI_WAVEFORM_RAMP: {
            expectedAvgS1D[0] = 0.8;
            double const startLevel(0.1);
            double const stopLevel(1.6);
            VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
            break;
        }
        case VI_WAVEFORM_TRIANGLE: {
            expectedAvgS1D[0] = 0.8;
            double const startLevel(0.1);
            double const peakLevel(1.6);
            VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, waveformSamples);
            VI.SetWaveformRange(waveformName, waveformRange);
            VI.LoadWaveform(waveformName);
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
            break;
        }
        default:
            break;
        }
        for (unsigned int j = 1; j < numPins; ++j)
            expectedAvgS1D[j] = expectedAvgS1D[0];
        double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
        FloatM1D const expectedAvgM1D(expectedAvgS1D);

        SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
        SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
        VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
        VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            measureMode,
            vmRange,
            trigSamples,
            triggerDelay);

        SYS.GenerateTrigger(sysTrigOut1Pin);
        TIME.Wait(100e-6);
        SYS.GenerateTrigger(sysTrigOut2Pin);
        TIME.Wait(triggerDelay);
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);

        FloatM1D resultsM1D;
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        // keep for debug
        //std::cout << "expectedAvgM1D=" << expectedAvgM1D << ", resultsM1D=" << resultsM1D << std::endl;
        CHECK_CLOSE(expectedAvgM1D, resultsM1D, toleranceAvg);

        // generate a trigger and wait to make sure the end of waveform is settled
        SYS.GenerateTrigger(sysTrigOut1Pin);
        TIME.Wait(100e-3);

        // read the measurement to get the expected result before re-forcing 0.5V
        FloatM1D expectResultEndWaveformM1D(numPins, 0.0);
        VI.MeasureVAverage(measPins, expectResultEndWaveformM1D, expectResultEndWaveformM1D);

        // re-force 0.5V after start the waveform. It should be no-op since
        // the force value is not changed or the cache is not dirty before StopWaveform
        VI.ForceV(sourcePins, vForce, vfRange);
        FloatM1D resultEndWaveformM1D(numPins, 0.0);
        double const measEndWaveformTol(0.40 * vfRange); // 40% of vfRange
        VI.MeasureVAverage(measPins, resultEndWaveformM1D, resultEndWaveformM1D);
        // keep for debug
        //std::cout << "Before StopWaveform: vExpect=" << expectResultEndWaveformM1D
        //    << ", vMeas=" << resultEndWaveformM1D << std::endl;
        CHECK_CLOSE(expectResultEndWaveformM1D, resultEndWaveformM1D, measEndWaveformTol);

        VI.StopWaveform(sourcePins); // dirty the vforce caches here

        // re-force 0V after stop the waveform and make sure the force value is actually set on hardware
        VI.ForceV(sourcePins, vForce, vfRange);
        FloatM1D const expectedResultM1D(numPins, vForce);
        FloatM1D afterForceResultsM1D(numPins, 0);
        double const measVTolerance(0.10 * vfRange); // that is 10% of vfRange
        VI.MeasureVAverage(measPins, afterForceResultsM1D, afterForceResultsM1D);
        // keep for debug
        //std::cout << "After StopWaveform: vExpect=" << expectedResultM1D
        //    << ", vMeas=" << afterForceResultsM1D << std::endl;
        CHECK_CLOSE(expectedResultM1D, afterForceResultsM1D, measVTolerance);

        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        SYS.DisconnectSyncRef(sysTrigOut1Pin);
        SYS.DisconnectSyncRef(sysTrigOut2Pin);

        VI.DeleteWaveform(waveformName);
        VI.ForceV(sourcePins, 0.0, vfRange);
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
    }
}


#ifdef TEST_SPR192412
TEST(SPR192412)
{
    std::cout << "Start! TEST(SPR192412)" << std::endl;
    // run on tester only
    if (isSim())
        return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
        return;

    PinML sourcePins("SourcePins");
    PinML measPins("MeasurePins");
    PinML pins("SourcePins+MeasurePins");
    int const numPins(measPins.GetNumPins());

    StringS const waveformName("RameWaveform");
    double const vForce(0.5);
    double const vfRange(1.8);
    double const vmRange(1.8);
    double const waveformRange(1.8);
    VI_TRIGGER_TYPE const trigType(VI_TRIGGER_START);
    VI_MEASURE_MODE const measureMode(VI_MEASURE_AVERAGE);
    unsigned int const sampleAverageCount(1);

    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 

    double const waveformSampleRate(10000.0);   // 10000.0  max 100000.0
    unsigned int const waveformSamples(trigSamples);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout
    VI.SetAccuracy(measPins, VI_ACCURACY_LOW);
    VI.SetSamplesAverageCount(measPins, sampleAverageCount);
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.SetInvalidMeasureValue(measPins, 2e32);

    VI.ForceV(sourcePins, vForce, vfRange);

    VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(sourcePins, VI_MODE_REMOTE);
    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
    VI.ConnectDZ(measPins, VI_MODE_REMOTE);
    VI.Gate(sourcePins, VI_GATE_ON);
    TIME.Wait(0.002); // wait 2 msec

    FloatS1D expectedAvgS1D(numPins, 0.8);
    double const startLevel(0.1);
    double const stopLevel(1.6);
    VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
    VI.SetWaveformRange(waveformName, waveformRange);
    VI.LoadWaveform(waveformName);
    VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
    VI.SetWaveformLoopCount (waveformName, 1);

    double const toleranceAvg(expectedAvgS1D[0] * tolerancePercent + toleranceOffset); // x% of expected value
    FloatM1D const expectedAvgM1D(expectedAvgS1D);

    SYS.ConnectSyncRef(sysTrigOut1Pin, mySyncVis72S);
    SYS.ConnectSyncRef(sysTrigOut2Pin, mySyncVis72M);
    VI.ConnectSourceTrigger(sourcePins, trigType, mySyncVis72S);
    VI.ConnectMeasureTrigger(measPins, trigType, mySyncVis72M);

    for (int loop = 0; loop < 3; ++loop) {
        UnsignedM1D UnsignedResults;
        FloatM1D resultsM1D;  

        ClearEvents();
        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.InitializeMeasure(measPins);
        VI.ClearMeasurements(measPins);        
        VI.StartMeasure(measPins, VI_MEASURE_V, measureMode, vmRange, trigSamples, triggerDelay);

        // Delay a long time to confirm that Waveform did not happen before triggering
        TIME.Wait(100e-3);

        Breakpoint("Before Triggering");

        // After trigger is generated
        SYS.GenerateTrigger(sysTrigOut1Pin);
        TIME.Wait(100e-6);
        SYS.GenerateTrigger(sysTrigOut2Pin);
        TIME.Wait(triggerDelay);
        // WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));

        if (LTXC::UT_DEBUG::verboseLevel() >= 5) {
            DisplayEventConfig(__LINE__);
            DisplayEvents(__LINE__);
        }

        Breakpoint("After Triggering");

        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        // Confirm the measured average value is still correct even if delaying a long period before generating triggers
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(expectedAvgM1D, resultsM1D, toleranceAvg);
    }

    VI.StopWaveform(sourcePins);

    VI.DisconnectSourceTrigger(sourcePins, trigType);
    VI.DisconnectMeasureTrigger(measPins, trigType);
    SYS.DisconnectSyncRef(sysTrigOut1Pin);
    SYS.DisconnectSyncRef(sysTrigOut2Pin);    

    VI.DeleteWaveform(waveformName);
    VI.ForceV(sourcePins, 0.0, vfRange);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
}
#endif //TEST_SPR192412