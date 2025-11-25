//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:29p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: PateDiag.h $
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
// Description:   This header contains const unsigned ints for support of the Planet ATE.
//                                        
//             
//_____________________________________________________________________________
//


#pragma once

#include "CSCBasicTypes.h"

//Planet ATE register address offsets - difference of 0x80 per each channel
const csc::UINT32  PATE_DRIVER_TERMINATION_OFFSET      = 0x40;
const csc::UINT32  PATE_DATA_DESKEW_OFFSET             = 0x43;
const csc::UINT32  PATE_DATA_FALL_EDGE_OFFSET          = 0x44;
const csc::UINT32  PATE_EN_DESKEW_OFFSET               = 0x45;
const csc::UINT32  PATE_EN_FALL_EDGE_OFFSET            = 0x46;
const csc::UINT32  PATE_OUTP_IMP_OFFSET                = 0x47;
const csc::UINT32  PATE_COMPARE_CONFIG_OFFSET          = 0x50;
const csc::UINT32  PATE_COMPARE_A_DESKEW_OFFSET        = 0x51;
const csc::UINT32  PATE_COMPARE_A_F_EDGE_OFFSET        = 0x52;
const csc::UINT32  PATE_COMPARE_B_DESKEW_OFFSET        = 0x53;
const csc::UINT32  PATE_COMPARE_B_F_EDGE_OFFSET        = 0x54;
const csc::UINT32  PATE_PPMU_CONFIG_OFFSET             = 0x60;
const csc::UINT32  PATE_EXT_FORCE_SENSE_OFFSET         = 0x62;

//***DC Level Range Select
const csc::UINT32  PATE_DC_LEVEL_RANGE_SELECT_OFFSET   = 0x64;

const csc::UINT32  PATE_DC_LEVEL_RANGE_1_ENABLE_0       = 0x2D;
const csc::UINT32  PATE_DRIVE_VR0                    = 0x4;
const csc::UINT32  PATE_DRIVE_VR1                    = 0x5;
const csc::UINT32  PATE_DRIVE_VR2                    = 0x6;
const csc::UINT32  PATE_DRIVE_IR                     = 0x7;

const csc::UINT32  PATE_CMP_VR0                      = 0x2;
const csc::UINT32  PATE_CMP_VR1                      = 0x28;
const csc::UINT32  PATE_CMP_VR2                      = 0x30;
const csc::UINT32  PATE_CMP_IR                       = 0x38;

const csc::UINT32  PATE_FV_VR0                       = 0x100;
const csc::UINT32  PATE_FV_VR1                       = 0x140;
const csc::UINT32  PATE_FV_VR2                       = 0x180;
const csc::UINT32  PATE_FV_IR                        = 0x1C0;

const csc::UINT32  PATE_PPMU_VR0                     = 0x800;
const csc::UINT32  PATE_PPMU_VR1                     = 0xA00;
const csc::UINT32  PATE_PPMU_VR2                     = 0xC00;
const csc::UINT32  PATE_PPMU_IR                      = 0xE00;


//central regs - only one per pate
const csc::UINT32  PATE_CPU_FORCE_OFFSET               = 0x71;  

//const csc::UINT32  PATE_EN_EXT_FORCE_RELAY_CLOSE       = 0x3;   
//const csc::UINT32  PATE_EN_EXT_FORCE_RELAY_OPEN        = 0x2;   
//const csc::UINT32  PATE_EN_EXT_SENSE_RELAY_CLOSE       = 0x30;  
//const csc::UINT32  PATE_EN_EXT_SENSE_RELAY_OPEN        = 0x20;  
const csc::UINT32  PATE_CPU_SV0_RELAY_CLOSE            = 0x30;  
const csc::UINT32  PATE_CPU_SV0_RELAY_OPEN             = 0x20;  
const csc::UINT32  PATE_CPU_EN_0_ENABLE                = 0xC;  //1=enable
const csc::UINT32  PATE_CPU_EN_0_DISABLE               = 0x8;
const csc::UINT32  PATE_CPU_D0_FORCE_HIGH              = 0x3;
const csc::UINT32  PATE_CPU_D0_FORCE_LOW               = 0x2;
const csc::UINT32  PATE_CPU_SV1_RELAY_CLOSE            = 0x1800;   
const csc::UINT32  PATE_CPU_SV1_RELAY_OPEN             = 0x1000;   
const csc::UINT32  PATE_CPU_EN_1_ENABLE                = 0x600;
const csc::UINT32  PATE_CPU_EN_1_DISABLE               = 0x400;
const csc::UINT32  PATE_CPU_D1_FORCE_HIGH              = 0x180;
const csc::UINT32  PATE_CPU_D1_FORCE_LOW               = 0x100;

//driver Configuration
const csc::UINT32  PATE_DRIVER_CONFIGURATION_OFFSET    = 0x41;  //chan 0 
const csc::UINT32  PATE_SEL_D0_0                       = 0x8;   
const csc::UINT32  PATE_SEL_D1_1                       = 0x9; 
const csc::UINT32  PATE_SEL_EN1_1                      = 0xA; 
const csc::UINT32  PATE_SEL_RT_EN1_0                   = 0x8; 
const csc::UINT32  PATE_SEL_EN0_OR_0                   = 0x800;
const csc::UINT32  PATE_CPU_XOR0_0                     = 0x8000; 
const csc::UINT32  PATE_FAST_HIZ_EN_0                  = 0x80; 
const csc::UINT32  PATE_FAST_HIZ_EN_1                  = 0xC0; 
const csc::UINT32  PATE_HIZ_OVERRIDE_0                 = 0x200; 
const csc::UINT32  PATE_HIZ_OVERRIDE_1                 = 0x300; 


//driver Control
const csc::UINT32  PATE_DRIVER_CONTROL_OFFSET          = 0x42;  //chan 0 
const csc::UINT32  PATE_SEL_RT_D0_CPU_MODE             = 0x2;  
const csc::UINT32  PATE_SEL_RT_DO_RT_MODE              = 0x3; 
const csc::UINT32  PATE_SEL_RT_EN_0_CPU_MODE           = 0x8;   
const csc::UINT32  PATE_SEL_RT_EN_O_RT_MODE            = 0xC;   
const csc::UINT32  PATE_SEL_RT_SV0_CPU_MODE            = 0x20;  
const csc::UINT32  PATE_SEL_RT_SV0_RT_MODE             = 0x30;  
const csc::UINT32  PATE_SEL_RT_D1_CPU_MODE             = 0x2;   
const csc::UINT32  PATE_SEL_RT_D1_RT_MODE              = 0x3;   
const csc::UINT32  PATE_SEL_RT_EN_1_CPU_MODE           = 0x8;   
const csc::UINT32  PATE_SEL_RT_EN_1_RT_MODE            = 0xC;   
const csc::UINT32  PATE_SEL_RT_SV1_CPU_MODE            = 0x20;  
const csc::UINT32  PATE_SEL_RT_SV1_RT_MODE             = 0x30;  
const csc::UINT32  PATE_DR_MODE_0_0                    = 0x80;
const csc::UINT32  PATE_DR_MODE_0_1                    = 0xC0;
const csc::UINT32  PATE_DR_MODE_1_0                    = 0x80;
const csc::UINT32  PATE_DR_MODE_1_1                    = 0xC0;
const csc::UINT32  PATE_HOLD_SV0_0                     = 0x800;


const csc::UINT32  PATE_COMPARE_A_DESKEW_WT_MASK       = 0xFFFF;
const csc::UINT32  PATE_COMPARE_A_DESKEW_RD_MASK       = 0x5F4F;
const csc::UINT32  PATE_COMPARE_A_DESKEW_WEN_MASK      = 0xA090;
const csc::UINT32  PATE_COMPARE_B_DESKEW_WT_MASK       = 0xFFFF;
const csc::UINT32  PATE_COMPARE_B_DESKEW_RD_MASK       = 0x5F4F;
const csc::UINT32  PATE_COMPARE_B_DESKEW_WEN_MASK      = 0xA090;

//Comparator Configuration
const csc::UINT32  PATE_COMPARATOR_CONFIGURATION_OFFSET= 0x50;   
const csc::UINT32  PATE_SEL_MU_RT                      = 0x04;
const csc::UINT32  PATE_SEL_CHANNEL_MUX_0              = 0x20;   
const csc::UINT32  PATE_SEL_CHANNEL_MUX_1              = 0x30;   

//***** voltage reference offsets
const csc::UINT32  PATE_VIH_LEVEL_OFFSET                = 0x0;   //DVH-0 
const csc::UINT32  PATE_VIL_LEVEL_OFFSET                = 0x1; //DVL-0 
const csc::UINT32  PATE_VCM_LEVEL_OFFSET                = 0x2;   //VTT-0 
const csc::UINT32  PATE_CVA_LEVEL_OFFSET                = 0x3; //CVA-0 
const csc::UINT32  PATE_CVB_LEVEL_OFFSET                = 0x4; //CVB-0 
const csc::UINT32  PATE_CVA_PPMU_LEVEL_OFFSET           = 0x5;   //CVA_PPMU-0 
const csc::UINT32  PATE_CVB_PPMU_LEVEL_OFFSET           = 0x6;   //CVB_PPMU_0 
const csc::UINT32  PATE_V_FV_LEVEL_OFFSET               = 0x7; //V_FV 
const csc::UINT32  PATE_V_FI_LEVEL_OFFSET               = 0x8;   //V_FI
const csc::UINT32  PATE_V_CL_HI_LEVEL_OFFSET            = 0x9; //V_CLAMP_HI 
const csc::UINT32  PATE_V_CL_LO_LEVEL_OFFSET            = 0xA; //V_CLAMP_LO 

const csc::UINT32  PATE_CPU_SEL_RT                     = 0x2;   //D0 & D1 have same data-just diff addr
const csc::UINT32  PATE_CPU_SEL_RT_EN                  = 0x8; //D0 & D1 have same data-just diff addr


//***** PPMU Configuration
const csc::UINT32  PATE_PPMU_CONFIGURATION_OFFSET      = 0x60; //96 decimal 


const csc::UINT32  PATE_SEL_MU0_VSENSE_0               = 0x80;  
const csc::UINT32  PATE_SEL_MU0_VSENSE_1               = 0xC0;  
const csc::UINT32  PATE_SEL_MU1_VSENSE_0               = 0x80;  
const csc::UINT32  PATE_SEL_MU1_VSENSE_1               = 0xC0;
const csc::UINT32  PATE_LOOP_SENSE                     = 0x30;  
const csc::UINT32  PATE_LOOP_TIGHT                     = 0x20;
const csc::UINT32  PATE_SEL_MV0                        = 0x200;

const csc::UINT32  PATE_PPMU_FORCE_VOLTAGE              = 0x2;
const csc::UINT32  PATE_PPMU_FORCE_CURRENT              = 0x3;
const csc::UINT32  PATE_PPMU_MEAS_VOLTAGE               = 0x8;
const csc::UINT32  PATE_PPMU_MEAS_CURRENT               = 0xC;
const csc::UINT32  PATE_PPMU_CLAMP_ENABLE               = 0xC00;
const csc::UINT32  PATE_PPMU_CLAMP_DISABLE              = 0x800;
const csc::UINT32  PATE_PPMU_ENABLE                     = 0x3000;
const csc::UINT32  PATE_PPMU_DISABLE                    = 0x2000;

//***** PPMU Curent Range 
const csc::UINT32  PPMU_CURRENT_RANGE_OFFSET            = 0x61; //97 decimal 
 //just make double to satisfy CSCDPIN128CardImp
const double  PPMU_CURRENT_RANGE_0                 = 0.000002;
const double  PPMU_CURRENT_RANGE_1                 = 0.000008;
const double  PPMU_CURRENT_RANGE_2                 = 0.000032;
const double  PPMU_CURRENT_RANGE_3                 = 0.000128;
const double  PPMU_CURRENT_RANGE_4                 = 0.000512;
const double  PPMU_CURRENT_RANGE_5                 = 0.002;
const double  PPMU_CURRENT_RANGE_6                 = 0.008;
const double  PPMU_CURRENT_RANGE_7                 = 0.032;

/////diag usable I values
const csc::UINT32  PPMU_I_RANGE_WMASK              = 0x100;
const csc::UINT32  PPMU_I_RANGE_0                  = 0x1;
const csc::UINT32  PPMU_I_RANGE_1                  = 0x2;
const csc::UINT32  PPMU_I_RANGE_2                  = 0x4;
const csc::UINT32  PPMU_I_RANGE_3                  = 0x8;
const csc::UINT32  PPMU_I_RANGE_4                  = 0x10;
const csc::UINT32  PPMU_I_RANGE_5                  = 0x20;
const csc::UINT32  PPMU_I_RANGE_6                  = 0x40;
const csc::UINT32  PPMU_I_RANGE_7                  = 0x80;

//***** PPMU Ext Force / Sense
const csc::UINT32  PPMU_EXT_FORCE_SENSE_OFFSET         = 0x62; //98 decimal 

const csc::UINT32  PPMU_EN_EXT_FORCE_ENABLE             = 0x3;
const csc::UINT32  PPMU_EN_EXT_FORCE_DISABLE            = 0x2;
const csc::UINT32  PPMU_EN_EXT_SENSE_ENABLE             = 0xC;
const csc::UINT32  PPMU_EN_EXT_SENSE_DISABLE            = 0x8;
const csc::UINT32  PPMU_SEL_EXT_SENSE_ENABLE            = 0x30;
const csc::UINT32  PPMU_SEL_EXT_SENSE_DISABLE           = 0x20;
const csc::UINT32  PPMU_SEL_EXT_FORCE                   = 0xC0;
const csc::UINT32  PPMU_SEL_EXT_DAC                     = 0x80;

//***** PPMU Diagnostics
const csc::UINT32  PATE_PPMU_DIAGNOSTICS_OFFSET        = 0x63; //99 decimal 
const csc::UINT32  PATE_MU0_DIAG_WE                    = 0x10;  //write enable
const csc::UINT32  PATE_SEL_MU0_DIAG_MEAS              = 0x80;  
const csc::UINT32  PATE_SEL_MU0_TEST_CAL               = 0xC0;  

//MU0-Diag bits 0-3
const csc::UINT32  PATE_MU0_DIAG_CVA                   = 0x0;   
const csc::UINT32  PATE_MU0_DIAG_CVB                   = 0x1;   
const csc::UINT32  PATE_MU0_DIAG_CVA_PPMU              = 0x2;   
const csc::UINT32  PATE_MU0_DIAG_CVB_PPMU              = 0x3;   
const csc::UINT32  PATE_MU0_DIAG_V_FV                  = 0x4;   
const csc::UINT32  PATE_MU0_DIAG_V_FI                  = 0x5;   
const csc::UINT32  PATE_MU0_DIAG_VA_TJ                 = 0x6;   
const csc::UINT32  PATE_MU0_DIAG_VB_TJ                 = 0x7;   
const csc::UINT32  PATE_MU0_DIAG_VCL_HI                = 0x8;   
const csc::UINT32  PATE_MU0_DIAG_VCL_LO                = 0x9;   
const csc::UINT32  PATE_MU0_DIAG_REF3                  = 0xA;   
const csc::UINT32  PATE_MU0_DIAG_VRES                  = 0xB;   
const csc::UINT32  PATE_MU0_DIAG_VBIAS                 = 0xC;   
const csc::UINT32  PATE_MU0_DIAG_DUT_GND               = 0xD;   
const csc::UINT32  PATE_MU0_DIAG_DAC_AP                = 0xE;   
const csc::UINT32  PATE_MU0_DIAG_DAC_AN                = 0xF;   

//***** Monitor ++++CENTRAL REG++++
const csc::UINT32  PATE_MONITOR_OFFSET                 = 0x70;  //112 decimal   

const csc::UINT32  PATE_SEL_MONITOR_0                  = 0x8;   //even chan
const csc::UINT32  PATE_SEL_MONITOR_1                  = 0xC;   //odd chan
const csc::UINT32  PATE_MONITOR_OE_ENABLE             = 0x3;   
const csc::UINT32  PATE_MONITOR_OE_DISABLE            = 0x2;   

