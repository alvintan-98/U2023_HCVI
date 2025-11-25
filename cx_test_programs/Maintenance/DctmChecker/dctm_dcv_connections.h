//******************************************************************************
//
//  Module : dctm_dcv_connections.hxx
//  Purpose: Header file for DctmDcvConnections class
//
//******************************************************************************

#ifndef DCTM_DCV_CONNECTIONS_HXX
#define DCTM_DCV_CONNECTIONS_HXX

//#include <IDrivers/IDrivers.h>
#include <diagCriteria.hxx>
#include "LbSupport.h"          // For HVLB_SWITCHES

//static unsigned short hvlb_cpld_reg[24];
// =
//{
//  3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
//};


enum DctmConnectDvmEnum
{
    DCTM_CONNECT_DVM_AC_DIFF,
    DCTM_CONNECT_DVM_AC_DIFF_HI,
    DCTM_CONNECT_DVM_AC_DIFF_LO,
    DCTM_CONNECT_DVM_AC_HIGND,
    DCTM_CONNECT_DVM_AC_LOGND,
    DCTM_CONNECT_DVM_AC_DIFF_SRC,
    DCTM_CONNECT_DVM_AC_DIFF_MTR,
    DCTM_CONNECT_DVM_AC_MTR_HI,
    DCTM_CONNECT_DVM_AC_MTR_LOW,
    DCTM_CONNECT_DVM_AC_SRC_HI,
    DCTM_CONNECT_DVM_AC_SRC_LOW
};

enum DctmDcvConnectionModeEnum
{
    DCTM_DCV_CONNECTION_MODE_ONBOARD,    // Connects made via the Dctm Onboard connections
    DCTM_DCV_CONNECTION_MODE_SPECIALTY,  // Connections made via the Dctm Specialty IO connections
    DCTM_DCV_CONNECTION_MODE_BACKPLANE,  // Connections made via the Dctm Backplane IO connections on HVLB
    DCTM_DCV_CONNECTION_MODE_BACKPLANEHCLB,  // Connections made via the Dctm Backplane IO connections on HCLB
    DCTM_DCV_CONNECTION_MODE_ABUS,       // Connections made via the Testers Abus
    DCTM_DCV_CONNECTION_MODE_NUM,
    DCTM_DCV_CONNECTION_MODE_UNKNOWN
};

// DC Enumerated Test Connection Names within a Slot and Channel
enum DctmDcvConnectDCEnum
{
    // Use in DC Test
    DCTM_CONNECTION_DM_OFFSET,                        // DC Meter Offset Test Connections
    DCTM_CONNECTION_DM_GAIN,                         // DC Meter Gain Test Connections
    DCTM_CONNECTION_DM_GAIN_HI,                       // DC Meter Gain High Meter Test Connections
    DCTM_CONNECTION_DM_GAIN_LO,                       // DC Meter Gain Low Meter Test Connections
    DCTM_CONNECTION_DM_GAIN_COMBINED,                 // DC Meter Gain Combined Test Connections
    DCTM_CONNECTION_DM_COMMODE,                       // DC Meter Common Mode Test Connections
    DCTM_CONNECTION_DM_COMMODE_HI,                       // DC Meter Common Mode Test Connections
    DCTM_CONNECTION_DM_COMMODE_LO,                       // DC Meter Common Mode Test Connections
    DCTM_CONNECTION_DM_CK_SRC_TO_DUT,                 // DC Source to DUT for AC Meter Range Test
    DCTM_CONNECTION_DM_CK_SRC_TO_HI_DUT,              // DC Source to DUT HI for AC Meter CMRR Test
    DCTM_CONNECTION_DS_COMMODE,                       // DC Source Common Mode Test Connections
    DCTM_CONNECTION_DS_COMMODE_MEAS,                  // DC Source Common Mode Test Measure Connections
    DCTM_CONNECTION_DS_COMMODE_HI_MEAS,               // DC Meter Common Mode Test Source High Measure Connections
    DCTM_CONNECTION_DS_COMMODE_LO_MEAS,               // DC Meter Common Mode Test Source Low Measure Connections
    DCTM_CONNECTION_DS_OFFSET,                        // DC Source Offset Test Connections
    DCTM_CONNECTION_DS_GAIN,                          // DC Source Gain Test Connections
    DCTM_CONNECTION_DS_LINEARITY_DVM,                 // DC Source DVM Linearity Test Connections
    DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC,         // DC Source INL2DNL Source Oonl Test Connections
    DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC_MTR,     // DC Source INL2DNL Source and Meter Test Connections
    DCTM_CONNECTION_DM_LINEARITY,                     // DC Meter High and Low Linearity Test Connections
    DCTM_CONNECTION_DSM_OFFSET,                       // DC Source&Meter Offset Test Connections
    DCTM_CONNECTION_DSM_GAIN_TESTCHAN,                // DC Source&Meter Gain Test Chan Connections
    DCTM_CONNECTION_DSM_GAIN_DRIVECHAN,               // DC Source&Meter Gain Drive Chan Connections
    DCTM_CONNECTION_DSM_CMRR_TESTCHAN,                // DC Source&Meter CMRR Test Chan Connections

    DCTM_CONNECTION_DSM_LINEARITY_TESTCHAN,           // DC Source&Meter Linearity Test Chan Connections
    DCTM_CONNECTION_DSM_LINEARITY_DRIVECHAN,          // DC Source&Meter Linearity Drive Chan Connections

    DCTM_CONNECTION_HPMH_to_ABUS12,
    DCTM_CONNECTION_HPMH_to_ABUS34,

    DCTM_CONNECTION_DM_CK_SRC_TO_ABUS,                //Connect Stable source to internal and external ABUS
    DCTM_CONNECTION_DM_CK_SRC_TO_ABUS_INT,            //Connect Stable source to internal  ABUS                                      //
    DCTM_CONNECTION_DM_CK_CONNECT_ABUS12,             //Connect Internal ABUS to External ABUS
    DCTM_CONNECTION_DM_CK_CONNECT_ABUS34,             //Connect Internal ABUS to External ABUS

    // Used in AC Tests
    DCTM_CONNECTION_D_ABUS12_HPM,                     // Connect all ABusses 1&2 to DVM connections
    DCTM_CONNECTION_D_ABUS34_HPM,                     // Connect all ABusses 3&4 to DVM connections

    DCTM_CONNECTION_D_NUM,                            // Number of DC Enums
    DCTM_CONNECTION_D_UNKNOWN
};

// AC Enumerated Test Connection Names within a Slot and Channel
enum DctmDcvConnectACEnum
{
    DCTM_CONNECTION_AM_CK_RANGES12,
    DCTM_CONNECTION_AM_CK_RANGES34,
    DCTM_CONNECTION_AM_CK_CLAMP,
    DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_HI12,
    DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO12,
    DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_HI34,
    DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO34,
    DCTM_CONNECTION_AM_CK_ALTERNATECLOCKING,
    DCTM_CONNECTION_AM_CK_SYNCBUS,
    DCTM_CONNECTION_AM_CK_LOWPASSFILTER,
    DCTM_CONNECTION_AM_CK_SPECTRUM,
    DCTM_CONNECTION_AM_CK_CMRR12,
    DCTM_CONNECTION_AM_CK_CMRR34,
//dont change order below used in checker for loop to check input modes
    DCTM_CONNECTION_AM_CK_DIFF,
    DCTM_CONNECTION_AM_CK_PSEUDO_DIFF,
    DCTM_CONNECTION_AM_CK_SE_POS_LOCAL,
    DCTM_CONNECTION_AM_CK_SE_POS_REMOTE,
    DCTM_CONNECTION_AM_CK_SE_NEG_LOCAL,
    DCTM_CONNECTION_AM_CK_SE_NEG_REMOTE,
    DCTM_CONNECTION_AM_CK_SE_POS_NULL ,
    DCTM_CONNECTION_AM_CK_SE_NEG_NULL,
    DCTM_CONNECTION_AM_CK_DIFF_NULL,


    DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_TEST,
    DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_DUT,
    DCTM_CONNECTION_AS_CK_RANGES_CORRECTIONDAC,
    DCTM_CONNECTION_AS_CK_RANGES_COMMODEDAC,
    DCTM_CONNECTION_AS_CK_RANGES_COMMODETRIMDAC,
    DCTM_CONNECTION_AS_CK_RANGES_HARMDAC_TEST,
    DCTM_CONNECTION_AS_CK_RANGES_HARMDAC_DUT,
    DCTM_CONNECTION_AS_CK_NOTCH_TEST,
    DCTM_CONNECTION_AS_CK_NOTCH_DUT,
    DCTM_CONNECTION_AS_CK_NOTCH_ABUSSES,
    DCTM_CONNECTION_AS_CK_RANGES_LOWPASSFILTER,
    DCTM_CONNECTION_AS_CK_RANGES_SYNCBUS,
    DCTM_CONNECTION_AS_CK_RANGES_OUTPUTIMPEDANCE,
    DCTM_CONNECTION_AS_CK_RANGES_SHORTCIRCUITCURRENT,
    DCTM_CONNECTION_ASM_RANGES,
    DCTM_CONNECTION_ASM_SOURCE0,
    DCTM_CONNECTION_ASM_SAMPLINGRATE,
    DCTM_CONNECTION_ASM_FULLDIFFCONNECT,
    DCTM_CONNECTION_ASM_PSEUDODIFFCONNECT,
    DCTM_CONNECTION_ASM_DIRECTMODE,
    DCTM_CONNECTION_ASM_NULLMODE,
    DCTM_CONNECTION_ASM_COMMODESOURCE,
    DCTM_CONNECTION_ASM_WITHLOAD,
    DCTM_CONNECTION_ASM_SPECTRUM,
    DCTM_CONNECTION_ASM_NULLSOURCECONNECT,

    // AC Cal/Vfy
    DCTM_CONNECTION_AM_CV_DIRECT_ACC_TEST,
    DCTM_CONNECTION_AM_CV_DIRECT_ACC_DUT,
    DCTM_CONNECTION_AM_CV_NULL_ACC_TEST,
    DCTM_CONNECTION_AM_CV_NULL_ACC_DUT,
    DCTM_CONNECTION_AM_CV_DIRECT_SPECTRUM_TEST,
    DCTM_CONNECTION_AM_CV_DIRECT_SPECTRUM_DUT,
    DCTM_CONNECTION_AM_CV_NULL_SPECTRUM_TEST,
    DCTM_CONNECTION_AM_CV_NULL_SPECTRUM_DUT,
    DCTM_CONNECTION_AS_CV_CMRR_TEST,
    DCTM_CONNECTION_AS_CV_CMRR_DUT,
    DCTM_CONNECTION_AS_CV_COMDAC_TEST,
    DCTM_CONNECTION_AS_CV_COMDAC_DUT,
    DCTM_CONNECTION_AS_CV_MAINDAC_TEST,
    DCTM_CONNECTION_AS_CV_MAINDAC_DUT,
    DCTM_CONNECTION_AS_CV_NOTCH_TEST,
    DCTM_CONNECTION_AS_CV_NOTCH_DUT,
    DCTM_CONNECTION_AS_CV_NOTCH_ABUSSES,
    DCTM_CONNECTION_AS_CV_NOTCH_FILTER,
    DCTM_CONNECTION_AS_CV_HARMDAC_TEST,
    DCTM_CONNECTION_AS_CV_HARMDAC_DUT,
    DCTM_CONNECTION_AS_CV_DIFFOFF_TEST,
    DCTM_CONNECTION_AS_CV_DIFFOFF_DUT,
    DCTM_CONNECTION_AS_CV_HARMONICCORRECTION_TEST,
    DCTM_CONNECTION_AS_CV_HARMONICCORRECTION_DUT,
    DCTM_CONNECTION_AS_CV_DIFFIMBALANCE_TEST,
    DCTM_CONNECTION_AS_CV_DIFFIMBALANCE_DUT,
    DCTM_CONNECTION_AS_CV_DIRECT_SPECTRUM_TEST,
    DCTM_CONNECTION_AS_CV_DIRECT_SPECTRUM_DUT,
    DCTM_CONNECTION_AS_CV_NULL_SPECTRUM_TEST,
    DCTM_CONNECTION_AS_CV_NULL_SPECTRUM_DUT,

    //meter cal connections
    DCTM_CONNECTION_AM_CV_DIRECT_DIFF_GAIN,
    DCTM_CONNECTION_AM_CV_DIRECT_PSEUDO_GAIN,
    DCTM_CONNECTION_AM_CV_DIRECT_SEP_GAIN,
    DCTM_CONNECTION_AM_CV_DIRECT_SEN_GAIN,
DCTM_CONNECTION_AM_CV_SRC_SEN_MTRP12,
    DCTM_CONNECTION_AM_CV_SRC_SEN_MTRP34,

DCTM_CONNECTION_AM_CV_SRC_SEP_MTRP12,
DCTM_CONNECTION_AM_CV_SRC_SEP_MTRP34,


    DCTM_CONNECTION_AM_CV_DIRECT_OFFSET,

    DCTM_CONNECTION_AM_CV_NULL_DIFF_GAIN,
    DCTM_CONNECTION_AM_CV_NULL_SEP_GAIN,
    DCTM_CONNECTION_AM_CV_NULL_SEN_GAIN,
    DCTM_CONNECTION_AM_CV_NULL_DIFF_OFFSET,
    DCTM_CONNECTION_AM_CV_NULL_SEP_OFFSET,
    DCTM_CONNECTION_AM_CV_NULL_SEN_OFFSET,
    DCTM_CONNECTION_A_NUM,                            // Number of AC Enums
    DCTM_CONNECTION_A_UNKNOWN
};


struct hvlb_switch
{
      HVLB_SWITCHES channel;
      HVLB_SWITCHES quad;
};

struct hclb_switch
{
      HCLB_SWITCHES channel;
      HCLB_SWITCHES channel1;
      HCLB_SWITCHES slotsel;
};


class DctmDcvConnections
{
   private:
      Dctm*                      _pDctmDriver;
      DctmDcvConnectionModeEnum  _ConnectModeEnum;
      unsigned long long         _OnboardRelaysDC[DCTM_CONNECTION_D_NUM];
      unsigned long long         _SpecialtyRelaysDC[DCTM_CONNECTION_D_NUM];
      unsigned long long         _BackplaneRelaysDC[DCTM_CONNECTION_D_NUM];

      unsigned long long         _OnboardRelaysAC[DCTM_CONNECTION_A_NUM];
      unsigned long long         _SpecialtyRelaysAC[DCTM_CONNECTION_A_NUM];
      unsigned long long         _BackplaneRelaysAC[DCTM_CONNECTION_A_NUM];
      unsigned long long         _ABusRelaysAC[DCTM_CONNECTION_A_NUM];

      DCV::DiagCriteriaFlt            _DlogF;

   public:
      DctmDcvConnections( Dctm* pdctmDriver, DctmDcvConnectionModeEnum connectModeEnum);
      ~DctmDcvConnections();

      void MapOnboardConnections();
      void MapSpecialtyConnections();
      void MapBackplaneConnections();
      void MapABusConnections();

      bool ConnectDC( int slotNum, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
      bool DisconnectDC( int slotNum, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
      bool DisconnectDCAll();

      bool ConnectAC( int slotNum, int chanNum, DctmDcvConnectACEnum connectNameEnum );
      bool ConnectAC( int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum,int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum  );
      bool DisconnectAC( int slotNum, int chanNum, DctmDcvConnectACEnum connectNameEnum );
      bool DisconnectACAll();

      bool ConnectACDvm( int testSlotNum, int testChantNum, DctmConnectDvmEnum dvmConnectEnum);
      bool DisconnectACDvm(  int testSlotNum, int testChantNum, DctmConnectDvmEnum  dvmConnectEnum  );
      bool ConnectOnboardACDvm( int testSlotNum, int testChantNum, DctmConnectDvmEnum dvmConnectEnum);
      bool DisconnectOnboardACDvm(  int testSlotNum, int testChantNum, DctmConnectDvmEnum  dvmConnectEnum  );
      // hclb
      bool ConnectHclbACDvm( int testSlotNum, int testChantNum, DctmConnectDvmEnum dvmConnectEnum);
      bool DisconnectHclbACDvm(  int testSlotNum, int testChantNum, DctmConnectDvmEnum  dvmConnectEnum  );

      // For these functions can be used elsewhere.
      static void connect_hvlb_MeasureBus(int slotNum, int chanNum);
      static void disconnect_hvlb_MeasureBus(int slotNum, int chanNum);
      static void disconnect_hvlb_AllBus();
      // hclb
      static void connect_hclb_ACLoadBus(int slotNum, int chanNum);
      static void connect_hclb_ACLoadBusHi(int slotNum, int chanNum);
      static void connect_hclb_ACLoadBusLo(int slotNum, int chanNum);
      static void connect_hclb_ACMeasureBus(int slotNum, int chanNum);
      static void connect_hclb_ACMeasureGndBus(int slotNum, int chanNum);
      static void connect_hclb_DCLoadBus(int slotNum, int chanNum);
      static void connect_hclb_DCMeasureBus(int slotNum, int chanNum);
      static void connect_hclb_DCMeasureGndBus(int slotNum, int chanNum);
      static void connect_hclb_MeasureDZPath(int slotNum, int chanNum);
      static void disconnect_hclb_ACLoadBus(int slotNum, int chanNum);
      static void disconnect_hclb_ACMeasureBus(int slotNum, int chanNum);
      static void disconnect_hclb_ACMeasureGndBus(int slotNum, int chanNum);
      static void disconnect_hclb_DCLoadBus(int slotNum, int chanNum);
      static void disconnect_hclb_DCMeasureBus(int slotNum, int chanNum);
      static void disconnect_hclb_MeasureDZPath(int slotNum, int chanNum);
      static void disconnect_hclb_AllBus();

   private:
       bool ConnectACOnboard( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );
       bool ConnectACSpecialty( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum  );
       bool ConnectACBackplane( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum  );
       bool ConnectACABus( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum  );

       bool DisconnectACOnboard( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );
       bool DisconnectACSpecialty( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );
       bool DisconnectACBackplane( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );
       bool DisconnectACABus( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );
       //hclb
       bool ConnectHclbACBackplane( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum  );
       bool DisconnectHclbACBackplane( int slotNUm, int chanNum, DctmDcvConnectACEnum connectNameEnum );

       bool ConnectACOnboard(   int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum, int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum );
       bool ConnectACSpecialty( int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum, int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum  );
       bool ConnectACBackplane( int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum, int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum  );
       bool ConnectACABus(      int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum, int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum  );
       //hclb
       bool ConnectHclbACBackplane( int testslotNum, int testchanNum, DctmDcvConnectACEnum testconnectNameEnum, int dutslotNum,  int dutchanNum,  DctmDcvConnectACEnum dutconnectNameEnum  );


       bool ConnectDCOnboard( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
       bool ConnectDCSpecialty( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum  );
       bool ConnectDCBackplane( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum  );
       bool DisconnectDCOnboard( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
       bool DisconnectDCSpecialty( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
       bool DisconnectDCBackplane( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum );
       //hclb
       bool ConnectHclbDCBackplane( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum  );
       bool DisconnectHclbDCBackplane( int slotNUm, int chanNum, DctmDcvConnectDCEnum connectNameEnum );

      void hvlb_DVMswitch(bool sel_s1 = FALSE, bool sel_s2 = FALSE, bool sel_s3 = FALSE, bool sel_s4 = FALSE);
      // hclb
      void hclb_ACDVMswitch(bool sel_s1 = FALSE, bool sel_s2 = FALSE, bool sel_s3 = FALSE);
      void hclb_DCDVMswitch(bool sel_s1 = FALSE, bool sel_s2 = FALSE, bool sel_s3 = FALSE, bool sel_s4 = FALSE);
};

#endif
