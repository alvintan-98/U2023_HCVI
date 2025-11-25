#pragma once

/*************************************************************************\
*   (c) Copyright 2017-2017 by Xcerra, Milpitas, California.              *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD1_DiagUtil.h
//
// Purpose: Utility functions for use by HSI1X diags.
//
// History:
//   08/02/2017              Created
//
//////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "config/phx_hsi1x/SV3D_RegDefinition.h"

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace LTXC::HELIOS::SV3D;
using namespace std;

struct UiScanControl {
  int     posEye;
  int     negEye;
  int     eyeStep;
  int     negPhs;
  int     posPhs;
  int     phsStep;
  double  dataRate;
  double  uiSize;
};

struct PreEmphasisFileData {

  double swingValue;
  double emphasisPre;
  double emphasisPost1;
  double emphasisPost2;
  double vcomCalMin;
  double vcomCalMax;
  double vcomVrfMin;
  double vcomVrfMax;
};

typedef std::map<int, std::vector<int> > PhaseECountMap; // [Phase] = errCounts
typedef std::map<int, PhaseECountMap > EyePhaseMap;      // [CmpLvl] [Phase] = errCounts

double const PHASE_LOW_HSI1         = -0.25;
double const PHASE_HIGH_HSI1        =  1.25;
int    const PHASE_COUNT_HSI1       =  250;

double const PHASE_LOW_HSI2_400M    = -0.55;
double const PHASE_HIGH_HSI2_400M   =  1.45;
double const PHASE_LOW_HSI2_4G      = -0.50;
double const PHASE_HIGH_HSI2_4G     =  1.50;
double const PHASE_LOW_HSI2_8G      = -0.45;
double const PHASE_HIGH_HSI2_8G     =  1.55;
double const PHASE_LOW_HSI2_12G     = -0.75;
double const PHASE_HIGH_HSI2_12G    =  1.25;
int    const PHASE_COUNT_HSI2       =  400;  // 500

double const MEM_SWITCH_OPEN_DELAY(30.0e-6);
double const MEM_SWITCH_CLOSE_DELAY(75.0e-6);

const int FIRST_THCTL_SLOT(30);
const int SECOND_THCTL_SLOT(62);

const int PMU_CHANNEL_MAP [] = {
//PMUs  Ch0  Ch1 Ch2  Ch3 Ch4  Ch5 Ch6  Ch7 Ch8  Ch9 Ch10 Ch11
/*P0*/   0,  64,  1,  65,  2,  66,  3,  67,  4,  68,   5,  69,
/*P1*/   6,  70,  7,  71,  8,  72,  9,  73, 10,  74,  11,  75,
/*P2*/  12,  76, 13,  77, 14,  78, 15,  79, 16,  80,  17,  81,
/*P3*/  18,  82, 19,  83, 20,  84, 21,  85, 22,  86,  23,  87,
/*P4*/  24,  88, 25,  89, 26,  90, 27,  91, 28,  92,  29,  93,
/*P5*/  30,  94, 31,  95, -1,  -1, -1,  -1, -1,  -1,  -1,  -1,    //This PMU chip only uses 4 channels
/*P6*/  32,  96, 33,  97, 34,  98, 37, 101, 38, 102,  39, 103,
/*P7*/  40, 104, 41, 105, 42, 106, 43, 107, 45, 109,  46, 110,
/*P8*/  48, 112, 49, 113, 51, 115, 52, 116, 54, 118,  55, 119,
/*P9*/  56, 120, 57, 121, 58, 122, 59, 123, 60, 124,  62, 126
};

const int NUM_UNUSED_CHANNELS = 16;
const int UNUSED_CHANNELS [] = {35, 36, 44, 47, 50, 53, 61, 63, 99, 100, 108, 111, 114, 117, 125, 127};

const int SV3D_CAL_REG_WR_DELAY(3000000);// delay before write to SV3D cal register in microsec

const string fbStandard = "LTXC_PHX_FINGER_HSI1x";
const string fbTermination = "";

// verbose bits
enum {
  SUPPORT_INFO      = 0x1,
  AVG_DATA_SAMPLES  = 0x2,
  SWITCH_STATE_INFO = 0x4,
  SIM_TRACE         = 0x8,
};

enum HSI2xDutRly{
  AC_CTRL     = 0x0001,
  DC_CTRL     = 0x0004,
  CM_DRV      = 0x0010,
  CM_DUT      = 0x0040,
  PMU_CTRL    = 0x0100,
  SP_DRV_RCV  = 0x0400,
  DUT_SAFE    = 0x1000,
  DUT_ALL     = DUT_SAFE | SP_DRV_RCV | PMU_CTRL | CM_DUT | CM_DRV | DC_CTRL | AC_CTRL,
};

enum HSI2xSwitchState{
  DISCONNECT          = 0,
  CONNECT
};

enum DcvMode {
  // Values correspond to integers used in the XML files, for task parameter
  // DcvMode.
  CHECKER = 1,
  CALIBRATE = 2,
  VERIFY = 3,
};

enum HSI2xSwitchtoCalbusList{

  //Force/Sense switches
  UNKNOWN_SWITCH       = 0x00000000,
  EF1                  = 0x00000001,
  EF2                  = 0x00000002,
  EF3                  = 0x00000004,
  EF4                  = 0x00000008,
  EF5                  = 0x00000010,
  EF6                  = 0x00000020,
  EF7                  = 0x00000040,
  EF8                  = 0x00000080,
  EF9                  = 0x00000100,
  EF10                 = 0x00000200,
  R24P9                = 0x00001000,
  R100                 = 0x00002000,
  R499                 = 0x00004000,
  R2K37                = 0x00008000,
  R10K2                = 0x00010000,
  R47K5                = 0x00020000,
  R200K                = 0x00040000,
  R953K                = 0x00080000,

  //Other type of switches
  SPARE1                  = 0x00100000,
  SPARE2                  = 0x00200000,
  N2V25_RAW               = 0x00400000,
  BDGS                    = 0x00800000,
  CAL_DAC_MUX             = 0x01000000,
  V4V75_TEMP              = 0x02000000,
  NEG2V25_TEMP            = 0x04000000,
  MONITOR_TO_HF           = 0x08000000,
  VLOW_2V375              = 0x10000000,
  VLOW_GND                = 0x20000000,
  VLOW_NEG1V125           = 0x40000000,
  GSEN_0V1                = 0x80000000,

};

enum HSI2xSwitchtoCalbusType{
  FORCE                   = 0x1,
  SENSE                   = 0x2,
  OTHER_TYPE              = 0x4,
};

enum HSI2xCalRly{
  HF             = 0x0001,
  LF             = 0x0004,
  HS             = 0x0010,
  LS             = 0x0040,
  GUARD          = 0x0100,
  CALBUS_ALL = HF | LF | HS | LS | GUARD,
};

enum SV3DLevelsCalTypes{
  SV3D_SWING = 0,
  SV3D_VOD,  
};


class PinInfoStatusData{
public:
  std::vector<double> meas1D;
  std::vector<double> expect1D;
  int slot;
  int chNum;
  bool isPass;
  PinInfoStatusData() : slot(-1), chNum(-1), isPass(true) {}
  PinInfoStatusData(const PinInfoStatusData &from);
  PinInfoStatusData & operator=(const PinInfoStatusData&);
};

class SD1DcvUtil {
public:
  // Used of type of the HSI1x
  static int     slot_num[40];
  static int     slot_rate[40];
  static int     slot_count;

  static const int hi_freq = 2; // 0=400Mbps, 1=4Gbps, 2=8.5Gbps, 3=12.5Gbps

  static Core::Instrument *lbMod0;
  static Core::Instrument *lbMod1;
  static Core::Instrument *curLB;

  //****************************************************************************************
  // Time delay function
  //****************************************************************************************
  static void microSecDly(const utl_IPinML &iPins, int waitMicroSec);

  //****************************************************************************************
  // This is used to generate slot list for the variations of the HSI1x slots.
  //****************************************************************************************
  static void  buildTestSlot( const utl_IPinML & iPins);

  //****************************************************************************************
  // This is used to group the pins into four pin groups, transmit pointive,
  // transmit negative, receive positive and receive negative. Where the pin maps 
  // are used to tell how to pair the transmit pins and receive pins.
  //
  // ARGS:
  //  iPins
  //      All select channels from SMC+
  //  txppins
  //  txnpins
  //  rxppins
  //  rxnpins
  //      Return pin groups
  //  map_tx
  //  map_rx
  //      Base on the index of two arrays to know the pairing status
  //  map_count
  //      Number of channels to pairing.
  //
  //  RETURNS:
  //
  //****************************************************************************************
  static void buildChannelGroups( const utl_IPinML & iPins, int freq_select,
                                  PinML &txppins, PinML &txnpins,
                                  PinML &rxppins, PinML &rxnpins,
                                  int *map_tx, int *map_rx, int map_count);

  //****************************************************************************************
  // Set the data rate of the selected channels
  //
  // ARGS:
  //  iPins
  //      All selected channels
  //  data_rate
  //      Data rate value in unit of Mbps.
  //  hw_support
  //      Used by hardware engineering
  //
  //  RETURN:
  //****************************************************************************************
  static void setBaseFreq(const utl_IPinML& iPins, double data_rate, bool hw_support = false);

  static bool reflashBoard(const utl_IPinML& iPins);
  static bool reflashBoard(const utl_IPinML& iPins, bool TxOnly);

  static void updateCal(const utl_IPinML& iPins, bool hw_support);

  static bool FingerBoardCheck(const utl_IPinML& iPins, string fbName = "LTXC_PHX_FINGER_HSI1x");

  static void SetupSwitchKF(const utl_IPinML& iPins, int type);

  //****************************************************
  // This routine can be used under per slot only
  // 
  // Return value = true  ===> HSI1x
  //              = dalse ===> HSI2x
  //****************************************************
  static bool   IsHSI1x(const utl_IPinML & iPins);

  static double convert_pre_post2(int val);

  static double convert_post1(int val);

  static void   convert_tx_to_map_index(int chan, int &group, int &index);

  static void   convert_rx_to_map_index(int chan, int group, int &index);

  static string getFile(string filename);

  static int    updateEmphGainEqu(string file_name, bool debug = false, int mode = 0, int pre = 0, int post1 = 0, int post2 = 0, int dcgain = 0, int equ = 0);

  static void   setupLaneCompensation(PinML txppins, PinML rxppins,
                                int relay_state, int freq_select, int freq_use, double vswing, bool debug=false);

  static void setSV3DCalModeState(const utl_IPinML& iPins, int caltype, int value);

  static void writeSwingDefaultCaltoHwTempRegs(const utl_IPinML& iPins, bool isRead = false);

  static void writeVodDefaultCaltoHwTempRegs(const utl_IPinML& iPins, bool isRead = false);

  static void connectMechaRly( utl_IPinML const & iPins, int mechaRly, HSI2xSwitchState state);
  static void safeDisconnect(const utl_IPinML& iPins);
  static bool datalogMeasurements(utl_IPinML const & iPins,
    int testID,
    FloatM1D &measM1D,
    double expected,
    double loLimit,
    double hiLimit,
    DCV::DLOG_UNIT_ENUM BASE_UNIT,
    const std::stringstream &dlogMsg,
    bool simulation);

  static bool datalogMeasurements(utl_IPinML const & iPins,
    int testID,
    FloatS1D &measS1D,
    double expected,
    double loLimit,
    double hiLimit,
    DCV::DLOG_UNIT_ENUM BASE_UNIT,
    const std::stringstream &dlogMsg,
    bool simulation);

  static void getPinMLFromIPinMLForHsix(
    const utl_IPinML & iPins,
    PinML & hsi1xPins,
    PinML & hsi2xPins);

  static void connectSwitchtoCalbus( utl_IPinML const & iPins,const int switchRly, int type, HSI2xSwitchState state);
    
  static utl_IPinML getPerPpmuIPinML(const utl_IPinML & iPins, int pmuChipChan);
    
  static HSI2xSwitchtoCalbusList getPpmuEFSwitch(int ppmuChannel);
    
  static int getPpmuNumber(int ppmuChannel);
    
  static double convertSignInt2Double(int hwVal, double lsb, unsigned int usedBits);
    
  static void connectCalBusToBackplane( utl_IPinML const & iPins, int calbusRly, HSI2xSwitchState state);
    
  static void getChanListofPmuPort(int pmuPort, std::vector <int> &chanList);
    
  static void getChanListofPmuChan(int pmuChan, std::vector <int> &chanList);
    
  static int getPpmuChan(int Channel);

  static void getStr2DoubleVector(std::string strData, std::vector<double> & vectorData);

  static int getFilePreEmphasisParameters(PreEmphasisFileData& paramData);

  static bool isCphyExecutionFlow();
};
