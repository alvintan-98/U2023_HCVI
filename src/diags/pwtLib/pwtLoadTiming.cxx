//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagLoadTiming.cxx
// Created: Sep 22, 2004
// Description:
//
#include <pwtLoadTiming.hxx>
#include <rtts_stubs.h>
#include <tester_struct.h>  //For ev_ts
#include <etic/EVe_WriteFloat.hxx>
#include <etic/EVe_WriteInt.hxx>

int32 pwtLoadTiming::floatToInt_pin (double inFloat)
{
   if (pin_LSB == TR_NO_FLOAT)  initLSBs();
   return(int32((inFloat / pin_LSB) + .5));
};

int32 pwtLoadTiming::floatToInt_per (double inFloat)
{
   if (per_LSB == TR_NO_FLOAT)  initLSBs();
   return(int32((inFloat / per_LSB) + .5));
};

void pwtLoadTiming::initLSBs()
{
   double base_freq;
   int32 Err;
   //base_per_val is the number of 1Hz ticks away from 250MHz
   //Since the register is programmed in mHz we'll convert the value to Hz
   double base_per_val = (double) (tr_read_int(TPA_0, BASE_PER, ~0, &Err) / 10);

   if (base_per_val > 39062500)
   {
      printf("***** WARNING ***** You have exceeded the maximum value of 39063500 for the base_per register!\n");
      printf("                    The base_per register will be programmed to it's maximum value\n");
      base_per_val = 39062500;
   }
   int32 tester_type = ev_ts -> UserConfig.GetTesterType();

   if (tester_type == EVX_VX6)
   {
      base_freq  = (49998080.07 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x1000;  // 4.883pS
      per_LSB  = (1 / base_freq) / 0x400;  // 19.53125pS
   }
   else if (tester_type == EVX_FX1)
   {
      base_freq  = (49998080.07 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x400;  // 19.53125pS
      per_LSB  = (1 / base_freq) / 0x400;  // 19.53125pS

   }
   else
   {
      printf("*********** ERROR!!!!! read unrecognized tester type of 0x%X from UserConfig!!!!! ***********\n", tester_type);
      //Set base to same as older VX4 - just so things won't be uninitialized.
      base_freq  = (39062500.0 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x1000;  // 6.25pS
      per_LSB  = (1 / base_freq) / 0x400;  // 25.0pS
  }
}

//
// FX1 API for loading timesets.
// Those nifty register exceptions don't exist for the FX1 style TGD / TGR registers, so
// we have to go to a bit more trouble to apply calibration factors correctly.
void pwtLoadTiming::timeset( evc_Pgid pin_group, int32 ts_num,
                          double d1_in, int32 d1_event,
                          double d2_in, int32 d2_event,
                          double d3_in, int32 d3_event,
                          double d4_in, int32 d4_event,
                          double r1_in, int32 r1_event,
                          double r2_in, int32 r2_event,
                          double r3_in, int32 r3_event,
                          double r4_in, int32 r4_event)
{
   int32 tester_type = ev_ts -> UserConfig.GetTesterType();

   int tsnum_write_prot = (tester_type == EVX_VX6 || tester_type == EVX_FX1) ? 0x80 : 0x40;

   write_int (FATSPTR, pin_group, ts_num | tsnum_write_prot);   //Set TS pointer

   if (calibrated)
   {
      if (d1_in != -1)
         switch (d1_event)
         {
            case T1_HIGH:     write_float(FATG1_H,     pin_group, d1_in); break;
            case T1_LOW:      write_float(FATG1_L,     pin_group, d1_in); break;
            case T1_ON_HIGH:  write_float(FATG1_ON_H,  pin_group, d1_in); break;
            case T1_ON_LOW:   write_float(FATG1_ON_L,  pin_group, d1_in); break;
            case T1_NOA:      write_float(FATG1_DNOA,  pin_group, d1_in); break;
            case -1:          write_float(FATG1_DWC,   pin_group, d1_in); break;
         }
      if (r1_in != -1)
         switch (r1_event)
         {
            case T1_NOA:      write_float(FATG1_RNOA,  pin_group, r1_in); break;
            case T1_ON:       write_float(FATG1_ON,    pin_group, r1_in); break;
            case T1_OFF:      write_float(FATG1_OFF,   pin_group, r1_in); break;
            case T1_OW_LOW:   write_float(FATG1_OW_L,  pin_group, r1_in); break;
            case T1_OW_HIGH:  write_float(FATG1_OW_H,  pin_group, r1_in); break;
            case T1_ES1_LOW:  write_float(FATG1_ES1L,  pin_group, r1_in); break;
            case T1_ES1_HIGH: write_float(FATG1_ES1H,  pin_group, r1_in); break;
            case -1:          write_float(FATG1_RWC,   pin_group, r1_in); break;
         }
      if (d2_in != -1)
         switch (d2_event)
         {
            case T2_HIGH:     write_float(FATG2_H,     pin_group, d2_in); break;
            case T2_LOW:      write_float(FATG2_L,     pin_group, d2_in); break;
            case T2_ON_HIGH:  write_float(FATG2_ON_H,  pin_group, d2_in); break;
            case T2_ON_LOW:   write_float(FATG2_ON_L,  pin_group, d2_in); break;
            case T2_NOA:      write_float(FATG2_DNOA,  pin_group, d2_in); break;
            case -1:          write_float(FATG1_DWC,   pin_group, d1_in); break;
         }
      if (r2_in != -1)
         switch (r2_event)
         {
            case T2_NOA:      write_float(FATG2_RNOA,  pin_group, r2_in); break;
            case T2_ON:       write_float(FATG2_ON,    pin_group, r2_in); break;
            case T2_OFF:      write_float(FATG2_OFF,   pin_group, r2_in); break;
            case T2_CW:       write_float(FATG2_CW,    pin_group, r2_in); break;
            case T2_CW_L:     write_float(FATG2_CW,    pin_group, r2_in); break;
            case T2_CW_H:     write_float(FATG2_CW,    pin_group, r2_in); break;
            case T2_ES2_LOW:  write_float(FATG2_ES2L,  pin_group, r2_in); break;
            case T2_ES2_HIGH: write_float(FATG2_ES2H,  pin_group, r2_in); break;
            case -1:          write_float(FATG2_RWC,   pin_group, r2_in); break;
         }
      if (d3_in != -1)
         switch (d3_event)
         {
            case T3_HIGH:     write_float(FATG3_H,     pin_group, d3_in); break;
            case T3_LOW:      write_float(FATG3_L,     pin_group, d3_in); break;
            case T3_ON_HIGH:  write_float(FATG3_ON_H,  pin_group, d3_in); break;
            case T3_ON_LOW:   write_float(FATG3_ON_L,  pin_group, d3_in); break;
            case T3_NOA:      write_float(FATG3_DNOA,  pin_group, d3_in); break;
            case -1:          write_float(FATG3_DWC,   pin_group, d3_in); break;
         }
      if (r3_in != -1)
         switch (r3_event)
         {

            case T3_NOA:      write_float(FATG3_RNOA,  pin_group, r3_in); break;
            case T3_ON:       write_float(FATG3_ON,    pin_group, r3_in); break;
            case T3_OFF:      write_float(FATG3_OFF,   pin_group, r3_in); break;
            case T3_OW_LOW:   write_float(FATG3_OW_L,  pin_group, r3_in); break;
            case T3_OW_HIGH:  write_float(FATG3_OW_H,  pin_group, r3_in); break;
            case T3_ES1_LOW:  write_float(FATG3_ES1L,  pin_group, r3_in); break;
            case T3_ES1_HIGH: write_float(FATG3_ES1H,  pin_group, r3_in); break;
            case -1:          write_float(FATG3_RWC,   pin_group, r3_in); break;
         }
      if (d4_in != -1)
         switch (d4_event)
         {
            case T4_HIGH:     write_float(FATG4_H,     pin_group, d4_in); break;
            case T4_LOW:      write_float(FATG4_L,     pin_group, d4_in); break;
            case T4_ON_HIGH:  write_float(FATG4_ON_H,  pin_group, d4_in); break;
            case T4_ON_LOW:   write_float(FATG4_ON_L,  pin_group, d4_in); break;
            case T4_NOA:      write_float(FATG4_DNOA,  pin_group, d4_in); break;
            case -1:          write_float(FATG4_DWC,   pin_group, d4_in); break;
         }
      if (r4_in != -1)
         switch (r4_event)
         {
            case T4_NOA:      write_float(FATG4_RNOA,  pin_group, r4_in); break;
            case T4_ON:       write_float(FATG4_ON,    pin_group, r4_in); break;
            case T4_OFF:      write_float(FATG4_OFF,   pin_group, r4_in); break;
            case T4_CW:       write_float(FATG4_CW,    pin_group, r2_in); break;
            case T4_CW_L:     write_float(FATG4_CW,    pin_group, r2_in); break;
            case T4_CW_H:     write_float(FATG4_CW,    pin_group, r2_in); break;
            case T4_ES2_LOW:  write_float(FATG4_ES2L,  pin_group, r4_in); break;
            case T4_ES2_HIGH: write_float(FATG4_ES2H,  pin_group, r4_in); break;
            case -1:          write_float(FATG4_RWC,   pin_group, r4_in); break;
         }
   }
   else
   {
      if (d1_event != -1 || d2_event != -1) {
         int32 d12event = (d1_event == -1 ? 0 : d1_event) | (d2_event == -1 ? 0 : d2_event);
         write_int(TGD12EV, pin_group, d12event | 0x8000);
      }
      if (d3_event != -1 || d4_event != -1) {
         int32 d34event = (d3_event == -1 ? 0 : d3_event) | (d4_event == -1 ? 0 : d4_event);
         write_int(TGD34EV, pin_group, d34event | 0x808000);
      }
      if (r1_event != -1 || r2_event != -1) {
         int32 r12event = (r1_event == -1 ? 0 : r1_event) | (r2_event == -1 ? 0 : r2_event);
         write_int(TGR12EV, pin_group, r12event | 0x8000);
      }
      if (r3_event != -1 || r4_event != -1) {
         int32 r34event = (r3_event == -1 ? 0 : r3_event) | (r4_event == -1 ? 0 : r4_event);
         write_int(TGD34EV, pin_group, r34event | 0x808000);
      }
      if (d1_in != -1) write_int (TGD1, pin_group, floatToInt_pin(d1_in));
      if (d2_in != -1) write_int (TGD2, pin_group, floatToInt_pin(d2_in));
      if (d3_in != -1) write_int (TGD3, pin_group, floatToInt_pin(d3_in));
      if (d4_in != -1) write_int (TGD4, pin_group, floatToInt_pin(d4_in));
      if (r1_in != -1) write_int (TGR1, pin_group, floatToInt_pin(r1_in));
      if (r2_in != -1) write_int (TGR2, pin_group, floatToInt_pin(r2_in));
      if (r3_in != -1) write_int (TGR3, pin_group, floatToInt_pin(r3_in));
      if (r4_in != -1) write_int (TGR4, pin_group, floatToInt_pin(r4_in));
   }
}

//
// API for loading a period
void pwtLoadTiming::period (int32 ts_num, double period_arg)
{
   tr_write_int(TSPLTSA, -1, ts_num, 0);
   if (calibrated)
      tr_write_float(TSPER, -1, period_arg, 0);
   else
      tr_write_int(TSPER, -1, floatToInt_per(period_arg), 0);
}
