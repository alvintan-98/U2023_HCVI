////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  ScopeControl.h
//
// Purpose: Library functions to control the scope and other bench instrument(s).
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------

#include "primitives.h"

extern boolean EVc_InstrumentWriteGpib(int GpibAdr, const char* command, int bytes, int eoi_end = FALSE);

extern boolean EVc_InstrumentReadGpib(int GpibAdr, char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE);

extern boolean EVc_Channel1_Osc    (int GpibAdr);
extern boolean EVc_Channel2_Osc    (int GpibAdr);
extern boolean EVc_Channel3_Osc    (int GpibAdr);
extern int     EVc_Init_Osci       (int GpibAdr);
extern int     EVc_Trigger_Channel (int GpibAdr);
extern float   EVc_Ch1_Freq_Osc    (int GpibAdr);
extern float   EVc_Ch1_Period_Osc  (int GpibAdr);
extern float   EVc_Ch1_PosWidth_Osc(int GpibAdr);
extern float   EVc_Ch1_RiseTime_Osc(int GpibAdr);
extern float   EVc_Ch1_FallTime_Osc(int GpibAdr);
extern float   EVc_Ch2_Freq_Osc    (int GpibAdr);
extern float   EVc_Ch2_Period_Osc  (int GpibAdr);
extern float   EVc_Ch2_PosWidth_Osc(int GpibAdr);
extern float   EVc_Ch2_RiseTime_Osc(int GpibAdr);
extern float   EVc_Ch2_FallTime_Osc(int GpibAdr);
extern float   EVc_Ch3_Freq_Osc    (int GpibAdr);
extern float   EVc_Ch3_Period_Osc  (int GpibAdr);
extern float   EVc_Ch3_PosWidth_Osc(int GpibAdr);
extern float   EVc_Ch3_RiseTime_Osc(int GpibAdr);
extern float   EVc_Ch3_FallTime_Osc(int GpibAdr);
extern float   EVc_Ch4_Freq_Osc    (int GpibAdr);
extern float   EVc_Ch4_PosWidth_Osc(int GpibAdr);
extern float   EVc_Ch4_RiseTime_Osc(int GpibAdr);
extern float   EVc_Ch2_Freq_Prescale(int GpibAdr);
extern float   EVc_Ch2_Period_Prescale(int GpibAdr);
extern void    EVc_Ch4_Set_Up(int GpibAdr);
extern void    EVc_Ch4_25MHzScale_Osc (int GpibAdr);

