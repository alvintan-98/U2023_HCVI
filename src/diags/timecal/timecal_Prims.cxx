////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Propietary.  Copyright 2005 by LTX,                 //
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
// Author: Michael P. Bruno
// Module: timecal_Prims.cxx
// Created: February 4, 2005
// Description:
//         
// History:
//            050204  -mpb- Created from VX6 file.
//            050317  -mpb- SPR 98357  Reorganize the LoadTimeCalPat function.
//            050516  -mpb- SPR 99129  Add init of default RTD factors.
//            060626  -mpb- SPR 108877 - Modify code to reduce stack usage.
//            070618  -mpb- SPR 114390 - Add clear of EMR bits to LoadTimeCalPat
//            080117  -mpb- SPR 116117 - Modify LoadTimeCalPat to support PECHD.
//            080328  -mpb- SPR 118772 - Change cal period to 200nS if PECHV cards are installed.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TESTHEADSETUP_HXX)
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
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
#include "stdarg.h"
#include "include/rtls_stubs.h"
#endif

#if !defined(RTTS_STUBS_H)
#endif

#if !defined(RTLS_STUBS_H)
#endif

#if !defined(RTUS_STUBS_H)  //For ev_name_to_reg_name
#endif

#if !defined(EVE_ACTIVESITES_HXX)
#endif

#if !defined(TIMECAL_HXX)
#include <timecal.hxx>
#endif

#if !defined(GPMATH_HXX)
#include <GPMath.hxx>
#endif

#if !defined(EV_TM_CBIT_HXX)
#endif

#if !defined(VIRTARRAY_HXX)
#endif

#include <verilogSim.hxx>

#include "DcvDlogControl.h"             // for DcvDlogControl::
#include <stdarg.h>

using namespace DCV;

CalDLOG::CalDLOG(boolean logSTDF_Data)
{
   DcvDlogControl::SetStdfEnable(logSTDF_Data);

   DLOGint.setAttributeColumnWidth(20);
   DLOGflt.setAttributeColumnWidth(20);
   DLOGflt.setUnit("S");

   HO_Test = HO_Test->create();
   HO_Error = HO_Error->create();
}

CalDLOG::~CalDLOG()
{
   if (HO_Test)  HO_Test->kill();
   if (HO_Error) HO_Error->kill();
}

void CalDLOG::
HaltOnTest(const char *ho_msg)
{
   HO_Test->now(ho_msg, NULL);
}

void CalDLOG::
HaltOnError(const char *ho_msg)
{
   HO_Error->now(ho_msg, NULL);
}

void CalDLOG::
SetParameters(double target, double upper_bound, double lower_bound)
{
   DLOGflt.setTarget(target);
   DLOGflt.setBounds(upper_bound, lower_bound);
}


boolean CalDLOG::
TestFloat(int32 chan, const char *message, double testval, const char *testDesc)
{
   return(DLOGflt.between(chan, message, testval, testDesc));
}

void CalDLOG::
SetPinFail(int32 chan)
{
   DLOGflt.fail(chan);
}

void CalDLOG::
SetTestTitle(const char *title)
{
  DLOGflt.displayTestTitle(EV_NS(title));
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EVc_TesterBoards::EVc_TesterBoards()
{
   int32 brdnum;

   tmbd_sn = TR_NO_INT;
   facb_sn = TR_NO_INT;

   for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
   {
      pec_sn[brdnum] = TR_NO_INT;
      pec_temp[brdnum] = TR_NO_FLOAT;
      Board_Type(brdnum, EVb_BD_NOT_INSTALLED);
   }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EVc_TimeCal::
EVc_TimeCal(EVc_PinAttrs &pin_attrs,
            EVc_TCalPrims &tcal_prims,
            CalDLOG *diag_dlog) :
   PinAttrs(pin_attrs),
   TCalPrims(tcal_prims),
   DLOG(diag_dlog)
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_TimeCal::EVc_TimeCal");

   T_25 = TCalPrims.GetData(EVc_T25);
   T_50 = TCalPrims.GetData(EVc_T50);
   T_75 = TCalPrims.GetData(EVc_T75);
   T_IO = TCalPrims.GetData(EVc_Pin_LSB) * 0x20;  //625pS for a 19.53pS LSB

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit EVc_TimeCal::EVc_TimeCal");
};  //TimeCal class def


EVc_TimeCal::
~EVc_TimeCal()
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_TimeCal::~EVc_TimeCal");

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit EVc_TimeCal::~EVc_TimeCal");
}  //TimeCal class destructor

boolean EVc_TimeCal::
PinToCal(int32 tchan) { return PinAttrs.GetData(EVc_PinToCal, tchan); }


boolean EVc_TimeCal::
FailBucket(int32 tchan) { return PinAttrs.GetData(EVc_FailBucket, tchan); }
void EVc_TimeCal::
FailBucket(int32 tchan, boolean inval) { PinAttrs.StuffData(EVc_FailBucket, tchan, inval);}

boolean EVc_TimeCal::
CalValid(int32 tchan) { return PinAttrs.GetData(EVc_CalValid, tchan); }
void EVc_TimeCal::
CalValid(int32 tchan, boolean inval) { PinAttrs.StuffData(EVc_CalValid, tchan, inval); }

boolean EVc_TimeCal::
MuxPin(int32 tchan) { return PinAttrs.GetData(EVc_MuxPin, tchan); }

boolean EVc_TimeCal::
DiffPin(int32 tchan) { return PinAttrs.GetData(EVc_DiffPin, tchan); }

boolean EVc_TimeCal::
LV_Pin(int32 tchan) { return PinAttrs.GetData(EVc_LV_Pin, tchan); }

boolean EVc_TimeCal::
XOR_Pin(int32 tchan) { return PinAttrs.GetData(EVc_XOR_Pin, tchan); }

#if 0
//The following is used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/04/20
boolean EVc_TimeCal::
SS_Mode4(int32 tchan)
{
    if (PinAttrs.GetData(EVc_SS_Mode, tchan) == EVs_SS_DDR_Mode4)
        return TRUE;
    else
        return FALSE;
}
#endif

boolean EVc_TimeCal::
BoardToCal(int32 brdnum) { return PinAttrs.GetData(EVc_BoardToCal, brdnum); }

int32 EVc_TimeCal::
TesterType() { return PinAttrs.GetData(EVc_TesterType); }

int32 EVc_TimeCal::
CalType() { return PinAttrs.GetData(EVc_CalType); }


double EVc_TimeCal::
Period() { return TCalPrims.GetData(EVc_Period); }

void EVc_TimeCal::
LoadPeriod (double perval, double peroff, int32 ts_num)
{ TCalPrims.EVc_LoadPeriod (perval, peroff, ts_num); }

void EVc_TimeCal::
LoadTiming( EV_Pgid pin_group, int32 ts_num,
                 double dt1_in, int32 dt1_event,
                 double dt2_in, int32 dt2_event,
                 double dt3_in, int32 dt3_event,
                 double dt4_in, int32 dt4_event,
                 double ct1_in, int32 ct1_event,
                 double ct2_in, int32 ct2_event,
                 double ct3_in, int32 ct3_event,
                 double ct4_in, int32 ct4_event )

{ TCalPrims.EVc_LoadTiming(pin_group, ts_num,
                           dt1_in, dt1_event,
                           dt2_in, dt2_event,
                           dt3_in, dt3_event,
                           dt4_in, dt4_event,
                           ct1_in, ct1_event,
                           ct2_in, ct2_event,
                           ct3_in, ct3_event,
                           ct4_in, ct4_event ); }

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


EVc_TCalPrims::
EVc_TCalPrims(EVc_PinAttrs &pin_attrs) :
   PinAttrs(pin_attrs),
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins()),
   errptr(&errval)
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_TCalPrims::EVc_TCalPrims");

   double base_freq;
   //base_per_val is the number of 1Hz ticks away from 250MHz
   //Since the register is programmed in mHz we'll convert the value to Hz
   double base_per_val = (double) (tr_read_int(TPA_0, BASE_PER, -1, errptr) / 10);
   if (base_per_val > 39062500)
   {
      printf("***** WARNING ***** You have exceeded the maximum value of 39063500 for the base_per register!\n");
      printf("                    The base_per register will be programmed to it's maximum value\n");
      base_per_val = 49998080;
   }

   int32 tester_type = ev_ts -> UserConfig.GetTesterType();

   if (tester_type == EVX_VX6)
   {
      base_freq  = (49998080.07 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x1000;  // 4.883pS
      per_LSB  = (1 / base_freq) / 0x400;  // 19.53125pS
      period = 60.0e-9;
      if (TR_DEBUG(STD_CAL, BIT_0, FALSE))
      {
         printf("base_per_val = %e\n", base_per_val);
         printf("ref clock = %7.4fMHz\n", base_freq / 1e6);
         printf("freq = %7.4fMHz\n", (base_freq / 1e6) * 32);
         printf("pin_LSB = %fpS\n", pin_LSB * 1e12);
      }
      period_offset = 0x80 * per_LSB;   //2.5nS
      T_IO = pin_LSB * 0x80;    // 800pS for a 6.25pS LSB
      T_25 = period * 0.25;   // pin_LSB * 0x200;   // Approx. 25% period
      T_50 = period * 0.50;   // pin_LSB * 0x400;   // Approx. 50% period
      T_75 = period * 0.75;   // pin_LSB * 0x600;   // Approx. 75% period
      period += per_LSB;  //Offset period by 1 LSBpS.

      _RTD_int = 0x200;
      _RTD_flt = 3.2e-9;
   }
   else if (tester_type == EVX_FX1)
   {
      //What the heck is this number: 49998080.07??????
      //Why not 50MHz exactly?????
      base_freq  = (49998080.07 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x400;  // 19.53125pS
      per_LSB  = (1 / base_freq) / 0x400;  // 19.53125pS
      period = 60.0e-9;

      int32 channel;
      pecHV_found = FALSE;
      for (channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;

         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
         {
            pecHV_found = TRUE;
            break;
         }
      }

      if (pecHV_found)
         period = 200.0e-9;

      if (TR_DEBUG(STD_CAL, BIT_0, FALSE))
      {
         printf("base_per_val = %e\n", base_per_val);
         printf("ref clock = %7.4fMHz\n", base_freq / 1e6);
         printf("freq = %7.4fMHz\n", (base_freq / 1e6) * 32);
         printf("pin_LSB = %fpS\n", pin_LSB * 1e12);
      }
      period_offset = 0x100 * per_LSB;   //5nS
      T_IO = pin_LSB * 0x10;  // 312.5pS for a 19.53pS LSB
      T_25 = period * 0.25;   // pin_LSB * 0x200;   // Approx. 25% period
      T_50 = period * 0.50;   // pin_LSB * 0x400;   // Approx. 50% period
      T_75 = period * 0.75;   // pin_LSB * 0x600;   // Approx. 75% period
      period += per_LSB;  //Offset period by 1 LSBpS.

      _RTD_int = 0x200;  //10.0nS for PECFX
      _RTD_flt = 10.0e-9;

      _RTD_HV_int = 0x500;  //25.0nS for PECHV
      _RTD_HV_flt = 25.0e-9;
   }
   else
   {
      printf("*********** ERROR!!!!! TimeCal read unrecognized tester type of 0x%X from UserConfig!!!!! ***********\n", tester_type);
      //Set base to same as older VX4 - just so things won't be uninitialized.
      base_freq  = (39062500.0 - base_per_val);
      pin_LSB    = (1 / base_freq) / 0x1000;  // 6.25pS
      per_LSB  = (1 / base_freq) / 0x400;  // 25.0pS
      period = 51.225e-9;  //Offset 51.2nS period by 1 LSB or 25pS.
      period_offset = 0x80 * per_LSB;
      T_IO = pin_LSB * 0x80;    // 800pS for a 6.25pS LSB
      T_25 = pin_LSB * 0x800;   // Approx. 25% period
      T_50 = pin_LSB * 0x1000;  // Approx. 50% period
      T_75 = pin_LSB * 0x1800;  // Approx. 75% period

  }

   if (!EVt_CONNECTED_TO_TESTER)
      VerilogSim::create();  //Initialize verilog simulator in in simulate mode

   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Exit EVc_TCalPrims::EVc_TCalPrims");
}

EVc_TCalPrims::
~EVc_TCalPrims()
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_TCalPrims::~EVc_TCalPrims");


   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit EVc_TCalPrims::~EVc_TCalPrims");
}  //TimeCal class destructor


void EVc_TCalPrims::
EVc_SetErrStrF(const char *format, ...)
{
    char temp[128];
    
    if (format)
    {
       // Create the status buffer.
       va_list args; // 32_to_64_porting
       va_start(args, format);
       vsprintf(temp, format, args);
       va_end(args);
    }

   PinAttrs.SetErrStr(temp);
}


double EVc_TCalPrims::
GetData(EVc_TCalFltData datatype)
{
   switch (datatype)
   {
      case EVc_Pin_LSB: return (pin_LSB);
      case EVc_Per_LSB: return(per_LSB);
      case EVc_Per_Off: return (period_offset);
      case EVc_Period: return(period);
//      case EVc_TG1_Default: return(TG1_default);
//      case EVc_TG2_Default: return(TG2_default);
//      case EVc_TG3_Default: return(TG3_default);
//      case EVc_TG4_Default: return(TG4_default);
      case EVc_TIO: return(T_IO);
      case EVc_T25: return(T_25);
      case EVc_T50: return(T_50);
      case EVc_T75: return(T_75);
      default:
      printf("***UNSUPPORTED GetData Type of %d! GetData(EVc_TCalFltData)\n", datatype);
      return (0);
   }
}


int32 EVc_TCalPrims::
GetDefaultRTD_Int(int32 inchan)
{
   if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFXHV)
      return(_RTD_HV_int);
   else
      return(_RTD_int);
}

double EVc_TCalPrims::
GetDefaultRTD_Flt(int32 inchan)
{
   if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFXHV)
      return(_RTD_HV_flt);
   else
      return(_RTD_flt);
}

void EVc_TCalPrims::
EVc_CalAction(EVc_TimeCalActions cal_act)
{
   switch (cal_act)
   {
      case EVc_PreCalInit:
      PreCalInit();
      break;
      case EVc_LoadTimeCalPat:
      LoadTimeCalPat();
      break;
      case EVc_StartPat:
      StartPat();
      break;
      case EVc_StopPat:
      StopPat();
      break;
      default:
      printf("***EVc_TCalPrims::EVc_TimeCalActions  Unsuppored EVc_TimeCalActions type of %d! EVc_CalAction(EVc_TimeCalActions cal_act)\n", cal_act);
      break;
   }
}  //EVc_TCalPrims::EVc_CalAction


int32 EVc_TCalPrims:: 
EVc_CMR(double d_val, EVc_TimeTypes tm)
{
   switch (tm)
   {
      case EVc_PinTime:
      return(int32((d_val + (pin_LSB / 4)) / pin_LSB));   // Add 1/4 LSB to insure period is not off by one bit
      case EVc_PerTime:
      return(int32((d_val + (per_LSB / 4)) / per_LSB));
   }
   return 0;
}


void EVc_TCalPrims:: 
EVc_LoadPeriod(double perval, double peroff, int32 ts_num) 
{
   int32 intval = EVc_CMR(perval - peroff, EVc_PerTime);

   if (ts_num == -1)
   {
      TR_DEBUG2(TIMING_CAL, BIT_1, FALSE, "Loading all period time sets with 0x%X (%6fnS)", intval, perval * 1e9);
      for (int32 tempts = 0; tempts < 64; tempts++)  //Temporary to fill all timesets.
      {
         tr_write_int(TSPLTSA, -1, tempts, 0);
         tr_write_int(TSPER, -1, EVc_CMR(perval - peroff, EVc_PerTime), 0);
      }
   }
   else
   {
      TR_DEBUG3(TIMING_CAL, BIT_1, FALSE, "Loading period time set #%d with 0x%X (%6fnS)", ts_num, intval, perval * 1e9);
      tr_write_int(TSPLTSA, -1, ts_num, 0);
      tr_write_int(TSPER, -1, EVc_CMR(perval - peroff, EVc_PerTime), 0);
   }
}   // LoadPeriod


void EVc_TCalPrims::
EVc_LoadTiming( EV_Pgid pin_group, int32 ts_num,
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

   int32 max_pin_count	= 1;

   if ((pin_group).IsGroup())
   {
      max_pin_count = pin_group.NumPins();
      TR_DEBUG1(TIMING_CAL, BIT_18, FALSE, "Number of pins = %d", max_pin_count);
   }

   dt12event = dt34event = 0;
   if (vld[0]) dmkr1  = EVc_CMR(ABS(dt1_in), EVc_PinTime);
   if (vld[1]) dt12event |= dt1_event;
   if (vld[2]) dmkr2  = EVc_CMR(ABS(dt2_in), EVc_PinTime);
   if (vld[3]) dt12event |= dt2_event;
   if (vld[4]) dmkr3  = EVc_CMR(ABS(dt3_in), EVc_PinTime);
   if (vld[5]) dt34event |= dt3_event;
   if (vld[6]) dmkr4  = EVc_CMR(ABS(dt4_in), EVc_PinTime);
   if (vld[7]) dt34event |= dt4_event;
   ct12event = ct34event = 0;
   if (vld[8]) cmkr1  = EVc_CMR(ABS(ct1_in), EVc_PinTime);
   if (vld[9]) ct12event |= ct1_event;
   if (vld[10]) cmkr2  = EVc_CMR(ABS(ct2_in), EVc_PinTime);
   if (vld[11]) ct12event |= ct2_event;
   if (vld[12]) cmkr3  = EVc_CMR(ABS(ct3_in), EVc_PinTime);
   if (vld[13]) ct34event |= ct3_event;
   if (vld[14]) cmkr4  = EVc_CMR(ABS(ct4_in), EVc_PinTime);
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


void EVc_TCalPrims::
SetMask(int32 maskpin, EVc_MaskMode maskval)
{
   if (maskval == EVc_Mask)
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


/****************************************************************************
 *                         Start the pattern                                *
 ****************************************************************************/

void EVc_TCalPrims::
StartPat()
{
   int32 trycnt = 1;
   int32 rdval;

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
   EVt_delay(2e-6, NULL, __FILE__, __LINE__);  //LTXun23733 2uS delay after pattern start to allow for new PEBIB
}


/****************************************************************************
 *                         Stop the Pattern                                 *
 ****************************************************************************/

void EVc_TCalPrims::
StopPat()
{
   const int32 Pattern_Poll_Count = 50;
   int32 clock = 0, busy_status;

   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);
   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);

   if (!diagUseHW())
      busy_status = 0x0;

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
void EVc_TCalPrims::
EVc_RunShmooPlot(int32 channel,
                 int32 search_mkr,
                 int32 voltsteps,       //Default to 25
                 tr_float_t voltstart,  //Default to -100mV
                 tr_float_t voltstop,   //Default to +3.5V
                 int32 timesteps,       //Default to 50
                 tr_float_t timestart,  //Default to 120nS
                 tr_float_t timestop,   //Default to 160nS
                 int32 shmootype,       //Default to EVc_LBTP_TDR
                 int32 voltsel)
{
   int32 VSteps = voltsteps;
   tr_float_t VStart = voltstart;
   tr_float_t VStop = voltstop;
   int32 TSteps = timesteps;
   tr_float_t TStart = timestart;
   tr_float_t TStop = timestop;
   tr_float_t voltval, timeval;
   int32 /*dummy_rd,*/ fail_cnt, voltcnt, timecnt;
   int32 voltchan = (shmootype == EVc_MUX_SHMOO) ? channel - 1 : channel;
   VInt2dArray pfres(BASE_SHMINFO, 0);
   EV_Pgid temp_pin = TCH(channel);
   double cvhSave = -1.0;
   double cvlSave = -1.0;

   //Save CVH or CVL to be restored at the end of the function
   if (voltsel == EVc_USE_CVH)
      cvhSave = tr_read_float(TPA_0, PECVH, ~voltchan);
   else
      cvlSave = tr_read_float(TPA_0, PECVL, ~voltchan);

   printf("  Begin Test Shmoo Plot For Channel %4d\n", channel);

   pfres.PreSize(1024, 1024);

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
   printf("  Voltage START = %5.2f, Voltage STOP = %5.2f, VSteps = %d  VStep size = %fV\n",
          VStart, VStop, VSteps, vstep_size);
   printf("  Time START = %5.2f,    Time STOP = %5.2f,    TSteps = %d, TStep size = %fpS\n\n",
          TStart * 1e9, TStop * 1e9, TSteps, tstep_size * 1e12);

   if ((VSteps > 1024) || (TSteps > 1024))
      return;

   //Clear out array
   for (voltcnt = 0; voltcnt < VSteps; voltcnt++)
      for (timecnt = 0; timecnt < TSteps; timecnt++)
         pfres[voltcnt][timecnt] = ' ';

   const tr_float_t voltinc = (VStop - VStart) / VSteps;
   const tr_float_t timeinc = (TStop - TStart) / TSteps;

   //Take data points for shmoo
   SetMask(temp_pin, EVc_UnMask);
   voltval = VStart;
   for (voltcnt = 0; voltcnt < VSteps; voltcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (voltsel == EVc_USE_CVH)
         tr_write_float(PECVH, ~voltchan, voltval, 0);
      else
         tr_write_float(PECVL, ~voltchan, voltval, 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay to allow level to settle.

      timeval = TStart;
      for (timecnt = 0; timecnt < TSteps; timecnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         tr_write_int(FATSPTR, ~channel, 0x80, 0);  //Set to "SEARCH" timeset
         tr_write_float(search_mkr, ~channel, timeval, 0);

         //Run pattern and get results
         if (diagUseHW())
         {
            EVc_CalAction(EVc_StartPat);
            /*dummy_rd =*/ read_int(TSFS, TCH(0), __FILE__, __LINE__);
            EVc_CalAction(EVc_StopPat);

            fail_cnt = tr_read_int(TPA_0, PFCNT, ~channel, errptr);  //Read number of fails recorded by the pin
         }
         else
         {
            if (((timeval > 100e-9) && timeval < 201e-9) && ((voltval > 0) && (voltval < 3)))
               fail_cnt = 0;
            else
               fail_cnt = 400;
         }

         //Store PASS / FAIL result in the array
         pfres[voltcnt][timecnt] = (fail_cnt < 200) ? (char)'*' : (char)' ';

         if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
         {
            printf("SHMOO result for voltage %8.3fV (voltcnt %3d) and time %8.3fnS (timecnt %3d) = %c\n",
                   voltval, voltcnt, timeval * 1e9, timecnt, pfres[voltcnt][timecnt]);
            EV_BreakPoint("In SHMOOOOOO Loop");
         }


         timeval += timeinc;
      }  //time loop

      voltval += voltinc;
   }  //voltage loop
   SetMask(temp_pin, EVc_Mask);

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
         if (((voltval <= 0.425) && (voltval >= 0.325)) && (shmootype == EVc_LBLENGTH_TDR))
         {
            if (pfres[voltcnt][timecnt] != '*')
            {
               if ((timecnt % 10) == 0)
                  printf("|");
               else
                  printf("%c", 45);  //Print a dash at the 0.375V line
            }
            else
               printf("*");
         }
         else if ((voltval <= 1.55) && (voltval >= 1.45))
         {
            if (pfres[voltcnt][timecnt] != '*')
            {
               if ((timecnt % 10) == 0)
                  printf("|");
               else
                  printf("%c", 45);  //Print a dash at the 1.5V line
            }
            else
               printf("*");
         }
         else if (((voltval <= 1.925) && (voltval >= 1.825)) && (shmootype == EVc_LBLENGTH_TDR))
         {
            if (pfres[voltcnt][timecnt] != '*')
            {
               if ((timecnt % 10) == 0)
                  printf("|");
               else
                  printf("%c", 45);  //Print a dash at the 1.875V line
            }
            else
               printf("*");
         }
         else
         {
            if ((pfres[voltcnt][timecnt] != '*') && ((timecnt % 10) == 0))
               printf("|");
            else
               printf("%c", pfres[voltcnt][timecnt]);
         }
      }
      printf("\n");
      voltval += voltinc;
   }

   printf("            ");  //Space over to begin horizontal tic marks.
   for (timecnt = 0; timecnt < TSteps; timecnt++)
      if ((timecnt % 10) == 0)
         printf("+");
      else
         printf("^");
   printf("\n\n");

   if (voltsel == EVc_USE_CVH)
      tr_write_float(PECVH, ~voltchan, cvhSave, 0);
   else
      tr_write_float(PECVL, ~voltchan, cvlSave, 0);
}  //EVc_TCalPrims::RunShmooPlot


void EVc_TCalPrims::
PreCalInit()
{
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "PreCalInit -- ENTER");

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
      boolean pecFX2_HS_Found = FALSE;

//      tr_write_int(RESET, ~0, 1, 0);  //Clear PE interrupts.
      tr_write_int(CBALL,   ~0, 0x3, 0);
      tr_write_int(FAFMTMD, ~0, FORCE_OFF_LO, 0);   //Make sure HiPer II pins are reset properly.
      tr_write_int(FAFMTMD, ~0, FORCE_CLEAR, 0);
//      tr_write_int(DCLCR,      ~0, 0x54A, 0);
      tr_write_int(CBALL,   ~0, 0x2, 0);

      int32 bdCnt, pinCnt, stPin;
      for (bdCnt = 0; bdCnt < 32; bdCnt++)
      {
         if (ev_ts->GetUserBdStatus(BdIDReg, ~0, bdCnt) != INSTALLED)
            continue;

         stPin = bdCnt * 16;

         if ((ev_ts->UserConfig.FX_BoardChan_Map[stPin] == EVb_PECFX2) ||
             (ev_ts->UserConfig.FX_BoardChan_Map[stPin] == EVb_PECHS))
            pecFX2_HS_Found = TRUE;

      }  //Board loop

      EVc_LoadPeriod(GetData(EVc_Period), GetData(EVc_Per_Off));

//This sets bit 2 of DCLCR
//      pin_mode (CompositePins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      if (PinAttrs.GetData(EVc_CalType) == EVf_DiagCal)
         disconnect_pins (CompositePins, (ev_RTLS_relays)(MEAS_RELAY | DCL_RELAY),  0, __FILE__, __LINE__, (boolean)FALSE);

      //SPR 124999 - If PECFX2 or PECHS boards were found make
      //sure we reset the PEDHIDEL register to default.
      if (pecFX2_HS_Found)
         EVc_ResetPEDHIDEL();
   }  //If HW

//   if (PinAttrs.GetData(EVc_CalType) == EVf_DiagCal)
//   {
//Not needed?? -mpb- 10/15/96
//      write_float(PEDVL, CalPins, CalLevelVil, __FILE__, __LINE__);
//      write_float(PEDVH, CalPins, CalLevelVih, __FILE__, __LINE__);
//      write_float(PECVL, CalPins, VihVilDiff / 2, __FILE__, __LINE__);
//      write_float(PECVH, CalPins, VihVilDiff / 2, __FILE__, __LINE__);
//      write_float(PEVREF, CalPins, CalLevelVref, __FILE__, __LINE__);
//   }  //if DiagCal

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "PreCalInit -- EXIT");
}  //EVc_TCalPrims::PreCalInit


void EVc_TCalPrims::
LoadTimeCalPat()
{
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "LoadTimeCalPat -- ENTER");

   int32 tester_type = ev_ts -> UserConfig.GetTesterType();
  //LTXun22511 - Add delay to ensure pattern gets loaded correctly. WHY????????????
   EVt_delay(1.0, NULL, __FILE__, __LINE__);

   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(FAFMTMD, ~0, 0x300000, 0);   // Mask all fails
   tr_write_int(TGMODE, ~0, 0x894A00, 0);    //Turn off all MUX, MSD, etc.
   tr_write_int(SETUP, ~0, 0x2410000, 0);    //Turn off Pull-UP/DOWN modes, reset VD6SE bits

   //NOTE: The all-pin write is actually a all-board write so we need to
   //      write to all pins of one board.
   if (PinAttrs.GetData(EVc_CalType) != EVf_FocusCal)
   {
      tr_write_int(PEMODE,  ~0, 0xA0000, 0);
       //need to updated for FX1      
      //tr_write_int(PETMUCH,  ~0, 0x24, 0);  //Reset TMU MUX
   }

//SPR 159647 Remove per Pete R.
//   tr_write_int(SEGEN, ~0, 0x100FF, 0);  //Select all segments

   if (tester_type == EVX_VX6)
      tr_write_int(PEDVH,   ~0, 0xF0C1400, 0);  //Set up DAC reference

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   tr_write_int(CPATM1, ~0, 0x66, 0);    //Mode = Stop On Count, Ignore Fail On Count
   tr_write_int(CPASOC, ~0, 500, 0);
   tr_write_int(CPAIFC, ~0, 4, 0);
   tr_write_int(TSSMODE, ~0, 0x380, 0);  //Set ignore shutdown on fail, reset ignore fail bit
//   tr_write_int(TTMODE,   ~0, 0x20000, 0); // no auto-increment
   tr_write_int(CBALL,   ~0, 0x8, 0); // no auto-increment

   if (PinAttrs.GetData(EVc_CalType) != EVf_FocusCal)
      EVc_ResetTMU_Mux();

   boolean foundPECHD = FALSE;
   int bdcnt;
   for (bdcnt = 0; bdcnt < 32; bdcnt++)
   {
      if (ev_ts->UserConfig.FX_BoardChan_Map[bdcnt * 16] == EVb_PECFX2)
      {
         foundPECHD = TRUE;
         break;
      }
   }

   // =================================================================================
   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   //Clear EMR bits in TS used by timing cal.
   tr_write_int(FATSPTR, ~0, 0x80, 0);
   tr_write_int(TGD12EV, ~0, 0x800080, 0);
   tr_write_int(TGD34EV, ~0, 0x800080, 0);
   tr_write_int(TGR12EV, ~0, 0x800080, 0);
   tr_write_int(TGR34EV, ~0, 0x800080, 0);

   tr_write_int(FATSPTR, ~0, 0x82, 0);
   tr_write_int(TGD12EV, ~0, 0x800080, 0);
   tr_write_int(TGD34EV, ~0, 0x800080, 0);
   tr_write_int(TGR12EV, ~0, 0x800080, 0);
   tr_write_int(TGR34EV, ~0, 0x800080, 0);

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
   if (foundPECHD == TRUE)
   {
      int32 stpin, sppin, pincnt, upperpin;
      reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
      for (bdcnt = 0; bdcnt < 32; bdcnt++)
      {
         if (ev_ts->GetUserBdStatus(BdIDReg, ~0, bdcnt) != INSTALLED)
            continue;

         stpin = bdcnt * 16;
         sppin = stpin + 16;
         tr_write_int(FACPMA, ~0, 0x20, 0);  //Write CPM Address
         for (pincnt = stpin; pincnt < sppin; pincnt++)
         {
            tr_write_int(FACPM,  ~pincnt, 0x02020200, 0);   //CPM Data = TS2, TS2, TS2, TS0

            if (ev_ts->UserConfig.FX_BoardChan_Map[stpin] == EVb_PECFX2)
            {
               upperpin = pincnt + 512;
               tr_write_int(FACPM,  ~upperpin, 0x02020200, 0);   //CPM Data = TS2, TS2, TS2, TS0
            }
         }

         tr_write_int(FACPMA, ~0, 0x24, 0);  //Write CPM Address To 36
         for (pincnt = stpin; pincnt < sppin; pincnt++)
         {
            tr_write_int(FACPM,  ~pincnt, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
            if (ev_ts->UserConfig.FX_BoardChan_Map[stpin] == EVb_PECFX2)
            {
               upperpin = pincnt + 512;
               tr_write_int(FACPM,  ~upperpin, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
            }
         }
      }
   }
   else
   {
      tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

      tr_write_int(FACPMA, ~0, 0x20, 0);  //Write CPM Address
      tr_write_int(FACPM,  ~0, 0x02020200, 0);   //CPM Data = TS2, TS2, TS2, TS0
      tr_write_int(FACPMA, ~0, 0x24, 0);  //Write CPM Address To 36
      tr_write_int(FACPM,  ~0, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
   }

   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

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

   //Load sequence table for normal measure pattern
   tr_write_int(DPASTR, ~0, 0x8, 0);  //Write DPM start address
   tr_write_int(SQSA, ~0, 0x80000000, 0);  //
   tr_write_int(SQSO, ~0, 0x0, 0);         //
   tr_write_int(SQCN, ~0, 0x00260020, 0);  //  Start @ 32, Stop @ 38
   tr_write_int(SQST, ~0, 0x8, 0);         //

   //Load micro-instructions for normal measure pattern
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

#if __THIS_IS_NO_LONGER_USED__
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
#endif

   // =================================================================================
   // This pattern is for Group offset calibration

   if (foundPECHD == TRUE)
   {
      int32 stpin, sppin, pincnt, upperpin;
      reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
      for (bdcnt = 0; bdcnt < 32; bdcnt++)
      {
         if (ev_ts->GetUserBdStatus(BdIDReg, ~0, bdcnt) != INSTALLED)
            continue;

         stpin = bdcnt * 16;
         sppin = stpin + 16;
         tr_write_int(FACPMA, ~0, 0x40, 0);  //Write CPM Address
         for (pincnt = stpin; pincnt < sppin; pincnt++)
         {
            tr_write_int(FACPM,  ~pincnt, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
            if (ev_ts->UserConfig.FX_BoardChan_Map[stpin] == EVb_PECFX2)
            {
               upperpin = pincnt + 512;
               tr_write_int(FACPM,  ~upperpin, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
            }
         }

         tr_write_int(FACPMA, ~0, 0x44, 0);  //Write CPM Address To 0x44
         for (pincnt = stpin; pincnt < sppin; pincnt++)
         {
            if (ev_ts->UserConfig.FX_BoardChan_Map[stpin] == EVb_PECFX2)
            {
               tr_write_int(FACPM,  ~pincnt, 0x07070707, 0);   //CPM Data = TS7, TS7, TS7, TS7
               upperpin = pincnt + 512;
               tr_write_int(FACPM,  ~upperpin, 0x07070707, 0);   //CPM Data = TS7, TS7, TS7, TS7
            }
            else
               tr_write_int(FACPM,  ~pincnt, 0x3F3F3F3F, 0);   //CPM Data = TS63, TS63, TS63, TS63
         }
      }
   }
   else
   {
      tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

      tr_write_int(FACPMA, ~0, 0x40, 0);  //Write CPM Address
      tr_write_int(FACPM,  ~0, 0x02020202, 0);   //CPM Data = TS2, TS2, TS2, TS2
      tr_write_int(FACPMA, ~0, 0x44, 0);  //Write CPM Address To 0x44
      tr_write_int(FACPM,  ~0, 0x3F3F3F3F, 0);   //CPM Data = TS63, TS63, TS63, TS63
   }

   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON

   tr_write_int(TSCPMA, ~0, 0x40, 0);  //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory
   tr_write_int(TSCPMA, ~0, 0x44, 0);   //Point to CPM address
   tr_write_int(TSCLTSA, ~0, 0x0, 0);       //Write Address 0 To Address CPM TS memory
   tr_write_int(TSPLTSA, ~0, 0x0, 0);       //Write Address 0 To Address Period Memory

   for (tempcnt = 0x40; tempcnt < 0x46; tempcnt += 4)
   {
      tr_write_int(CPMPTR_D2, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(DPACM, ~0, 0x0, 0);  //Clear DPACM
   }

   for (tempcnt = 0x40; tempcnt < 0x46; tempcnt += 2)
   {
      tr_write_int(CPMPTR_APG, ~0, tempcnt, 0);  //Write CPM Address PTR
      tr_write_int(APGINS, ~0, 0x0, 0);  //Clear APGINS
   }

   //Are any of these writes to timesets necessary????
   //They all get set up in SetupTrigger
#if __THIS_IS_NOT_NEEDED__
   tr_write_int(TSPTRCTC,   ~0, 0x80, 0);   // Timeset 0
   tr_write_int(TGD1CTC,    ~0, 0x300, 0);  //20nS
   tr_write_int(TGD2CTC,    ~0, 0x900, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~0, 0, 0);
   tr_write_int(TGD4CTC,    ~0, 0, 0);
   tr_write_int(TGD12EVCTC, ~0, 0xA000A0, 0);  //TG1, TG2 NOA
   tr_write_int(TGD34EVCTC, ~0, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~0, 0x81, 0);   // Timeset 1
   tr_write_int(TGD1CTC,    ~0, 0x300, 0);  //20nS
   tr_write_int(TGD2CTC,    ~0, 0x900, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~0, 0, 0);
   tr_write_int(TGD4CTC,    ~0, 0, 0);
   tr_write_int(TGD12EVCTC, ~0, 0xA000A0, 0);  //TG1, TG2 NOA
   tr_write_int(TGD34EVCTC, ~0, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~0, 0x82, 0);   // Timeset 2
   tr_write_int(TGD1CTC,    ~0, 0x300, 0);  //20nS
   tr_write_int(TGD2CTC,    ~0, 0x900, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~0, 0, 0);
   tr_write_int(TGD4CTC,    ~0, 0, 0);
   tr_write_int(TGD12EVCTC, ~0, 0xA000A0, 0);  //TG1, TG2 NOA
   tr_write_int(TGD34EVCTC, ~0, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~0, 0xFF, 0);   // Timeset 127
   tr_write_int(TGD1CTC,    ~0, 0x300, 0);  //20nS
   tr_write_int(TGD2CTC,    ~0, 0x900, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~0, 0, 0);
   tr_write_int(TGD4CTC,    ~0, 0, 0);
   tr_write_int(TGD12EVCTC, ~0, 0xA000A0, 0);  //TG1, TG2 NOA
   tr_write_int(TGD34EVCTC, ~0, 0xA000A0, 0);  //TG3, TG4 NOA
#endif

   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF

   //Load sequence table for group offset pattern
   tr_write_int(DPASTR, ~0, 0x10, 0);  //Write DPM start address
   tr_write_int(SQSA, ~0, 0x80000000, 0);  //
   tr_write_int(SQSO, ~0, 0x0, 0);         //
   tr_write_int(SQCN, ~0, 0x00470040, 0);  //  Start @ 64, Stop @ 71
   tr_write_int(SQST, ~0, 0x8, 0);         //

   //Load micro-instructions for group offset pattern
   tr_write_int(IGSTART, ~0, 0x40, 0);  //64   Set Flag1 to 0
   tr_write_int(IGINS, ~0, 0x20, 0);
   tr_write_int(IGDAT, ~0, 0x2, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x41, 0);  //65   COND if not Flag 1
   tr_write_int(IGINS, ~0, 0x1, 0);
   tr_write_int(IGDAT, ~0, 0x10C, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x42, 0);  //66   CJMP 0x42
   tr_write_int(IGINS, ~0, 0x4, 0);
   tr_write_int(IGDAT, ~0, 0x42, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x43, 0);  //67   Set Flag2 to 0
   tr_write_int(IGINS, ~0, 0x20, 0);
   tr_write_int(IGDAT, ~0, 0x8, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x44, 0);  //68   COND if not Flag 2
   tr_write_int(IGINS, ~0, 0x1, 0);
   tr_write_int(IGDAT, ~0, 0x10D, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x45, 0);  //69   CJMP 0x45
   tr_write_int(IGINS, ~0, 0x4, 0);
   tr_write_int(IGDAT, ~0, 0x45, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x46, 0);  //70   JMP 0x40
   tr_write_int(IGINS, ~0, 0x2004, 0);
   tr_write_int(IGDAT, ~0, 0x40, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(IGSTART, ~0, 0x47, 0);  //71   STOP
   tr_write_int(IGINS, ~0, 0x0, 0);
   tr_write_int(IGDAT, ~0, 0x0, 0);
   tr_write_int(DPACM, ~0, 0, 0);
   tr_write_int(TSPLTSA, ~0, 0, 0);

   tr_write_int(DPASTR, ~0, 0x8, 0);  //Write DPM start address
   tr_write_int(IGSTART, ~0, 0x20, 0);   //Reset pattern start

   EVc_MiscInit();  //Do tester specific inits

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "LoadTimeCalPat -- EXIT");
}  //EVc_TCalPrims::LoadTimeCalPat


void EVc_TCalPrims::
EVc_ProcessRepeatInfo(double *values,
                      double *min_srch, double *max_srch,
                      double *slope_val, double *stddev_val,
                      double *ave_val,
                      int32 maxRpts)
{
   double *valptr(0), tmp_min(0.0), tmp_max(0.0);  //, totval = 0;
   double tmpval(0.0), first_val(0.0), last_val(0.0);
   double sum = 0.0;
   double sumsquare = 0.0;
   int32 srchcnt;

   valptr = values;
   for (srchcnt = 0; srchcnt < maxRpts; srchcnt++)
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
         if (srchcnt == (maxRpts - 1))
            last_val = fabs(*valptr);
      }
      valptr ++;
   }

   *min_srch = tmp_min;
   *max_srch = tmp_max;
   //Compute slope
   *slope_val = last_val - first_val;

   //Compute standard deviation
   *stddev_val = sqrt(((maxRpts * sumsquare) - (sum * sum)) / (maxRpts * (maxRpts - 1)));

   //Compute average
   *ave_val = sum / maxRpts;
}  //EVc_TCalPrims::ProcessRepeatInfo

int32 EVc_TCalPrims::
EVc_getTestID_Off(int32 inchan)
{
   switch (ev_ts->UserConfig.FX_BoardChan_Map[inchan])
   {
      case EVb_PECFX:    return(0);
      case EVb_PECFXHV:  return(10000);
      case EVb_PECHS:    return(20000);
      case EVb_PECFX2:   return(30000);
   }

   return(0);
}  //EVc_TCalPrims::EVc_getTestID_Off

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


