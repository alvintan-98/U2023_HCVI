 
#ifndef MeasDefs_H
#define MeasDefs_H

 /*======================================================*
  |                                                      |
  | Copyright (C) 2001, Credence Systems Corp.           |
  | 7899 Lexington Drive, Suite 201                      |
  | Colorado Springs, CO 80920                           |
  |                                                      |
  | All rights reserved.                                 |
  | The source code contained in this file is a          |
  | proprietary trade secret of Credence Systems Corp.   |
  | No part of this program may be copied,               |
  | transmitted, or duplicated by any means without      |
  | prior written approval of Credence Systems Corp.     |
  |                                                      |
  *======================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"
#include "RFTools/CSString.h"

class CSDataTree;

/*============================================================*
    physical receiver IDs
 *============================================================*/

typedef CSUInt32 PhysicalReceiver;
extern RFAPI_LINKSPEC const CSChar* GetPhysicalReceiverString(PhysicalReceiver receiver);
extern RFAPI_LINKSPEC CSBoolean IsRFReceiver(PhysicalReceiver receiver);
extern RFAPI_LINKSPEC CSBoolean IsBBReceiver(PhysicalReceiver receiver);

static const PhysicalReceiver PHYS_RCVR_1 = 0;
static const PhysicalReceiver PHYS_RCVR_2 = 1;
static const PhysicalReceiver PHYS_RCVR_3 = 2;
static const PhysicalReceiver PHYS_RCVR_4 = 3;
static const PhysicalReceiver PHYS_RCVR_5 = 4;
static const PhysicalReceiver PHYS_RCVR_6 = 5;
static const PhysicalReceiver PHYS_RCVR_7 = 6;
static const PhysicalReceiver PHYS_RCVR_8 = 7;
static const PhysicalReceiver MAX_RECEIVERS = 8;
static const PhysicalReceiver FIRST_BB_RECEIVER = PHYS_RCVR_5;
static const PhysicalReceiver MAX_RF_RECEIVERS = 4;
static const PhysicalReceiver MAX_BB_RECEIVERS = 4;
static const PhysicalReceiver BB_RECEIVER_1 = PHYS_RCVR_5;
static const PhysicalReceiver BB_RECEIVER_2 = PHYS_RCVR_6;
static const PhysicalReceiver BB_RECEIVER_3 = PHYS_RCVR_7;
static const PhysicalReceiver BB_RECEIVER_4 = PHYS_RCVR_8;

/*============================================================*
    PortPath functions and definitions
    These are not an enumeration, due to OverTheWire size issues
 *============================================================*/

typedef CSUInt32 PortPath;
extern RFAPI_LINKSPEC const CSChar* GetPortPathString(PortPath portPath);
extern RFAPI_LINKSPEC const PortPath GetPortPath(const CSChar* pathString);
extern RFAPI_LINKSPEC const CSChar* GetPortPathNiceString(PortPath portPath);

static const PortPath PATH_SOURCE = 0;              // coupled outbound path
static const PortPath PATH_MEASURE = 1;             // coupled inbound path
static const PortPath PATH_HIGH_SENSITIVITY = 2;    // uncoupled path
static const PortPath MAX_PATHS = 3;

/*============================================================*
    RF Module IDs (only ls 4 bits are valid)
 *============================================================*/

static const CSUInt32 RF_MODULE_ID_SLOT_EMPTY             = 0;
static const CSUInt32 RF_MODULE_ID_6_GHZ_PORT_MODULE      = 1;
static const CSUInt32 RF_MODULE_ID_RF_MUX                 = 2;
static const CSUInt32 RF_MODULE_ID_LO_SPLITTER            = 3;
static const CSUInt32 RF_MODULE_ID_IF_MUX                 = 4;
static const CSUInt32 RF_MODULE_ID_3_GHZ_PORT_MODULE      = 5;
static const CSUInt32 RF_MODULE_ID_HIGH_POWER_PORT_MODULE = 9;
static const CSUInt32 RF_MODULE_ID_RF_MUX_FLEX            = 0x0A;

/*============================================================*
    PhysicalPort functions and definitions
    These are not an enumeration, due to OverTheWire size issues
 *============================================================*/

typedef CSUInt32 PhysicalPort;
extern RFAPI_LINKSPEC const CSChar* GetPhysicalPortString(PhysicalPort port);
extern RFAPI_LINKSPEC const PhysicalPort GetPhysicalPort(const CSChar* portString);
extern RFAPI_LINKSPEC const CSChar* GetPhysicalPortNiceString(PhysicalPort port);

// these are the values for port/channel
// these are where you want to "measure at"

static const PhysicalPort PORT_RF1 = 0;
static const PhysicalPort PORT_RF2 = 1;
static const PhysicalPort PORT_RF3 = 2;
static const PhysicalPort PORT_RF4 = 3;
static const PhysicalPort PORT_RF5 = 4;
static const PhysicalPort PORT_RF6 = 5;
static const PhysicalPort PORT_RF7 = 6;
static const PhysicalPort PORT_RF8 = 7;
static const PhysicalPort PORT_RF9  =  8;
static const PhysicalPort PORT_RF10 =  9;
static const PhysicalPort PORT_RF11 = 10;
static const PhysicalPort PORT_RF12 = 11;
static const PhysicalPort PORT_RF13 = 12;
static const PhysicalPort PORT_RF14 = 13;
static const PhysicalPort PORT_RF15 = 14;
static const PhysicalPort PORT_RF16 = 15;
static const PhysicalPort INVALID_PORT = PORT_RF16 + 1;

static const PhysicalPort FIRST_RF_PORT = PORT_RF1;
static const PhysicalPort  LAST_RF_PORT = PORT_RF16;
static const PhysicalPort MAX_RF_PORTS  = (LAST_RF_PORT - FIRST_RF_PORT) + 1;

static const PhysicalPort FIRST_RF_VECTOR_PORT = PORT_RF1;
static const PhysicalPort  LAST_RF_VECTOR_PORT = PORT_RF8;
static const PhysicalPort   NUM_RF_VECTOR_PORTS = 
                          (LAST_RF_VECTOR_PORT - FIRST_RF_VECTOR_PORT) + 1;

static const PhysicalPort FIRST_RF_SCALAR_PORT = PORT_RF9;
static const PhysicalPort  LAST_RF_SCALAR_PORT = PORT_RF16;
static const PhysicalPort   NUM_RF_SCALAR_PORTS =
                          (LAST_RF_SCALAR_PORT - FIRST_RF_SCALAR_PORT) + 1;

static const PhysicalPort FIRST_RF_TRANSMIT_PORT = PORT_RF1;
static const PhysicalPort  LAST_RF_TRANSMIT_PORT = PORT_RF8;
static const PhysicalPort   NUM_RF_TRANSMIT_PORTS =
                          (LAST_RF_TRANSMIT_PORT - FIRST_RF_TRANSMIT_PORT) + 1;

static const PhysicalPort FIRST_RF_NOISE_SOURCE_PORT = FIRST_RF_TRANSMIT_PORT;
static const PhysicalPort  LAST_RF_NOISE_SOURCE_PORT =  LAST_RF_TRANSMIT_PORT;
static const PhysicalPort   NUM_RF_NOISE_SOURCE_PORTS = NUM_RF_TRANSMIT_PORTS;

/*============================================================*
    BBChannel functions and definitions
    These are not an enumeration, due to OverTheWire size issues
 *============================================================*/

typedef CSUInt32 BBChannel;
extern RFAPI_LINKSPEC const CSChar* GetBBChannelString(BBChannel channel);
extern RFAPI_LINKSPEC const BBChannel GetBBChannel(const CSChar* channelString);

static const BBChannel BB_CHANNEL1 = 0;
static const BBChannel BB_CHANNEL2 = 1;
static const BBChannel BB_CHANNEL3 = 2;
static const BBChannel BB_CHANNEL4 = 3;
static const BBChannel INVALID_BB_CHANNEL = BB_CHANNEL4 + 1;
static const BBChannel LAST_BB_CHANNEL = BB_CHANNEL4;
static const BBChannel MAX_BB_CHANNELS = 4;

typedef CSUInt32 IQChannelSelect;
static const IQChannelSelect I_CHANNEL = 0;
static const IQChannelSelect Q_CHANNEL = 1;

/*============================================================*
    Source index
 *============================================================*/

typedef CSUInt32 SourceIndex;
extern RFAPI_LINKSPEC const CSChar* GetSourceIndexString(SourceIndex source);
extern RFAPI_LINKSPEC const CSChar* GetSourceIndexDEFINEString(SourceIndex source);
extern RFAPI_LINKSPEC const CSChar* GetSourceIndexNiceString(SourceIndex source);
extern RFAPI_LINKSPEC SourceIndex GetSourceIndex(const CSChar* sourceString);

static const SourceIndex SOURCE_RF1 = 0;
static const SourceIndex SOURCE_RF2 = 1;
static const SourceIndex SOURCE_RF3 = 2;
static const SourceIndex SOURCE_RF4 = 3;
static const SourceIndex LAST_RF_NON_AUX_SOURCE = SOURCE_RF4;
static const SourceIndex SOURCE_RF_AUX1 = 4;
static const SourceIndex SOURCE_RF_AUX2 = 5;
static const SourceIndex SOURCE_RF_AUX3 = 6;
static const SourceIndex SOURCE_RF_AUX4 = 7;
static const SourceIndex MAX_RF_SOURCES = 8;
static const SourceIndex MAX_RF_NON_AUX_SOURCES = 4;
static const SourceIndex MAX_RF_AUX_SOURCES = 4;

extern RFAPI_LINKSPEC const CSChar* GetBBSourceIndexString(SourceIndex source);
extern RFAPI_LINKSPEC const CSChar* GetBBSourceIndexNiceString(SourceIndex source);
extern RFAPI_LINKSPEC SourceIndex GetBBSourceIndex(const CSChar* sourceString);
static const SourceIndex SOURCE_BB_IQ1  = 0;
static const SourceIndex SOURCE_BB_IQ2  = 1;
static const SourceIndex SOURCE_BB_IQ3  = 2;
static const SourceIndex SOURCE_BB_IQ4  = 3;
static const CSUInt32 MAX_BB_SOURCES = 4;
static const CSUInt32 FIRST_BB_SOURCE = 0;
static const CSUInt32  LAST_BB_SOURCE = 3;

extern RFAPI_LINKSPEC const CSChar* GetNoiseSourceIndexString(SourceIndex source);
extern RFAPI_LINKSPEC const CSChar* GetNoiseSourceIndexNiceString(SourceIndex source);
extern RFAPI_LINKSPEC SourceIndex GetNoiseSourceIndex(const CSChar* sourceString);
static const SourceIndex SOURCE_NOISE1  = 0;
static const SourceIndex SOURCE_NOISE2  = 1;
static const SourceIndex SOURCE_NOISE3  = 2;
static const SourceIndex SOURCE_NOISE4  = 3;
static const SourceIndex SOURCE_NOISE5  = 4;
static const SourceIndex SOURCE_NOISE6  = 5;
static const SourceIndex SOURCE_NOISE7  = 6;
static const SourceIndex SOURCE_NOISE8  = 7;
static const CSUInt32 MAX_NOISE_SOURCES = 8;

/*============================================================*
    Trigger Sources
 *============================================================*/

typedef CSUInt32 TriggerSource;
extern RFAPI_LINKSPEC const CSChar* GetTriggerSourceString(TriggerSource triggerSource);
extern RFAPI_LINKSPEC TriggerSource GetTriggerSource(const CSChar* triggerSourceString);

static const TriggerSource TS_TRIGGER_IN = 0;   // forward trigger when received 
static const TriggerSource TS_WAVEFORM = 1;     // trigger based on waveform address
static const TriggerSource TS_INVALID = 2;      // invalid 

/*============================================================*
    Waveform stop and trigger address constants
 *============================================================*/

static const CSUInt32 WAVE_STOP_ADDRESS_END_OF_WAVE = 0xffffffee;
static const CSUInt32 WAVE_TRIG_ADDRESS_20_PERCENT  = 0xffffffdd;

/*============================================================*
    Waveform start modes
    This determines which envent will cause a waveform
    in a stimulus to begin playing
 *============================================================*/

typedef CSUInt32 WaveformStartMode;
extern RFAPI_LINKSPEC const CSChar* GetWaveformStartModeString(WaveformStartMode waveformStartMode);
extern RFAPI_LINKSPEC WaveformStartMode GetWaveformStartMode(const CSChar* waveformStartModeString);

static const WaveformStartMode WSM_UNTRIGGERED = 0; // don't care
static const WaveformStartMode WSM_TRIGGER_IN = 1;  // start waveform playing when trigger is received
static const WaveformStartMode WSM_INVALID = 2;     // invalid value

/*============================================================*
    Trigger Events
 *============================================================*/

typedef CSUInt32 TriggerEvent;
extern RFAPI_LINKSPEC const CSChar* GetTriggerEventString(TriggerEvent triggerEvent);
extern RFAPI_LINKSPEC TriggerEvent GetTriggerEvent(const CSChar* triggerEventString);

static const TriggerEvent TRIGGER_DUT        = 0;   // (external - from the DUT)   
static const TriggerEvent TRIGGER_BB         = 1;    // From BB AWG 
static const TriggerEvent TRIGGER_RF         = 2;   // From RF IQ
static const TriggerEvent TRIGGER_ON_EXECUTE = 3;   // Trigger when execute occurs (Synchronous)
static const TriggerEvent TRIGGER_MAX_EVENT  = 4;

/*============================================================*
    Trigger Consumers
 *============================================================*/

typedef CSUInt32 TriggerConsumer;
extern RFAPI_LINKSPEC const CSChar* GetTriggerConsumerString(TriggerConsumer triggerConsumer);
extern RFAPI_LINKSPEC TriggerConsumer GetTriggerConsumer(const CSChar* triggerConsumerString);

static const TriggerConsumer CONSUMER_NONE  = 0; // clear routing for the trigger event
static const TriggerConsumer CONSUMER_DUT   = 1; // route to the DUT   
static const TriggerConsumer CONSUMER_BB    = 2; // route to BB AWG/RX
static const TriggerConsumer CONSUMER_RF    = 4; // Route to RF IQ/RX
static const TriggerConsumer CONSUMER_ALL   = 7; // route to all

/*============================================================*
    PowerMeter Index
 *============================================================*/

typedef CSUInt32 PowerMeterIndex;
static const PowerMeterIndex POWER_METER_1 = 0;
static const PowerMeterIndex POWER_METER_2 = 1;
static const PowerMeterIndex POWER_METER_3 = 2;
static const PowerMeterIndex POWER_METER_4 = 3;
static const CSUInt32 MAX_POWER_METERS = 4;


/*============================================================*
    Impedance options for baseband receivers
 *============================================================*/
 
typedef enum
{
    BB_200_OHM = 0,
    BB_1_MEGAOHM = 1,
    BB_INVALID_IMPEDANCE
} BBImpedance;
static const BBImpedance LAST_BB_IMPEDANCE = BB_1_MEGAOHM;
static const unsigned NUM_BB_IMPEDANCES = 2;

extern RFAPI_LINKSPEC const CSChar* GetBBImpedanceString(BBImpedance bbImpedance);
extern RFAPI_LINKSPEC BBImpedance GetBBImpedance(const CSChar* BBImpedanceString);
extern RFAPI_LINKSPEC BBImpedance GetBBImpedance(const CSDataTree* tree);

typedef enum {diff4v = 0, diff3v = 1, diff1v = 2} BtbAwgGainEnum;

#define LAST_AWG_GAIN diff1v
#define NUM_AWG_GAINS 3
#define DONT_CARE_BTB_AWG_GAIN diff4v

typedef enum {diff200mv = 0, diff90mv = 1, diff300mv = 2, diff1000mv = 3, diff2500mv = 4}
    BtbAcpGainEnum;

#define LAST_ACP_GAIN diff2500mv
#define NUM_ACP_GAINS 5
#define DONT_CARE_BTB_ACP_GAIN diff200mv


extern RFAPI_LINKSPEC BtbAcpGainEnum GetBtbAcpGainEnum(CSDataTree *tree);
extern RFAPI_LINKSPEC BtbAwgGainEnum GetBtbAwgGainEnum(CSDataTree *tree);
extern RFAPI_LINKSPEC const CSChar*  GetAcpGainString(BtbAcpGainEnum acpGain);
extern RFAPI_LINKSPEC const CSChar*  GetAwgGainString(BtbAwgGainEnum awgGain);


/*============================================================*
    Correction modes
    Gets and Sets are done through RFMeasurementHost
 *============================================================*/

static const CSUInt32 CORRECT_NONE                          = 0;

static const CSUInt32 CORRECT_RF_SOURCE                     = 0x000001;
static const CSUInt32 CORRECT_RF_RECEIVER_IF                = 0x000010;
static const CSUInt32 CORRECT_RF_RECEIVER_RF                = 0x000020;
static const CSUInt32 CORRECT_RF_VECTOR                     = 0x000040;

static const CSUInt32 CORRECT_RF_IQ_PHASE                   = 0x000002;
static const CSUInt32 CORRECT_RF_IQ_GAIN                    = 0x000004;

static const CSUInt32 CORRECT_BB_AWG_DC_OFFSET              = 0x000100;
static const CSUInt32 CORRECT_BB_AWG_PHASE                  = 0x000200;
static const CSUInt32 CORRECT_BB_AWG_GAIN                   = 0x000400;

// for cal use only (do not add to CORRECT_BB_AWG_ALL)
static const CSUInt32 CORRECT_BB_AWG_CLIENT_DC_OFFSET       = 0x000800;
// end for cal use only

static const CSUInt32 CORRECT_BB_ACP_DC_OFFSET              = 0x001000;
static const CSUInt32 CORRECT_BB_ACP_PHASE                  = 0x002000;
static const CSUInt32 CORRECT_BB_ACP_GAIN                   = 0x004000;
static const CSUInt32 CORRECT_BB_ACP_GAIN_APPROX            = 0x008000; // less accurate, faster time-domain correction (does not allow phase correct)

static const CSUInt32 CORRECT_NOISE                         = 0x010000;

static const CSUInt32 CORRECT_ALLOW_INTERPOLATION           = 0x020000; // Deprecated. Should use CORRECT_ALLOW_POWER_INTERPOLATION
static const CSUInt32 CORRECT_ALLOW_POWER_INTERPOLATION     = 0x020000;
static const CSUInt32 CORRECT_ALLOW_FREQUENCY_INTERPOLATION = 0x040000  // Must have power interp on with freq interp
                                                            | CORRECT_ALLOW_POWER_INTERPOLATION;

// simplified versions

static const CSUInt32 CORRECT_RF_IQ_ALL = CORRECT_RF_IQ_PHASE
                                        | CORRECT_RF_IQ_GAIN;

static const CSUInt32 CORRECT_RF_ALL        = CORRECT_RF_SOURCE
                                            | CORRECT_RF_IQ_ALL
                                            | CORRECT_RF_RECEIVER_IF
                                            | CORRECT_RF_RECEIVER_RF
                                            | CORRECT_RF_VECTOR;

static const CSUInt32 CORRECT_RF_RECEIVER_ALL = CORRECT_RF_RECEIVER_IF
                                              | CORRECT_RF_RECEIVER_RF;

static const CSUInt32 CORRECT_BB_AWG_ALL    = CORRECT_BB_AWG_DC_OFFSET
                                            | CORRECT_BB_AWG_PHASE
                                            | CORRECT_BB_AWG_GAIN;

static const CSUInt32 CORRECT_BB_ACP_ALL    = CORRECT_BB_ACP_DC_OFFSET
                                            | CORRECT_BB_ACP_PHASE
                                            | CORRECT_BB_ACP_GAIN;

static const CSUInt32 CORRECT_BB_ALL        = CORRECT_BB_AWG_ALL | CORRECT_BB_ACP_ALL;

static const CSUInt32 CORRECT_ALL           = CORRECT_RF_ALL | CORRECT_BB_ALL;


extern RFAPI_LINKSPEC inline CSBoolean IsRFSourceCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_SOURCE) != 0;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFReceiverIFCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_RECEIVER_IF) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFReceiverRFCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_RECEIVER_RF) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFReceiverVectorCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_VECTOR) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsPowerInterpolationOn(CSUInt32 mask){return (mask & CORRECT_ALLOW_POWER_INTERPOLATION) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsFrequencyInterpolationOn(CSUInt32 mask){return (mask & CORRECT_ALLOW_FREQUENCY_INTERPOLATION) == CORRECT_ALLOW_FREQUENCY_INTERPOLATION;}
extern RFAPI_LINKSPEC inline CSBoolean IsNoiseCorrectionOn(CSUInt32 mask){return (mask & CORRECT_NOISE) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFIQAllCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_IQ_ALL) == CORRECT_RF_IQ_ALL ;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFIQPhaseCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_IQ_PHASE) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsRFIQGainCorrectionOn(CSUInt32 mask){return (mask & CORRECT_RF_IQ_GAIN) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBAWGDCOffsetCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_AWG_DC_OFFSET) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBAWGPhaseCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_AWG_PHASE) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBAWGGainCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_AWG_GAIN) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBAWGClientDcOffsetOn(CSUInt32 mask){return (mask & CORRECT_BB_AWG_CLIENT_DC_OFFSET) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBACPDCOffsetCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_ACP_DC_OFFSET) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBACPPhaseCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_ACP_PHASE) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBACPGainCorrectionOn(CSUInt32 mask){return (mask & CORRECT_BB_ACP_GAIN) != 0 ;}
extern RFAPI_LINKSPEC inline CSBoolean IsBBACPGainApproxOn(CSUInt32 mask){return (mask & CORRECT_BB_ACP_GAIN_APPROX) != 0 ;}

extern RFAPI_LINKSPEC inline void SetRFSourceCorrectionOn(CSUInt32& mask){mask |= CORRECT_RF_SOURCE;}
extern RFAPI_LINKSPEC inline void SetRFReceiverIFCorrectionOn(CSUInt32& mask){mask |= CORRECT_RF_RECEIVER_IF;}
extern RFAPI_LINKSPEC inline void SetRFReceiverRFCorrectionOn(CSUInt32& mask){mask |= CORRECT_RF_RECEIVER_RF;}
extern RFAPI_LINKSPEC inline void SetRFReceiverVectorCorrectionOn(CSUInt32& mask){mask |= CORRECT_RF_VECTOR;}
extern RFAPI_LINKSPEC inline void SetPowerInterpolationOn(CSUInt32& mask){mask |= CORRECT_ALLOW_POWER_INTERPOLATION;}
extern RFAPI_LINKSPEC inline void SetFrequencyInterpolationOn(CSUInt32& mask){mask |= CORRECT_ALLOW_FREQUENCY_INTERPOLATION;}
extern RFAPI_LINKSPEC inline void SetNoiseCorrectionOn(CSUInt32& mask){mask |= CORRECT_NOISE;}
extern RFAPI_LINKSPEC inline void SetRFIQPhaseCorrectionOn(CSUInt32& mask){mask |= CORRECT_RF_IQ_PHASE;}
extern RFAPI_LINKSPEC inline void SetRFIQGainCorrectionOn(CSUInt32& mask) {mask |= CORRECT_RF_IQ_GAIN;}
extern RFAPI_LINKSPEC inline void SetBBAWGDCOffsetCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_AWG_DC_OFFSET;}
extern RFAPI_LINKSPEC inline void SetBBAWGPhaseCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_AWG_PHASE;}
extern RFAPI_LINKSPEC inline void SetBBAWGGainCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_AWG_GAIN;}
extern RFAPI_LINKSPEC inline void SetBBAWGClientDcOffsetOn(CSUInt32& mask){mask |= CORRECT_BB_AWG_CLIENT_DC_OFFSET;}
extern RFAPI_LINKSPEC inline void SetBBACPDCOffsetCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_ACP_DC_OFFSET;}
extern RFAPI_LINKSPEC inline void SetBBACPPhaseCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_ACP_PHASE;}
extern RFAPI_LINKSPEC inline void SetBBACPGainCorrectionOn(CSUInt32& mask){mask |= CORRECT_BB_ACP_GAIN;}
extern RFAPI_LINKSPEC inline void SetBBACPGainApproxOn(CSUInt32& mask){mask |= CORRECT_BB_ACP_GAIN_APPROX;}

extern RFAPI_LINKSPEC CSString GetCorrectionAsString(CSUInt32 mask);
extern RFAPI_LINKSPEC CSUInt32 GetCorrectionFromString(const CSChar* string);

/*============================================================*
    Debug modes
 *============================================================*/

typedef CSUInt32 DebugLevel;
extern RFAPI_LINKSPEC const CSChar* GetDebugLevelString(DebugLevel debugLevel);
extern RFAPI_LINKSPEC const CSChar* GetDebugLevelDEFINEString(DebugLevel debugLevel);
extern RFAPI_LINKSPEC DebugLevel GetDebugLevel(const CSChar* debugLevelString);
static const DebugLevel DEBUG_LEVEL_0 = 0;    
static const DebugLevel DEBUG_LEVEL_1 = 1;    
static const DebugLevel DEBUG_LEVEL_2 = 2;    
static const DebugLevel DEBUG_LEVEL_3 = 3;    
static const DebugLevel DEBUG_LEVEL_4 = 4;    
static const DebugLevel DEBUG_INVALID = 5;

/*============================================================*
    DDC modes/Receiver modes
 *============================================================*/

typedef CSUInt32 DDCMode;
extern RFAPI_LINKSPEC const CSChar* GetDDCModeString(DDCMode ddcMode);
extern RFAPI_LINKSPEC const CSChar* GetDDCModeDEFINEString(DDCMode ddcMode);
extern RFAPI_LINKSPEC const CSUInt32 GetDDCModeDecimationFactor(DDCMode ddcMode);
extern RFAPI_LINKSPEC DDCMode GetDDCMode(const CSChar* DDCModeString);
static const DDCMode DDC_DISABLED = 0;    
static const DDCMode DDC_MODE_1 = 1;    
static const DDCMode DDC_MODE_2 = 2;    
static const DDCMode DDC_MODE_3 = 3;    
static const DDCMode DDC_INVALID = 4;

typedef CSUInt32 ReceiverMode;
extern RFAPI_LINKSPEC const CSChar* GetReceiverModeString(ReceiverMode receiverMode);
extern RFAPI_LINKSPEC const CSChar* GetReceiverModeKeyword(ReceiverMode receiverMode);    // for datatree
extern RFAPI_LINKSPEC ReceiverMode GetReceiverMode(const CSChar* receiverModeString);
extern RFAPI_LINKSPEC ReceiverMode GetReceiverMode(CSBoolean wideband, CSBoolean rf, DDCMode ddcMode);
static const ReceiverMode WB_DDC_OFF   = 0;
static const ReceiverMode WB_DDC_MODE1 = 1;
static const ReceiverMode WB_DDC_MODE2 = 2;
static const ReceiverMode WB_DDC_MODE3 = 3;
static const ReceiverMode NB_DDC_OFF   = 4;
static const ReceiverMode NB_DDC_MODE1 = 5;
static const ReceiverMode NB_DDC_MODE2 = 6;
static const ReceiverMode NB_DDC_MODE3 = 7;
static const ReceiverMode BB_DDC_OFF   = 8;
static const ReceiverMode BB_DDC_MODE1 = 9;
static const ReceiverMode BB_DDC_MODE2 = 10;
static const ReceiverMode BB_DDC_MODE3 = 11;
static const CSUInt32 MAX_RECEIVER_MODES = 12;
static const CSUInt32 INVALID_RECEIVER_MODE = 12;

/*============================================================*
    EVM standards
 *============================================================*/

typedef CSUInt32 EVMStandard;
extern RFAPI_LINKSPEC const CSChar* GetEVMStandardString(EVMStandard evmStandard);
extern RFAPI_LINKSPEC EVMStandard GetEVMStandard(const CSChar* evmStandardString);
static const EVMStandard EVM_STANDARD_80211A    = 0;
static const EVMStandard EVM_STANDARD_80211B    = 1;
static const EVMStandard EVM_STANDARD_GSM       = 2;
static const EVMStandard EVM_STANDARD_EDGE      = 3;
static const EVMStandard EVM_STANDARD_PHS       = 4;
static const EVMStandard EVM_STANDARD_INVALID   = 5;

/*============================================================*
    General configuration/maxes
 *============================================================*/

static const CSUInt32 MAX_VOLT_METERS = 1;
static const CSUInt32 MAX_PCI_SLOTS = 7;       // Maximum available slots on our backplane.
static const CSUInt32 MAX_RF_IQ_BOARDS = 1;
static const CSUInt32 MAX_IF_MUX_MODULES = 2;
static const CSUInt32 MAX_ATTENUATION_LEVELS = 32;
static const CSUInt32 MAX_DFT_FREQUENCIES = 32;
static const CSUInt32 POWER_MAX_BANDS = 32;

/*============================================================*
    Receiver commands
    This is similar to an OTB command, except that all string
    commands will use this command number. Therefore this number
    should be way above any known OTB value.
    This number MUST be above OTB_MAX_INDEX
 *============================================================*/
static const CSUInt32 RX_STRING_COMMAND = 0xff;

/*============================================================*
    Test member alignment
 *============================================================*/
extern RFAPI_LINKSPEC void CSTestAlignment
(
    const void* p,
    int size,
    CSChar* memberName
);

/*============================================================*
    Test the size of an object
 *============================================================*/
extern RFAPI_LINKSPEC void CSTestSize
(
    int actualSize,
    int alignment,
    CSChar* memberName
);

/*============================================================*
    Returns "On" or "Off"
 *============================================================*/
extern RFAPI_LINKSPEC const char* GetOnOffString
(
    CSBoolean isOn
);

/*============================================================*
    Returns "True" or "False"
 *============================================================*/
extern RFAPI_LINKSPEC const char* GetBooleanString
(
    CSBoolean isTrue
);


static const CSUInt32 MAX_MEAS_NAME_SIZE = 64;
static const CSUInt32 MAX_MEAS_AVERAGES = 1000;

#define MAX_COMMAND_SIZE 1024
#define INST_DEFAULT_PORT 7577
#define MAX_ACPR_BANDS  9

typedef CSUInt32 InjectionType;
static const InjectionType INJECT_UNCORRECTED_TD = 1;
static const InjectionType INJECT_UNCORRECTED_FD = 2;
static const InjectionType INJECT_CORRECTED_FD = 3;
static const InjectionType INJECT_FUDGED_ACQDATA = 4;
/*============================================================*
    Injection of data
 *============================================================*/
typedef enum
{
    CS_INJECT_TD = 1,
    CS_INJECT_UNCORRECTED_FD,
    CS_INJECT_CORRECTED_FD,
    CS_INJECT_FORCED,
    CS_INJECT_MAX
} CSInjectionType;

extern RFAPI_LINKSPEC const CSChar* GetInjectionTypeString(CSInjectionType type);
extern RFAPI_LINKSPEC CSInjectionType GetInjectionType(const CSChar* injectionString);


#define ALIGNMENT_BYTES 8
#define TEST_ALIGN(a) CSTestAlignment(&(a), sizeof(a), #a)
#define TEST_ALIGN2(a,b) CSTestAlignment(&(a), (b), #a)
#define TEST_SIZE(a) CSTestSize(sizeof(a), ALIGNMENT_BYTES, #a)

#define CS_ZERO(a) memset((a), 0, sizeof(a))

extern RFAPI_LINKSPEC CSBoolean runningOnHost;


extern RFAPI_LINKSPEC CSUInt32 GetHighSensitivityPathAttenuation
(
    CSFloat32 maxExpectedPower
);


extern RFAPI_LINKSPEC CSUInt32 GetMeasurePathAttenuation
(
    CSFloat32 maxExpectedPower
);

#define NOT_IMPLEMENTED throw new CSStatus(CS_NOT_IMPLEMENTED, "Function not implemented", "");

static const CSUInt32 MAX_MULTISITE_SITES = 4;

#endif

