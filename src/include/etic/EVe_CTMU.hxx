//
// Copyright (C) LTX Corporation 2002 ALL RIGHTS RESERVED
//
// Authors: Todor Petrov, Vincent Schommer
//

#ifndef TPA
#ifndef EVE_CTMU_HXX
#define EVE_CTMU_HXX
#include <tr_error_codes.h>

#define CTMU_MAX_SITE_NUMBER           4     // Max number of CTMU sites
#define CTMU_MAX_STORED_STATES_NUMBER  100   // Max number of stores states
#define CTMU_DIRECT_CHANNEL_NUMBER     4     // Number of direct channels
#define PECVX_MAX_NUMBER               64    // Max number of PECVX cards (VX4)

// The following enum defines CTMU instruments the etic supports:
enum CTMU_instrument_type 
{
    UNKNOWN_CTMU,                       // Unknown CTMU instrument
    NO_CTMU,                            // CTMU_3G instrument not found
    C3G_SINGLE_SITE_CTMU,               // Guidetech single-site Femto3200
    C3G_QUAD_SITE_CTMU                  // Guidetech quad-site Femto3200
};


// The following enum defines all types/modes of channels on which time interval 
// measurents can be taken. 
enum CTMU_chan_type 
{
    DIGITAL_INPUT_CHAN,                 // Digital input  (i.e. the driver is off)
    DIGITAL_OUTPUT_CHAN,                // Digital output (i.e. the driver is on)
    DIRECT_SE_CHAN,                     // Direct path in single-ended mode
    DIRECT_DF_CHAN                      // Direct path in differential mode
};
// Bear in mind that the input/output mode of the digital channels is viewed 
// from the tester's perspective, although it is viewed from the DUT's perspective
// in the TMU test method. The latter is not appropriate, because there might be
// a Tpd measurement involving a DUT input that doesn't necessarily correspond
// to a channel in driving mode, because the driving source may be another
// resource. 

// The following enum can be used to specify which comparator of the
// digital channel to use for a one-channel measurement (PW, Freq, Per). 
enum CTMU_chan_comp
{
    COMP_HIGH,                          // CMPHI
    COMP_LOW                            // CMPLO
};

// The following enum defines all C3G measurement types (functions):
enum CTMU_meas_type 
{
    C3G_NO_MEAS_TYPE,                   // Unspecified measurement function
    C3G_FREQUENCY_AVG_MEAS,             // Frequency average
    C3G_PERIOD_AVG_MEAS,                // Period average
    C3G_SINGLE_PERIOD_MEAS,             // Single period
    C3G_PULSE_WIDTH_MEAS,               // Pulse width
    C3G_RISE_TIME_MEAS,                 // Rise time
    C3G_FALL_TIME_MEAS,                 // Fall time
    C3G_RISE_TIME_SF_MEAS,              // Rise time, start edge first to come, digital only
    C3G_FALL_TIME_SF_MEAS,              // Fall time, start edge first to come, digital only
    C3G_TI_SIGNED_1CH_MEAS,             // 1-channel Time Interval signed
    C3G_TI_SIGNED_2CH_MEAS,             // 2-channel Time Interval signed 
    C3G_TI_UNSIGNED_1CH_MEAS,           // 1-channel Time Interval unsigned
    C3G_TI_UNSIGNED_2CH_MEAS,           // 2-channel Time Interval unsigned
    C3G_DCA_MEAS                        // Datacom analysis
};


// The following enum defines the C3G additional results. 
// Multiple results can be obtained with C3G if the constants are or-ed.
enum CTMU_additional_results 
{
    C3G_UNKNOWN_ADDITIONAL_RESULTS = 0x00, // Unknown additional results 
                                           // (for Etic's internal use)
    C3G_NO_ADDITIONAL_RESULTS      = 0x01, // Disable additional results
    C3G_TOTAL_STATS_RESULT         = 0x02, // Total statistics
    C3G_ROW_STATS_RESULT           = 0x04, // Row statistics
    C3G_COL_STATS_RESULT           = 0x08, // Column statistics
    C3G_BLOCK_START_TIMES_RESULT   = 0x10, // Block start times
    C3G_MEASUREMENT_TIMES_RESULT   = 0x20, // Measurement times
    C3G_EVENT_NUMBERS_RESULT       = 0x40, // Event numbers
    C3G_DCA_SUMMARY_RESULT         = 0x80, // Datacom summary
    C3G_DCA_PER_EDGE_RESULT        = 0x100,// Datacom per-edge results
    C3G_DCA_ALL_RESULT             = 0x180 // Datacom all results
};


// The following enum defines the raw data collection modes. 
// By default raw data is not collected when stats are taken and
// this is a way to enable it. 
enum CTMU_raw_data
{
    C3G_NO_RAW_DATA,                    // Raw data should not be collected
    C3G_RAW_DATA                        // Raw data should be collected
};


// The following enum defines the edge types. 
enum CTMU_edge_type 
{
    RISING_EDGE,                        // Rising edge
    FALLING_EDGE                        // Falling edge
};    


// The following enum defines the direct path input level definition modes.
enum CTMU_levels_mode 
{
    C3G_VOLTAGE_LEVELS,                 // Input levels in volts
    C3G_PERCENTAGE_LEVELS               // Input levels as persentage of Vpp
};
    

// The following enum defines the block arm modes:
enum CTMU_block_arm 
{
    C3G_UNKNOWN_BLOCK_ARM,              // Unknown block arm 
                                        // (for Etic's internal use)
    C3G_BLOCK_IMMEDIATELY,              // Immediate block arming
    C3G_BLOCK_ON_EXTERNAL_ARM,          // External block arm (pattern, direct...)
    C3G_BLOCK_ON_MEASCHAN,              // Block arm off of the measure channel
    C3G_BLOCK_ON_SIBCHAN                // Block arm off of the sibling channel
};


// The following enum defines the start arm modes. They happen to be similar to
// the block arm modes for the moment, but that's not guaranteed for the future.
enum CTMU_start_arm 
{
    C3G_UNKNOWN_START_ARM,              // Unknown start arm 
                                        // (for Etic's internal use)
    C3G_START_IMMEDIATELY,              // Immediate start arming
    C3G_START_ON_EXTERNAL_ARM,          // External arm start (pattern, direct...)
    C3G_START_ON_MEASCHAN,              // Start arm off of the measure channel
    C3G_START_ON_SIBCHAN                // Start arm off of the sibling channel
};


// The following enum defines the stop arm modes. This is mainly applicable
// to the time interval measurements, since it's obvious where the other 
// measurements should stop.
enum CTMU_stop_arm 
{
    C3G_UNKNOWN_STOP_ARM,               // Unknown stop arm 
                                        // (for Etic's internal use)
    C3G_STOP_ON_EXTERNAL_ARM,           // External arm stop (pattern, direct...)
    C3G_STOP_ON_MEASCHAN,               // Stop arm off of the measure channel
    C3G_STOP_ON_SIBCHAN,                // Stop arm off of the sibling channel
    C3G_STOP_AFTER_START_REF,           // Stop arm after start arm reference
    C3G_STOP_AFTER_START_EVENT,         // Stop arm after meas. start event
    C3G_STOP_DEFAULT                    // Default stop arm 
};


// The following enum defines the event delay increment modes for the start/stop 
// arming.
enum CTMU_event_increment_mode
{
    C3G_PER_MEASUREMENT_INCREMENT,      // Event delay increment per measurement
    C3G_PER_BLOCK_INCREMENT             // Event delay increment per block
};


// The following enum defines the external arm source:
enum CTMU_external_arm 
{
    C3G_UNKNOWN_EXTERNAL_ARM,           // Unknown external arm source
                                        // (for Etic's internal use)
    C3G_NO_EXTERNAL_ARM,                // Disabled external arm source
    C3G_ARM_ON_PATTERN,                 // External arm source: pattern trigger
    C3G_ARM_ON_CHANNEL,                 // External arm source: digital channel
    C3G_ARM_ON_DIRECT                   // External arm source: direct input
};


// The following enum defines the DCA pattern.
enum CTMU_DCA_pattern
{
    C3G_USER_PATTERN,                   // DCA user pattern
    C3G_CJT_PATTERN,                    // DCA CJT pattern
    C3G_K28_5_PATTERN,                  // DCA K28_5 pattern
    C3G_PRBS_5_PATTERN,                 // DCA PRBS_5 pattern
    C3G_PRBS_7_PATTERN,                 // DCA PRBS_7 pattern
    C3G_PRBS_15_PATTERN                 // DCA PRBS_15 pattern
};


// The following enum defines the DCA pattern inversion mode.
enum CTMU_DCA_pattern_inversion
{
    C3G_NO_PATTERN_INVERSION,           // DCA non-inverted pattern
    C3G_PATTERN_INVERSION               // DCA inverted pattern
};


// The following enum defines the DUT/CTMU_3G synchronicity for the DCA 
// measurement.
enum CTMU_DCA_synchronicity
{
    C3G_DUT_SYNC,                       // DUT is synchronous with CTMU_3G
    C3G_DUT_ASYNC                       // DUT is not synchronous with CTMU_3G
};


// The following enum defines the DCA arming modes.
enum CTMU_DCA_arm
{
    C3G_DCA_AUTO_ARM,                   // DCA controls the arming automagically
    C3G_DCA_USER_ARM                    // DCA uses user-defined arming scheme
};


// The following enum defines the possible read options. Total stats constants
// can be or-ed. Row stats constants can be or-ed. Col stats constants can be 
// or-ed.
enum CTMU_read_type 
{
    C3G_MEASUREMENT_READ   = 0x00000000,// Read a single measurement
    C3G_RAW_DATA_READ      = 0x00000001,// Read row data
    C3G_TOTAL_MEAN_READ    = 0x00000002,// Read total stats mean value
    C3G_TOTAL_STDDEV_READ  = 0x00000004,// Read total stats stddev value
    C3G_TOTAL_MIN_READ     = 0x00000008,// Read total stats min value
    C3G_TOTAL_MAX_READ     = 0x00000010,// Read total stats max value
    C3G_TOTAL_COUNT_READ   = 0x00000020,// Read total stats count value
    C3G_ROW_MEAN_READ      = 0x00000040,// Read row stats mean value
    C3G_ROW_STDDEV_READ    = 0x00000080,// Read row stats stddev value
    C3G_ROW_MIN_READ       = 0x00000100,// Read row stats min value
    C3G_ROW_MAX_READ       = 0x00000200,// Read row stats max value
    C3G_ROW_COUNT_READ     = 0x00000400,// Read row stats count value
    C3G_COL_MEAN_READ	   = 0x00000800,// Read col stats mean value
    C3G_COL_STDDEV_READ	   = 0x00001000,// Read col stats stddev value
    C3G_COL_MIN_READ	   = 0x00002000,// Read col stats min value
    C3G_COL_MAX_READ	   = 0x00004000,// Read col stats max value
    C3G_COL_COUNT_READ	   = 0x00008000,// Read col stats count value
    C3G_BLOCK_STIMES_READ  = 0x00010000,// Read block start times
    C3G_MEAS_TIMES_READ    = 0x00020000,// Read measurement times times
    C3G_EVENT_NUMBERS_READ = 0x00040000,// Read event numbers
    C3G_DCA_TJ_READ        = 0x00080000,// Read DCA total jitter
    C3G_DCA_RJ_READ        = 0x00100000,// Read DCA random jitter
    C3G_DCA_DJ_READ        = 0x00200000,// Read DCA deterministic jitter
    C3G_DCA_UI_READ        = 0x00400000,// Read DCA unit interval
    C3G_DCA_EYE_READ       = 0x00800000,// Read DCA eye width
    C3G_DCA_RESULT_READ    = 0x01000000,// Read DCA test result
    C3G_DCA_EMEAN_READ     = 0x02000000,// Read DCA edge means
    C3G_DCA_EMIN_READ      = 0x08000000,// Read DCA edge min values
    C3G_DCA_EMAX_READ      = 0x10000000,// Read DCA edge max values
    C3G_DCA_ECOUNT_READ    = 0x20000000 // Read DCA edge count
};


// The following structure defines a set of parameters to pass to the CTMU Etic. 
struct CTMU_parameters
{
    CTMU_meas_type MeasType;               // Measurement function
    CTMU_edge_type StartEdgeType;          // Measurement start edge polarity
    CTMU_edge_type StopEdgeType;           // Measurement stop edge polarity
    unsigned       BlockSize;              // Block size (samples# in block) 		   
    unsigned       BlockCount;             // Block count (number of blocks) 		   
    CTMU_chan_type ChanType;               // Input/output/direct, etc.
    CTMU_chan_comp CompType;               // CMPHI/CMPLO
    CTMU_chan_type RefChanType;            // Reference channel type for TI/Tpd.

    CTMU_additional_results
                   AdditionalResults;      // Additional results (stddev, etc.)
    CTMU_raw_data  RawDataMode;            // Raw data mode (on/off)

    CTMU_levels_mode
                   DirectLevelsMode;       // Levels mode - Voltage/percentage
    double         DirectMinFrequency;     // Minimum freq. for percentage mode
    double         DirectTh1Level;         // Direct threshold level 1, [V,%]
    double         DirectTh2Level;         // Direct threshold level 2, [V,%]
    double         DirectTerminationLevel; // Direct path term. level, [V]

    CTMU_block_arm   
                   BlockArm;		   // Block arm mode
    CTMU_edge_type BlockArmEdgeType;	   // Block arm edge polarity
    boolean        BlockArmTdelEnable;	   // Block arm time delay enable
    double         BlockArmTdel;	   // Block arm time delay
    unsigned       BlockArmEdel;	   // Block arm event delay
    unsigned       BlockArmEdelInc;        // Block arm event delay increment
    double         BlockArmRepeatTime;     // Block arm repeat time 

    CTMU_start_arm   
                   StartArm;		   // Start arm mode
    CTMU_edge_type StartArmEdgeType;	   // Start arm edge polarity
    boolean        StartArmTdelEnable;	   // Start arm time delay enable
    double         StartArmTdel;	   // Start arm time delay
    unsigned       StartArmEdel;	   // Start arm event delay
    unsigned       StartArmEdelInc;	   // Start arm event delay increment
    double         StartArmRepeatTime;	   // Start arm repeat time 
    CTMU_event_increment_mode
                   StartArmEdelIncMode;    // Start arm event increment mode

    CTMU_stop_arm   
                   StopArm;		   // Stop arm mode
    CTMU_edge_type StopArmEdgeType;	   // Stop arm edge polarity
    boolean        StopArmTdelEnable;	   // Stop arm time delay enable
    double         StopArmTdel; 	   // Stop arm time delay
    unsigned       StopArmEdel; 	   // Stop arm event delay
    unsigned       StopArmEdelInc;	   // Stop arm event delay increment
    CTMU_event_increment_mode
                   StopArmEdelIncMode;     // Stop arm event increment mode
    
    CTMU_external_arm
                   ExternalArm; 	   // External arm source
    unsigned short ExternalArmChannel;     // Arm on digital channel#
    double         DirectArmLevel;         // Direct arm threshold level, [V]
    
    unsigned       DCAUserPatternID;       // DCA user pattern id
    CTMU_DCA_pattern
                   DCAPattern;             // DCA pattern type
    CTMU_DCA_pattern_inversion
                   DCAPatternInversion;    // DCA pattern inversion mode
    double         DCAUI;                  // DCA unit interval
    unsigned       DCAEdgeSamples;         // DCA number of edge samples to take
    CTMU_DCA_synchronicity
                   DCASynchronicity;       // DCA DUT/CTMU_3G synchronicity
    CTMU_DCA_arm
                   DCAArm;                 // DCA arming mode
    int            DCABERExponent;         // DCA BER exponent
    unsigned       DCAMaxEdgeCount;        // DCA max edge count to read

    CTMU_read_type ReadType;               // Read options
    
    unsigned       State;		   // Stote/load state ID

    double         MeasurementTimeout;     // Measurement timeout, [s]
    boolean        WaitForCTMUReady;	   // Wait for the CTMU to complete the
                                           // operation. Has effect on "enable".
};


// Here are the CTMU measurement status codes. They correspond to the measurement 
// status details of the C3G instrument.
enum CTMU_meas_status             
{
    C3G_UNKNOWN_STATUS  = -1,          // Status is unknown
    C3G_OK              = 0,           // Action executed successfuly
    C3G_TIMEOUT	        = 1,           // Action timed out
    C3G_INVALID_RESULTS = 2            // Action completed with invalid results
};


// Here is the CTMU Etic class. It is currently not inheriting the BaseEtic
// class, because a general Etic behaviour is not sought. This pseudo-etic is
// for the purposes of the "vx tmu" driver. It is also being used by the 
// wtdts driver to emulate the DTS instrument.
class EVe_CTMU 
{
public:

// Here are the etic actions. There are actions provided for TMUtest method
// purposes and for the "vx tmu" syntax commands that result in communication
// with the C3G instrument. There are no actions for setting a C3G measurement
// function, additional results and arm modes, because these driver routines
// should operate on up to 1024 channels at a time and these settings are being
// cached by the "vx tmu" Open Platform driver. This is to save on 
// TC-to-VX_DRIVER remote calls and keep the Etic simple at the same time.
// The VX actions correspond to the "vx tmu" syntax, while the CTMU_3G ones
// are provided to satisfy the needs of the wtdts driver to emulate the DTS's
// direct path.
// The ENABLE_* actions download all measurement settings to the C3G prior to
// enabling the measurement.
// The Etic executes only actions that are not per-channel or per-channel
// ones that operate on channels up to the number of CTMU sites. An advantage is
// that we don't keep a lot of static stuff in the Etic. The downside is that the
// C3G per-channel status is maintained in the "vx tmu" driver and if TMUtest is
// used concurently with a Cadence code the Cadence status page may not show
// correct settings where altered by the test method. That's maybe not a bad 
// thing after all.
    enum Action_E                       
    {
	VX_TMU_RESET,                   // "reset vx tmu" syntax
	VX_TMU_SET_EXTERNAL_ARM,	// "set vx tmu ... external arm" syntax
	VX_TMU_ENABLE, 		        // "enable vx tmu ..." syntax
	VX_TMU_WAIT,			// "wait for vx tmu ..." syntax
	VX_TMU_READ,			// "read vx tmu ..." syntax
	VX_TMU_STORE_STATE,		// "store vx tmu state" syntax
	VX_TMU_LOAD_STATE,		// "load vx tmu state" syntax

	CTMU_3G_CONNECT,                // "connect ctmu_3g" syntax
	CTMU_3G_DISCONNECT,             // "disconnect ctmu_3g" syntax
	CTMU_3G_SET_LEVELS,             // "set ctmu_3g ... levels" syntax
	CTMU_3G_SET_EXTERNAL_ARM,       // "set ctmu_3g ... external arm" syntax
	CTMU_3G_ENABLE,                 // "enable ctmu_3g ..." syntax
	CTMU_3G_WAIT,                   // "wait for ctmu_3g ..." syntax
	CTMU_3G_READ                    // "read ctmu_3g ..." syntax
    };

// In this data type we store the last downloaded C3G settings per instrument site
// so we could compare against the new settings and download only those that
// differ. This way we save on RPC calls to the CTMU_3G driver that resides
// in the TC. This works only with the digital path and it doesn't for the 
// direct channels, because their settings may be altered at any time from 
// Cadence and there is now way for the Etic to know that.
    struct CTMU_site_state
    {
        int              Chan,          // Digital channel that is connected
	                 RefChan;       // Digital ref. channel connected
        CTMU_parameters  Parameters;
	boolean          MeasurementInProgress; // Measurement-in-progress flag
	boolean          MeasurementAvailable;  // Measurement-available flag
        CTMU_meas_status MeasurementStatus;     // Measurement status
    };

// In the following data type we keep the stored states settings:
    struct CTMU_stored_state
    {
        boolean          Active;             // Flag true if a state is stored 
	CTMU_site_state  SiteState[CTMU_MAX_SITE_NUMBER]; // Copy of SiteState
    };

// Here is the constructor. It takes arrays of channels and parameters to
// utilize the quad site C3G and the "vx tmu" syntax. The 
// channels are passed as unsigned short arrays, because that's how they are
// received from the Open Platform's wrapper code and that's the way they must
// be passed to the CTMU_3G extm driver. 
    EVe_CTMU (Action_E        action,     // Action
             unsigned short  *chan,       // Array of channels to act on
             unsigned         chan_cnt,   // Number of channels in the array
             unsigned short  *ref_chan,   // Array of ref. channels for Tpd/TI
	     CTMU_parameters *parameters);// Action parameters per channel

// The following function sets the instrument type, resets the box, and 
// initializes the static variables.
    static void Initialize (CTMU_instrument_type ctmu_type);

// The following function returns the instrument type. It can be used to check 
// up the installed hardware.
    static CTMU_instrument_type GetInstrumentType();   
    
// The following is the Etic's fault code. The code should be returned to the
// TC if the Etic is called through the VX driver. The following values apply:
// - EXTM_PASS (0) - action successful;
// - EVX_RPC_FAIL - RPC to the ctmu_3g driver failed;
// - any ctmu_3g fault code.
    int  Error;                


// The following is a look-up table (LUT) that is used to convert the PECVX
// number (the array index) to a value appropriate for the TMBD2 mux registers:
    static const unsigned TMBD2_LUT[PECVX_MAX_NUMBER];    

private:

    Action_E Action;                    // The last action code is stored here
    
// We store here in these arrays the constructor's arguments. The values are 
// stored in the order they are passed. The order may not necessarily correspond 
// to the CTMU instrument sites, but the number of values is limited by the
// number of CTMU sites. For the C3G_SINGLE_SITE only the 
// first elements of the arrays should be used.    
                                        // Array of channels to act on:
    unsigned short   Chan[CTMU_MAX_SITE_NUMBER];      
    unsigned         ChanCnt;           // Number of channels in the array
                                        // Array of ref. channels for Tpd/TI:
    unsigned short   RefChan[CTMU_MAX_SITE_NUMBER];  
                                        // Action parameters per channel:
    CTMU_parameters  Parameters[CTMU_MAX_SITE_NUMBER];
                                        // Array of min limits per channel:

// The following variable is set by the Initialize function and holds the
// instrument type.
    static CTMU_instrument_type InstrumentType;   

// This is where we actually keep the C3G sites' state:
    static CTMU_site_state SiteState[CTMU_MAX_SITE_NUMBER];

// We need to know the block size/count for 
// each direct path channel so we could allocate the MeasurementResults 
// buffer. And since we are not maintaining site states for the direct
// path, we keep that here. The direct path channel numbers start from 1
// and we are not going to use index 0 with these arrays.
   static unsigned DirectPathBlockSize [CTMU_DIRECT_CHANNEL_NUMBER + 1];   
   static unsigned DirectPathBlockCount[CTMU_DIRECT_CHANNEL_NUMBER + 1];   
    
// This is where we actually keep the stored states:
    static CTMU_stored_state StoredState[CTMU_MAX_STORED_STATES_NUMBER];

// Here we store the measurement status (ok/timeout/invalid results). The order
// is the same as the order of the channels we act upon. For single-site CTMU 
// only the first element is used.
    static CTMU_meas_status MeasurementStatus[CTMU_MAX_SITE_NUMBER];

// This is a pointer to the measurement results.
// It needs to be static so we could realloc it before reading a
// new measurement and/or additional results.
    static void *MeasurementResults;       
// This function restores the post-reset default settings in the static 
// variables.
    static void RestoreDefaults();

    void CTMU3GConnectAction(); 
    void CTMU3GDisconnectAction(); 
    void CTMU3GSetLevelsAction(); 
    void CTMU3GSetExternalArmAction(); 
    void CTMU3GEnableAction(); 
    void CTMU3GWaitAction(); 
    void CTMU3GReadAction(); 

}; // end EVe_CTMU


// The following is wrapper functions for the actions.

#endif // EVE_CTMU_HXX
#endif // !TPA
