#ifndef CSC_DMD_API_H
#define CSC_DMD_API_H

#include <iostream>
#include <sstream>
#include "InstrumentWaveformDefs.h"
                     
#if defined(_MSC_VER)
#pragma warning( disable : 4091 )
#endif
                     
namespace CSC {
namespace DMD {

//##Documentation
//## Signal type enumeration.
//##ModelId=403F97960350
enum CSCSignalType { 
    //##Documentation
    //## Input signal type.
    SIGTYPE_IN = 0x1, 
    //##Documentation
    //## Output signal type.
    SIGTYPE_OUT = 0x2, 
    //##Documentation
    //## Bidirectional signal type.
    SIGTYPE_INOUT = 0x4,
    //##Documentation
    //## Supply signal type.
    SIGTYPE_SUPPLY = 0x8,
    //##Documentation
    //## Pseudo signal type.
    SIGTYPE_PSEUDO = 0x10,
    //##Documentation
    //## All signal types.
    SIGTYPE_ALL = SIGTYPE_IN |
                  SIGTYPE_OUT |
                  SIGTYPE_INOUT |
                  SIGTYPE_SUPPLY |
                  SIGTYPE_PSEUDO
};

#define SIG_TYPE_NAME(type, name) \
{ \
    switch (type) \
    { \
    case (SIGTYPE_IN): \
        name = "In"; \
        break; \
    case (SIGTYPE_OUT): \
        name = "Out"; \
        break; \
    case (SIGTYPE_INOUT): \
        name = "InOut"; \
        break; \
    case (SIGTYPE_SUPPLY): \
        name = "Supply"; \
        break; \
    case (SIGTYPE_PSEUDO): \
        name = "Pseudo"; \
        break; \
    default: \
        name = ""; \
        break; \
    } \
}

#define APGSIG_TYPE_NAME(type, name) \
{ \
    switch (type) \
    { \
    case (APGSIGTYPE_EMPTY): \
        name = "Empty"; \
        break; \
    case (APGSIGTYPE_NA): \
        name = "NA"; \
        break; \
    case (APGSIGTYPE_IN): \
        name = "In"; \
        break; \
    case (APGSIGTYPE_OUT): \
        name = "Out"; \
        break; \
    case (APGSIGTYPE_INOUT): \
        name = "InOut"; \
        break; \
    case (APGSIGTYPE_ADDR): \
        name = "Addr"; \
        break; \
    default: \
        name = ""; \
        break; \
    } \
}

//##Documentation
//## Signal scan type enumeration.
//##ModelId=3F45305100E4
enum CSCSignalScanType { 
    //##Documentation
    //## Not a scan signal.
    SCANUSE_NONE = 1,
    //##Documentation
    //## Input signal type.
    SCANUSE_IN, 
    //##Documentation
    //## Output signal type.
    SCANUSE_OUT,
    //##Documentation
    //## Master scan clock.
    SCANUSE_MCLOCK,
    //##Documentation
    //## Slave scan clock.
    SCANUSE_SCLOCK,
    SCANUSE_MAX // This member has to be always at the end.
};

//##ModelId=4075F7CA0208
enum CSCForceMode {
        IFVM,
        VFIM,
        IFIM,
        VFVM,
        RFIM,
        RFVM,
        MIXED,
        UNKNOWN_FORCEMODE
};

//##ModelId=4075F7CA035D
enum CSCSiteStatus{
        DISABLED,
        INACTIVE,
        ACTIVE,
        INVALID, 
        EOS_INACTIVE
};

//##ModelId=4075F7CA00C8
enum CSCBinType {
        SOFTBIN,
        HARDBIN
};


//##ModelId=4075F7CA0295
enum  CSCOutputMode {
        NONE
};


//##ModelId=4076026502A3
enum CSCControlFlags {
    OFF    =        0 , // OFF.
    FCPASS = (1 <<  0), // Functional test pass.
    FCFAIL = (1 <<  1), // Functional test fail
    DCPASS = (1 <<  2), // DC test pass.
    DCFAIL = (1 <<  3), // DC test fail
    DCMEAS = (1 <<  4), // DC measure.
    ACPASS = (1 <<  5), // AC test pass
    ACFAIL = (1 <<  6), // AC fail
    ACMEAS = (1 <<  7), // AC measure.
    VPASS  = (1 <<  8), // Variable test pass
    VFAIL  = (1 <<  9), // Variable test fail
    SOL    = (1 << 10), // Start of lot.
    SOM    = (1 << 11), // Start of map.
    SOT    = (1 << 12), // Start of test.
    EOT    = (1 << 13), // End of test.
    EOM    = (1 << 14), // End of map
    EOL    = (1 << 15), // End of lot
    CONTINUE = (1 << 16), // continue the program.
    STOP   = (1 << 17), // stop the test program.

    FCTEST  =  (FCPASS | FCFAIL),
    DCTEST  =  (DCPASS | DCFAIL),
    ACTEST  =  (ACPASS | ACFAIL),
    VTEST   =  (VPASS  | VFAIL),
    FAIL    =  (FCFAIL | DCFAIL | ACFAIL | VFAIL),
    PASS    =  (FCPASS | DCPASS | ACPASS | VPASS),
    MEAS    =  (ACMEAS | DCMEAS ),
    TESTS  = (FCTEST | DCTEST | ACTEST | ACMEAS | DCMEAS | VTEST),
    EVENTS = (SOL | SOM | SOT | EOT | EOM | EOL),
    ALL    = (TESTS | EVENTS),

    // flags only for pause
    PAUSE_TESTNAM = (1 << 18), // pause on test name
    PAUSE_TESTNUM = (1 << 19), //pause on test number
    PAUSE_KEY     = (1 << 20), // pause on pause key pressed.
    PAUSE_RESET   = (1 << 21), // pause on RESET pressed.
    PAUSE_FINISH  = (1 << 22), // pause on FINISH pressed
    PAUSE_APINAM  = (1 << 23)  // pause on API name.
};

enum CSCProfileModes {
	PROFILE_OFF     =       0,
	PROFILE_FLOWS   = (1 << 0),
	PROFILE_NODES   = (1 << 1),
	PROFILE_OBJECTS = (1 << 2),
	PROFILE_USER    = (1 << 3),
	PROFILE_ALL     = (PROFILE_FLOWS | PROFILE_NODES | PROFILE_OBJECTS | PROFILE_USER)
};

//##ModelId=4075F7CA0317
enum CSCRunStatus{
    READY,
    BUSY,
    ARMED,
    UNKNOWN_STATUS
};
enum CSCMatchStatus{
    MATCH = 0,
    NOMATCH = 1
};

//added here to implement DCLevels API
//##ModelId=4075F7CB0015
enum CSCVForceMode{
    FORCE_HI, 
    FORCE_LO, 
    FORCE_PATTERN, 
    FORCE_MIXED,
    FORCE_HOLD,
    UNKNOWN_VFORCEMODE,
    FORCE_OFF  // VIHH
};

//##ModelId=4075F7CA024E
enum CSCInitMode{
    INIT_HI,
    INIT_LOW, 
    UNKNOWN_INITMODE
};

//##ModelId=4075F7CA01AE
enum CSCDisplayMode {
    SCREEN_ON,
    SCREEN_OFF
} ;

//##ModelId=4075F7CA0186
enum CSCDPIN128TimingFormat {
    RZ,
    RO,
    NR, 
    UNKNOWN_FORMAT
};

// this is for variable test API. 
//##ModelId=400ED443038A
enum CSCTestType {
    TEST_V, 
    TEST_I, 
    TEST_T
};

// For pin pmu test type, it can be go/nogo or/and adc test.
//##ModelId=4075F7CA02F9
enum CSCPinPmuTestType {
    PINPMU_GONOGO = 0x00001,     // obsolete but keep it for backward compatible
    PINPMU_ADC = 0x00002,
    PINPMU_BOTH = PINPMU_GONOGO | PINPMU_ADC, 
    PINPMU_INDIVIDUAL = PINPMU_GONOGO, // INDIVIDUAL and GONOGO are the same
    PINPMU_GANGED = 0x00004
};


//##ModelId=4075F7CA0276
enum CSCMessageType {
    Message,
    Error,
    Warning
};

// Trigger conditions for capture memory
//##ModelId=4075FD5E00D8
enum CSCCaptureTrigCond {
    CAPTURE_CYCLECOUNTER,
    CAPTURE_URAMADDR,
    CAPTURE_LVMADDR,
    CAPTURE_SF, 
    CAPTURE_LVMCYCLECOUNTER
};

// Capture Modes
//##ModelId=4075FD5E00BC
enum CSCCaptureMode {
    CAPTURE_ALL,
    CAPTURE_FAILS,
    CAPTURE_TAGGED,
    CAPTURE_TAGGED_AND_FAILS
};

// Marco for iterating shared resource. User just include the two marcros
// in user program.

#define CSC_SERIAL_BLOCK_BEGIN  {\
		CSCSiteCtrlInterface *cscSiteCtrl = cscExec->Sites(); \
		std::vector <unsigned int> cscActiveSites;\
		std::vector <unsigned int> cscCurrentActiveSites;\
		cscSiteCtrl->getActive(cscActiveSites); \
		std::vector <unsigned int>::iterator cscIter, cscSiteEnd; \
        unsigned int cscTestNumber = cscExec->Test()->getCurrentNumber(); \
        cscSiteEnd = cscActiveSites.end(); \
		for ( cscIter = cscActiveSites.begin(); \
		    cscIter != cscSiteEnd; ++cscIter) { \
            if (cscActiveSites.size() > 1) { \
 		        cscSiteCtrl->selectActive(*cscIter); \
                cscExec->Test()->setCurrentNumber(cscTestNumber); \
            }
#define CSC_SERIAL_BLOCK_END   } \
        if (cscActiveSites.size() > 1) { \
        for (cscIter = cscActiveSites.begin(); cscIter != cscSiteEnd; ++cscIter) { \
            if (cscExec->Sites()->getStatus(*cscIter) != EOS_INACTIVE) { \
                 cscCurrentActiveSites.push_back(*cscIter); \
            } \
        } \
            cscSiteCtrl->setActive(cscCurrentActiveSites); \
        } \
        }

// Marco for iterating shared resource
// without changing the hardware qualified sites.
// This macro perform site loops only.
// User just include the two BEGIN/END marcros in user program.

#define CSC_SERIAL_SW_BLOCK_BEGIN  {\
		std::vector <unsigned int> cscActiveSites;\
        cscExec->Sites()->getActive(cscActiveSites);\
		std::vector <unsigned int>::iterator cscIter, cscSiteEnd; \
        unsigned int cscTestNumber = cscExec->Test()->getCurrentNumber(); \
        cscSiteEnd = cscActiveSites.end(); \
		for ( cscIter = cscActiveSites.begin(); \
		    cscIter != cscSiteEnd; ++cscIter) { \
            cscExec->Test()->setCurrentNumber(cscTestNumber);

#define CSC_SERIAL_SW_BLOCK_END   }\
        }

//added here to implement DCLevels API set/get drive mode
enum CSCDriveMode{
    DRIVE_VIHH, 
    DRIVE_HIZ, 
    UNKNOWN_DRIVEMODE
};

//##ModelId=4075F7CA0122
enum CSCConnectStatus {
    DISCONNECT,
    CONNECT,
    CONNECT_PATTERN,
    UNKNOWN_CONNECTSTATUS
};

//##ModelId=4075F7CA01EA
enum CSCDriverStatus {
    DRIVER_ENABLE,
    DRIVER_DISABLE,
    DRIVER_PATTERN,
    UNKNOWN_DRIVERSTATUS
};

//##ModelId=4075F7CA03DF
enum CSCVClampStatus {
    VCLAMP_ENABLE,
    VCLAMP_DISABLE
};

//##ModelId=4075F7CA00E6
enum CSCCmpStatus {
    CMP_ENABLE,
    CMP_DISABLE
};

//##ModelId=4075F7CA02D1
enum CSCPinPMUStatus {
    PINPMU_ON,
    PINPMU_OFF
};

//##ModelId=4075FD5E0164
enum CSCSearchMethod {
    BINARY,
    LINEAR
};

//##ModelId=4075FD5E01AA
enum CSCSearchType {
    GROUP,
    INDIVIDUAL
};

//##ModelId=4075FD5E0182
enum CSCSearchParams {
    SRCH_PERIOD,
    SRCH_TIME,
    SRCH_VIH,
    SRCH_VIL,
    SRCH_VIHH, 
    SRCH_VOL,
    SRCH_VOH,
    SRCH_VCLAMP_HI,
    SRCH_VCLAMP_LO,
    SRCH_DPS_VFORCE,
    SRCH_DPS_ILIMIT_HI,
    SRCH_DPS_ILIMIT_LO,
    SRCH_PPMU_VLIMIT_HI,
    SRCH_PPMU_VLIMIT_LO,
    SRCH_PPMU_ILIMIT_HI,
    SRCH_PPMU_ILIMIT_LO,
    SRCH_PPMU_VFORCE,
    SRCH_PPMU_IFORCE,
    SRCH_PPMU_VCLAMP_HI,
    SRCH_PPMU_VCLAMP_LO,
    SRCH_VIS_VFORCE,
    SRCH_VIS_IFORCE,
    SRCH_VIS_LIMIT_HI,
    SRCH_VIS_LIMIT_LO,
    SRCH_VIS_DELAY,
    SRCH_VIS_SAMPLES,
    SRCH_SPEC,
	SRCH_TEST_METHOD,
    SRCH_HDVI_VIS_VFORCE,
	SRCH_HDVI_VIS_VLIMIT_HI,
	SRCH_HDVI_VIS_VLIMIT_LO,
	SRCH_HDVI_VIS_VCLAMP_HI,
	SRCH_HDVI_VIS_VCLAMP_LO,
    SRCH_HDVI_VIS_IFORCE,
	SRCH_HDVI_VIS_ILIMIT_HI,
	SRCH_HDVI_VIS_ILIMIT_LO,
	SRCH_HDVI_VIS_ICLAMP_SRC,
	SRCH_HDVI_VIS_ICLAMP_SINK,
	SRCH_HDVI_VIS_FREQ,
	SRCH_HDVI_PAS_VFORCE,
	SRCH_HDVI_PAS_FREQ,

    SRCH_PARAM_UNKNOWN
};

//##ModelId=4075FD5E01C8
enum CSCShmooTestMethods {
	FUNC_TEST,
	PINPMU_TEST,
	DPS_TEST,
	DPS_MEAS,
	ADC_MEAS,
	USER_TEST, // user defined pass/fail test.
	USER_MEAS,  // user defined measure test.
	VIS_TEST,
	VIS_MEAS,
	HDVI_VIS_TEST,
	HDVI_VIS_MEAS,
	HDVI_PAS_TEST,
	HDVI_PAS_MEAS,
	TEST_OBJECT_TEST,
	TEST_OBJECT_MEAS
};
	
//##ModelId=40BF914F03B1
enum CSCTesterModes {
    TESTER_OFFLINE,
    TESTER_ONLINE,
    TESTER_SIMULATION
};

const double UNUSED_DOUBLE = 999999999.9;
const unsigned int UNUSED_LONG = 999999999;
const double INVALIDMEASVALUE = -9999.999; // if return this value, it indicates the measure result is out of given range.

//##ModelId=40DCDB17024A
enum CSCGateControl {
    GATE_NOCHANGE,
    GATE_ON,
    GATE_OFF,
    GATE_EXTERNAL,
    GATE_TIMER,
    GATE_EXTERNAL_INVERTED,
    GATE_TIMER_INVERTED
};

//##ModelId=40DCDB170291
enum CSCMeasMode {
    MEAS_VOLTAGE,
    MEAS_CURRENT,
    MEAS_DIFF_V,
    MEAS_BUS,
    MEAS_TEMP,
    MEAS_METER
};

//##ModelId=40DCDB17034F
enum CSCSlewRateSetting {
    SLEW_SLOW,
    SLEW_NORMAL,
    SLEW_FAST
};

//##ModelId=40DCDB170309
enum CSCCompensationSetting {
    COMP_VERY_SLOW,
    COMP_SLOW,
    COMP_NORMAL,
    COMP_FAST,
    COMP_VERY_FAST
};

//##ModelId=40DCDB170395
enum CSCTimerTrigger {
    TIMER_NOCHANGE,
    TIMER_SOFTWARE,
    TIMER_EXTERNAL,
    // extensions for VIS advanced features
    TIMER_RISING = TIMER_EXTERNAL,
    TIMER_FALLING,
    TIMER_ANY
};

//##ModelId=40DCDB1702D7
enum CSCSampleMode {
    SAMPLE_AVERAGE,
    SAMPLE_CAPTURE
};

//##Documentation
//## Signal type enumeration.
//##ModelId=414B76C602CD
enum CSCStopStatus 
{
    //##Documentation
    //## PG stopped because stop has been reached.
    SEQ_STOPONSTOP=0x1,
    //##Documentation
    //## PG stopped because fail occured.
    SEQ_STOPONFAIL=0x2,
    //##Documentation
    //## PG stopped because specified cycle has been reached.
    SEQ_STOPONCYCLE=0x4
};

// Compare state for the vector 
//##ModelId=418FC9670352
enum CSCCompareState
{
    //                     +---Lo bit
    //   strobe ----------+|+--------   Hi bit
    //                    |||
    CMPSTATE_H = 7,   //  111
    CMPSTATE_L = 4,   //  100
    CMPSTATE_V = 5,   //  101
    CMPSTATE_Z = 6,   //  110
    CMPSTATE_X = 0,   //  000
    CMPSTATE_UNKNOWN = 8
};


// Sequencer instruction flags
//##ModelId=41AF6A580173
enum CSCSeqInstrunctionFlags
{
    // No instructions specified
    SEQ_NONE = 0x0,
    // Halt bit instruction
    SEQ_HALT = 0x1,
    // Ignore bit instruction
    SEQ_IBIT = 0x2,
    // Compare bit instruction
    SEQ_CBIT = 0x4,
    // Strobe bit instruction
    SEQ_SBIT = 0x8
};

// Ignore mask status
//##ModelId=41AF6A580104
enum CSCMaskStatus
{
    // Ignore mask status set
    MASK_SET = 0x1,
    // Ignore mask status unset
    MASK_UNSET = 0x2
};

// spec value type define.
enum CSCSpecValueType
{
   SPEC_MIN,
   SPEC_MAX,
   SPEC_TYP,
   SPEC_MEAS,
   SPEC_USER_SEARCH_START,
   SPEC_USER_SEARCH_STOP,
   SPEC_USER_SEARCH_RESOLUTION,
   SPEC_USER_SEARCH_METHOD,
   SPEC_USER_SHMOO_START,
   SPEC_USER_SHMOO_STOP,
   SPEC_USER_SHMOO_RESOLUTION
};

#define SPEC_VALUE_TYPE_NAME(type, name) \
{ \
    switch (type) \
    { \
    case (SPEC_MIN): \
        name = "Min"; \
        break; \
    case (SPEC_MAX): \
        name = "Max"; \
        break; \
    case (SPEC_TYP): \
        name = "Typ"; \
        break; \
    case (SPEC_MEAS): \
        name = "Meas"; \
        break; \
    default: \
        name = ""; \
        break; \
    } \
}

// spec apply type
enum CSCApplyType 
{
    EVAL_NONE   = 0x1,
    EVAL_UPDATE = 0x2,
    EVAL_ALL    = 0x4,
    EVAL_FORCE  = 0x8 // this is for force update hardware.
                      // if this is off, compare with previous data,
                      // if the change is within delta, it will not update
                      // hardware. This is for performance consideration. 
};

enum CSCVISConns 
{         
    VIS_HI_FORCE,
    VIS_HI_SENSE,
    VIS_HI_GUARD,
    VIS_LO_FORCE,
    VIS_LO_SENSE,
    VIS_BUS_FORCE,
    VIS_BUS_SENSE,
    VIS_DIFF_CHAN_SHORT,
    VIS_KELVIN_LINK,
    VIS_KELVIN_CLAMP,
    VIS_MODULATION
};

enum CSCVISAlarms
{
    VIS_CURRENT_CLAMP = 0x1,
    VIS_VOLTAGE_CLAMP = 0x2,
    VIS_TEMPERATURE_ALARM = 0x4,
    VIS_ADC_OVERFLOW = 0x0008,
    VIS_ADC_UNDERFLOW = 0x0010
};

enum CSCDCMMode 
{
    DCM_SW, 
    DCM_HW
};

typedef struct
{
  unsigned int data;
  union {
    unsigned int raw;
    struct {
      unsigned short column; // Lower half of 'raw'
      unsigned short row;    // Upper half of 'raw'
    };
  } context;
} CSCAPGFailRecord;

enum CSCPriority
{
    PRIORITY_HIGH,
    PRIORITY_NORMAL
};

enum CSCBinMode
{
    BIN_FIRST,
    BIN_LAST
};

enum CSCDIBUChannelType {
    DIBU_RES_UNKNOWN = 0,    // do not change this. It has to be 0
    DIBU_HAS_NO_RESOURCE,    // the signal does not have a resource assoicated with it
    DIBU_MIXED_RESOURCE,     // the signal group has more than one type of resource in it

    DIBU_CBIT,
    DIBU_SUPPLY,
    DIBU_DIBSENSE,
    DIBU_CALBUS,
    DIBU_GPIO,
    DIBU_IDPROM_I2C,
    DIBU_USER_I2C,
    DIBU_SPI
};

enum CSCDIBStatus
{
    DIB_PRESENT,
    DIB_ABSENT
};

enum CSCSupplyStatus
{
    SUPPLY_ON,
    SUPPLY_OFF
};

enum CSCSupplyMode
{
    AUTO_OFF,
    KEEP_ON 
};

enum CSCTMSStatus
{
    TMS_BUSY = 0x1,
    TMS_OVERFLOW = 0x2,
    TMS_MEASURING = 0x4
};
enum CSCLDICompMode
{
	LDI_DYNAMIC,
	LDI_STATIC
};


//##Documentation
//## APG signal type enumeration.
enum CSCAPGSignalType
{
    //##Documentation
    //## Not specified
    APGSIGTYPE_EMPTY = 0x100,
    //##Documentation
    //## Not applicable, don't program
    APGSIGTYPE_NA = 0x200,
    //##Documentation
    //## Input signal.
    APGSIGTYPE_IN = 0x400,
    //##Documentation
    //## Output signal.
    APGSIGTYPE_OUT = 0x800,
    //##Documentation
    //## Bidirectional signal.
    APGSIGTYPE_INOUT = 0x1000,
    //##Documentation
    //## Address pin.
    APGSIGTYPE_ADDR = 0x2000,
    //##Documentation
    //## All signal types.
    APGSIGTYPE_ALL = APGSIGTYPE_EMPTY |
                     APGSIGTYPE_NA |
                     APGSIGTYPE_IN |
                     APGSIGTYPE_OUT |
                     APGSIGTYPE_INOUT |
                     APGSIGTYPE_ADDR
};

//##Documentation
//## APG resource ID enumeration
enum CSCAPGResourceID
{
    //##Documentation
    //## Counter X segment (starts at 0)
    X0, X1, X2, X3, X4, X5, X6, X7, X8, X9, X10, X11, X12, X13, X14, X15,
    //##Documentation
    //## Counter Y segment (starts at 16)
    Y0, Y1, Y2, Y3, Y4, Y5, Y6, Y7, Y8, Y9, Y10, Y11, Y12, Y13, Y14, Y15,
    //##Documentation
    //## Counter Z segment (starts at 32)
    Z0, Z1, Z2, Z3, Z4, Z5, Z6, Z7,
    //##Documentation
    //## Data Pins
    DataPinsBase = 64,
    D0  = DataPinsBase,
          D1,   D2,   D3,   D4,   D5,   D6,   D7,   D8,   D9,
    D10,  D11,  D12,  D13,  D14,  D15,  D16,  D17,  D18,  D19,
    D20,  D21,  D22,  D23,  D24,  D25,  D26,  D27,  D28,  D29,
    D30,  D31,  D32,  D33,  D34,  D35,
    //##Documentation
    //## Output Pins 
    OutputPinsBase = 128,
    O0  = OutputPinsBase,
          O1,   O2,   O3,   O4,   O5,   O6,   O7,   O8,   O9,
    O10,  O11,  O12,  O13,  O14,  O15,  O16,  O17,  O18,  O19,
    O20,  O21,  O22,  O23,  O24,  O25,  O26,  O27,  O28,  O29,
    O30,  O31,  O32,  O33,  O34,  O35,
    //##Documentation
    //## I/O Pins
    IOPinsBase    = 256,
    IO0 = IOPinsBase,
          IO1,  IO2,  IO3,  IO4,  IO5,  IO6,  IO7,  IO8,  IO9,
    IO10, IO11, IO12, IO13, IO14, IO15, IO16, IO17, IO18, IO19,
    IO20, IO21, IO22, IO23, IO24, IO25, IO26, IO27, IO28, IO29,
    IO30, IO31, IO32, IO33, IO34, IO35
};

#define APG_RES_NAME(res, name) \
{ \
   std::ostringstream os ;\
    if ( res < CSC::DMD::Y0 )  os <<"X"<< static_cast<unsigned int>(res); \
    else if ( res < CSC::DMD::Z0) os << "Y" << (res - CSC::DMD::Y0); \
    else if ( res < CSC::DMD::D0) os << "Z" << (res - CSC::DMD::Z0); \
    else if ( res < CSC::DMD::O0) os << "D" << (res - CSC::DMD::D0); \
    else if ( res < CSC::DMD::IO0) os << "O" << (res - CSC::DMD::O0); \
    else os << "IO" << (res - CSC::DMD::IO0); \
    name = os.str(); \
} 

//The options that user can choose for writing the History RAM
//content to file
enum CSCHistRAMWriteOption {
  RESERVED
};

} // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCDMSArmStatus
        // 
        // ABSTRACT
        // 
        //   Defines the arming status.
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the arming status
        // for the DMSI Instruments. The values that may be are:
        // DMS_DISARMED
        // DMS_ARMED
        //##ModelId=426FD9610254
        enum CSCDMSArmStatus { 
            // The instrument is DMS_DISARMED:
            // 1) Either the Arm() method has not been called
            // - OR -
            // 2) The instrument was armed and a trigger event has occured.
            DMS_DISARMED, 
            // The instrument is DMS_ARMED:
            // 1) The Arm() method has been called
            // 2) The instrument is setup for a trigger.
            // 3) The instrument is now waiting for trigger event.
            DMS_ARMED };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   CSCDMSTriggerInput
// 
// ABSTRACT
// 
//   Defines the trigger input selections
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// input trigger. The values that can be set are: 
// a) DMS_FUNC_START_TRIGGER_IN
// b) DMS_DM0_TRIGGER_IN
// c) DMS_DM1_TRIGGER_IN
// d) DMS_DM2_TRIGGER_IN
// e) DMS_DM3_TRIGGER_IN
// f) DMS_BP0_TRIGGER_IN
// g) DMS_BP1_TRIGGER_IN
// h) DMS_BP2_TRIGGER_IN
// i) DMS_BP3_TRIGGER_IN
// j) DMS_BP4_TRIGGER_IN
// k) DMS_BP5_TRIGGER_IN
// l) DMS_BP6_TRIGGER_IN
// m) DMS_BP7_TRIGGER_IN
// n) DMS_UP0_TRIGGER_IN
// o) DMS_UP1_TRIGGER_IN
// p) DMS_UP2_TRIGGER_IN
// q) DMS_UP3_TRIGGER_IN
// r) DMS_UP4_TRIGGER_IN
// s) DMS_UP5_TRIGGER_IN
// t) DMS_UP6_TRIGGER_IN
// u) DMS_UP7_TRIGGER_IN
//##ModelId=4270FC3003C3
        enum CSCDMSTriggerInput { 
            // Input trigger is set to F_START line from the backplane
            DMS_FUNC_START_TRIGGER_IN, 
	    // Input trigger is set to digitizer module 0
	    DMS_DM0_TRIGGER_IN, 
            // Input trigger is set to digitizer module 1
            DMS_DM1_TRIGGER_IN, 
            // Input trigger is set to digitizer module 2
            DMS_DM2_TRIGGER_IN, 
            // Input trigger is set to digitizer module 3
            DMS_DM3_TRIGGER_IN, 
	    // Input trigger is set to backplane trigger 0
	    DMS_BP0_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 1
            DMS_BP1_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 2
            DMS_BP2_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 3
            DMS_BP3_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 4
            DMS_BP4_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 5
            DMS_BP5_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 6
            DMS_BP6_TRIGGER_IN, 
            // Input trigger is set to backplane trigger 7
            DMS_BP7_TRIGGER_IN, 
	    // Input trigger is set to utility pin trigger 0
	    DMS_UP0_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 1
            DMS_UP1_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 2
            DMS_UP2_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 3
            DMS_UP3_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 4
            DMS_UP4_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 5
            DMS_UP5_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 6
            DMS_UP6_TRIGGER_IN, 
            // Input trigger is set to utility pin trigger 7
            DMS_UP7_TRIGGER_IN 
            };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCPolarity
        // 
        // ABSTRACT
        // 
        //   Defines the internal or external instrument signal polarity
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current
        // instrument signal polarity selection that can be:
        // POSITIVE
        // NEGATIVE
        //##ModelId=4270FE1000E4
        enum CSCPolarity { 
            // Internal or external instrument signal polarity selection
            // Positive
            POSITIVE, 
            // Internal or external instrument signal polarity selection
            // negative.
            NEGATIVE };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   CSCDMSTriggerOutput
// 
// ABSTRACT
// 
//   Defines the trigger output selections
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// output trigger. The values that can be set are: 
// a) DMS_BP0_TRIGGER_OUT
// b) DMS_BP1_TRIGGER_OUT
// c) DMS_BP2_TRIGGER_OUT
// d) DMS_BP3_TRIGGER_OUT
// e) DMS_BP4_TRIGGER_OUT
// f) DMS_BP5_TRIGGER_OUT
// g) DMS_BP6_TRIGGER_OUT
// h) DMS_BP7_TRIGGER_OUT
// i) DMS_DISCONNECT_TRIGGER_OUT
//##ModelId=430B63A50226
        enum CSCDMSTriggerOutput { 
            // Backplane triggers are disconnected.
            DMS_DISCONNECT_TRIGGER_OUT, 
	    // Input trigger is set to backplane trigger 0
	    DMS_BP0_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 1
            DMS_BP1_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 2
            DMS_BP2_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 3
            DMS_BP3_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 4
            DMS_BP4_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 5
            DMS_BP5_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 6
            DMS_BP6_TRIGGER_OUT, 
            // Input trigger is set to backplane trigger 7
            DMS_BP7_TRIGGER_OUT 
            };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   CSCDMSConnectionState
// 
// ABSTRACT
// 
//   Defines the connections for the Analog Waveform Generator (AWG)
// 
// DESCRIPTION
//   This class defines an enumeration to represent the selections for
// connections. The values that can be set are: 
// 1) TO_DMS_INSTRUMENT - connects/disconnects the I/O  pin identified by the
// Signal Id to the output of the Analog Waveform Generator or to input of the
// Digitizer.
// 2) TO_DMS_PMU - connects/disconnects the I/O specified by the Signal Id to
// the PMU. 
// 3) TO_DMS_DVM - connects/disconnects the I/O specified by the Signal Id to
// the DVM. NOTE: Plus is the even pins (0,2,4,6) and Minus is the odd pins
// (1,3,5,7).
// 4) TO_DMS_UPIN - connects the utility pin to the dut. 
// 5) TO_DMS_ALL - This connects/disconnects the I/O or Utility pin specified
// by the Signal Id to both the Instrument, DVM and the PMU.
// 
// Items 1, 2 and 3 are valid only when the Signal Id is for an I/O pin. Item 4
// is valid only when the Signal Id is for a utility pin. Item 5 takes into
// consideration the Signal Id when processing all connections.
//##ModelId=435407F900D9
        enum CSCDMSConnectionState { 
            // Connect the signal to the analog waveform generator output.
            TO_DMS_INSTRUMENT = 0x01, 
            // Connect the signal to the PMU input.
            TO_DMS_PMU = 0x02, 
            // Connect the signal to the DVM. 
            // NOTE: Plus is the even pins (0,2,4,6) and Minus is the odd pins
            // (1,3,5,7).
            TO_DMS_DVM = 0x04, 
            // Connect the UPIN to the DUT.
            TO_DMS_UPIN = 0x08, 
            // Connect the signal to all possible selections on the target
            // instrument.
            TO_DMS_ALL = TO_DMS_INSTRUMENT | TO_DMS_PMU | TO_DMS_DVM | TO_DMS_UPIN };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCChannelConfiguration
        // 
        // ABSTRACT
        // 
        //   Defines the output mode selections.
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selection for the channel configuration. The output mode can be one
        // of the following:
        // GROUND = Grounded input (not available with all interfaces)
        // SINGLE_ENDED = single-ended
        // DIFFERENTIAL = differential
        // SINGLE_ENDED_PLUS = Single-ended plus (positive) input (not
        // available with all interfaces)
        // SINGLE_ENDED_MINUS = Single-ended minus (negative) input (not
        // available with all interfaces)
        //##ModelId=43581505006E
        enum CSCChannelConfiguration { 
            // The channel configuration is Grounded (not available with all
            // interfaces)
            GROUND, 
            // The channel configuration is differential
            DIFFERENTIAL, 
            // The channel configuration is single-ended
            SINGLE_ENDED, 
            // The channel configuration is Single-ended plus (positive) input
            // (not available with all interfaces)
            SINGLE_ENDED_PLUS, 
            // The channel configuration is Single-ended minus (negative) input
            // (not available with all interfaces)
            SINGLE_ENDED_MINUS };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCOptimization
        // 
        // ABSTRACT
        // 
        //   Defines the Signal Path Selections
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selected performance optimization. The values that can be set are:
        // a) OPTIMIZE_FOR_NOISE
        // b) OPTIMIZE_FOR_DISTORTION
        //##ModelId=43557D1503D6
        enum CSCOptimization { 
            // Select the performance optimization for noise.
            OPTIMIZE_FOR_NOISE, 
            // Select performance optimization for distortion.
            OPTIMIZE_FOR_DISTORTION };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCSignalPath
        // 
        // ABSTRACT
        // 
        //   Defines the Signal Path Selections
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selected signal path. The values that can be set are: 
        // LOW_FREQUENCY
        // HIGH_FREQUENCY
        //##ModelId=435551BC0236
        enum CSCSignalPath { 
            // Low Frequency Signal path select.
            LOW_FREQUENCY, 
            // High Frequency Signal path select.
            HIGH_FREQUENCY };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCTimeoutStatus
        // 
        // ABSTRACT
        // 
        //   Defines the waiting for sampling data
        // 
        // DESCRIPTION
        //   This class defines an enumeration to represent the current timeout
        // status for an event. The values that can be set are: 
        // NOTIMEOUT
        // TIMEOUT
        //##ModelId=42D40D1301CE
        enum CSCTimeoutStatus { 
            // Timeout expired prior to completion of event.
            TIMEOUT, 
            // Timeout conditions has not occured.
            NOTIMEOUT };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   CSCDIGLowFreqFilter
// 
// ABSTRACT
// 
//   Defines the Low Frequency Low Pass filter states
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// Low Pass filter state. The values that can be set are: 
// DIG_LF_BYPASS
// DIG_LF_LOWPASS_63K
// DIG_LF_LOWPASS_250K
//##ModelId=427A48D90064
        enum CSCDIGLowFreqFilter {
    // Low Frequency path input filter = no filter 
    DIG_LF_BYPASS, 
    // Low Frequency path input filter = 63 kHz
    // 
    DIG_LF_LOWPASS_63K, 
    // Low Frequency path input filter = 250 kHz 
    // 
    DIG_LF_LOWPASS_250K};

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   LfInputTermination
// 
// ABSTRACT
// 
//   Defines the Low Frequency input termination selections.
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// Low Frequency input termination selections. The values that can be set are:
// DIG_LF_TERMINATION_600
// DIG_LF_TERMINATION_HIZ
//##ModelId=427A4A28008B
        enum CSCDIGLowFreqTermination {
    // Low frequency path input termination = 600 ohm
    DIG_LF_TERMINATION_600, 
    // Low frequency path input termination = high impedance termination.
    DIG_LF_TERMINATION_HIZ};

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   HfInputTermination
// 
// ABSTRACT
// 
//   Defines the High Frequency input termination selection choices.
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// High Frequency input termination selection choices which are either 50 ohms
// or 500 ohms:
// DIG_HF_TERMINATION_50
// DIG_HF_TERMINATION_500
//##ModelId=427A4DDF019B
        enum CSCDIGHighFreqTermination {
    // High Frequency input termination is set to 50 ohms.
    DIG_HF_TERMINATION_50, 
    // High Frequency input termination is set to 500 ohms
    DIG_HF_TERMINATION_500,
	// ...
	DIG_HF_TERMINATION_HIZ
	
	};

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
// 
//   CSCDIGHighFreqFilter
// 
// ABSTRACT
// 
//   Defines the High Frequency Low Pass filter states
// 
// DESCRIPTION
//   This class defines a enumeration to represent the current user selected
// Low Pass filter state. The values that can be set are: 
// DIG_HF_BYPASS
// DIG_HF_LOWPASS_20M
// DIG_HF_LOWPASS_63M
//##ModelId=427A4F4601D0
        enum CSCDIGHighFreqFilter {
    // High Frequency path low pass filter is set to no filter
    DIG_HF_BYPASS, 
    // High Frequency path low pass filter is set to 20 MHz
    DIG_HF_LOWPASS_20M, 
    // High Frequency path low pass filter is set to 63 MHz 
    DIG_HF_LOWPASS_63M};

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCDIGCaptureSetups
        // 
        // ABSTRACT
        // 
        //   Defines the predefined user capture setups.
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the Setup Modes for
        // the Digitizer. The values that can be set are: 
        // DIG_CAPTURE_LF_39k
        // DIG_CAPTURE_LF_78k
        // DIG_CAPTURE_LF_156k
        // DIG_CAPTURE_LF_312k
        // DIG_CAPTURE_LF_625k
        // DIG_CAPTURE_LF_1p25M
        // DIG_CAPTURE_LF_39k_Notch
        // DIG_CAPTURE_LF_78k_Notch
        // DIG_CAPTURE_LF_156k_Notch
        // DIG_CAPTURE_HF_HR_1p2M
        // DIG_CAPTURE_HF_1p5M
        // DIG_CAPTURE_HF_3p1M
        // DIG_CAPTURE_HF_6p25M
        // DIG_CAPTURE_HF_12p5M
        // DIG_CAPTURE_HF_20M
        // DIG_CAPTURE_HF_20M_1X
        // DIG_CAPTURE_HF_ETS_A
        // DIG_CAPTURE_HF_ETS_B
        //##ModelId=426FCA5901B3
        enum CSCDIGCaptureSetups { 
            // None of the settings are matched to a known mode.
            DIG_CAPTURE_UNKNOWN = -1, 
            // LF path with 62.5 kHz analog filter and 32X filter decimation
            DIG_CAPTURE_LF_39k = 0, 
            // LF path with 250 kHz analog filter and 16X filter decimation
            DIG_CAPTURE_LF_78k, 
            // LF path with 250 kHz analog filter and 8X decimation
            DIG_CAPTURE_LF_156k, 
            // LF_312.5k - LF path with Full Bandwidth and 4X decimation
            DIG_CAPTURE_LF_312k, 
            // LF path with Full Bandwidth and 2X decimation
            DIG_CAPTURE_LF_625k, 
            // LF path with Full Bandwidth and no decimation
            DIG_CAPTURE_LF_1p25M, 
            // HF-to-HR Crossover path from HF input to HR converter with 20
            // MHz HF analog filter and no decimation
            DIG_CAPTURE_HF_HR_1p2M, 
            // HF path with 20 MHz analog filter and 32X decimation
            DIG_CAPTURE_HF_1p5M, 
            // HF path with 20 MHz analog filter and 16X decimation
            DIG_CAPTURE_HF_3p1M, 
            // HF path with 20 MHz analog filter and 8X decimation
            DIG_CAPTURE_HF_6p25M, 
            // HF path with 20 MHz analog filter and 4X decimation
            DIG_CAPTURE_HF_12p5M, 
            // HF path with 20 MHz analog filter and 2X decimation
            DIG_CAPTURE_HF_20M, 
            // HF path with 20 MHz analog filter and 1X decimation. This
            // provides the same signal bandwidth of HF_20M, but gives the user
            // access to the full sampling rate of the HFADC.
            DIG_CAPTURE_HF_20M_1X, 
            // 62.5 MHz analog filter and unfiltered decimation by N
            DIG_CAPTURE_HF_ETS_A, 
            // Full bandwidth (200-240 MHz) and unfiltered decimation by N
            DIG_CAPTURE_HF_ETS_B, 
            // LF path with 62.5 kHz analog filter and notch filter
            DIG_CAPTURE_LF_39k_Notch, 
            // LF path with 250 kHz analog filter and notch filter
            DIG_CAPTURE_LF_78k_Notch, 
            // LF path with 250 kHz analog filter and notch filter
            DIG_CAPTURE_LF_156k_Notch, 
            // Last entry in list to indicate how many modes there are.
            DIG_CAPTURE_HF_MAX };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCDIGConverterSelection
        // 
        // ABSTRACT
        // 
        //   Defines the converter controls.
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the Converter setup
        // controls for the Digitizer. The values that can be set are:
        // DIG_HIGH_SPEED_CONVERTER = High Speed
        // DIG_HIGH_RESOLUTION_CONVERTER = High Resolution
        // 
        //##ModelId=4271053C0132
        enum CSCDIGConverterSelection { 
            // High Speed
            DIG_HIGH_SPEED_CONVERTER, 
            // High Resolution
            DIG_HIGH_RESOLUTION_CONVERTER };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCAWGLowFreqFilter
        // 
        // ABSTRACT
        // 
        //   Defines the Low Frequency Pass filter
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selected low frequency path filter. The values that can be set are:
        // AWG_LF_BYPASS
        // AWG_LF_BANDPASS_1KHZ
        // AWG_LF_LOWPASS_2KHZ
        // AWG_LF_LOWPASS_20KHZ
        // AWG_LF_LOWPASS_200KHZ
        //##ModelId=435807D400C6
        enum CSCAWGLowFreqFilter { 
            // Low Frequency path Bypass
            AWG_LF_BYPASS, 
            // Low Frequency path 1 kHz Band Pass Filter
            AWG_LF_BANDPASS_1KHZ, 
            // Low Frequency path 2 kHz Low Pass Filter
            AWG_LF_LOWPASS_2KHZ, 
            // Low Frequency path 20 kHz Low Pass Filter
            AWG_LF_LOWPASS_20KHZ, 
            // Low Frequency path 200 kHz Low Pass Filter
            AWG_LF_LOWPASS_200KHZ };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCAWGHighFreqFilter
        // 
        // ABSTRACT
        // 
        //   Defines the High Frequency filter selections
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selected high frequency path filter. The values that may be are:
        // AWG_HF_BYPASS
        // AWG_HF_LOWPASS_2MHZ
        // AWG_HF_LOWPASS_6p3MHZ
        // AWG_HF_LOWPASS_20MHZ
        // AWG_HF_LOWPASS_63MHZ
        //##ModelId=435810C800BD
        enum CSCAWGHighFreqFilter { 
            // High Frequency path filter bypassed
            AWG_HF_BYPASS, 
            // High Frequency path 2 MHz Band Pass Filter
            AWG_HF_LOWPASS_2MHZ, 
            // High Frequency path 6.3 MHz Low Pass Filter
            AWG_HF_LOWPASS_6p3MHZ, 
            // High Frequency path 20 MHz Low Pass Filter
            AWG_HF_LOWPASS_20MHZ, 
            // High Frequency path 63MHz Low Pass Filter
            AWG_HF_LOWPASS_63MHZ };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCAWGSourceSelection
        // 
        // ABSTRACT
        // 
        //   Defines the Waveform Source Selections
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent the current user
        // selected waveform source. The values that can be set are:
        // AWG_WAVEFORM_MEMORY - Select the Waveform defined it Waveform Memory
        // for Waveform Generation.
        // AWG_RAMP_GENERATOR - Select the Ramp Generator for Waveform
        // Generation.
        // AWG_SINE_GENERATOR - Select DDS for Waveform Generation.
        //##ModelId=43590D2003D7
        enum CSCAWGSourceSelection { 
            // Select the Waveform defined it Waveform Memory for Waveform
            // Generation.
            AWG_WAVEFORM_MEMORY, 
            // Select the Ramp Generator for Waveform Generation.
            AWG_RAMP_GENERATOR, 
            // Select DDS for Waveform Generation.
            AWG_SINE_GENERATOR };

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // TYPEDEF
        // 
        //   CSCAWGWaveformId
        // 
        // ABSTRACT
        // 
        //   Defines a Waveform Identification .
        // 
        // DESCRIPTION
        // This describes the type for an AWG Waveform ID handle. This handle
        // has an association with an internal class container of waveform
        // information. This is the waveform handle identifier that is returned
        // from the CSCAWGWaveformCtrlInterface::loadWaveform() operation.
        //##ModelId=435E989A02D9
        typedef InstrumentWaveformDefs::WaveformId CSCAWGWaveformId;

	// Manually added declaration for a variable that defines a value for
	// an invalid waveform identifier...
	static const CSCAWGWaveformId InvalidWaveformId = (
	    InstrumentWaveformDefs::InvalidWaveformId
	);

    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {
        //##Documentation
        //## Enumeration of event types.
        enum CSCEventType
        {
            //  VIS16 sources
            EVTTYPE_VIS16_COMP_V_HI,
            EVTTYPE_VIS16_COMP_V_LO,
            EVTTYPE_VIS16_COMP_V_HYST,
            EVTTYPE_VIS16_COMP_I_HI,
            EVTTYPE_VIS16_COMP_I_LO,
            EVTTYPE_VIS16_COMP_I_HYST,
            //  VIS16 destinations
            EVTTYPE_VIS16_OGT_HI,
            EVTTYPE_VIS16_OGT_LO,
            EVTTYPE_VIS16_V_GATE,
            EVTTYPE_VIS16_I_GATE,
            EVTTYPE_VIS16_M_GATE,
            EVTTYPE_VIS16_GENERATOR,
            EVTTYPE_VIS16_STEP_TRIG,
            EVTTYPE_VIS16_ADC_TRIG,
            EVTTYPE_VIS16_TMU_START,
            EVTTYPE_VIS16_TMU_STOP,
            EVTTYPE_VIS16_TMU_ARM,
            EVTTYPE_VIS16_LOOP_CTRL,
            //  Multiwave sources
            EVTTYPE_MW_COMP1_DIG_HI,
            EVTTYPE_MW_COMP1_DIG_LO,
            EVTTYPE_MW_COMP1_DIG_HYST,
            EVTTYPE_MW_SYNC_OUT0,
            EVTTYPE_MW_SYNC_OUT1,
            EVTTYPE_MW_SYNC_OUT2,
            EVTTYPE_MW_SYNC_OUT3,
            //  Multiwave destinations
            EVTTYPE_MW_DIG_TRIG,
            EVTTYPE_MW_AWG_TRIG,
            EVTTYPE_MW_AWG_START,
            EVTTYPE_MW_AWG_STOP,
            EVTTYPE_MW_PMU_TRIG,
            EVTTYPE_MW_DIG_START,
            EVTTYPE_MW_COMP2_DIG_HI,
            EVTTYPE_MW_COMP2_DIG_LO,	
            EVTTYPE_MW_COMP2_DIG_HYST,
            // AWG_ARM
            // ADC_ARM
            EVTTYPE_MW_LOOP_CTRL,
            //  DPIN96 sources
            EVTTYPE_DPIN96_PTRIG,
            EVTTYPE_DPIN96_FTRIG,
            EVTTYPE_DPIN96_GFTRIG,
            EVTTYPE_DPIN96_COMP_HI,
            EVTTYPE_DPIN96_SYNC_OUT0,
            EVTTYPE_DPIN96_SYNC_OUT1,
            EVTTYPE_DPIN96_SYNC_OUT2,
            EVTTYPE_DPIN96_SYNC_OUT3,
            EVTTYPE_DPIN96_SYNC_OUT4,
            EVTTYPE_DPIN96_SYNC_OUT5,
            EVTTYPE_DPIN96_SYNC_OUT6,
            EVTTYPE_DPIN96_SYNC_OUT7,
            EVTTYPE_DPIN96_TRIG_OUT0,
            EVTTYPE_DPIN96_TRIG_OUT1,
            EVTTYPE_DPIN96_TRIG_OUT2,
            EVTTYPE_DPIN96_TRIG_OUT3,
            EVTTYPE_DPIN96_TRIG_OUT4,
            EVTTYPE_DPIN96_TRIG_OUT5,
            EVTTYPE_DPIN96_TRIG_OUT6,
            EVTTYPE_DPIN96_TRIG_OUT7,
            //  DPIN96 destinations
            EVTTYPE_DPIN96_TMU_IN,
            EVTTYPE_DPIN96_TMU_ARM,
            EVTTYPE_DPIN96_SYNC_IN0,
            EVTTYPE_DPIN96_SYNC_IN1,
            EVTTYPE_DPIN96_SYNC_IN2,
            EVTTYPE_DPIN96_SYNC_IN3,
            EVTTYPE_DPIN96_SYNC_IN4,
            EVTTYPE_DPIN96_SYNC_IN5,
            EVTTYPE_DPIN96_SYNC_IN6,
            EVTTYPE_DPIN96_SYNC_IN7,
            //  DIBU sources
            EVTTYPE_SYS_TRIG_SRC0,
            EVTTYPE_SYS_TRIG_SRC1,
            EVTTYPE_SYS_TRIG_SRC2,
            EVTTYPE_SYS_TRIG_SRC3,
            EVTTYPE_SYS_TRIG_SRC4,
            EVTTYPE_SYS_TRIG_SRC5,
            EVTTYPE_SYS_TRIG_SRC6,
            EVTTYPE_SYS_TRIG_SRC7,
            EVTTYPE_SYS_TRIG_SRC8,
            EVTTYPE_SYS_TRIG_SRC9,
            //  DIBU destinations
            EVTTYPE_SYS_TRIG_MON0,
            EVTTYPE_SYS_TRIG_MON1,
            EVTTYPE_SYS_TRIG_MON2,
            EVTTYPE_SYS_TRIG_MON3,
            EVTTYPE_SYS_TRIG_MON4,
            EVTTYPE_SYS_TRIG_MON5,
            EVTTYPE_SYS_TRIG_MON6,
            EVTTYPE_SYS_TRIG_MON7,
            EVTTYPE_SYS_TRIG_MON8,
            EVTTYPE_SYS_TRIG_MON9,
            // HDVI Destinations
            EVTTYPE_HDVI_VIS_ADC_TRIG,
            EVTTYPE_HDVI_VIS_STEP_TRIG_INC,
            EVTTYPE_HDVI_VIS_STEP_TRIG_DEC,
            EVTTYPE_HDVI_PAS_TRIG,
            //  last element identifies number of event types
            ET_COUNT,

            // Generic aliases
            //  VIS sources
            EVTTYPE_COMP_V_HI = EVTTYPE_VIS16_COMP_V_HI,
            EVTTYPE_COMP_V_LO = EVTTYPE_VIS16_COMP_V_LO,
            EVTTYPE_COMP_V_HYST = EVTTYPE_VIS16_COMP_V_HYST,
            EVTTYPE_COMP_I_HI = EVTTYPE_VIS16_COMP_I_HI,
            EVTTYPE_COMP_I_LO = EVTTYPE_VIS16_COMP_I_LO,
            EVTTYPE_COMP_I_HYST = EVTTYPE_VIS16_COMP_I_HYST,
            //  VIS destinations
            EVTTYPE_OGT_HI = EVTTYPE_VIS16_OGT_HI,
            EVTTYPE_OGT_LO = EVTTYPE_VIS16_OGT_LO,
            EVTTYPE_V_GATE = EVTTYPE_VIS16_V_GATE,
            EVTTYPE_I_GATE = EVTTYPE_VIS16_I_GATE,
            EVTTYPE_M_GATE = EVTTYPE_VIS16_M_GATE,
            EVTTYPE_GENERATOR = EVTTYPE_VIS16_GENERATOR,
            EVTTYPE_STEP_TRIG = EVTTYPE_VIS16_STEP_TRIG,
            EVTTYPE_ADC_TRIG = EVTTYPE_VIS16_ADC_TRIG,
            EVTTYPE_TMU_START = EVTTYPE_VIS16_TMU_START,
            EVTTYPE_TMU_STOP = EVTTYPE_VIS16_TMU_STOP,
            EVTTYPE_TMU_ARM = EVTTYPE_VIS16_TMU_ARM,
            EVTTYPE_LOOP_CTRL = EVTTYPE_VIS16_LOOP_CTRL,
            //  Multiwave sources
            EVTTYPE_COMP1_DIG_HI = EVTTYPE_MW_COMP1_DIG_HI,
            EVTTYPE_COMP1_DIG_LO = EVTTYPE_MW_COMP1_DIG_LO,
            EVTTYPE_COMP1_DIG_HYST = EVTTYPE_MW_COMP1_DIG_HYST,
            EVTTYPE_SYNC_OUT0 = EVTTYPE_MW_SYNC_OUT0,
            EVTTYPE_SYNC_OUT1 = EVTTYPE_MW_SYNC_OUT1,
            EVTTYPE_SYNC_OUT2 = EVTTYPE_MW_SYNC_OUT2,
            EVTTYPE_SYNC_OUT3 = EVTTYPE_MW_SYNC_OUT3,
            //  Multiwave destinations
            EVTTYPE_DIG_TRIG = EVTTYPE_MW_DIG_TRIG,
            EVTTYPE_AWG_TRIG = EVTTYPE_MW_AWG_TRIG,
            EVTTYPE_AWG_START = EVTTYPE_MW_AWG_START,
            EVTTYPE_AWG_STOP = EVTTYPE_MW_AWG_STOP,
            EVTTYPE_PMU_TRIG = EVTTYPE_MW_PMU_TRIG,
            EVTTYPE_DIG_START = EVTTYPE_MW_DIG_START,
            EVTTYPE_COMP2_DIG_HI = EVTTYPE_MW_COMP2_DIG_HI,
            EVTTYPE_COMP2_DIG_LO = EVTTYPE_MW_COMP2_DIG_LO,	
            EVTTYPE_COMP2_DIG_HYST = EVTTYPE_MW_COMP2_DIG_HYST,
            //EVTTYPE_LOOP_CTRL = EVTTYPE_MW_LOOP_CTRL, // duplication with EVTTYPE_LOOP_CTRL = EVTTYPE_VIS16_LOOP_CTRL
            //  DPIN sources
            EVTTYPE_PTRIG = EVTTYPE_DPIN96_PTRIG,
            EVTTYPE_FTRIG = EVTTYPE_DPIN96_FTRIG,
            EVTTYPE_GFTRIG = EVTTYPE_DPIN96_GFTRIG,
            EVTTYPE_COMP_HI = EVTTYPE_DPIN96_COMP_HI,
            //EVTTYPE_SYNC_OUT0 = EVTTYPE_DPIN96_SYNC_OUT0, // duplication with EVTTYPE_SYNC_OUT0 = EVTTYPE_MW_SYNC_OUT0,
            //EVTTYPE_SYNC_OUT1 = EVTTYPE_DPIN96_SYNC_OUT1, // duplication with EVTTYPE_SYNC_OUT1 = EVTTYPE_MW_SYNC_OUT1,
            //EVTTYPE_SYNC_OUT2 = EVTTYPE_DPIN96_SYNC_OUT2, // duplication with EVTTYPE_SYNC_OUT2 = EVTTYPE_MW_SYNC_OUT2,
            //EVTTYPE_SYNC_OUT3 = EVTTYPE_DPIN96_SYNC_OUT3, // duplication with EVTTYPE_SYNC_OUT3 = EVTTYPE_MW_SYNC_OUT3,
            EVTTYPE_SYNC_OUT4 = EVTTYPE_DPIN96_SYNC_OUT4,
            EVTTYPE_SYNC_OUT5 = EVTTYPE_DPIN96_SYNC_OUT5,
            EVTTYPE_SYNC_OUT6 = EVTTYPE_DPIN96_SYNC_OUT6,
            EVTTYPE_SYNC_OUT7 = EVTTYPE_DPIN96_SYNC_OUT7,
            EVTTYPE_TRIG_OUT0 = EVTTYPE_DPIN96_TRIG_OUT0,
            EVTTYPE_TRIG_OUT1 = EVTTYPE_DPIN96_TRIG_OUT1,
            EVTTYPE_TRIG_OUT2 = EVTTYPE_DPIN96_TRIG_OUT2,
            EVTTYPE_TRIG_OUT3 = EVTTYPE_DPIN96_TRIG_OUT3,
            EVTTYPE_TRIG_OUT4 = EVTTYPE_DPIN96_TRIG_OUT4,
            EVTTYPE_TRIG_OUT5 = EVTTYPE_DPIN96_TRIG_OUT5,
            EVTTYPE_TRIG_OUT6 = EVTTYPE_DPIN96_TRIG_OUT6,
            EVTTYPE_TRIG_OUT7 = EVTTYPE_DPIN96_TRIG_OUT7,
            //  DPIN destinations
            EVTTYPE_TMU_IN = EVTTYPE_DPIN96_TMU_IN,
            //EVTTYPE_TMU_ARM = EVTTYPE_DPIN96_TMU_ARM, //duplication with EVTTYPE_TMU_ARM = EVTTYPE_VIS16_TMU_ARM
            EVTTYPE_SYNC_IN0 = EVTTYPE_DPIN96_SYNC_IN0,
            EVTTYPE_SYNC_IN1 = EVTTYPE_DPIN96_SYNC_IN1,
            EVTTYPE_SYNC_IN2 = EVTTYPE_DPIN96_SYNC_IN2,
            EVTTYPE_SYNC_IN3 = EVTTYPE_DPIN96_SYNC_IN3,
            EVTTYPE_SYNC_IN4 = EVTTYPE_DPIN96_SYNC_IN4,
            EVTTYPE_SYNC_IN5 = EVTTYPE_DPIN96_SYNC_IN5,
            EVTTYPE_SYNC_IN6 = EVTTYPE_DPIN96_SYNC_IN6,
            EVTTYPE_SYNC_IN7 = EVTTYPE_DPIN96_SYNC_IN7
        };

        //##Documentation
        //## Enumeration of route types.
        enum CSCRouteType
        {
            REGISTERED,
            UNREGISTERED
        };

        //##Documentation
        //## Enumeration of routing types.
        enum CSCRoutingType
        {
            ALLOW_LOCAL,
            DISALLOW_LOCAL
        };

        //##Documentation
        //## Event status enumeration.
        enum CSCEventStatus
        {
            EVTSTAT_ENABLE,
            EVTSTAT_DISABLE
        };
    } // namespace DMD
} // namespace CSC

namespace CSC
{
namespace DMD
    {

        // ENUM
        // 
        //   CSCSPITransferOrder
        // 
        // ABSTRACT
        // 
        //   Defines SPI data bit transfer order.
        // 
        // DESCRIPTION
        //   This class defines a enumeration to represent order of bits transfered through SPI.
        // The values that may be are:
        // XFERORDER_MSB_FIRST
        // XFERORDER_LSB_FIRST
        enum CSCSPITransferOrder { 
            // MSB bit first
            XFERORDER_MSB_FIRST,
            // LSB bit first
            XFERORDER_LSB_FIRST
        };

    } // namespace DMD
} // namespace CSC


// new types for advanced VIS16 features
namespace CSC
{
namespace DMD
    {
        enum CSCKelvinResult {
           KELVIN_PASSED, KELVIN_FAILED_LOW, KELVIN_FAILED_HIGH, KELVIN_FAILED
        };
        
        enum CSCModulationMode {
           MODULATION_VOLTAGE,
           MODULATION_CURRENT
        };
        
        enum CSCRetriggerMode {
           RETRIGGER_OFF,
           RETRIGGER_ALL,
           RETRIGGER_PULSE,
           RETRIGGER_SINGLE,
           RETRIGGER_DELAY
        };
        
        enum CSCCompState {COMP_VH=1, COMP_VL=2, COMP_IH=4, COMP_IL=8};
        enum CSCVISWaveformType {WF_UNDEFINED, WF_SINE, WF_RAMP, WF_ARBITRARY};
        
    }
}

namespace CSC
{
namespace DMD
    {

        //History RAM Arm and Trigger Control
        enum CSCHistArm {
            HIST_ARM_LC0      = 1<<0,  // arm upon loop counter 0 reaching setup value
            HIST_ARM_LC1      = 1<<1,  // arm upon loop counter 1 reaching setup value
            HIST_ARM_LC2      = 1<<2,  // arm upon loop counter 2 reaching setup value
            HIST_ARM_LC3      = 1<<3,  // arm upon loop counter 3 reaching setup value
            HIST_ARM_URAM_ADDR= 1<<4,  // arm upon uram address reaching setup value
            HIST_ARM_RPT      = 1<<5,  // arm upon repeat counter reaching setup value
            HIST_ARM_CCTR     = 1<<6,  // arm upon cycle counter reaching setup value
            HIST_ARM_ADDR_M   = 1<<12,  // arm upon address M reaching setup value
            HIST_ARM_ADDR_N   = 1<<13,  // arm upon address N reaching setup value
            HIST_ARM_DATA_M   = 1<<14,  // arm upon data M reaching setup value
            HIST_ARM_DATA_N   = 1<<15  // arm upon data N reaching setup value
        };
        
        enum CSCHistTrig {
            HIST_TRIG_LC0      = 1<<0,  // trigger upon loop counter 0 reaching setup value
            HIST_TRIG_LC1      = 1<<1,  // trigger upon loop counter 1 reaching setup value
            HIST_TRIG_LC2      = 1<<2,  // trigger upon loop counter 2 reaching setup value
            HIST_TRIG_LC3      = 1<<3,  // trigger upon loop counter 3 reaching setup value
            HIST_TRIG_URAM_ADDR= 1<<4,  // trigger upon uram address reaching setup value
            HIST_TRIG_RPT      = 1<<5,  // trigger upon repeat counter reaching setup value
            HIST_TRIG_CCTR     = 1<<6,  // trigger upon cycle counter reaching setup value
            HIST_TRIG_ADDR_M   = 1<<12,  // trigger upon address M reaching setup value
            HIST_TRIG_ADDR_N   = 1<<13,  // trigger upon address N reaching setup value
            HIST_TRIG_DATA_M   = 1<<14,  // trigger upon data M reaching setup value
            HIST_TRIG_DATA_N   = 1<<15, // trigger upon data N reaching setup value
            HIST_TRIG_SF       = 1<<16  // trigger on any one of all chan fails
        };
        
        enum CSCAPGDatalogStatus {
            APG_DISABLE,
            APG_ENABLE
        };
        
        enum CSCHistRamDatalogStatus {
            HISTRAM_DISABLE,
            HISTRAM_ENABLE
        };
    }
}


namespace CSC {
namespace DMD {
// there are 4 Loop Counters 
enum CSCAPGLoopCounter{
    APG_LC0 = 0,
    APG_LC1 = 1,
    APG_LC2 = 2,
    APG_LC3 = 3
};


// there are 6 counter groups
enum CSCAPGCounterGroup{
    APG_CGA = 0,
    APG_CGB = 1,
    APG_CGC = 2,
    APG_CGD = 3,
    APG_CGE = 4,
    APG_CGF = 5
};

// there are 2 DGs
enum CSCAPGDG{
    APG_DGA = 0,
    APG_DGB = 1
};

enum CSCUramLoadField{
    X_LOADFIELD=0,
    Y_LOADFIELD=1,
    Z_LOADFIELD=2
};

// 

enum CSCClockSelection
{
 	CLOCK_1,
	CLOCK_2,
	CLOCK_UNKNOWN
};

enum CSCTemperatureSensor
{
	TEMPERATURE_SENSOR_1 = 0, 
	TEMPERATURE_SENSOR_2,
	TEMPERATURE_SENSOR_3,
	TEMPERATURE_SENSOR_4
};

enum CSCFilterTypeSettings
{
	FULLY_FILTERED,
	PARTIAL_FILTERED
};

enum CSCFilterSelections
{
	BYPASS,		//	lf/hf
	NOTCH,		//	lf
	
	F_1_KHZ,	// lf
	F_1P4_KHZ,  // lf
	F_5_KHZ,    // lf
	F_10_KHZ,   // lf
	F_22_KHZ,   // lf
	F_25_KHZ,   // lf
	F_100_KHZ,  // lf
	F_110_KHZ,  // lf
	F_150_KHZ,  // lf
	F_250_KHZ,	// lf
	
	F_1P2_MHZ,	// hf
	F_12_MHZ,	// hf
	F_50_MHZ,	// hf
	F_100_MHZ	// hf
};

enum CSCLinkPath
{
	SIGNAL_PATH_LF, 
	SIGNAL_PATH_HF,
	PMU_PATH,
	CAL_BUS, 
	GND_SENSE
};

enum CSCSyncTypes
{
	SYNC_1,
	SYNC_2,
	SYNC_3,
	SYNC_4
	
};

enum CSCSyncOperation
{
	SET_LOW = 0,
	SET_HI  = 1,
	SET_UNDEFINED = 2

};

enum CSCMuxPath
{
	MUX_DIFFERENTIAL,
	MUX_SINGLE_P	,
	MUX_SINGLE_N,
	MUX_LOOP_BACK,
	MUX_LOOP_BACK_P,
	MUX_LOOP_BACK_N,
	MUX_KELVIN_P,
	MUX_KELVIN_N,
	MUX_KELVIN_DIFF,
	MUX_EXTERN,
	MUX_INTERN,
	MUX_DISCONNECT,
	MUX_VCM_SENSE_INTERN,
	MUX_VCM_SENSE_EXTERN,
	MUX_INVALID
};
           
enum CSCTriggerSource
{
    TS_AUTO,			// no interrupt
	TS_SOFTWARE,		// software
    TS_BACKPLANE,		// bp
    TS_LOADBOARD		// performanceboard/loadboard
};

enum CSCTriggerCondition  
{
   TC_DIRECT,			// high active
   TC_INVERTED,			// low active
   TC_RISING_EDGE,		// risign edge
   TC_FALLING_EDGE,		// falling edge
   TC_ANY_EDGE,			// risign and falling edge
   TC_NOTHING			// only for default selection in softwaremode
};

enum CSCTriggerMode
{
	TR_START,			// start if trigger	 
	TR_GATE,   			// gate if trigger
	TR_RESTART, 		// next wave io if trigger
	TR_SINGLE, 			// single input/output if tigger
	TR_LOOP				// change direction (ramp)
};

enum CSCOutputMux
{
  MUX_OUT0,
  MUX_OUT1
};

enum CSCTriggerQualification
{
	TQ_SOFTWARE,
	TQ_GATE_LB,
	TQ_GATE_BP,
	TQ_GATE_INVERTED_LB,
	TQ_GATE_INVERTED_BP,
	TQ_RISING_EDGE_LB,
	TQ_RISING_EDGE_BP,
	TQ_FALLING_EDGE_LB,
	TQ_FALLING_EDGE_BP,
	TQ_ANY_EDGE_LB,
	TQ_ANY_EDGE_BP,
	TQ_DISABLE,
	TQ_DIRECT_LB,
	TQ_DIRECT_BP,
	TQ_INVERTED_LB,
	TQ_INVERTED_BP
};

enum CSCTriggerForceEvent
{
	FE_STEP_TRIGGER,
	FE_RAMP_UP,
	FE_RAMP_DOWN,
	FE_START
};

enum CSCComparatorSelection
{
	CS_COMP_1,
	CS_COMP_2
};

enum CSCVISTrigger
{
   VIS_TRG_VGATE = 1,
   VIS_TRG_IGATE = 2,
   VIS_TRG_MGATE = 4,
   VIS_TRG_OGATE_L = 8,
   VIS_TRG_OGATE_H = 16,
   VIS_TRG_GENERATOR = 32,
   VIS_TRG_ADC = 64,
   VIS_TRG_EXT = 128,
   VIS_TRG_TMS_ARM = 256,
   VIS_TRG_ALL = 511, // all gates including TMS, this is the default
   VIS_TRG_GATES = 27 // VGATE, IGATE, OGATE_L and OGATE_H
};

const std::string SYSTEM_TIMING_NAME = "_DMD_SYSTEM_TIMING_";
const std::string IDLE_WFT_NAME      = "_DMD_IDLE_WFT_";
const char IDLE_WFC                  = '-';

}
}

// new types for DCM / VFM
namespace CSC
{
namespace DMD
    {
        enum CSCDCMTrig {
           DCM_TRIG_ALWAYS,
           DCM_TRIG_DISABLE,
           DCM_TRIG_IMMEDIATE,
           DCM_TRIG_CYCLE
        };
        
        enum CSCDCMAttr {
           DCM_ATTR_TAG_CYC,
           DCM_ATTR_VEC,
           DCM_ATTR_CYC,
           DCM_ATTR_APG,
	   DCM_ATTR_VEC_CYC,
           DCM_ATTR_NOCHANGE
        };
        
        enum CSCCaptureSource {
           HRAM,
           DCM
        };

        enum CSCEnableStatus {
            DISABLE,
            ENABLE
        };

        enum CSCMatchCaptureMode {
            NEVER_CAPTURE,
            AS_DEFINED_IN_ADD,
            ALWAYS_CAPTURE,
            CAPTURE_ONLY_MATCH_CYCLES
        };
        enum CSCDCMArm {
           DCM_ARM_ALWAYS,
           DCM_ARM_DISABLE,
           DCM_ARM_ADDR
        };

    }
}

// Types added for the HDVI
namespace CSC {
    namespace DMD {
        
        enum CSCHDVIMode
        {
            HDVI_VIS                     = 1,
            HDVI_PAS                     = 2,
			HDVI_COMBINED                = HDVI_VIS | HDVI_PAS 

        };
        
        enum CSCHDVIAlarmCond
        {
            HDVI_NONE                     = 0,
            HDVI_KELVIN                   = 1,
            HDVI_VOLTAGE                  = 2,
            HDVI_CURRENT                  = 4,
            HDVI_TEMPERATURE              = 8,
            HDVI_ALARM_ALL                = \
                                                HDVI_KELVIN  | \
                                                HDVI_VOLTAGE | \
                                                HDVI_CURRENT | \
                                                HDVI_TEMPERATURE
        };
        
        enum CSCHDVIRunMode
        {
            HDVI_SELF_CLOCKED         = 0,
            HDVI_SINGLE_STEP          = 1,
            HDVI_START_STOP           = 2
        };
        
        enum CSCIClampStatus {
            ICLAMP_ENABLE,
            ICLAMP_DISABLE
        };
        
        enum CSCHDVIOnOffStatus {
            HDVI_ON,
            HDVI_OFF
        };
        
        enum CSCHDVIVISConns
        {
            VIS_CONNS_NONE          = 0,
            VIS_FORCE_LOOP          = 1,
            VIS_SENSE               = 2,
            VIS_CONNS_ALL           = \
                                        VIS_FORCE_LOOP | \
                                        VIS_SENSE
        };
        
        enum CSCHDVIRunDirection
        {
            INCREMENT          = 0,
            DECREMENT          = 1
        };
        
        enum CSCHDVIPASMode
        {
            HDVI_PAS_REGISTER,
            HDVI_PAS_MEMORY
        };
        
        enum CSCHDVIAccuracyMode
        {
            HDVI_ACCURACY_HIGH,
            HDVI_ACCURACY_LOW
        };

		enum CSCHDVIVISMode
        {
            HDVI_VIS_REGISTER,
            HDVI_VIS_MEMORY
        };

		enum CSCHDVIBASELINECALMODE
		{
		    IMMEDIATLY,
			EVERY_SOT,
			INTERVAL
		};
    }
}

// new types for DSM
namespace CSC
{
namespace DMD
    {
        enum CSCDSMPatFormat {
            DSM_PATFMT_INTELHEX
//            DSM_PATFMT_AWAV
        };
        enum CSCDSMBitOrder {
            DSM_BITORDER_LSB,
            DSM_BITORDER_MSB
        };
    }
}

// hgs Types for DPin96 pin states 
namespace CSC
{
	namespace DMD
    {
        enum CSCPinDriveState 
		{
            DRIVE_STATE_OFF,
            DRIVE_STATE_HI,
            DRIVE_STATE_LO
        };
		enum CSCPinCompareState 
		{
			COMPARE_STATE_LO,
			COMPARE_STATE_HI,
			COMPARE_STATE_FLOAT,
			COMPARE_STATE_REVERSE,
			COMPARE_STATE_UNKNOWN
		};
	}
}
#endif
