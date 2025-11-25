#ifndef EVM_INCLUDE_H
#define EVM_INCLUDE_H

typedef enum
{   MSD_OK= 0,
    MSD_ERROR,
    MSD_UNKNOWN_TIMESET,
    MSD_BAD_TIMESET,
    MSD_BAD_ARRAY_SIZE,
    MSD_BAD_PARAM,
    MSD_UNKNOWN_WAVEFORM,
    MSD_INVALID_LABEL,
    MSD_ALREADY_DEFINED,
    MSD_NOT_READY,
    MSD_ALLOCATION_FAILED,
    MSD_UNSUPPORTED_HW,
    MSD_TIMEOUT,
    MSD_SITE_CONFLICT,
    MSD_REDEFINE_OK,       // Not an actual error, but required to take care of memory leakage
    MSD_LICENSE_FAILED,
    NUM_MSD_ERRORS
} MSD_STATUS; //evm-common

typedef enum {
    MSD_LOADED_SITES,
    MSD_ENABLED_SITES,
    MSD_ACTIVE_SITES
} MSD_SITE_INFO_TYPE;

// NOTE: Any change to the MSDI_STATUS enum would need updates to vx_driver.sdf and msdi.c
// MSDI reading timing displays error condition only from DMSD_ERROR to DMSD_INVALID_PIN.
// Please refer to EVm_MSDI.cpp EVm_MsdiGetDrive/Compare MSDI update timing displays all error condition through LED.
// MSDI status code
typedef enum {
    DMSD_OK = 0,
    DMSD_ERROR,
    DMSD_NO_PATSETUP,
    DMSD_TIMING_RESOLVER_ERROR,
    DMSD_INVALID_TS_NAME,
    DMSD_UNSUPPORTED_HW,
    DMSD_INVALID_PIN,
    DMSD_UNUSED_DRV_TIMING,
    DMSD_UNUSED_CMP_TIMING,
    DMSD_UNUSED_ONOFF,
    DMSD_UNUSED_PRCD,
    DMSD_UNUSED_DATA,
    DMSD_UNUSED_RTRN,
    // Syncref error condition
    DMSD_SR_INVALID_NAME,
    DMSD_SR_RESOLVE_ERROR,
    DMSD_SR_NO_GLOBAL_FLAG,
    DMSD_NO_SYNCREF,
    DMSD_NO_SRNAME_IN_PAT,
    DMSD_NO_PATTERN_SYNC_TYPE,
    DMSD_NO_PAT_NAME,
    DMSD_SYNC_TABLE_FAIL
} MSDI_STATUS;

// From EVm_Control.h

enum FX1_RELAY      // PERLY and PECAL
{   
    FX1_MEAS,           // NOTE: changes here reflected in msdPinRelaySetting[],    
    FX1_BUS,            //      wrEnaBit[] and relayBit[] in EVm_Control.cpp
    FX1_PPMU,
    FX1_PE,
    FX1_HV_PE,
    FX1_DUT,
    FX1_ATTN_MSK,
    FX1_ATTN,

    FX1_CALBUSHI,
    FX1_CALBUSLO,
    FX1_ABUS1,
    FX1_ABUS3,
    FX1_R25MA,
    FX1_R2MA,
    FX1_R200UA,
    FX1_R20UA,
    FX1_R2UA,

    FX1_MAX_RELAY
};
    

enum MSD_PIN_STATE      //  FAFMTMD   (PEPINFUN) and DCLCR
{
    MSD_ZERO,
    MSD_ONE,
    MSD_HIZ,
    MSD_HOLD,
    MSD_VTERM,
    MSD_ILOAD,

    MSD_MAX_PIN_STATE
};

enum MSD_CONN_STATE     //  PERLY and PECAL
{
    MSD_CONNECT,
    MSD_DISCONNECT,

    MSD_MAX_CONN_STATE
};

enum MSD_CONN_PATH      //  PERLY and PECAL
{
    MSD_CONN_DUT,
    MSD_CONN_PPMU,
    MSD_CONN_ABUS1,
    MSD_CONN_ABUS3,
    MSD_CONN_CALHI,
    MSD_CONN_CALLO,

    MSD_MAX_CONN_PATH
};

enum MSD_HRAM_BLOCK_MODE        // PMDG
{
    MSD_HRAM_FIRST,
    MSD_HRAM_LAST,

    MSD_MAX_HRAM_BLOCK_MODE
};

enum  MSD_HRAM_FAIL_MODE        // PMDG
{
    MSD_ALL_CYCLES,
    MSD_FAIL_CYCLES,

    MSD_MAX_HRAM_FAIL_MODE
};

enum MSD_COMP_TYPE
{
    MSD_COMP_LOW = 0,
    MSD_COMP_HIGh = 1
};

// From EVm_Levels.h
enum MSD_LEVEL_TYPE
{
    MSD_VIH, //DvhLevel,        // Vih      // Voltage Input High           // register PEDVH
    MSD_VIL, //DvlLevel,        // Vil      // Voltage Input Low            // register PEDVL
    MSD_VOH, //CvhLevel,        // Voh      // Comparator Voltage High      // register PECVH
    MSD_VOL, //CvlLevel,        // Vol      // Comparator Voltage High      // register PECVL
    MSD_VREF,//VrefLevel,       // Vc       // Voltage Commutate            // register PEVREF
    MSD_IOH, //IsnkLevel,       // Ioh      // Current Output High          // register PEISNK
    MSD_IOL, //IsrcLevel,       // Iol      // Current Output Low           // register PEISRC
    MSD_VT,  //VttLevel,        // Vt       // Driver Termination Voltage       // register PEVTRM
    MSD_TCH, //ClhLevel,        // Vclh     // Voltage Clamp High           // register PETCH
    MSD_TCL, //CllLevel,        // Vcll     // Voltage Clamp High           // register PETCL
    MSD_VREFHI,//VrefLevel,		// Vc_hi	// Voltage Commutate High		// register PEVREFH
    MSD_VREFLO,//VrefLevel,		// Vc_lo	// Voltage Commutate Low		// register PEVREFL
//    PclhLevel,        // PPMU_Vclh    // PPMU Voltage Clamp High      // register PEPPCH
//    PcllLevel,        // PPMU_Vcll    // PPMU Voltage Clamp High      // register PEPPCL
//    PmaxLevel,        // PPMU_Cclh    // PPMU Voltage/Current Comparator High // register PMUMAX
//    PminLevel,        // PPMU_Ccll    // PPMU Voltage/Current Comparator Low  // register PMUMIN
//    FvfiLevel,        // PPMU_FV_FI   // PPMU Force Voltage or Force Current  // register PEPPMU
    MSD_MAX_LEVEL
};

// Levels User Ranges

#define MSD_VLEVEL_VMIN         (-1.5E0)
#define MSD_VLEVEL_VMAX         (6.5E0)
#define MSD_TCH_MIN         (-0.3E0)
#define MSD_TCH_MAX         (7.0E0)
#define MSD_TCL_MIN         (-2.0E0)
#define MSD_TCL_MAX         (5.3E0)
#define MSD_VCC_MIN         (-1.5E0)
#define MSD_VCC_MAX         (5.7E0)
#define MSD_CLEVEL_MIN      (0.0E0)
#define MSD_CLEVEL_MAX      (25.0E-3)

// EVm_PatternLoad.h
typedef unsigned int MSD_PATTERN_LOAD_MODE;

const MSD_PATTERN_LOAD_MODE MSD_LOAD_DEFAULT =            0x00;
const MSD_PATTERN_LOAD_MODE MSD_LOAD_CPM_ONLY =           0x01;
const MSD_PATTERN_LOAD_MODE MSD_LOAD_IGNORE_MULTISITE =   0x04;  // to keep constants compatible with CX DDP driver
const MSD_PATTERN_LOAD_MODE MSD_LOAD_FORCE_SVM =          0x08;
const MSD_PATTERN_LOAD_MODE MSD_LOAD_REPLICATE_ALL_PECS = 0x10;

// compatibility
#define MSD_LOAD_NO_PARALLEL      MSD_LOAD_IGNORE_MULTISITE

typedef unsigned int MSD_PATTERN_WAIT_MODE;

const MSD_PATTERN_WAIT_MODE MSD_WAIT_STOP  = 0x01;
const MSD_PATTERN_WAIT_MODE MSD_WAIT_KA    = 0x02;
const MSD_PATTERN_WAIT_MODE MSD_WAIT_CONT  = 0x04;
const MSD_PATTERN_WAIT_MODE MSD_WAIT_BURST = MSD_WAIT_STOP | MSD_WAIT_KA | MSD_WAIT_CONT;

enum MSD_CYCLE_COUNTER
{
    MSD_COUNTER_A,
    MSD_COUNTER_B
};

typedef unsigned int MSD_BURST_MODE;

const MSD_BURST_MODE           MSD_BURST_DEFAULT             = 0x00000000;
const MSD_BURST_MODE           MSD_BURST_ON_SYNC_TRIG        = 0x00000001;
const MSD_BURST_MODE           MSD_BURST_SEGMENT_PER_SITE    = 0x00000002;
const MSD_BURST_MODE           MSD_BURST_PRESERVE_SEGMENTS    = 0x00000004;
const MSD_BURST_MODE           MSD_BURST_PREPARE_ONLY         = 0x00000008;

// Formats and markers

enum MSD_DRVFMT             // MSD drive formats
{ 
    MSD_DRVFMT_SBC  = 1,
    MSD_DRVFMT_SBCC,
    MSD_DRVFMT_SBO,
    MSD_DRVFMT_SBOC,
    MSD_DRVFMT_SBZ,
    MSD_DRVFMT_SBZC,

    MSD_DRVFMT_PBC,
    MSD_DRVFMT_PBCC,
    MSD_DRVFMT_PBO,
    MSD_DRVFMT_PBOC,
    MSD_DRVFMT_PBZ,
    MSD_DRVFMT_PBZC,

    MSD_DRVFMT_NRZ,
    MSD_DRVFMT_NRZC,
    MSD_DRVFMT_RZ,
    MSD_DRVFMT_RZC,
    MSD_DRVFMT_RO,
    MSD_DRVFMT_ROC,

    MSD_DRVFMT_RC,
    MSD_DRVFMT_RCC,
    MSD_DRVFMT_MAN,
    MSD_DRVFMT_MANC,
    MSD_DRVFMT_CLK,
    MSD_DRVFMT_CLKC,

    MSD_DRVFMT_HI,
    MSD_DRVFMT_LO,

    MSD_DRVFMT_NUM
};

enum MSD_CMPFMT             // MSD compare formats
{ 
    MSD_CMPFMT_PAT = 1,
    MSD_CMPFMT_HI,
    MSD_CMPFMT_LO,
    MSD_CMPFMT_MID,
    MSD_CMPFMT_VAL,
    MSD_CMPFMT_OFF,
    MSD_CMPFMT_NUM
};

enum MSD_CMP_TYPE           // MSD compare type
{ 
    MSD_CMP_STROBE,
    MSD_CMP_WINDOW,
    MSD_CMP_TYPE_NUM
};

enum MSD_DRV_MARKER             // HW drive markers
{ 
    MSD_TD1,
    MSD_TD2,
    MSD_TD3,
    MSD_TD4,
    MSD_DRV_MARKER_NUM
};

enum MSD_CMP_MARKER             // HW compare markers
{ 
    MSD_TC1,
    MSD_TC2,
    MSD_TC3,
    MSD_TC4,
    MSD_CMP_MARKER_NUM
};

enum MSD_MARKER_EVENT           // MSD marker events
{ 
    MSD_DRV_ON,
    MSD_DRV_START,
    MSD_DRV_STOP,
    MSD_DRV_OFF,
    MSD_CMP_START,
    MSD_CMP_STOP,
    MSD_MARKER_EVENT_NUM
};

// Clocks

enum MSD_MCLK_REF           // internal master clocks' reference
{
    MSD_MCLK_REF_INTERNAL,
    MSD_MCLK_REF_EXTERNAL,
    MSD_MCLK_REF_NUM
};

enum MSD_MCLK           // master clocks
{
    MSD_MCLK0,
    MSD_MCLK1,
    MSD_MCLK_NUM
};

enum MSD_MCLK_SRC        // master clock sources
{
    MSD_MCLK_INTERNAL,   // REFCLK0/1
    MSD_MCLK_EXTERNAL,   // PTS0/1
    MSD_MCLK_SRC_NUM
};

enum MSD_TSET_CLK       // timing set clocks
{
    MSD_T0_CLK,     // T0
    MSD_C0_CLK,     // C0
    MSD_TSET_CLK_NUM
};

enum MSD_T0_EXEC_MODE       // minimum execution mode for a T0
{
    MSD_T0_SVM_MODE,    // SVM and DVM capable
    MSD_T0_DVM_MODE,    // DVM only
    MSD_T0_EXEC_MODE_NUM
};


enum MSD_SYNC_CLK_MODE      // sync clock mode
{
    MSD_SYNC_SLAVE,
    MSD_SYNC_FREE,
    MSD_SYNC_CLK_MODE_NUM
};

enum MSD_DRIVE_OFF_MODE     // drive off marker mode
{
    MSD_DRIVE_OFF_ALWAYS_ENABLED,   // at drive and receive cycles
    MSD_DRIVE_OFF_AT_RECEIVE_ONLY,  // at receive cycles only
    MSD_DRIVE_OFF_MODE_NUM
};

enum MSD_UPDATE_STATUS      // update or not
{
    MSD_UPDATE_NEEDED,
    MSD_UPDATE_NOT_NEEDED
};

// PPMU

#define MSD_PPMU_THMIN      (-2.0E0))
#define MSD_PPMU_THMAX      (7.0E0)
#define MSD_PPMU_V_MIN      (-2.0E0)
#define MSD_PPMU_V_MAX      (7.0E0)
#define MSD_PPMU_HV_MAX		(24.0E0)

enum FX1_PPMU_I_RANGE {
    FX1_PPMU_I_RANGE_2UA  = 0,
    FX1_PPMU_I_RANGE_20UA,
    FX1_PPMU_I_RANGE_200UA,
    FX1_PPMU_I_RANGE_2MA,
    FX1_PPMU_I_RANGE_25MA,
    FX1_PPMU_I_RANGE_UNDEF
};

enum FX1_PPMU_GUARD_STATE {
    FX1_PPMU_WITHIN = 0,
    FX1_PPMU_BELOW,
    FX1_PPMU_ABOVE
};

// Fail processing
enum MSD_FIRST_FAIL_MODE {
    MSD_FIRST_FAIL_CONTINUE,
    MSD_FIRST_FAIL_STOP
};

typedef int VSegmentID;

enum FXWAVE_TRIGGER
{
    FXWAVE_CPU_START       = 0xA,
    FXWAVE_CPU_START_IMMED = 0xB,
    FXWAVE_CPU_START_END   = 0xE,
    FXWAVE_CPU_START_SIZE  = 0xC   // This value is for REGMEMRST
};

enum MSD_DSP_SEND_MODE {
    MSD_DSP_SEND_NONE,
    MSD_DSP_SEND_LLA,
    MSD_DSP_SEND_LLB
};

typedef void (*FXTRACEFUNC) (const char*);

extern FXTRACEFUNC FxTraceFunc;
extern FXTRACEFUNC FxTraceErrorFunc;

#ifdef WIN32
#   ifdef MSD_ETIC_EXPORTS
#       define MSD_ETIC_API __declspec(dllexport)
#   else
#       define MSD_ETIC_API __declspec(dllimport)
#   endif  //MSD_ETIC_EXPORTS
#else
#   define MSD_ETIC_API
#endif  // WIN32

#ifndef MSD_FX1_ETIC_API
#   ifdef WIN32
#       ifdef MSD_ETIC_EXPORTS
#           define MSD_FX1_ETIC_API(f) __declspec(dllexport) f
#       else
#           define MSD_FX1_ETIC_API(f) __declspec(dllimport) f
#       endif  //MSD_ETIC_EXPORTS
#   else
#       define MSD_FX1_ETIC_API(f) f
#   endif  // WIN32
#endif

#ifdef WIN32
#   ifdef MSDI_ETIC_EXPORTS
#       define MSDI_ETIC_API __declspec(dllexport)
#   else
#       define MSDI_ETIC_API __declspec(dllimport)
#   endif  //MSDI_ETIC_EXPORTS
#else
#   define MSDI_ETIC_API
#endif  // WIN32

#ifndef MSDI_FX1_ETIC_API
#   ifdef WIN32
#       ifdef MSDI_ETIC_EXPORTS
#           define MSDI_FX1_ETIC_API(f) __declspec(dllexport) f
#       else
#           define MSDI_FX1_ETIC_API(f) __declspec(dllimport) f
#       endif  //MSDI_ETIC_EXPORTS
#   else
#       define MSDI_FX1_ETIC_API(f) f
#   endif  // WIN32
#endif

// FX TMU ENUMS

enum MSD_TMU_DIAG_INPUT
{
    MSD_TMU_PIN_INPUT,
    MSD_TMU_BACKPLANE_INPUT,
    MSD_TMU_REFCLK0_INPUT
};
   

enum MSD_TMU_INPUT
{
    MSD_TMU_CMPHI_INPUT,
    MSD_TMU_CMPLO_INPUT
};

enum MSD_TMU_PATTERN_TYPE
{
    MSD_TMU_MSD_PATTERN,
	MSD_TMU_VLSI_PATTERN,
    MSD_TMU_MSDI_PATTERN
};

enum MSD_TMU_DIGITAL_DIRECTION
{
    MSD_TMU_DIGITAL_DRIVE,
    MSD_TMU_DIGITAL_RECEIVE
};

enum MSD_TMU_EDGE
{
    MSD_TMU_RISING_EDGE,
    MSD_TMU_FALLING_EDGE
};

enum MSD_TMU_ARM
{
    MSD_TMU_ARM_IMMEDIATELY,
    MSD_TMU_ARM_ON_START,
    MSD_TMU_ARM_ON_STOP,
    MSD_TMU_ARM_ON_DIRECT_TRIGGER,
    MSD_TMU_ARM_ON_DIGITAL_CHANNEL,
    MSD_TMU_ARM_ON_PATTERN_TRIGGER,
    MSD_TMU_ARM_ON_BACKPLANE_TRIGGER,
    MSD_TMU_ARM_ON_REFCLK0};

enum MSD_TMU_STAT
{
    MSD_TMU_MIN_STAT,
    MSD_TMU_MAX_STAT,
    MSD_TMU_MEAN_STAT,
    MSD_TMU_STDDEV_STAT,
    MSD_TMU_STAT_NUM
};

enum MSD_TMU_MEASURE
{
    MSD_TMU_FREQUENCY_MEASURE,
    MSD_TMU_PERIOD_MEASURE,
    MSD_TMU_PULSEWIDTH_MEASURE,
    MSD_TMU_DELAY_MEASURE,    
    MSD_TMU_RISETIME_MEASURE,
    MSD_TMU_FALLTIME_MEASURE,
    MSD_TMU_DIGITIZED_MEASURE,
    MSD_TMU_DUTYCYCLE_MEASURE
};

enum MSD_TMU_PINTYPE
{
    MSD_TMU_ARM_PIN,
    MSD_TMU_TEST_PIN,
    MSD_TMU_REFERENCE_PIN
};

enum MSD_TMU_MASTER
{
    MSD_TMU_MASTER0,
    MSD_TMU_MASTER2,
    MSD_TMU_MASTER2MX,
    MSD_TMU_MASTER4
};

enum MSD_TMU_DIGITIZE
{
    MSD_TMU_ABSOLUTE,
    MSD_TMU_RELATIVE
};

enum MSD_TMU_START_STOP_SELECT 
{ 
    MSD_TMU_ASTART_ASTOP,
    MSD_TMU_BSTART_ASTOP,
    MSD_TMU_ASTART_BSTOP,
    MSD_TMU_BSTART_BSTOP
};

enum MSD_TMU_FILTER 
{
    MSD_TMU_FILTER_NONE = 0,
    MSD_TMU_FILTER_100KHZ,
    MSD_TMU_FILTER_1MHZ,
    MSD_TMU_FILTER_10MHZ,
    MSD_TMU_FILTER_NOT_SPECIFIED
};
enum MSD_TMU_PATH 
{ 
    MSD_TMU_DIRECT_PATH = 0,
    MSD_TMU_INDIRECT_PATH,
    MSD_TMU_BUFFERED_PATH_25V,
    MSD_TMU_BUFFERED_PATH_100V,
    MSD_TMU_TIME_BUS_PATH,
    MSD_TMU_BUFFERED_PATH,
    MSD_TMU_DISCONNECTED_PATH
};

enum MSD_TMU_LEVEL_DAC  
{ 
    MSD_TMU_INPUT_A_START = 0,
    MSD_TMU_INPUT_A_START_HYST,
    MSD_TMU_INPUT_A_STOP,
    MSD_TMU_INPUT_A_STOP_HYST,
    MSD_TMU_INPUT_B_START /* = 0 */ ,
    MSD_TMU_INPUT_B_START_HYST,
    MSD_TMU_INPUT_B_STOP,
    MSD_TMU_INPUT_B_STOP_HYST,
    MSD_TMU_TRIGGER,
    MSD_TMU_TRIGGER_HYST,
    MSD_TMU_INVALID_DAC
};
enum MSD_TMU_CAL_POT_REG 
{ 
    MSD_TMU_WIPER_A,
    MSD_TMU_WIPER_B 
};
enum MSD_TMU_CAL_AC_TEST_RANGE 
{ 
    MSD_TMU_TEST_DISCONNECTED,
    MSD_TMU_TEST_LOW_VOLTAGE,
    MSD_TMU_TEST_HIGH_VOLTAGE,
    MSD_TMU_TEST_HIGH_CURRENT
};
enum MSD_TMU_CAL_INPUT_TYPE 
{ 
    START,
    STOP
};  //used in calibration  

enum MSD_TMU_MUX_SEL
{ 
    START_MUX,
    STOP_MUX,
	TRIG_MUX
}; 
//
// FX SYNC BUS enum
//
enum MSD_SYNCBUS_SRC
{
  MSD_SYNCBUS_VOH,   // COMPHI
  MSD_SYNCBUS_VOL,   // COMPLO
  MSD_SYNCBUS_PAT    // CONTROL PATGEN
};

enum MSD_SYNCBUS_SLOPE
{
    MSD_SYNCBUS_RISING,
    MSD_SYNCBUS_FALLING
};

enum MSD_SYNCBUS_FRONTEND
{
    MSD_SYNCBUS_PULSE,
    MSD_SYNCBUS_EDGE,
    MSD_SYNCBUS_LATCH
};

enum MSD_SYNCBUS_SYSCLK
{
    MSD_SYNCBUS_NOCLK,
    MSD_SYNCBUS_YESCLK
};

enum MSD_SYNCBUS_LINE
{
    MSD_SYNCBUS_CLOCK,
    MSD_SYNCBUS_TRIGGER
};

#endif // EVM_INCLUDE_H
