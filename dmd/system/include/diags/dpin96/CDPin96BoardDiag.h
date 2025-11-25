//*****************************************************************************
//
// Revision Information
//
// $Revision: 4 $
// $Date: 3/03/03 11:08a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: DPin96BoardDiag.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          Feb, 9, 2004
//
// Author:        KLadwig
//
// Description:   This header contains #defines for support of the DPin96 board.
//                                        
//             
//_____________________________________________________________________________
//

#ifndef DPin96BoardDiag_h
#define DPin96BoardDiag_h

#include "CSCBasicTypes.h"

//***************************************************************************
//* This file contains the REGISTER OFFSET NAMES and their address for each register
//* of the DPin96 board
//* This list must be maintained to reflect actual hardware register changes
//***************************************************************************/



/****************************************************************************/
/****************************************************************************/
///////DEFINE DPIN96 BOARD SPECS HERE FOR NOW //////////////////////////
//const  double  DP96_GUARD_BAND_HIGH           = 200;  // % 
//const  double  DP96_GUARD_BAND_LOW            = 200;  // %
//const  int  DP96_GUARD_BAND_HIGH           = 150;  // % 
//const  int  DP96_GUARD_BAND_LOW            = 150;  // %
const  double  DP96_GUARD_BAND_HIGH           = 100;  // default 
const  double  DP96_GUARD_BAND_LOW            = 100;  // default
//const  double  DP96_GUARD_BAND_HIGH           = 50;  // % 
//const  double  DP96_GUARD_BAND_LOW            = 50;  // %
//const  double  DP96_GUARD_BAND_HIGH           = 25;  // % 
//const  double  DP96_GUARD_BAND_LOW            = 25;  // %

//use this to multiply the error limits
const double NO_CALIBRATION_ERROR_MULTIPLIER      = 3.5; //what value?????

//voltage only uses range 1 ==================================
const  double  DP96_PMU_V_LIMIT_RNG1_ACC      = 0.03;     // % gain error 
const  double  DP96_PMU_V_LIMIT_RNG1_OFFSET   = 0.100;  // mv offset error


//3% accuracy  offset = 3% x rngVal 
//current has 8 current ranges ===============================
const  double  DP96_PMU_I_LIMIT_RNG7_ACC      = 0.03;  // 3% gain error  32ma rng
const  double  DP96_PMU_I_LIMIT_RNG7_OFFSET   = 0.960e-3;  // ma x3% = offset

const  double  DP96_PMU_I_LIMIT_RNG6_ACC      = 0.03;  // % gain error  8ma rng
const  double  DP96_PMU_I_LIMIT_RNG6_OFFSET   = 0.240e-3; // ma offset

const  double  DP96_PMU_I_LIMIT_RNG5_ACC      = 0.03;  // % gain error  2ma rng
const  double  DP96_PMU_I_LIMIT_RNG5_OFFSET   = 0.06e-3; // ma offset

const  double  DP96_PMU_I_LIMIT_RNG4_ACC      = 0.03;  // % gain error  512 ua rng
const  double  DP96_PMU_I_LIMIT_RNG4_OFFSET   = 15.36e-6; // ua offset

const  double  DP96_PMU_I_LIMIT_RNG3_ACC      = 0.03;  // % gain error  128ua rng
const  double  DP96_PMU_I_LIMIT_RNG3_OFFSET   = 3.84e-6; // ua offset

const  double  DP96_PMU_I_LIMIT_RNG2_ACC      = 0.03;  // % gain error   32ua
const  double  DP96_PMU_I_LIMIT_RNG2_OFFSET   = 1.24e-6; // ua offset

const  double  DP96_PMU_I_LIMIT_RNG1_ACC      = 0.03;  // % gain error  8ua
const  double  DP96_PMU_I_LIMIT_RNG1_OFFSET   = 0.32e-6; // ua offset

const  double  DP96_PMU_I_LIMIT_RNG0_ACC      = 0.03;  // % gain error  2ua
const  double  DP96_PMU_I_LIMIT_RNG0_OFFSET   = 0.06e-6; // ua offset
/****************************************************************************/
/****************************************************************************/

 
/////// misc
const  csc::UINT32  DP96_MAX_PINS                = 96;//96;
const  csc::UINT32  CLOSE_RELAY                  = 1;
const  csc::UINT32  OPEN_RELAY                   = 0;
const  csc::UINT32  DP96_CONNECT                 = 1;
const  csc::UINT32  DP96_DISCONNECT              = 0;

/////// Timing //////////////////////////////////////////
const  csc::UINT32  LE                           = 0;
const  csc::UINT32  TE                           = 1;

/////// Reset Control Register W ////////////////////////
const  csc::UINT32  DP96_RST_OFFSET              = 0x0010; 
//**
const  csc::UINT32  RESET_FAIL_LATCHES           = 0x1;
const  csc::UINT32  DRVR_CMP_RESET               = 0x2;
const  csc::UINT32  ANALOG_RESET                 = 0x8; 


//onst  csc::UINT32  IC_RST                       = 0x0; 
//**
const  csc::UINT32  IC_RST_GLB                   = 0x1;
const  csc::UINT32  IC_RST_PG                    = 0x2;
const  csc::UINT32  IC_RST_IC                    = 0x4;
const  csc::UINT32  IC_RST_PE                    = 0x8;
const  csc::UINT32  IC_RST_ANLG                  = 0x10;

 

/////// PE Control Register W/R /////////////////////////
const  csc::UINT32  DP96_PE_CNTRL_OFFSET         = 0x0020;

const  csc::UINT32  DP96_PE_CNTRL_MASK           = 0x7FF1; 
//**
const  csc::UINT32  BUSY_MASK                    = 0x0001;
const  csc::UINT32  OMNI_MASK                    = 0x0030;
const  csc::UINT32  SET_CURRENT_SITE_MASK        = 0x3F00; 
 
/////// RDEV Register W/R ///////////////////////////////
const  csc::UINT32  DP96_RDEV_OFFSET             = 0x0020;

const  csc::UINT32  DP96_RDEV_MASK               = 0x003F; 
//**
const  csc::UINT32  SELECT_DEVICE_MASK           = 0x003F;

/////// RD HOLD Register R //////////////////////////////
//const  csc::UINT32  DP96_RD_HOLD_OFFSET          = 0x0050; 
//**
//const  csc::UINT32  RD_HOLD_MASK                 = 0xFFFF;

/////// Active Site LO Register W/R /////////////////////
const  csc::UINT32  DP96_ACTIVE_SITE_LO_OFFSET   = 0x0060;
const  csc::UINT32  DP96_ACTIVE_SITE_LO_MASK     = 0xFFFFFFFF;
//**
const  csc::UINT32  ACTIVE_SITE_0                = 0x00000001;
const  csc::UINT32  ACTIVE_SITE_1                = 0x00000002;
const  csc::UINT32  ACTIVE_SITE_2                = 0x00000004;
const  csc::UINT32  ACTIVE_SITE_3                = 0x00000008;
const  csc::UINT32  ACTIVE_SITE_4                = 0x00000010;
const  csc::UINT32  ACTIVE_SITE_5                = 0x00000020;
const  csc::UINT32  ACTIVE_SITE_6                = 0x00000040;
const  csc::UINT32  ACTIVE_SITE_7                = 0x00000080;
const  csc::UINT32  ACTIVE_SITE_8                = 0x00000100;
const  csc::UINT32  ACTIVE_SITE_9                = 0x00000200;
const  csc::UINT32  ACTIVE_SITE_10               = 0x00000400;
const  csc::UINT32  ACTIVE_SITE_11               = 0x00000800;
const  csc::UINT32  ACTIVE_SITE_12               = 0x00001000;
const  csc::UINT32  ACTIVE_SITE_13               = 0x00002000;
const  csc::UINT32  ACTIVE_SITE_14               = 0x00004000;
const  csc::UINT32  ACTIVE_SITE_15               = 0x00008000;
const  csc::UINT32  ACTIVE_SITE_16               = 0x00010000;
const  csc::UINT32  ACTIVE_SITE_17               = 0x00020000;
const  csc::UINT32  ACTIVE_SITE_18               = 0x00040000;
const  csc::UINT32  ACTIVE_SITE_19               = 0x00080000;
const  csc::UINT32  ACTIVE_SITE_20               = 0x00100000;
const  csc::UINT32  ACTIVE_SITE_21               = 0x00200000;
const  csc::UINT32  ACTIVE_SITE_22               = 0x00400000;
const  csc::UINT32  ACTIVE_SITE_23               = 0x00800000;
const  csc::UINT32  ACTIVE_SITE_24               = 0x01000000;
const  csc::UINT32  ACTIVE_SITE_25               = 0x02000000;
const  csc::UINT32  ACTIVE_SITE_26               = 0x04000000;
const  csc::UINT32  ACTIVE_SITE_27               = 0x08000000;
const  csc::UINT32  ACTIVE_SITE_28               = 0x10000000;
const  csc::UINT32  ACTIVE_SITE_29               = 0x20000000;
const  csc::UINT32  ACTIVE_SITE_30               = 0x40000000;
const  csc::UINT32  ACTIVE_SITE_31               = 0x80000000;

/////// Active Site MID Register W/R /////////////////////
const  csc::UINT32  DP96_ACTIVE_SITE_MID_OFFSET  = 0x00000064;
const  csc::UINT32  DP96_ACTIVE_SITE_MID_MASK    = 0xFFFFFFFF;
//**
const  csc::UINT32  ACTIVE_SITE_32               = 0x00000001;
const  csc::UINT32  ACTIVE_SITE_33               = 0x00000002;
const  csc::UINT32  ACTIVE_SITE_34               = 0x00000004;
const  csc::UINT32  ACTIVE_SITE_35               = 0x00000008;
const  csc::UINT32  ACTIVE_SITE_36               = 0x00000010;
const  csc::UINT32  ACTIVE_SITE_37               = 0x00000020;
const  csc::UINT32  ACTIVE_SITE_38               = 0x00000040;
const  csc::UINT32  ACTIVE_SITE_39               = 0x00000080;
const  csc::UINT32  ACTIVE_SITE_40               = 0x00000100;
const  csc::UINT32  ACTIVE_SITE_41               = 0x00000200;
const  csc::UINT32  ACTIVE_SITE_42               = 0x00000400;
const  csc::UINT32  ACTIVE_SITE_43               = 0x00000800;
const  csc::UINT32  ACTIVE_SITE_44               = 0x00001000;
const  csc::UINT32  ACTIVE_SITE_45               = 0x00002000;
const  csc::UINT32  ACTIVE_SITE_46               = 0x00004000;
const  csc::UINT32  ACTIVE_SITE_47               = 0x00008000;
const  csc::UINT32  ACTIVE_SITE_48               = 0x00010000;
const  csc::UINT32  ACTIVE_SITE_49               = 0x00020000;
const  csc::UINT32  ACTIVE_SITE_50               = 0x00040000;
const  csc::UINT32  ACTIVE_SITE_51               = 0x00080000;
const  csc::UINT32  ACTIVE_SITE_52               = 0x00100000;
const  csc::UINT32  ACTIVE_SITE_53               = 0x00200000;
const  csc::UINT32  ACTIVE_SITE_54               = 0x00400000;
const  csc::UINT32  ACTIVE_SITE_55               = 0x00800000;
const  csc::UINT32  ACTIVE_SITE_56               = 0x01000000;
const  csc::UINT32  ACTIVE_SITE_57               = 0x02000000;
const  csc::UINT32  ACTIVE_SITE_58               = 0x04000000;
const  csc::UINT32  ACTIVE_SITE_59               = 0x08000000;
const  csc::UINT32  ACTIVE_SITE_60               = 0x10000000;
const  csc::UINT32  ACTIVE_SITE_61               = 0x20000000;
const  csc::UINT32  ACTIVE_SITE_62               = 0x40000000;
const  csc::UINT32  ACTIVE_SITE_63               = 0x80000000;

/////// Active Site HI Register W/R /////////////////////
const  csc::UINT32  DP96_ACTIVE_SITE_HI_OFFSET   = 0x00000068; 
const  csc::UINT32  DP96_ACTIVE_SITE_HI_MASK     = 0xFFFFFFFF;
//**

const  csc::UINT32  ACTIVE_SITE_64               = 0x00000001;
const  csc::UINT32  ACTIVE_SITE_65               = 0x00000002;
const  csc::UINT32  ACTIVE_SITE_66               = 0x00000004;
const  csc::UINT32  ACTIVE_SITE_67               = 0x00000008;
const  csc::UINT32  ACTIVE_SITE_68               = 0x00000010;
const  csc::UINT32  ACTIVE_SITE_69               = 0x00000020;
const  csc::UINT32  ACTIVE_SITE_70               = 0x00000040;
const  csc::UINT32  ACTIVE_SITE_71               = 0x00000080;
const  csc::UINT32  ACTIVE_SITE_72               = 0x00000100;
const  csc::UINT32  ACTIVE_SITE_73               = 0x00000200;
const  csc::UINT32  ACTIVE_SITE_74               = 0x00000400;
const  csc::UINT32  ACTIVE_SITE_75               = 0x00000800;
const  csc::UINT32  ACTIVE_SITE_76               = 0x00001000;
const  csc::UINT32  ACTIVE_SITE_77               = 0x00002000;
const  csc::UINT32  ACTIVE_SITE_78               = 0x00004000;
const  csc::UINT32  ACTIVE_SITE_79               = 0x00008000;
const  csc::UINT32  ACTIVE_SITE_80               = 0x00010000;
const  csc::UINT32  ACTIVE_SITE_81               = 0x00020000;
const  csc::UINT32  ACTIVE_SITE_82               = 0x00040000;
const  csc::UINT32  ACTIVE_SITE_83               = 0x00080000;
const  csc::UINT32  ACTIVE_SITE_84               = 0x00100000;
const  csc::UINT32  ACTIVE_SITE_85               = 0x00200000;
const  csc::UINT32  ACTIVE_SITE_86               = 0x00400000;
const  csc::UINT32  ACTIVE_SITE_87               = 0x00800000;
const  csc::UINT32  ACTIVE_SITE_88               = 0x01000000;
const  csc::UINT32  ACTIVE_SITE_89               = 0x02000000;
const  csc::UINT32  ACTIVE_SITE_90               = 0x04000000;
const  csc::UINT32  ACTIVE_SITE_91               = 0x08000000;
const  csc::UINT32  ACTIVE_SITE_92               = 0x10000000;
const  csc::UINT32  ACTIVE_SITE_93               = 0x20000000;
const  csc::UINT32  ACTIVE_SITE_94               = 0x40000000;
const  csc::UINT32  ACTIVE_SITE_95               = 0x80000000;

/////// ADC Relay Register W ////////////////////////////
const  csc::UINT32  DP96_ADC_RELAY_OFFSET        = 0x150; 
const  csc::UINT32  DP96_ADC_RELAY_P13V2         = 0x1;
const  csc::UINT32  DP96_ADC_RELAY_P9V0          = 0x2;
const  csc::UINT32  DP96_ADC_RELAY_P7V0          = 0x4;
const  csc::UINT32  DP96_ADC_RELAY_P3V3          = 0x8;
const  csc::UINT32  DP96_ADC_RELAY_P2V5          = 0x10;
const  csc::UINT32  DP96_ADC_RELAY_P2V0          = 0x20;
const  csc::UINT32  DP96_ADC_RELAY_P1V8VOH       = 0x40;
const  csc::UINT32  DP96_ADC_RELAY_P1V8VOL       = 0x80;
const  csc::UINT32  DP96_ADC_RELAY_P1V5          = 0x100;
const  csc::UINT32  DP96_ADC_RELAY_N3V3          = 0x200;
const  csc::UINT32  DP96_ADC_RELAY_N12V0         = 0x400;
const  csc::UINT32  DP96_ADC_RELAY_P3V3PB        = 0x800;
const  csc::UINT32  DP96_ADC_RELAY_P2V5BP        = 0x1000;
const  csc::UINT32  DP96_ADC_RELAY_P1V8BP        = 0x2000;
const  csc::UINT32  DP96_ADC_LOGIC_ZERO          = 0x4000;
const  csc::UINT32  DP96_ADC_ANALOG_GND1         = 0x8000;
const  csc::UINT32  DP96_CAL_FH                  = 0x10000;
const  csc::UINT32  DP96_CAL_SH                  = 0x20000;
const  csc::UINT32  DP96_CAL_FL                  = 0x40000;
const  csc::UINT32  DP96_CAL_SL                  = 0x80000;
const  csc::UINT32  DP96_MONITOR                 = 0x100000;
const  csc::UINT32  DP96_ADC_ANALOG_GND2         = 0x200000;
const  csc::UINT32  DP96_ADC_ANALOG_GND3         = 0x800000;

/////// Comparator Diagnostic Register R or W ////////////////
const  csc::UINT32  DP96_COMP_DIAG_OFFSET        = 0x55; 
//
const  csc::UINT32  PPMU_CA0                     = 0x4000;
const  csc::UINT32  PPMU_CB0                     = 0x8000;
const  csc::UINT32  RT_CA0                       = 0x1000;
const  csc::UINT32  RT_CB0                       = 0x2000;

/////// Comparator Diagnostic Register R or W ////////////////
const  csc::UINT32  DP96_IC_PE_GRP_SEL_OFFSET       = 0x24; 
/***/
const  csc::UINT32  DP96_PMU_RELAY_OPEN_ALL         = 0x0;
const  csc::UINT32  DP96_PMU_RELAY_CLOSE_ALL        = 0xF;
const  csc::UINT32  DP96_PMU_RELAY_CLOSE_0_23       = 0x1;
const  csc::UINT32  DP96_PMU_RELAY_CLOSE_24_47      = 0x2;
const  csc::UINT32  DP96_PMU_RELAY_CLOSE_48_71      = 0x4;
const  csc::UINT32  DP96_PMU_RELAY_CLOSE_72_95      = 0x8;


/////// CPU FORCE Register R or W ////////////////
const  csc::UINT32  DP96_CPU_FORCE_OFFSET        = 0x71; 
//
const  csc::UINT32  CPU_SV0_CLOSE                = 0x30;
const  csc::UINT32  CPU_SV0_OPEN                 = 0x20;

/////// PMU Clamps//////////////// 
//
const  csc::UINT32  DP96_CLAMP_ENABLE            = 0xC00;
const  csc::UINT32  DP96_CLAMP_DISABLE           = 0x800;

/////// Flash Memory Pocsc::UINT32er W/R ////////////////////////////
const  csc::UINT32  DP96_FLASH_MEM_PTR_OFFSET    = 0x144; 
const  csc::UINT32  DP96_FLASH_MEM_PTR_MASK      = 0xFFFF;
//
//****************************************************************************
//SDC CAL bus LOAD RESISTORS

const  int  CAL_BUS_DISCONN_ALL      = 0x0;
const  int  CAL_BUS_S_TO_1MEG       = 0x1;
const  int  CAL_BUS_F_TO_1MEG       = 0x2;
const  int  CAL_BUS_S_TO_256K       = 0x4;
const  int  CAL_BUS_F_TO_256K       = 0x8;
const  int  CAL_BUS_S_TO_64K        = 0x10;
const  int  CAL_BUS_F_TO_64K        = 0x20;
const  int  CAL_BUS_S_TO_16K        = 0x40;
const  int  CAL_BUS_F_TO_16K        = 0x80;
const  int  CAL_BUS_S_TO_4K         = 0x100;
const  int  CAL_BUS_F_TO_4K         = 0x200;
const  int  CAL_BUS_S_TO_1K         = 0x400;
const  int  CAL_BUS_F_TO_1K         = 0x800;
const  int  CAL_BUS_S_TO_256        = 0x1000;
const  int  CAL_BUS_F_TO_256        = 0x2000;
const  int  CAL_BUS_S_TO_64         = 0x4000;
const  int  CAL_BUS_F_TO_64         = 0x8000;

//
#endif   //DPin96BoardDiag_h
