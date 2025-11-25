#ifndef EV_ENUM_HXX
#define EV_ENUM_HXX

/* ***************************************************************************
    Copyright (C) LTX 1993.  All rights reserved.

    File: ev_enum.hxx

    Created:  Ivy Chow   Oct. 4, 1993

    Purpose: This file intents to contain all enums that enVision objects
        use them internally and customer uses them externally.
       
        Their Name functions are also included here to translate the enum to
        char string for display purposes. 


    Limitations and Side Effects:

    Coding and Maintenance Information:
       If you make any change to the enums here should also change ev_enum.cxx.

    History:

   ***************************************************************************/

// This enum is used to define a test program state
enum EV_TESTPROGSTATE {
    EV_TP_LOADING,            // When Central process is loading a test prog
                              // and the new test prog is executing loading
                              // code.
    EV_TP_RELEASING,          // Used when the operator chooses to release all
			      // tester resources
    EV_TP_READY,              // Test program is ready to run.
    EV_TP_RUNNING,            // Test program is running  
    EV_TP_BREAK,              // Test program is at the break point
    EV_TP_RESET,              // Test program is resetting 
    EV_TP_ABORT,              // Not defined and not used 
    EV_TP_SAVING,             // Test program is saving to the disk 
    EV_TP_QUITTING,           // envision is quitting, check all edited 
                              // but not saved test programs 
    EV_TP_DELETING,           // a test program is in the process of deleting
    EV_TP_CALIBRATING,        // Test program is Focus Calibrating 
    EV_TP_PATLOADING,         // Test program is loading Patterns 
    EV_TP_RESOLVING,          // Test Program is resolving Timing
    EV_TP_CT_LINKING,         // Test Program is linking Calibration Tables
    EV_TP_CALFILE_LOAD,       // Test Program is loading in a Calibration File
    EV_TP_CALFILE_SAVE,       // Test Program is saving a Calibration File
    EV_TP_TRANSLATING,        // Translating patterns at the end of program load
    EV_TP_VALIDATING,         // Validating Test Program
    EV_TP_CADENCE_BREAK,      // At a Cadence BreakPoint    
    EV_TP_LIBCOMPILING,       // Test program is building application libraries
    EV_TP_PATCOMPILING,       // Test program is building patterns
    EV_TP_BREAK_FAULT,        // Test program is at the has stopped due to fault
    EV_TP_END
};

const char *EV_Name_TP_State(EV_TESTPROGSTATE);

// This enum defines the lot is a new test lot or a retest lot
enum EV_LOT_TEST {
    EV_NEW_TEST,
    EV_RETEST,
    EV_UNKNOWN_TEST
};

const char *EV_Name_Lot_Test(EV_LOT_TEST);

// This enum defines the lot is pre burn or post burn lot
enum EV_LOT_BURN {
    EV_PRE_BURN,
    EV_POST_BURN,
    EV_UNKNOWN_BURN
};

const char *EV_Name_Lot_Burn(EV_LOT_BURN);


// This enum defines a bin is a fail or pass bin
enum evb_bin_type {
    EVB_FAIL,
    EVB_PASS
};

const char *EV_Name_Bin_Type(evb_bin_type);

// This enum defines how the pattern is first loaded when a test program is
// loaded.
enum EV_TPA_LOAD_FLAG  {
    LOAD_ON_DEMAND,
    LOAD_ON_EVA_LOAD
};

const char *EV_Name_Tpa_Load(EV_TPA_LOAD_FLAG);

enum EV_SELECT_ACTIVE_TP {  // Foreman select test program algorithm for
                            // interrupt signal delivery
    EV_MOST_RECENT,  // select most recent active test program if it is 
                     // registered, else first registered first serve
    EV_FIRST_REGISTERED,   // first registered first serve
    EV_ALL_ON,       // every registered test program is selected
    EV_ALL_OFF,      // disable all test programs from input
    EV_DEFAULT_ONLY  // if none or more than one test program are 
                     // registered,only the default method is used.
};

const char *EV_Name_Select_Active_TP(EV_SELECT_ACTIVE_TP);

/*----------------------------------------------
        enum ev_filter_type
  --------------------------------------------*/
enum EV_FILTER_TYPE  {
    EV_FILTER_ON,
    EV_FILTER_FAIL_ONLY,
    EV_FILTER_AS_TRIG,
    EV_FILTER_OFF,
    EV_FILTER_FAIL_FUNPAT,
    EV_FILTER_FAIL_FUNWAV,
    EV_FILTER_LAST_TYPE
};

enum DLOG_FREQ {
    EV_FREQ_SESSION,
    EV_FREQ_LOT,
    EV_FREQ_SUBLOT,
    EV_FREQ_WAFER,
    EV_FREQ_UNKNOWN
};

const char *EV_Name_Trigger_Filter(EV_FILTER_TYPE);
const char *EV_Name_Trigger_Freq(DLOG_FREQ);

enum EV_PROTO {
    EV_EI_INTERRUPT,
    EV_TCP,
    EV_X_WINDOW_ID,
    EV_MSG
};

enum EV_INTERRUPT_TYPE {
    EV_HW_INTERRUPT,
    EV_SW_INTERRUPT,
    EV_PANEL_INTERRUPT,
    EV_PROBER_INTERRUPT,
    EV_TERM_INTERRUPT,
    EV_TOOL_INTERRUPT,
    EV_COMM_INTERRUPT
};

enum EV_INTERRUPT_MODE {
    EV_HW_DRIVER,
    EV_SIM_DRIVER
};

#endif
