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
// $Workfile: SdcBoardDiag.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This header contains #defines for support of the SDC board.
//                                        
//             
//_____________________________________________________________________________
//

#ifndef sdcBoard_h
#define sdcBoard_h

#include "PateDiag.h"

//***************************************************************************
//* This file contains the REGISTER OFFSET NAMES and their address for each register
//* of the SDC board
//* This list must be maintained to reflect actual hardware register changes
//***************************************************************************/
//THIS HEADER FILE SUPPORTS DPIN128 BOARD---SDC is obsolete

 ///////DEFINE DPIN128 BOARD SPECS HERE FOR NOW //////////////////////////
const  double  DP128_GUARD_BAND_HIGH           = 110.0;  // % 
const  double  DP128_GUARD_BAND_LOW            = 110.0;  // %

//voltage only uses range 1 ==================================
const  double  DP128_PMU_V_LIMIT_RNG1_ACC      = 0.10;     // % accuracy 
const  double  DP128_PMU_V_LIMIT_RNG1_OFFSET   = 0.100;  // mv offset

//current has 8 current ranges ===============================
const  double  DP128_PMU_I_LIMIT_RNG7_ACC      = 0.10;  // % accuracy  32ma rng
const  double  DP128_PMU_I_LIMIT_RNG7_OFFSET   = .032e-3;  // ma offset

const  double  DP128_PMU_I_LIMIT_RNG6_ACC      = 0.10;  // % accuracy  8ma rng
const  double  DP128_PMU_I_LIMIT_RNG6_OFFSET   = 0.8e-3; // ma offset

const  double  DP128_PMU_I_LIMIT_RNG5_ACC      = 0.10;  // % accuracy  2ma rng
const  double  DP128_PMU_I_LIMIT_RNG5_OFFSET   = 0.2e-3; // ma offset

const  double  DP128_PMU_I_LIMIT_RNG4_ACC      = 0.10;  // % accuracy  512 ua rng
const  double  DP128_PMU_I_LIMIT_RNG4_OFFSET   = 5.12e-6; // ua offset

const  double  DP128_PMU_I_LIMIT_RNG3_ACC      = 0.10;  // % accuracy  128ua rng
const  double  DP128_PMU_I_LIMIT_RNG3_OFFSET   = 2.56e-6; // ua offset

const  double  DP128_PMU_I_LIMIT_RNG2_ACC      = 0.10;  // % accuracy 
const  double  DP128_PMU_I_LIMIT_RNG2_OFFSET   = 0.64e-6; // ua offset

const  double  DP128_PMU_I_LIMIT_RNG1_ACC      = 0.10;  // % accuracy 
const  double  DP128_PMU_I_LIMIT_RNG1_OFFSET   = 1.6e-6; // ua offset

const  double  DP128_PMU_I_LIMIT_RNG0_ACC      = 0.10;  // % accuracy 
const  double  DP128_PMU_I_LIMIT_RNG0_OFFSET   = 0.4e-6; // ua offset




/////////////////////////////////////////////////////////////////////////

const  int  SDC_VERSION_INFO_OFFSET  = 0x0;
const  int  SDC_RESET_OFFSET         = 0x004; //sdc reset
const  int  SDC_MAD_PTR_OFFSET       = 0x008; //memory address pointer
const  int  SDC_PE_CTRL_OFFSET       = 0x010; //PE control register

//// Seq Control2 Reg ///////////////////////////////////////
const  int  SDC_PE_CTRL2_OFFSET      = 0x014; //start register
//
const  int  SDC_DISABLE_START        = 0x4000;//Disable Start bit



const  int  SDC_RDEV_OFFSET          = 0x020; //select read device
const  int  SDC_FC_MEM_OFFSET        = 0x030; //fail count memory
const  int  SDC_FC_MEM_PTR_OFFSET    = 0x034; //fail count memory ptr
const  int  SDC_CYC_CTR_OFFSET       = 0x038; //cycle counter
const  int  SDC_FL_MEM_OFFSET        = 0x040; //flash memory
const  int  SDC_RD_HOLD_OFFSET       = 0x060; //PATE read register
const  int  SDC_CB_RELAY_OFFSET      = 0x078; //Cal Bus Load relay
const  int  SDC_PMU_RELAY_OFFSET     = 0x080; //PMU relay
const  int  SDC_ADC_OFFSET           = 0x088; //ADC measurment
const  int  SDC_AC_SITE_LO_OFFSET    = 0x090; //active site lo
const  int  SDC_AC_SITE_HI_OFFSET    = 0x094; //(0x98)active site hi
const  int  SDC_VERSION1_INFO_OFFSET = 0x104;
const  int  SDC_VERSION2_INFO_OFFSET = 0x204;

/////// Seq Control Register ///////////////////////////////
const  int  SDC_S_CTRL_OFFSET        = 0x0100; //seq control register
//
const  int  SDC_SEQ_EN_AI_SM_ADR_L   = 0x1;
const  int  SDC_SEQ_EN_AI_SM_ADR_H   = 0x2;
const  int  SDC_SEQ_EN_AI_DM_ADR_L   = 0x4;
const  int  SDC_SEQ_EN_AI_DM_ADR_H   = 0x8;
const  int  SDC_SEQ_MM_FAIL          = 0x80;
const  int  SDC_SEQ_PAT_START        = 0x100;

const  int  SDC_S_CMA_OFFSET         = 0x0110; //seq current memory addr
const  int  SDC_D_CMA_OFFSET         = 0x0120; //D current memory addr
const  int  SDC_CM_CMA_OFFSET        = 0x220; //CM current memory addr


const  int  SDC_D_MEM_L_OFFSET       = 0x0130; //D scan vector memory
const  int  SDC_D_MEM_H_OFFSET       = 0x0134; //D scan vector memory

const  int  SDC_S_MEM_OFFSET         = 0x0140; //Seq vector memory

const  int  SDC_DQ_SITE_LO_OFFSET    = 0x0000; //Dis-Qualified sites
const  int  SDC_DQ_SITE_HI_OFFSET    = 0x0000; //Dis-Qualified sites

//// C & M Memory Control Reg///////////////////////////////////////////////
const  int  SDC_CM_CTRL_OFFSET       = 0x0200; //CM control register
//
const  int  EN_AUTO_INC_CMEM_L       = 0x1;
const  int  EN_AUTO_INC_CMEM_H       = 0x2;
const  int  EN_AUTO_INC_MMEM_L       = 0x4;
const  int  EN_AUTO_INC_MMEM_H       = 0x8;
const  int  EN_AUTO_INC_PIN_FAIL_MEM = 0x10;
const  int  EN_AUTO_INC_F_ADD_MEM    = 0x20;


const  int  SDC_FP_MEM_L_OFFSET      = 0x0210; //fail pin memory Low 32
const  int  SDC_FP_MEM_H_OFFSET      = 0x0214; //fail pin memory High 32

const  int  SDC_FMEM_ADR_OFFSET      = 0x208; //fail  memory addr 

const  int  SDC_F_ADR_MEM_OFFSET     = 0x218; //fail  addr memory 

const  int  SDC_C_MEM_L_OFFSET       = 0x0230; //C scan vector memory
const  int  SDC_C_MEM_H_OFFSET       = 0x0234; //C scan vector memory

const  int  SDC_M_MEM_L_OFFSET       = 0x0240; //M scan vector memory
const  int  SDC_M_MEM_H_OFFSET       = 0x0244; //M scan vector memory

const  int  SDC_M_MASK_L_OFFSET      = 0x0280; //Master mask low
const  int  SDC_M_MASK_H_OFFSET      = 0x0284; //Master mask high


//*****************************************************************************
//* PLANET ATE registers
//****************************************************************************/
const  int  SDC_LPE_OFFSET           = 0x10000; //load planet ATE base address
const  int  SDC_PGP_OFFSET           = 0x10000; //load planet ATE base address
                                    //10000 - 10ff0
//*****************************************************************************
//* special registers
//****************************************************************************/

const  int  SDC_LPG_OFFSET            = 0x30000; //load pin group base address
                                    //30000 - 3fffc
const  int  SDC_LD_PINMAP_OFFSET      = 0x40000; //load pin map base address
                                    //40000 - = 0x403f8



//*****************************************************************************
//* Gemini access registers
//* For Gemini registers see gemini.h
//****************************************************************************/
const  int  SDC_LD_GEM_OFFSET        = 0x20000; //load gemini base address
                                    //20000 - 3fff0
const  int  SDC_LD_PER_OFFSET        = 0x50000; //load pin map base address
                                    //50000 - = 0x500f0

//Gemini select bits are data bits 8,9,10
const  int  SDC_GEMINI_SEL_1_OFFSET     = 0x1; //Gemini 1
const  int  SDC_GEMINI_SEL_2_OFFSET     = 0x2; //Gemini 2
const  int  SDC_GEMINI_SEL_3_OFFSET     = 0x4; //Gemini 3
const  int  SDC_GEMINI_SEL_4_OFFSET     = 0x7; //Gemini 4

//*****************************************************************************
//* special reg masks
//****************************************************************************/
//const  int   SDC_LD_PER_MASK         = 0x7FFFF;//bits 0-18 only 
const  int   SDC_LD_PER_MASK         = 0x7FE00;//tmp-not all bits valid   
const  int   SDC_LD_PIN_MAP_MASK     = 0x3FFF;      
const  unsigned long   SDC_LD_PIN_GROUP_MASK   = 0xFFFFFFFF;  //32 bit x 4 - see CBFS
const  int   SDC_CONTROL_BUSY_MASK   = 0x1;   //bit 0 is control busy
const  csc::UINT64   UINT64_MASK             = 0xFFFFFFFFFFFFFFFFLL;
//also need
const  int  SDC_MAX_LD_PER_LOC       = 16;    
const  int  SDC_MAX_LD_PIN_MAP_LOC   = 128;   
const  int  SDC_MAX_PIN_NUM          = 128;   

//******************************************************************
// * ADC Relay connections
//******************************************************************/
const  int  SDC_ADC_RELAY_OFFSET  = 0x070; //ADC input relay
//
const  int  ADC_RELAY_CAL_FH      = 0x1;
const  int  ADC_RELAY_CAL_SH      = 0x2;
const  int  ADC_RELAY_CAL_FL      = 0x4;
const  int  ADC_RELAY_CAL_SL      = 0x8;
const  int  ADC_RELAY_MONITOR     = 0x10;
const  int  ADC_RELAY_DAC         = 0x20;
const  int  ADC_RELAY_OPEN        = 0x40;
const  int  ADC_RELAY_AGND        = 0x80;
const  int  ADC_RELAY_PM2V5       = 0x100;
const  int  ADC_RELAY_PM1V5       = 0x200;
const  int  ADC_RELAY_N3V3        = 0x400;
const  int  ADC_RELAY_P1V8        = 0x800;
const  int  ADC_RELAY_P2V5        = 0x1000;
const  int  ADC_RELAY_P3V3        = 0x2000;
const  int  ADC_RELAY_P5V0        = 0x4000;
const  int  ADC_RELAY_P7V0        = 0x8000;

const  int  RELAYS_OPEN           = 0;
const  int  RELAYS_CLOSE          = 1;

//**************************************************************************
// PIN GROUP channel definitions
const  int  GROUP_CHAN_ALLPINS            = 0; 
const  int  GROUP_CHAN_ALL_EVENPINS       = 1; 
const  int  GROUP_CHAN_ALL_ODDPINS        = 2; 
const  int  MAXPINGROUPNUM                = 128;
const  int  REGSPACEOFFSET                = 4;
const  int  MAXPINGROUPWRITE              = 4;

//******** voltage reference ********
const  int  MAX_DRVR_VREF                 = 3;
//clamps are not avaiable in rev 2 PATE else would be 10
const  int  MAX_CMP_VREF                  = 8; 

//******** PPMU Range ***************
const int  MAX_PPMU_VRANGE                = 3;
const  int  MAX_PPMU_IRANGE               = 8;

//*****************************************************************************
// * special reg names
// ****************************************************************************/
const int  SDCPERIODVALUE                 = 0;     
const  int  SDCPINMAP                     = 1;  
const  int  MAX_RDEV_VALUE                = 64;

//****************************************************************************/
//PMU RELAYS
const  int  PMU_RELAY_OPEN_ALL         = 0x0;
const  int  PMU_RELAY_CLOSE_ALL        = 0xFF;
const  int  PMU_RELAY_CLOSE_0_15       = 0x1;
const  int  PMU_RELAY_CLOSE_16_31      = 0x2;
const  int  PMU_RELAY_CLOSE_32_47      = 0x4;
const  int  PMU_RELAY_CLOSE_48_63      = 0x8;
const  int  PMU_RELAY_CLOSE_64_79      = 0x10;
const  int  PMU_RELAY_CLOSE_80_95      = 0x20;
const  int  PMU_RELAY_CLOSE_96_111     = 0x40;
const  int  PMU_RELAY_CLOSE_112_127    = 0x80;

//****************************************************************************
//SDC CAL bus LOAD RESISTORS

const  int  CAL_BUS_DISCONNECT_ALL      = 0x0;
const  int  CAL_BUS_SENSE_TO_1MEG       = 0x1;
const  int  CAL_BUS_FORCE_TO_1MEG       = 0x2;
const  int  CAL_BUS_SENSE_TO_256K       = 0x4;
const  int  CAL_BUS_FORCE_TO_256K       = 0x8;
const  int  CAL_BUS_SENSE_TO_64K        = 0x10;
const  int  CAL_BUS_FORCE_TO_64K        = 0x20;
const  int  CAL_BUS_SENSE_TO_16K        = 0x40;
const  int  CAL_BUS_FORCE_TO_16K        = 0x80;
const  int  CAL_BUS_SENSE_TO_4K         = 0x100;
const  int  CAL_BUS_FORCE_TO_4K         = 0x200;
const  int  CAL_BUS_SENSE_TO_1K         = 0x400;
const  int  CAL_BUS_FORCE_TO_1K         = 0x800;
const  int  CAL_BUS_SENSE_TO_256        = 0x1000;
const  int  CAL_BUS_FORCE_TO_256        = 0x2000;
const  int  CAL_BUS_SENSE_TO_64         = 0x4000;
const  int  CAL_BUS_FORCE_TO_64         = 0x8000;


const  int  CAL_BUS_FS_TO_1MEG       = 0x3;
const  int  CAL_BUS_FS_TO_256K       = 0xC;
const  int  CAL_BUS_FS_TO_64K        = 0x30;
const  int  CAL_BUS_FS_TO_16K        = 0xC0;
const  int  CAL_BUS_FS_TO_4K         = 0x300;
const  int  CAL_BUS_FS_TO_1K         = 0xC00;
const  int  CAL_BUS_FS_TO_256        = 0x3000;
const  int  CAL_BUS_FS_TO_64         = 0xC000;

//*****************************************************************************
//* Reset Reg
//****************************************************************************/
const  int  RESET_ALL_TYPE       = 0xF;
const  int  RESET_REGS           = 0x1;
const  int  RESET_DRVR_CMP       = 0x2;
const  int  RESET_GEMINI         = 0x4;
const  int  RESET_ANALOG         = 0x8;

//Version Information masks
//const  int   

#endif   //sdcBoard_h
