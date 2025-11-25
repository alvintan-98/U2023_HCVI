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
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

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

//----------------------------------------------------------------------------

TEST(NegTestBusSequence)
{  
    cout << "-------------------------------------------------" << endl;
    cout << " Negative test of DIGITAL APIs used in Sequences " << endl;
    cout << "-------------------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatSetup1");
    CHECK(setupObjects.Valid());
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    TMResultM tm_result = DIGITAL.TestPattern ("Pat01");

    // Test the following DIGITAL APIs to ensure they produce a run time fault as they are not supported in Sequences
    SEQ.BeginRecording ("NegTest");

    // 1. DIGITAL CONNECTION
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);                                     // Property: DCL_PATH 
    DIGITAL.Disconnect (all_pins, DIGITAL_DCL_TO_DUT);                                 // Property: DCL_PATH 
    // ConnectStateM1D connect = DIGITAL.GetConnectState (all_pins, DIGITAL_DCL_TO_DUT);  // not reporting an error while it should

    // 2. DIGITAL LEVELS
    DIGITAL.SetVih (all_pins, 2.0);                 // Property: VIH, EXEC_LEVELS
    DIGITAL.SetVil (all_pins, 1.0);                 // Property: VIL, EXEC_LEVELS
    DIGITAL.SetVihVil (all_pins, 2.0, 1.0);         // Property: VIH, VIL
    //FloatM1D vih = DIGITAL.GetVih (all_pins);    // not reporting an error while it should
    //FloatM1D vil = DIGITAL.GetVil (all_pins);    // not reporting an error while it should
    DIGITAL.SetVoh (all_pins, 1.5);                 // Property: VOH, EXEC_LEVELS
    DIGITAL.SetVol (all_pins, 1.5);                 // Property: VOL, EXEC_LEVELS
    DIGITAL.SetVohVol (all_pins, 1.5, 1.5);         // Property: VOH, VOL
    FloatM1D voh = DIGITAL.GetVoh (all_pins);    // not reporting an error while it should
    FloatM1D vol = DIGITAL.GetVol (all_pins);    // not reporting an error while it should
    DIGITAL.SetIoh (all_pins, 1.1);                 // Property: IOH, EXEC_LEVELS
    DIGITAL.SetIol (all_pins, 1.2);                 // Property: IOL, EXEC_LEVELS
    DIGITAL.SetVref (all_pins, 1.2);                // Property: VREF, EXEC_LEVELS
    DIGITAL.SetRlv (all_pins, 1.3);                 // Property: RLV, EXEC_LEVELS
    DIGITAL.SetIohIol (all_pins, 1.4, 1.5, 1.6);    // Property: IOH, IOL, VREF
    // FloatM1D ioh = DIGITAL.GetIoh (all_pins);    // not reporting an error while it should
    // FloatM1D iol = DIGITAL.GetIol (all_pins);    // not reporting an error while it should
    // FloatM1D vrf = DIGITAL.GetVref (all_pins);   // not reporting an error while it should
    // FloatM1D rlv = DIGITAL.GetRlv (all_pins);    // not reporting an error while it should
    DIGITAL.SetVch (all_pins, 0.1);                 // Property: VCH, EXEC_LEVELS
    DIGITAL.SetVcl (all_pins, 0.1);                 // Property: VCL, EXEC_LEVELS
    DIGITAL.SetVchVcl (all_pins, 0.3, 0.4)   ;      // Property: VCH, VCL
    // FloatM1D vch = DIGITAL.GetVch (all_pins);    // not reporting an error while it should
    // FloatM1D vcl = DIGITAL.GetVcl (all_pins);    // not reporting an error while it should

    // 3. DIGITAL PIN MODES
    DIGITAL.SetInstrumentMode (all_pins, "GX1:PWRMODE");                     // Property: INSTR_MODE
    StringM1D mode = DIGITAL.GetInstrumentMode (all_pins, "GX1:PWRMODE");    // Property: INSTR_MODE
    DIGITAL.SetDriveMode (all_pins, DIGITAL_DRV_MODE_LOW);                   // Should not report an error
    //DigitalDrvModeM1D drv_mode = DIGITAL.GetDriveMode (all_pins);         // not reporting an error while it should
    DIGITAL.SetCompareMode (all_pins, DIGITAL_CMP_MODE_MASK);                // Property: CMP_MODE
    DigitalCmpModeM1D cmp_mode = DIGITAL.GetCompareMode (all_pins);       // not reporting an error while it should
    DIGITAL.SetLoadMode (all_pins, DIGITAL_LD_MODE_OFF);                     // Property: LOAD_MODE
    DigitalLoadModeM1D load_mode = DIGITAL.GetLoadMode (all_pins);        // not reporting an error while it should
 
    // 4. DIGITAL PIN STATES
    DIGITAL.SetDriveState (all_pins, DIGITAL_DRV_STATE_OFF);                 // Property: DRV_STATE
    // DigitalDrvStateM1D drv_state = DIGITAL.GetDriveState (all_pins);      // not reporting an error while it should
    DigitalCmpStateM1D cmp_state (all_pins.GetNumPins());
    DigitalCmpStateM1D exp_cmp_state (all_pins.GetNumPins());
    DIGITAL.ReadCompareState (all_pins, cmp_state, exp_cmp_state);           // Property: CMP_STATE 
    // tm_result = DIGITAL.TestCompareState (all_pins, cmp_state);           // not reporting an error while it should 
    FloatM1D delay (all_pins.GetNumPins());
    // tm_result = DIGITAL.TestCompareStateSequential(all_pins, drv_state, cmp_state, delay); // not reporting an error while it should

    // DIGITAL TIMING EXCEPTIONS
    DIGITAL.AdjustPeriod ("WaveformTable1.T0", 15.0e-9);                                      // Property: POST_MCL_ExEC
    DIGITAL.AdjustFrequency ("WaveformTable1.T0", 100e6);                                     // Property: POST_MCL_ExEC
    // FloatM per = DIGITAL.GetPeriod ("WaveformTable1.T0");
    // FloatM freq = DIGITAL.GetFrequency ("WaveformTable1.T0");
    DIGITAL.AdjustTiming (all_pins, "WaveformTable1.AllPins.Drive.Data", 5.0e-9);             // Property: POST_MCL_ExEC
    // FloatM1D edge = DIGITAL.GetTiming (const PinML &pins, const StringS &markerExprName);

    // 7. DIGITAL BURST CONTROL
    // DIGITAL.StartPattern ("Pat01");
    // DIGITAL.ExecutePattern ("Pat01");
    // tm_result = DIGITAL.TestPattern ("Pat01");
    DIGITAL.WaitForPattern ();                                                   // Property: DT_PB_WAIT_DONE
    tm_result = DIGITAL.WaitForPatternResult (TM_PASS);                          // Property: DT_PB_WAIT_DONE, DT_PB_CACHE_FC
    DIGITAL.AbortPattern ();                                                     // Property: DT_PB_ABORT, DT_PB_WAIT_DONE
    DigitalPatternStatusM pat_status;
    DIGITAL.ReadPatternStatus (pat_status);                                      // Property: DT_PAT_STAT
    //  IntM num_recs = DIGITAL.GetNumPatternInfoRecs ();                        // not reporting an error while it should 
    //  DigitalPatternInfoStruct pat_info_struct = DIGITAL.GetPatternInfo ();    // not reporting an error while it should 
    //  DigitalPatternPinStruct pin_info_struct = DIGITAL.GetPatternPinInfo ();  // not reporting an error while it should 
    DIGITAL.SetJSRIAddress ("Pat01.sub1");                                       // Property: JSRI, JSRI_LABEL_ID
    // StringM jsri = DIGITAL.GetJSRIAddress ();                                 // not reporting an error while it should 
    // DIGITAL.SetActiveKeepAlivePattern (const Pattern& Pattrn );               // not supported by Sequences, but not tested either
    // DIGITAL.ClearActiveKeepAlivePattern ();
    // Pattern pat DIGITAL.GetActiveKeepAlivePattern ();

    // 8. DIGITAL FLAGS AND COUNTERS
    // DIGITAL.SetFlag (DIGITAL_FLAG_F1, true);                                  // Should not report an error. It generate error and crash in simulation
    //BoolM flag;
    //DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag, true);                           // not reporting an error while it should 
    // BoolM1D flags;
    // DIGITAL.ReadFlag (all_pins, DIGITAL_FLAG_FAIL, flags, true);              // not reporting an error while it should 
    BoolM status = DIGITAL.WaitForFlag (DIGITAL_FLAG_F1, true);                  // Property: FL_WVAL
    // UnsignedM pat_cntr_val;
    // DIGITAL.ReadCounter (DIGITAL_CYCLE_COUNTER, pat_cntr_val, 10);            // not reporting an error while it should 
    // UnsignedM1D pin_cntr_val;
    // DIGITAL.ReadCounter (all_pins, DIGITAL_FAIL_COUNTER, pin_cntr_val, 10);   // not reporting an error while it should 

    // 9. DIGITAL FAIL LOG
    // DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100); // Property: BURST_EXEC, CF_EXEC
    // DigitalPackedFailsStructArray fails_array = DIGITAL.CaptureDomainFailCycles (...)
    // fails = DIGITAL.CaptureAllCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100);                           // Property: BURST_EXEC, CF_EXEC
    // DigitalPackedFailsStructArray fails_array = CaptureAllDomainCycles (...)

    // 10. DIGITAL PARAMETER SEARCH 
    // void SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& Name);
    // UnsignedM1D ExecuteSearchStep (const StringS& Name, const FloatM1D& Value);
    // void RestoreSearchParam ();
    // DigitalSearchStatusM ExecuteSearch (const PinML& Pins, const Axis& AxisObject, const StringS& Name, const DigitalSearchAlgorithmS& Algorithm);
    // void ReadSearchResult (FloatM1D &Result, const FloatM1D& SimulatedValue);
    // void ReadSearchAllPass (FloatM &Result, const FloatM& SimulatedValue);
    // void ReadSearchLastPass (FloatM &Result, const FloatM& SimulatedValue);

    // 11. DIGITAL MEMORY TEST
    // void ProcessMemoryBISTData (const DigitalBISTDataStruct& Data, BitMap& Map, const CollectModeS& CollectMode, const StringS& FrameDescriptor, const UnsignedS& MemoryNumber, DigitalMemoryResultM& Result);

    // 12. DIGITAL DSP SEND
    // DIGITAL.DefineParallelSend (...)
    // DIGITAL.DefineSerialSend (...)
    // DIGITAL.GetSendNames ();
    // DIGITAL.GetSendInfo (...)
    // DIGITAL.ClearSend (...)
    // DIGITAL.ClearAllSends ();
    // DIGITAL.LoadSend (...)
    // DIGITAL.StartSend (...)

    // 13. DIGITAL DSP CAPTURED
    // DIGITAL.DefineParallelCapture (...);
    // DIGITAL.DefineSerialCapture (...);
    // DIGITAl.GetCaptureNames ();
    // DIGITAL.GetCaptureInfo (const StringS& Name);
    // DIGITAL.ClearCapture (const StringS& Name);
    // DIGITAL.ClearAllCaptures ();
    // DIGITAL.StartCapture (...);
    // DIGITAl.WaitForCapture (...);
    // DIGITAL.ReadCapture (...);
    // DIGITAL.ReadCaptureWordCount (...);

    // 14. DIGITAL SYNCHRONIZATION OF INSTRUMENTS
    // DIGITAL.ConnectSyncRefs ("NoMicroInstrPat");
    // StringS1D sync_refs = DIGITAL.GetSyncRefs ("NoMicroInstrPat");
    // DIGITAL.ConnectSyncRefTrigger (...);
    // DIGITAL.ConnectSyncRefClock (...);
    // DIGITAL.DisconnectSyncRefs ();
    // DIGITAL.DisconnectSyncRef (const StringS& SyncRef);
    // DIGITAL.GetSyncRefPinInfo (const StringS& SyncRef);
    // DIGITAL.ClearSyncRefTriggerLatch (const StringS& SyncRef);
    // DIGITAL.ConnectFlag (const DigitalFlagS& Flag, const StringS& SyncRef);
    // DIGITAL.DisconnectFlag (const DigitalFlagS& Flag);
    // DIGITAL.GetFlagSyncRef (const DigitalFlagS& Flag);

    // 15. DIGITAL MISCELLANEOUS
    // DIGITAL.SetTimeout (const FloatS& Timeout);
    // DIGITAL.GetTimeout ();
    // DIGITAL.SetInvalidFloatValue (...);
    // DIGITAL.SetInvalidIntegerValue (...);
    DIGITAL.ModifyLoopCounter ("Pat01.loop", 10);                        // Property: DT_MC_DATA
    DIGITAL.ModifyRepeatCounter ("Pat01.rpt", 10);                       // Property: DT_MC_DATA
    DIGITAL.Initialize (all_pins);                                       // Property: INVALID_FLOAT, INVALID_INT, DIGIAL_INITIALIZE
    // DIGITAL.GetConstraints (...);
    // DIGITAL.CalibrateFixture (...);
    // DIGITAL.CalibrateTiming (...);

    SEQ.EndRecording();
}

//----------------------------------------------------------------------------
