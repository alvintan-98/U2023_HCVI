////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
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
// Module: EVc_TCalDefs.hxx
// Created: March 3, 2004
// Description:
//         Include file for Delta-Series timing calibration.
// History:
//            040303  -mpb- New
//            040917  -mpb- SPR 84066  - Update LoadTiming for 8 markers.  Add new
//                          members to PinAttrs and TCalPrims.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(EVC_TCALDEFS_HXX)
#define EVC_TCALDEFS_HXX

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(PIN_GROUP_ID_HXX)
#endif

#if !defined(TS_ATTR_HXX)
#endif

#if (!defined UTL_FCALDEFS_H)
#include <utl_fcalDefs.h>  //For Time_Cal_Type
#endif

#if !defined(SIMPLESTRING_HXX)
#include <SimpleString.hxx>  //For SimpleString
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#endif

#if !defined(TIMECALDEFS_HXX)
#include <timecal_Defs.hxx>
#endif

#if !defined(TIMECAL_FILES_HXX)
#include "VFile.hxx"
#include "EVc_TCalBoards.hxx"
#endif

#if !defined(DIAGCRITERIA_HXX)
#include <diagCriteria.hxx>
#endif

#if !defined(BREAKINTEST_HXX)
#include <breakInTest.hxx>
#endif

#if !defined(BREAKONFAIL_HXX)
#include <breakOnFail.hxx>
#endif

#if !defined(DIAGCRITERIA_HXX)
#endif

enum EVc_MaskMode
{
   EVc_UnMask,
   EVc_Mask
};

enum EVc_Shmoo_Types
{
   EVc_NORM_SHMOO,
   EVc_LBTP_TDR,
   EVc_COMP_PULSE,
   EVc_LBLENGTH_TDR,
   EVc_MUX_SHMOO
};

enum EVc_TimeTypes  //enum used to tell functions what kind of timing they are dealing with.
{
   EVc_PinTime,
   EVc_PerTime
};

class CalDLOG
{
   private:
      BreakInTest *HO_Test;
      BreakOnFail *HO_Error;
   public:
      //Need to make these private and provide functions
      DCV::DiagCriteriaFlt DLOGflt;
      DCV::DiagCriteriaInt DLOGint;

      void HaltOnTest(const char *ho_msg);
      void HaltOnError(const char *ho_msg);
      boolean TestFloat(int32 chan, const char *message, double testval, const char *testDesc = NULL);
      void SetParameters(double target, double upper_bound, double lower_bound);
      void SetPinFail(int32 chan);
      void SetTestTitle(const char *title);

      CalDLOG(boolean logSTDF_Data = TRUE);
     ~CalDLOG();
};


//Here are the pin levels used for standard timing calibration.
static const tr_float_t CalLevelVil = 0.0;
static const tr_float_t CalLevelVih = 3.0;
static const tr_float_t VihVilDiff = CalLevelVih - CalLevelVil;
//Set VREF, VIL->VIH transition, and VIH->VIL transition levels to half way between VIL and VIH.
static const tr_float_t CalLevelVref = 1.5;  //CalLevelVil + (VihVilDiff / 2);

//NOTE:  The calculated static consts below (commented out) do not seem to work!
//       for some strange reason, the compiler doesn't make the correct calculation!
//       I tried a small test file and the mechanism seems to work fine.  -mpb- 11/20/96
//static const tr_float_t CalLevelVilVih = CalLevelVil + (VihVilDiff / 2);
static const tr_float_t CalLevelVilVih = 1.5;
//static const tr_float_t CalLevelVihVil = CalLevelVil + (VihVilDiff / 2);
static const tr_float_t CalLevelVihVil = 1.5;
//Set OnHi to VREF + 1/4 of VIH-VIL
//Set OnLo to VREF - 1/4 of VIH-VIL
//static const tr_float_t CalLevelOnHi = CalLevelVref + (VihVilDiff / 4);
static const tr_float_t CalLevelOnHi = 2.25;
//static const tr_float_t CalLevelOnLo = CalLevelVref - (VihVilDiff / 4);
static const tr_float_t CalLevelOnLo = 0.75;
//Set OffHi to VIL + 1/4 of VIH-VIL
//Set OffLo to VIH - 1/4 of VIH-VIL
//static const tr_float_t CalLevelOffHi = CalLevelVil + (VihVilDiff / 4);
static const tr_float_t CalLevelOffHi = 0.75;
//static const tr_float_t CalLevelOffLo = CalLevelVih - (VihVilDiff / 4);
static const tr_float_t CalLevelOffLo = 2.25;

struct EVc_InitialCondition // tester conditions to save and restore
{
      int32 CPATM1_data;
      int32 CPAIFC_data;
      int32 CPASOC_data;
      int32 TSCPMA_data;             //Pointer to TSCLTSA memory
      int32 TSCLTSA_data[CPM_last];  //Period timeset and pattern select data
      int32 IGSTART_data;            //Pointer to IGINS, IGDAT, DPACM
      int32 IGINS_data[CPM_last];    //CPM micro-instructions
      int32 IGDAT_data[CPM_last];    //CPM micro-instruction data
      int32 DPACM_data[CPM_last];    //DPM control memory

      //PEC Data
      int32 TGMODE_data[PINS_PER_TPA];           //TGEN Formatter MUX mode
      int32 PEMODE_data[PINS_PER_TPA];           //PECVX modes
      int32 PEDIFF_data[PINS_PER_TPA];           //PECVX MUX and differential modes
      int32 FACPM_data[PINS_PER_TPA][CPM_last];  //CPM data
      int32 PEBIBBCT_data[PINS_PER_TPA];         //PEBIBBCT data
};

//enum used to index into the levels data arrays.
enum EVc_CalLevelNames
{
   EVc_VIL,
   EVc_VIH,
   EVc_VOL,
   EVc_VOH,
   EVc_IOL,
   EVc_IOH,
   EVc_VREF,
   EVc_VilVih,
   EVc_VihVil,
   EVc_OnHi,
   EVc_OnLo,
   EVc_OffHi,
   EVc_OffLo,
   EVc_Peslew,
   EVc_MaxCalLevel
};

struct EVc_CalLevels
{
      tr_float_t TCAL_Vil;
      tr_float_t TCAL_Vih;
      tr_float_t TCAL_Vol;
      tr_float_t TCAL_Voh;
      tr_float_t TCAL_Iol;
      tr_float_t TCAL_Ioh;
      tr_float_t TCAL_Vref;
      tr_float_t TCAL_VilVih;
      tr_float_t TCAL_VihVil;
      tr_float_t TCAL_OnHi;
      tr_float_t TCAL_OnLo;
      tr_float_t TCAL_OffHi;
      tr_float_t TCAL_OffLo;
      tr_float_t TCAL_Peslew;
};

class EVc_PinAttrs
{
   private:
      int32 tester_type;                      //Keep track of what type of tester we're running on.
      int32 max_64pin_grps;                   //Maximum number of 64 pin groups.
      int32 errval, *errptr;
      int CalID;                              //Current calibration ID for focus cal
      FcalModeVector &lsModes;


      boolean pins_to_cal[PINS_PER_TPA];      //Keep track of which pins to cal.
      boolean boards_to_cal[EVc_MAX_GROUPS];  //Keep track of which boards cal.
      boolean fail_bucket[PINS_PER_TPA];      //Keep track of failed pins
      boolean cal_valid[PINS_PER_TPA];        //Keep track of pins with valid cal factors.
      boolean MUX_pins[PINS_PER_TPA];         //Keep track of which channels are to have their drive edges calibrated as MUX.
      boolean DIFF_pins[PINS_PER_TPA];        //Keep track of which channels are to have their drive edges calibrated in differential mode.
      boolean LV_pins[PINS_PER_TPA];          //Keep track of which channels are to have their drive edges calibrated in LV mode.
      boolean XOR_pins[PINS_PER_TPA];         //Keep track of which channels are to have their drive edges calibrated in XOR mode.
      boolean decl_pins[PINS_PER_TPA];        //Keep track of which channels are 'declared' in a pattern sequence.
      int load_mode[PINS_PER_TPA];            //Keep track of load mode per channels - 'declared' in a pattern sequence/setup object.

      Time_Cal_Type cal_type;  //What kind of calibration we are running.


      //Holds initial condition of tester.
      tr_float_t CAL_LEVELS[EVc_MaxCalLevel][PINS_PER_TPA];
      EVc_InitialCondition InitialCondition;
      boolean InitialConditionSaved;

      //Pin groups used in timing cal
      EV_Pgid Cal_Pins;        //Main group of pins to cal.
      EV_Pgid Composite_Pins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      EVc_TesterBoards TesterBoards;  //Holds board ID information.

      SimpleString *ErrStr;// holds Error messages destined for dspErrorMsgWait()

   public:
      EV_Pgid &EVc_CalPins() { return (Cal_Pins); }
      EV_Pgid &EVc_CompositePins() { return(Composite_Pins); }

      //Functions to access ErrStr
      void SetErrStr(const char *instr) { ErrStr->Set(instr); }
      char *GetErrStr() { return (ErrStr->Get()); }

      int32 GetData(EVc_TCalIntData dattype);
      void StuffData(EVc_TCalIntData dattype, int32 inval);

      int32 GetData(EVc_TCalIntData dattype, int32 tchan);
      void StuffData(EVc_TCalIntData dattype, int32 tchan, int32 inval);

      tr_float_t EVc_CalLevel(int32 pinnum, EVc_CalLevelNames leveltype) { return(CAL_LEVELS[leveltype][pinnum]); }

      boolean GetUserModes();

/****************************************
*    EVc_PinAttrs :: CheckPinGroups()
*    
*    Check to make sure that Composite Pulse
*    pins are enabled in groups of 64
****************************************/
      boolean CheckPinGroups();


/****************************************
*    EVc_PinAttrs :: SaveInitialCondition()
*    
*    This is only used in Focus calibration. 
*    Save the condition of key registers in the
*    tester for restoration after cal has finished.
*
****************************************/
      boolean SaveInitialCondition();

/****************************************
*    EVc_PinAttrs :: RestoreInitialCondition()
*    
*    
****************************************/
      void RestoreInitialCondition();


/****************************************
*    EVc_PinAttrs :: SaveCalLevels()
*
*    This is only used in Focus calibration.
*    Reads the voltage levels from the tester
*    for all pins being calibrated.  Reads
*    calibration levels from car_list (i.e.
*    from a Levels Object) and writes them
*    into the CAL_LEVELS array.
*
*    Called only by SaveInitialCondition().
*
****************************************/
      void SaveCalLevels();

      void RestoreCalLevels();


/****************************************
*    EVc_PinAttrs :: ListFailPins()
*    
*    Prints out a list of the failing pins defined in the fail_bucket array..
*    
****************************************/
      void ListFailPins(boolean prevfail, bool isTMUCal = false);

/****************************************
*    EVc_PinAttrs :: CheckFailPins()
*    
*    Looks at all used pins and looks for any failing pins.
*    
****************************************/
      boolean CheckFailPins();

      void EVc_CalAction(EVc_TimeCalActions cal_act);
      boolean EVc_CalAction(EVc_TimeCalActions2 cal_act);

      boolean EVc_CalAction(EVc_CalFileActions cal_act);

/****************************************
*    EVc_PinAttrs :: GatherSysInfo()
*    
*    
*    
****************************************/
      void GatherSysInfo();

      EVc_PinAttrs(EV_Pgid &pin_group,
                   EV_Pgid &composite_pins,
                   Time_Cal_Type time_cal_type,
                   FcalModeVector &ls_modes,  //Not used in standard cal
                   int calID = 0);          //Not used in standard cal

      ~EVc_PinAttrs();

};  //class EVc_PinAttrs


class EVc_TCalPrims
{
   private:
      EVc_PinAttrs &PinAttrs;
      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      int32 errval, *errptr;

      int32 _RTD_int;
      double _RTD_flt;

      int32 _RTD_HV_int;
      double _RTD_HV_flt;

      double pin_LSB;            //Pin Marker LSB
      double per_LSB;            //System period LSB
      double period_offset;      //The value of the period produced when the period register is programmed to 0 hex.
      double period;             //Period that is to be used for calibration.
      double T_IO;
      double T_25;  // Approx. 25% period
      double T_50;  // Approx. 50% period
      double T_75;  // Approx. 75% period

//      BreakInTest* HaltOnTest;
//      BreakOnFail* HaltOnError;
//      DCV::DiagCriteriaFlt DLOGflt;
//      DCV::DiagCriteriaInt DLOGint;

      boolean pecHV_found;

      void StartPat();
      void StopPat();

      void PreCalInit();
      void LoadTimeCalPat();

/****************************************
*    EVc_TCalPrims :: CMR ()
*    
*    Returns int32 version of double marker value.
*    The first argument is the value to be converted, the second
*    is the type of board the conversion is done for.
****************************************/
      int32 EVc_CMR (double d_val, EVc_TimeTypes bd);

      void EVc_ResetTMU_Mux();

   public:
      double GetData(EVc_TCalFltData dattype);

      int32 GetDefaultRTD_Int(int32 inChan);
      double GetDefaultRTD_Flt(int32 inChan);

      void EVc_CalAction(EVc_TimeCalActions cal_act);

//      boolean PinToCal(int32 chnum);

      void SetMask(int32 maskpin, EVc_MaskMode maskval);

      void EVc_RunShmooPlot(int32 channel,
                            int32 search_mkr,
                            int32 voltsteps = 25,
                            tr_float_t voltstart = -100e-3,
                            tr_float_t voltstop = 3.5,
                            int32 timesteps = 50,
                            tr_float_t timestart = 10e-9,
                            tr_float_t timestop = 16e-9,
                            int32 shmootype = EVc_NORM_SHMOO,
                            int32 voltsel = EVc_USE_CVH);

      void EVc_LoadPeriod (double perval, double peroff, int32 ts_num = -1);


      void EVc_LoadTiming( EV_Pgid pin_group, int32 ts_num,
                           double dt1, int32 dt1_event,
                           double dt2, int32 dt2_event,
                           double dt3, int32 dt3_event,
                           double dt4, int32 dt4_event,
                           double ct1, int32 ct1_event,
                           double ct2, int32 ct2_event,
                           double ct3, int32 ct3_event,
                           double ct4, int32 ct4_event);

      void EVc_ProcessRepeatInfo(double *values,
                                 double *min_srch, double *max_srch,
                                 double *slope_val, double * stddev_val,
                                 double *ave_val, int32 maxRpts);

      void EVc_SetErrStr(const char *instr) { PinAttrs.SetErrStr(instr); }
      void EVc_SetErrStrF(const char *format = 0, ...);
      char *EVc_GetErrStr() { return (PinAttrs.GetErrStr()); }

      void EVc_MiscInit();

      boolean PecHV_Found() { return(pecHV_found); }

      int32 EVc_getTestID_Off(int32 inchan);

      //Set PEDHIDEL for all pins to a default value.
      void EVc_ResetPEDHIDEL();

      EVc_TCalPrims(EVc_PinAttrs &pin_attrs);
      ~EVc_TCalPrims();

};  //class EVc_TCalPrims

#endif

