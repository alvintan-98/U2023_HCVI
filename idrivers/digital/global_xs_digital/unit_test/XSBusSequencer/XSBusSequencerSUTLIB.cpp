#include <unit_test/LtxUtso.h>
#include <Unison.h> 
#include <iostream>

using namespace std;

//----------------------------------------------------------------------------

TEST(DigitalApiBusSequence)
{
    cout << "-------------------------------------------------" << endl;
    cout << " Test of DIGITAL APIs with Bus Sequence " << endl;
    cout << "-------------------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatSetup1", "SyncTable1", "DCMask", "ACMask", "Levels1");
    CHECK(setupObjects.Valid());
    DIGITAL.SetTimeout (1e-3);

    // variables and constants
    PinML all_pins(RunTime.GetActivePatternSetup().GetPatternPins());
    BitMap bit_map("BM1");
    BoolM flag;
    BoolM1D flags;
    DigitalCmpStateM1D cmp_state (all_pins.GetNumPins());
    DigitalCmpStateM1D exp_cmp_state (all_pins.GetNumPins());
    DigitalDrvStateM1D drv_state (all_pins.GetNumPins());
    DigitalMemoryResultM memory_result;
    DigitalPatternStatusM pat_status;
    FloatM resultM;
    FloatM1D resultM1D;
    UnsignedM pat_cntr_val;
    UnsignedM word_count;
    UnsignedM1D capture_read;
    UnsignedM1D pin_cntr_val;
    FloatS1D voh_max, voh_min;

    const DigitalBISTDataStruct mem_bist_data;
    const FloatM simulated_valueM(29);
    const FloatM timingValueM(5.0e-9);
    const FloatM1D delayM1D (all_pins.GetNumPins(), 0);
    const FloatM1D simulated_valueM1D(29);
    const FloatM1D search_valuesM1D (all_pins.GetNumPins(), 0);
    const FloatM1D timingValueM1D(all_pins.GetNumPins(), 5.0e-9);
    const FloatS search_min(0), search_max(1e-8);
    const FloatS timeout(1e-3);
    const StringS frame_desc("Q2, X1, X0");
    const StringS seq_name("NegTest");	
    const UnsignedM1D send_data(1024);
    const double set_ioh(-0.010);
    const double set_iol(0.010);
    const double set_rlv(1.0);
    const double set_vch(2.0);
    const double set_vcl(0.0);
    const double set_vih(2.0);
    const double set_vil(0.1);
    const double set_voh(1.5);
    const double set_vol(1.5);
    const double set_vrf(1.2);

    // trial == 0 Using SEQ = false. Verify the DIGITAL APIs do NOT produce an error message
    // trial == 1 Using SEQ = true.  Verify the DIGITAL APIs DO produce an error message
    for(int trial(0); trial <= 1; ++trial) {

        if(trial == 0) {
            cout << "-------------------------------------------------" << endl;
            cout << "   Bus Sequence is not used" << endl;
            cout << "-------------------------------------------------" << endl;
        }
        else {
            cout << "-------------------------------------------------" << endl;
            cout << "   Bus Sequence is used" << endl;
            cout << "-------------------------------------------------" << endl;
            SEQ.BeginRecording (seq_name);
        }

        // 1. DIGITAL CONNECTION
        DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);          // Property: DCL_PATH 
        DIGITAL.Disconnect (all_pins, DIGITAL_DCL_TO_DUT);      // Property: DCL_PATH 
        DIGITAL.GetConnectState (all_pins, DIGITAL_DCL_TO_DUT); // Property: DCL_PATH

        // 2. DIGITAL LEVELS
        DIGITAL.SetIoh (all_pins, set_ioh);                       // Property: IOH, EXEC_LEVELS
        DIGITAL.SetIohIol (all_pins, set_ioh, set_iol, set_vrf);  // Property: IOH, IOL, VREF, EXEC_LEVELS
        DIGITAL.SetIol (all_pins, set_iol);                       // Property: IOL, EXEC_LEVELS
        DIGITAL.SetRlv (all_pins, set_rlv);                       // Property: RLV, EXEC_LEVELS
        DIGITAL.SetVch (all_pins, set_vcl);                       // Property: VCH, EXEC_LEVELS
        DIGITAL.SetVchVcl (all_pins, set_vch, set_vcl);           // Property: VCH, VCL, EXEC_LEVELS
        DIGITAL.SetVcl (all_pins, set_vcl);                       // Property: VCL, EXEC_LEVELS
        DIGITAL.SetVih (all_pins, set_vih);                       // Property: VIH, EXEC_LEVELS
        DIGITAL.SetVihVil (all_pins, set_vih, set_vil);           // Property: VIH, VIL, EXEC_LEVELS
        DIGITAL.SetVil (all_pins, set_vil);                       // Property: VIL, EXEC_LEVELS
        DIGITAL.SetVoh (all_pins, set_voh);                       // Property: VOH, EXEC_LEVELS
        DIGITAL.SetVohVol (all_pins, set_voh, set_vol);           // Property: VOH, VOL, EXEC_LEVELS
        DIGITAL.SetVol (all_pins, set_vol);                       // Property: VOL, EXEC_LEVELS
        DIGITAL.SetVref (all_pins, set_vrf);                      // Property: VREF, EXEC_LEVELS
        DIGITAL.GetIoh (all_pins);                                // no error
        DIGITAL.GetIol (all_pins);                                // no error
        DIGITAL.GetRlv (all_pins);                                // Property: RLV
        DIGITAL.GetVch (all_pins);                                // Property: VCH
        DIGITAL.GetVcl (all_pins);                                // Property: VCL
        DIGITAL.GetVih (all_pins);                                // no error
        DIGITAL.GetVil (all_pins);                                // no error
        DIGITAL.GetVoh (all_pins);                                // no error
        DIGITAL.GetVol (all_pins);                                // no error
        DIGITAL.GetVref (all_pins);                               // Property: LOAD_MODE
        DIGITAL.GetIohRange (all_pins);                           // Property: IOHR
        DIGITAL.GetIolRange (all_pins);                           // Property: IOLR

        // 3. DIGITAL PIN MODES
        DIGITAL.SetInstrumentMode (all_pins, "GX1:PWRMODE");      // no error. "Not supported, but no fault will be set"
        DIGITAL.SetDriveMode (all_pins, DIGITAL_DRV_MODE_LOW);    // Property: DRV_MODE
        DIGITAL.SetCompareMode (all_pins, DIGITAL_CMP_MODE_MASK); // Property: CMP_MODE
        DIGITAL.SetLoadMode (all_pins, DIGITAL_LD_MODE_OFF);      // Property: LOAD_MODE
        DIGITAL.GetInstrumentMode (all_pins, "GX1:PWRMODE");      // no error. "Not supported, but no fault will be set"
        DIGITAL.GetDriveMode (all_pins);                          // Property: DRV_MODE
        DIGITAL.GetCompareMode (all_pins);                        // Property: CMP_MODE
        DIGITAL.GetLoadMode (all_pins);                           // Property: LOAD_MODE
 
        // 4. DIGITAL PIN STATES
        DIGITAL.SetDriveState (all_pins, DIGITAL_DRV_STATE_OFF);                      // Property: DRV_STATE
        DIGITAL.ReadCompareState (all_pins, cmp_state, exp_cmp_state);                // Property: CMP_STATE 
        DIGITAL.GetDriveState (all_pins);                                             // Property: DRV_MODE (internally gets cache for DRV_STATE)
        DIGITAL.TestCompareState (all_pins, cmp_state);                               // Property: TEST_STATE, TEST_PIN
        DIGITAL.TestCompareStateSequential(all_pins, drv_state, cmp_state, delayM1D); // Property: DRV_MODE, DRV_STATE, TEST_STATE, TEST_PIN

        // 5. DIGITAL TIMING EXCEPTIONS
        DIGITAL.AdjustPeriod ("WaveformTable1.T0", 15.0e-9);                                  // Warning: Execution of Levels object, Search object, DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or DIGITAL.AdjustFrequency is not supported when a sequence is recording
        DIGITAL.AdjustFrequency ("WaveformTable1.T0", 100e6);                                 // Warning: Execution of Levels object, Search object, DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or DIGITAL.AdjustFrequency is not supported when a sequence is recording
        DIGITAL.AdjustTiming (all_pins, "WaveformTable1.AllPins.Drive.Data", timingValueM);   // Warning: Execution of Levels object, Search object, DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or DIGITAL.AdjustFrequency is not supported when a sequence is recording
        DIGITAL.AdjustTiming (all_pins, "WaveformTable1.AllPins.Drive.Data", timingValueM1D); // Warning: Execution of Levels object, Search object, DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or DIGITAL.AdjustFrequency is not supported when a sequence is recording
        DIGITAL.GetPeriod ("WaveformTable1.T0");                                              // no error.
        DIGITAL.GetFrequency ("WaveformTable1.T0");                                           // no error.
        DIGITAL.GetTiming (all_pins, "WaveformTable1.AllPins.Drive.Data");                    // no error.

        // 6. DIGITAL BURST CONTROL
        DIGITAL.StartPattern ("Pat01");              // Property: BURST_EXEC
        DIGITAL.ExecutePattern ("Pat01");            // Property: BURST_EXEC
        DIGITAL.TestPattern ("Pat01");               // Property: BURST_EXEC, PAT_RES
        DIGITAL.WaitForPattern ();                   // Property: PAT_TASK
        DIGITAL.AbortPattern ();                     // Property: PAT_TASK
        DIGITAL.ReadPatternStatus (pat_status);      // Property: PAT_STAT
        DIGITAL.WaitForPatternResult (TM_PASS);      // Property: PAT_TASK, PAT_RES
        DIGITAL.GetNumPatternInfoRecs ();            // no error 
        DIGITAL.GetPatternInfo ();                   // no error 
        DIGITAL.GetPatternPinInfo ();                // no error 
        DIGITAL.SetJSRIAddress ("Pat01.sub1");       // Property: PAT_TASK
        DIGITAL.GetJSRIAddress ();                   // no error
        DIGITAL.SetActiveKeepAlivePattern ("PatKA"); // no error 
        DIGITAL.ClearActiveKeepAlivePattern ();      // no error 
        DIGITAL.GetActiveKeepAlivePattern ();        // no error 

        // 7. DIGITAL FLAGS AND COUNTERS
        DIGITAL.SetFlag (DIGITAL_FLAG_F1, true);                                      // Property: FL_FVAL
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag, UTL_VOID);                           // Property: FL_FVAL
        DIGITAL.ReadFlag (all_pins, DIGITAL_FLAG_FAIL, flags, UTL_VOID);              // Property: FL_EXEC
        DIGITAL.WaitForFlag (DIGITAL_FLAG_F1, true);                                  // Property: FL_WVAL
        DIGITAL.ReadCounter (DIGITAL_CYCLE_COUNTER, pat_cntr_val, UTL_VOID);          // Property: FL_GEXEC
        DIGITAL.ReadCounter (all_pins, DIGITAL_FAIL_COUNTER, pin_cntr_val, UTL_VOID); // Property: FL_PCNTR

        // 8. DIGITAL FAIL LOG
        DIGITAL.CaptureFailCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100);       // Property: BURST_EXEC, CF_EXEC
        DIGITAL.CaptureDomainFailCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100); // Property: BURST_EXEC, CF_EXEC
        DIGITAL.CaptureAllCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100);        // Property: BURST_EXEC, CF_EXEC
        DIGITAL.CaptureAllDomainCycles (all_pins, "Pat01", 10, DIGITAL_PACK_BY_PINS, 10, 100);  // Property: BURST_EXEC, CF_EXEC

        // 9. DIGITAL PARAMETER SEARCH 
        DIGITAL.SetupSearch (all_pins, "Dt2", search_min, search_max, "Pat01");    // Property: BURST_EXEC
        DIGITAL.ExecuteSearchStep ("Pat01", search_valuesM1D);                     // Property: PAT_TASK, PAT_PIN_FAILS
        DIGITAL.RestoreSearchParam ();                                             // no error
        DIGITAL.ExecuteSearch (all_pins, "Axis1", "Pat01", DIGITAL_SEARCH_BINARY); // Property: BURST_EXEC, PAT_TASK, PAT_PIN_FAILS
        DIGITAL.ReadSearchResult (resultM1D, simulated_valueM1D);                  // no error
        DIGITAL.ReadSearchAllPass (resultM, simulated_valueM);                     // no error
        DIGITAL.ReadSearchLastPass (resultM, simulated_valueM);                    // no error

        // 10. DIGITAL MEMORY TEST
        bit_map.SetMemoryDescriptor("MD1");
        DIGITAL.ProcessMemoryBISTData (mem_bist_data, bit_map, COLLECT_RESET, frame_desc, 2, memory_result); // no error

        // 11. DIGITAL DSP SEND
        DIGITAL.DefineParallelSend ("P000", "SendRef1", 1024);                  // Property: DS_PSEND
        DIGITAL.DefineSerialSend ("P000", "SendRef1", 1024, 8, WORD_MSB_FIRST); // Property: DS_PSEND, DS_SSEND  
        DIGITAL.GetSendNames ();                                                // no error 
        DIGITAL.GetSendInfo("SendRef1");                                        // no error 
        DIGITAL.LoadSend ("SendRef1", send_data);                               // Property: DS_SDATA
        DIGITAL.StartSend ("SendRef1");                                         // Value: SendRef1 Warning
        DIGITAL.ClearSend ("SendRef1");                                         // Property: DS_PSEND
        DIGITAL.ClearAllSends ();                                               // Property: DS_PSEND

        // 12. DIGITAL DSP CAPTURE
        DIGITAL.DefineParallelCapture ("P001", "CaptRef1", 1024);                  // Property: DC_PCAPT
        DIGITAL.DefineSerialCapture ("P001", "CaptRef1", 1024, 1, WORD_MSB_FIRST); // Property: DC_SCAPT
        DIGITAL.GetCaptureNames ();                                                // no error 
        DIGITAL.GetCaptureInfo ("CaptRef1");                                       // no error 
        DIGITAL.StartCapture ("CaptRef1");                                         // Property: DC_START
        DIGITAL.WaitForCapture ("CaptRef1");                                       // no error -> bypass if sim
        DIGITAL.ReadCapture ("CaptRef1", capture_read, UTL_VOID);                  // Property: DC_RCAPT
        DIGITAL.ReadCaptureWordCount ("CaptRef1", word_count, UTL_VOID);           // Property: DC_WORDC
        DIGITAL.ClearCapture ("CaptRef1");                                         // Property: DC_PCAPT
        DIGITAL.ClearAllCaptures ();                                               // Property: DC_PCAPT

        // 13. DIGITAL SYNCHRONIZATION OF INSTRUMENTS
        DIGITAL.ConnectSyncRefs ("Pat01");                                                                  // Property: Sync Model task, SB_EXEC
        DIGITAL.GetSyncRefs ("Pat01");                                                                      // no error 
        DIGITAL.ConnectSyncRefTrigger ("SR2", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH); // Property: SB_EXEC
        DIGITAL.ConnectSyncRefClock ("SR2", "P000", DIGITAL_CMP_VOH, EDGE_RISING);                          // Property: SB_EXEC
        DIGITAL.DisconnectSyncRefs ();                                                                      // Property: SB_EXEC, Sync Model task
        DIGITAL.DisconnectSyncRef ("SR2");                                                                  // Property: SB_EXEC
        DIGITAL.GetSyncRefPinInfo ("SR2");                                                                  // no error 
        DIGITAL.ClearSyncRefTriggerLatch ("SR2");                                                           // Property: SB_EXEC
        DIGITAL.ConnectFlag (DIGITAL_FLAG_GF, "SR2");                                                       // Property: SB_EXEC
        DIGITAL.DisconnectFlag (DIGITAL_FLAG_GF);                                                           // Property: SB_EXEC
        DIGITAL.GetFlagSyncRef (DIGITAL_FLAG_GF);                                                           // Property: SB_EXEC

        // 14. DIGITAL MISCELLANEOUS
        DIGITAL.SetTimeout (timeout);                                            // Property: TIMEOUT
        DIGITAL.GetTimeout ();                                                   // no error 
        DIGITAL.SetInvalidFloatValue (-9999);                                    // Property: INVALID_FLOAT
        DIGITAL.SetInvalidIntegerValue (-9999);                                  // Property: INVALID_INT
        DIGITAL.ModifyLoopCounter ("Pat01.loop", 10);                            // Property: MC_DATA
        DIGITAL.ModifyRepeatCounter ("Pat01.rpt", 10);                           // Property: MC_DATA
        DIGITAL.Initialize (all_pins);                                           // Property: INVALID_FLOAT, INVALID_INT, DIGIAL_INITIALIZE
        DIGITAL.GetConstraints (all_pins, DIGITAL_CONSTR_VOH, voh_max, voh_min); // no error.
        DIGITAL.CalibrateFixture (all_pins, "MyFile", true);                     // Property: CALFILE_STATUS
        DIGITAL.CalibrateTiming (all_pins, "MyCalObject", true);                 // no error -> bypass if sim

        if(trial == 1) {
            SEQ.EndRecording();
            SEQ.Start(seq_name);
        }
    }
}

//----------------------------------------------------------------------------
