//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCalCommon.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//                                   
// Description: This file describe stuff common for variete DPIN96DC calibration procedures
//             
//
// 01/02/04 EG: Created
// 04/27/04 EG: Renamend from CalDefs.h to DPIN96CalDefs.h (the core SW asked this)


//##ModelId=4148DCCE021D
#ifndef __CALDEFS_H__
#define __CALDEFS_H__

#include "CSCBasicTypes.h"



enum TTestMode {
    DIAG,
    CAL,
    VER,
    TEST_MODE_UNKNOWN
};

//##ModelId=4148DCCE0152
enum TGainOffset {
    GAIN,
    OFFSET
};


//##ModelId=4148DCCD03B3
enum TCalItem {
    CAL_ITEM_FIRST = 0,
    CAL_ITEM_FIRST_LEVEL = CAL_ITEM_FIRST,
    CAL_ITEM_Level_VIH = CAL_ITEM_FIRST_LEVEL,
    CAL_ITEM_Level_VIL,  
    CAL_ITEM_Level_VTT,
    CAL_ITEM_Level_VOH, 
    CAL_ITEM_Level_VOL,
    CAL_ITEM_Level_VOH_PPMU, 
    CAL_ITEM_Level_VOL_PPMU,
    CAL_ITEM_Level_V_VForce, 
    CAL_ITEM_Level_V_IForce,
    CAL_ITEM_Level_V_ClampHi, 
    CAL_ITEM_Level_V_ClampLo,
    CAL_ITEM_LAST_LEVEL = CAL_ITEM_Level_V_ClampLo,
    CAL_ITEM_Level_MV,
    CAL_ITEM_Level_V_VForce16, 

    CAL_ITEM_FIRST_FI,
    CAL_ITEM_FI0 = CAL_ITEM_FIRST_FI,
    CAL_ITEM_FI1,
    CAL_ITEM_FI2,
    CAL_ITEM_FI3,
    CAL_ITEM_FI4,
    CAL_ITEM_FI5,
    CAL_ITEM_FI6,
    CAL_ITEM_FI7,
    CAL_ITEM_LAST_FI = CAL_ITEM_FI7,

    CAL_ITEM_FIRST_MI,
    CAL_ITEM_MI0 = CAL_ITEM_FIRST_MI,
    CAL_ITEM_MI1,
    CAL_ITEM_MI2,
    CAL_ITEM_MI3,
    CAL_ITEM_MI4,
    CAL_ITEM_MI5,
    CAL_ITEM_MI6,
    CAL_ITEM_MI7,
    CAL_ITEM_LAST_MI = CAL_ITEM_MI7,
    
#if 1
    CAL_ITEM_FIRST_COMP_MI,
    CAL_ITEM_COMP_MI0 = CAL_ITEM_FIRST_COMP_MI,
    CAL_ITEM_COMP_MI1,
    CAL_ITEM_COMP_MI2,
    CAL_ITEM_COMP_MI3,
    CAL_ITEM_COMP_MI4,
    CAL_ITEM_COMP_MI5,
    CAL_ITEM_COMP_MI6,
    CAL_ITEM_COMP_MI7,
    CAL_ITEM_LAST_COMP_MI = CAL_ITEM_COMP_MI7,
#endif
    
    CAL_ITEM_ADC,
    CAL_ITEM_DAC,
    CAL_ITEM_PIPE,
    
    CAL_ITEM_LAST,
    NUM_CAL_ITEMS = CAL_ITEM_LAST
};

typedef struct TCdParams {
    csc::UINT32    ADC_NUM_SAMPLES;
    csc::UINT32    ADC_DELAY_PRE;
    csc::UINT32    ADC_DELAY_SAMPLE;
    csc::UINT32    CMP_READ_SAMPLES;
    } TCdParams; 
                                                                   
// DPIN96 definitions
const csc::UINT16 NUM_CH_D96        = 96;   // fixed number for DPIN96 board  
const csc::UINT16 N_DPIN96_OMNI     = 2;    // fixed number for DPIN96 board
const csc::UINT16 NUM_PE_GRP_CH_D96 = 24;   // num of PE ch wired together to one relay
const csc::UINT16 NUM_TIMING_EDGES  = 4;

//##ModelId=4015A2D701C5
typedef char Version_name_t[64];
//##ModelId=4015A2D7016B
typedef char DateTime_str_t[26]; // example (from help file):"Wed Jun 30 21:49:08 2003\n"

// ADC related definitions
const csc::UINT32 ADC_DELAY_PRE     = 20/*20*/;  // delay between START and First Measurement
const csc::UINT32 ADC_DELAY_SAMPLE  = 130/*8*/;   // delay between samples (4us conv)


// Planet ATE related
const csc::UINT16 PATE_GAIN_DEFAULT     = 0x7FFF;
const csc::UINT16 PATE_OFFSET_DEFAULT   = 0x7FFF;
// Resolution for Planet ATE Volt/Current ranges
const double VR_RES_VR0 = 4.0  / 0xFFFF;
const double VR_RES_VR1 = 8.0  / 0xFFFF;
const double VR_RES_VR2 = 16.0 / 0xFFFF;
const double VR_RES_IR  = 2.0  / 0xFFFF;

const double VR_MIN_VR0 = -0.5;
const double VR_MIN_VR1 = -1.0;
const double VR_MIN_VR2 = -2.0;
const double VR_MIN_IR  = -1.0;

const double VR_MID_VR0 = 1.5;
const double VR_MID_VR1 = 3.0;
const double VR_MID_VR2 = 6.0;
const double VR_MID_IR  = 0.0;

const double VR_RANGE_VR0 = 4.0;
const double VR_RANGE_VR1 = 8.0;
const double VR_RANGE_VR2 = 16.0;
const double VR_RANGE_IR  = 2.0;

// "Binary search" definitions - defined in file CDPIN96Nvm.cpp
//extern csc::UINT32   BS_CMP_READ_SAMPLES;// = 280;
//extern double        BS_PDF_LO          ;// = 0.5 - 1.0/BS_CMP_READ_SAMPLES;
//extern double        BS_PDF_HI          ;// = 0.5 + 1.0/BS_CMP_READ_SAMPLES;

// next line define Vload_for CMRR calibration = +5.0V
const double VLOAD_CMRR = +5.0; //  

// allow only one of the next two lines
#define GEN_CODE_FOR_DPIN96

class CSCDPIN96CardImp;
typedef CSCDPIN96CardImp    TDpinCard;    

#if defined  GEN_CODE_FOR_DPIN96

#   define VP_ALL_CH            NUM_CH_D96
#   define impConnectPPmu       connectPPmu
#   define impDisconnectPPmu    disconnectPPmu
#   define impTurnOnPPmu        turnOnPPmu
#   define impTurnOffPPmu       turnOffPPmu
#   define monitor_to_adcin     dpin96::MONITOR_TO_ADCIN
#   define dac_to_adcin         dpin96::DAC_TO_ADCIN
#   define cal_fl_to_adcin      dpin96::CAL_FL_TO_ADCIN
#   define cal_fh_to_adcin      dpin96::CAL_FH_TO_ADCIN
#   define cal_sl_to_adcin      dpin96::CAL_SL_TO_ADCIN
#   define cal_sh_to_adcin      dpin96::CAL_SH_TO_ADCIN

#else

#   error "ERROR: Please specify one of GEN_CODE_FOR_DPIN96 or GEN_CODE_FOR_DPIN28 in DPIN96CalDefs.h"

#endif


// ********************* NVM USES ONBOARD FLASH ************************
extern bool g_NVM_USE_EEPROM; // defined in file CDPIN96Nvm.cpp

const csc::UINT32 CLK2P5_DFLT_VAL = 0x260;  // DMD default value
const int CLK2P5_PHX_OFFSET = -5;

#endif //__CALDEFS_H__
                                       
