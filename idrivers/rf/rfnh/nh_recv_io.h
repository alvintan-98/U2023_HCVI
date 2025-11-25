/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_RECV_IO_H
#define RFNH_RECV_IO_H

#include <string>
#include "nh_io.h"
#include <UnisonDriverDiag.h>
#include "RecvCal.h"
#include <math.h>


/********************************************************
 * UTL_RFNH_PR_NH_RECV_SRC_DSA
 *********************************************************/
class  UTL_RFNH_PR_NH_RECV_SRC_DSA: public UTL_PROPERTY_FLOAT_PM1D
{
  public:
  UTL_RFNH_PR_NH_RECV_SRC_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
};
/********************************************************
 * UTL_RFNH_PR_NH_RECV_RX_DSA
 *********************************************************/
class  UTL_RFNH_PR_NH_RECV_RX_DSA: public UTL_PROPERTY_FLOAT_PM1D
{
  public:
  UTL_RFNH_PR_NH_RECV_RX_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0;
    maxi = 31.75; // Brian - this is just a place holder. Need to get actual value.
  }
};
/********************************************************
 * UTL_RFNH_PR_NH_RECV_IF_DSA
 *********************************************************/
class  UTL_RFNH_PR_NH_RECV_IF_DSA: public UTL_PROPERTY_FLOAT_PM1D
{
  public:
  UTL_RFNH_PR_NH_RECV_IF_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0;
    maxi = 31.75; // Brian - this is just a place holder. Need to get actual value.
  }
};

/*********************************************************************
 * UTL_RFNH_PR_MEASURE_LEVEL
 ***********************************************************************/
class UTL_RFNH_PR_MEASURE_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_MEASURE_LEVEL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -174.0;
    maxi = 20.0;
  }
};

class RECV_IO
{
public:
#define MAX_RECV_REGISTERS 0x20
#define MAX_RECV_UFM_SIZE 256    //Board info is in 1st 256 byte bank
  static unsigned GetAdc(unsigned slot,RFNHRecvAdcS sel,unsigned port, unsigned average=1);
  static void Initialize(unsigned slot, bool pwrUp);
  static void DiagSetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, unsigned value);
  static void SetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, unsigned value);
  static void SetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, double value);
  static void SetRecvPath(unsigned slot, RFNHRecvGainS gain, RFNHRecvDiscS disc,RFNHRecvFEPathS fePath, RFNHRecvIFFilterS ifFilter, unsigned port );
  static void DiagWrite(unsigned slot, unsigned reg, unsigned value);
  static unsigned DiagRead(unsigned slot, unsigned reg);
  static void DumpRecvSetup(unsigned slot);
  static double GetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port);

  static bool isCalFileLoaded(unsigned slot);
  static unsigned int MakeRxKey(unsigned port, GainPath path, double rxdsavalue);
  static unsigned int MakeIfKey( unsigned port,  double ifdsavalue);
  static double GetCalfactor(unsigned slot, unsigned port, double frequency, unsigned int key, int& statusCode);
  static double GetIfCalfactor(unsigned slot, unsigned port, unsigned int key);
  static IfResponse* GetIf200MHzResponsePointer(unsigned slot, unsigned port, const double frequency);
  static IfResponse* GetIf65MHzResponsePointer(unsigned slot, unsigned port, const double frequency);
 // static int GetCalfactor(unsigned slot, unsigned port, const double &frequency,  double &calfactor);
  static void LogCalData(unsigned port, double RFfrequency, double IFfrequency, GainPath path, double level,  double nomGain, 
			 double total_atten ,double ifDSA, double rxDSA, double rxCalf, double ifCalf);
  static void StartTest(void);
  static void EndTest(void);
  static void EnableDelay(bool);
  static void EnableLogCalData(bool enable);

  static void SetTermination(unsigned slot, unsigned channel);
protected:
  enum NH_RECV_PATH_BITS
    {
      NH_RECV_PATH_EN   =0x2080, //S7 & S4 WE
      RECV_S4                =0x0040,
      RECV_S7                =0x1000,
      THRU_THRU       =NH_RECV_PATH_EN ,
      GAIN_THRU       =NH_RECV_PATH_EN + RECV_S4,//Stage 1 Gain
      THRU_GAIN       =NH_RECV_PATH_EN + RECV_S7,//Stage 2 gain
      GAIN_GAIN       =NH_RECV_PATH_EN + RECV_S4 + RECV_S7,
      GAIN_ISOLATION  =THRU_THRU
    };

  enum NH_RECV_DISC_BITS
  {
      NH_RECV_DISC_EN   =0x0A00,
      RECV_S5           =0x0100,
      RECV_S6           =0x0400,
      NO_FILTER         =NH_RECV_DISC_EN,
      HPF_1_6_GHZ       =NH_RECV_DISC_EN + RECV_S5,
      HPF_3_1_GHZ       =NH_RECV_DISC_EN + RECV_S5 + RECV_S6,
      DISC_ISOLATION    =NO_FILTER,
  };
enum RFNH_RECV_IF_FILTER_BITS
  {
    NH_RECV_FILT_WE      =0x8000,
    RECV_S8              =0x4000,
    LPF_65_MHZ           =NH_RECV_FILT_WE,
    LPF_200_MHZ          =NH_RECV_FILT_WE+RECV_S8,
    IF_ISOLOLATION       =NH_RECV_FILT_WE,
  };
enum RFNH_RECV_FE_PATH_BITS
  {
    NH_RECV_FE_WE  =0x002A,
    RECV_S1        =0x0001,
    RECV_S2        =0x0004,
    RECV_S3        =0x0010,
    SOURCE         =NH_RECV_FE_WE + RECV_S1 + RECV_S3,
    RECV           =NH_RECV_FE_WE + RECV_S1 + RECV_S2,
    LOOPBACK       =NH_RECV_FE_WE + RECV_S3,
    FE_ISOLATION   =NH_RECV_FE_WE
  };
typedef enum
  {
    UFM_SETUP     = 0x2,
    UFM_DAT       = 0x3,
    DSA_DATA      = 0x5,
    DSA_LATCH     = 0x6,
    ADC_SELECT    = 0x9,
    ADC_START     = 0xa, //Write to register starts conversion
    ADC_READ      = 0xa,  //Read from same register returns data
    ENABLE        = 0x10,
    PORT1_PATH    = 0x11,
    PORT2_PATH    = 0x12,
    PORT3_PATH    = 0x13,
    PORT4_PATH    = 0x14,
  }RECV_CPLD_REGISTER;
  static void WriteRecvCpld(unsigned slot,  RECV_CPLD_REGISTER reg, unsigned Dout,bool log=true);
  static unsigned ReadRecvCpld(unsigned slot, RECV_CPLD_REGISTER reg,unsigned simData,bool log=true);
  static unsigned regCache[MAX_RECV_REGISTERS]; //Used for simulation
  static unsigned IFdsaCache[8];
  static unsigned RXdsaCache[8];
  static bool recvCalFactorsLoaded;
  static bool enableDelay;
  static bool logCalData;
  static FILE * RFNHCalLogFD;
};
#endif

