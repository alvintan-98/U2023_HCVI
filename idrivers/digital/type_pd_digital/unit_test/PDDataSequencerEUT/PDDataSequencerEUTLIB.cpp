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
#include "config/phx_pd3x/PD3xGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"


using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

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
   
    // 2. DIGITAL LEVELS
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
    FloatM1D ioh = DIGITAL.GetIoh (all_pins);	 // not reporting an error while it should
    FloatM1D iol = DIGITAL.GetIol (all_pins);	 // not reporting an error while it should
    FloatM1D vrf = DIGITAL.GetVref (all_pins);   // not reporting an error while it should
    FloatM1D rlv = DIGITAL.GetRlv (all_pins);	 // not reporting an error while it should
    
    // 3. DIGITAL PIN MODES
    DIGITAL.SetCompareMode (all_pins, DIGITAL_CMP_MODE_MASK);                // Property: CMP_MODE
    DIGITAL.SetCompareMode (all_pins, DIGITAL_CMP_MODE_PATTERN);                // Property: CMP_MODE
    DIGITAL.SetLoadMode (all_pins, DIGITAL_LD_MODE_OFF);                     // Property: LOAD_MODE
    
    // 4. DIGITAL PIN STATES
    DIGITAL.SetDriveState (all_pins, DIGITAL_DRV_STATE_OFF);                 // Property: DRV_STATE
    DigitalCmpStateM1D cmp_state (all_pins.GetNumPins());
    DigitalCmpStateM1D exp_cmp_state (all_pins.GetNumPins());
    DIGITAL.ReadCompareState (all_pins, cmp_state, exp_cmp_state);           // Property: CMP_STATE 
    
    // 5. DIGITAL TIMING EXCEPTIONS
    DIGITAL.AdjustPeriod ("WaveformTable1.T0", 15.0e-9);                                      // Property: POST_MCL_ExEC
    DIGITAL.AdjustFrequency ("WaveformTable1.T0", 100e6);                                     // Property: POST_MCL_ExEC
    DIGITAL.AdjustTiming (all_pins, "WaveformTable1.WTR0.Compare.Data", 5.0e-9);             // Property: POST_MCL_ExEC
    // 6. DIGITAL BURST CONTROL
    //DIGITAL.StartPattern ("Pat01");
    //DIGITAL.ExecutePattern ("Pat01");
    //TMResultM tm_result = DIGITAL.TestPattern ("Pat01");
    DIGITAL.WaitForPattern ();                                                   // Property: DT_PB_WAIT_DONE
    tm_result = DIGITAL.WaitForPatternResult (TM_PASS);                          // Property: DT_PB_WAIT_DONE, DT_PB_CACHE_FC
    DIGITAL.AbortPattern ();                                                     // Property: DT_PB_ABORT, DT_PB_WAIT_DONE
    DigitalPatternStatusM pat_status;
    DIGITAL.ReadPatternStatus (pat_status);                                      // Property: DT_PAT_STAT
    DIGITAL.SetJSRIAddress ("Pat01.sub1");                                       // Property: JSRI, JSRI_LABEL_ID
    // 8. DIGITAL FLAGS AND COUNTERS
    BoolM status = DIGITAL.WaitForFlag (DIGITAL_FLAG_F1, true);                  // Property: FL_WVAL
    
    // 9. DIGITAL MISCELLANEOUS    
    DIGITAL.ModifyLoopCounter ("Pat01.loop", 10);                        // Property: DT_MC_DATA
    DIGITAL.ModifyRepeatCounter ("Pat01.rpt", 10);                       // Property: DT_MC_DATA
    DIGITAL.Initialize (all_pins);                                       // Property: INVALID_FLOAT, INVALID_INT, DIGIAL_INITIALIZE
    
    SEQ.EndRecording();

}
