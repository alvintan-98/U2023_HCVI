#ifndef __CDPS16OPREGDEF_H__
#define __CDPS16OPREGDEF_H__

#include "CSCBasicTypes.h"
#include "DPS16.h"
#include "VectorMap.h"
#include <algorithm>

namespace dps16{

#define dpsCountPerBoard            16
#define dpsSerializerMappingConst   8

typedef VectorMap<double> SeqCommands;




const double OneBitResolution = 0.0008; // 8mV=6.6/(2^13)

// DPS MESSAGE OPCODES
const unsigned int dpsOnOpcode               = 0x1;
const unsigned int dpsIRangeOpcode           = 0x3;
const unsigned int dpsFilterSelectOpcode     = 0x4;
const unsigned int dpsMeasureSourceOpcode    = 0x5;
const unsigned int dpsSetVoltageOpcode       = 0x6;
const unsigned int dpsSetILimitOpcode        = 0x7;
const unsigned int dpsSetADCDelayOpcode      = 0x8;
const unsigned int dpsSetADCRateOpcode       = 0x9;
const unsigned int dpsSetADCCountOpcode      = 0xA;
const unsigned int dpsSelTrigSourceOpcode    = 0xB;
const unsigned int dpsSelTrigOutputOpcode    = 0xC;
const unsigned int dpsCmdSeqWrPterOpcode     = 0xD;
const unsigned int dpsCmdSeqReadPterOpcode   = 0xE;
const unsigned int dpsWrConfigOpcode         = 0xF;
const unsigned int dpsWaitOpcode             = 0x10;
const unsigned int dpsCalControlOpcode       = 0x11;
const unsigned int dpsCalDACTableWriteOpcode = 0x1E;
const unsigned int dpsCalHiCurrentOpcode     = 0x12;
const unsigned int dpsCalLoCurrentOpcode     = 0x13;
const unsigned int dpsMiscOpcode             = 0x14;
const unsigned int dpsADCConvertOpcode       = 0x16;
const unsigned int dpsRunCmdSeqOpcode        = 0x15;  // Run (start) the command sequencer.
const unsigned int dpsSrcFlagOpcode          = 0x17;
const unsigned int dpsSinkFlagOpcode         = 0x18;
const unsigned int dpsSrcAndSinkFlagOpcode   = 0x19;
const unsigned int dpsSrcLatchOpcode         = 0x1A;
const unsigned int dpsSinkLatchOpcode        = 0x1B;
const unsigned int dpsSrcAndSinkLatchOpcode  = 0x1C;
const unsigned int dpsSetSlewRateOpcode      = 0x1f;
const unsigned int dpsIddqIRangeOpcode       = 0x20;
const unsigned int dpsIddqConvertOpcode      = 0x24;
const unsigned int dpsWaitForTriggerOpCode   = 0x25;
const unsigned int dpsSendTriggerOpcode      = 0x26;
const unsigned int dpsNoOpOpcode             = 0x27;
const unsigned int dpsSetSiteOpcode          = 0x40;
const unsigned int dpsWriteStaticMemOpcode   = 0x41;
const unsigned int dpsWriteEEMemOpcode       = 0x42;
const unsigned int dpsSetTempDetectors       = 0x44;
const unsigned int dpsCmdToSeqMem            = 0x80;   // OR-ing 0x80 will cause a command
                                                       // to be written to sequencer memory.

// the following are sequencer command modifiers 
const unsigned int dpsSeqCmdModeWaitForTrigger = 1 << 17; // D17 
const unsigned int dpsSeqCmdModeSendTrigger    = 1 << 18; // D18 
const unsigned int dpsSeqCmdModeHalt           = 1 << 19; // D19 
const unsigned int dpsSeqOperandModeMask       = dpsSeqCmdModeSendTrigger 
    | dpsSeqCmdModeWaitForTrigger | dpsSeqCmdModeHalt;



/**************************************************************************************/
// DPS MESSAGE REGISTERS
// SECTION 2.1 : ADDRESS 0 - 99 : Correpsond to Xilinx1 : Run time bus registers
// connected to  PLX chip.
// These addresses are referred to as "Run Time Bus Registers," in section 2.1
// of the Dennis Meyer document, and are accessed via PCI bus address.  Writes
// to these addresses do not go through the instruction FIFO.
const unsigned int dpsRArrayRevReg=0x0;
const unsigned int dpsWRResetStatusReg=0x8; //7bits
const unsigned int dpsWRIICDataReg=0x10; //16bits
const unsigned int dpsRCmdWritePterReg=0x20; //18
const unsigned int dpsRReadPterReg=0x28; //18
const unsigned int dpsRTrigSrcOutputSelectReg=0x30; //3
const unsigned int dpsWRBusCheckReg=0x38; //32
const unsigned int dpsRSequencerReadBackReg=0x40; //32
const unsigned int dpsRLastCRCErrReg=0x48; //32?
const unsigned int dpsWRCurConfigReg=0x90; //30 3methods: Message, Register-Dir, and this
const unsigned int dpsRShadowReg=0x98; // 10bits
const unsigned int dpsWRCurrSiteEnableReg=0xA0; //30bits
const unsigned int dpsWRCurrElementReg=0xA8; //5 used only for reading shadow reg
const unsigned int dpsRMessageCountReg=0xB0; //12
const unsigned int dpsWRMessageStackReadPter=0xB8;
const unsigned int dpsADCWritePter=0xC0; //17bits
const unsigned int dpsRMemoryToBusPterReadBackReg=0xC8;//18
const unsigned int dpsRLastGrpIndexReg=0xD0; //12
const unsigned int dpsRGroupCacheReg=0xD8; //30
const unsigned int dpsWRMasterStatusReg=0x50; //16
const unsigned int dpsWRMasterHostDataBaseAddressReg=0x58; //16
const unsigned int dpsWHostDataSize=0x60; //15
const unsigned int dpsWRMasterHostMessageBaseHighReg=0x68; //16
const unsigned int dpsWMasterHostMessageBaseLowReg=0x70; //32
const unsigned int dpsWMasterCtrlReg=0x78;//10
const unsigned int dpsRMasterSequenStateReadBackReg=0x80; //32
const unsigned int dpsWRSystemSupplyTempReg=0xF8; //22
// The Dennis Meyer document shows the next three registers at address 1F8,
// 2F8, and 3F8, respectively.
const unsigned int dpsWCmdWriteSerializer=0x100; //to 1f8
const unsigned int dpsWCmdReadSerializer=0x200; // to 2f8
const unsigned int dpsRCmdReadResultSerializer=0x300; //to 3f8

// Memory
const unsigned int dpsWREeprom             = 0x40000; //to 7fffe by 16
const unsigned int calEEPROMStartAdd       = 0x40000;
const unsigned int dpsWRStaticMemADC       = 0x100000; //to 17fffc by 16
const unsigned int dpsWRStaticMemGrpMem    = 0x180000; //to 181ffc by 16
const unsigned int dpsWRStaticMemSiteMem   = 0x184000; //to 1847fc by 16
const unsigned int dpsWRStaticMemCmdSeqMem = 0x1C0000; //to 1ffffc by 16

// static memeory address for Messaging
const unsigned int dpsCollectMemMsgAddr  = 0x000000; 
const unsigned int dpsSigGrpMemMsgAddr   = 0x020000; 
const unsigned int dpsSiteMemMsgAddr     = 0x021000; 
const unsigned int dpsSeqMemMsgAddr      = 0x030000; 


// SECTION 2.2 : ADDRESS 1000 - 1999 : Correpsond to Xilinx1 : REally an intermediate
// stage to the serializer.
// The Dennis Meyer document states that addresses in the range 0x1000 -
// 0x1FFF are for "register direct" instructions.
const unsigned int  dpsResetAndStatus=0x8;
const unsigned int  dpsWROnReg=0x1008;
const unsigned int  dpsWRIRangeReg=0x1018;
const unsigned int  dpsWRFilterSelectReg=0x1020;
const unsigned int  dpsWRMeasureSourceReg=0x1028;
const unsigned int  dpsWSetVoltageReg=0x1030;
const unsigned int  dpsWSetILimitReg=0x1038;
const unsigned int  dpsWRSetADCDelayReg=0x1040;
const unsigned int  dpsWRSetADCRateReg=0x1048;
const unsigned int  dpsWRSetADCCountReg=0x1050;
const unsigned int  dpsWRSelTrigSourceReg=0x1058;
const unsigned int  dpsWRSelTrigOutputReg=0x1060;
const unsigned int  dpsWRCmdSeqWrPterReg=0x1068;
const unsigned int  dpsWRCmdSeqReadPterReg=0x1070;
const unsigned int  dpsWRWrCofigReg=0x1078;
const unsigned int  dpsWRWaitReg=0x1080;
const unsigned int  dpsWCalControlReg=0x1088;
const unsigned int  dpsWRCalDACTableWriteReg=0x10F0;
const unsigned int  dpsWRCalHiCurrentReg=0x1090;
const unsigned int  dpsWRCalLoCurrentReg=0x1098;
const unsigned int  dpsWRMiscReg=0x10A0;
const unsigned int  dpsADCConvertReg=0x10B0;
const unsigned int  dpsRSrcFlagReg=0x1100;
const unsigned int  dpsRSinkFlagReg=0x1108;
const unsigned int  dpsRSrcAndSinkFlagReg=0x1110;
const unsigned int  dpsRSrcLatchReg=0x1118;
const unsigned int  dpsRSinkLatchReg=0x1120;
const unsigned int  dpsRSrcAndSinkLatchReg=0x1128;



// SECTION 3.1 : ADDRESS 0x0 - 0x1A : Correspond to Command Serializer
// Write/Read/Read Result.
// dpsWVIRegisterDac should probably be = 0x0.  See sec 3.1.2 of
// the Dennis Meyer document for a vague explanation.
const unsigned int dpsWVIRegisterDac=0x1;
const unsigned int dpsWVRegisterDac=0x1;
const unsigned int dpsWGeneralCtrlReg=0x2;
const unsigned int dpsWROverCurrentSourceLatch=0x6;
const unsigned int dpsWRADCDelayRegister=0x8;
const unsigned int dpsWRADCRateRegister=0x9;
const unsigned int dpsWRADCCountRegister=0xA;
const unsigned int dpsWRLoadCalCtrlReg=0x12;
// The Dennis Meyer doc defines four additional serializer "registers" at
// 0x13 - 0x16.  See sections 3.1.16 - 3.1.18.
const unsigned int dpsWRMiscControlReg=0x17;
// The Dennis Meyer doc defines two additional serializer "registers" at
// 0x18 - 0x19.
const unsigned int dpsWRADCCtrlRegister=0x1A;
const unsigned int dpsWSlewRateRegisterDac=0x1B;
const unsigned int dpsWIRegisterDac=0x1C;
const unsigned int dpsWRDPSVISelectRegister=0x1D;

// The command serializer address offset
const unsigned int dpsCmdSerializerAddrOffset = 8;

// DPS16 Type Definitions   
    //##ModelId=405F3FA90087
enum dpsGangMode {
        // please do not change the value
        // the value is used to calculate and validate the 
        // current range and limit on different DPS gang modes.
        singleMode = 1,
        dualMode = 2,
        quadMode = 4,
        octalMode = 8
    };

//##ModelId=405F3FA803B3
    enum CalDacType  {
        Ilimit_Offset = 0x0, // do not change the order of these enums.
        Vforce_Offset = 1,
        Vforce_Gain   = 2,
        Imeas_Gain    = 3,
        Ilimit_Gain   = 5
    };


//##ModelId=405F3FA80396
    enum CalCtrlFunc  {
        Normal_DPS  = 0x1080, // | 0x100, // for now turn on 3 ohm resistor always
        Cal_Ref     = 0x40b0,
        Cal_Gnd     = 0x80b0,
        Cal_R1      = 0x0105,
        Cal_R2      = 0x0205,
        Cal_R3      = 0x048a, // | 0x100,  // for now turn on 3 ohm resistor also
        Cal_R4      = 0x088a, // | 0x100,  // for now turn on 3 ohm resistor also
        HC_Bus      = 0x2000,
        R1          = 0x2100,
        R2          = 0x2200,
        R3          = 0x2480, // | 0x100,  // for now turn on 3 ohm resistor also
        R4          = 0x2880, // | 0x100,  // for now turn on 3 ohm resistor also,
        Meter_Null  = 0x0101
    };


    const  double  DPS16_GUARD_BAND_HIGH           = 100; //110.0;  // % 
    const  double  DPS16_GUARD_BAND_LOW            = 100; //110.0;  // %

    const  double  DPS16_V_LIMIT_ACC      = 0.001;   // % accuracy 
    const  double  DPS16_V_LIMIT_OFFSET   = 0.003;  // mv offset

    const  double  DPS16_VREF_LIMIT_ACC      = 0.001;   // % accuracy 
    const  double  DPS16_VREF_LIMIT_OFFSET   = 0.003;  // mv offset



    const  double  DPS16_GANGED_MODE_I_ACC        = 0.005;// % accuracy 
    const  double  DPS16_PER_DPS_GANGE_MODE_I_ACC = 0.15;// % accuracy 

    const  double  DPS16_I_LIMIT_ACC           = 0.001;// % accuracy 
    const  double  DPS16_I_LIMIT_ACC_Rng1      = 0.002;// % accuracy 
    const  double  DPS16_I_LIMIT_ACC_Rng2      = 0.002;// % accuracy 
    const  double  DPS16_I_LIMIT_ACC_Rng3      = 0.002;// % accuracy 
    const  double  DPS16_I_LIMIT_ACC_Rng4      = 0.002;//0.50;           // % accuracy 
    const  double  DPS16_I_LIMIT_OFFSET_Rng1   = 2.0e-3;      // 0.2% of IRange mi offset
    const  double  DPS16_I_LIMIT_OFFSET_Rng2   = 2.0e-4;     // mi offset
    const  double  DPS16_I_LIMIT_OFFSET_Rng3   = 2.0e-6;    // mi offset
    const  double  DPS16_I_LIMIT_OFFSET_Rng4   = 2.0e-7;   // mi offset

    const  double  DPS16_I_CLAMP_ACC      = 0.01;       // 2% of force value
    const  double  DPS16_I_CLMAP_OFFSET   = 0.005;      // 0.5% of Range
                    
    // Max and min Voltage Forcing
    const double maxVForce = DPS16_VFORCE_MAX;
    const double minVForce = DPS16_VFORCE_MIN;
    const double VForceRange = DPS16_VFORCE_RANGE;

    // DPS current range definitions
    const double IRange_200uA      = DPS16_IRANGE_200UA;
    const double IRange_2mA        = DPS16_IRANGE_2MA;
    const double IRange_200mA      = DPS16_IRANGE_200MA;
    const double IRange_2A         = DPS16_IRANGE_2A;

    // Max and min current range
    const double maxIRange = IRange_2A;
    const double minIRange = IRange_200uA;

    // DPS current limit definitions
    const double gangSingleILimit       = DPS16_IRANGE_2A;     // 2.0A
    const double gangDualILimit         = DPS16_IRANGE_2A * 2; // 4.0A
    const double gangQuadILimit         = DPS16_IRANGE_2A * 4; // 8.0A
    const double gangOctalILimit        = DPS16_IRANGE_2A * 8; //16.0A 
    
    // Max and min limit
    const double maxILimit = DPS16_ICLAMP_MAX; // per DPS element
    const double minILimit = DPS16_ICLAMP_MIN; // equal to 1 in the DAC
    const double maxILimitDacVoltage = 3.0;
    const double IClampRange = DPS16_ICLAMP_RANGE; // per DPS element

    // Filter time constant definitions
    const double NoFilterTime       = DPS16_NO_FILTER;
    const double FastFilterTime     = DPS16_FAST_FILTER;  // 15us
    const double MedFilterTime      = DPS16_MED_FILTER;   // 80us
    const double SlowFilterTime     = DPS16_SLOW_FILTER;  // 270us

    // The min and max ADC timing parameter set up
    const unsigned int minADCParamLoc = DPS16_MEAS_PARAM_IDX_MIN;
    const unsigned int maxADCParamLoc = DPS16_MEAS_PARAM_IDX_MAX;

    // The min and max ADC delay and resolution
    const double minADCDelay        = DPS16_DELAY_MIN;   // 10 us
    const double maxADCDelay        = DPS16_DELAY_MAX;   // 100 ms
    const double ADCDelayResolution = DPS16_DELAY_RES;   // 10us
    const long   intADCDelay        = 1000000;   // base
    const long   intADCDelayRes     = 10;        // unit is us
    const long   intHalfADCDelayRes = intADCDelayRes / 2 ;

    // The min and max number of samples
    const unsigned int minNumOfSamples = DPS16_SAMPLES_MIN;
    const unsigned int maxNumOfSamples = DPS16_SAMPLES_MAX;

    // The min and max ADC sample interval and resolution
    const double minADCSampleInterval        = DPS16_SAMPLE_INTERVAL_MIN;   // 10 us
    const double maxADCSampleInterval        = DPS16_SAMPLE_INTERVAL_MAX;   // 100 us
    const double ADCSampleIntervalResolution = DPS16_SAMPLE_INTERVAL_RES;  // 10us
    const long   intADCSampleInterval        = 1000000;   // base  
    const long   intADCSampleIntervalRes     = 10;        // unit is us
    const long   intHalfADCSampleIntervalRes = intADCSampleIntervalRes / 2;

    // The wait time in us
    // The min and max of delay time in messaging
    const long   intWaitTime_us              = 1000000;  
    const double minWaitTime                 = 1.0e-6;     // 1us
    const double maxWaitTime                 = 65.5360e-3; // 65.536 ms

    // The full scale of hex code for voltage is 13 bit
    const csc::UINT32 VFullScaleHex = 0x1fff;
    // The full scale of hex code for current is 13 bit for read back
    const csc::UINT32 IFullScaleHex = 0x1fff;
    // The full scale of hex code for current is 16 bit for setting
    const csc::UINT32 SetIFullScaleHex = 0xffff;
    // The full scale of hex code for slew rate 13 bit
    const int SlewRateFullScaleHex = 0x1FFF;

    // DPS read/write register default delay
    const int defaultDelay = 1; // 1us                       

    // memory address increments by 4
    const int dpsMemAddrInc = 0x4;

    // the number of ADC timing parameter setup
    const int numOfADCParamSetup = 16;

    // the number of physical DPS elements
    const int numPhysicalDPS = 16;

    // the number of logical DPS elements
    const int numLogicalDPS = 30;

    // the bit length for each message word
    const int msgWordBitLen = 32;

    // the sense resistor for each current range
    const double rSense40Ohm = 40;
    const double rSense400Ohm = 400;
    const double rSense20mOhm = 0.02;
    const double rSense200mOhm = 0.2;

    const int numOfCurrentRanges = 4;


    // ----------------------------------------------------------------
    // Message operand definitions
    // ----------------------------------------------------------------
    // DPS on/off operand hex code for Messaging
    //##ModelId=405F3FA90067
enum OnOffHexCode {
        dpsOffHex    = 0x0,
        dpsOnHex     = 0x1
    };
    
    // DPS current range hex code for Messaging
    //##ModelId=405F3FA803D2
enum IRangeHexCode {
        IRange_HexBegin  = 0x0,
        IRange_2AHex     = IRange_HexBegin,
        IRange_200mAHex  = 0x1,
        IRange_2mAHex    = 0x2,
        IRange_200uAHex  = 0x3,
        IRange_NotSet    = 0x4,
        IRange_HexEnd    = IRange_NotSet
    };

    // DPS filter select hex code for Messaging
    //##ModelId=405F3FA9000A
enum MeasFilterHexCode {
        Filter_HexBegin  = 0x0,
        NoFilterHex      = Filter_HexBegin,
        FastFilterHex    = 0x1,
        MedFilterHex     = 0x2,
        SlowFilterHex    = 0x3,
        Filter_HexEnd    = SlowFilterHex
    };

    // DPS measure source hex code for Messaging
    //##ModelId=405F3FA90029
enum MeasSource  {
        MeasSrc_HexBegin = 0x0,
        V_MEAS_8V        = MeasSrc_HexBegin,
        V_MEAS_4V        = 0x1,
        I_MEAS           = 0x2,
        V_REF_8V         = 0x3,
        V_REF_4V         = 0x4,
        V_MEAS_RCAL_4V   = 0x5,  // used to measure the voltage accross the cal resistors.
	V_MEAS_RCAL_8V   = 0x6,  // used to measure the voltage accross the cal resistors.
        MeasSrc_HexEnd   = V_MEAS_RCAL_8V
    };

    // This enum is for creating the Software Calibration table
    // Each enum has the corresponding bit weight and bit offset that
    // would be applied to convert the raw ADC measurement data to double
    //##ModelId=405F3FA90048
enum MeasSourceCal {
        MeasSrcCalBegin = 0,
        V_MEAS_8V_CAL    = MeasSrcCalBegin,
        V_MEAS_4V_CAL,
        V_REF_8V_CAL,
        V_REF_4V_CAL,
	V_MEAS_RCAL_4V_CAL,
	V_MEAS_RCAL_8V_CAL,
        I_MEAS_2A_CAL,
        I_MEAS_200mA_CAL,
        I_MEAS_2mA_CAL,
        I_MEAS_200uA_CAL,
        MeasSrcCalEnd = I_MEAS_200uA_CAL
    };


    // ----------------------------------------------------------------
    // Board init operand definitions
    // ----------------------------------------------------------------
    // system init reserved signal group number
    const int QUALIFIED_SITES_MASK_TABLE_SIZE = 8;
    const int SITE_TABLE_SIZE                 = 256; 
    const int GROUP_TABLE_SIZE                = 1024; 
    const int DpsSysInternalNumberOfSigGroups = 31;
    const int StartOfDpsInternalSysGroup      = GROUP_TABLE_SIZE - DpsSysInternalNumberOfSigGroups;

    // the site we use to reset things internally
    const int StartOfDpsInternalSiteMap = 255;
    const int loadIntSiteNumber = StartOfDpsInternalSiteMap;

    const int allChnlsVirtualChannel          = 30;
    const csc::UINT32 allChnlsDPSGroupFlag    = 0x3fffffff;

    const csc::UINT32 defaultDPSConfig         = 0x0000ffff;

    const double defaultIClamp = 10.0e-3; // 10mA
    const IRangeHexCode defaultIRange = IRange_2mAHex; // 2mA range
    const MeasFilterHexCode defaultFilter = MedFilterHex;    // filter 80us
    const double defaultVForce = 0.0;    // 0 voltage
    const MeasSource defaultMeasSource = I_MEAS;
    const double defaultADCDelay = 500.0e-6; // 500us
    const double defaultSampleInterval = 10.0e-6; // 10us
    const csc::UINT32 defaultNumOfSamples = 1;

    const int numSegment_2A = 21;
    const int numSegment_200mA = 21; //13;
    const int numSegment_2mA = 21; //1;
    const int numSegment_200uA = 21; //1;
    const int maxSegment = numSegment_2A;

    const double boundaryMax2A = 2;
    const double boundaryMax200mA = 0.2;
    const double boundaryMax2mA = 0.002;
    const double boundaryMax200uA = 0.0002;
    //const unsigned int boundaryBiitShift = 12;


    const double MaxRef3V = 4.0;
    const double MaxRefGnd = 1.0;

    const double gainMax_8V    = 1.1; //1 + 0.1
    const double gainMax_4V    = 1.1; //1 + 0.1
    const double gainMax_2A    = 2.0;//50.0e-6;  //100uV
    const double gainMax_200mA = 2.0; //50.0e-6;  //100uV
    const double gainMax_2mA   = 2.0; //50.0e-6;  //100uV
    const double gainMax_200uA = 2.0; // 50.0e-6;  //100uV
    const double gainMax_hardware = 2.0; // 50.0e-6;  //100uV

    const double offsetMax_8V    = 0.05; // 1 to -1   
    const double offsetMax_4V    = 0.05; // 1 to -1   
    const double offsetMax_2A    = 0.20; // TEMP: STILL THE SAME  
    const double offsetMax_200mA = 0.02; //0.1; // 1 to -1 
    const double offsetMax_2mA   = 0.002; //
    const double offsetMax_200uA = 0.0002; //
    const double offsetMax_hardware = 1;   


    const double midCalPoint = 1.5;
    const double midCalPoint_2A = 0.8;
    const double midCalPoint_200mA = 0.08;
    const double midCalPoint_2mA = 0.0008;
    const double midCalPoint_200uA = 0.00008;

    const double lowVoltageBoundary = 0.031;
    const int vForceWaitTime_us = 1000000; // 500ms
    const double nonAccumulateSampleInterval = 100.0e-6; // 100 uS
    const int nonAccumulateNumMeasurement = 16; // 1ms

    //const double VForceDacGainMax   = 1.5;
    //const double VForceDacOffsetMax = 0.1;

    // The boundary check for result read back
    const double accuracy = 0.1;
    const double upperLimit_2A = 2.0 + 2.0 * accuracy ;
    const double lowerLimit_2A = 0 - 2.0 * accuracy ;
    const double upperLimit_200mA = 200.0e-3 + 200.0e-3 * accuracy;
    const double lowerLimit_200mA = 0 - 200.0e-3 * accuracy;
    const double upperLimit_2mA = 2.0e-3 + 2.0e-3 * accuracy;
    const double lowerLimit_2mA = 0 - 2.0e-3 * accuracy;
    const double upperLimit_200uA = 200.0e-6 + 200.0e-6 * accuracy;
    const double lowerLimit_200uA = 0 - 200.0e-6 * accuracy;

    const double adcMinVoltage              = -2.5;     // the minimum voltage the adc can see
    const double adcMaxVoltage              = 12.5;     // the maximum voltage the adc can see
    const double adcCurrrentInputGain       = 20.0;     // the gain of the current as it flows to the adc converter
    const double currentSenseResistor_2A    = 0.1;      // the value of the resistor used to sense current in the 2Amp range
    const double currentSenseResistor_200mA = 1;      // the value of the resistor used to sense current in the 2Amp range
    const double currentSenseResistor_2mA   = 100;      // the value of the resistor used to sense current in the 2Amp range
    const double currentSenseResistor_200uA = 1000;      // the value of the resistor used to sense current in the 2Amp range

    // The guard band for each range to throw exception
    const double upperBound_2A    = 5.0;         
    const double upperBound_200mA = 0.5;
    const double upperBound_2mA   = 0.005;
    const double upperBound_200uA = 0.0005;

    const double lowerBound_2A    = 1.2 * ((adcMinVoltage / 2) / ( adcCurrrentInputGain * currentSenseResistor_2A ));
    const double lowerBound_200mA = 1.2 * ((adcMinVoltage / 2) / ( adcCurrrentInputGain * currentSenseResistor_200mA ));
    const double lowerBound_2mA   = 1.2 * ((adcMinVoltage / 2) / ( adcCurrrentInputGain * currentSenseResistor_2mA ));
    const double lowerBound_200uA = 1.2 * ((adcMinVoltage / 2) / ( adcCurrrentInputGain * currentSenseResistor_200uA ));

    static const double      m_defaultIClampGain   = 0.975;
    static const csc::UINT08 m_defaultIClampOffset = 0x78;

    // measure voltage range
    const double measVRange_8V = 8.0;
    const double measVRange_4V = 4.0;

}  // end of namespace dps16


#endif //__CDPS16OPREGDEF_H__


