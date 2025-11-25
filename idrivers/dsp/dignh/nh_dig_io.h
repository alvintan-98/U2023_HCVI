/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_DIG_IO_H
#define RFNH_DIG_IO_H

#include <string>
#include "nh_io.h"
#include "DetectorCalfactor.h"
#include "config/icpi_nighthawk/NightHawkGlobals.h"

#ifdef BOB
typedef enum
  {
    DIGNH_OFFSET_DUT,
    DIGNH_OFFSET_GND,
    DIGNH_OFFSET_INTERNAL,
    DIGNH_OFFSET_NONE
  } DIGNH_OFFSET_MODE;
#endif
/****************************************************************
 ****************************************************************
 *
 * class DIG_IO
 *
 **************************************************************
 ***************************************************************
 ******************************************************************/
class DIG_IO
{
public:

#define MIN_NH_DIG_CLOCK_FREQ 40e6
#define MAX_NH_DIG_CLOCK_FREQ 125e6

#define MAX_DIGNH_BRICKS LTXC::MAX_NH_BRICK_PER_BUCKET
#define MAX_DIGNH_CHANNELS_PER_BRICK LTXC::MAX_NH_RESOURCES_PER_BRICK

#define MAX_GAIN_1_55_VOLTAGE  (1.024/1.55)*.925   //Reduce by 7.5% untill digitizer is characterized
#define MAX_GAIN_4_VOLTAGE     (1.024/4)*.925   
#define MAX_GAIN_16_VOLTAGE    (1.024/16)*.925   

  enum NH_DIG_DEVICE
    {
      DAC_2704,
      DDS_9912,
      ADC_9255
    };
  
  typedef struct {
    unsigned slot;
    unsigned sampleOffset;
    unsigned numPoints;
    unsigned chan;
    double* data;
    int* Idata;
    unsigned averages; 
    bool downConversion;
    bool readBB;
    double gainCalfactor;
    double invalidMeasValue;
    bool lowPrecision;
    bool raw;
    unsigned instance;
    bool acquireFailed;
    int scaleFactor;
  }ProcessWaveformParams;

  typedef enum      //Need to be in this order to access calfactor table
    {
      BB_GAIN_16    = 0,
      BB_GAIN_4,
      BB_GAIN_1_55,
      BB_MAX_GAIN
    }BB_INPUT_GAIN;

  typedef enum
    {
      //Need to be in this order to access calfactor table
      BB_50_OHMS = 0,
      BB_HIZ,  
      BB_MAX_Z
    }BB_INPUT_Z;

  enum NH_DIG_TRIGGER_SRC
    {
      NH_TRIGGER_CPU,
      NH_TRIGGER_ENVELOP_DET,
      NH_TRIGGER_DUT,
      NH_TRIGGER_ALL_DUT_SIGNAL,
      NH_TRIGGER_AWG_START,
      NH_TRIGGER_DISCONNECT
    };

  enum NH_DIG_TRIGGER_POLARITY
    {
      NH_TRIGGER_RISING,
      NH_TRIGGER_FALLING,
      NH_TRIGGER_INTERNAL //Used with CPU & ENVELOP_DET
    };

  typedef enum
    {
      BB_USER_DC,
      BB_GND,
      BB_INTERNAL,
      BB_UNDEFINED,
    }BB_DC_OFFSET;

#define MAX_DIG_REGISTERS 0x20
#define MAX_DIG_UFM_SIZE 256    //Board info is in 1st 256 byte bank
  static void Initialize(unsigned slot, bool pwrup);

  static void WriteDevice(unsigned slot, NH_DIG_DEVICE device, unsigned chan, unsigned cmdAddr, unsigned data);
  static NH_IO_STATUS WriteMemory(unsigned slot,unsigned numElements,unsigned * dmData, unsigned startAddr);
  static NH_IO_STATUS ReadMemory(unsigned slot,unsigned numElements,unsigned *dmData, unsigned startAddr);

  static void StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages,bool ddc,bool lowPrecision=false);
  static void StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages,unsigned deciRatio, double sampleRate, double NCOFreq );//FMT #4
  //OBSOLETE static void StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages, double sampleRate, double NCOFreq ); //FMT #3
  //OBSOLETE static void StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages, double sampleRate ); //FMT 1
  //OBSOLETE static void StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages,unsigned deciRatio, double sampleRate ); //FMT #3

  static NH_IO_STATUS AcquireWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, bool lowPrecision);
  /****** double version *******/
  static NH_IO_STATUS ProcessWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, double *data, unsigned averages, 
				      bool downConversion, bool readBB, double gainCalfactor, double invalidMeasValue,bool lowPrecision, bool acquireFailed,bool raw=false);
  /****** integer version *******/
  static NH_IO_STATUS ProcessWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, int *data, unsigned averages, 
				      bool downConversion, bool readBB, double gainCalfactor, double invalidMeasValue,bool lowPrecision, bool acquireFailed,int scaleFactor);
  static void * ProcessWaveformThread(void* params);

  static NH_IO_STATUS ReadWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, double * data,unsigned averages,
				   bool downConversion , bool readBB, double gainCalfactor, double invalidMeasValue, bool lowPrecision, bool raw=false);

  static void StopWaveform(unsigned slot,bool log=true);
  static void DiagWrite(unsigned slot, unsigned reg, unsigned value);
  static unsigned DiagRead(unsigned slot, unsigned reg);
  static void SetSampleRate(unsigned slot, double sampleRate);
  static bool WaitDiag(unsigned slot, double timeoutInSeconds);
  static bool Wait(unsigned slot, double timeoutInSeconds,unsigned chan);
  static void setDumpWaveform(bool onOff);
  static void SetDigMode(unsigned slot,double clockFreq, unsigned deciRatio, double NCOFreq, unsigned Npts, unsigned Naverages);
  static void SetEnvelopeThreshold(unsigned slot, unsigned channel, bool edgeRising, unsigned threshold1, unsigned threshold2, 
                                    unsigned filterLength1, unsigned filterLength2);
  static void SetTriggerConnection(unsigned slot,  NH_DIG_TRIGGER_SRC type, NH_DIG_TRIGGER_POLARITY polarity=NH_TRIGGER_INTERNAL);//Set all channels to same value
  static unsigned GetTriggerSkewRegister(unsigned slot, unsigned channel);
  
  static void SetTriggerDelayRegister(unsigned slot, unsigned channel, int delay);
  static int  GetTriggerDelayRegister(unsigned slot, unsigned channel);
  
  static NH_IO_STATUS SetDigDDC_NCOFreq(unsigned slot, double NCOFreq, double sampleClockFreq);
  static NH_IO_STATUS GetDigSampleClockFreq(unsigned slot, double sampleRate, unsigned& deciRatio, double& sampleClockFreq);
  static NH_IO_STATUS SetDigDecimationStages(unsigned slot, unsigned deciRatio);
  static void EnableLog(bool);
  static void ClearWaveformBuffer(unsigned slot);
  static bool GetOverRangeFlag(unsigned slot, unsigned chan);
  static void LoadDefaultBBCalFactors(void);
  static NH_IO_STATUS SetBBRange(unsigned slot, unsigned channel,double termImpedance, double range);
  static bool DigIsBusy(unsigned slot);
  static double GetResolvedBBRange(double range);
  static NH_IO_STATUS SetBBOffsetVoltage(unsigned slot, unsigned chan,  double impedance, double range, double offsetVoltage);
  static NH_IO_STATUS StoreBBCalFactors(unsigned brick, unsigned z, unsigned gain, unsigned chan, double * BBCalStruct);
  static double GetBBGainCalFactor(unsigned slot, unsigned chan, double z, double range);
protected:
#define MIN_NH_DIG_CLOCK_FREQ_WO_DECIMATION 62.5e6
typedef enum
  {
    ADC_REV_RST           =0x1,
    DIG_UFM_SETUP         =0x2,
    DIG_UFM_WDAT          =0x3,
    DIG_UFM_RDAT          =0x4,
    DAC_2704_CSR          =0x8,
    DAC_2704_DATA         =0x9,

    ADC_9912_CSR          =0xc,
    ADC_9912_DAT          =0xd,

    ADC_SW0               = 0x10,
    ADC_SW1               = 0x11,
    ADC_SW2               = 0x12,
    ADC_SW3               = 0x13,
    ADC_SW4               = 0x14,
    ADC_SW5               = 0x15,
    ADC_SW6               = 0x16,
    ADC_SW7               = 0x17,
    ADC_SW8               = 0x18,

    ADC_AD9255_CSR        =0x1a,
    ADC_AD9255_DAT1       =0x1b,
    ADC_AD9255_DAT2       =0x1c,
    ADC_AD9255_DAT3       =0x1d,
    ADC_AD9255_DAT4       =0x1e,
  }DIG_CPLD_REGISTER;

struct BB_CAL_FACTORS
{
  double BB_OFFSET_CKT_GAIN;
  double BB_OFFSET_CKT_OFFSET;
  double BB_GAIN;
};

  static void WriteDigCpld(unsigned slot, DIG_CPLD_REGISTER reg, unsigned value,bool log=true);
  static void WriteDIGDevice(unsigned slot, DIG_CPLD_REGISTER csrReg, 
			     unsigned csrData,unsigned csrLastByte,
			     DIG_CPLD_REGISTER dataReg, unsigned int data);

  static unsigned ReadDigCpld(unsigned slot, DIG_CPLD_REGISTER reg,unsigned simData,bool log=true);
  static unsigned regCache[MAX_DIG_REGISTERS]; //Used for simulation
  static void WriteDigDDS(unsigned slot, unsigned ddsReg, unsigned value);
  static bool DumpWaveformIsOn(void);
private:
  static bool dumpWaveform;
  static bool debugLog;
  static bool enableDelay;
  static unsigned * WaveBuf[2];
  static unsigned WaveBufSize[2];
  static DigBBCalfactors BBCalFactors[MAX_DIGNH_BRICKS][MAX_DIGNH_CHANNELS_PER_BRICK][BB_MAX_GAIN][BB_MAX_Z];
  static bool waveformComplete;
};

/****************************************************************
 ****************************************************************
 *
 * class DIG_ADC (AD9255 device)
 *
 **************************************************************
, ***************************************************************
 ******************************************************************/

class DIG_ADC; //predefine



class DIG_ADC : public DIG_IO
{
private:
  typedef enum {
    OUTPUT_REG        =0x14,
    DCO_OUTPUT_DELAY  =0x17,
    VREF_SEL_REG      =0x18,
    TEST_MODE_REG     =0x0d,
    TRANSFER_REG      =0xff
  }ADC_REGISTERS;

typedef enum
  {
    ADC_WRITE_ONE_BYTE = 0x0000,
    ADC_READ_ONE_BYTE  = 0x8000,
  }ADC_CMD;


public:
  static void Initialize(unsigned slot,bool pwrup);
  static void DisableADCOutput(unsigned slot);
  static void EnableADCOutput(unsigned slot);
  static void DiagWriteADCReg(unsigned slot, unsigned chan, unsigned dacAddr, unsigned value);
private:
  static void WriteADCRegister(unsigned slot,ADC_REGISTERS reg,unsigned channel,unsigned short value);

};

/***********************************************************
 * class DIG_CONNECT
 *********************************************************/
class DIG_CONNECT : public DIG_IO
{
public:

  static void Initialize(unsigned slot, bool pwrup);

  static NH_IO_STATUS ConnectBB( unsigned slot, unsigned channel, double range, double z,BB_DC_OFFSET offsetMode);
  static void ConnectBBDiag( unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z,BB_DC_OFFSET=BB_UNDEFINED);
  static void ConnectBBForCalibration( unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z,BB_DC_OFFSET offsetMode);
  static void ConnectIF(unsigned slot, unsigned channel);

  static void ConnectIFOutput(unsigned slot, unsigned channel);
  static void DisconnectIFOutput(unsigned slot, unsigned channel);

  static void ConnectBBTermination(unsigned slot, unsigned channel, double  z);

  static void ConnectBBGain(unsigned slot, unsigned channel, BB_INPUT_GAIN gain);

  static void ConnectCalIF(unsigned slot, unsigned channel);
  static void ConnectCalBBOffset(unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z, BB_DC_OFFSET off);
  static void ConnectCalBBGain(unsigned slot, unsigned channel, BB_INPUT_GAIN gain);
  static void ConnectCalBBGainZ(unsigned slot, unsigned channel, BB_INPUT_GAIN gain,  BB_INPUT_Z z, BB_DC_OFFSET off);

  static void ConnectBBOffsetMode(unsigned slot, unsigned channel, BB_DC_OFFSET mode);

  static void Disconnect(unsigned slot, unsigned channel);

  static void DumpConnections(unsigned slot);
private:

  enum {
    //ADC_SW0
    SW_00_OPEN    = 0x2,
    SW_00_CLOSED  = 0x3,

    SW_04_OPEN    = 0x200,
    SW_04_CLOSED  = 0x300,

    //ADC_SW1
    SW_08_OPEN    = 0x2,
    SW_08_CLOSED  = 0x3,

    SW_12_OPEN    = 0x200,
    SW_12_CLOSED  = 0x300,

    //ADC_SW2
    SW_16_OPEN    = 0x2,
    SW_16_CLOSED  = 0x3,

    SW_20_OPEN    = 0x200,
    SW_20_CLOSED  = 0x300,

    //ADC_SW3
    SW_24_ZERO    = 0x2,
    SW_24_ONE     = 0x3,

    SW_25_ZERO    = 0x8,
    SW_25_ONE     = 0xC,

    //ADC_SW4
    SW_32_OPEN    = 0x2,
    SW_32_CLOSED  = 0x3,

    SW_36_OPEN    = 0x200,
    SW_36_CLOSED  = 0x300,

    //ADC_SW5
    SW_40_OPEN    = 0x2,
    SW_40_CLOSED  = 0x3,

     //ADC_SW6
    SW_48_OPEN    = 0x2,
    SW_48_CLOSED  = 0x3,

    SW_52_OPEN    = 0x200,
    SW_52_CLOSED  = 0x300,

    //ADC_SW7
    SW_56_OPEN    = 0x2,
    SW_56_CLOSED  = 0x3,

    SW_63_OPEN    = 0x8000,
    SW_63_CLOSED  = 0xC000,

    //ADC_SW8
    SW_64_OPEN    = 0x2,
    SW_64_CLOSED  = 0x3,
  } CONNECTION_BITS;

 };
/******************************************************
 ******************************************************
 *
 * class DIG_ADC (LTC2704 device)
 *
 *********************************************************
 *****************************************************/
class DIG_DAC :public DIG_IO
{
public:
typedef enum
  {
    UNIPOLAR_0_2V     =0x0,
    UNIPOLAR_0_4V     =0x1,
    BIPOLAR_2V        =0x2, // +-2V
    BIPOLAR_4V        =0x3, // +-4V  <--Always use this range
    BIPOLAR_1V        =0x4, // +-1V
    BIPOLAR_N1V_P3V   =0x5,  // -1V +3V
    INVALID_RANGE     =0xFF,
    DEFAULT_RANGE     =BIPOLAR_4V,
  }DAC_RANGE;

  static void Initialize(unsigned slot, bool pwrup);
  static void SetOffsetRange(unsigned slot, DAC_RANGE range, unsigned chan=0xff);
  static void SetOffsetVoltage(unsigned slot, unsigned value, unsigned chan=0xff);
  static NH_IO_STATUS SetBBOffsetVoltage(unsigned slot, double value, unsigned chan);
  static void SetIFOffsetVoltage(unsigned slot, unsigned chan);
  static DAC_RANGE ConvertOffsetVoltageToRange(float offsetValue);
  static void WriteDacValue(unsigned slot, unsigned value, unsigned chan=0xff);
  static void StoreIFOffsetFactors(unsigned *values);
  static NH_IO_STATUS StoreIfDcNullCalFactors(unsigned brick, unsigned * factors, unsigned NumElements);
  
private:
  //  static unsigned IFOffsetFactors[2][4];
  static unsigned IfDcOffsetCalfactors[MAX_DIGNH_BRICKS][MAX_DIGNH_CHANNELS_PER_BRICK];  
  static bool CalFactorsLoaded[MAX_DIGNH_BRICKS];
};

#endif







