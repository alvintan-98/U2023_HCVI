/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_SRC_IO_H
#define RFNH_SRC_IO_H

#include <string>
#include "rfnh.h"

/********************************************************
 * UTL_RFNH_PR_NH_SRC_DSA_ONE
 *********************************************************/
class  UTL_RFNH_PR_NH_SRC_DSA_ONE: public UTL_PROPERTY_FLOAT_PM1D
{
  public:
  UTL_RFNH_PR_NH_SRC_DSA_ONE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
};
/********************************************************
 * UTL_RFNH_PR_NH_SRC_DSA_TWO
 *********************************************************/
class  UTL_RFNH_PR_NH_SRC_DSA_TWO: public UTL_PROPERTY_FLOAT_PM1D
{
  public:
  UTL_RFNH_PR_NH_SRC_DSA_TWO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
};

/*********************************************************************
 * UTL_RFNH_PR_FREQUENCY_TONE_1
 ***********************************************************************/
class UTL_RFNH_PR_FREQUENCY_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 10.0e6;
    maxi = (RFNHIsDiag ? 8.0e9 : 6.0e9);
  }
};


/*********************************************************************
 * UTL_RFNH_PR_DSA1_TONE_1
 ***********************************************************************/
class UTL_RFNH_PR_DSA1_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA1_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DSA1_TONE_2
 ***********************************************************************/
class UTL_RFNH_PR_DSA1_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA1_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DSA2_TONE_1
 ***********************************************************************/
class UTL_RFNH_PR_DSA2_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA2_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DSA2_TONE_2
 ***********************************************************************/
class UTL_RFNH_PR_DSA2_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA2_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};


/*********************************************************************
 * UTL_RFNH_PR_DSA3_TONE_1
 ***********************************************************************/
class UTL_RFNH_PR_DSA3_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA3_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DSA3_TONE_2
 ***********************************************************************/
class UTL_RFNH_PR_DSA3_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DSA3_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& minVal, double& maxVal) const
  {
    minVal = 0.0;
    maxVal = 31.75;
  }
};







/*********************************************************************
 * UTL_RFNH_PR_LEVEL_TONE_
 ***********************************************************************/
class UTL_RFNH_PR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -174.0;
    maxi = 18.0;
  }
};
extern UTL_RFNH_PR_NH_SRC_DSA_ONE *             RFNHSrcDsa1;
extern UTL_RFNH_PR_NH_SRC_DSA_TWO *             RFNHSrcDsa2;
extern UTL_RFNH_PR_LEVEL_TONE_1 *               RFNHLevelTone1;

extern UTL_RFNH_PR_FREQUENCY_TONE_1*            RFNHFrequencyTone1;
extern UTL_RFNH_PR_SOURCE_PATH *                RFNHSourcePath;


class SRC_IO
{
public:
#define MAX_SRC_REGISTERS 0x20
#define MAX_SRC_UFM_SIZE 256    //Board info is in 1st 256 byte bank

  typedef  enum 
  {
    SRC_MUX_EN            = 0xA8A8,
    SRC_S2                = 0x0100, //Bits to select BB IQ filter
    SRC_S1                = 0x0001, //Bits to select BB IQ filter
    SRC_S9                = 0x0004,
    SRC_S10               = 0x0010,
    SRC_S11_V1            = 0x0040,
    SRC_S11_V2            = 0x0400,
    SRC_S12_V1            = 0x1000,
    SRC_S12_V2            = 0x4000,

    SRC_FREQ_LT_108MHZ    = SRC_MUX_EN | (SRC_S12_V1 + SRC_S9),
    SRC_FREQ_108_440MHZ   = SRC_MUX_EN | (SRC_S11_V1 + SRC_S9),
    SRC_FREQ_440_920MHZ   = SRC_MUX_EN | (SRC_S12_V2 + SRC_S11_V2 + SRC_S11_V1 + SRC_S9),
    SRC_FREQ_920_2500MHZ  = SRC_MUX_EN | (SRC_S12_V2 + SRC_S12_V1 + SRC_S11_V2 + SRC_S9),
    SRC_FREQ_GT_2500MHZ   = SRC_MUX_EN | (SRC_S12_V1 + SRC_S10),
    SRC_FREQ_ISOL         = SRC_MUX_EN,
  }NH_SOURCE_FILTER_MUX;

  static unsigned GetAdc(unsigned slot,RFNHSrcAdcS sel, unsigned average=1);
  static double GetAdcVoltage(unsigned slot,RFNHSrcAdcS sel, unsigned average=10);
  static void Initialize(unsigned slot, bool pwrUp);
  static void InitializeVersion(unsigned slot);
  static void SetSrcPath(unsigned slot, RFNHSourcePathS path);
  static StringS GetSrcPath(unsigned slot, unsigned gainStage);
  static StringS GetSrcBB_I_Filter(unsigned slot);
  static StringS GetSrcBB_Q_Filter(unsigned slot);
  static void SetSrcBBFilter(unsigned slot, RFNHSourceFilterS filter);
  static void SetSrcDsa(unsigned slot, RFNHSrcDsaSelS sel, unsigned value);
  static void DiagWrite(unsigned slot, unsigned reg, unsigned value);
  static unsigned DiagRead(unsigned slot, unsigned reg);

  static void SetSrcDsa1(unsigned slot, double value);
  static void SetSrcDsa2(unsigned slot, double value);
  static void SetSrcOutputDsa(unsigned slot, unsigned chan, double value);

  static float GetSrcDsa1(unsigned slot);
  static float GetSrcDsa2(unsigned slot);
  static float GetSrcOutputDsa(unsigned slot, unsigned chan);
  static void DumpSrcState(unsigned slot);

  static bool isCalFileLoaded(unsigned slot);
  static unsigned int  MakeRangeKey( unsigned slot, GainPath path,double dsa1value, double dsa2value); //This is for the source
  static double GetCalfactor(unsigned slot, double frequency, unsigned int range_key, int& statusCode);
  static unsigned GetFeDsaCalfactor(unsigned slot, unsigned portnum, double freq, double dbmval, int& statusCode);
  static DcNull GetAwgDcNullValue(unsigned slot, double freq, bool bypass50MhzModFilter, int& statusCode);
  static ModCalfactor GetModCalfactors(unsigned slot, double freq, int& statusCode);
  static LjcCalfactor GetLjcCalfactors(unsigned slot, double freq);
  static double GetCalTemperature(unsigned slot);
  static void LogCalFactors(unsigned port, GainPath gpath,double freq, double level, double maxPout, double calf, double totalAtten, double maxpoutdsa,double attenToUse, double attenToUse2,
			     double outputdsa, double dsa1val, double dsa2val, double dsa3val );


  static void SetSrcFilterMux(unsigned slot, double freq);
  static void SetSrcFilterMux(unsigned slot, NH_SOURCE_FILTER_MUX filter_point);
  static StringS GetSrcFilterMux(unsigned slot);
  static void EnableDelay(bool);
  static void EnableLog(bool);
  static void EnableLogCalData(bool enable);

  static void StartTest(void);
  static void EndTest();
  static double GetTemperature(unsigned slot);
  static bool isTemperatureInRange(unsigned slot, double range);

protected:
  enum NH_SOURCE_PATH_BITS
    {
      SRC_PATH_EN       =0x2AAA,
      SRC_S3            =0x0001 ,
      SRC_S4            =0x0004,
      SRC_S5            =0x0010,
      SRC_S6            =0x0040,
      SRC_S7            =0x0100,
      SRC_S8            =0x0400,
      PA_2              =0x1000,
      THRU_THRU     =SRC_PATH_EN | (SRC_S3 + SRC_S4 + SRC_S7 + SRC_S8),
      GAIN_THRU     =SRC_PATH_EN | (SRC_S7 + SRC_S8),
      THRU_GAIN_LF  =SRC_PATH_EN | (SRC_S3 + SRC_S4),
      THRU_GAIN_HF  =SRC_PATH_EN | (SRC_S3 + SRC_S4 + SRC_S5 + SRC_S6 + SRC_S7 + SRC_S8),
      GAIN_GAIN_LF  =SRC_PATH_EN,
      GAIN_GAIN_HF  =SRC_PATH_EN | (SRC_S5 + SRC_S6 + SRC_S7 + SRC_S8),
      ISOL          =SRC_PATH_EN | (SRC_S3 + SRC_S8),

      V2_THRU_THRU     =SRC_PATH_EN | (PA_2 + SRC_S4 + SRC_S5 + SRC_S6 + SRC_S7),
      V2_GAIN_THRU     =SRC_PATH_EN | (PA_2 + SRC_S3 + SRC_S5 + SRC_S6 + SRC_S7),
      V2_THRU_GAIN_LF  =SRC_PATH_EN | (PA_2 + SRC_S4 + SRC_S8),
      V2_THRU_GAIN_HF  =SRC_PATH_EN | (SRC_S4 + SRC_S7),
      V2_GAIN_GAIN_LF  =SRC_PATH_EN | (PA_2 + SRC_S3 + SRC_S8),
      V2_GAIN_GAIN_HF  =SRC_PATH_EN | (SRC_S3 + SRC_S7),
      V2_ISOL          =SRC_PATH_EN,
    };
#define SRC_CLK_WAIT_VALUE 32768
typedef enum
  {
    CPLD_REV_RST  = 0x1,
    UFM_SETUP     = 0x2,
    UFM_DAT       = 0x3,
    DSA_DATA      = 0x5,
    DSA_ENABLE    = 0x6,
    ADC_SELECT    = 0x9,
    ADC_START     = 0xa, //Write to register starts conversion
    ADC_READ      = 0xa,  //Read from same register returns data
    ENABLE        = 0x10,
    SRC_FILTER    = 0x11,
    SRC_PATH      = 0x12,
  }SRC_CPLD_REGISTER;

typedef enum
  {
    DSA_1   =0x1,
    DSA_2   =0x2,
    DSA_OUT_CHAN1 =0x2, //Shift by (chan-1)*3
  }SRC_DSA_SEL;


  static void WriteSrcCpld(unsigned slot,  SRC_CPLD_REGISTER reg, unsigned Dout);
  static unsigned ReadSrcCpld(unsigned slot, SRC_CPLD_REGISTER reg,unsigned simData);
  static unsigned regCache[MAX_SRC_REGISTERS]; //Used for simulation
  static NH_SOURCE_PATH_BITS pathBits[SRC_PATH_NUM];
  static NH_SOURCE_PATH_BITS V2pathBits[SRC_PATH_NUM];
  static int SrcModuleVersion_Brick1;
  static int SrcModuleVersion_Brick2;

  static float DSAOneCache[RFNH_BRICKS];
  static float DSATwoCache[RFNH_BRICKS];
  static float DSAOutCache[RFNH_MAX_PORTS];
  static bool enableDelay;
  static bool debugLog;
  static bool logCalData;
  static FILE * RFNHCalLogFD;
};
#endif
