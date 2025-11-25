//****************************************************************************
//
// Revision Information:
//
//
//****************************************************************************
//
//   $Workfile: CPateRegDef.h $ 
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//                 
//   Date:           
//
//   Author:         
//
//   Description:    Planet ATE Register Definitions
//
//-----------------------------------------------------------------------------//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   05/11/03 KS Create
//   07/18/03 KS CR"CSC0001265". Removed redefinition of uint64_t, not include <vector>.
//   07/20/03 KS Added definitions of Pate_DVH_1, Pate_DVL_1, Pate_DVL_1, ....
//   09/10/03 KS Add definitions for DC/Pin Pmu ranges.
//   09/16/03 KS Add volt range min, max constant values.
//   01/27/05 CK Add Sel_Fast_HiZ_En0_On
//   04/20/06 EN Add Sel_HiZ_Override0_ENABLE and Sel_HiZ_Override0_DISABLE
//   08/18/06 EN Add Sel_Fast_HiZ_En0_Off
//=============================================================================
#ifndef __CPATEREGDEF_H__
#define __CPATEREGDEF_H__

#if defined(_MSC_VER)
//##ModelId=3EDCD715030B
//   typedef unsigned __int64 uint64_t;
#elif defined(DIAMOND_LINUX)
#endif

//#include <vector>
#include "DPIN96.h"

namespace pate {

// Channel 0/1 Driver Register Address
    const unsigned int Pate_Driver_Config_0     =   0x41;

    const unsigned int Pate_Driver_Cntrl_0      =	0x42;

    const unsigned int Pate_Driver_Config_1     =   0xC1;

    const unsigned int Pate_Driver_Cntrl_1      =   0xC2;

// Channel 0/1 Comparator Register Address
    const unsigned long CompConfig_Chann0    = 0x50;
    const unsigned long Comp_A_Deskew_Chann0 = 0x51;
    const unsigned long Comp_A_FFEA_Chann0   = 0x52;
    const unsigned long Comp_B_Deskew_Chann0 = 0x53;
    const unsigned long Comp_B_FFEA_Chann0   = 0x54;
    const unsigned long CompDiag_Chann0      = 0x55;

    const unsigned long CompConfig_Chann1    = 0xD0;
    const unsigned long Comp_A_Deskew_Chann1 = 0xD1;
    const unsigned long Comp_A_FFEA_Chann1   = 0xD2;
    const unsigned long Comp_B_Deskew_Chann1 = 0xD3;
    const unsigned long Comp_B_FFEA_Chann1   = 0xD4;
    const unsigned long CompDiag_Chann1      = 0xD5;


// Channel 0/1 PPMU Register Address
   const unsigned long PPMUConfig_Chann0        = 0x60;
   const unsigned long PPMUIRanges_Chann0       = 0x61;
   const unsigned long PPMUExtForceSense_Chann0 = 0x62;
   const unsigned long PPMUDiag_Chann0          = 0x63;
   const unsigned long PPMUDCLevelRanges_Chann0 = 0x64;

   const unsigned long PPMUConfig_Chann1        = 0xE0;
   const unsigned long PPMUIRanges_Chann1       = 0xE1;
   const unsigned long PPMUExtForceSense_Chann1 = 0xE2;
   const unsigned long PPMUDiag_Chann1          = 0xE3;
   const unsigned long PPMUDCLevelRanges_Chann1 = 0xE4; 

// Central Registers
   const unsigned long PateMonitor  = 0x70;
   const unsigned long PateCPUForce = 0x71;
   const unsigned long PatePLL      = 0x72;

// Memory map address for channel 0/1 DC Levels
   const unsigned int Pate_DVH_0		=	0x00;	
   const unsigned int Pate_DVL_0		=	0x01;
   const unsigned int Pate_VTT_0		=	0x02;
   const unsigned int Pate_CVA_0		=	0x03;
   const unsigned int Pate_CVB_0		=	0x04;

   const unsigned int Pate_DVH_1		=	0x80;  	
   const unsigned int Pate_DVL_1		=	0x81;
   const unsigned int Pate_VTT_1		=	0x82;
   const unsigned int Pate_CVA_1		=	0x83; 
   const unsigned int Pate_CVB_1		=	0x84;

   const unsigned long LevelDVH_0      = 0x0;
   const unsigned long LevelDVL_0      = 0x1;
   const unsigned long LevelVTT_0      = 0x2;
   const unsigned long LevelCVA_0      = 0x3;
   const unsigned long LevelCVB_0      = 0x4;
   const unsigned long LevelCVA_PPMU_0 = 0x5;
   const unsigned long LevelCVB_PPMU_0 = 0x6;
   const unsigned long LevelV_FV_0     = 0x7;
   const unsigned long LevelV_FI_0     = 0x8;
   const unsigned long LevelV_CL_Hi_0  = 0x9;
   const unsigned long LevelV_CL_Lo_0  = 0xA;

   const unsigned long LevelDVH_1      = 0x80;
   const unsigned long LevelDVL_1      = 0x81;
   const unsigned long LevelVTT_1      = 0x82;
   const unsigned long LevelCVA_1      = 0x83;
   const unsigned long LevelCVB_1      = 0x84;
   const unsigned long LevelCVA_PPMU_1 = 0x85;
   const unsigned long LevelCVB_PPMU_1 = 0x86;
   const unsigned long LevelV_FV_1     = 0x87;
   const unsigned long LevelV_FI_1     = 0x88;
   const unsigned long LevelV_CL_Hi_1  = 0x89;
   const unsigned long LevelV_CL_Lo_1  = 0x8A;

   const unsigned long OffsetDVH_0      = 0x10;
   const unsigned long OffsetDVL_0      = 0x11;
   const unsigned long OffsetVTT_0      = 0x12;
   const unsigned long OffsetCVA_0      = 0x13;
   const unsigned long OffsetCVB_0      = 0x14;
   const unsigned long OffsetCVA_PPMU_0 = 0x15;
   const unsigned long OffsetCVB_PPMU_0 = 0x16;
   const unsigned long OffsetV_FV_0     = 0x17;
   const unsigned long OffsetV_FI_0     = 0x18;
   const unsigned long OffsetV_CL_Hi_0  = 0x19;
   const unsigned long OffsetV_CL_Lo_0  = 0x1A;

   const unsigned long OffsetDVH_1      = 0x90;
   const unsigned long OffsetDVL_1      = 0x91;
   const unsigned long OffsetVTT_1      = 0x92;
   const unsigned long OffsetCVA_1      = 0x93;
   const unsigned long OffsetCVB_1      = 0x94;
   const unsigned long OffsetCVA_PPMU_1 = 0x95;
   const unsigned long OffsetCVB_PPMU_1 = 0x96;
   const unsigned long OffsetV_FV_1     = 0x97;
   const unsigned long OffsetV_FI_1     = 0x98;
   const unsigned long OffsetV_CL_Hi_1  = 0x99;
   const unsigned long OffsetV_CL_Lo_1  = 0x9A;

   const unsigned long GainDVH_0      = 0x20;
   const unsigned long GainDVL_0      = 0x21;
   const unsigned long GainVTT_0      = 0x22;
   const unsigned long GainCVA_0      = 0x23;
   const unsigned long GainCVB_0      = 0x24;
   const unsigned long GainCVA_PPMU_0 = 0x25;
   const unsigned long GainCVB_PPMU_0 = 0x26;
   const unsigned long GainV_FV_0     = 0x27;
   const unsigned long GainV_FI_0     = 0x28;
   const unsigned long GainV_CL_Hi_0  = 0x29;
   const unsigned long GainV_CL_Lo_0  = 0x2A;

   const unsigned long GainDVH_1      = 0xA0;
   const unsigned long GainDVL_1      = 0xA1;
   const unsigned long GainVTT_1      = 0xA2;
   const unsigned long GainCVA_1      = 0xA3;
   const unsigned long GainCVB_1      = 0xA4;
   const unsigned long GainCVA_PPMU_1 = 0xA5;
   const unsigned long GainCVB_PPMU_1 = 0xA6;
   const unsigned long GainV_FV_1     = 0xA7;
   const unsigned long GainV_FI_1     = 0xA8;
   const unsigned long GainV_CL_Hi_1  = 0xA9;
   const unsigned long GainV_CL_Lo_1  = 0xAA;

   const unsigned long DataDeskew_0    = 0x43;
   const unsigned long DataFallEdge_0  = 0x44;

// Channel 0/1 Driver Register data
   const unsigned long Sel_RT_SV_Off  = 0x20;      // Sel_RT_SV = 0
   const unsigned long Sel_RT_SV_On   = 0x30;      // Sel_RT_SV = 1

   const unsigned long Sel_RT_D0_Off  = 0x02;      // Sel_RT_D0 = 0 CPU mode on data

   const unsigned long Sel_RT_D0_On   = 0x03;      // Sel_RT_D0 = 1 RT mode on data

   const unsigned long Sel_RT_En0_On   = 0x0C;      // Sel_RT_En0 = 1 RT mode on driver enable

   const unsigned long Sel_RT_En0_Off   = 0x08;     // Sel_RT_En0 = 0 RT mode on driver enable

   const unsigned long Sel_Hold_En_On   = 0x3000;   // Hold En = 1 // hold mode enable
   const unsigned long Sel_Hold_En_Off  = 0x2000;   // Hold En = 0 // hold mode disable
   const unsigned long Sel_Hold_D_On    = 0x0C00;   // Hold D  = 1
   const unsigned long Sel_Hold_D_Off   = 0x0800;   // Hold D  = 0

   const unsigned long Sel_Dr_Mode_Vihh = 0xC0;     // Dr-Mode = 1 ==> vihh level (3 level mode)
   const unsigned long Sel_Dr_Mode_HiZ  = 0x80;     // Dr-Mode = 0 ==> normal 2 level w/ HiZ
   const unsigned long Dr_Mode_Bit      = 0x40;     // Dr-Mode bit (bit 6) on Driver Control register
   const unsigned long Sel_Fast_HiZ_En0_On = 0xC0;  // Driver Configuration  Fast Hi Z Enable
   const unsigned long Sel_Fast_HiZ_En0_Off = 0x80;  // Driver Configuration  Fast Hi Z Enable

   const unsigned long Sel_HiZ_Override0_ENABLE = 0x300;  // Enable HiZ_Override
   const unsigned long Sel_HiZ_Override0_DISABLE = 0x200; // Disable HiZ_Override

   const unsigned int  PATE_CPU_DRV_0_ENABLE	=	0x0C; // CPU_En0=1

   const unsigned int  PATE_CPU_DRV_0_DISABLE	=	0x08; // CPU_En0=0

   const unsigned int  PATE_CPU_DRV_0_HI       	=	0x03; // Central Reg., CPU_D0=1

   const unsigned int  PATE_CPU_DRV_0_LO       	=	0x02; // Central Reg. CPU_D0=0

   const unsigned long PE_CPU_D_BIT             = 0x01;   // Central reg, bit 0, CPU_D

   const unsigned long PE_CPU_EN_BIT            = 0x04;   // Central reg, bit 2, CPU_En

   //const unsigned int  PATE_CPU_DRV_1_ENABLE	=	0x600;
   const unsigned int  PATE_CPU_DRV_1_ENABLE    =     PATE_CPU_DRV_0_ENABLE;

   //const unsigned int  PATE_CPU_DRV_1_DISABLE	=	0x400;

   const unsigned int PATE_CPU_DRV_1_DISABLE    =     PATE_CPU_DRV_0_DISABLE; 
   //const unsigned int  PATE_CPU_DRV_1_HI      =	0x180;

   const unsigned int PATE_CPU_DRV_1_HI         =     PATE_CPU_DRV_0_HI; 
   //const unsigned int  PATE_CPU_DRV_1_LO      =	0x100;

   const unsigned int  PATE_CPU_DRV_1_LO        =     PATE_CPU_DRV_0_LO; 

   const unsigned int  PATE_CPU_MODE	       	=	0x0A;
 
   const unsigned int  PATE_REAL_TIME_MODE     	=	0x03;
 
   const unsigned int  PATE_IO_MODE             =   0x09;
 
   const unsigned int  PATE_NON_IO_MODE         =   0x00;

// Channel 0/1 Comparator Register Data
   const unsigned long Sel_CPU_C_Off      = 0x80;    // Sel_CPU_C = 0
   const unsigned long Sel_MU_A_On        = 0x5;     // Sel_MU_A = 1
   const unsigned long Sel_MU_A_B_Off     = 0x4;     // Sel_MU_A = Sel_MU_B = 0
   const unsigned long Sel_MU_B_On        = 0x6;     // Sel MU_B = 1
   const unsigned long Sel_Chan_Mux_Off   = 0x20;    // Sel_Chan_Mux = 0
   const unsigned long Sel_Chan_Mux_on    = 0x30;    // Sel_Chan_Mux = 1
   const unsigned long Sel_CA_CB_FFEA_On  = 0x180;   // Sel_CA_FFEA = Sel_CB_FFEA = 1
   const unsigned long Sel_CA_CB_CD_On    = 0xC000;  // Sel_CA_CD = Sel_CB_CD = 1
   const unsigned long Sel_CA_CB_FD_On    = 0xC0;    // Sel_CA_FD = Sel_CB_FD = 1
   const unsigned long CA_CB_FFEA_Mid_Rng = 0x30;    // FFEA<4..0> = 10000b
   const unsigned long CA_CB_CD_Mid_Rng   = 0x3000;  // CD<4..0> = 10000b
   const unsigned long CA_CB_FD_Mid_Rng   = 0x18;     // FD<3..0> = 1000b
   const unsigned long PPmu_CmpBits       = 0x8000;   // bit[15:14] on Comparator Diagnostic

// Channel 0/1 PPMU Register Data
   const unsigned long Sel_Ext_DAC_Off   = 0x80;   // Same bit field for channel 0 and 1
   const unsigned long Sel_Ext_DAC_On    = 0xC0;   // Same bit field for channel 0 and 1
   const unsigned long Sel_Ext_Sense_On  = 0x30;   // Same bit field for channel 0 and 1
   const unsigned long Sel_Ext_Sense_Off = 0x20;   // Same bit field for channel 0 and 1
   const unsigned long FI_FV_Sel_FV      = 0x2;    // FI/FV*0, FI/FV*1: select FV
   const unsigned long FI_FV_Sel_FI      = 0x3;    // FI/FV*0, FI/FV*1: select FI
   const unsigned long PPMU_En_On        = 0x3000;  // PPMU-En. Turn on PPMU
   const unsigned long PPMU_En_Off       = 0x2000;  // PPMU-En  Turn off PPMU
   const unsigned long PPMU_En_Bit       = 0x1000;  // PPMU_En bit (12)
   const unsigned long Tight_Loop_On     = 0x20;    // Set Loop = 0, tight loop option
   const unsigned long Tight_Loop_Off    = 0x30;    // Set Loop = 1
   const unsigned long Set_IRange_IR0    = 0x101;   // Current range IR0
   const unsigned long Set_IRange_IR1    = 0x102;   // Current range IR1
   const unsigned long Set_IRange_IR2    = 0x104;   // Current range IR2
   const unsigned long Set_IRange_IR3    = 0x108;   // Current range IR3
   const unsigned long Set_IRange_IR4    = 0x110;   // Current range IR4
   const unsigned long Set_IRange_IR5    = 0x120;   // Current range IR5
   const unsigned long Set_IRange_IR6    = 0x140;   // Current range IR6
   const unsigned long Set_IRange_IR7    = 0x180;   // Current range IR7

   // set 'DC Level Select' PPMU 
   const unsigned long Set_Ppmu_VRange_VR0    = 0x800;   // Voltage range VR0
   const unsigned long Set_Ppmu_VRange_VR1    = 0xA00;   // Voltage range VR1
   const unsigned long Set_Ppmu_VRange_VR2    = 0xC00;   // Voltage range VR2
   const unsigned long Set_Ppmu_VRange_IR     = 0xE00;   // Votlage range for IR

   // set 'DC Level Select' FV 
   const unsigned long Set_FV_VRange_VR0    = 0x100;   // Voltage range VR0
   const unsigned long Set_FV_VRange_VR1    = 0x140;   // Voltage range VR1
   const unsigned long Set_FV_VRange_VR2    = 0x180;   // Voltage range VR2
   const unsigned long Set_FV_VRange_IR     = 0x1C0;   // Votlage range for IR

   // set 'DC Level Select' Comp 
   const unsigned long Set_Cmp_VRange_VR0    = 0x20;   // Voltage range VR0
   const unsigned long Set_Cmp_VRange_VR1    = 0x28;   // Voltage range VR1
   const unsigned long Set_Cmp_VRange_VR2    = 0x30;   // Voltage range VR2
   const unsigned long Set_Cmp_VRange_IR     = 0x38;   // Votlage range for IR

   // set 'DC Level Select' drive 
   const unsigned long Set_Dr_VRange_VR0    = 0x4;   // Voltage range VR0
   const unsigned long Set_Dr_VRange_VR1    = 0x5;   // Voltage range VR1
   const unsigned long Set_Dr_VRange_VR2    = 0x6;   // Voltage range VR2
   const unsigned long Set_Dr_VRange_IR     = 0x7;   // Votlage range for IR

   const unsigned long En_Ext_Force_On         = 0x3;     // En_Ext_Force = 1 (connect)
   const unsigned long En_Ext_Force_Off  = 0x2;     // En_Ext_Force = 0 (disconnect)
   const unsigned long En_Ext_Sense_On   = 0xC;     // En_Ext_Sense = 1 {connect)
   const unsigned long En_Ext_Sense_Off  = 0x8;     // En_Ext_Sense = 0 {disconnect)
   const unsigned long Sel_MV_Off        = 0x200;   // Sel_MV = 0
   const unsigned long Sel_MV_On         = 0x300;   // Sel_MV = 1
   const unsigned long Cl_En_On          = 0xC00;   // Cl_En = 1
   const unsigned long Cl_En_Off         = 0x800;   // Cl_En = 0
   const unsigned long Cl_En_Bit         = 0x400;   // Cl_En bit (10)
   const unsigned long MI_MV_Sel_MI      = 0xC;     // MI/MV* = 1
   const unsigned long MI_MV_Sel_MV      = 0x8;     // MI/MV* = 0
   const unsigned long Sel_MU_Diag_Off   = 0x80;    // Set Sel_MU_Diag = 0
   const unsigned long Sel_MU_Diag_On    = 0xC0;    // Set Sel_MU_Diag = 1
   const unsigned long Sel_MU_Off        = 0x80;    // Sel_MU = 0
   const unsigned long DCVRang_PPmu_Bits = 0x600;   // bit 9, 10 of DCLevel Range Select, PPMU0(1)
   const unsigned long DCVRang_FV_Bits   = 0xC0;    // bit 6, 7 of DCLevel Range Select, FV0(1)
   const unsigned long DCVRang_Comp_Bits = 0x18;    // bit 3, 4 of DCLevel Range Select, Comp0(1)
   const unsigned long DCVRang_Drive_Bits = 0x3;    // bit 0, 1 of DCLevel Range Select, Drive0(1)
   const unsigned long DCVRange_VR0      = 0x0;     // Range Decode == selected range
   const unsigned long DCVRange_VR1      = 0x1;     // Range Decode == selected range
   const unsigned long DCVRange_VR2      = 0x2;     // Range decode == selected range
   const unsigned long DCVRange_IR       = 0x3;     // Range Decode == selected range
   const unsigned long DCIRange_Bits     = 0xFF;    // bit 0 to bit 7 of PPMU Current Ranges register
   const unsigned long DCIRange_IR0_Bit  = 0x1;     // bit 0
   const unsigned long DCIRange_IR1_Bit  = 0x2;     // bit 1
   const unsigned long DCIRange_IR2_Bit  = 0x4;     // bit 2
   const unsigned long DCIRange_IR3_Bit  = 0x8;     // bit 3
   const unsigned long DCIRange_IR4_Bit  = 0x10;    // bit 4
   const unsigned long DCIRange_IR5_Bit  = 0x20;    // bit 5
   const unsigned long DCIRange_IR6_Bit  = 0x40;    // bit 6
   const unsigned long DCIRange_IR7_Bit  = 0x80;    // bit 7


   // Center Register data
   const unsigned long CPU_SV_0_On       = 0x30;    // Set CPU_SV0 = 1
   const unsigned long CPU_SV_0_Off      = 0x20;    // Set CPU_SV0 = 0
   const unsigned long CPU_SV_1_On       = 0x1800;  // Set CPU_SV1 = 1
   const unsigned long CPU_SV_1_Off      = 0x1000;  // Set CPU_SV1 = 0            
   const unsigned long Sel_Mon_Chan_0     = 0x8;    // set Sel_Mon = 0
   const unsigned long Sel_Mon_Chan_1     = 0xC;    // set Sel_Mon = 1
   const unsigned long Mon_OE_Enable     = 0x3;     // set Mon_OE = 1
   const unsigned long Mon_OE_Disable    = 0x2;     // set Mon_OE = 0
   const unsigned long PE_CPU_SV_Bit      = 0x10;    // PE_CPU_SV bit(4) on PE_CPU_FORCE register  
   const unsigned long Sel_Mon_Bit        = 0x4;     // Sel_Mon bit (bit2 on Monitor)
   const unsigned long Mon_OE_Bit         = 0x1;     // Mon_OE bit (bit 0 on Monitor) 
   
   // Constant value Definitions
   const double VRange_VR0_Val = DPIN96_VRANGE_4V;//4.0;              // VR0 range 4.0v
   const double VRange_VR1_Val = DPIN96_VRANGE_8V;//8.0;              // VR1 range 8.0v
   const double VRange_VR2_Val = DPIN96_VRANGE_16V;//16.0;              // VR2 range 16.0v
   const double VRange_IR_Val  = 2.0;              // fixed voltage range for current measurement 2.0v  
   
   const double VRange_VR0_Min = DPIN96_VRANGE_4V_MIN;//-0.5;              // minimum value of 4.0 v range
   const double VRange_VR0_Max = DPIN96_VRANGE_4V_MAX;//3.5;               // maximum value of 4.0 v range 
   const double VRange_VR1_Min = DPIN96_VRANGE_8V_MIN; //-1.0;              // minimum value of 8.0 v range
   const double VRange_VR1_Max = DPIN96_VRANGE_8V_PPMU_MAX; //7.0;               // maximum value of 8.0 v range 
   const double VRange_VR1_DRCMP_Max = DPIN96_VRANGE_8V_DRCMP_MAX; //6.0;   // maximum value of 8.0 v range
   const double VRange_VR1_PPMU_Max = DPIN96_VRANGE_8V_PPMU_MAX; //7.0;               // maximum value of 8.0 v range
   const double VRange_VR2_Min = DPIN96_VRANGE_16V_MIN; //-2.0;              // minimum value of 16.0 v range
   const double VRange_VR2_Max = DPIN96_VRANGE_16V_MAX; //12.0;               // maximum value of 16.0 v range 


   const double IRange_IR0_Val = DPIN96_IRANGE_2UA; //  2.0e-6;       // IR0 2uA
   const double IRange_IR1_Val = DPIN96_IRANGE_8UA; //  8.0e-6;       // IR1 8uA
   const double IRange_IR2_Val = DPIN96_IRANGE_32UA; // 32.0e-6;       // IR2 32uA
   const double IRange_IR3_Val = DPIN96_IRANGE_128UA; //128.0e-6;       // IR3 128uA
   const double IRange_IR4_Val = DPIN96_IRANGE_512UA; //512.0e-6;       // IR4 512uA
   const double IRange_IR5_Val = DPIN96_IRANGE_2MA; //  2.0e-3;       // IR5 2mA
   const double IRange_IR6_Val = DPIN96_IRANGE_8MA; //  8.0e-3;       // IR6 8mA
   const double IRange_IR7_Val = DPIN96_IRANGE_32MA; // 32.0e-3;       // IR7 32mA

   const double ke_VR0_Resolution		=	61.0e-6;
   const double ke_VR1_Resolution		=	122.0e-6;
   const double ke_VR2_Resolution		=	244.0e-6;
   const double ke_IR_Resolution		=	30.5e-6;

   const double Data_Tolerence = 1.0e-9;           // tolerence when compare float point value 

   const double MeasResultAccuracy = 0.1; // Set per range accuracy 10%.  

   // Pin PMU V/I measurement min/max definition
   const double IRange_IR0_Min_Allowance = -2.2e-6;
   const double IRange_IR0_Max_Allowance =  2.2e-6;
   const double IRange_IR1_Min_Allowance = -8.8e-6;
   const double IRange_IR1_Max_Allowance =  8.8e-6;
   const double IRange_IR2_Min_Allowance = -35.2e-6;
   const double IRange_IR2_Max_Allowance =  35.2e-6;
   const double IRange_IR3_Min_Allowance = -140.8e-6;
   const double IRange_IR3_Max_Allowance =  140.8e-6;
   const double IRange_IR4_Min_Allowance = -563.2e-6;
   const double IRange_IR4_Max_Allowance =  563.2e-6;
   const double IRange_IR5_Min_Allowance = -2.2e-3;
   const double IRange_IR5_Max_Allowance =  2.2e-3;
   const double IRange_IR6_Min_Allowance = -8.8e-3;
   const double IRange_IR6_Max_Allowance =  8.8e-3;
   const double IRange_IR7_Min_Allowance = -35.2e-3;
   const double IRange_IR7_Max_Allowance =  35.2e-3;

   const double PPmu_Meas_V_Min_Allowance = -3.5;
   const double PPmu_Meas_V_Max_Allowance = 8.5;

//##ModelId=405F3FA900A8
   enum IRangeSelect {
       IRangeSelect_IR0 = 0,  
       IRangeSelect_IR1,
       IRangeSelect_IR2,
       IRangeSelect_IR3,
       IRangeSelect_IR4,
       IRangeSelect_IR5,
       IRangeSelect_IR6,
       IRangeSelect_IR7,
       NUM_IR,
       IRangeSelect_Unknown
   };

//##ModelId=405F3FA900E4
	enum VRangeSelect{
	   VRangeSelect_VR0 = 0,
       VRangeSelect_VR1,
	   VRangeSelect_VR2,
       VRangeSelect_IR,
       NUM_VR,
       VRangeSelect_Unknown
	};

//##ModelId=405F3FA90104
    enum VRangeType{
       DrVRanges,
       CmpVRanges,
       VForceClampRanges,
       PPmuLimitVRanges
    };

//##ModelId=405F3FA900C5
enum Level_Type
{
    Level_First = 0,
    Level_VIH = Level_First, 
    Level_VIL,  
    Level_VTT,
    Level_VOH/*CVA*/, 
    Level_VOL/*CVB*/,
    Level_CVA_PPMU, 
    Level_VOH_PPMU = Level_CVA_PPMU, 
    Level_CVB_PPMU,
    Level_VOL_PPMU = Level_CVB_PPMU,
    Level_V_VForce, 
    Level_V_IForce,
    Level_V_ClampHi, 
    Level_V_ClampLo,
    NUM_LEVEL
};

//##ModelId=411BF2530232
enum ExtFS_state
{
    ForceOffSenseOff = 0, 
    ForceOnSenseOff, 
    ForceOffSenseOn, 
    ForceOnSenseOn
};

};    // namespce pate

#endif // __CPATEREGDEF_H__




