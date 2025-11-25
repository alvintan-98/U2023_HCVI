/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_AWG_IO_H
#define RFNH_AWG_IO_H

#include <string>
#include "nh_io.h"
#include "config/icpi_nighthawk/NightHawkGlobals.h"

#define AWGNH_INTERNAL_IMPEDANCE 50

//class AWG_CALFACTORS
//{
/*********************************************************
 * Class AWG_IO definition
 *********************************************************/
class AWG_IO 
{
public:
#define CAL_OK 0
#define CAL_ERROR 1
#define MAX_FULLSCALE_AMP_CODE 1023
#define MIN_AWG_CLOCK_RATE 100e6
#define MAX_AWG_CLOCK_RATE 200e6
#define MAX_AWGNH_BRICKS LTXC::MAX_NH_BRICK_PER_BUCKET
#define MAX_AWGNH_CHANNELS LTXC::MAX_NH_RESOURCES_PER_BRICK

#define AWGNH_MAX_OUTPUT_VOLTAGE         .660		// assume no load
#define AWGNH_MIN_OUTPUT_VOLTAGE         .180 	// assume no load
#define AWGNH_MAX_COMMON_MODE_OFFSET     .126
#define AWGNH_RANGE_NONE                 -99.9

#define AWGNH_MAX_MARKER_VALUE           0x3ffffff  //26 bits

#define MAX_ZERO_ORDER_HOLD_VALUE        0x0fff
#define MAX_ZERO_ORDER_HOLD_RATIO        MAX_ZERO_ORDER_HOLD_VALUE+1

  enum DAC_CHANNEL
    {DAC_I=0, DAC_Q, DAC_I_CORR, DAC_Q_CORR, DAC_CHAN_END};

  enum DAC_MODE{DAC_NORMAL, DAC_UPCONVERSION, DAC_DC, DAC_UNKNOWN};

  enum UPCONVERTER_MODE {POS_USB=1, POS_LSB, NEG_USB, NEG_LSB};

  enum CAL_FACTORS{
    OFFSET_SLOPE    =0,
    OFFSET_INTERCEPT,

    AMP_SLOPE,
    AMP_INTERCEPT,

    ODAC_SLOPE,
    ODAC_INTERCEPT,

    CAL_FACTORS_END
  };

  enum DAC_SELECT{
    IQ_DAC0,
    CORR_DAC1,
    BOTH_DACS,
    NUM_DACS
  };

  enum AWG_PATH{
    BB_OUTPUT,
    SRC_MOD_OUTPUT,
    CAL_OUTPUT
  };

  typedef enum{ //Bit definitions for FPGA_AWG_CNTL register
    AWGNH_CONNECTION_SRC   =0x2,
      AWGNH_CONNECTION_DUT   =0x1,
      AWGNH_CONNECTION_CAL   =0x4,
      AWGNH_DISCONNECTED     =0x0
      }AWGNH_CONNECTION;
  
  enum DIGITAL_GAIN_ENABLE{ //Bit definitiaon for FPGA_AWG_CNTL
    ENABLE_MAIN_I = 0x20,
    ENABLE_MAIN_Q = 0x40,
    ENABLE_CORR_I = 0x80,
    ENABLE_CORR_Q = 0x100
  };

  enum NH_AWG_ADC_SEL{
    AWG_I_DAC_DC_OUT    =0,
    AWG_Q_DAC_DC_OUT,
    AWG_IQ_DAC_3V,
    AWG_IQ_DAC_1P8V_ANLG,
    AWG_IQ_DAC_1P8V_DIG,
    AWG_CORR_DAC_3V,
    AWG_CORR_DAC_1P8V_ANLG,
    AWG_CORR_DAC_1P8V_DIG
  };

  enum AWGNH_IQ_FILTER
  {
    IQ_FILTER_BYPASS,
    IQ_FILTER_50MHZ
  };

  enum AWG_DAC_REGISTER
  {
    //Hi-byte is register address
    //lo-byte id DAC page register
    COMMON_ADD            =0x0000,
    TXCFG_ADD             =0x0100,
    PLLCFG_ADD            =0x0200,

    FREQNCO_B0_ADD            =0x0400,
    FREQNCO_B1_ADD            =0x0500,
    FREQNCO_B2_ADD            =0x0600,
    FREQNCO_B3_ADD            =0x0700,
    FREQNCO_B4_ADD            =0x0800,

    PH_CORR_CTL0_ADD      =0x0900,
    PH_CORR_CTL1_ADD      =0x0A00,

    DAC_A_DGAIN_LSB_ADD   =0x0B00,
    DAC_A_DGAIN_MSB_ADD   =0x0C00,
    DAC_B_DGAIN_LSB_ADD   =0x0D00,
    DAC_B_DGAIN_MSB_ADD   =0x0E00,
    
    DAC_OUT_CTRL_ADD      =0x0F00,
    DAC_CLIPPING_ADD      =0x1000,

    DAC_A_OFFSET_LSB_ADD  =0x1100,
    DAC_A_OFFSET_MSB_ADD  =0x1200,
    DAC_B_OFFSET_LSB_ADD  =0x1300,
    DAC_B_OFFSET_MSB_ADD  =0x1400,

    PHINCO_LSB_ADD            =0x1500,
    PHINCO_MSB_ADD            =0x1600,

    DAC_A_GAIN1_ADD       =0x1700,
    DAC_A_GAIN2_ADD       =0x1800,
    DAC_B_GAIN1_ADD       =0x1900,
    DAC_B_GAIN2_ADD       =0x1A00,

    DAC_A_AUX_MSB_ADD     =0x1B00,
    DAC_A_AUX_LSB_ADD     =0x1C00,
    DAC_B_AUX_MSB_ADD     =0x1D00,
    DAC_B_AUX_LSB_ADD     =0x1E00,
    
    // ** PAGE 01 Registers*****************************************
    MDS_MAIN_ADD          =0x0001,

    MDS_WIN_PERIOD_A_ADD  =0x0101,
    MDS_WIN_PERIOD_B_ADD  =0x0201,

    MDS_MISCCNTRL0_ADD    =0x0301,
    MDS_MAN_ADJUSTDLY_ADD =0x0401,
    MDS_AUTO_CYCLES_ADD   =0x0501,
    MDS_MISCCNTRL1_ADD    =0x0601,
    MDS_OFFSET_DLY_ADD    =0x0701,
    MDS_ADJDELAY_ADD      =0x0801,

    MDS_STATUS0_ADD       =0x0901,
    MDS_STATUS1_ADD       =0x0A01,

    DAC_CURRENT_AUX       =0x0E01,
    DAC_CURRENT_0_ADD     =0x0F01,
    DAC_CURRENT_1_ADD     =0x1001,
    DAC_CURRENT_2_ADD     =0x1101,
    DAC_CURRENT_3_ADD     =0x1201,
    DAC_CURRENT_4_ADD     =0x1301,
    DAC_CURRENT_5_ADD     =0x1401,
    DAC_CURRENT_6_ADD     =0x1501,

    DAC_pon_sleep_ADD         =0x1601,
    //    DAC_TEST_8_ADD        =0x1701,
    DAC_CLKDIG_DELAY_ADD      =0x1701,
    
    // ** Page 0A Registers ****************************************
    MAIN_CNTRL_ADD        =0x000a,
    MAN_LDCLKDEL_ADD      =0x010a,
    DEBUG_LVDS_ADD            =0x020a,
    RST_EXT_LDCLK_ADD     =0x040a,
    RST_EXT_DCLK_ADD      =0x050a,
    DCMSU_PREDIV_ADD      =0x060a,

    LD_POL_LSB_ADD        =0x080a,
    LD_POL_MSB_ADD        =0x090a,
    LD_CNTRL_ADD          =0x0A0a,

    MISC_CNTRL_ADD        =0x0B0a,
    I_DC_LVL_LSB_ADD      =0x0C0a,
    I_DC_LVL_MSB_ADD      =0x0D0a,
    Q_DC_LVL_LSB_ADD      =0x0E0a,
    Q_DC_LVL_MSB_ADD      =0x0F0a,

    TYPE_ID_ADD               =0x1B0a,
    DAC_VERSION_ADD       =0x1C0a,
    DIG_VERSION_ADD       =0x1D0a,

    LD_VERSION_ADD        =0x1E0a,

    LAST_REG              =LD_VERSION_ADD,
    
    PAGE_MASK             =0x000f,
    REG_MASK              =0x1f00,
    DATA_MASK             =0x00ff,
    READ_BIT              =0x8000,
    PAGE_ADD              =0x1f00
  };
  
enum DAC_PAGE
  {
    PAGE_0 = 0x0,
    PAGE_1 = 0x1,
    PAGE_A = 0xa
  };

enum MARKER_SEL
  {
    MARKER_1,
    MARKER_2,
    MARKER_ALL
  };

  //  static void LoadAwgCalFactors(double *ClaFactors);
  static NH_IO_STATUS StoreAwgCalFactors(unsigned brick, unsigned numElements, unsigned CalVersion, double AWGAdcSlope, double AWGAdcIntercept,
				double * AWGmDacOffsetSlope, double * AWGmDacOffsetIntercept,double * AWGmDacAmpSlope, double *AWGmDacAmpIntercept, 
				double * AWGoDacSlopez, double * AWGoDacInterceptz, double * AWGSkewIQ);
  static void StoreCurrentDacCoefficients(unsigned brick, DAC_CHANNEL dac , std::vector<double> calFactors);
  static bool isCalFileLoaded(void);

  static void Initialize(unsigned slot, const char * driverName, bool pwrUp);
  static void SetNCOFreq(unsigned slot, DAC_SELECT dac, double freq, double DacRate);
  static void ConnectAWGDUTTrigger(unsigned int slot, unsigned int polarity);
  static void DisconnectAWGDUTTrigger (unsigned int slot);

  //Provided so drivers can get initialization values and store in property caches
  //when the driver is initialized
  static double GetInitialSampleRate(void);
  static double GetInitialNCOFreq(void);
  static unsigned GetInitialIntFr(void);

  //API to hardware
  static void SetPath(unsigned slot, AWG_PATH path);
  static void SetSampleRate(unsigned slot, double freq);
  static void SetGain(unsigned  slot, unsigned int pin, double gain);
  static void SetRange(unsigned slot, unsigned pin);

  static void SetPeakOutputVoltage(unsigned slot,DAC_CHANNEL chan, double Vout);
  static void SetPeakOutputVoltage(unsigned slot, unsigned chan, double Vout);

  static void SetOffsetVoltage(unsigned slot,DAC_CHANNEL chan, double offset);
   static void SetOffsetVoltage(unsigned slot, unsigned chan, double offset);

  static void SetStaticOutput(unsigned slot, unsigned chan, double staticLevel);
  static void SetStaticOutput(unsigned slot, DAC_CHANNEL chan, double staticLevel);

  static void SetStaticDCOnStop(unsigned slot, unsigned chan, double level);
  static void SetStaticDCOnStop(unsigned slot, DAC_CHANNEL chan, double level);

  static void SetAwgMode(unsigned slot,  DAC_MODE mode, DAC_SELECT=BOTH_DACS);

  //RFDIAG  support
  static unsigned GetAdc(unsigned slot,NH_AWG_ADC_SEL sel, unsigned average=1);
  static NH_IO_STATUS WriteMemory(unsigned slot, unsigned num_16_bit_Words, unsigned * data, unsigned AWGmemloc=0);
  static NH_IO_STATUS ReadMemory(unsigned slot,unsigned numElements,unsigned * dmaData, unsigned startAddr=0);
  //BOB_DMA  static bool DoDmaTest(unsigned slot);
  static void DumpDacRegisters(unsigned slot,DAC_SELECT dac);

  static NH_IO_STATUS LoadWaveform(unsigned slot, unsigned addr, unsigned numtransfers, unsigned * data, bool log);
  static void StartWaveform(unsigned slot,unsigned startAddr, unsigned len, unsigned loopCount, bool log=false);
  static void StopWaveform(unsigned slot, bool log=true);

  static void Connect(unsigned slot, AWGNH_CONNECTION connection);
  static void DiagWrite(unsigned slot,DAC_SELECT sel, unsigned page,unsigned reg, unsigned value);
  static unsigned DiagRead(unsigned slot, DAC_SELECT sel, unsigned page, unsigned reg);

  static void DiagSetOffset(unsigned slot, DAC_CHANNEL chan,  double Voffset);
  static void DiagSetGain(unsigned slot, DAC_CHANNEL chan,double Vgain);
  static void DiagSetDC(unsigned slot, DAC_CHANNEL chan,double VDC);

  static void DiagSetOffset(unsigned slot, DAC_CHANNEL chan,  unsigned Voffset);
  static void DiagSetGain(unsigned slot, DAC_CHANNEL chan,unsigned Vgain);
  static void DiagSetDC(unsigned slot, DAC_CHANNEL chan,unsigned VDC);

  static void DumpStatus(unsigned slot);

  static void SetUpconverter(unsigned slot, DAC_SELECT dac, double freq, double dacRate, UPCONVERTER_MODE  mode);
  static void DisableUpconverter(unsigned slot,DAC_SELECT dac);

  static void SetModulation(unsigned slot,DAC_SELECT dac, bool enabled);
  static void EnableLog(bool);
  static NH_IO_STATUS CalculateInterpolation(double sampleRate, double& ClockRate, unsigned& interpolationRatio, bool lowSampling, std::string& errMsg);
  static void SetInterpolation(unsigned slot, unsigned ratio, bool zeroHold);

  static void SetIQFilter(unsigned slot, AWGNH_IQ_FILTER filter);

  static void LoadMarker(unsigned slot, MARKER_SEL marker, unsigned * values, unsigned numPoints, bool singleShot);
  static void ClearMarker(unsigned slot, MARKER_SEL marker);
  static void EnableMarker(unsigned slot, MARKER_SEL marker, bool enable);

  static void SetGainImbalanceCorrection(unsigned slot, float imbalance);
  static void SetQuadraturePhaseCorrection(unsigned slot, float phaseDegrees);
  static void DisableQuadraturePhaseCorrection(unsigned slot);

  static NH_IO_STATUS ConvertWaveformToUnsigned(unsigned numPoints, double * Iptr, unsigned * IptrUnsigned, 
						double * Qptr, unsigned * QptrUnsigned, bool scaling, bool isRFModulated);


  static bool Wait(unsigned slot, double timeoutInSeconds);

  static void SetDigitalGain(unsigned slot, unsigned chan,float gain); 
  static double GetIQSkew(unsigned slot, AWGNH_IQ_FILTER filter);
  static void DumpCache(void);
  static void OnProgramStart(void);
  static void OnEndTest(void);
  static void DebugMessage(std::string message);
protected:


  static void LoadDefaultCalFactors(void);

  static double AWGAdcSlope[MAX_AWGNH_BRICKS];     //BOB Not sure what to do wuith these
  static double AWGAdcIntercept[MAX_AWGNH_BRICKS];  //BOB Not sure what to do wuith these
  static double myCalFactors[MAX_AWGNH_BRICKS][DAC_CHAN_END][CAL_FACTORS_END];
  static bool   CalFileLoaded;

  static unsigned AmpCodeCache[DAC_CHAN_END];  //BOB Need to create cache properties
  static double   OffsetVoltageCache[DAC_CHAN_END]; //BOB Need to create cache properties
  static double   OffsetCodeCache[DAC_CHAN_END]; //BOB Need to create cache properties
  static double   AWGIQSkewFactors[MAX_AWGNH_BRICKS][2];
  static std::vector<double> AWGCurrentDacCoefficients[MAX_AWGNH_BRICKS][DAC_CHAN_END];
  static unsigned CalFileVersion[MAX_AWGNH_BRICKS];
  static void InitCache(void);

#define INT_FR 4
#define INITIALIZE_SAMPLE_RATE 160e+6
#define INITIALIZE_NCO_FREQ 0.0

#ifdef BOB
#define DAC0_DATA_DELAY_VALUE  0 //Believe these were determined by trial & error
#define DAC0_CLOCK_DELAY_VALUE 0//Changed frm 27 per James 09/10/12

#define DAC1_DATA_DELAY_VALUE  0//Changed frm 27 per James 09/10/12
#define DAC1_CLOCK_DELAY_VALUE 0
#endif
  //Changed to following 11/12/2112 per James
#define DAC0_DATA_DELAY_VALUE  18
#define DAC0_CLOCK_DELAY_VALUE 0

#define DAC1_DATA_DELAY_VALUE  18
#define DAC1_CLOCK_DELAY_VALUE 0


  static void WriteDac(unsigned slot,  DAC_SELECT dac,  AWG_DAC_REGISTER reg, unsigned value,bool log=true);
  static unsigned short ReadDac(unsigned slot,  DAC_SELECT dac, AWG_DAC_REGISTER reg, unsigned sim_data,bool log=true);
  static void ResetAll(unsigned slot);
  static void SetupDac(unsigned slot, DAC_SELECT dac,DAC_MODE mode);
  static void SetClockDelay(unsigned slot,unsigned delay);
  static void SetOffsetCode(unsigned slot,DAC_CHANNEL chan, unsigned code);
  static void SetFullscaleCode( unsigned slot,DAC_CHANNEL chan, unsigned code);
  static void SetStaticOutputCode( unsigned slot,DAC_CHANNEL chan, unsigned code);

private:

  AWG_IO( void )
  {
	  LoadDefaultCalFactors();
  }

  static double PolyValue( std::vector<double> coefficients, double xValue);
  //Kludge for now
  //Need to figure out how to cache these values
  static double Slot192DacRate;
  static double Slot193DacRate;
  static double Slot192SampleRate;
  static double Slot193SampleRate;
  static unsigned I_OffsetCode;
  static unsigned Q_OffsetCode;
  static unsigned I_CorrOffsetCode;
  static unsigned Q_CorrOffsetCode;
  static DAC_MODE AwgModeMain; //BOB Need to create cach property for this
  static DAC_MODE AwgModeCorr; //BOB Need to create cach property for this
  static double OffsetV[DAC_CHAN_END];
  static unsigned OffsetCode[DAC_CHAN_END];
  static double GainV[DAC_CHAN_END];
  static unsigned GainCode[DAC_CHAN_END];
  static double DCOutV[DAC_CHAN_END];
  static unsigned DCOutCode[DAC_CHAN_END];
  static bool debugLog;
};
#endif
