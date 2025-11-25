/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#pragma once  // does not to work with 3rd party for nighthawk because include paths are on two different disk inode numbers (in build and in vobs) - need #ifndef header guard
#ifndef UTLRFCOMMON_H
#define UTLRFCOMMON_H

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL
#include <UnisonRFCommon.h>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMERATIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

namespace UTL
{


  inline RF_TONE &operator++(RF_TONE& c) 
  { 
    return c = RF_TONE(c + 1); 
  }

  enum RF_SOURCE_SETUP_MODE
  {
  	RF_SOURCE_SETUP_CW     = 0,
  	RF_SOURCE_SETUP_2TONE  = 1
  };
  
  typedef EnumS<RF_SOURCE_SETUP_MODE>  RFSourceSetupModeS;

  // port module source input
  enum RF_PORT_SRC_MODE
  {
        RF_PORT_SRC_MODE_ISOLATED,
        RF_PORT_SRC_MODE_A,
        RF_PORT_SRC_MODE_B
  };

  typedef EnumS<RF_PORT_SRC_MODE> RFPortSrcModeS;

  // port module receive input
  enum RF_PORT_RCV_MODE
  {
	RF_PORT_RCV_MODE_ISOLATED,     // Receiver in isolation state with DUT Gain in terminated state (the default state as per the HWENG document)
    RF_PORT_RCV_MODE_SCALAR,       // Receiver in scalar measure state (with no source), does not include high-power scalar measurement
    RF_PORT_RCV_MODE_INCIDENT,     // Receiver in incident measure state (with source enabled and measure using incident leg)
    RF_PORT_RCV_MODE_REFLECTED_TERM, RF_PORT_RCV_MODE_REFLECTED = RF_PORT_RCV_MODE_REFLECTED_TERM, // Receiver in high-power scalar measure state (with no source)
    RF_PORT_RCV_MODE_SOURCE,       // Module port in source state with no measure
    RF_PORT_RCV_MODE_REFLECTED_SRC,// Receiver in reflect measure state (with source enabled and measure using reflect leg)
  };

  typedef EnumS<RF_PORT_RCV_MODE> RFPortRcvModeS;
   
  // port module receive gain stage
  enum RF_PORT_GAIN
  {
	RF_PORT_GAIN_TERMINATED,
	RF_PORT_GAIN_OFF,
	RF_PORT_GAIN_ON
  };
  
  typedef EnumS<RF_PORT_GAIN> RFPortGainS;

  // port module receive RF filter
  enum RF_PORT_DISCRIMINATOR
  {
    RF_PORT_DISCRIMINATOR_3_2GHZ,
    RF_PORT_DISCRIMINATOR_1_6GHZ,
    RF_PORT_DISCRIMINATOR_BYPASS,
    RF_PORT_DISCRIMINATOR_5GHZ,
    RF_PORT_DISCRIMINATOR_NUM
  };

  typedef EnumS<RF_PORT_DISCRIMINATOR>   RFPortDiscriminatorS;
  typedef EnumM<RF_PORT_DISCRIMINATOR>   RFPortDiscriminatorM;
  typedef EnumM1D<RF_PORT_DISCRIMINATOR> RFPortDiscriminatorM1D;


  // port module receive IF diplexers
  enum RF_PORT_DIPLEXER
  {
    RF_PORT_DIPLEXER_7MHZ,
    RF_PORT_DIPLEXER_50MHZ,
    RF_PORT_DIPLEXER_200MHZ,
    RF_PORT_DIPLEXER_BYPASS,
    RF_PORT_DIPLEXER_400MHZ,
    RF_PORT_DIPLEXER_800MHZ,
    RF_PORT_DIPLEXER_3200MHZ,
    RF_PORT_DIPLEXER_NUM
  };

  typedef EnumS<RF_PORT_DIPLEXER> RFPortDiplexerS;

  inline RF_PORT_DIPLEXER &operator++(RF_PORT_DIPLEXER& c) 
  { 
    return c = RF_PORT_DIPLEXER(c + 1); 
  }

  // port module receive IF filters (DragonRF, Raven, HMM and RedDragon)
  enum RF_PORT_FILTER
  { // ---- DragonRF -------,  ---- Raven -----------------,  ---- HWM ------------------,  ---- RedDragon ------------
    RF_PORT_FILTER_BP_1MHZ,    RF_PORT_FILTER_ISOLATED  = 0,                                RF_RD_FILTER_BP_1MHZ = 0,
    RF_PORT_FILTER_LP_25MHZ,   RF_PORT_FILTER_HP_180MHZ = 1,  RF_HMM_FILTER_LP_50MHz  = 1,  RF_RD_FILTER_HP_1000MHZ = 1,
    RF_PORT_FILTER_LP_50MHZ,   RF_PORT_FILTER_BYPASS    = 2,  RF_HMM_FILTER_LP_200MHz = 2,  RF_RD_FILTER_LP_50MHZ = 2,
    RF_PORT_FILTER_LP_100MHZ,  RF_PORT_FILTER_LP_45MHZ  = 3,  RF_HMM_FILTER_BYPASS    = 3,  RF_RD_FILTER_LP_1000MHZ = 3,
    RF_PORT_FILTER_LP_200MHZ,                                                               RF_RD_FILTER_BYPASS = 4,
                                                                                            RF_RD_FILTER_LP_100MHZ = 5,
                                                                                            RF_RD_FILTER_LP_200MHZ = 6,
                                                                                            RF_RD_FILTER_LP_25MHZ = 7,
    RF_PORT_FILTER_NUM
  };

  typedef EnumS<RF_PORT_FILTER> RFPortFilterS;

  // module support board receive IF filters (RedDragon)
  enum RF_MSB_FILTER
  { // ---- RedDragon ------------
    RF_MSB_FILTER_LP_900MHZ  = 0,
    RF_MSB_FILTER_LP_1900MHZ = 1,
    RF_MSB_FILTER_LP_2400MHZ = 2,
    RF_MSB_FILTER_BYPASS     = 3,
    RF_MSB_FILTER_NUM
  };

  typedef EnumS<RF_MSB_FILTER> RFMSBFilterS;
  
  //Red Dragon Filter Enums
  enum RFRD_PORT_FILTER
  { // Mapped back to specific RF_PORT_FILTER, which driver uses
    RFRD_PORT_FILTER_BP_1MHZ    = RF_RD_FILTER_BP_1MHZ,
    RFRD_PORT_FILTER_HP_1000MHZ = RF_RD_FILTER_HP_1000MHZ,
    RFRD_PORT_FILTER_LP_50MHZ   = RF_RD_FILTER_LP_50MHZ,
    RFRD_PORT_FILTER_LP_1000MHZ = RF_RD_FILTER_LP_1000MHZ,
    RFRD_PORT_FILTER_BYPASS     = RF_RD_FILTER_BYPASS,
    RFRD_PORT_FILTER_LP_100MHZ  = RF_RD_FILTER_LP_100MHZ,
    RFRD_PORT_FILTER_LP_200MHZ  = RF_RD_FILTER_LP_200MHZ,
    RFRD_PORT_FILTER_LP_25MHZ   = RF_RD_FILTER_LP_25MHZ
  };

  typedef EnumS<RFRD_PORT_FILTER> RFRDPortFilterS;

  inline RF_PORT_FILTER &operator++(RF_PORT_FILTER& c) 
  { 
    return c = RF_PORT_FILTER(c + 1); 
  }


  inline RF_MODULATION_MODE &operator++(RF_MODULATION_MODE& c) 
  { 
    return c = RF_MODULATION_MODE(c + 1); 
  }


// Harmonic Measure Module Enums
// HMM IF filter selection
enum RF_HMM_IF_FILTER 
{
    RF_HMM_IF_FILTER_GND,
    RF_HMM_IF_FILTER_50MHz,
    RF_HMM_IF_FILTER_200MHz,
    RF_HMM_IF_FILTER_BYPASS,
    RF_HMM_IF_FILTER_NUM,
};
typedef EnumS<RF_HMM_IF_FILTER> RFHmmIFFilterS;
      
  // source paths
  enum RF_SRC_PATH
  {
    RF_SRC_PATH_UNKNOWN = 0,
    RF_SRC_PATH_1 = 1,
    RF_SRC_PATH__0DB_GAIN_0DB_GAIN__0DB = RF_SRC_PATH_1,
    RF_SRC_PATH_2,
    RF_SRC_PATH__0DB_GAIN_8DB_GAIN__0DB = RF_SRC_PATH_2,
    RF_SRC_PATH_3,
    RF_SRC_PATH__0DB_GAIN_4DB_GAIN__0DB = RF_SRC_PATH_3,
    RF_SRC_PATH_4,
    RF_SRC_PATH__0DB_GAIN_0DB_THRU__0DB = RF_SRC_PATH_4,
    RF_SRC_PATH_5,
    RF_SRC_PATH__0DB_GAIN_0DB_THRU__4DB = RF_SRC_PATH_5,
    RF_SRC_PATH_6,
    RF_SRC_PATH__0DB_GAIN_4DB_THRU__0DB = RF_SRC_PATH_6,
    RF_SRC_PATH_7,
    RF_SRC_PATH__0DB_GAIN_4DB_THRU__4DB = RF_SRC_PATH_7,
    RF_SRC_PATH_8,
    RF_SRC_PATH__0DB_GAIN_8DB_THRU__0DB = RF_SRC_PATH_8,
    RF_SRC_PATH_9,
    RF_SRC_PATH__0DB_GAIN_0DB_THRU_12DB = RF_SRC_PATH_9,
    RF_SRC_PATH_10,
    RF_SRC_PATH__0DB_GAIN_0DB_THRU_16DB = RF_SRC_PATH_10,
    RF_SRC_PATH_11,
    RF_SRC_PATH__0DB_THRU_0DB_GAIN__0DB = RF_SRC_PATH_11,
    RF_SRC_PATH_12,
    RF_SRC_PATH__0DB_THRU_0DB_THRU__0DB = RF_SRC_PATH_12,
    RF_SRC_PATH_13,
    RF_SRC_PATH__0DB_THRU_0DB_THRU__4DB = RF_SRC_PATH_13,
    RF_SRC_PATH_14,
    RF_SRC_PATH__0DB_THRU_0DB_THRU__8DB = RF_SRC_PATH_14,
    RF_SRC_PATH_15,
    RF_SRC_PATH__0DB_THRU_0DB_THRU_12DB = RF_SRC_PATH_15,
    RF_SRC_PATH_16,
    RF_SRC_PATH__0DB_THRU_0DB_THRU_16DB = RF_SRC_PATH_16,
    RF_SRC_PATH_17,
    RF_SRC_PATH__0DB_THRU_0DB_THRU_20DB = RF_SRC_PATH_17,
    RF_SRC_PATH_18,
    RF_SRC_PATH_28DB_THRU_0DB_THRU_20DB = RF_SRC_PATH_18,
    RF_SRC_PATH_19,
    RF_SRC_PATH__0DB_THRU_0DB_GAIN__4DB = RF_SRC_PATH_19,
    RF_SRC_PATH_NUM
  };

  typedef EnumS<RF_SRC_PATH> RFSrcPathS;
	typedef EnumM<RF_SRC_PATH> RFSrcPathM;
	typedef EnumM1D<RF_SRC_PATH> RFSrcPathM1D;

  enum RFNH_SOURCE_PATH
    {
      SRC_THRU_THRU       =0,
      SRC_GAIN_THRU ,    //LNA1
      SRC_THRU_GAIN_LF,  //LNA2
      SRC_THRU_GAIN_HF,  //PA2
      SRC_GAIN_GAIN_LF,  //LNA1-LNA2
      SRC_GAIN_GAIN_HF,  //LNA1-PA2
      SRC_ISOL,
      SRC_PATH_UNKNOWN,
      SRC_PATH_NUM
    };
  typedef EnumS<RFNH_SOURCE_PATH> RFNHSourcePathS;
  typedef EnumM<RFNH_SOURCE_PATH> RFNHSourcePathM;
  typedef EnumM1D<RFNH_SOURCE_PATH> RFNHSourcePathM1D;

  enum RFNH_RECV_GAIN
    {
      RECV_THRU_THRU       =0,
      RECV_GAIN_THRU,     //RX Stage 1
      RECV_THRU_GAIN,     //RX Stage 2
      RECV_GAIN_GAIN,     //RX Stage 1 & Stage 2
      RECV_ISOL,
      RECV_PATH_UNKNOWN,
      RECV_PATH_NUM
    };
  typedef EnumS<RFNH_RECV_GAIN>RFNHRecvGainS;

  enum RFNH_RECV_DISC
    {
      DISC_NO_FILTER     =0,
      DISC_HPF_1_6_GHZ,
      DISC_HPF_3_1_GHZ,
      DISC_ISOL
  };
  typedef EnumS<RFNH_RECV_DISC>RFNHRecvDiscS;

enum RFNH_RECV_IF_FILTER
  {
    IF_LPF_65_MHZ       =0,
    IF_LPF_200_MHZ,
    IF_ISOL
  };
  typedef EnumS<RFNH_RECV_IF_FILTER>RFNHRecvIFFilterS;

enum RFNH_RECV_FE_PATH
  {
    FE_SOURCE         =0,
    FE_RECV,
    FE_LOOPBACK,
    FE_ISOL
  };
  typedef EnumS<RFNH_RECV_FE_PATH>RFNHRecvFEPathS;



  // measure paths
  enum RF_RCV_PATH
  {
    RF_RCV_PATH_UNKNOWN = 0,
    RF_RCV_PATH_1 = 1,
    RF_RCV_PATH_0DB_GAIN_GAIN_GAIN = RF_RCV_PATH_1,
    RF_RCV_PATH_2,
    RF_RCV_PATH_0DB_GAIN_GAIN_THRU = RF_RCV_PATH_2,
    RF_RCV_PATH_3,
    RF_RCV_PATH_0DB_GAIN_THRU_THRU = RF_RCV_PATH_3,
    RF_RCV_PATH_4,
    RF_RCV_PATH_0DB_THRU_THRU_THRU = RF_RCV_PATH_4,
    RF_RCV_PATH_5,
    RF_RCV_PATH_12DB_THRU_THRU_THRU = RF_RCV_PATH_5,
    RF_RCV_PATH_6,
    RF_RCV_PATH_28DB_THRU_THRU_THRU = RF_RCV_PATH_6,
    RF_RCV_PATH_7,
    RF_RCV_PATH_REF_0DB_THRU_THRU = RF_RCV_PATH_7,
    RF_RCV_PATH_8,
    RF_RCV_PATH_REF_0DB_THRU_GAIN = RF_RCV_PATH_8,
    RF_RCV_PATH_9,
    RF_RCV_PATH_INC_6DB_GAIN_GAIN = RF_RCV_PATH_9,
    RF_RCV_PATH_10,
    RF_RCV_PATH_INC_6DB_GAIN_THRU = RF_RCV_PATH_10,
    RF_RCV_PATH_11,
    RF_RCV_PATH_INC_6DB_THRU_THRU = RF_RCV_PATH_11,
    RF_RCV_PATH_12,
    RF_RCV_PATH_REF_6DB_GAIN_GAIN = RF_RCV_PATH_12,
    RF_RCV_PATH_13,
    RF_RCV_PATH_REF_6DB_GAIN_THRU = RF_RCV_PATH_13,
    RF_RCV_PATH_14,
    RF_RCV_PATH_REF_6DB_THRU_THRU = RF_RCV_PATH_14,
    RF_RCV_PATH_15,
    RF_RCV_PATH_16,
    RF_RCV_PATH_17,
    RF_RCV_PATH_18,
    RF_RCV_PATH_19,
    RF_RCV_PATH_20,
    RF_RCV_PATH_NUM,
    
    RF_RCV_PATH_HMM_HARM=0x100,
  };

  typedef EnumS<RF_RCV_PATH> RFRcvPathS;
  typedef EnumM<RF_RCV_PATH> RFRcvPathM;
  typedef EnumM1D<RF_RCV_PATH> RFRcvPathM1D;


  // genarator #
  enum RF_GENERATOR
  {
    RF_GENERATOR_NONE = 0,
    RF_GENERATOR_1 = 1,
    RF_GENERATOR_2,
    RF_GENERATOR_3,
    RF_GENERATOR_4,
    RF_GENERATOR_5,
		RF_GENERATOR_HMM,
    RF_GENERATOR_NUM
  };

  typedef EnumS<RF_GENERATOR> RFGeneratorS;
  typedef EnumM<RF_GENERATOR> RFGeneratorM;
  typedef EnumM1D<RF_GENERATOR> RFGeneratorM1D;

  inline RF_GENERATOR &operator++(RF_GENERATOR& c)  
  { 
    return c = RF_GENERATOR(c + 1); 
  }


  // ports
  enum RF_PORT
  {
    RF_PORT_ALL = 0,
    RF_PORT_NONE = RF_PORT_ALL,
    RF_PORT_1 = 1,
		RF_PORT_FIRST = RF_PORT_1,
    RF_PORT_2,
    RF_PORT_3,
    RF_PORT_4,
    RF_PORT_5,
    RF_PORT_6,
    RF_PORT_7,
    RF_PORT_8,
    RF_PORT_9,
    RF_PORT_10,
    RF_PORT_11,
    RF_PORT_12,
    RF_PORT_13,
    RF_PORT_14,
    RF_PORT_15,
    RF_PORT_16,
    RF_PORT_17,
    RF_PORT_18,
    RF_PORT_19,
    RF_PORT_20,
    RF_PORT_21,
    RF_PORT_22,
    RF_PORT_23,
    RF_PORT_24,
    RF_PORT_25,
    RF_PORT_26,
    RF_PORT_27,
    RF_PORT_28,
    RF_PORT_29,
    RF_PORT_30,
    RF_PORT_31,
    RF_PORT_32,
		RF_PORT_LAST = RF_PORT_32,
	RF_PORT_33,
	RF_PORT_34,
    RF_PORT_35,
    RF_PORT_36,
    RF_PORT_37,
    RF_PORT_38,
    RF_PORT_39,
    RF_PORT_40,
    RF_PORT_41,
    RF_PORT_42,
    RF_PORT_43,
    RF_PORT_44,
    RF_PORT_45,
    RF_PORT_46,
    RF_PORT_47,
    RF_PORT_48,
	RF_PORT_49,
    RF_PORT_50,
    RF_PORT_51,
    RF_PORT_52,
    RF_PORT_53,
    RF_PORT_54,
    RF_PORT_55,
    RF_PORT_56,
    RF_PORT_57,
    RF_PORT_58,
    RF_PORT_59,
    RF_PORT_60,
    RF_PORT_61,
    RF_PORT_62,
    RF_PORT_63,
    RF_PORT_64,
    RF_PORT_65,
    RF_PORT_66,
    RF_PORT_67,
    RF_PORT_68,
    RF_PORT_69,
    RF_PORT_70,
    RF_PORT_71,
    RF_PORT_72,
    RF_PORT_73,
    RF_PORT_74,
    RF_PORT_75,
    RF_PORT_76,
    RF_PORT_77,
    RF_PORT_78,
    RF_PORT_79,
    RF_PORT_80,
    RF_PORT_81,
    RF_PORT_82,
    RF_PORT_83,
    RF_PORT_84,
    RF_PORT_85,
    RF_PORT_86,
    RF_PORT_87,
    RF_PORT_88,
    RF_PORT_89,
    RF_PORT_90,
    RF_PORT_91,
    RF_PORT_92,
    RF_PORT_93,
    RF_PORT_94,
    RF_PORT_95,
    RF_PORT_96,
        RF_PORT_LAST_PORTEXP = RF_PORT_96,
    RF_PORT_NUM
  };

  typedef EnumS<RF_PORT> RFPortS;

  inline RF_PORT &operator++(RF_PORT& c) 
  { 
    return c = RF_PORT(c + 1); 
  }


  // module #
  enum RF_MODULE
  {
    RF_MODULE_ALL  = 0,
		RF_MODULE_NONE = RF_MODULE_ALL,
    RF_MODULE_1,
    RF_MODULE_2,
    RF_MODULE_3,
    RF_MODULE_4,
    RF_MODULE_5,
    RF_MODULE_6,
    RF_MODULE_7,
    RF_MODULE_8
  };

  typedef EnumS<RF_MODULE> RFModuleS;

  inline RF_MODULE &operator++(RF_MODULE& c)  
  { 
    return c = RF_MODULE(c + 1); 
  }




 
  // brick #
  enum RF_BRICK
  {
  RF_BRICK_NONE = 0,
	  RF_BRICK_1 = 1,
	  RF_BRICK_2,
	  RF_BRICK_3,
	  RF_BRICK_4,
	  RF_BRICK_ALL
  };

  typedef EnumS<RF_BRICK> RFBrickS;

  inline RF_BRICK &operator++(RF_BRICK& c)  { return c = RF_BRICK(c + 1); }




  // port module source gain stage
  enum RF_PORT_SRC_GAIN
  {
    RF_PORT_SRC_NOISE,
    RF_PORT_SRC_GAIN_OFF,
    RF_PORT_SRC_GAIN_ON
  };
  typedef EnumS<RF_PORT_SRC_GAIN> RFPortSrcGainS;


  // ports
  enum RF_DSA
  {
    RF_DSA_0_00_dB,
    RF_DSA_0_25_dB,
    RF_DSA_0_50_dB,
    RF_DSA_0_75_dB,
    RF_DSA_1_00_dB,
    RF_DSA_1_25_dB,
    RF_DSA_1_50_dB,
    RF_DSA_1_75_dB,
    RF_DSA_2_00_dB,
    RF_DSA_2_25_dB,
    RF_DSA_2_50_dB,
    RF_DSA_2_75_dB,
    RF_DSA_3_00_dB,
    RF_DSA_3_25_dB,
    RF_DSA_3_50_dB,
    RF_DSA_3_75_dB,
    RF_DSA_4_00_dB,
    RF_DSA_4_25_dB,
    RF_DSA_4_50_dB,
    RF_DSA_4_75_dB,
    RF_DSA_5_00_dB,
    RF_DSA_5_25_dB,
    RF_DSA_5_50_dB,
    RF_DSA_5_75_dB,
    RF_DSA_6_00_dB,
    RF_DSA_6_25_dB,
    RF_DSA_6_50_dB,
    RF_DSA_6_75_dB,
    RF_DSA_7_00_dB,
    RF_DSA_7_25_dB,
    RF_DSA_7_50_dB,
    RF_DSA_7_75_dB,
    RF_DSA_8_00_dB,
    RF_DSA_8_25_dB,
    RF_DSA_8_50_dB,
    RF_DSA_8_75_dB,
    RF_DSA_9_00_dB,
    RF_DSA_9_25_dB,
    RF_DSA_9_50_dB,
    RF_DSA_9_75_dB,
    RF_DSA_10_00_dB,
    RF_DSA_10_25_dB,
    RF_DSA_10_50_dB,
    RF_DSA_10_75_dB,
    RF_DSA_11_00_dB,
    RF_DSA_11_25_dB,
    RF_DSA_11_50_dB,
    RF_DSA_11_75_dB,
    RF_DSA_12_00_dB,
    RF_DSA_12_25_dB,
    RF_DSA_12_50_dB,
    RF_DSA_12_75_dB,
    RF_DSA_13_00_dB,
    RF_DSA_13_25_dB,
    RF_DSA_13_50_dB,
    RF_DSA_13_75_dB,
    RF_DSA_14_00_dB,
    RF_DSA_14_25_dB,
    RF_DSA_14_50_dB,
    RF_DSA_14_75_dB,
    RF_DSA_15_00_dB,
    RF_DSA_15_25_dB,
    RF_DSA_15_50_dB,
    RF_DSA_15_75_dB,
    RF_DSA_16_00_dB,
    RF_DSA_16_25_dB,
    RF_DSA_16_50_dB,
    RF_DSA_16_75_dB,
    RF_DSA_17_00_dB,
    RF_DSA_17_25_dB,
    RF_DSA_17_50_dB,
    RF_DSA_17_75_dB,
    RF_DSA_18_00_dB,
    RF_DSA_18_25_dB,
    RF_DSA_18_50_dB,
    RF_DSA_18_75_dB,
    RF_DSA_19_00_dB,
    RF_DSA_19_25_dB,
    RF_DSA_19_50_dB,
    RF_DSA_19_75_dB,
    RF_DSA_20_00_dB,
    RF_DSA_20_25_dB,
    RF_DSA_20_50_dB,
    RF_DSA_20_75_dB,
    RF_DSA_21_00_dB,
    RF_DSA_21_25_dB,
    RF_DSA_21_50_dB,
    RF_DSA_21_75_dB,
    RF_DSA_22_00_dB,
    RF_DSA_22_25_dB,
    RF_DSA_22_50_dB,
    RF_DSA_22_75_dB,
    RF_DSA_23_00_dB,
    RF_DSA_23_25_dB,
    RF_DSA_23_50_dB,
    RF_DSA_23_75_dB,
    RF_DSA_24_00_dB,
    RF_DSA_24_25_dB,
    RF_DSA_24_50_dB,
    RF_DSA_24_75_dB,
    RF_DSA_25_00_dB,
    RF_DSA_25_25_dB,
    RF_DSA_25_50_dB,
    RF_DSA_25_75_dB,
    RF_DSA_26_00_dB,
    RF_DSA_26_25_dB,
    RF_DSA_26_50_dB,
    RF_DSA_26_75_dB,
    RF_DSA_27_00_dB,
    RF_DSA_27_25_dB,
    RF_DSA_27_50_dB,
    RF_DSA_27_75_dB,
    RF_DSA_28_00_dB,
    RF_DSA_28_25_dB,
    RF_DSA_28_50_dB,
    RF_DSA_28_75_dB,
    RF_DSA_29_00_dB,
    RF_DSA_29_25_dB,
    RF_DSA_29_50_dB,
    RF_DSA_29_75_dB,
    RF_DSA_30_00_dB,
    RF_DSA_30_25_dB,
    RF_DSA_30_50_dB,
    RF_DSA_30_75_dB,
    RF_DSA_31_00_dB,
    RF_DSA_31_25_dB,
    RF_DSA_31_50_dB,
    RF_DSA_31_75_dB,
  };

  typedef EnumS<RF_DSA> RFDSAS;

  inline RF_DSA &operator++(RF_DSA& c) 
  { 
    return c = RF_DSA(c + 1); 
  }

  // nominal cal factors
  enum RF_NOMINAL_CAL_FACTOR
  {
    RF_NOMINAL_CAL_FACTOR_NONE        = 0x0000,
    RF_SRC_INT_DSA_REL_GAIN           = 0x0001,
    RF_SRC_PRI_REF_PATH_GAIN          = 0x0002,
    RF_SRC_SEC_REF_PATH_REL_GAIN      = 0x0004,
    RF_SRC_OUT_DSA_REL_GAIN           = 0x0008,
    RF_SRC_PA_IN_PATH_REL_GAIN        = 0x0010,
    RF_SRC_PA_REL_GAIN                = 0x0020,
    RF_MSR_RF_PATH_GAIN               = 0x0040,
    RF_MSR_IF_DELTA_PATH_GAIN         = 0x0080, RF_MSR_RF_DSA_DELTA_GAIN = RF_MSR_IF_DELTA_PATH_GAIN,
    RF_MSR_IF_DELTA_DIG_GAIN          = 0x0100, RF_MSR_IF_DSA_DELTA_GAIN = RF_MSR_IF_DELTA_DIG_GAIN,
    RF_MSR_IF_DELTA_FREQ_GAIN         = 0x0200,
    RF_NOISE_SRC                      = 0x0400,
    RF_MODULATION                     = 0x0800,
    HMM_FUND_MSR_RF_PATH_GAIN         = 0x1000,
    HMM_HARM_MSR_RF_PATH_GAIN         = 0x2000,
    HMM_HARM_MSR_IF_PATH_DELTA_GAIN   = 0x4000,
    HMM_HARM_MSR_IF_FREQ_DELTA_GAIN   = 0x8000,
    PORTEXP_NOMINAL_SRC_RF_PATH_GAIN  = 0x10000,
    PORTEXP_NOMINAL_MSR_RF_PATH_GAIN  = 0x20000,
    RF_SRC_GEN_STEP_ERROR_NOMINAL     = 0x40000,
    
    

    RF_NOMINAL_CAL_FACTOR_SRC_STAGE0      = RF_SRC_PRI_REF_PATH_GAIN | RF_SRC_SEC_REF_PATH_REL_GAIN | RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN | RF_SRC_PA_REL_GAIN,
    RF_NOMINAL_CAL_FACTOR_ALL_SRC         = RF_NOMINAL_CAL_FACTOR_SRC_STAGE0 | RF_SRC_INT_DSA_REL_GAIN,
    RF_NOMINAL_CAL_FACTOR_ALL_MSR         = RF_MSR_RF_PATH_GAIN | RF_MSR_IF_DELTA_PATH_GAIN | RF_MSR_IF_DELTA_DIG_GAIN | RF_MSR_IF_DELTA_FREQ_GAIN,
    RF_NOMINAL_CAL_FACTOR_ALL_BUT_STAGE0  = RF_NOMINAL_CAL_FACTOR_SRC_STAGE0 | RF_NOMINAL_CAL_FACTOR_ALL_MSR | RF_NOISE_SRC,
    RF_NOMINAL_CAL_FACTOR_ALL_BUT_MOD     = RF_NOMINAL_CAL_FACTOR_ALL_SRC | RF_NOMINAL_CAL_FACTOR_ALL_MSR | RF_NOISE_SRC,
    RF_NOMINAL_CAL_FACTOR_ALL             = RF_NOMINAL_CAL_FACTOR_ALL_SRC | RF_NOMINAL_CAL_FACTOR_ALL_MSR | RF_NOISE_SRC | RF_MODULATION,
    

    HMM_NOMINAL_CAL_FACTOR_ALL            = HMM_HARM_MSR_RF_PATH_GAIN | HMM_HARM_MSR_IF_PATH_DELTA_GAIN | HMM_HARM_MSR_IF_FREQ_DELTA_GAIN,
  };

  typedef EnumS<RF_NOMINAL_CAL_FACTOR> RFNominalCalFactorS;


  // MSB IF path
  enum RF_IF_PATH
  {
    RF_IF_PATH_AUTO,
    RF_IF_PATH_THRU,
    RF_IF_PATH_GAIN
  };

  typedef EnumS<RF_IF_PATH> RFIFPathS;
  
  enum RF_SWEPT_FREQ_GRID_MODE
  {
    RF_SWEPT_DEFAULT_FREQ_GRID, ///< Force the swept measurement to align to the default grid and interpolate missing frequencies
    RF_SWEPT_USER_FREQ_GRID     ///< Force the swept measurement to align to the exact requested frequencies. Requires calibration with same start, stop, and step arguments
  };
  
  typedef EnumS<RF_SWEPT_FREQ_GRID_MODE>  RFSweptFreqGridModeS;
}

/// @endcond

#endif // UTLRFCOMMON_H

