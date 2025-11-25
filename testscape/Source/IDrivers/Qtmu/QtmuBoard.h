//--------------------------------------------------------------------------------------------------------------------
//	QtmuBoard.h
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-02-??       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Qtmu board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef QtmuBoard_H
#define QtmuBoard_H

#include "TestHeadBoard.h"
#include "FXTmuBoard.h"
#include "Source/IDrivers/Qtmu/FXTmuRegisters.h"
#include "QtmuRegisters.h"

#define QTMU_HS_KEY 0x0F0F0F0F

// General QTMU and FX TMU board definitions

#define QTMU_PART_NUMBER                    1045
#define QTMP_PART_NUMBER                    1111
#define QTMPX_PART_NUMBER                   1568
#define QTMU_PART_NUMBER_STRING             "974-1045"
// QTMP is a QTMU with a few new features.
#define QTMP_PART_NUMBER_STRING             "974-1111"
#define QTMPX_PART_NUMBER_STRING            "979-1568"
#define QTMU_BOARD_ID                       QTMU_PART_NUMBER
#define QTMP_BOARD_ID                       QTMP_PART_NUMBER
#define QTMPX_BOARD_ID                      QTMPX_PART_NUMBER
#define QTMU_RIDER_CARDS_PER_BOARD          2 // TMU-A and TMU-B
#define QTMU_TMUA                           0
#define QTMU_TMUB                           1

#define QTMU_SIGNAL_INPUT_PER_TMU_CHANNEL  2 // Start and Stop paths
#define QTMU_TRIGGER_INPUT_PER_TMU_CHANNEL 1 // Trigger  path

#define QTMU_CHANNELS_PER_BOARD            4
#define QTMU_SIGNAL_INPUTS_PER_CHANNEL     QTMU_SIGNAL_INPUT_PER_TMU_CHANNEL
#define QTMU_TRIGGER_INPUTS_PER_CHANNEL    QTMU_TRIGGER_INPUT_PER_TMU_CHANNEL 
#define QTMU_TOTAL_INPUTS_PER_CHANNEL      (QTMU_SIGNAL_INPUTS_PER_CHANNEL+QTMU_TRIGGER_INPUTS_PER_CHANNEL)
#define QTMU_PATHS_PER_CHANNEL             4  // Direct, Indirect, Buffered 25V, Buffered 100V
#define QTMU_FILTERED_PATHS_PER_CHANNEL    3  // Indirect, Buffered 25V, Buffered 100V
#define QTMU_DACS_PER_CHANNEL              6  // Start, Start Hyst, Stop, Stop Hyst, Trigger, Trigger Hyst
#define QTMU_COMPARATORS_PER_BOARD         10
#define QTMU_SIGNAL_INPUTS_PER_BOARD       (QTMU_SIGNAL_INPUTS_PER_CHANNEL*QTMU_CHANNELS_PER_BOARD)
#define QTMU_TRIGGER_INPUTS_PER_BOARD      (QTMU_TRIGGER_INPUTS_PER_CHANNEL*QTMU_CHANNELS_PER_BOARD)
#define QMTU_TED_MUX_INPUTS                2
#define QMTU_EDGES                         4
#define QMTU_ACAMS                         4
#define QTMU_TOTAL_INPUTS_PER_BOARD        (QTMU_TOTAL_INPUTS_PER_CHANNEL*QTMU_CHANNELS_PER_BOARD)



// Buffered path filter definitions

#define QTMU_FILTER_MIN            0.0
#define QTMU_FILTER_MAX            10.0E6
#define QTMU_FILTER_DEFAULT        QTMU_FILTER_MAX
#define QTMU_FILTERS_PER_CHANNEL   3 // 100KHz, 1MHz, 10MHz

// Max/Min values

#define QTMU_MAX_CALPOT_SETTING    255

#define QTMU_MIN_BUFFERED_PATH_VOLTAGE        (-15.0)
#define QTMU_MAX_BUFFERED_PATH_VOLTAGE        (100.0)

#define QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE    (-5.0)
#define QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE    (25.0)
#define QTMU_BUFFERED_PATH_25V_RANGE          (QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE-QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE)
#define QTMU_BUFFERED_PATH_25V_OFFSET         (-10.16573) // Calculated values
#define QTMU_BUFFERED_PATH_25V_ATTENUATION    (154.9881E-3)
 
#define QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE   (-15.0)
#define QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE   (100.0)
#define QTMU_BUFFERED_PATH_100V_RANGE         (QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE-QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE)
#define QTMU_BUFFERED_PATH_100V_OFFSET        (-42.5) // Calculated value
#define QTMU_BUFFERED_PATH_100V_ATTENUATION   (44.23827E-3)

#define QTMU_BUFFERED_PATH_25V_NOM_TRIM       (169) 
#define QTMU_BUFFERED_PATH_100V_NOM_TRIM    (173)  // Calculated nominal setting

#define QTMU_MIN_DIRECT_PATH_VOLTAGE          (-2.5)
#define QTMU_MAX_DIRECT_PATH_VOLTAGE          (2.5)
#define QTMU_DIRECT_PATH_RANGE                (QTMU_MAX_DIRECT_PATH_VOLTAGE-QTMU_MIN_DIRECT_PATH_VOLTAGE)


#define QTMU_DEFAULT_MIN_VOLTAGE        0.0
#define QTMU_DEFAULT_MAX_VOLTAGE        0.0

#define QTMU_MIN_VOH                    -15.0
#define QTMU_MAX_VOH                    100.0
#define QTMU_MIN_VOH_HYST               0.0
#define QTMU_MAX_VOH_HYST               258.0E-3
#define QTMU_MIN_VOL                    QTMU_MIN_VOH
#define QTMU_MAX_VOL                    QTMU_MAX_VOH
#define QTMU_MIN_VOL_HYST               QTMU_MIN_VOH_HYST
#define QTMU_MAX_VOL_HYST               QTMU_MAX_VOH_HYST
#define QTMU_MIN_VTRIG                  QTMU_MIN_VOH
#define QTMU_MAX_VTRIG                  QTMU_MAX_VOH
#define QTMU_MIN_VTRIG_HYST             QTMU_MIN_VOH_HYST
#define QTMU_MAX_VTRIG_HYST             QTMU_MAX_VOH_HYST

#define QTMU_VREF                       2.5
#define QTMU_PAD_FACTOR                 710.29E-3
#define QTMU_LEVEL_DAC_BITS             12
#define QTMU_LEVEL_DAC_CODES            (1<<QTMU_LEVEL_DAC_BITS)
#define QTMU_HYST_DAC_BITS              12
#define QTMU_HYST_DAC_CODES             (1<<QTMU_HYST_DAC_BITS)
#define QTMU_LEVEL_DAC_DELAY            15     // in uS
#define QTMU_MIN_USER_HYSTERESIS        1.0E-3  // in Volts
#define QTMU_MIN_HYSTERESIS             27.5E-6 // in Volts
#define QTMU_RELAY_DELAY                500    // in uS
#define QTMU_SELF_TEST_PERIOD           30.0E-9 // in seconds
#define QTMU_SELF_TEST_HIGH_VOLTAGE     5.0    // in Volts
#define QTMU_BOARD_RESET_DELAY          3000000 // in uS

#define QTMU_MAX_25V_HYST               500.0E-3    // in Volts
#define QTMU_MAX_100V_HYST              2.0     // in Volts 
#define QTMU_MAX_DIRECT_PATH_HYST       100.0E-3    // in Volts   

#define QTMU_MAX_SYNCBUS_LINE      8

#define QTMU_NOMINAL_LEVEL_GAIN    1.0
#define QTMU_NOMINAL_LEVEL_OFFSET  0.0
#define QTMU_NOMINAL_HYST_GAIN    1.0
#define QTMU_NOMINAL_CAL_VALUE  0.0

#ifdef __cplusplus // Required for compatibility with CVI

extern const unsigned int qtmu_analog_front_register_offset[QTMU_TOTAL_INPUTS_PER_BOARD];

enum	eQtmuLevelDAC	
{ 
    InputA_Start = 0,
    InputA_StartHyst = 1,
    InputA_Stop = 2,
    InputA_StopHyst = 3,
    InputB_Start = 4,
    InputB_StartHyst = 5,
    InputB_Stop = 6,
    InputB_StopHyst = 7,
    Trigger = 8,
    TriggerHyst = 9,
	InvalidDAC = 10  //this is used for array sizing
} ;

// SPR 123952:  change several inline functions to regular compiled functions,
// to prevent linker warnings in CentOS 4.6.
enum eQtmuLevelDAC& operator++(eQtmuLevelDAC& DAC, int);

enum eQtmuInputType { SignalInput,
                      TriggerInput };
                      
enum eQtmuCalInputType { Start,
                         Stop
                         };  //used in calibration                   
                      
enum eQtmuSelfArm { SelfArmStart,
                     SelfArmStop
                         };  //used in trigger modes   

enum eQtmuInputSource { DUT,
                        Calbus };

enum eQtmuPath { DirectPath = 0,
                 IndirectPath = 1,
                 BufferedPath_25V = 2,
                 BufferedPath_100V = 3,
                 TimeBusPath = 4,
                 BufferedPath = 5,
                 PathDisconnected = 6,
                 InvalidPath = 7
                 };

// SPR 123952:  change several inline functions to regular compiled functions,
// to prevent linker warnings in CentOS 4.6.
enum eQtmuPath& operator++(eQtmuPath& path, int);


enum eQtmuFilter { Filter100KHz = 0,
                   Filter1MHz = 1,
                   Filter10MHz = 2,
                   FilterOpen = 3,
                   FilterNotSpecified = 4,
                   InvalidFilter = 5
			}   ;

// SPR 123952:  change several inline functions to regular compiled functions,
// to prevent linker warnings in CentOS 4.6.
enum eQtmuFilter& operator++(eQtmuFilter& filter, int);


enum eQtmuCalpotRegister { wiperA,
                           wiperB };

enum eQtmuMeasurementMode { InvalidMode,
                            ModeNotSelected,
                            RiseMode,
                            FallMode,
                            PulseWidthMode,
                            FrequencyMode,
                            PeriodMode,
                            DutyCycleMode,
                            DelayMode,
                            TEDMode };

enum eQtmuEdge { EdgeNotSelected,
                 RisingEdge,
                 FallingEdge };
                 
enum QtmuTedCalibrationEdge { First_Rising_Rising,
                              First_Rising_Falling,
                              First_Falling_Rising,
                              First_Falling_Falling, 
                              InvalidEdge};

// SPR 123952:  change several inline functions to regular compiled functions,
// to prevent linker warnings in CentOS 4.6.
enum QtmuTedCalibrationEdge& operator++(QtmuTedCalibrationEdge& edge, int);


enum eQtmuThreshold { ThresholdNotSelected, 
                      Voh,
                      Vol };

enum eQtmuArmingMode { ArmNotSelected,
                       ArmImmediate,
                       ArmSelf,
                       ArmStartPath,
                       ArmStopPath,
                       ArmTriggerPath,
                       ArmSyncBus };

enum eQtmuArmWindow { ArmWindowNotSelected,
                      ArmHighWindow,
                      ArmLowWindow };

enum eQtmuTimeFormat { TimeAbsolute,
                       TimeRelative };

union huge_value {
  unsigned int contents;
  struct {
    unsigned short lsw;
    unsigned short msw;
  } words;
};

struct QtmuRiseParameters {
  unsigned int Samples;
};

struct QtmuFallParameters {
  unsigned int Samples;
};

struct QtmuPulseWidthParameters {
  unsigned int     Samples;
  eQtmuEdge         StartEdge;
  eQtmuThreshold    StartThreshold;
  eQtmuThreshold    StopThreshold;

};

struct QtmuFrequencyParameters {
  unsigned int     Samples;
  eQtmuEdge         StartEdge;
  eQtmuThreshold    StartThreshold;
  bool              MuxMode;
  unsigned int     EventsPerSample;

};

struct QtmuPeriodParameters {
  unsigned int     Samples;
  eQtmuEdge         StartEdge;
  eQtmuThreshold    StartThreshold;
  bool              MuxMode;
  unsigned int     EventsPerSample;

};

struct QtmuDutyCycleParameters {
  unsigned int     Samples;
  eQtmuEdge         StartEdge;
  eQtmuThreshold    StartThreshold;
  bool              MuxMode;
  unsigned int     EventsPerSample;
};

struct QtmuDelayParameters {
  unsigned int         Samples;
  eQtmuEdge             StartEdge;
  eQtmuThreshold        StartThreshold;
  eQtmuEdge             StopEdge;
  eQtmuThreshold        StopThreshold;
  unsigned int         ReferenceChannel;
};

struct QtmuTEDParameters {
  unsigned int     Events;
  eQtmuTimeFormat   TimeFormat;
  eQtmuEdge         StartEdge;
  eQtmuThreshold    Threshold;
  bool              SynchronousMode;
  bool              MuxMode;
};

struct QtmuArmImmediateParameters {
};

struct QtmuArmSelfParameters {
  eQtmuEdge        ArmingEdge;
  eQtmuSelfArm     ArmingPath;
};

struct QtmuArmStartParameters {
  eQtmuEdge        ArmingEdge;
};

typedef QtmuArmStartParameters QtmuArmStopParameters;

struct QtmuArmTriggerParameters {
  eQtmuEdge        ArmingEdge;
  unsigned int     TriggerChannel;
};

struct QtmuArmSyncBusParameters {
  eQtmuEdge        ArmingEdge;
  unsigned int     SyncBusLine;
};

struct QtmuArmParameters {
  eQtmuArmingMode ArmingMode;
  union {
    QtmuArmImmediateParameters ArmImmediateParameters;
    QtmuArmSelfParameters      ArmSelfParameters;
    QtmuArmStopParameters      ArmStopParameters;
    QtmuArmStartParameters     ArmStartParameters;
    QtmuArmTriggerParameters   ArmTriggerParameters;
    QtmuArmSyncBusParameters   ArmSyncBusParameters;
  } ArmingParameters;
  double          TimeDelay;
  unsigned int    EventDelay;
};
  
struct QtmuInputState
{
  eQtmuInputType    InputType;
  eQtmuInputSource  InputSource;
  eQtmuPath         ConnectedPath;
  eQtmuFilter       SelectedFilter;
  double            MinVoltage;
  double            MaxVoltage; 
  int               PinNumber;  // Envision resource number.
  int               GDTStartPin;  
  int               GDTStopPin;  
  double            Results;
  double            Min;
  double            Mean;
  double            Max;
  double            Stddev; 
    
  union {
    struct  {
      double               voh;
      double               vol;
      double               voh_hyst;
      double               vol_hyst;
      eQtmuMeasurementMode MeasurementMode;
      union {
        QtmuRiseParameters         RiseParameters;
        QtmuFallParameters         FallParameters;
        QtmuPulseWidthParameters   PulseWidthParameters;
        QtmuFrequencyParameters    FrequencyParameters;
        QtmuPeriodParameters       PeriodParameters;
        QtmuDutyCycleParameters    DutyCycleParameters;
        QtmuDelayParameters        DelayParameters;
        QtmuTEDParameters          TEDParameters;
      } MeasurementParameters;
      QtmuArmParameters ArmParameters;
    } SignalState;

    struct {
      double          vtrig;
      double          trig_hyst;
    } TriggerState;
  } InputState;
};


struct QtmuHardwareStatus
{
  int m_key;
  QtmuInputState InputState[QTMU_TOTAL_INPUTS_PER_BOARD];
};


class INVENTORY_API QtmuShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
  void InputSource     (UINT pin, eQtmuInputSource InputSource)    { GetInputState(pin)->InputSource                             = InputSource;     }
  void ConnectedPath   (UINT pin, eQtmuPath ConnectedPath)         { GetInputState(pin)->ConnectedPath                           = ConnectedPath;   }
  void SelectedFilter  (UINT pin, eQtmuFilter SelectedFilter)      { GetInputState(pin)->SelectedFilter                          = SelectedFilter;  }
  void InputType       (UINT pin, eQtmuInputType InputType)        { GetInputState(pin)->InputType                               = InputType;       }
  void MinVoltage      (UINT pin, double MinVoltage)               { GetInputState(pin)->MinVoltage                              = MinVoltage;      } 
  void MaxVoltage      (UINT pin, double MaxVoltage)               { GetInputState(pin)->MaxVoltage                              = MaxVoltage;      } 
  void voh             (UINT pin, double voh)                      { GetInputState(pin)->InputState.SignalState.voh              = voh;             }
  void vol             (UINT pin, double vol)                      { GetInputState(pin)->InputState.SignalState.vol              = vol;             }
  void voh_hyst        (UINT pin, double voh_hyst)                 { GetInputState(pin)->InputState.SignalState.voh_hyst         = voh_hyst;        }
  void vol_hyst        (UINT pin, double vol_hyst)                 { GetInputState(pin)->InputState.SignalState.vol_hyst         = vol_hyst;        }
  void vtrig           (UINT pin, double vtrig)                    { GetInputState(pin)->InputState.TriggerState.vtrig           = vtrig;           }
  void trig_hyst       (UINT pin, double trig_hyst)                { GetInputState(pin)->InputState.TriggerState.trig_hyst       = trig_hyst;       }
  void MeasurementMode (UINT pin, eQtmuMeasurementMode mode)       { GetInputState(pin)->InputState.SignalState.MeasurementMode  = mode;            }
  void PinNumber       (UINT pin, int pinNumber)                   { GetInputState(pin)->PinNumber                               = pinNumber;      }
  void Results       (UINT pin, double results)                     { GetInputState(pin)->Results                               = results;      }
  void Min           (UINT pin, double min)                         { GetInputState(pin)->Min                                   = min;          }
  void Mean          (UINT pin, double mean)                        { GetInputState(pin)->Mean                                  = mean;         }
  void Max           (UINT pin, double max)                         { GetInputState(pin)->Max                                   = max;          }
  void Stddev        (UINT pin, double stddev)                      { GetInputState(pin)->Stddev                                = stddev;       }
  void GDTStartPin   (UINT pin, int pinNumber)                   { GetInputState(pin)->GDTStartPin                              = pinNumber;      }
  void GDTStopPin    (UINT pin, int pinNumber)                   { GetInputState(pin)->GDTStopPin                               = pinNumber;      }
 
  template<class ModeParameters>  void MeasurementParameters(UINT pin, ModeParameters *parameters) { memcpy(&(GetInputState(pin)->InputState.SignalState.MeasurementParameters), 
                                                                                                            parameters, 
                                                                                                            sizeof(ModeParameters)); }
  void ArmParameters(UINT pin, QtmuArmParameters *parameters) { memcpy(&(GetInputState(pin)->InputState.SignalState.ArmParameters), 
                                                                       parameters, 
                                                                       sizeof(QtmuArmParameters)); }
  eQtmuInputSource InputSource     (UINT pin)                    { return GetInputState(pin)->InputSource;                            }
  eQtmuPath        ConnectedPath   (UINT pin)                    { return GetInputState(pin)->ConnectedPath;                          }
  eQtmuFilter      SelectedFilter  (UINT pin)                    { return GetInputState(pin)->SelectedFilter;                         }
  eQtmuInputType   InputType       (UINT pin)                    { return GetInputState(pin)->InputType;                              }
  double           MinVoltage      (UINT pin)                    { return GetInputState(pin)->MinVoltage;                             } 
  double           MaxVoltage      (UINT pin)                    { return GetInputState(pin)->MaxVoltage;                             } 
  double           voh             (UINT pin)                    { return GetInputState(pin)->InputState.SignalState.voh;             }
  double           vol             (UINT pin)                    { return GetInputState(pin)->InputState.SignalState.vol;             }
  double           voh_hyst        (UINT pin)                    { return GetInputState(pin)->InputState.SignalState.voh_hyst;        }
  double           vol_hyst        (UINT pin)                    { return GetInputState(pin)->InputState.SignalState.vol_hyst;        }
  double           vtrig           (UINT pin)                    { return GetInputState(pin)->InputState.TriggerState.vtrig;          }
  double           trig_hyst       (UINT pin)                    { return GetInputState(pin)->InputState.TriggerState.trig_hyst;      }
  int              pinNumber       (UINT pin)                    { return GetInputState(pin)->PinNumber;                              }

  double           Results       (UINT pin)                      { return GetInputState(pin)->Results;                              }
  double           Min           (UINT pin)                      { return GetInputState(pin)->Min;                                  }                    
  double           Mean          (UINT pin)                      { return GetInputState(pin)->Mean;                                 }                 
  double           Max           (UINT pin)                      { return GetInputState(pin)->Max;                                  }                      
  double           Stddev        (UINT pin)                      { return GetInputState(pin)->Stddev;                               }                    

  eQtmuMeasurementMode MeasurementMode(UINT pin);
  template<class ModeParameters> ModeParameters*  MeasurementParameters(UINT pin) {
                                 return (ModeParameters *) &(GetInputState(pin)->InputState.SignalState.MeasurementParameters);}    
  QtmuArmParameters*  ArmParameters(UINT pin)                    { return &(GetInputState(pin)->InputState.SignalState.ArmParameters); }    

  //set and get functions for GDT panel
  eQtmuMeasurementMode   getMeasurementMode       (UINT pin)                { return GetInputState(pin)->InputState.SignalState.MeasurementMode;      }  
  eQtmuArmingMode        getArmMode       		  (UINT pin)                { return GetInputState(pin)->InputState.SignalState.ArmParameters.ArmingMode; } 
  double                 geResult            	  (UINT pin)                { return GetInputState(pin)->Results;}
  void                   setResult                (UINT pin, double result) {  GetInputState(pin)->Results = result;}

  void	setArmMode  (UINT pin, eQtmuArmingMode armMode )   { GetInputState(pin)->InputState.SignalState.ArmParameters.ArmingMode = armMode; } 

 int              GDTStartPin       (UINT pin)                    { return GetInputState(pin)->GDTStartPin;                              }
 int              GDTStopPin        (UINT pin)                    { return GetInputState(pin)->GDTStopPin;                              }

  QtmuShadow ();
  QtmuShadow (QtmuShadow&);
  QtmuShadow& operator = (QtmuShadow&);
  virtual ~QtmuShadow ();  
  QtmuHardwareStatus* GetHs (void);
  QtmuInputState *GetInputState(UINT pin) { return &(GetHs()->InputState[pin-1]); }
  void SetupHardwareStatus (char* ptr, BOOL initialize);
  BOOL HardwareStatusValid (void);
private:
  QtmuHardwareStatus* m_hs;        // Shared memory.
  QtmuHardwareStatus* m_altHs;
};


class INVENTORY_API QtmuCalFactors : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
  double GetLevelGain   (UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC);
  void   SetLevelGain   (UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double gain);
  double GetLevelOffset (UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC);
  void   SetLevelOffset (UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double offset);
  
  void  SetTrimpot25VCal(UINT pin,int value);
  int  GetTrimpot25VCal(UINT pin);
   void  SetTrimpot100VCal(UINT pin, int value);
  int  GetTrimpot100VCal(UINT pin); 
  void  SetDirectInputSkew(UINT pin, double value);              
  double  GetDirectInputSkew(UINT pin);  
  void  SetTriggerSkew(UINT pin, double value);              
  double  GetTriggerSkew(UINT pin);
  void  SetTedOffset(UINT pin, QtmuTedCalibrationEdge edge, double value);              
  double  GetTedOffset(UINT pin, QtmuTedCalibrationEdge edge); 
  void  SetTed160Offset(UINT pin, QtmuTedCalibrationEdge edge, UINT acam, double value);              
  double GetTed160Offset(UINT mux_input, QtmuTedCalibrationEdge edge, UINT acam);
  double GetHystGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC);
  double GetHystOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC);  
  void  SetHystGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double offset); 
  void  SetHystOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double offset);

  
  QtmuCalFactors();
  QtmuCalFactors(QtmuCalFactors&);
  QtmuCalFactors& operator = (QtmuCalFactors&);
  virtual ~QtmuCalFactors ();

  // Serialization support items
  void Serialize(CArchive& ar);
  void SerializeTextOut(CStdioFile& outFile);
  int SerializeTextIn(CStdioFile& inFile);
private:

  int    Trimpot_25V[QTMU_TOTAL_INPUTS_PER_BOARD];
  int    Trimpot_100V[QTMU_TOTAL_INPUTS_PER_BOARD]; 
  double Level_gain       [QTMU_CHANNELS_PER_BOARD][InvalidDAC][InvalidPath][InvalidFilter];
  double Level_offset     [QTMU_CHANNELS_PER_BOARD][InvalidDAC][InvalidPath][InvalidFilter];
  double Hysteresis_gain  [QTMU_CHANNELS_PER_BOARD][InvalidDAC][InvalidPath][InvalidFilter];
  double Hysteresis_offset[QTMU_CHANNELS_PER_BOARD][InvalidDAC][InvalidPath][InvalidFilter];  
  
  double DirectInpuSkew[QTMU_CHANNELS_PER_BOARD];
  double TriggerSkew[QTMU_CHANNELS_PER_BOARD];
  double TED_offset[QTMU_CHANNELS_PER_BOARD][QMTU_EDGES];
  double TED160_offset[QMTU_TED_MUX_INPUTS][QMTU_EDGES][QMTU_ACAMS];
  
};

class INVENTORY_API QtmuBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
  //    const QtmuShadow& GetShadow (void) const {return m_shadow;}
  QtmuBoard ();
  QtmuBoard (QtmuBoard&);
  QtmuCalFactors* CalFactors (void) {return &m_calfactors;}
  QtmuHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
  QtmuShadow* Shadow() { return &m_shadow; }

  BOOL IsRiderPresent  (UINT rider) const {return m_riderPresent[rider];}
  void SetRiderPresent (UINT rider, BOOL in) {m_riderPresent[rider] = in;}
  UINT GetRiderFPGARev (UINT rider) const {return m_riderFPGARev[rider];}
  void SetRiderFPGARev (UINT rider, UINT in) {m_riderFPGARev[rider] = in;}
        StiFlashHeader& ModRiderEEProm (UINT rider)       {return m_riderEEProm[rider];}
  const StiFlashHeader& GetRiderEEProm (UINT rider) const {return m_riderEEProm[rider];}
  void SetRiderEEProm (UINT rider, const StiFlashHeader& in) {m_riderEEProm[rider] = in;}
  
  // The methods below are specializations from the StiTestHeadBoard class.
  QtmuBoard& operator = (QtmuBoard&);
  virtual ~QtmuBoard ();
  void Serialize          (CArchive& ar);
  void SerializeCal       (CArchive& ar);     // Calibration factors.
  void SerializeCalTextOut(CStdioFile& outFile);
  int  SerializeCalTextIn (CStdioFile& inFile);
  void CopyCalFactors     (StiTestHeadBoard* testHeadBoard);
  BOOL IsRegisterIllegal      (UINT address);
  BOOL IsRegisterNoShadow     (UINT address);
  BOOL IsRegisterMustShadow   (UINT address);
  void ResetRegisterShadow    (void);  
  void SetHardwareStatusAddress (char* in, BOOL initialize);
  BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
  void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.PinNumber (pin, pinNumber);}

  void ShadowGDTStartPin(UINT pin, int pinNumber) {m_shadow.GDTStartPin (pin, pinNumber);}
  void ShadowGDTStopPin (UINT pin, int pinNumber) {m_shadow.GDTStopPin  (pin, pinNumber);}
private:
  BOOL m_riderPresent[2];
  UINT m_riderFPGARev[2];
  StiFlashHeader m_riderEEProm[2];
  QtmuShadow m_shadow;
  QtmuCalFactors m_calfactors;
  
};

enum eQtmuSelfTestWaveformMode { SelfTestFreeRunning,
                                 SelfTestLimited };

enum eQtmuSelfTestWaveformSource { SelfTestPulse,
                                   SelfTestSync };

enum eQtmuSelfTestWaveformDCMode { SelfTestHighCurrent,
                                   SelfTestHighVoltage,
                                   SelfTestLowVoltage };

struct QtmuSelfTestWaveformParameters {
  eQtmuSelfTestWaveformSource Source;
  eQtmuSelfTestWaveformDCMode DC_Mode;
  double                      Period;
  double                      PulseWidth;
  unsigned int                NumberOfPulses;
  eQtmuSelfTestWaveformMode   Mode;
};


   


#endif // __cplusplus


#endif
