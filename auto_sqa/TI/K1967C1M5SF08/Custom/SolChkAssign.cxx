//******************************************************************************   
//   
//  Module : SolChkAssign.cxx   
//  Purpose: Source file for SolChkAssign   
//   
//******************************************************************************   
   
// IMPORT LIBRARIES ************************************************************   
   
#include "SolChkAssign.hxx"   
#include "SolChkAssign.mid"   
   
#include <tm_globals.hxx>   
#include <etic/EVe_TestPatterns.hxx>   
#include <etic/EVe_PinTypeMix.hxx>   
#include <etic/EVe_VoltagePs.hxx>   
#include <MFMid.hxx>   
#include "TIRedundancySupport.hxx"   
   
   
#include <etic/EVe_ExecutePatterns.hxx>   
#include <evxa/ProgramControl.hxx>   
#include <ev_datalog.hxx>   
#include <MemoryBitMap.hxx>   
#include <VirtArray.hxx>   
#include <ev_ns.hxx>   
#include <time.h>   
#include <sys/timeb.h>   
#include <sys/stat.h>   
#include <stdio.h>   
#include <iostream.h>   
#include <string.h>   
#include <sys/types.h>   
#include <fcntl.h>   
#include <unistd.h>   
   
#define EFAROWSIZE 64   
#define EFACOLSIZE 32   
#define BUFSIZE  256   
#define DEBUG 0   
   
// --------- VARIABLES FOR L3TAG ------------------------   
   
 int Col_OE_[128][2] ;    
   
 int32 Way0_Bank_67_L_Reg = 0;   
 int32 Way0_Bank_67_R_Reg = 0;   
 int32 Way0_Bank_45_L_Reg = 0;   
 int32 Way0_Bank_45_R_Reg = 0;   
 int32 Way0_Bank_23_L_Reg = 0;   
 int32 Way0_Bank_23_R_Reg = 0;   
 int32 Way0_Bank_01_L_Reg = 0;   
 int32 Way0_Bank_01_R_Reg = 0;   
   
 int32 Way1_Bank_67_L_Reg = 0;   
 int32 Way1_Bank_67_R_Reg = 0;   
 int32 Way1_Bank_45_L_Reg = 0;   
 int32 Way1_Bank_45_R_Reg = 0;   
 int32 Way1_Bank_23_L_Reg = 0;   
 int32 Way1_Bank_23_R_Reg = 0;   
 int32 Way1_Bank_01_L_Reg = 0;   
 int32 Way1_Bank_01_R_Reg = 0;   
   
 int32 Way2_Bank_01_L_Reg = 0;   
 int32 Way2_Bank_01_R_Reg = 0;   
 int32 Way2_Bank_23_L_Reg = 0;   
 int32 Way2_Bank_23_R_Reg = 0;   
 int32 Way2_Bank_45_L_Reg = 0;   
 int32 Way2_Bank_45_R_Reg = 0;   
 int32 Way2_Bank_67_L_Reg = 0;   
 int32 Way2_Bank_67_R_Reg = 0;   
   
 int32 Way3_Bank_01_L_Reg = 0;   
 int32 Way3_Bank_01_R_Reg = 0;   
 int32 Way3_Bank_23_L_Reg = 0;   
 int32 Way3_Bank_23_R_Reg = 0;   
 int32 Way3_Bank_45_L_Reg = 0;   
 int32 Way3_Bank_45_R_Reg = 0;   
 int32 Way3_Bank_67_R_Reg = 0;   
 int32 Way3_Bank_67_L_Reg = 0;   
    
 int32 L3TAG_Col_Odd_Even_Check[128][2];   
 int32 Col_Reg_Index = 0;   
 int32 Odd_Even_Index = 0;   
   
// --------- VARIABLES FOR L2TAG ------------------------   
   
 int32 Way0_row_Reg = 0;   
 int32 Way1_row_Reg = 0;   
 int32 Way2_row_Reg = 0;   
 int32 Way3_row_Reg = 0;   
    
 int32 W3_L_01_Even = 0;   
 int32 W3_L_23_Even = 0;   
 int32 W3_L_45_Even = 0;   
 int32 W3_L_67_Even = 0;   
 int32 W3_R_01_Even = 0;   
 int32 W3_R_23_Even = 0;   
 int32 W3_R_45_Even = 0;   
 int32 W3_R_67_Even = 0;   
   
 int32 W2_L_01_Even = 0;   
 int32 W2_L_23_Even = 0;   
 int32 W2_L_45_Even = 0;   
 int32 W2_L_67_Even = 0;   
 int32 W2_R_01_Even = 0;   
 int32 W2_R_23_Even = 0;   
 int32 W2_R_45_Even = 0;   
 int32 W2_R_67_Even = 0;   
   
 int32 W1_L_01_Even = 0;   
 int32 W1_L_23_Even = 0;   
 int32 W1_L_45_Even = 0;   
 int32 W1_L_67_Even = 0;   
 int32 W1_R_01_Even = 0;   
 int32 W1_R_23_Even = 0;   
 int32 W1_R_45_Even = 0;   
 int32 W1_R_67_Even = 0;   
   
 int32 W0_L_01_Even = 0;   
 int32 W0_L_23_Even = 0;   
 int32 W0_L_45_Even = 0;   
 int32 W0_L_67_Even = 0;   
 int32 W0_R_01_Even = 0;   
 int32 W0_R_23_Even = 0;   
 int32 W0_R_45_Even = 0;   
 int32 W0_R_67_Even = 0;   
    
 int32 W3_L_01_Odd = 0;   
 int32 W3_L_23_Odd = 0;   
 int32 W3_L_45_Odd = 0;   
 int32 W3_L_67_Odd = 0;   
 int32 W3_R_01_Odd = 0;   
 int32 W3_R_23_Odd = 0;   
 int32 W3_R_45_Odd = 0;   
 int32 W3_R_67_Odd = 0;   
   
 int32 W2_L_01_Odd = 0;   
 int32 W2_L_23_Odd = 0;   
 int32 W2_L_45_Odd = 0;   
 int32 W2_L_67_Odd = 0;   
 int32 W2_R_01_Odd = 0;   
 int32 W2_R_23_Odd = 0;   
 int32 W2_R_45_Odd = 0;   
 int32 W2_R_67_Odd = 0;   
   
 int32 W1_L_01_Odd = 0;   
 int32 W1_L_23_Odd = 0;   
 int32 W1_L_45_Odd = 0;   
 int32 W1_L_67_Odd = 0;   
 int32 W1_R_01_Odd = 0;   
 int32 W1_R_23_Odd = 0;   
 int32 W1_R_45_Odd = 0;   
 int32 W1_R_67_Odd = 0;   
   
 int32 W0_L_01_Odd = 0;   
 int32 W0_L_23_Odd = 0;   
 int32 W0_L_45_Odd = 0;   
 int32 W0_L_67_Odd = 0;   
 int32 W0_R_01_Odd = 0;   
 int32 W0_R_23_Odd = 0;   
 int32 W0_R_45_Odd = 0;   
 int32 W0_R_67_Odd = 0;   
    
// --------- VARIABLES FOR L2DATA (CORE 0) --------------   
   
 int32 BANK0_CHUNK0_CORE0 = 0;   
 int32 BANK0_CHUNK1_CORE0 = 0;   
 int32 BANK1_CHUNK0_CORE0 = 0;   
 int32 BANK1_CHUNK1_CORE0 = 0;   
 int32 BANK2_CHUNK0_CORE0 = 0;   
 int32 BANK2_CHUNK1_CORE0 = 0;   
 int32 BANK3_CHUNK0_CORE0 = 0;   
 int32 BANK3_CHUNK1_CORE0 = 0;   
 int32 BANK4_CHUNK0_CORE0 = 0;   
 int32 BANK4_CHUNK1_CORE0 = 0;   
 int32 BANK5_CHUNK0_CORE0 = 0;   
 int32 BANK5_CHUNK1_CORE0 = 0;   
 int32 BANK6_CHUNK0_CORE0 = 0;   
 int32 BANK6_CHUNK1_CORE0 = 0;   
 int32 BANK7_CHUNK0_CORE0 = 0;   
 int32 BANK7_CHUNK1_CORE0 = 0;   
   
 //                        +------- Left side=0 , right side =1   
 //                        :  +---- even=0 , odd=1   
 //                        :  :   
 //                        v  v    
 int32 C0_BANK7_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 7   
 int32 C0_BANK7_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK7_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK6_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 6   
 int32 C0_BANK6_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK6_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK5_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 5   
 int32 C0_BANK5_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK5_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK4_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 4   
 int32 C0_BANK4_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK4_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK3_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 3   
 int32 C0_BANK3_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK3_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK2_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 2   
 int32 C0_BANK2_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK2_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK1_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 1   
 int32 C0_BANK1_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK1_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C0_BANK0_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 0   
 int32 C0_BANK0_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C0_BANK0_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
// --------- VARIABLES FOR L2DATA (CORE 1) --------------   
   
 int32 BANK0_CHUNK0_CORE1 = 0;   
 int32 BANK0_CHUNK1_CORE1 = 0;   
 int32 BANK1_CHUNK0_CORE1 = 0;   
 int32 BANK1_CHUNK1_CORE1 = 0;   
 int32 BANK2_CHUNK0_CORE1 = 0;   
 int32 BANK2_CHUNK1_CORE1 = 0;   
 int32 BANK3_CHUNK0_CORE1 = 0;   
 int32 BANK3_CHUNK1_CORE1 = 0;   
 int32 BANK4_CHUNK0_CORE1 = 0;   
 int32 BANK4_CHUNK1_CORE1 = 0;   
 int32 BANK5_CHUNK0_CORE1 = 0;   
 int32 BANK5_CHUNK1_CORE1 = 0;   
 int32 BANK6_CHUNK0_CORE1 = 0;   
 int32 BANK6_CHUNK1_CORE1 = 0;   
 int32 BANK7_CHUNK0_CORE1 = 0;   
 int32 BANK7_CHUNK1_CORE1 = 0;   
   
 //                        +------- Left side=0 , right side =1   
 //                        :  +---- even=0 , odd=1   
 //                        :  :   
 //                        v  v    
 int32 C1_BANK7_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 7   
 int32 C1_BANK7_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK7_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK6_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 6   
 int32 C1_BANK6_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK6_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK5_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 5   
 int32 C1_BANK5_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK5_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK4_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 4   
 int32 C1_BANK4_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK4_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK3_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 3   
 int32 C1_BANK3_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK3_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK2_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 2   
 int32 C1_BANK2_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK2_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK1_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 1   
 int32 C1_BANK1_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK1_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
   
 int32 C1_BANK0_CHUNK0_LB0[2][2] = { {0,0},{0,0}} ; // Bnk 0   
 int32 C1_BANK0_CHUNK0_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK0_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK0_LB3[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK1_LB0[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK1_LB1[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK1_LB2[2][2] = { {0,0},{0,0}} ;   
 int32 C1_BANK0_CHUNK1_LB3[2][2] = { {0,0},{0,0}} ;   
     
// --------- VARIABLES FOR D$ (CORE 0)     --------------   
   
 int32 Dcache_0_Col_Odd_Even_Check[16][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
 int32 Dcache_0_Row_Odd_Even_Check[16][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
   
// --------- VARIABLES FOR D$ (CORE 1)     --------------   
   
 int32 Dcache_1_Col_Odd_Even_Check[16][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
 int32 Dcache_1_Row_Odd_Even_Check[16][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
   
// --------- VARIABLES FOR I$ (CORE 0)     --------------   
   
 int32 Icache_0_Col_Odd_Even_Check[12][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
 int32 Icache_0_Row_Odd_Even_Check[12][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
   
// --------- VARIABLES FOR I$ (CORE 1)     --------------   
   
 int32 Icache_1_Col_Odd_Even_Check[12][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
 int32 Icache_1_Row_Odd_Even_Check[12][2] = {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};   
   
// --------- VARIABLES FOR 6 T512          --------------   
    
 int32 Odd_Column_TOP = 0;   
 int32 Odd_Column_BOT = 0;   
 int32 Even_Column_TOP = 0;   
 int32 Even_Column_BOT = 0;   
   
// ------------------------------------------------------   
   
void Clear_Variables(){   
   
     int32 id1;                                         // L3TAG   
     int32 id2;   
     Way0_Bank_67_L_Reg = 0;   
     Way0_Bank_67_R_Reg = 0;   
     Way0_Bank_45_L_Reg = 0;   
     Way0_Bank_45_R_Reg = 0;   
     Way0_Bank_23_L_Reg = 0;   
     Way0_Bank_23_R_Reg = 0;   
     Way0_Bank_01_L_Reg = 0;   
     Way0_Bank_01_R_Reg = 0;   
   
     Way1_Bank_67_L_Reg = 0;   
     Way1_Bank_67_R_Reg = 0;   
     Way1_Bank_45_L_Reg = 0;   
     Way1_Bank_45_R_Reg = 0;   
     Way1_Bank_23_L_Reg = 0;   
     Way1_Bank_23_R_Reg = 0;   
     Way1_Bank_01_L_Reg = 0;   
     Way1_Bank_01_R_Reg = 0;   
   
     Way2_Bank_01_L_Reg = 0;   
     Way2_Bank_01_R_Reg = 0;   
     Way2_Bank_23_L_Reg = 0;   
     Way2_Bank_23_R_Reg = 0;   
     Way2_Bank_45_L_Reg = 0;   
     Way2_Bank_45_R_Reg = 0;   
     Way2_Bank_67_L_Reg = 0;   
     Way2_Bank_67_R_Reg = 0;   
   
     Way3_Bank_01_L_Reg = 0;   
     Way3_Bank_01_R_Reg = 0;   
     Way3_Bank_23_L_Reg = 0;   
     Way3_Bank_23_R_Reg = 0;   
     Way3_Bank_45_L_Reg = 0;   
     Way3_Bank_45_R_Reg = 0;   
     Way3_Bank_67_R_Reg = 0;   
     Way3_Bank_67_L_Reg = 0;   
       
     for (id1 = 0 ; id1 < 128 ; id1++)    
       {   
          for (id2 = 0 ; id2 < 2 ; id2++)    
	    {   
  	       L3TAG_Col_Odd_Even_Check[id1][id2] = 0;   
 	    }	     
       }   
   
     BANK0_CHUNK0_CORE0 = 0;                             // L2DATA_0   
     BANK0_CHUNK1_CORE0 = 0;   
     BANK1_CHUNK0_CORE0 = 0;   
     BANK1_CHUNK1_CORE0 = 0;   
     BANK2_CHUNK0_CORE0 = 0;   
     BANK2_CHUNK1_CORE0 = 0;   
     BANK3_CHUNK0_CORE0 = 0;   
     BANK3_CHUNK1_CORE0 = 0;   
     BANK4_CHUNK0_CORE0 = 0;   
     BANK4_CHUNK1_CORE0 = 0;   
     BANK5_CHUNK0_CORE0 = 0;   
     BANK5_CHUNK1_CORE0 = 0;   
     BANK6_CHUNK0_CORE0 = 0;   
     BANK6_CHUNK1_CORE0 = 0;   
     BANK7_CHUNK0_CORE0 = 0;   
     BANK7_CHUNK1_CORE0 = 0;   
        
     int32 l2d01;   
     int32 l2d02;   
   
     for (l2d01 = 0 ; l2d01 < 2 ; l2d01++)                 
       {   
          for (l2d02 = 0 ; l2d02 < 2 ; l2d02++)    
	    {   
  	       C0_BANK0_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK0_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK0_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK1_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK1_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK1_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK2_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK2_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK2_CHUNK1_LB3[l2d01][l2d02] = 0;    
   
  	       C0_BANK3_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK3_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK3_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK4_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK4_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK4_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK5_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK5_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK5_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK6_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK6_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK6_CHUNK1_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK7_CHUNK0_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK0_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK0_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK0_LB3[l2d01][l2d02] = 0;   
   
  	       C0_BANK7_CHUNK1_LB0[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK1_LB1[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK1_LB2[l2d01][l2d02] = 0;   
  	       C0_BANK7_CHUNK1_LB3[l2d01][l2d02] = 0;   
 	    }	     
       }         
   
     BANK0_CHUNK0_CORE1 = 0;                              // L2DATA_1   
     BANK0_CHUNK1_CORE1 = 0;   
     BANK1_CHUNK0_CORE1 = 0;   
     BANK1_CHUNK1_CORE1 = 0;   
     BANK2_CHUNK0_CORE1 = 0;   
     BANK2_CHUNK1_CORE1 = 0;   
     BANK3_CHUNK0_CORE1 = 0;   
     BANK3_CHUNK1_CORE1 = 0;   
     BANK4_CHUNK0_CORE1 = 0;   
     BANK4_CHUNK1_CORE1 = 0;   
     BANK5_CHUNK0_CORE1 = 0;   
     BANK5_CHUNK1_CORE1 = 0;   
     BANK6_CHUNK0_CORE1 = 0;   
     BANK6_CHUNK1_CORE1 = 0;   
     BANK7_CHUNK0_CORE1 = 0;   
     BANK7_CHUNK1_CORE1 = 0;   
   
     int32 l2d03;   
     int32 l2d04;   
   
     for (l2d03 = 0 ; l2d03 < 2 ; l2d03++)                 
       {   
          for (l2d04 = 0 ; l2d04 < 2 ; l2d04++)    
	    {   
  	       C1_BANK0_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK0_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK0_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK1_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK1_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK1_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK2_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK2_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK2_CHUNK1_LB3[l2d03][l2d04] = 0;    
   
  	       C1_BANK3_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK3_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK3_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK4_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK4_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK4_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK5_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK5_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK5_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK6_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK6_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK6_CHUNK1_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK7_CHUNK0_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK0_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK0_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK0_LB3[l2d03][l2d04] = 0;   
   
  	       C1_BANK7_CHUNK1_LB0[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK1_LB1[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK1_LB2[l2d03][l2d04] = 0;   
  	       C1_BANK7_CHUNK1_LB3[l2d03][l2d04] = 0;   
 	    }	     
       }         
   
     int32 dca_1;                                          // DCACHE_0   
     int32 dca_2;   
   
     for (dca_1 = 0 ; dca_1 < 16 ; dca_1++)                 
       {   
          for (dca_2 = 0 ; dca_2 < 2 ; dca_2++)    
	    {   
  	       Dcache_0_Row_Odd_Even_Check[dca_1][dca_2] = 0;   
  	       Dcache_0_Col_Odd_Even_Check[dca_1][dca_2] = 0;   
 	    }	     
       }         
   
     int32 dca_01;                                          // DCACHE_1   
     int32 dca_02;   
   
     for (dca_01 = 0 ; dca_01 < 16 ; dca_01++)                 
       {   
          for (dca_02 = 0 ; dca_02 < 2 ; dca_02++)    
	    {   
  	       Dcache_1_Row_Odd_Even_Check[dca_01][dca_02] = 0;   
  	       Dcache_1_Col_Odd_Even_Check[dca_01][dca_02] = 0;   
 	    }	     
       }         
   
     int32 ica_1;                                          // ICACHE_0   
     int32 ica_2;   
   
     for (ica_1 = 0 ; ica_1 < 12 ; ica_1++)                 
       {   
          for (ica_2 = 0 ; ica_2 < 2 ; ica_2++)    
	    {   
  	       Icache_0_Row_Odd_Even_Check[ica_1][ica_2] = 0;   
  	       Icache_0_Col_Odd_Even_Check[ica_1][ica_2] = 0;   
 	    }	     
       }         
   
   
     int32 ica1;                                           // ICACHE_1   
     int32 ica2;   
   
     for (ica1 = 0 ; ica1 < 12 ; ica1++)                 
       {   
          for (ica2 = 0 ; ica2 < 2 ; ica2++)    
	    {   
  	       Icache_1_Row_Odd_Even_Check[ica1][ica2] = 0;   
  	       Icache_1_Col_Odd_Even_Check[ica1][ica2] = 0;   
 	    }	     
       }         
           
     Odd_Column_TOP = 0;                                    // T512   
     Even_Column_TOP = 0;   
     Odd_Column_BOT = 0;   
     Even_Column_BOT = 0;   
          
     Way0_row_Reg = 0;                                      // L2TAG   
     Way1_row_Reg = 0;   
     Way2_row_Reg = 0;   
     Way3_row_Reg = 0;   
        
     W3_L_01_Even = 0;   
     W3_L_23_Even = 0;   
     W3_L_45_Even = 0;   
     W3_L_67_Even = 0;   
     W3_R_01_Even = 0;   
     W3_R_23_Even = 0;   
     W3_R_45_Even = 0;   
     W3_R_67_Even = 0;   
   
     W2_L_01_Even = 0;   
     W2_L_23_Even = 0;   
     W2_L_45_Even = 0;   
     W2_L_67_Even = 0;   
     W2_R_01_Even = 0;   
     W2_R_23_Even = 0;   
     W2_R_45_Even = 0;   
     W2_R_67_Even = 0;   
   
     W1_L_01_Even = 0;   
     W1_L_23_Even = 0;   
     W1_L_45_Even = 0;   
     W1_L_67_Even = 0;   
     W1_R_01_Even = 0;   
     W1_R_23_Even = 0;   
     W1_R_45_Even = 0;   
     W1_R_67_Even = 0;   
   
     W0_L_01_Even = 0;   
     W0_L_23_Even = 0;   
     W0_L_45_Even = 0;   
     W0_L_67_Even = 0;   
     W0_R_01_Even = 0;   
     W0_R_23_Even = 0;   
     W0_R_45_Even = 0;   
     W0_R_67_Even = 0;   
    
     W3_L_01_Odd = 0;   
     W3_L_23_Odd = 0;   
     W3_L_45_Odd = 0;   
     W3_L_67_Odd = 0;   
     W3_R_01_Odd = 0;   
     W3_R_23_Odd = 0;   
     W3_R_45_Odd = 0;   
     W3_R_67_Odd = 0;   
   
     W2_L_01_Odd = 0;   
     W2_L_23_Odd = 0;   
     W2_L_45_Odd = 0;   
     W2_L_67_Odd = 0;   
     W2_R_01_Odd = 0;   
     W2_R_23_Odd = 0;   
     W2_R_45_Odd = 0;   
     W2_R_67_Odd = 0;   
   
     W1_L_01_Odd = 0;   
     W1_L_23_Odd = 0;   
     W1_L_45_Odd = 0;   
     W1_L_67_Odd = 0;   
     W1_R_01_Odd = 0;   
     W1_R_23_Odd = 0;   
     W1_R_45_Odd = 0;   
     W1_R_67_Odd = 0;   
   
     W0_L_01_Odd = 0;   
     W0_L_23_Odd = 0;   
     W0_L_45_Odd = 0;   
     W0_L_67_Odd = 0;   
     W0_R_01_Odd = 0;   
     W0_R_23_Odd = 0;   
     W0_R_45_Odd = 0;   
     W0_R_67_Odd = 0;   
    
}   
   
//------------------------------------------------------------------------------   
int SolChkAssign::Execute( void )   
{   
   
    double start_time =ev_GetTime();   
       
    if(EVt_PARAM_CHECK_ON){   
       if(Caches_Blockid == TR_NO_INT) {   
             EVm_error("Caches_Blockid is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);   
             return((tm_rslt)PARAM_FAIL);    
       }   
       if((Caches_Blockid < 28 ) && (Target_BitmapName == NULL)){   
             EVm_error("Target_BitmapName is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);   
             return((tm_rslt)PARAM_FAIL);    
       }   
    }   
	   
    int32 Blockid;   
    Blockid=Caches_Blockid;    
	   
    int32 BId;                                                // BId = Bitmapid   
    int32 soln=0;                                             // Declared for each solution from Redundancy   
    int32 solnvalue = 0;   
 	   	   
    int32 NumSolns = 0;    
    int32 Numcols  = 0;    
    int32 Numrows  = 0;    
    int32 NumXslice = 0;    
    int32 NumYslice = 0;    
    int32 NumofSlices = 0;    
    int32 NumofRepRow = 0;   
    int32 NumofRepCol = 0;   
 	   
    EV_RedunSolType solntype;   
    extern evS_RedundancyContainer RedundancyInfo;    
    EV_RepResult result = EV_Error;   
   
    // Get the Bitmap ID from the Bitmap Container, and use it to index the right solutions    
    //   
     EV_BitMapContainer *BMC = (EV_BitMapContainer *) Target_BitmapName;   
   
    BId = BMC -> MemoryId ();       
    evS_VMRedContArray &RDC = RedundancyInfo[BId];   
    evS_VMRedContSite &SiteRedunInfo = RDC[0];    // Assume Site 1 all the time       
         
    NumSolns = SiteRedunInfo.Largest_assigned();  // Return number of solution   
    Numcols  = SiteRedunInfo.GetRow();            // Return SliceRowDim   
    Numrows  = SiteRedunInfo.GetCol();            // Return SliceColDim   
    NumXslice= SiteRedunInfo.Getnumxslices();     // Return NumXSlices   
    NumYslice= SiteRedunInfo.Getnumyslices();     // Return NumYSlices   
    NumofSlices = SiteRedunInfo.GetNumSlices();   // Return NumSlices   
    NumofRepRow = SiteRedunInfo.GetRepRow();      // Return RepRowsPerSlice   
    NumofRepCol = SiteRedunInfo.GetRepCol();      // Return RepColsPerSlice   
       
   // printf ("NumofRepRow = %d \n", NumofRepRow);   
   // printf ("NumofRepCol = %d \n", NumofRepCol);   
       
    result = SiteRedunInfo.GetResult();           // Return verdict of Repairable / Nominal / Bad   
   
    printf("****************************************************\n");   
    printf("Solution Check called = %s\n",BMC -> GetFullName ());   
    printf("****************************************************\n");   
		   
    if (result == EV_Repairable){   
   
      if (DEBUG) printf (" \n BID = %d \t Numsolns = %d \n", BId, NumSolns);   
         
      Clear_Variables();     // Hai added Dec 16   
         
      for (soln = 0 ; soln< NumSolns ; soln++) {	     
   
          SiteRedunInfo.GetSoln(soln,solntype,solnvalue);   
	  printf("\n SolChkAssign.cxx: Solution[%d] = %d  \n",soln,solnvalue);    
		   
	  switch(Blockid) {   
	    //######################################################################################################################   
	    //######################################################################################################################   
 	    //######################################################################################################################   
 	    //                  					L3TAG   
	    //######################################################################################################################   
	    //######################################################################################################################   
	    //######################################################################################################################   
   
  	   case 15:   
               if (solntype==EVM_RowSoln)     
	        {   
 	        int32 L3Tag_Way = 0;   
                int32 L3Tag_LR = 0;                       
                int32 L3Tag_TB = 0;                       
	        int32 L3Tag_RowCol_Sel = 0;                    
	        int32 L3Tag_Bank_Temp = 0;                     
                int32 L3Tag_Bank = 0;    
                int32 L3Tag_Col_Array_Sel = 0;    
	        int32 L3Tag_Row_Large_Block_Temp = 0;    	   
	        int32 L3Tag_Row_Large_Block = 0;     
	        int32 L3Tag_Row_Sub_Block_Temp = 0;    	   
	        int32 L3Tag_Row_Sub_Block = 0;    	   
                int32 L3Tag_Bank_LR = 0;    
                int32 L3Tag_Bank_LR_Temp = 0;                       
                int32 L3Tag_Bank_TB = 0;                       
                int32 L3Tag_Row_Temp = 0;                      
                int32 L3Tag_Row = 0;                           
                int32 L3Tag_Reg_Addr = 0;    
	        int32 Bit_16_15 = 0;   
	        int32 Bit_11 = 0;   
	        int32 Max_Row_Reg = 8;   
//	        int32 bank_switch;   
                int32 L3Tag_Col_SubArray_LR = 0;      
                int32 L3Tag_Col_SubArray_LR_Temp = 0;        
                int32 L3Tag_Def_Col = 0;        
                int32 L3Tag_4_Col_Replace_Sel = 0;        
                int32 L3Tag_Even_Odd_Col_Sel = 0;    
                int32 L3Tag_Even_Odd_Col_Sel_Temp = 0;    
                int32 L3Tag_Col_index = 0;        
	        int32 L3TagDEB = 1;   
	        int32 value = -1 ;     	     
	        
//	        int32 Max_Reg_Flag;   
	        int32 L3TAG_Max_Reg_Count = 9;   
   
		//###########################################################   
		//                  L3Tag Equations    
		//###########################################################   
		   
		L3Tag_LR = ( (solnvalue % 2048)/ 1024 );			// 1 = Right  &  0 = Left   
		L3Tag_TB = ( solnvalue / 16383 );				// 1 = Bottom  &  0 = Top   
		L3Tag_Row_Large_Block_Temp =  ( solnvalue / 8192 ); 	// 0 or 1   
		L3Tag_Row_Sub_Block_Temp =  ( (solnvalue % 8192)/ 2048 );	// 0 to 3   
		L3Tag_Bank_Temp =  ( (solnvalue % 1024)/ 256 );		// 0 to 3   
		   
		//###########################################################   
		//            		L3Tag Way   
		//###########################################################   
		   
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 0 ;}   
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 1 ;}   
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 2 ;}   
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 3 ;}   
		Bit_16_15 = L3Tag_Way;   
		   
		//###########################################################   
		//                  L3Tag Row Large Sub Block    
		//###########################################################   
		if ( L3Tag_Row_Large_Block_Temp == 0 ){ L3Tag_Row_Large_Block = 0 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 1 ){ L3Tag_Row_Large_Block = 1 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 2 ){ L3Tag_Row_Large_Block = 1 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 3 ){ L3Tag_Row_Large_Block = 0 ;}   
		   
		Bit_11 = L3Tag_Row_Large_Block;   
		   
		//###########################################################   
		//                  L3Tag Bank    
		//###########################################################   
		if ( L3Tag_LR == 0 ) {   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ;}   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ;}}   
		   
		if ( L3Tag_LR == 1 ) {   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ;}   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ;}}   
				   
		//###########################################################   
		//                  L3Tag Left or Right of Bank    
		//###########################################################   
		L3Tag_Bank_LR_Temp = ( (solnvalue % 256)/ 128 );   
		   
		   
		   
		if ( L3Tag_Way == 0 ) {   
		   
			if (( L3Tag_Bank == 6 ) || ( L3Tag_Bank == 7 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way0_Bank_67_L_Reg++;   
					if ( Way0_Bank_67_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way0_Bank_67_R_Reg++;   
					if ( Way0_Bank_67_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			if (( L3Tag_Bank == 4 ) || (  L3Tag_Bank == 5 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way0_Bank_45_L_Reg++;   
					if ( Way0_Bank_45_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way0_Bank_45_R_Reg++;   
					if ( Way0_Bank_45_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 2 ) || (  L3Tag_Bank == 3 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way0_Bank_23_L_Reg++;   
					if ( Way0_Bank_23_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way0_Bank_23_R_Reg++;   
					if ( Way0_Bank_23_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 0 ) || (  L3Tag_Bank == 1 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way0_Bank_01_L_Reg++;   
					if ( Way0_Bank_01_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way0_Bank_01_R_Reg++;   
					if ( Way0_Bank_01_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
		}   
		   
		if ( L3Tag_Way == 1 )    
		{   
			if (( L3Tag_Bank == 6 ) || (  L3Tag_Bank == 7 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way1_Bank_67_L_Reg++;   
					if ( Way1_Bank_67_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way1_Bank_67_R_Reg++;   
					if ( Way1_Bank_67_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			if (( L3Tag_Bank == 4 ) || (  L3Tag_Bank == 5 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way1_Bank_45_L_Reg++;   
					if ( Way1_Bank_45_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way1_Bank_45_R_Reg++;   
					if ( Way1_Bank_45_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 2 ) || (  L3Tag_Bank == 3 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way1_Bank_23_L_Reg++;   
					if ( Way1_Bank_23_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way1_Bank_23_R_Reg++;   
					if ( Way1_Bank_23_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 0 ) || (  L3Tag_Bank == 1 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way1_Bank_01_L_Reg++;   
					if ( Way1_Bank_01_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way1_Bank_01_R_Reg++;   
					if ( Way1_Bank_01_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
		}   
		if ( L3Tag_Way == 2 )    
		{   
			if (( L3Tag_Bank == 6 ) || (  L3Tag_Bank == 7 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way2_Bank_67_L_Reg++;   
					if ( Way2_Bank_67_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way2_Bank_67_R_Reg++;   
					if ( Way2_Bank_67_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			if (( L3Tag_Bank == 4 ) || (  L3Tag_Bank == 5 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way2_Bank_45_L_Reg++;   
					if ( Way2_Bank_45_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way2_Bank_45_R_Reg++;   
					if ( Way2_Bank_45_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 2 ) || (  L3Tag_Bank == 3 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way2_Bank_23_L_Reg++;   
					if ( Way2_Bank_23_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way2_Bank_23_R_Reg++;   
					if ( Way2_Bank_23_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 0 ) || (  L3Tag_Bank == 1 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way2_Bank_01_L_Reg++;   
					if ( Way2_Bank_01_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way2_Bank_01_R_Reg++;   
					if ( Way2_Bank_01_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
		   
		}   
		if ( L3Tag_Way == 3 )    
		{   
			if (( L3Tag_Bank == 6 ) || (  L3Tag_Bank == 7 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way3_Bank_67_L_Reg++;   
					if ( Way3_Bank_67_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way3_Bank_67_R_Reg++;   
					if ( Way3_Bank_67_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			if (( L3Tag_Bank == 4 ) || (  L3Tag_Bank == 5 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way3_Bank_45_L_Reg++;   
					if ( Way3_Bank_45_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way3_Bank_45_R_Reg++;   
					if ( Way3_Bank_45_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 2 ) || (  L3Tag_Bank == 3 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way3_Bank_23_L_Reg++;   
					if ( Way3_Bank_23_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way3_Bank_23_R_Reg++;   
					if ( Way3_Bank_23_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
			   
			if (( L3Tag_Bank == 0 ) || (  L3Tag_Bank == 1 ))   
			{   
				if ( L3Tag_Bank_LR_Temp == 0)    
				{   
				   
					Way3_Bank_01_L_Reg++;   
					if ( Way3_Bank_01_L_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
				if ( L3Tag_Bank_LR_Temp == 1)    
				{   
				   
					Way3_Bank_01_R_Reg++;   
					if ( Way3_Bank_01_R_Reg == L3TAG_Max_Reg_Count ) { printf("\n ##################### Exiting... Row Reg Max Count Reached : %d (NOT REPAIRABLE) ##################\n",L3TAG_Max_Reg_Count-1); Clear_Variables(); return ((int) 2);}   
				}   
			}   
		}   
		   
		   
		              // printf("L3Tag_LR :%d	L3Tag_TB :%d	L3Tag_Way :%d L3Tag_Row_Large_Block_Temp :%d	L3Tag_Row_Sub_Block_Temp :%d	L3Tag_Bank_Temp :%d\n\n", L3Tag_LR,L3Tag_TB,L3Tag_Way,L3Tag_Row_Large_Block_Temp,L3Tag_Row_Sub_Block_Temp, L3Tag_Bank_Temp);          
   
	       } //## End of solntype Row##   
	          
	          
              if (solntype==EVM_ColSoln)     
	        {   
	         //######################################################################################################################   
                 //                  					L3TAG   
	         //######################################################################################################################	        
	        int32 L3Tag_Way = 0;   
                int32 L3Tag_LR = 0;                       
                int32 L3Tag_TB = 0;                       
	        int32 L3Tag_RowCol_Sel = 0;                    
	        int32 L3Tag_Bank_Temp = 0;                     
                int32 L3Tag_Bank = 0;    
                int32 L3Tag_Col_Array_Sel = 0;    
	        int32 L3Tag_Row_Large_Block_Temp = 0;    	   
	        int32 L3Tag_Row_Large_Block = 0;     
	        int32 L3Tag_Row_Sub_Block_Temp = 0;    	   
	        int32 L3Tag_Row_Sub_Block = 0;    	   
                int32 L3Tag_Bank_LR = 0;    
                int32 L3Tag_Bank_LR_Temp = 0;                       
                int32 L3Tag_Bank_TB = 0;                       
                int32 L3Tag_Row_Temp = 0;                      
                int32 L3Tag_Row = 0;                           
                int32 L3Tag_Reg_Addr = 0;    
	        int32 Bit_19_18_7 = 0;   
	        int32 Bit_17 = 0;   
	        int32 Bit_16_15 = 0;   
	        int32 Bit_14_13_12 = 0;   
	        int32 Bit_11 = 0;   
	        int32 Bit_10_9 = 0;   
	        int32 Bit_6_to_0 = 0;   
	        int32 Bit_14_13;   
	        int32 Bit_12;   
	        int32 Max_Row_Reg = 8;   
//	        int32 bank_switch;   
	        int32 Bit_19_18 = 0;   
	        int32 Bit_7 = 0;   
                int32 L3Tag_Col_SubArray_LR = 0;      
                int32 L3Tag_Col_SubArray_LR_Temp = 0;        
                int32 L3Tag_Def_Col = 0;        
                int32 L3Tag_4_Col_Replace_Sel = 0;        
                int32 L3Tag_Even_Odd_Col_Sel = 0;    
                int32 L3Tag_Even_Odd_Col_Sel_Temp = 0;    
                int32 L3Tag_Col_index = 0;        
	        int32 L3TagDEB = 1;   
   	        double result2 = 0;   
//   	        double result1;   
	        int32 value = -1 ;     	     
//	        int32 Col_Reg_Index;   
//	        int32 Odd_Even_Index;   
   
                //###########################################################   
		//                   Column Address Repair Table Array   
		//###########################################################   
	        int col_addr[4][52] =   
	     			   {{ 8,7,6,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,6,7,8},   
	     			    { 11,10,9,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,9,10,11},   
	     			    { 14,13,12,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,12,13,14},   
	     			    { 5,4,3,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,3,4,5}};   
					   
		//###########################################################   
		//                  L3Tag Row/Col Selector    
		//###########################################################   
		   
		L3Tag_RowCol_Sel = 1;		//Row = 0 & Col = 1   
		       
		Bit_17 = L3Tag_RowCol_Sel;   
		       
		//###########################################################   
		//                  L3Tag Equations    
		//###########################################################   
		   
		L3Tag_LR = ( (solnvalue % 6656)/ 3328 );			// 1 = Right  &  0 = Left   
		L3Tag_TB = ( solnvalue / 53248 );				// 1 = Bottom  &  0 = Top   
		L3Tag_Row_Large_Block_Temp =  ( solnvalue / 26624 ); 	// 0 or 1   
		L3Tag_Row_Sub_Block_Temp =  ( (solnvalue % 26624)/ 6656 );	// 0 to 3   
		L3Tag_Bank_Temp =  ( (solnvalue % 3328)/ 832 );		// 0 to 3   
		   
		//###########################################################   
		//            		L3Tag Way   
		//###########################################################   
		   
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 0 ;}   
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 1 ;}   
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 2 ;}   
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 3 ;}   
                // printf("L3Tag_LR :%d	L3Tag_TB :%d	L3Tag_Way :%d L3Tag_Row_Large_Block_Temp :%d	L3Tag_Row_Sub_Block_Temp :%d	L3Tag_Bank_Temp :%d\n\n", L3Tag_LR,L3Tag_TB,L3Tag_Way,L3Tag_Row_Large_Block_Temp,L3Tag_Row_Sub_Block_Temp, L3Tag_Bank_Temp);          
		Bit_16_15 = L3Tag_Way;   
		   
		//###########################################################   
		//                  L3Tag Row Large Sub Block    
		//###########################################################   
		if ( L3Tag_Row_Large_Block_Temp == 0 ){ L3Tag_Row_Large_Block = 0 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 1 ){ L3Tag_Row_Large_Block = 1 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 2 ){ L3Tag_Row_Large_Block = 1 ;}   
		if ( L3Tag_Row_Large_Block_Temp == 3 ){ L3Tag_Row_Large_Block = 0 ;}   
		   
		Bit_11 = L3Tag_Row_Large_Block;   
		   
		//###########################################################   
		//                  L3Tag Bank    
		//###########################################################   
		if ( L3Tag_LR == 0 ) {   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}}   
		   
		if ( L3Tag_LR == 1 ) {   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}   
		if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}   
		if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}   
		if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}   
		if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}}   
		   
		Bit_14_13 = L3Tag_Col_Array_Sel;   
		   
		//###########################################################   
		//                  L3Tag Left or Right of Bank    
		//###########################################################   
		L3Tag_Bank_LR_Temp = ( (solnvalue % 832)/ 416 );   
		if ( L3Tag_LR == 1 ) {   
		L3Tag_Bank_LR = 1 - L3Tag_Bank_LR_Temp;			   
		}   
		if ( L3Tag_LR == 0 ) {   
		L3Tag_Bank_LR = L3Tag_Bank_LR_Temp;			   
		}   
		   
		Bit_12 = L3Tag_Bank_LR;   
		   
		//###########################################################   
		//                  L3Tag Row Sub Block    
		//###########################################################   
		   
		L3Tag_Row_Sub_Block_Temp =  ( (solnvalue % 26624)/ 6656 );	// 0 to 3   
		   
		if (L3Tag_TB == 0 ) {   
			if (L3Tag_Row_Large_Block == 0 ){   
        			switch(L3Tag_Row_Sub_Block_Temp) {   
	   				case 0:   L3Tag_Row_Sub_Block = 3;   
	             			break;   
	   				case 1:   L3Tag_Row_Sub_Block = 2;   
	             			break;   
	   				case 2:   L3Tag_Row_Sub_Block = 1;   
	             			break;   
	   				case 3:   L3Tag_Row_Sub_Block = 0;   
	             			break;   
					default:  printf("\nWarning: No Row Sub Block....");   
                     			return ((int32) 7);   
        							}   
							}		   
			if (L3Tag_Row_Large_Block == 1 ){   
        			switch(L3Tag_Row_Sub_Block_Temp) {   
	   				case 0:   L3Tag_Row_Sub_Block = 0;   
	             			break;   
	   				case 1:   L3Tag_Row_Sub_Block = 1;   
	             			break;   
	   				case 2:   L3Tag_Row_Sub_Block = 2;   
	             			break;   
	   				case 3:   L3Tag_Row_Sub_Block = 3;   
	             			break;   
					default:  printf("\nWarning: No Row Sub Block....");   
                     			return ((int32) 7);   
        							}   
							}		   
				} // L3Tag Top/Bottom		   
		if (L3Tag_TB == 1 ) {   
			if (L3Tag_Row_Large_Block == 1 ){   
        			switch(L3Tag_Row_Sub_Block_Temp) {   
	   				case 0:   L3Tag_Row_Sub_Block = 3;   
	             			break;   
	   				case 1:   L3Tag_Row_Sub_Block = 2;   
	             			break;   
	   				case 2:   L3Tag_Row_Sub_Block = 1;   
	             			break;   
	   				case 3:   L3Tag_Row_Sub_Block = 0;   
	             			break;   
					default:  printf("\nWarning: No Row Sub Block....");   
                     			return ((int32) 7);   
        							} // Row Sub Block   
							} // Row Large Block   
			if (L3Tag_Row_Large_Block == 0 ){   
        			switch(L3Tag_Row_Sub_Block_Temp) {   
	   				case 0:   L3Tag_Row_Sub_Block = 0;   
	             			break;   
	   				case 1:   L3Tag_Row_Sub_Block = 1;   
	             			break;   
	   				case 2:   L3Tag_Row_Sub_Block = 2;   
	             			break;   
	   				case 3:   L3Tag_Row_Sub_Block = 3;   
	             			break;   
					default:  printf("\nWarning: No Row Sub Block....");   
                     			return ((int32) 7);   
        							} // Row Sub Block   
							} // Row Large Block   
				} // L3Tag Top/Bottom	   
		   
		Bit_10_9 = L3Tag_Row_Sub_Block ;   
		   
		//###########################################################   
		//                  L3Tag Defective Col Address    
		//###########################################################   
		L3Tag_Col_index = ( (solnvalue % 416)/ 8 );			// 1 = Right  &  0 = Left   
		L3Tag_Def_Col = col_addr[ L3Tag_Way ][ L3Tag_Col_index ] ;   
		Bit_6_to_0 = L3Tag_Def_Col ;   
		L3Tag_4_Col_Replace_Sel = 0;   
		Bit_7 = L3Tag_4_Col_Replace_Sel;   
		   
		//###########################################################   
		//                  L3Tag Col Right or Left Sub Array   
		//###########################################################   
		   
		L3Tag_Col_SubArray_LR_Temp = ( (solnvalue % 416)/ 208 );   
		if ( L3Tag_LR == 1 ) { L3Tag_Col_SubArray_LR = 1- L3Tag_Col_SubArray_LR_Temp ; }   
		   else  { L3Tag_Col_SubArray_LR = L3Tag_Col_SubArray_LR_Temp ; }   
		   
		//###########################################################   
		//                  L3Tag Col Odd or Even Col Selector   
		//###########################################################   
		L3Tag_Even_Odd_Col_Sel_Temp = ( solnvalue % 2 );   
		if(  ( L3Tag_Col_SubArray_LR_Temp == 0 ) ){ L3Tag_Even_Odd_Col_Sel = 1 - L3Tag_Even_Odd_Col_Sel_Temp ; }   
		else { L3Tag_Even_Odd_Col_Sel = L3Tag_Even_Odd_Col_Sel_Temp ; }   
		   
		   
		   
		if ( solnvalue <= 26623 )   
		{   
		Col_Reg_Index =  ( ( solnvalue % 6656 )/ 208 ) + 0;   
		Odd_Even_Index = L3Tag_Even_Odd_Col_Sel;   
		if ( (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][0] == 1) &&  (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][1] == 1)  )   {   
 		 printf("########### Cannot Repair More Than 2  Columns  (NOT REPAIRABLE) ##########....\n\n");    
 		 Clear_Variables();    
		 return ((int) 2);   
		 }   
		if ( L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] == 1 )  {   
 		 printf("########## Cannot Repair 2 Even or 2 Odd Columns (NOT REPAIRABLE) ##########....\n\n");    
		 Clear_Variables();   
 		 return ((int) 2);   
		 }   
		L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] = 1 ;   
		}   
		   
		if ( ( solnvalue >= 26624 ) && ( solnvalue <= 53247 ) )   
		{   
		   
		Col_Reg_Index =  ( ( solnvalue % 6656 )/ 208 ) + 32;   
		Odd_Even_Index = L3Tag_Even_Odd_Col_Sel;   
		if ( (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][0] == 1) &&  (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][1] == 1)  )   {   
 		 printf("########### Cannot Repair More Than 2  Columns  (NOT REPAIRABLE) ##########....\n\n");    
 		 Clear_Variables();    
		 return ((int) 2);   
		 }   
		if ( L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] == 1 )  {   
 		 printf("########## Cannot Repair 2 Even or 2 Odd Columns (NOT REPAIRABLE) ##########....\n\n");    
		 Clear_Variables();   
 		 return ((int) 2);   
		 }   
		L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] = 1 ;   
		}   
		if (( solnvalue >= 53248 ) && ( solnvalue <= 79871 ))    
		{   
		   
		Col_Reg_Index =  ( ( solnvalue % 6656 )/ 208 ) + 64;   
		Odd_Even_Index = L3Tag_Even_Odd_Col_Sel;   
		if ( (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][0] == 1) &&  (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][1] == 1)  )   {   
 		 printf("########### Cannot Repair More Than 2  Columns  (NOT REPAIRABLE) ##########....\n\n");    
 		 Clear_Variables();    
		 return ((int) 2);   
		 }   
		if ( L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] == 1 )  {   
 		 printf("########## Cannot Repair 2 Even or 2 Odd Columns (NOT REPAIRABLE) ##########....\n\n");    
		 Clear_Variables();   
 		 return ((int) 2);   
		 }   
		L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] = 1 ;   
		}   
		if (( solnvalue >= 79872 ) && ( solnvalue <= 106495 ))    
		{   
		Col_Reg_Index =  ( ( solnvalue % 6656 )/ 208 ) + 96;   
		Odd_Even_Index = L3Tag_Even_Odd_Col_Sel;   
		if ( (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][0] == 1) &&  (L3TAG_Col_Odd_Even_Check[Col_Reg_Index][1] == 1)  )   {   
 		 printf("########### Cannot Repair More Than 2  Columns  (NOT REPAIRABLE) ##########....\n\n");    
 		 Clear_Variables();    
		 return ((int) 2);   
		 }   
		if ( L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] == 1 )  {   
 		 printf("########## Cannot Repair 2 Even or 2 Odd Columns (NOT REPAIRABLE) ##########....\n\n");    
		 Clear_Variables();   
 		 return ((int) 2);   
		 }   
		L3TAG_Col_Odd_Even_Check[Col_Reg_Index][Odd_Even_Index] = 1 ;   
		}   
		   
	          
	       } //## End of solntype Col##   
	  	break; //## End of L3Tag Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					L2Tag Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 12:   
   
     
                if (solntype==EVM_RowSoln)     
	        {   
  	            int32 Way3_or_2 = 0;   
 	            int32 Way0_or_1 = 0;   
		   
 	            int32 Way32_L = 0;   
 	            int32 Way32_R = 0;   
 	            int32 Way01_L = 0;   
 	            int32 Way01_R = 0;   
		   
                    int32 subary_01 = 0;   
                    int32 subary_23 = 0;   
                    int32 subary_45 = 0;   
                    int32 subary_67 = 0;   
		   
                    int32 Way3_LFT = 0;   
                    int32 Way3_RGT = 0;   
                    int32 Way2_LFT = 0;   
                    int32 Way2_RGT = 0;   
                    int32 Way1_LFT = 0;   
                    int32 Way1_RGT = 0;   
                    int32 Way0_LFT = 0;   
                    int32 Way0_RGT = 0;   
   
                    int32 Way3_Even = 0;   
                    int32 Way3_Odd  = 0;   
                    int32 Way2_Even = 0;   
                    int32 Way2_Odd  = 0;   
                    int32 Way1_Even = 0;   
                    int32 Way1_Odd  = 0;   
                    int32 Way0_Even = 0;   
                    int32 Way0_Odd  = 0;   
 		   
		    if (solnvalue < 0 && solnvalue > 4095) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
		    if (((solnvalue / 256) % 2) == 0)  {   
		           Way3_or_2 = 1;                                           // way 3 or 2   
		           Way0_or_1 = 0;   
 		           if (((solnvalue / 128) % 2) == 0)  {    
		                  Way32_L = 1;                                      // way 3   
		                  Way32_R = 0;   
		                  Way01_L = 0;   
		                  Way01_R = 0;   
 	                   }   
 		           if (((solnvalue / 128) % 2) >  0)  {    
		                  Way32_L = 0;   
		                  Way32_R = 1;                                      // way 2   
		                  Way01_L = 0;   
		                  Way01_R = 0;   
 	                   }   
		    }   
		       
			      
		    if (((solnvalue / 256) % 2) >  0)  {   
		           Way3_or_2 = 0;   
		           Way0_or_1 = 1;                                           // way 0 or 1   
 		           if (((solnvalue / 128) % 2) == 0)  {   
		                  Way32_L = 0;   
		                  Way32_R = 0;   
		                  Way01_L = 1;                                      // way 0   
		                  Way01_R = 0;   
 	                   }   
 		           if (((solnvalue / 128) % 2) >  0)  {   
		                  Way32_L = 0;   
		                  Way32_R = 0;   
		                  Way01_L = 0;   
		                  Way01_R = 1;                                      // way 1   
 	                   }   
		    }   
		       
		    if ((Way3_or_2 == 1) && (Way0_or_1 == 0)  && (Way32_L == 1) && (Way32_R == 0))        Way3_row_Reg++;                // Way 3   
		    if ((Way3_or_2 == 1) && (Way0_or_1 == 0)  && (Way32_L == 0) && (Way32_R == 1))        Way2_row_Reg++;                // Way 2   
		       
		    if ((Way3_or_2 == 0) && (Way0_or_1 == 1)  && (Way01_L == 1) && (Way01_R == 0))        Way0_row_Reg++;                // Way 0   
		    if ((Way3_or_2 == 0) && (Way0_or_1 == 1)  && (Way01_L == 0) && (Way01_R == 1))        Way1_row_Reg++;                // Way 1   
		       
		    if (Way3_row_Reg > 8 ) {   
 		          printf("########### More than 8 defected rows in WAY3 (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Way2_row_Reg > 8 ) {   
 		          printf("########### More than 8 defected rows in WAY2 (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Way0_row_Reg > 8 ) {   
 		          printf("########### More than 8 defected rows in WAY0 (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Way1_row_Reg > 8 ) {   
 		          printf("########### More than 8 defected rows in WAY1 (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
    
 		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
  	            int32 Way3_or_2 = 0;   
 	            int32 Way0_or_1 = 0;   
		   
 	            int32 Way32_L = 0;   
 	            int32 Way32_R = 0;   
 	            int32 Way01_L = 0;   
 	            int32 Way01_R = 0;   
		   
                    int32 subary_01 = 0;   
                    int32 subary_23 = 0;   
                    int32 subary_45 = 0;   
                    int32 subary_67 = 0;   
		   
                    int32 Way3_LFT = 0;   
                    int32 Way3_RGT = 0;   
                    int32 Way2_LFT = 0;   
                    int32 Way2_RGT = 0;   
                    int32 Way1_LFT = 0;   
                    int32 Way1_RGT = 0;   
                    int32 Way0_LFT = 0;   
                    int32 Way0_RGT = 0;   
   
                    int32 Way3_Even = 0;   
                    int32 Way3_Odd  = 0;   
                    int32 Way2_Even = 0;   
                    int32 Way2_Odd  = 0;   
                    int32 Way1_Even = 0;   
                    int32 Way1_Odd  = 0;   
                    int32 Way0_Even = 0;   
                    int32 Way0_Odd  = 0;   
    
//printf("##################### solnvalue = %d \n\n",solnvalue);    
    
		    if (solnvalue < 0 && solnvalue > 7679) {   
 		          printf("########### Column Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		       
		    // For WAY 3 and 2   
		    if (((solnvalue / 480) % 2) == 0)  {   
		           Way3_or_2 = 1;                                           // way 3 or 2   
		           Way0_or_1 = 0;   
 		           if (((solnvalue / 240) % 2) == 0)  {    
		                  Way32_L = 1;                                      // way 3   
		                  Way32_R = 0;   
		                  Way01_L = 0;   
		                  Way01_R = 0;   
 		                 if (((solnvalue / 120) % 2) == 0) {   
				         Way3_LFT = 1;                              // left  of way 3   
				         Way3_RGT = 0;                              // right of way 3   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way3_Even = 0;                         
				               Way3_Odd  = 1;                       // odd col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way3_Even = 1;                       // even col   
				               Way3_Odd  = 0;                          
 					 }					    
                                   }    
 		                 if (((solnvalue / 120) % 2) >  0) {   
				         Way3_LFT = 0;                              // left  of way 3   
				         Way3_RGT = 1;                              // right of way 3   
 					 if (((solnvalue % 120) % 2) == 0) {   
				               Way3_Even = 1;                         
				               Way3_Odd  = 0;                       // even col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way3_Even = 0;                       // odd col   
				               Way3_Odd  = 1;                          
 					 }					    
                                  }    
   
// printf("##########3########## Way3_or_2 = %d \n",Way3_or_2);    
// printf("##########3########## Way0_or_1 = %d \n",Way0_or_1);    
// printf("##########3########## Way32_L = %d \n",Way32_L);    
// printf("##########3########## Way32_R = %d \n",Way32_R);    
// printf("##########3########## Way01_L = %d \n",Way01_L);    
// printf("##########3########## Way01_R = %d \n",Way01_R);    
// printf("##########3########## Way3_LFT = %d \n",Way3_LFT);    
// printf("##########3########## Way3_RGT = %d \n",Way3_RGT);    
// printf("##########3########## Way3_Even = %d \n",Way3_Even);    
// printf("##########3########## Way3_Odd = %d \n",Way3_Odd);    
   
    
   	                   }   
 		           if (((solnvalue / 240) % 2) >  0)  {    
		                  Way32_L = 0;   
		                  Way32_R = 1;                                      // way 2   
		                  Way01_L = 0;   
		                  Way01_R = 0;   
 		                 if (((solnvalue / 120) % 2) == 0) {   
				         Way2_LFT = 1;                              // left  of way 2   
				         Way2_RGT = 0;                              // right of way 2   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way2_Even = 0;                         
				               Way2_Odd  = 1;                       // odd col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way2_Even = 1;                       // even col   
				               Way2_Odd  = 0;                          
 					 }					    
                                  }    
 		                 if (((solnvalue / 120) % 2) >  0) {   
				         Way2_LFT = 0;                              // left  of way 2   
				         Way2_RGT = 1;                              // right of way 2   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way2_Even = 1;                         
				               Way2_Odd  = 0;                       // even col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way2_Even = 0;                       // odd col   
				               Way2_Odd  = 1;                          
 					 }					    
                                   }    
   
// printf("##########3########## Way3_or_2 = %d \n",Way3_or_2);    
// printf("##########3########## Way0_or_1 = %d \n",Way0_or_1);    
// printf("##########3########## Way32_L = %d \n",Way32_L);    
// printf("##########3########## Way32_R = %d \n",Way32_R);    
// printf("##########3########## Way01_L = %d \n",Way01_L);    
// printf("##########3########## Way01_R = %d \n",Way01_R);    
// printf("##########3########## Way2_LFT = %d \n",Way2_LFT);    
// printf("##########3########## Way2_RGT = %d \n",Way2_RGT);    
// printf("##########3########## Way2_Even = %d \n",Way2_Even);    
// printf("##########3########## Way2_Odd = %d \n",Way2_Odd);    
    
    	                   }   
 		           if ((solnvalue / 1920) ==  0)  {   
			          subary_01 = 1;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  1)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 1;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  2)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 1;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  3)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 1;                                   // subarray 6 - 7   
			   }   
   
// printf("##########32######### subary_01 = %d \n",subary_01);    
// printf("##########32######### subary_23 = %d \n",subary_23);    
// printf("##########32######### subary_45 = %d \n",subary_45);    
// printf("##########32######### subary_67 = %d \n",subary_67);    
   
                          //--------------------------- WAY 3 (left side) ----------------------------------------------------------------------------			     
                           if (((Way3_or_2 == 1) && (Way0_or_1 == 0)) && ((Way32_L == 1) && (Way32_R == 0)) && ((Way3_LFT == 1) && (Way3_RGT == 0))) {   
// printf("########## I am in the WAY3 left side \n");    
 			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_L_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_L_01_Odd++;   
  			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_L_23_Even++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_L_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_L_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_L_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_L_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_L_67_Odd++;   
  			  }   
                          //--------------------------- WAY 3 (right side) ----------------------------------------------------------------------------			     
                          if (((Way3_or_2 == 1) && (Way0_or_1 == 0)) && ((Way32_L == 1) && (Way32_R == 0)) && ((Way3_LFT == 0) && (Way3_RGT == 1))) {   
// printf("########## I am in the WAY3 right side \n");    
 			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_R_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_R_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_R_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_R_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_R_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_R_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way3_Even == 1) && (Way3_Odd == 0))   W3_R_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way3_Even == 0) && (Way3_Odd == 1))   W3_R_67_Odd++;   
  			  }   
                          //--------------------------- WAY 2 (left side) ----------------------------------------------------------------------------			     
                           if (((Way3_or_2 == 1) && (Way0_or_1 == 0)) && ((Way32_L == 0) && (Way32_R == 1)) && ((Way2_LFT == 1) && (Way2_RGT == 0))) {   
// printf("########## I am in the WAY2 left side \n");    
 			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_L_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_L_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_L_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_L_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_L_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_L_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_L_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_L_67_Odd++;   
				  			     
			  }   
                          //--------------------------- WAY 2 (right side) ----------------------------------------------------------------------------			     
                           if (((Way3_or_2 == 1) && (Way0_or_1 == 0)) && ((Way32_L == 0) && (Way32_R == 1)) && ((Way2_LFT == 0) && (Way2_RGT == 1))) {   
// printf("########## I am in the WAY2 right side \n");    
 			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_R_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_R_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_R_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_R_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_R_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_R_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way2_Even == 1) && (Way2_Odd == 0))   W2_R_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way2_Even == 0) && (Way2_Odd == 1))   W2_R_67_Odd++;   
				  			     
			  }   
			     
			     
// printf("##########32######### W3_L_01_Even = %d \n",W3_L_01_Even);    
// printf("##########32######### W3_L_01_Odd = %d  \n",W3_L_01_Odd);    
// printf("##########32######### W3_L_23_Even = %d \n",W3_L_23_Even);    
// printf("##########32######### W3_L_23_Odd = %d  \n",W3_L_23_Odd);    
// printf("##########32######### W3_L_45_Even = %d \n",W3_L_45_Even);    
// printf("##########32######### W3_L_45_Odd = %d  \n",W3_L_45_Odd);    
// printf("##########32######### W3_L_67_Even = %d \n",W3_L_67_Even);    
// printf("##########32######### W3_L_67_Odd = %d  \n",W3_L_67_Odd);   
     
// printf("##########32######### W3_R_01_Even = %d \n",W3_R_01_Even);    
// printf("##########32######### W3_R_01_Odd = %d  \n",W3_R_01_Odd);    
// printf("##########32######### W3_R_23_Even = %d \n",W3_R_23_Even);    
// printf("##########32######### W3_R_23_Odd = %d  \n",W3_R_23_Odd);    
// printf("##########32######### W3_R_45_Even = %d \n",W3_R_45_Even);    
// printf("##########32######### W3_R_45_Odd = %d  \n",W3_R_45_Odd);    
// printf("##########32######### W3_R_67_Even = %d \n",W3_R_67_Even);    
// printf("##########32######### W3_R_67_Odd = %d  \n",W3_R_67_Odd);    
			     
// printf("##########32######### W2_L_01_Even = %d \n",W2_L_01_Even);    
// printf("##########32######### W2_L_01_Odd = %d  \n",W2_L_01_Odd);    
// printf("##########32######### W2_L_23_Even = %d \n",W2_L_23_Even);    
// printf("##########32######### W2_L_23_Odd = %d  \n",W2_L_23_Odd);    
// printf("##########32######### W2_L_45_Even = %d \n",W2_L_45_Even);    
// printf("##########32######### W2_L_45_Odd = %d  \n",W2_L_45_Odd);    
// printf("##########32######### W2_L_67_Even = %d \n",W2_L_67_Even);    
// printf("##########32######### W2_L_67_Odd = %d  \n",W2_L_67_Odd);    
    
// printf("##########32######### W2_R_01_Even = %d \n",W2_R_01_Even);    
// printf("##########32######### W2_R_01_Odd = %d  \n",W2_R_01_Odd);    
// printf("##########32######### W2_R_23_Even = %d \n",W2_R_23_Even);    
// printf("##########32######### W2_R_23_Odd = %d  \n",W2_R_23_Odd);    
// printf("##########32######### W2_R_45_Even = %d \n",W2_R_45_Even);    
// printf("##########32######### W2_R_45_Odd = %d  \n",W2_R_45_Odd);    
// printf("##########32######### W2_R_67_Even = %d \n",W2_R_67_Even);    
// printf("##########32######### W2_R_67_Odd = %d  \n",W2_R_67_Odd);    
			     
    		    }   
		   
 		   
		    // For WAY 0 and 1   
		    if (((solnvalue / 480) % 2) >  0)  {   
		           Way3_or_2 = 0;   
		           Way0_or_1 = 1;                                           // way 0 or 1   
 		           if (((solnvalue / 240) % 2) == 0)  {   
		                  Way32_L = 0;   
		                  Way32_R = 0;   
		                  Way01_L = 1;                                      // way 0   
		                  Way01_R = 0;   
 		                 if (((solnvalue / 120) % 2) == 0) {   
				         Way0_LFT = 1;                              // left  of way 0   
				         Way0_RGT = 0;                              // right of way 0   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way0_Even = 0;                         
				               Way0_Odd  = 1;                       // odd col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way0_Even = 1;                       // even col   
				               Way0_Odd  = 0;                          
 					 }					    
                                   }    
 		                 if (((solnvalue / 120) % 2) >  0) {   
				         Way0_LFT = 0;                              // left  of way 0   
				         Way0_RGT = 1;                              // right of way 0   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way0_Even = 1;                         
				               Way0_Odd  = 0;                       // even col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way0_Even = 0;                       // odd col   
				               Way0_Odd  = 1;                          
 					 }					    
                                   }    
   
// printf("##########0########## Way3_or_2 = %d \n",Way3_or_2);    
// printf("##########0########## Way0_or_1 = %d \n",Way0_or_1);    
// printf("##########0########## Way32_L = %d \n",Way32_L);    
// printf("##########0########## Way32_R = %d \n",Way32_R);    
// printf("##########0########## Way01_L = %d \n",Way01_L);    
// printf("##########0########## Way01_R = %d \n",Way01_R);    
// printf("##########0########## Way0_LFT = %d \n",Way0_LFT);    
// printf("##########0########## Way0_RGT = %d \n",Way0_RGT);    
// printf("##########0########## Way0_Even = %d \n",Way0_Even);    
// printf("##########0########## Way0_Odd = %d \n",Way0_Odd);    
    
  	                   }   
 		           if (((solnvalue / 240) % 2) >  0)  {   
		                  Way32_L = 0;   
		                  Way32_R = 0;   
		                  Way01_L = 0;   
		                  Way01_R = 1;                                      // way 1   
 		                 if (((solnvalue / 120) % 2) == 0) {   
				         Way1_LFT = 1;                              // left  of way 1   
				         Way1_RGT = 0;                              // right of way 1   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way1_Even = 0;                         
				               Way1_Odd  = 1;                       // odd col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way1_Even = 1;                       // even col   
				               Way1_Odd  = 0;                          
 					 }					    
                                   }    
 		                 if (((solnvalue / 120) % 2) >  0) {   
				         Way1_LFT = 0;                              // left  of way 1   
				         Way1_RGT = 1;                              // right of way 1   
					 if (((solnvalue % 120) % 2) == 0) {   
				               Way1_Even = 1;                         
				               Way1_Odd  = 0;                       // even col   
 					 }   
					 if (((solnvalue % 120) % 2) >  0) {   
				               Way1_Even = 0;                       // odd col   
				               Way1_Odd  = 1;                          
 					 }					    
                                   }    
   
// printf("##########1########## Way3_or_2 = %d \n",Way3_or_2);    
// printf("##########1########## Way0_or_1 = %d \n",Way0_or_1);    
// printf("##########1########## Way32_L = %d \n",Way32_L);    
// printf("##########1########## Way32_R = %d \n",Way32_R);    
// printf("##########1########## Way01_L = %d \n",Way01_L);    
// printf("##########1########## Way01_R = %d \n",Way01_R);    
// printf("##########1########## Way1_LFT = %d \n",Way1_LFT);    
// printf("##########1########## Way1_RGT = %d \n",Way1_RGT);    
// printf("##########1########## Way1_Even = %d \n",Way1_Even);    
// printf("##########1########## Way1_Odd = %d \n",Way1_Odd);    
    
  	                   }   
 		           if ((solnvalue / 1920) ==  0)  {   
			          subary_01 = 1;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  1)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 1;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  2)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 1;                                   // subarray 4 - 5   
			          subary_67 = 0;                                   // subarray 6 - 7   
			   }   
 		           if ((solnvalue / 1920) ==  3)  {   
			          subary_01 = 0;                                   // subarray 0 - 1   
			          subary_23 = 0;                                   // subarray 2 - 3   
			          subary_45 = 0;                                   // subarray 4 - 5   
			          subary_67 = 1;                                   // subarray 6 - 7   
			   }   
   
// printf("##########01######### subary_01 = %d \n",subary_01);    
// printf("##########01######### subary_23 = %d \n",subary_23);    
// printf("##########01######### subary_45 = %d \n",subary_45);    
// printf("##########01######### subary_67 = %d \n",subary_67);   
    
                          //--------------------------- WAY 0 (left side) ----------------------------------------------------------------------------			     
                          if (((Way3_or_2 == 0) && (Way0_or_1 == 1)) && ((Way01_L == 1) && (Way01_R == 0)) && ((Way0_LFT == 1) && (Way0_RGT == 0))) {   
// printf("########## I am in the WAY0 left side \n");    
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_L_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_L_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_L_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_L_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_L_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_L_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_L_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_L_67_Odd++;   
  			  }   
                          //--------------------------- WAY 0 (right side) ----------------------------------------------------------------------------			     
                          if (((Way3_or_2 == 0) && (Way0_or_1 == 1)) && ((Way01_L == 1) && (Way01_R == 0)) && ((Way0_LFT == 0) && (Way0_RGT == 1))) {   
// printf("########## I am in the WAY0 right side \n");    
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_R_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_R_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_R_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_R_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_R_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_R_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way0_Even == 1) && (Way0_Odd == 0))   W0_R_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way0_Even == 0) && (Way0_Odd == 1))   W0_R_67_Odd++;   
  			  }   
 			     
                          //--------------------------- WAY 1 (left side) ----------------------------------------------------------------------------			     
                             if (((Way3_or_2 == 0) && (Way0_or_1 == 1)) && ((Way01_L == 0) && (Way01_R == 1)) && ((Way1_LFT == 1) && (Way1_RGT == 0))) {   
//  printf("########## I am in the WAY1 left side \n");    
 			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_L_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_L_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_L_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_L_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_L_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_L_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_L_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_L_67_Odd++;   
 			  }   
                           //--------------------------- WAY 0 (right side) ----------------------------------------------------------------------------			     
                          if (((Way3_or_2 == 0) && (Way0_or_1 == 1)) && ((Way01_L == 0) && (Way01_R == 1)) && ((Way1_LFT == 0) && (Way1_RGT == 1))) {   
// printf("########## I am in the WAY3 right side \n");    
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_R_01_Even++;   
			          if ((subary_01 == 1) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_R_01_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_R_23_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 1) && (subary_45 == 0) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_R_23_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_R_45_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 1) && (subary_67 == 0) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_R_45_Odd++;   
 			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way1_Even == 1) && (Way1_Odd == 0))   W1_R_67_Even++;   
			          if ((subary_01 == 0) && (subary_23 == 0) && (subary_45 == 0) && (subary_67 == 1) && (Way1_Even == 0) && (Way1_Odd == 1))   W1_R_67_Odd++;   
 			  }   
   
 		    }   
   
// printf("##########01######### W0_L_01_Even = %d \n",W0_L_01_Even);    
// printf("##########01######### W0_L_01_Odd = %d  \n",W0_L_01_Odd);    
// printf("##########01######### W0_L_23_Even = %d \n",W0_L_23_Even);    
// printf("##########01######### W0_L_23_Odd = %d  \n",W0_L_23_Odd);    
// printf("##########01######### W0_L_45_Even = %d \n",W0_L_45_Even);    
// printf("##########01######### W0_L_45_Odd = %d  \n",W0_L_45_Odd);    
// printf("##########01######### W0_L_67_Even = %d \n",W0_L_67_Even);    
// printf("##########01######### W0_L_67_Odd = %d  \n",W0_L_67_Odd);    
    
// printf("##########01######### W0_R_01_Even = %d \n",W0_R_01_Even);    
// printf("##########01######### W0_R_01_Odd = %d  \n",W0_R_01_Odd);    
// printf("##########01######### W0_R_23_Even = %d \n",W0_R_23_Even);    
// printf("##########01######### W0_R_23_Odd = %d  \n",W0_R_23_Odd);    
// printf("##########01######### W0_R_45_Even = %d \n",W0_R_45_Even);    
// printf("##########01######### W0_R_45_Odd = %d  \n",W0_R_45_Odd);    
// printf("##########01######### W0_R_67_Even = %d \n",W0_R_67_Even);    
// printf("##########01######### W0_R_67_Odd = %d  \n",W0_R_67_Odd);    
			     
// printf("##########01######### W1_L_01_Even = %d \n",W1_L_01_Even);    
// printf("##########01######### W1_L_01_Odd = %d  \n",W1_L_01_Odd);    
// printf("##########01######### W1_L_23_Even = %d \n",W1_L_23_Even);    
// printf("##########01######### W1_L_23_Odd = %d  \n",W1_L_23_Odd);    
// printf("##########01######### W1_L_45_Even = %d \n",W1_L_45_Even);    
// printf("##########01######### W1_L_45_Odd = %d  \n",W1_L_45_Odd);    
// printf("##########01######### W1_L_67_Even = %d \n",W1_L_67_Even);    
// printf("##########01######### W1_L_67_Odd = %d  \n",W1_L_67_Odd);    
    
// printf("##########01######### W1_R_01_Even = %d \n",W1_R_01_Even);    
// printf("##########01######### W1_R_01_Odd = %d  \n",W1_R_01_Odd);    
// printf("##########01######### W1_R_23_Even = %d \n",W1_R_23_Even);    
// printf("##########01######### W1_R_23_Odd = %d  \n",W1_R_23_Odd);    
// printf("##########01######### W1_R_45_Even = %d \n",W1_R_45_Even);    
// printf("##########01######### W1_R_45_Odd = %d  \n",W1_R_45_Odd);    
// printf("##########01######### W1_R_67_Even = %d \n",W1_R_67_Even);    
// printf("##########01######### W1_R_67_Odd = %d  \n",W1_R_67_Odd);    
   
 		   
		    if ((W3_L_01_Even > 1) || (W3_L_23_Even > 1) || (W3_L_45_Even > 1) || (W3_L_67_Even > 1))  {   
 		          if (W3_L_01_Even > 1)  printf("########### 2 even column solutions per pair-subblock_01 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_23_Even > 1)  printf("########### 2 even column solutions per pair-subblock_23 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_45_Even > 1)  printf("########### 2 even column solutions per pair-subblock_45 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_67_Even > 1)  printf("########### 2 even column solutions per pair-subblock_67 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		    if ((W3_L_01_Odd > 1) || (W3_L_23_Odd > 1) || (W3_L_45_Odd > 1) || (W3_L_67_Odd > 1))  {   
 		          if (W3_L_01_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_01 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_23_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_23 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_45_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_45 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W3_L_67_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_67 in WAY3 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
		       
		       
		    if ((W2_L_01_Even > 1) || (W2_L_23_Even > 1) || (W2_L_45_Even > 1) || (W2_L_67_Even > 1))  {   
 		          if (W2_L_01_Even > 1)  printf("########### 2 even column solutions per pair-subblock_01 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_23_Even > 1)  printf("########### 2 even column solutions per pair-subblock_23 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_45_Even > 1)  printf("########### 2 even column solutions per pair-subblock_45 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_67_Even > 1)  printf("########### 2 even column solutions per pair-subblock_67 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		    if ((W2_L_01_Odd > 1) || (W2_L_23_Odd > 1) || (W2_L_45_Odd > 1) || (W2_L_67_Odd > 1))  {   
 		          if (W2_L_01_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_01 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_23_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_23 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_45_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_45 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W2_L_67_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_67 in WAY2 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
		       
		    if ((W0_L_01_Even > 1) || (W0_L_23_Even > 1) || (W0_L_45_Even > 1) || (W0_L_67_Even > 1))  {   
 		          if (W0_L_01_Even > 1)  printf("########### 2 even column solutions per pair-subblock_01 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_23_Even > 1)  printf("########### 2 even column solutions per pair-subblock_23 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_45_Even > 1)  printf("########### 2 even column solutions per pair-subblock_45 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_67_Even > 1)  printf("########### 2 even column solutions per pair-subblock_67 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		    if ((W0_L_01_Odd > 1) || (W0_L_23_Odd > 1) || (W0_L_45_Odd > 1) || (W0_L_67_Odd > 1))  {   
 		          if (W0_L_01_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_01 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_23_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_23 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_45_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_45 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W0_L_67_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_67 in WAY0 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		       
		    if ((W1_L_01_Even > 1) || (W1_L_23_Even > 1) || (W1_L_45_Even > 1) || (W1_L_67_Even > 1))  {   
 		          if (W1_L_01_Even > 1)  printf("########### 2 even column solutions per pair-subblock_01 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_23_Even > 1)  printf("########### 2 even column solutions per pair-subblock_23 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_45_Even > 1)  printf("########### 2 even column solutions per pair-subblock_45 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_67_Even > 1)  printf("########### 2 even column solutions per pair-subblock_67 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		    if ((W1_L_01_Odd > 1) || (W1_L_23_Odd > 1) || (W1_L_45_Odd > 1) || (W1_L_67_Odd > 1))  {   
 		          if (W1_L_01_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_01 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_23_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_23 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_45_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_45 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          if (W1_L_67_Odd > 1)  printf("########### 2 odd column solutions per pair-subblock_67 in WAY1 (NOT REPAIRABLE) ##########....\n\n");   
 		          Clear_Variables();   
 		          return ((int) 2);		    		       
		    }   
 		   
		}//## End of solntype Col##   
	  	break; //## End of L2Tag Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					L2Data Core 1 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 14:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {     
		    if (solnvalue < 0 && solnvalue > 32767) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                         
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 0)             BANK0_CHUNK0_CORE1 ++;                //  Bank_0_Chunk_0                  
                    if ((solnvalue / 128) == 8)             BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 16)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 24)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 32)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 40)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 48)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 56)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 64)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 72)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 80)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 88)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 96)            BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 104)           BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 112)           BANK0_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 120)           BANK0_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 128)           BANK0_CHUNK1_CORE1 ++;                //  Bank_0_Chunk_1                  
                    if ((solnvalue / 128) == 136)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 144)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 152)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 160)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 168)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 176)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 184)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 192)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 200)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 208)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 216)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 224)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 232)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 240)           BANK0_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 248)           BANK0_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 1)             BANK1_CHUNK0_CORE1 ++;                //  Bank_1_Chunk_0                  
                    if ((solnvalue / 128) == 9)             BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 17)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 25)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 33)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 41)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 49)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 57)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 65)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 73)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 81)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 89)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 97)            BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 105)           BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 113)           BANK1_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 121)           BANK1_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 129)           BANK1_CHUNK1_CORE1 ++;                //  Bank_1_Chunk_1                  
                    if ((solnvalue / 128) == 137)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 145)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 153)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 161)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 169)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 177)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 185)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 193)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 201)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 209)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 217)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 225)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 233)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 241)           BANK1_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 249)           BANK1_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 2)             BANK2_CHUNK0_CORE1 ++;                //  Bank_2_Chunk_0                  
                    if ((solnvalue / 128) == 10)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 18)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 26)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 34)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 42)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 50)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 58)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 66)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 74)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 82)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 90)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 98)            BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 106)           BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 114)           BANK2_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 122)           BANK2_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 130)           BANK2_CHUNK1_CORE1 ++;                //  Bank_2_Chunk_1                  
                    if ((solnvalue / 128) == 138)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 146)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 154)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 162)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 170)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 178)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 186)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 194)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 202)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 210)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 218)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 226)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 234)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 242)           BANK2_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 250)           BANK2_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 3)             BANK3_CHUNK0_CORE1 ++;                //  Bank_3_Chunk_0                  
                    if ((solnvalue / 128) == 11)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 19)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 27)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 35)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 43)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 51)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 59)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 67)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 75)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 83)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 91)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 99)            BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 107)           BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 115)           BANK3_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 123)           BANK3_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 131)           BANK3_CHUNK1_CORE1 ++;                //  Bank_3_Chunk_1                  
                    if ((solnvalue / 128) == 139)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 147)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 155)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 163)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 171)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 179)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 187)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 195)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 203)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 211)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 219)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 227)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 235)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 243)           BANK3_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 251)           BANK3_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 4)             BANK4_CHUNK0_CORE1 ++;                //  Bank_4_Chunk_0                  
                    if ((solnvalue / 128) == 12)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 20)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 28)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 36)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 44)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 52)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 60)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 68)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 76)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 84)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 92)            BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 100)           BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 108)           BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 116)           BANK4_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 124)           BANK4_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 132)           BANK4_CHUNK1_CORE1 ++;                //  Bank_4_Chunk_1                  
                    if ((solnvalue / 128) == 140)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 148)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 156)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 164)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 172)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 180)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 188)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 196)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 204)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 212)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 220)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 228)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 236)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 244)           BANK4_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 252)           BANK4_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 5)             BANK5_CHUNK0_CORE1 ++;                //  Bank_5_Chunk_0                  
                    if ((solnvalue / 128) == 13)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 21)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 29)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 37)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 45)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 53)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 61)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 69)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 77)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 85)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 93)            BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 101)           BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 109)           BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 117)           BANK5_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 125)           BANK5_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 133)           BANK5_CHUNK1_CORE1 ++;                //  Bank_5_Chunk_1                  
                    if ((solnvalue / 128) == 141)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 149)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 157)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 165)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 173)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 181)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 189)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 197)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 205)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 213)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 221)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 229)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 237)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 245)           BANK5_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 253)           BANK5_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 6)             BANK6_CHUNK0_CORE1 ++;                //  Bank_6_Chunk_0                  
                    if ((solnvalue / 128) == 14)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 22)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 30)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 38)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 46)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 54)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 62)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 70)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 78)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 86)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 94)            BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 102)           BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 110)           BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 118)           BANK6_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 126)           BANK6_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 134)           BANK6_CHUNK1_CORE1 ++;                //  Bank_6_Chunk_1                  
                    if ((solnvalue / 128) == 142)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 150)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 158)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 166)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 174)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 182)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 190)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 198)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 206)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 214)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 222)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 230)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 238)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 246)           BANK6_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 254)           BANK6_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 7)             BANK7_CHUNK0_CORE1 ++;                //  Bank_7_Chunk_0                  
                    if ((solnvalue / 128) == 15)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 23)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 31)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 39)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 47)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 55)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 63)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 71)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 79)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 87)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 95)            BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 103)           BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 111)           BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 119)           BANK7_CHUNK0_CORE1 ++;                    
                    if ((solnvalue / 128) == 127)           BANK7_CHUNK0_CORE1 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 135)           BANK7_CHUNK1_CORE1 ++;                //  Bank_7_Chunk_1                  
                    if ((solnvalue / 128) == 143)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 151)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 159)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 167)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 175)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 183)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 191)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 199)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 207)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 215)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 223)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 231)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 239)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 247)           BANK7_CHUNK1_CORE1 ++;                    
                    if ((solnvalue / 128) == 255)           BANK7_CHUNK1_CORE1 ++;                    
                    //----------------------------------------------------   
   
                    if ( BANK0_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank0 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK0_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank0 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK1_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank1 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK1_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank1 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK2_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank2 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK2_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank2 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK3_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank3 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK3_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank3 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK4_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank4 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK4_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank4 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK5_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank5 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK5_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank5 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK6_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank6 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK6_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank6 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK7_CHUNK0_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank7 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK7_CHUNK1_CORE1 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank7 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 xl2d01;   
                    int32 xl2d02;   
                    int32 temp_col_blk = 0;   
                    int32 temp_col_blk_LR = 0;    
                    int32 temp_value = 0;   
                    int32 temp_even_odd = 0;   
   
		    if (solnvalue < 0 && solnvalue > 73727) {   
 		          printf("########### Col Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                    temp_col_blk = (solnvalue / 288) ;                //  block 0-255   
                    temp_value = (solnvalue % 288) ;                  //  ranging 0-243   
                    temp_col_blk_LR = (temp_value / 144) ;            //  Left (0) or right (1) side of block 0-255         
                    temp_even_odd = (temp_value % 2) ;                //  even (0) / odd column (1)   
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 7    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   0) || (temp_col_blk ==   8) || (temp_col_blk ==  16) || (temp_col_blk ==  24))   C1_BANK7_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  32) || (temp_col_blk ==  40) || (temp_col_blk ==  48) || (temp_col_blk ==  56))   C1_BANK7_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  64) || (temp_col_blk ==  72) || (temp_col_blk ==  80) || (temp_col_blk ==  88))   C1_BANK7_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  96) || (temp_col_blk == 104) || (temp_col_blk == 112) || (temp_col_blk == 120))   C1_BANK7_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 128) || (temp_col_blk == 136) || (temp_col_blk == 144) || (temp_col_blk == 152))   C1_BANK7_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 160) || (temp_col_blk == 168) || (temp_col_blk == 176) || (temp_col_blk == 184))   C1_BANK7_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 192) || (temp_col_blk == 200) || (temp_col_blk == 208) || (temp_col_blk == 216))   C1_BANK7_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 224) || (temp_col_blk == 232) || (temp_col_blk == 240) || (temp_col_blk == 248))   C1_BANK7_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 6    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   1) || (temp_col_blk ==   9) || (temp_col_blk ==  17) || (temp_col_blk ==  25))   C1_BANK6_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  33) || (temp_col_blk ==  41) || (temp_col_blk ==  49) || (temp_col_blk ==  57))   C1_BANK6_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  65) || (temp_col_blk ==  73) || (temp_col_blk ==  81) || (temp_col_blk ==  89))   C1_BANK6_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  97) || (temp_col_blk == 105) || (temp_col_blk == 113) || (temp_col_blk == 121))   C1_BANK6_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 129) || (temp_col_blk == 137) || (temp_col_blk == 145) || (temp_col_blk == 153))   C1_BANK6_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 161) || (temp_col_blk == 169) || (temp_col_blk == 177) || (temp_col_blk == 185))   C1_BANK6_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 193) || (temp_col_blk == 201) || (temp_col_blk == 209) || (temp_col_blk == 217))   C1_BANK6_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 225) || (temp_col_blk == 233) || (temp_col_blk == 241) || (temp_col_blk == 249))   C1_BANK6_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
    
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 5    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   2) || (temp_col_blk ==  10) || (temp_col_blk ==  18) || (temp_col_blk ==  26))   C1_BANK5_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  34) || (temp_col_blk ==  42) || (temp_col_blk ==  50) || (temp_col_blk ==  58))   C1_BANK5_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  66) || (temp_col_blk ==  74) || (temp_col_blk ==  82) || (temp_col_blk ==  90))   C1_BANK5_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  98) || (temp_col_blk == 106) || (temp_col_blk == 114) || (temp_col_blk == 122))   C1_BANK5_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 130) || (temp_col_blk == 138) || (temp_col_blk == 146) || (temp_col_blk == 154))   C1_BANK5_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 162) || (temp_col_blk == 170) || (temp_col_blk == 178) || (temp_col_blk == 186))   C1_BANK5_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 194) || (temp_col_blk == 202) || (temp_col_blk == 210) || (temp_col_blk == 218))   C1_BANK5_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 226) || (temp_col_blk == 234) || (temp_col_blk == 242) || (temp_col_blk == 250))   C1_BANK5_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 4    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   3) || (temp_col_blk ==  11) || (temp_col_blk ==  19) || (temp_col_blk ==  27))   C1_BANK4_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  35) || (temp_col_blk ==  43) || (temp_col_blk ==  51) || (temp_col_blk ==  59))   C1_BANK4_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  67) || (temp_col_blk ==  75) || (temp_col_blk ==  83) || (temp_col_blk ==  91))   C1_BANK4_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  99) || (temp_col_blk == 107) || (temp_col_blk == 115) || (temp_col_blk == 123))   C1_BANK4_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 131) || (temp_col_blk == 139) || (temp_col_blk == 147) || (temp_col_blk == 155))   C1_BANK4_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 163) || (temp_col_blk == 171) || (temp_col_blk == 179) || (temp_col_blk == 187))   C1_BANK4_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 195) || (temp_col_blk == 203) || (temp_col_blk == 211) || (temp_col_blk == 219))   C1_BANK4_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 227) || (temp_col_blk == 235) || (temp_col_blk == 243) || (temp_col_blk == 251))   C1_BANK4_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 3    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   4) || (temp_col_blk ==  12) || (temp_col_blk ==  20) || (temp_col_blk ==  28))   C1_BANK3_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  36) || (temp_col_blk ==  44) || (temp_col_blk ==  52) || (temp_col_blk ==  60))   C1_BANK3_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  68) || (temp_col_blk ==  76) || (temp_col_blk ==  84) || (temp_col_blk ==  92))   C1_BANK3_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 100) || (temp_col_blk == 108) || (temp_col_blk == 116) || (temp_col_blk == 124))   C1_BANK3_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 132) || (temp_col_blk == 140) || (temp_col_blk == 148) || (temp_col_blk == 156))   C1_BANK3_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 164) || (temp_col_blk == 172) || (temp_col_blk == 180) || (temp_col_blk == 188))   C1_BANK3_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 196) || (temp_col_blk == 204) || (temp_col_blk == 212) || (temp_col_blk == 220))   C1_BANK3_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 228) || (temp_col_blk == 236) || (temp_col_blk == 244) || (temp_col_blk == 252))   C1_BANK3_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 2    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   5) || (temp_col_blk ==  13) || (temp_col_blk ==  21) || (temp_col_blk ==  29))   C1_BANK2_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  37) || (temp_col_blk ==  45) || (temp_col_blk ==  53) || (temp_col_blk ==  61))   C1_BANK2_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  69) || (temp_col_blk ==  77) || (temp_col_blk ==  85) || (temp_col_blk ==  93))   C1_BANK2_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 101) || (temp_col_blk == 109) || (temp_col_blk == 117) || (temp_col_blk == 125))   C1_BANK2_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 133) || (temp_col_blk == 141) || (temp_col_blk == 149) || (temp_col_blk == 157))   C1_BANK2_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 165) || (temp_col_blk == 173) || (temp_col_blk == 181) || (temp_col_blk == 189))   C1_BANK2_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 197) || (temp_col_blk == 205) || (temp_col_blk == 213) || (temp_col_blk == 221))   C1_BANK2_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 229) || (temp_col_blk == 237) || (temp_col_blk == 245) || (temp_col_blk == 253))   C1_BANK2_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 1    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   6) || (temp_col_blk ==  14) || (temp_col_blk ==  22) || (temp_col_blk ==  30))   C1_BANK1_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  38) || (temp_col_blk ==  46) || (temp_col_blk ==  54) || (temp_col_blk ==  62))   C1_BANK1_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  70) || (temp_col_blk ==  78) || (temp_col_blk ==  86) || (temp_col_blk ==  94))   C1_BANK1_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 102) || (temp_col_blk == 110) || (temp_col_blk == 118) || (temp_col_blk == 126))   C1_BANK1_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 134) || (temp_col_blk == 142) || (temp_col_blk == 150) || (temp_col_blk == 158))   C1_BANK1_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 166) || (temp_col_blk == 174) || (temp_col_blk == 182) || (temp_col_blk == 190))   C1_BANK1_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 198) || (temp_col_blk == 206) || (temp_col_blk == 214) || (temp_col_blk == 222))   C1_BANK1_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 230) || (temp_col_blk == 238) || (temp_col_blk == 246) || (temp_col_blk == 254))   C1_BANK1_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 0    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   7) || (temp_col_blk ==  15) || (temp_col_blk ==  23) || (temp_col_blk ==  31))   C1_BANK0_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  39) || (temp_col_blk ==  47) || (temp_col_blk ==  55) || (temp_col_blk ==  63))   C1_BANK0_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  71) || (temp_col_blk ==  79) || (temp_col_blk ==  87) || (temp_col_blk ==  95))   C1_BANK0_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 103) || (temp_col_blk == 111) || (temp_col_blk == 119) || (temp_col_blk == 127))   C1_BANK0_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 135) || (temp_col_blk == 143) || (temp_col_blk == 151) || (temp_col_blk == 159))   C1_BANK0_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 167) || (temp_col_blk == 175) || (temp_col_blk == 183) || (temp_col_blk == 191))   C1_BANK0_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 199) || (temp_col_blk == 207) || (temp_col_blk == 215) || (temp_col_blk == 223))   C1_BANK0_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 231) || (temp_col_blk == 239) || (temp_col_blk == 247) || (temp_col_blk == 255))   C1_BANK0_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    for (xl2d01 = 0 ; xl2d01 < 2 ; xl2d01++)                 
                    {   
                        for (xl2d02 = 0 ; xl2d02 < 2 ; xl2d02++)    
	                {   
                           // Bank 7   
   	                   if (C1_BANK7_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK7_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 6   
   	                   if (C1_BANK6_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK6_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 5   
   	                   if (C1_BANK5_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK5_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 4   
   	                   if (C1_BANK4_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK4_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 3   
   	                   if (C1_BANK3_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK3_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 2   
   	                   if (C1_BANK2_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK2_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 1   
   	                   if (C1_BANK1_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK1_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 0   
   	                   if (C1_BANK0_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C1_BANK0_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
 	                }	     
                    }         
   
		}//## End of solntype Col##   
	  	break; //## End of L2Data Core 1 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					L2Data Core 0 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 13:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
		    if (solnvalue < 0 && solnvalue > 32767) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                         
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 0)              BANK7_CHUNK0_CORE0 ++;                //  Bank_7_Chunk_0                  
                    if ((solnvalue / 128) == 8)              BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 16)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 24)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 32)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 40)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 48)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 56)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 64)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 72)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 80)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 88)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 96)             BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 104)            BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 112)            BANK7_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 120)            BANK7_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 128)            BANK7_CHUNK1_CORE0 ++;                //  Bank_7_Chunk_1                  
                    if ((solnvalue / 128) == 136)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 144)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 152)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 160)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 168)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 176)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 184)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 192)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 200)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 208)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 216)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 224)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 232)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 240)            BANK7_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 248)            BANK7_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 1)              BANK6_CHUNK0_CORE0 ++;                //  Bank_6_Chunk_0                  
                    if ((solnvalue / 128) == 9)              BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 17)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 25)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 33)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 41)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 49)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 57)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 65)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 73)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 81)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 89)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 97)             BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 105)            BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 113)            BANK6_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 121)            BANK6_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 129)            BANK6_CHUNK1_CORE0 ++;                //  Bank_6_Chunk_1                  
                    if ((solnvalue / 128) == 137)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 145)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 153)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 161)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 169)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 177)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 185)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 193)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 201)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 209)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 217)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 225)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 233)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 241)            BANK6_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 249)            BANK6_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 2)              BANK5_CHUNK0_CORE0 ++;                //  Bank_5_Chunk_0                  
                    if ((solnvalue / 128) == 10)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 18)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 26)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 34)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 42)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 50)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 58)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 66)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 74)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 82)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 90)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 98)             BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 106)            BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 114)            BANK5_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 122)            BANK5_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 130)            BANK5_CHUNK1_CORE0 ++;                //  Bank_5_Chunk_1                  
                    if ((solnvalue / 128) == 138)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 146)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 154)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 162)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 170)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 178)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 186)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 194)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 202)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 210)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 218)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 226)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 234)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 242)            BANK5_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 250)            BANK5_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 3)              BANK4_CHUNK0_CORE0 ++;                //  Bank_4_Chunk_0                  
                    if ((solnvalue / 128) == 11)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 19)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 27)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 35)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 43)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 51)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 59)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 67)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 75)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 83)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 91)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 99)             BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 107)            BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 115)            BANK4_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 123)            BANK4_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 131)            BANK4_CHUNK1_CORE0 ++;                //  Bank_4_Chunk_1                  
                    if ((solnvalue / 128) == 139)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 147)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 155)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 163)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 171)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 179)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 187)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 195)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 203)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 211)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 219)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 227)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 235)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 243)            BANK4_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 251)            BANK4_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 4)              BANK3_CHUNK0_CORE0 ++;                //  Bank_3_Chunk_0                  
                    if ((solnvalue / 128) == 12)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 20)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 28)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 36)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 44)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 52)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 60)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 68)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 76)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 84)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 92)             BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 100)            BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 108)            BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 116)            BANK3_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 124)            BANK3_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 132)            BANK3_CHUNK1_CORE0 ++;                //  Bank_3_Chunk_1                  
                    if ((solnvalue / 128) == 140)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 148)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 156)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 164)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 172)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 180)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 188)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 196)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 204)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 212)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 220)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 228)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 236)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 244)            BANK3_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 252)            BANK3_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 5)              BANK2_CHUNK0_CORE0 ++;                //  Bank_2_Chunk_0                  
                    if ((solnvalue / 128) == 13)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 21)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 29)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 37)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 45)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 53)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 61)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 69)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 77)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 85)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 93)             BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 101)            BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 109)            BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 117)            BANK2_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 125)            BANK2_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 133)            BANK2_CHUNK1_CORE0 ++;                //  Bank_2_Chunk_1                  
                    if ((solnvalue / 128) == 141)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 149)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 157)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 165)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 173)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 181)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 189)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 197)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 205)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 213)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 221)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 229)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 237)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 245)            BANK2_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 253)            BANK2_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 6)              BANK1_CHUNK0_CORE0 ++;                //  Bank_1_Chunk_0                  
                    if ((solnvalue / 128) == 14)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 22)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 30)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 38)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 46)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 54)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 62)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 70)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 78)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 86)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 94)             BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 102)            BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 110)            BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 118)            BANK1_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 126)            BANK1_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 134)            BANK1_CHUNK1_CORE0 ++;                //  Bank_1_Chunk_1                  
                    if ((solnvalue / 128) == 142)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 150)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 158)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 166)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 174)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 182)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 190)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 198)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 206)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 214)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 222)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 230)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 238)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 246)            BANK1_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 254)            BANK1_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 7)              BANK0_CHUNK0_CORE0 ++;                //  Bank_0_Chunk_0                  
                    if ((solnvalue / 128) == 15)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 23)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 31)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 39)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 47)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 55)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 63)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 71)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 79)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 87)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 95)             BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 103)            BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 111)            BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 119)            BANK0_CHUNK0_CORE0 ++;                    
                    if ((solnvalue / 128) == 127)            BANK0_CHUNK0_CORE0 ++;     
                    //----------------------------------------------------   
                    if ((solnvalue / 128) == 135)            BANK0_CHUNK1_CORE0 ++;                //  Bank_0_Chunk_1                  
                    if ((solnvalue / 128) == 143)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 151)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 159)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 167)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 175)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 183)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 191)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 199)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 207)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 215)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 223)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 231)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 239)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 247)            BANK0_CHUNK1_CORE0 ++;                    
                    if ((solnvalue / 128) == 255)            BANK0_CHUNK1_CORE0 ++;                    
                    //----------------------------------------------------   
   
                    if ( BANK0_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank0 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK0_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank0 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK1_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank1 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK1_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank1 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK2_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank2 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK2_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank2 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK3_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank3 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK3_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank3 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK4_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank4 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK4_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank4 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK5_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank5 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK5_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank5 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK6_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank6 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK6_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank6 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK7_CHUNK0_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk0 of Bank7 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
                    if ( BANK7_CHUNK1_CORE0 > 8) {   
 		          printf("########### More than 8 Row Solutions in this one chunk1 of Bank7 (NOT REPAIRABLE) ##########....\n\n");    
 		          Clear_Variables();   
 		          return ((int) 2);   
                    }   
   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 xl2d01;   
                    int32 xl2d02;   
                    int32 temp_col_blk = 0;   
                    int32 temp_col_blk_LR = 0;    
                    int32 temp_value = 0;   
                    int32 temp_even_odd = 0;   
   
		    if (solnvalue < 0 && solnvalue > 73727) {   
 		          printf("########### Col Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                    temp_col_blk = (solnvalue / 288) ;                //  block 0-255   
                    temp_value = (solnvalue % 288) ;                  //  ranging 0-243   
                    temp_col_blk_LR = (temp_value / 144) ;            //  Left (0) or right (1) side of block 0-255         
                    temp_even_odd = (temp_value % 2) ;                //  even (0) / odd column (1)   
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 0    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   0) || (temp_col_blk ==   8) || (temp_col_blk ==  16) || (temp_col_blk ==  24))   C0_BANK0_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  32) || (temp_col_blk ==  40) || (temp_col_blk ==  48) || (temp_col_blk ==  56))   C0_BANK0_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  64) || (temp_col_blk ==  72) || (temp_col_blk ==  80) || (temp_col_blk ==  88))   C0_BANK0_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  96) || (temp_col_blk == 104) || (temp_col_blk == 112) || (temp_col_blk == 120))   C0_BANK0_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 128) || (temp_col_blk == 136) || (temp_col_blk == 144) || (temp_col_blk == 152))   C0_BANK0_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 160) || (temp_col_blk == 168) || (temp_col_blk == 176) || (temp_col_blk == 184))   C0_BANK0_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 192) || (temp_col_blk == 200) || (temp_col_blk == 208) || (temp_col_blk == 216))   C0_BANK0_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 224) || (temp_col_blk == 232) || (temp_col_blk == 240) || (temp_col_blk == 248))   C0_BANK0_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 1    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   1) || (temp_col_blk ==   9) || (temp_col_blk ==  17) || (temp_col_blk ==  25))   C0_BANK1_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  33) || (temp_col_blk ==  41) || (temp_col_blk ==  49) || (temp_col_blk ==  57))   C0_BANK1_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  65) || (temp_col_blk ==  73) || (temp_col_blk ==  81) || (temp_col_blk ==  89))   C0_BANK1_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  97) || (temp_col_blk == 105) || (temp_col_blk == 113) || (temp_col_blk == 121))   C0_BANK1_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 129) || (temp_col_blk == 137) || (temp_col_blk == 145) || (temp_col_blk == 153))   C0_BANK1_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 161) || (temp_col_blk == 169) || (temp_col_blk == 177) || (temp_col_blk == 185))   C0_BANK1_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 193) || (temp_col_blk == 201) || (temp_col_blk == 209) || (temp_col_blk == 217))   C0_BANK1_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 225) || (temp_col_blk == 233) || (temp_col_blk == 241) || (temp_col_blk == 249))   C0_BANK1_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
    
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 2    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   2) || (temp_col_blk ==  10) || (temp_col_blk ==  18) || (temp_col_blk ==  26))   C0_BANK2_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  34) || (temp_col_blk ==  42) || (temp_col_blk ==  50) || (temp_col_blk ==  58))   C0_BANK2_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  66) || (temp_col_blk ==  74) || (temp_col_blk ==  82) || (temp_col_blk ==  90))   C0_BANK2_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  98) || (temp_col_blk == 106) || (temp_col_blk == 114) || (temp_col_blk == 122))   C0_BANK2_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 130) || (temp_col_blk == 138) || (temp_col_blk == 146) || (temp_col_blk == 154))   C0_BANK2_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 162) || (temp_col_blk == 170) || (temp_col_blk == 178) || (temp_col_blk == 186))   C0_BANK2_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 194) || (temp_col_blk == 202) || (temp_col_blk == 210) || (temp_col_blk == 218))   C0_BANK2_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 226) || (temp_col_blk == 234) || (temp_col_blk == 242) || (temp_col_blk == 250))   C0_BANK2_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 3    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   3) || (temp_col_blk ==  11) || (temp_col_blk ==  19) || (temp_col_blk ==  27))   C0_BANK3_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  35) || (temp_col_blk ==  43) || (temp_col_blk ==  51) || (temp_col_blk ==  59))   C0_BANK3_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  67) || (temp_col_blk ==  75) || (temp_col_blk ==  83) || (temp_col_blk ==  91))   C0_BANK3_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  99) || (temp_col_blk == 107) || (temp_col_blk == 115) || (temp_col_blk == 123))   C0_BANK3_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 131) || (temp_col_blk == 139) || (temp_col_blk == 147) || (temp_col_blk == 155))   C0_BANK3_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 163) || (temp_col_blk == 171) || (temp_col_blk == 179) || (temp_col_blk == 187))   C0_BANK3_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 195) || (temp_col_blk == 203) || (temp_col_blk == 211) || (temp_col_blk == 219))   C0_BANK3_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 227) || (temp_col_blk == 235) || (temp_col_blk == 243) || (temp_col_blk == 251))   C0_BANK3_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 4    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   4) || (temp_col_blk ==  12) || (temp_col_blk ==  20) || (temp_col_blk ==  28))   C0_BANK4_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  36) || (temp_col_blk ==  44) || (temp_col_blk ==  52) || (temp_col_blk ==  60))   C0_BANK4_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  68) || (temp_col_blk ==  76) || (temp_col_blk ==  84) || (temp_col_blk ==  92))   C0_BANK4_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 100) || (temp_col_blk == 108) || (temp_col_blk == 116) || (temp_col_blk == 124))   C0_BANK4_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 132) || (temp_col_blk == 140) || (temp_col_blk == 148) || (temp_col_blk == 156))   C0_BANK4_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 164) || (temp_col_blk == 172) || (temp_col_blk == 180) || (temp_col_blk == 188))   C0_BANK4_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 196) || (temp_col_blk == 204) || (temp_col_blk == 212) || (temp_col_blk == 220))   C0_BANK4_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 228) || (temp_col_blk == 236) || (temp_col_blk == 244) || (temp_col_blk == 252))   C0_BANK4_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 5    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   5) || (temp_col_blk ==  13) || (temp_col_blk ==  21) || (temp_col_blk ==  29))   C0_BANK5_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  37) || (temp_col_blk ==  45) || (temp_col_blk ==  53) || (temp_col_blk ==  61))   C0_BANK5_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  69) || (temp_col_blk ==  77) || (temp_col_blk ==  85) || (temp_col_blk ==  93))   C0_BANK5_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 101) || (temp_col_blk == 109) || (temp_col_blk == 117) || (temp_col_blk == 125))   C0_BANK5_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 133) || (temp_col_blk == 141) || (temp_col_blk == 149) || (temp_col_blk == 157))   C0_BANK5_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 165) || (temp_col_blk == 173) || (temp_col_blk == 181) || (temp_col_blk == 189))   C0_BANK5_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 197) || (temp_col_blk == 205) || (temp_col_blk == 213) || (temp_col_blk == 221))   C0_BANK5_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 229) || (temp_col_blk == 237) || (temp_col_blk == 245) || (temp_col_blk == 253))   C0_BANK5_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 6    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   6) || (temp_col_blk ==  14) || (temp_col_blk ==  22) || (temp_col_blk ==  30))   C0_BANK6_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  38) || (temp_col_blk ==  46) || (temp_col_blk ==  54) || (temp_col_blk ==  62))   C0_BANK6_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  70) || (temp_col_blk ==  78) || (temp_col_blk ==  86) || (temp_col_blk ==  94))   C0_BANK6_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 102) || (temp_col_blk == 110) || (temp_col_blk == 118) || (temp_col_blk == 126))   C0_BANK6_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 134) || (temp_col_blk == 142) || (temp_col_blk == 150) || (temp_col_blk == 158))   C0_BANK6_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 166) || (temp_col_blk == 174) || (temp_col_blk == 182) || (temp_col_blk == 190))   C0_BANK6_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 198) || (temp_col_blk == 206) || (temp_col_blk == 214) || (temp_col_blk == 222))   C0_BANK6_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 230) || (temp_col_blk == 238) || (temp_col_blk == 246) || (temp_col_blk == 254))   C0_BANK6_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    //-----------------------------------------------------------------   
                    //----------------------- BANK 7    -------------------------------   
                    //-----------------------------------------------------------------   
   
                    if ((temp_col_blk ==   7) || (temp_col_blk ==  15) || (temp_col_blk ==  23) || (temp_col_blk ==  31))   C0_BANK7_CHUNK0_LB3[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  39) || (temp_col_blk ==  47) || (temp_col_blk ==  55) || (temp_col_blk ==  63))   C0_BANK7_CHUNK0_LB2[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk ==  71) || (temp_col_blk ==  79) || (temp_col_blk ==  87) || (temp_col_blk ==  95))   C0_BANK7_CHUNK0_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 103) || (temp_col_blk == 111) || (temp_col_blk == 119) || (temp_col_blk == 127))   C0_BANK7_CHUNK0_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
    
                    if ((temp_col_blk == 135) || (temp_col_blk == 143) || (temp_col_blk == 151) || (temp_col_blk == 159))   C0_BANK7_CHUNK1_LB0[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 167) || (temp_col_blk == 175) || (temp_col_blk == 183) || (temp_col_blk == 191))   C0_BANK7_CHUNK1_LB1[temp_col_blk_LR][temp_even_odd] ++  ;   
                    if ((temp_col_blk == 199) || (temp_col_blk == 207) || (temp_col_blk == 215) || (temp_col_blk == 223))   C0_BANK7_CHUNK1_LB2[temp_col_blk_LR][temp_even_odd] ++  ;    
                    if ((temp_col_blk == 231) || (temp_col_blk == 239) || (temp_col_blk == 247) || (temp_col_blk == 255))   C0_BANK7_CHUNK1_LB3[temp_col_blk_LR][temp_even_odd] ++  ;    
   
                    for (xl2d01 = 0 ; xl2d01 < 2 ; xl2d01++)                 
                    {   
                        for (xl2d02 = 0 ; xl2d02 < 2 ; xl2d02++)    
	                {   
                           // Bank 7   
   	                   if (C0_BANK7_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK7_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_7 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 6   
   	                   if (C0_BANK6_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK6_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_6 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 5   
   	                   if (C0_BANK5_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK5_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_5 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 4   
   	                   if (C0_BANK4_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK4_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_4 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 3   
   	                   if (C0_BANK3_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK3_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_3 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 2   
   	                   if (C0_BANK2_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK2_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_2 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 1   
   	                   if (C0_BANK1_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK1_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_1 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
                           // Bank 0   
   	                   if (C0_BANK0_CHUNK0_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK0_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK0_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK0_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_0 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK1_LB0[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_0 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_0 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK1_LB1[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_1 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_1 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK1_LB2[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_2 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_2 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
   	                   if (C0_BANK0_CHUNK1_LB3[xl2d01][xl2d02] > 1) {   
  		                  if (xl2d01 == 0) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_3 LEFTARRAY  (NOT REPAIRABLE) ##########....\n\n");    
  		                  if (xl2d01 == 1) printf("########### 2 even or 2 odd column solutions in BANK_0 CHUNK_1 LARGEBLOCK_3 RIGHTARRAY (NOT REPAIRABLE) ##########....\n\n");    
		                  Clear_Variables();   
 		                  return ((int) 2);       
                           }   
 	                }	     
                    }         
		}//## End of solntype Col##   
	  	break; //## End of L2Data Core 0 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_11 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 9:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);		   
 		   
 		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{		   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) == 0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) == 0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
		       
 		}//## End of solntype Col##   
	  	break; //## End of T512_11 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_12 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 10:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);		   
		   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{		   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		      
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) == 0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) == 0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
   		   
		}//## End of solntype Col##   
	  	break; //## End of T512_12 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_13 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 11:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);				   
		   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) >  0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) >  0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
  		   
		}//## End of solntype Col##   
	  	break; //## End of T512_13 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_21 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 25:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);				   
		   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) >  0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) >  0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
  		   
		}//## End of solntype Col##   
	  	break; //## End of T512_21 Section   
   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_22 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
 		case 26:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);				   
		   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) >  0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) >  0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) == 0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
  		   
		}//## End of solntype Col##   
	  	break; //## End of T512_22 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					T512_23 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 27:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
 		     printf("########### Solution is row solution (NOT REPAIRABLE) ##########....\n\n");    
		     Clear_Variables();   
 		     return ((int) 4);				   
		   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
		    if (solnvalue < 0 && solnvalue > 399) {   
 		          printf("########### Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
 		    // FOR TOP BANK   
		    if (solnvalue >= 0 && solnvalue <= 199) {   
		             if ((solnvalue % 2) == 0) Even_Column_TOP++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_TOP++;   
		    }   
		    // FOR BOTTOM BANK   
		    if (solnvalue >= 200 && solnvalue <= 399) {   
		             if ((solnvalue % 2) == 0) Even_Column_BOT++ ;   
		             if ((solnvalue % 2) >  0) Odd_Column_BOT++;   
		    }   
		       
		    if (Even_Column_TOP > 1 || Even_Column_BOT > 1) {   
 		          printf("########### 2 EVEN column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 2);		       
		    }   
		    if (Odd_Column_TOP > 1 || Odd_Column_BOT > 1) {   
 		          printf("########### 2 ODD column solutions (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 3);		       
		    }   
  		   
		}//## End of solntype Col##   
	  	break; //## End of T512_23 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					Dcache Core 0 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 7:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
                    int32 dca01 , dca02;   
                    int32 temp_r_blk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_group = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 2047) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                       
                    temp_r_blk_index = (solnvalue / 128) ;                                 //  ranging 0-15   
                    temp_group = (temp_r_blk_index / 2) ;                                  //  ranging 0-7   
                    temp_value = (solnvalue % 128) ;                                       //  ranging 0-127                      
                    if (!(temp_group % 2))   temp_value = ((temp_value & 0x7F) ^ 0x7F) ;   //  reversed row order   
                    if (temp_value % 2)      temp_odd_even = 1 ;                           //  even = 0 , odd = 1   
   
                    Dcache_0_Row_Odd_Even_Check[temp_r_blk_index][temp_odd_even] ++;       //  increament   
   
                    for (dca01 = 0 ; dca01 < 16 ; dca01++)                 
                    {   
                        for (dca02 = 0 ; dca02 < 2 ; dca02++)    
                        {   
  	                    if (Dcache_0_Row_Odd_Even_Check[dca01][dca02] > 1)   {   
 		                  if (dca02 % 2)    printf("########### 2 ODD Row Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca01");    
 		                  if (!(dca02 % 2)) printf("########### 2 EVEN Row Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca01");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 dca03, dca04;   
                    int32 temp_c_blk_index = 0;   
                    int32 temp_c_subblk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 4607) {   
 		          printf("########### Column Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
   
                    temp_c_blk_index = (solnvalue / 288) ;                                       //  ranging 0-15   
                    temp_c_subblk_index = (solnvalue / 144) ;                                    //  ranging 0-31   
                    temp_value = (solnvalue % 144) ;                                             //  ranging 0-143                   
                    if (!(temp_c_subblk_index % 2))   temp_value = (143-temp_value) ;            //  reversed col order   
                    if (temp_value % 2)               temp_odd_even = 1 ;                        //  even = 0 , odd = 1   
    
                    Dcache_0_Col_Odd_Even_Check[temp_c_blk_index][temp_odd_even] ++;             //  increament   
   
                    for (dca03 = 0 ; dca03 < 16 ; dca03++)                 
                    {   
                        for (dca04 = 0 ; dca04 < 2 ; dca04++)    
                        {   
  	                    if (Dcache_0_Col_Odd_Even_Check[dca03][dca04] > 1)   {   
 		                  if (dca04 % 2)    printf("########### 2 ODD Col Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca03");    
 		                  if (!(dca04 % 2)) printf("########### 2 EVEN Col Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca03");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }      
      
		}//## End of solntype Col##   
	  	break; //## End of D_Cache_C0 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					Dcache Core 1 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 23:   
 	       	      
                if (solntype==EVM_RowSoln)     
	        {   
                    int32 dca01 , dca02;   
                    int32 temp_r_blk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_group = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 2047) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                       
                    temp_r_blk_index = (solnvalue / 128) ;                                 //  ranging 0-15   
                    temp_group = (temp_r_blk_index / 2) ;                                  //  ranging 0-7   
                    temp_value = (solnvalue % 128) ;                                       //  ranging 0-127                      
                    if (!(temp_group % 2))   temp_value = ((temp_value & 0x7F) ^ 0x7F) ;   //  reversed row order   
                    if (temp_value % 2)      temp_odd_even = 1 ;                           //  even = 0 , odd = 1   
   
                    Dcache_1_Row_Odd_Even_Check[temp_r_blk_index][temp_odd_even] ++;       //  increament   
   
                    for (dca01 = 0 ; dca01 < 16 ; dca01++)                 
                    {   
                        for (dca02 = 0 ; dca02 < 2 ; dca02++)    
                        {   
  	                    if (Dcache_1_Row_Odd_Even_Check[dca01][dca02] > 1)   {   
 		                  if (dca02 % 2)    printf("########### 2 ODD Row Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca01");    
 		                  if (!(dca02 % 2)) printf("########### 2 EVEN Row Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca01");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
   
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 dca03, dca04;   
                    int32 temp_c_blk_index = 0;   
                    int32 temp_c_subblk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 4607) {   
 		          printf("########### Column Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
   
                    temp_c_blk_index = (solnvalue / 288) ;                                       //  ranging 0-15   
                    temp_c_subblk_index = (solnvalue / 144) ;                                    //  ranging 0-31   
                    temp_value = (solnvalue % 144) ;                                             //  ranging 0-143                   
                    if (!(temp_c_subblk_index % 2))   temp_value = (143-temp_value) ;            //  reversed col order   
                    if (temp_value % 2)               temp_odd_even = 1 ;                        //  even = 0 , odd = 1   
    
                    Dcache_1_Col_Odd_Even_Check[temp_c_blk_index][temp_odd_even] ++;             //  increament   
   
                    for (dca03 = 0 ; dca03 < 16 ; dca03++)                 
                    {   
                        for (dca04 = 0 ; dca04 < 2 ; dca04++)    
                        {   
  	                    if (Dcache_1_Col_Odd_Even_Check[dca03][dca04] > 1)   {   
 		                  if (dca04 % 2)    printf("########### 2 ODD Col Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca03");    
 		                  if (!(dca04 % 2)) printf("########### 2 EVEN Col Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, dca03");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }      
   
		}//## End of solntype Col##   
	  	break; //## End of D_Cache_C1 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					Icache Core 0 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 8:   
   
              if (solntype==EVM_RowSoln)     
	        {   
                    int32 ica01, ica02;   
                    int32 temp_r_blk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_group = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 1535) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                       
                    temp_r_blk_index = (solnvalue / 128) ;                                 //  ranging 0-11   
                    temp_group = (temp_r_blk_index / 2) ;                                  //  ranging 0-5   
                    temp_value = (solnvalue % 128) ;                                       //  ranging 0-127                      
                    if (!(temp_group % 2))   temp_value = ((temp_value & 0x7F) ^ 0x7F) ;   //  reversed row order   
                    if (temp_value % 2)      temp_odd_even = 1 ;                           //  even = 0 , odd = 1   
   
                    Icache_0_Row_Odd_Even_Check[temp_r_blk_index][temp_odd_even] ++;       //  increament   
   
                    for (ica01 = 0 ; ica01 < 12 ; ica01++)                 
                    {   
                        for (ica02 = 0 ; ica02 < 2 ; ica02++)    
                        {   
  	                    if (Icache_0_Row_Odd_Even_Check[ica01][ica02] > 1)   {   
 		                  if (ica02 % 2)    printf("########### 2 ODD Row Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica01");    
 		                  if (!(ica02 % 2)) printf("########### 2 EVEN Row Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica01");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
    
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 ica03, ica04;   
                    int32 temp_c_blk_index = 0;   
                    int32 temp_c_subblk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 6143) {   
 		          printf("########### Column Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
   
                    temp_c_blk_index = (solnvalue / 512) ;                                       //  ranging 0-11   
                    temp_c_subblk_index = (solnvalue / 256) ;                                    //  ranging 0-23   
                    temp_value = (solnvalue % 256) ;                                             //  ranging 0-255                      
                    if (!(temp_c_subblk_index % 2))   temp_value = ((temp_value & 0xFF) ^ 0xFF) ;//  reversed col order   
                    if (temp_value % 2)               temp_odd_even = 1 ;                        //  even = 0 , odd = 1   
    
                    Icache_0_Col_Odd_Even_Check[temp_c_blk_index][temp_odd_even] ++;             //  increament   
   
                    for (ica03 = 0 ; ica03 < 12 ; ica03++)                 
                    {   
                        for (ica04 = 0 ; ica04 < 2 ; ica04++)    
                        {   
  	                    if (Icache_0_Col_Odd_Even_Check[ica03][ica04] > 1)   {   
 		                  if (ica04 % 2)    printf("########### 2 ODD Col Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica03");    
 		                  if (!(ica04 % 2)) printf("########### 2 EVEN Col Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica03");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
   
		}//## End of solntype Col##   
    
	  	break; //## End of I_Cache_C0 Section   
		   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
		//                  					Icache Core 1 Section   
		//######################################################################################################################   
		//######################################################################################################################   
		//######################################################################################################################   
  		case 24:   
 	       	      
              if (solntype==EVM_RowSoln)     
	        {   
                    int32 ica01, ica02;   
                    int32 temp_r_blk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_group = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 1535) {   
 		          printf("########### Row Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
                       
                    temp_r_blk_index = (solnvalue / 128) ;                                 //  ranging 0-11   
                    temp_group = (temp_r_blk_index / 2) ;                                  //  ranging 0-5   
                    temp_value = (solnvalue % 128) ;                                       //  ranging 0-127                      
                    if (!(temp_group % 2))   temp_value = ((temp_value & 0x7F) ^ 0x7F) ;   //  reversed row order   
                    if (temp_value % 2)      temp_odd_even = 1 ;                           //  even = 0 , odd = 1   
   
                    Icache_1_Row_Odd_Even_Check[temp_r_blk_index][temp_odd_even] ++;       //  increament   
   
                    for (ica01 = 0 ; ica01 < 12 ; ica01++)                 
                    {   
                        for (ica02 = 0 ; ica02 < 2 ; ica02++)    
                        {   
  	                    if (Icache_1_Row_Odd_Even_Check[ica01][ica02] > 1)   {   
 		                  if (ica02 % 2)    printf("########### 2 ODD Row Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica01");    
 		                  if (!(ica02 % 2)) printf("########### 2 EVEN Row Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica01");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
    
		}//## End of solntype Row##   
		   
		if (solntype==EVM_ColSoln)   
		{   
                    int32 ica03, ica04;   
                    int32 temp_c_blk_index = 0;   
                    int32 temp_c_subblk_index = 0;   
                    int32 temp_value = 0;   
                    int32 temp_odd_even = 0;   
    
		    if (solnvalue < 0 && solnvalue > 6143) {   
 		          printf("########### Column Solution is out of range (NOT REPAIRABLE) ##########....\n\n");    
		          Clear_Variables();   
 		          return ((int) 1);   
 		    }   
   
                    temp_c_blk_index = (solnvalue / 512) ;                                       //  ranging 0-11   
                    temp_c_subblk_index = (solnvalue / 256) ;                                    //  ranging 0-23   
                    temp_value = (solnvalue % 256) ;                                             //  ranging 0-255                      
                    if (!(temp_c_subblk_index % 2))   temp_value = ((temp_value & 0xFF) ^ 0xFF); //  reversed col order   
                    if (temp_value % 2)               temp_odd_even = 1 ;                        //  even = 0 , odd = 1   
    
                    Icache_1_Col_Odd_Even_Check[temp_c_blk_index][temp_odd_even] ++;             //  increament   
   
                    for (ica03 = 0 ; ica03 < 12 ; ica03++)                 
                    {   
                        for (ica04 = 0 ; ica04 < 2 ; ica04++)    
                        {   
  	                    if (Icache_1_Col_Odd_Even_Check[ica03][ica04] > 1)   {   
 		                  if (ica04 % 2)    printf("########### 2 ODD Col Solutions in this one sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica03");    
 		                  if (!(ica04 % 2)) printf("########### 2 EVEN Col Solutions in thisone sub-block %d (NOT REPAIRABLE) ##########....\n\n, ica03");    
		                  Clear_Variables();   
 		                  return ((int) 2);   
   
                            }   
  	                }	     
                    }         
   
		}//## End of solntype Col##   
	  	break; //## End of I_Cache_C1 Section		   
		   
                default:  printf("\nWarning: No Valid BlockId....");   
                 return ((int32) 8);   
		     
	       //## End of Switch ##   
	  	}   
    } //## End of solution Loop##   
      printf("Solution Check called  = %s IS STILL REPAIRABLE\n",BMC -> GetFullName ());   
   
    Clear_Variables();   
          
   }//## End of if repairable ##   
   return(( int )0 ); // default return.  Need to be replaced by programmer   
      
} // SolChkAssign::Execute */   
   
//------------------------------------------------------------------------------   
void SolChkAssign::StartUp( void )   
{   
} // SolChkAssign::StartUp */   
   
//------------------------------------------------------------------------------   
boolean SolChkAssign::ParamCheck( void )   
{   
   return(( boolean )TRUE );  // default return; need to be replaced by programmer   
} // SolChkAssign::ParamCheck */   
   
//------------------------------------------------------------------------------   
void SolChkAssign::Reset( void )   
{   
} // SolChkAssign::Reset */   
   
//------------------------------------------------------------------------------   
const char* SolChkAssign::CompileDate( void )   
{   
   return( __DATE__ " " __TIME__ );   
} // SolChkAssign::CompileDate */   
