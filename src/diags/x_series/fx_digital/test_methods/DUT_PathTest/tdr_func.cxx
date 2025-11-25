//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Michael P. Bruno
// Module: char_func.cxx
// Created: Mar 12, 2007
// Description:
//

#if !defined(TDR_FUNC_HXX)
#include <tdr_func.hxx>
#include "include/tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "include/rtls_stubs.h"
#endif

void ReloadTDR_Timing(EV_Pgid Test_Pins, double T_IO, double T_25, double T_50, double T_75)
{
   LoadTiming(
      Test_Pins, 0,  //SEARCH timeset
      T_25, T1_HIGH,
      T_IO, T2_ON_LOW,
      T_75, T3_LOW,
      T_IO, T4_NOA,
      T_IO, T1_NOA,
      -1, T2_ES2_HIGH,  //SEARCH marker
      T_IO, T3_NOA,
      T_IO, T4_NOA);
   LoadTiming(
      Test_Pins, 2,  //PASS timeset
      T_25, T1_HIGH,
      T_IO, T2_ON_LOW,
      T_75, T3_LOW,
      T_IO, T4_NOA,
      T_IO, T1_NOA,
      T_50, T2_ES2_HIGH,  //PASS
      T_IO, T3_NOA,
      T_IO, T4_NOA);
#if __USE_TIMELOADER__
   TimeLoader->timeset(
      Test_Pins, 0,  //SEARCH timeset
      T_25, T1_HIGH,
      T_IO, T2_NOA,
      T_IO, T3_ON_LOW,
      T_75, T4_LOW,
      T_IO, T1_NOA,
      -1, T2_ES2_HIGH,  //SEARCH marker
      T_IO, T3_NOA,
      T_IO, T4_NOA);
   TimeLoader->timeset(
      Test_Pins, 2,  //PASS timeset
      T_25, T1_HIGH,
      T_50, T2_NOA,
      T_IO, T3_ON_LOW,
      T_75, T4_LOW,
      T_IO, T1_NOA,
      T_50, T2_ES2_HIGH,  //PASS
      T_IO, T3_NOA,
      T_IO, T4_NOA);
#endif
}  //ReloadTDR_Timing

void setRTD(EV_Pgid inPins, int32 inVal)
{
   tr_write_int(SETUP, inPins, inVal, 0);
}

void setRelays(int32 tChan, int32 setVal, boolean allPins)
{
   if (allPins)
   {
      tr_write_int(CBALL, ~0, 0x3, 0);
      tr_write_int(PERLY, ~0, setVal, 0);
      tr_write_int(CBALL, ~0, 0x2, 0);
   }
   else
      tr_write_int(PERLY, tChan, setVal, 0);  //Open DCL relay

}


int32 CMR(double d_val)
{
   return(int32((d_val + (19.53125e-12 / 4)) / 19.53125e-12));   // Add 1/4 LSB to insure period is not off by one bit
}

void LoadTiming( EV_Pgid pin_group, int32 ts_num,
                 double dt1_in, int32 dt1_event,
                 double dt2_in, int32 dt2_event,
                 double dt3_in, int32 dt3_event,
                 double dt4_in, int32 dt4_event,
                 double ct1_in, int32 ct1_event,
                 double ct2_in, int32 ct2_event,
                 double ct3_in, int32 ct3_event,
                 double ct4_in, int32 ct4_event) //,
//            boolean use_float)
{
//
   EV_Pgid temp_pin;
   int32 dmkr1, dmkr2, dmkr3, dmkr4, dt12event, dt34event;
   int32 cmkr1, cmkr2, cmkr3, cmkr4, ct12event, ct34event;
   int32 tempcnt, vld[16];

   for (tempcnt = 0; tempcnt < 16; tempcnt++)
      vld[tempcnt] = 0;

   tr_write_int(CBALL,   -1, 0x3, 0);
   tr_write_int(FATSPTR, -1, ts_num | 0x80, 0);   //Set TS pointer
   tr_write_int(CBALL,   -1, 0x2, 0);

//-1 second times mean "don't alter"; positive fractions are chopped and apply uncalibrated (raw) times
//Negative fractions are applied as calibrated (real) times <<IPB>>

   if (dt1_in != -1)    vld[0] = 1;
   if (dt1_event != -1) vld[1] = 1;
   if (dt2_in != -1)    vld[2] = 1;
   if (dt2_event != -1) vld[3] = 1;
   if (dt3_in != -1)    vld[4] = 1;
   if (dt3_event != -1) vld[5] = 1;
   if (dt4_in != -1)    vld[6] = 1;
   if (dt4_event != -1) vld[7] = 1;
   if (ct1_in != -1)    vld[8] = 1;
   if (ct1_event != -1) vld[9] = 1;
   if (ct2_in != -1)    vld[10] = 1;
   if (ct2_event != -1) vld[11] = 1;
   if (ct3_in != -1)    vld[12] = 1;
   if (ct3_event != -1) vld[13] = 1;
   if (ct4_in != -1)    vld[14] = 1;
   if (ct4_event != -1) vld[15] = 1;

   if TR_DEBUG(TIMING_CAL, BIT_1, FALSE)
   {
      printf("LoadTiming for ts %d\n", ts_num);
      if (vld[0])
         printf("T1 = %6.3f, ", dt1_in * 1e9);
      if (vld[1])
         printf("T1EV = 0x%X, ", dt1_event);
      if (vld[2])
         printf("T2 = %6.3f, ", dt2_in * 1e9);
      if (vld[3])
         printf("T2EV = 0x%X, ", dt2_event);
      if (vld[4])
         printf("T3 = %6.3f, ", dt3_in * 1e9);
      if (vld[5])
         printf("T3EV = 0x%X, ", dt3_event);
      if (vld[6])
         printf("T4 = %6.3f, ", dt4_in * 1e9);
      if (vld[7])
         printf("T4EV = 0x%X", dt4_event);
      printf("\n");
      if (vld[8])
         printf("CT1 = %6.3f, ", ct1_in * 1e9);
      if (vld[9])
         printf("CT1EV = 0x%X, ", ct1_event);
      if (vld[10])
         printf("CT2 = %6.3f, ", ct2_in * 1e9);
      if (vld[11])
         printf("CT2EV = 0x%X, ", ct2_event);
      if (vld[12])
         printf("CT3 = %6.3f, ", ct3_in * 1e9);
      if (vld[13])
         printf("CT3EV = 0x%X, ", ct3_event);
      if (vld[14])
         printf("CT4 = %6.3f, ", ct4_in * 1e9);
      if (vld[15])
         printf("CT4EV = 0x%X\n", ct4_event);
      printf("\n");
   }

   /*int32 max_pin_count	= 1;

   if ((pin_group).IsGroup())
   {
      max_pin_count = pin_group.NumPins();
      TR_DEBUG1(TIMING_CAL, BIT_18, FALSE, "Number of pins = %d", max_pin_count);
   }*/

   dt12event = dt34event = 0;
   if (vld[0]) dmkr1  = CMR(fabs(dt1_in));
   if (vld[1]) dt12event |= dt1_event;
   if (vld[2]) dmkr2  = CMR(fabs(dt2_in));
   if (vld[3]) dt12event |= dt2_event;
   if (vld[4]) dmkr3  = CMR(fabs(dt3_in));
   if (vld[5]) dt34event |= dt3_event;
   if (vld[6]) dmkr4  = CMR(fabs(dt4_in));
   if (vld[7]) dt34event |= dt4_event;
   ct12event = ct34event = 0;
   if (vld[8]) cmkr1  = CMR(fabs(ct1_in));
   if (vld[9]) ct12event |= ct1_event;
   if (vld[10]) cmkr2  = CMR(fabs(ct2_in));
   if (vld[11]) ct12event |= ct2_event;
   if (vld[12]) cmkr3  = CMR(fabs(ct3_in));
   if (vld[13]) ct34event |= ct3_event;
   if (vld[14]) cmkr4  = CMR(fabs(ct4_in));
   if (vld[15]) ct34event |= ct4_event;

/*   if (use_float)
   {
      TR_DEBUG0(TIMING_CAL, BIT_1, FALSE, "Loading Timing using write_float!");
      write_int(FATSPTR, pin_group, ts_num | 0x80);   //Set TS pointer
      if (vld[0])
         write_float(FATG1, pin_group, t1_in);
      if (vld[2])
         write_float(FATG2, pin_group, t2_in);
      if (vld[4])
         write_float(FATG3, pin_group, t3_in);
      if (vld[6])
         write_float(FATG4, pin_group, t4_in);
      if (vld[1] || vld[3])
         write_int(FATG12EV, pin_group, t12event);
      if (vld[5] || vld[7])
         write_int(FATG34EV, pin_group, t34event);
   }
   else
   {*/
      tr_write_int (FATSPTR, pin_group, ts_num | 0x80, 0);   //Set TS pointer, reset TMM map address
      if (vld[0])
         tr_write_int(TGD1,    pin_group,  dmkr1, 0);
      if (vld[2])
         tr_write_int(TGD2,    pin_group,  dmkr2, 0);
      if (vld[4])
         tr_write_int(TGD3,    pin_group,  dmkr3, 0);
      if (vld[6])
         tr_write_int(TGD4,    pin_group,  dmkr4, 0);
      if (vld[1] || vld[3])
         tr_write_int(TGD12EV, pin_group, dt12event | 0x8000, 0);
      if (vld[5] || vld[7])
         tr_write_int(TGD34EV, pin_group, dt34event | 0x808000, 0);
      if (vld[8])
         tr_write_int(TGR1,    pin_group,  cmkr1, 0);
      if (vld[10])
         tr_write_int(TGR2,    pin_group,  cmkr2, 0);
      if (vld[12])
         tr_write_int(TGR3,    pin_group,  cmkr3, 0);
      if (vld[14])
         tr_write_int(TGR4,    pin_group,  cmkr4, 0);
      if (vld[9] || vld[11])
         tr_write_int(TGR12EV, pin_group, ct12event | 0x8000, 0);
      if (vld[13] || vld[15])
         tr_write_int(TGR34EV, pin_group, ct34event | 0x808000, 0);
//   }

}  //LoadTiming

void LoadPeriod(double perval, double peroff, int32 ts_num)
{
   int32 intval = CMR(perval - peroff);

   if (ts_num == -1)
   {
      TR_DEBUG2(TIMING_CAL, BIT_1, FALSE, "Loading all period time sets with 0x%X (%6fnS)", intval, perval * 1e9);
      for (int32 tempts = 0; tempts < 64; tempts++)  //Temporary to fill all timesets.
      {
         tr_write_int(TSPLTSA, -1, tempts, 0);
         tr_write_int(TSPER, -1, CMR(perval - peroff), 0);
      }
   }
   else
   {
      TR_DEBUG3(TIMING_CAL, BIT_1, FALSE, "Loading period time set #%d with 0x%X (%6fnS)", ts_num, intval, perval * 1e9);
      tr_write_int(TSPLTSA, -1, ts_num, 0);
      tr_write_int(TSPER, -1, CMR(perval - peroff), 0);
   }
}   // LoadPeriod

void LoadPat()
{
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "LoadTimeCalPat -- ENTER");

   int32 tester_type = ev_ts -> UserConfig.GetTesterType();
  //LTXun22511 - Add delay to ensure pattern gets loaded correctly. WHY????????????
   EVt_delay(1.0, NULL, __FILE__, __LINE__);

   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(FAFMTMD, ~0, 0x300000, 0);   // Mask all fails
   tr_write_int(TGMODE, ~0, 0xA0824A00, 0);  //Turn off all vernier test bits, reset DCOMP output.
   tr_write_int(SETUP, ~0, 0x250000, 0);     //Turn off Pull-UP/DOWN modes set EVSW to 0

   //NOTE: The all-pin write is actually a all-board write so we need to
   //      write to all pins of one board.
   tr_write_int(PEMODE,  ~0, 0xA0000, 0);

   tr_write_int(SEGEN, ~0, 0x100FF, 0);  //Select all segments

   if (tester_type == EVX_VX6)
      tr_write_int(PEDVH,   ~0, 0xF0C1400, 0);  //Set up DAC reference

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   tr_write_int(CPATM1, ~0, 0x66, 0);    //Mode = Stop On Count, Ignore Fail On Count
   tr_write_int(CPASOC, ~0, 500, 0);
   tr_write_int(CPAIFC, ~0, 4, 0);
   tr_write_int(TSSMODE, ~0, 0x380, 0);  //Set ignore shutdown on fail, reset ignore fail bit
//   tr_write_int(TTMODE,   ~0, 0x20000, 0); // no auto-increment
   tr_write_int(CBALL,   ~0, 0x8, 0); // no auto-increment

   // =================================================================================
   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(FACPMA, ~0, CPM_first, 0);
   tr_write_int(FACPM, ~0, 0, 0);  //Timeset data of zero for all pins

   tr_write_int(TSCPMA, ~0, CPM_first, 0);  //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory
   tr_write_int(TSCPMA, ~0, CPM_first + 1, 0);
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To Address CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   //This code sets up a very tight repeat loop between CPM_first and CPM_last
   tr_write_int(IGSTART, ~0, CPM_first, 0);  //Start pattern
   tr_write_int(IGINS,   ~0, 0, 0);          //NO-OP
   tr_write_int(IGDAT,   ~0, 0, 0);          //NO-OP
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(IGSTART, ~0, CPM_first + 1, 0);
   tr_write_int(IGINS,   ~0, 0x2004, 0);     //JMP
   tr_write_int(IGDAT,   ~0, CPM_first, 0);  //Location 0
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(IGSTART, ~0, CPM_first, 0);  //Reset start location

   // =================================================================================
   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(FACPMA, ~0, 0x20, 0);  //Write CPM Address
   tr_write_int(FACPM,  ~0, 0x02020200, 0);   //CPM Data = TS2, TS2, TS2, TS0
   tr_write_int(FACPMA, ~0, 0x24, 0);  //Write CPM Address To 36
   tr_write_int(FACPM,  ~0, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2

   tr_write_int(TSCPMA, ~0, 0x20, 0);  //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory
   tr_write_int(TSCPMA, ~0, 0x24, 0);   //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To Address CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory

   int32 tempcnt = 0;
   for (tempcnt = 32; tempcnt < 40; tempcnt += 4)
   {
      tr_write_int(CPMPTR_D2, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(DPACM, ~0, 0x0, 0);  //Clear DPACM
   }

   for (tempcnt = 32; tempcnt < 40; tempcnt += 2)
   {
      tr_write_int(CPMPTR_APG, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(APGINS, ~0, 0x0, 0);  //Clear APGINS
   }

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   //Load sequence table for first measure pattern
   tr_write_int(DPASTR, ~0, 0x8, 0);  //Write DPM start address
   tr_write_int(SQSA, ~0, 0x80000000, 0);  //
   tr_write_int(SQSO, ~0, 0x0, 0);         //
   tr_write_int(SQCN, ~0, 0x00270020, 0);  //  Start @ 32, Stop @ 39
   tr_write_int(SQST, ~0, 0x8, 0);         //

   tr_write_int(IGSTART, ~0, 0x20, 0);  //32
   tr_write_int(IGINS, ~0, 0x8, 0);     //RPT
   tr_write_int(IGDAT, ~0, 0x64, 0);    //100
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x21, 0);  //33
   tr_write_int(IGINS, ~0, 0x180, 0);   //LC1
   tr_write_int(IGDAT, ~0, 0x18F, 0);   //399 (makes 400 search cycles total)
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x22, 0);  //33
   tr_write_int(IGINS, ~0, 0x1, 0);     //COND
   tr_write_int(IGDAT, ~0, 0x4, 0);     //NZC1
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x23, 0);  //35
   tr_write_int(IGINS, ~0, 0x104, 0);   //CJMP, DC1
   tr_write_int(IGDAT, ~0, 0x23, 0);    //ZC1 -> 35
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x24, 0);  //36
   tr_write_int(IGINS, ~0, 0x0, 0);
   tr_write_int(IGDAT, ~0, 0x0, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x25, 0);  //37
   tr_write_int(IGINS, ~0, 0x0, 0);
   tr_write_int(IGDAT, ~0, 0x0, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x26, 0);  //38
   tr_write_int(IGINS, ~0, 0x0, 0);
   tr_write_int(IGDAT, ~0, 0x0, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x27, 0);  //39
   tr_write_int(IGINS, ~0, 0x0, 0);
   tr_write_int(IGDAT, ~0, 0x0, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   // =================================================================================
   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(TSCPMA, ~0, 0x30, 0);  //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory
   tr_write_int(TSCPMA, ~0, 0x34, 0);   //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To Address CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory

   for (tempcnt = 0x30; tempcnt < 0x38; tempcnt += 4)
   {
      tr_write_int(CPMPTR_D2, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(DPACM, ~0, 0x0, 0);  //Clear DPACM
   }

   for (tempcnt = 0x30; tempcnt < 0x38; tempcnt += 2)
   {
      tr_write_int(CPMPTR_APG, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(APGINS, ~0, 0x0, 0);  //Clear APGINS
   }

   //Load sequence table for second measure/SourceSync pattern
   tr_write_int(DPASTR, ~0, 0x10, 0);  //Write DPM start address
   tr_write_int(SQSA, ~0, 0x80000000, 0);  //
   tr_write_int(SQSO, ~0, 0x0, 0);         //
   tr_write_int(SQCN, ~0, 0x00370030, 0);  //  Start @ 48, Stop @ 55

   if (tester_type == EVX_FX1)
   {
      //This pattern is to be used for the RO pulse in CompAlign
      tr_write_int(FACPMA, ~0, 0x30, 0);  //Write CPM Address
      tr_write_int(FACPM,  ~0, 0x03030304, 0);   //CPM Data = TS3, TS3, TS3, TS4
      tr_write_int(FACPMA, ~0, 0x34, 0);  //Write CPM Address To 36
      tr_write_int(FACPM,  ~0, 0x03030303, 0);   //CPM Data = TS3, TS3, TS3, TS3
   }
   else if (tester_type == EVX_VX6)
   {
      //This pattern is to be used for SourceSync cal.
      tr_write_int(FACPMA, ~0, 0x30, 0);  //Write CPM Address
      tr_write_int(FACPM,  ~0, 0x03030405, 0);   //CPM Data = TS3, TS3, TS4, TS5
      tr_write_int(FACPMA, ~0, 0x34, 0);  //Write CPM Address To 36
      tr_write_int(FACPM,  ~0, 0x06050605, 0);   //CPM Data = TS6, TS5, TS6, TS5
   }

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   if (tester_type == EVX_FX1)
   {
      //This pattern is to be used for the RO pulse in CompAlign
      tr_write_int(IGSTART, ~0, 0x30, 0);  //48
      tr_write_int(IGINS, ~0, 0x8, 0);     //RPT
      tr_write_int(IGDAT, ~0, 0x64, 0);    //100
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x31, 0);  //49
      tr_write_int(IGINS, ~0, 0x180, 0);   //LC1
      tr_write_int(IGDAT, ~0, 0x18F, 0);   //399 (makes 400 search cycles total)
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x32, 0);  //50
      tr_write_int(IGINS, ~0, 0x1, 0);     //COND
      tr_write_int(IGDAT, ~0, 0x4, 0);     //NZC1
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x33, 0);  //51
      tr_write_int(IGINS, ~0, 0x104, 0);   //CJMP, DC1
      tr_write_int(IGDAT, ~0, 0x33, 0);    //ZC1 -> 51
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x34, 0);  //52
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x35, 0);  //53
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x36, 0);  //54
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x37, 0);  //55
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);
   }
   else if (tester_type == EVX_VX6)
   {
      //This pattern is to be used for SourceSync cal.
      tr_write_int(IGSTART, ~0, 0x30, 0);  //48
      tr_write_int(IGINS, ~0, 0x180, 0);   //LC1
      tr_write_int(IGDAT, ~0, 0x190, 0);   //400
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x31, 0);  //49
      tr_write_int(IGINS, ~0, 0x1, 0);     //COND
      tr_write_int(IGDAT, ~0, 0x4, 0);     //NZC1
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x32, 0);  //50
      tr_write_int(IGINS, ~0, 0, 0);
      tr_write_int(IGDAT, ~0, 0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x33, 0);  //51
      tr_write_int(IGINS, ~0, 0x104, 0);   //CJMP, DC1
      tr_write_int(IGDAT, ~0, 0x32, 0);    //ZC1 -> 50
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x34, 0);  //52
      tr_write_int(IGINS, ~0, 0x8, 0);     //RPT
      tr_write_int(IGDAT, ~0, 0x64, 0);    //100
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x35, 0);  //53
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x36, 0);  //54
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);

      tr_write_int(IGSTART, ~0, 0x37, 0);  //55
      tr_write_int(IGINS, ~0, 0x0, 0);
      tr_write_int(IGDAT, ~0, 0x0, 0);
      tr_write_int(DPACM, ~0, 0, 0);
      tr_write_int(TSPLTSA, ~0, 0, 0);
   }

   tr_write_int(DPASTR, ~0, 0x8, 0);  //Write DPM start address
   tr_write_int(IGSTART, ~0, 0x20, 0);   //Reset pattern start

//   EVc_MiscInit();  //Do tester specific inits

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "LoadTimeCalPat -- EXIT");
}  //LoadPat


/****************************************************************************
 *                         Start the pattern                                *
 ****************************************************************************/


void StartPat()
{
   int32 trycnt = 1;
   int32 rdval;
   int32 errval, *errptr = &errval;

   do
   {
      rdval = tr_read_int(TPA_0, TSSMODE, -1, errptr) & 0x1;  //look for DOIT bit to be still set
      if (rdval == 1)
      {
//         printf("DOIT bit not clear on try #%d\n", trycnt);
         TR_DEBUG1(TIMING_CAL, BIT_4, FALSE, "DOIT bit not clear on try #%d\n", trycnt);
         tr_write_int(TSSMODE, -1, 0x2, 0);  //Attempt to clear DOIT bit
      }
      trycnt++;
   } while ((trycnt < 5) && (rdval == 1));

   if (rdval == 1)
      printf("*****ERROR***** DOIT bit won't go away!!!!!\n");

   tr_write_int(TSSMODE, -1, 3, 0);
//   EVt_delay(2e-6, NULL, __FILE__, __LINE__);  //LTXun23733 2uS delay after pattern start to allow for new PEBIB
   EVt_delay(10e-6, NULL, __FILE__, __LINE__);  //LTXun23733 2uS delay after pattern start to allow for new PEBIB
}


/****************************************************************************
 *                         Stop the Pattern                                 *
 ****************************************************************************/

void StopPat()
{
   const int32 Pattern_Poll_Count = 50;
   int32 clock = 0, busy_status;
   int32 errval, *errptr = &errval;

   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);
   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);

   while ((busy_status & EVr_AC_BUSY_BIT) && (clock <= Pattern_Poll_Count))
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      busy_status = tr_read_int(TPA_0, TSSMODE, -1, &errval);
      ++clock;
   }

   EVt_delay(0.1e-3, NULL, __FILE__, __LINE__);
   if (clock > Pattern_Poll_Count)
   {
      printf("**FAIL** - Pattern Timed Out!!!. \n");
      tr_write_int(TSSMODE, -1, 0x00A0A00A, 0);
   }
}


void SetMask(int32 maskpin, int maskval)
{
   if (maskval == 1)
   {
      tr_write_int(FAPFM, ~maskpin, 0x3 << ((maskpin % 16) * 2), 0);  // mask the pin
      tr_write_int(FAFMTMD, ~maskpin, 0x300000, 0);
   }
   else
   {
      tr_write_int(FAPFM, ~maskpin, 0x2 << ((maskpin % 16) * 2), 0);  // unmask the pin
      tr_write_int(FAFMTMD, ~maskpin, 0x200000, 0);
   }
}

//Produce a text "shmoo" plot for the pin being calibrated.
//
//The outside loop will be voltage, the inside loop will be time.
//
//  Voltage
//  ^
//  |
//  |
//  |
//  +-------> Time
//
//
//
//
//
void RunShmooPlot
(int32 channel,
// reg_names search_mkr,
 int32 voltsteps,       //Default to 25
 tr_float_t voltstart,  //Default to -100mV
 tr_float_t voltstop,   //Default to +3.5V
 int32 timesteps,       //Default to 50
 tr_float_t timestart,  //Default to 120nS
 tr_float_t timestop,   //Default to 160nS
 int32 shmootype,       //Default to EVc_LBTP_TDR
 int32 voltsel,
 boolean plot_trans,
 boolean plot_grid,
 boolean dump_pf)
{
   int32 VSteps = voltsteps;
   tr_float_t VStart = voltstart;
   tr_float_t VStop = voltstop;
   int32 TSteps = timesteps;
   tr_float_t TStart = timestart;
   tr_float_t TStop = timestop;
   tr_float_t voltval, timeval;
   int32 /*dummy_rd,*/ fail_cnt, voltcnt, timecnt;
   char pfres[1024][1024];
   int fcsave[1024][1024];
   EV_Pgid temp_pin = TCH(channel);
   int32 errval, *errptr = &errval;

   reg_names search_mkr = TGR2;

   printf("  Begin Test Shmoo Plot For Channel %4d\n", channel);

   if ((TR_SymbolExists("ShmooVolt_START")) || (TR_SymbolExists("ShmooTime_START")))
   {
      BaseSymbol *symb;
      Expr *ee;

      symb = TR_FindSymbol ("ShmooVolt_START");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            VStart = ee->GetValue();
         printf("Found Volt_START OP-VAR of value %8.4fV\n", VStart);
      }

      symb = TR_FindSymbol ("ShmooVolt_STOP");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            VStop = ee->GetValue();
         printf("Found Volt_STOP OP-VAR of value %8.4fV\n", VStop);
      }

      symb = TR_FindSymbol ("ShmooVolt_STEPS");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            VSteps = (int)ee->GetValue();
         printf("Found Volt_STEPS OP-VAR of value %d\n", VSteps);
      }

      symb = TR_FindSymbol ("ShmooTime_START");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            TStart = ee->GetValue();
         printf("Found Time_START OP-VAR of value %10.6fnS\n", TStart * 1e9);
      }
      symb = TR_FindSymbol ("ShmooTime_STOP");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            TStop = ee->GetValue();
         printf("Found Time_STOP OP-VAR of value %10.6fnS\n", TStop * 1e9);
      }
      symb = TR_FindSymbol ("ShmooTime_STEPS");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            TSteps = (int)ee->GetValue();
         printf("Found Time_STEPS OP-VAR of value %d\n", TSteps);
      }
   }

   double vstep_size = (VStop - VStart) / VSteps;
   double tstep_size = (TStop - TStart) / TSteps;
   printf("  Voltage START = %5.2f, Voltage STOP = %5.2f, VSteps = %d, VStep size = %fV\n",
          VStart, VStop, VSteps, vstep_size);
   printf("  Time START = %5.2f,    Time STOP = %5.2f,    TSteps = %d, TStep size = %fpS\n\n",
          TStart * 1e9, TStop * 1e9, TSteps, tstep_size * 1e12);

   if ((VSteps > 1024) || (TSteps > 1024))
      return;

   //Clear out array
   for (voltcnt = 0; voltcnt < VSteps; voltcnt++)
      for (timecnt = 0; timecnt < TSteps; timecnt++)
      {
         pfres[voltcnt][timecnt] = ' ';
         fcsave[voltcnt][timecnt] = -1;
      }

   const tr_float_t voltinc = (VStop - VStart) / VSteps;
   const tr_float_t timeinc = (TStop - TStart) / TSteps;

   //Take data points for shmoo
   SetMask(temp_pin, 0);
   voltval = VStart;
   for (voltcnt = 0; voltcnt < VSteps; voltcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (voltsel == EVc_USE_CVH)
         tr_write_float(PECVH, ~channel, voltval, 0);
      else
         tr_write_float(PECVL, ~channel, voltval, 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay to allow level to settle.

      timeval = TStart;
      for (timecnt = 0; timecnt < TSteps; timecnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         tr_write_int(FATSPTR, ~channel, 0x80, 0);  //Set to "SEARCH" timeset
         tr_write_float(search_mkr, ~channel, timeval, 0);

         StartPat();
         /*dummy_rd =*/ read_int(TSFS, TCH(0), __FILE__, __LINE__);
         StopPat();

         fail_cnt = tr_read_int(TPA_0, PFCNT, ~channel, errptr);  //Read number of fails recorded by the pin

         //Store PASS / FAIL result in the array
         pfres[voltcnt][timecnt] = (fail_cnt < 200) ? (char)'*' : (char)' ';
         fcsave[voltcnt][timecnt] = fail_cnt;

         if ((plot_trans) && (fail_cnt <= 400))
         {
            int32 prevRes(0);
            if (timecnt == 0)
               prevRes = fail_cnt;
            else
            {
               pfres[voltcnt][timecnt] = (prevRes != fail_cnt) ? (char)'*' : (char)' ';
               prevRes = fail_cnt;
            }
         }

         if (TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
         {
            printf("SHMOO result for voltage %8.3fV (voltcnt %3d) and time %8.3fnS (timecnt %3d) = %c\n",
                   voltval, voltcnt, timeval * 1e9, timecnt, pfres[voltcnt][timecnt]);
            EV_BreakPoint("In SHMOOOOOO Loop");
         }


         timeval += timeinc;
      }  //time loop

      voltval += voltinc;
   }  //voltage loop
   SetMask(temp_pin, 1);

   int _25pct_line_drawn = FALSE;
   int _50pct_line_drawn = FALSE;
   int _75pct_line_drawn = FALSE;
   int draw_line = FALSE;
   if (dump_pf)
   {
      for (voltcnt = VSteps - 1; voltcnt > -1; voltcnt--)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         printf("          > ");
         for (timecnt = 0; timecnt < TSteps; timecnt++)
         {

            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            printf("[%3d]  ", fcsave[voltcnt][timecnt]);

            voltval = voltcnt * voltinc;
         }
         printf("\n");
      }
      return;
   }

   //Evaluate data and print shmoo
   for (voltcnt = VSteps - 1; voltcnt > -1; voltcnt--)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if ((voltcnt % 4) == 0)
         printf("%8.3fV > ", voltcnt * voltinc);
      else
         printf("          > ");
      for (timecnt = 0; timecnt < TSteps; timecnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         voltval = voltcnt * voltinc;
         if (shmootype == 0);  //dummy

         if ((!_25pct_line_drawn) && (voltval >= 0.350) && (voltval <= 0.400))
         {
            draw_line = FALSE;
            if (voltval == 0.375)
               draw_line = TRUE;
            else if ((voltval < 0.375) && (voltval >= 0.350))
               draw_line = TRUE;
            else if ((voltval > 0.375) && (voltval <= 0.400))
               draw_line = TRUE;
            if (draw_line)
            {
               if (pfres[voltcnt][timecnt] != '*')
               {
                  if (plot_grid && ((timecnt % 10) == 0))
                     printf("|");
                  else
                     printf("%c", 45);  //Print a dash at the 0.375V line
               }
               else
                  printf("*");
               if (timecnt == (TSteps - 1))
               {
                  _25pct_line_drawn = TRUE;
                  draw_line = FALSE;
               }
            }
         }
         else if ((!_50pct_line_drawn) && (voltval >= 1.475) && (voltval <= 1.525))
         {
            draw_line = FALSE;
            if (voltval == 1.5)
               draw_line = TRUE;
            else if ((voltval < 1.500) && (voltval >= 1.475))
               draw_line = TRUE;
            else if ((voltval > 1.500) && (voltval <= 1.525))
               draw_line = TRUE;
            if (draw_line)
            {
               if (pfres[voltcnt][timecnt] != '*')
               {
                  if (plot_grid && ((timecnt % 10) == 0))
                     printf("|");
                  else
                     printf("%c", 45);  //Print a dash at the 1.5V line
               }
               else
                  printf("*");
               if (timecnt == (TSteps - 1))
               {
                  _50pct_line_drawn = TRUE;
                  draw_line = FALSE;
               }
            }
         }
         else if ((!_75pct_line_drawn) && (voltval >= 1.850) && (voltval <= 1.90))
         {
            draw_line = FALSE;
            if (voltval == 1.875)
               draw_line = TRUE;
            else if ((voltval < 1.875) && (voltval >= 1.850))
               draw_line = TRUE;
            else if ((voltval > 1.875) && (voltval <= 1.90))
               draw_line = TRUE;
            if (draw_line)
            {
               if (pfres[voltcnt][timecnt] != '*')
               {
                  if (plot_grid && ((timecnt % 10) == 0))
                     printf("|");
                  else
                     printf("%c", 45);  //Print a dash at the 1.875V line
               }
               else
                  printf("*");
               if (timecnt == (TSteps - 1))
               {
                  _75pct_line_drawn = TRUE;
                  draw_line = FALSE;
               }
            }
         }
         else if (!draw_line)
         {
            if ((pfres[voltcnt][timecnt] != '*') && (plot_grid && ((timecnt % 10) == 0)))
               printf("|");
            else
               printf("%c", pfres[voltcnt][timecnt]);
         }
      }  //timecnt loop
      printf("\n");
      voltval += voltinc;
   }  //voltcnt loop

   printf("            ");  //Space over to begin horizontal tic marks.
   for (timecnt = 0; timecnt < TSteps; timecnt++)
   {
      if ((timecnt % 10) == 0)
         printf("+");
      else
         printf("^");
   }
   printf("\n\n");
}  //RunShmooPlot


#if 0 //:/vobs/diags/instruments/fxdig/check/peic_diag_funcs.cpp:654: already defined here
void ProcessRepeatInfo(double *values, int32 num_vals,
                       double *min_srch, double *max_srch,
                       double *slope_val, double *stddev_val,
                       double *ave_val)
{
   double *valptr, tmp_min, tmp_max;  //, totval = 0;
   double tmpval, first_val, last_val;
   double sum = 0.0;
   double sumsquare = 0.0;
   int32 srchcnt;

   valptr = values;
   for (srchcnt = 0; srchcnt < num_vals; srchcnt++)
   {
      tmpval = *valptr;
      sum += tmpval;
      sumsquare += (tmpval * tmpval);

      if (srchcnt == 0)
      {
         tmp_min = tmp_max = *valptr;
         first_val = fabs(*valptr);
      }
      else
      {
         if (tmp_max < *valptr)
            tmp_max = *valptr;
         if (tmp_min > *valptr)
            tmp_min = *valptr;
         if (srchcnt == (num_vals - 1))
            last_val = fabs(*valptr);
      }
      valptr ++;
   }

   *min_srch = tmp_min;
   *max_srch = tmp_max;
   //Compute slope
   *slope_val = last_val - first_val;

   //Compute standard deviation
   *stddev_val = sqrt(((num_vals * sumsquare) - (sum * sum)) / (num_vals * (num_vals - 1)));

   //Compute average
   *ave_val = sum / num_vals;
}  //EVc_TCalPrims::ProcessRepeatInfo
#endif
