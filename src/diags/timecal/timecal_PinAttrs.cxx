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
// Module: timecal_PinAttrs.cxx
// Created: February 9, 2005
// Description:
//         
// History:
//           050209  -mpb- Created from VX6 file.
//           060313  -mpb- SPR 106638 - Protect against NULL pins in constructor.
//                         Change from using active sites to loaded sites.
//           070130  -mpb- SPR 112289 - Update for PECHV/HS/HD.
//           080107  -mpb- SPR 117267 - Fix issue with PECHV focus cal at higher voltages.
//           080310  -mpb- SPR 119996 - Add new version of function EVc_CalAction.  Change return
//                         type of GetUserModes and update this function to check for missing pins
//                         in the user pattern sequence.
//           110620  -mpb- SPR 135746 - Convert over to Unison environment. 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(EVC_TCALDEFS_HXX)
#include <EVc_TCalDefs.hxx>
#endif

#if !defined(RUNTIMEDATA_HXX)
#endif

#if !defined(EVE_UTILITIES_HXX)
#endif

#if !defined(EVE_ACTIVESITES_HXX)
#endif

#if !defined(RTLS_STUBS_H)
#include <rtls_stubs.h>  //For write_int, read_int, etc.
#endif

#if !defined(RTUS_STUBS_H)  //For ev_name_to_reg_name
#endif

#if !defined(VX6_ATTR_HXX)
#include <Vx6_Attr.hxx>
#endif

#if !defined(LEVELS_HXX)
#endif

#if !defined(TM_GLOBALS_H)
#include <tm_globals.hxx>  //For EVt_delay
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
#endif

#if !defined(EVITERATOR_HXX)
#include <evIterator.hxx>  //evPinIterator
#endif

#if !defined(PAT_SETUP_HXX)
#endif

#if !defined(TESTHEADSETUP_HXX)
#endif


#include "dev/UTL_ModelSupport.h"  //For UTL_Calibration
#include "PinToSlot.h"  //For UTL_Calibration

#include <verilogSim.hxx>
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup

struct evC_reg_values_t
{
      char Valid;        //Is this pin to be calibrated
      Vx6_Attr LoSpeed;  //This stuff comes from the ZipperTable 
};

// A little public class to automatically release storage upon returning from the function.
struct Reg {
      evC_reg_values_t* vals;                     // Contains starting levels and pin mode per pin

      Reg(int32 noPins);
      ~Reg();
};


Reg::Reg(int32 noPins) {vals = new evC_reg_values_t[noPins];}

Reg::~Reg() {if (vals) {delete [] vals; vals = 0;}}


EVc_PinAttrs::
EVc_PinAttrs(EV_Pgid &cal_pins,
             EV_Pgid &composite_pins,
             Time_Cal_Type time_cal_type,
             FcalModeVector &ls_modes,
             int cal_ID) :
   Cal_Pins(cal_pins),
   Composite_Pins(composite_pins),
   cal_type(time_cal_type),
   lsModes(ls_modes),
   CalID(cal_ID),
   errptr(&errval)
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_PinAttrs::EVc_PinAttrs");
   XS_VerifyPinGroup (cal_pins);
   XS_VerifyPinGroup (composite_pins);
   tester_type = ev_ts -> UserConfig.GetTesterType();

   int32 pinnum;
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      pins_to_cal[pinnum] = FALSE;
      cal_valid[pinnum]   = TRUE;  //Assume OK
      MUX_pins[pinnum]    = FALSE;
      DIFF_pins[pinnum]   = FALSE;
      LV_pins[pinnum]     = FALSE;
      XOR_pins[pinnum]    = FALSE;
      fail_bucket[pinnum] = FALSE;
      decl_pins[pinnum]   = FALSE;
      load_mode[pinnum] = EVc_IO_ACTIVE_LOAD;

      if (cal_type == EVf_DiagCal)
      {
         //Init CAL_LEVELS array for Standard Calibration
         CAL_LEVELS[EVc_VIL][pinnum] = CalLevelVil;  //Default to 0V.
         CAL_LEVELS[EVc_VIH][pinnum] = CalLevelVih;  //Default to 3V.

         CAL_LEVELS[EVc_VREF][pinnum]   = CalLevelVref;
         CAL_LEVELS[EVc_VilVih][pinnum] = CalLevelVilVih;
         CAL_LEVELS[EVc_VihVil][pinnum] = CalLevelVihVil;

         CAL_LEVELS[EVc_OnHi][pinnum]  = CalLevelOnHi;
         CAL_LEVELS[EVc_OnLo][pinnum]  = CalLevelOnLo;
         CAL_LEVELS[EVc_OffHi][pinnum] = CalLevelOffHi;
         CAL_LEVELS[EVc_OffLo][pinnum] = CalLevelOffLo;
      }
      else
      {
         int levcnt;
         for (levcnt = 0; levcnt < EVc_MaxCalLevel; levcnt++)
            CAL_LEVELS[levcnt][pinnum] = TR_NO_FLOAT;
      }

      if ((pinnum % EVc_PINS_PER_GROUP) == 0)
         boards_to_cal[pinnum / EVc_PINS_PER_GROUP] = FALSE;
   }

   ErrStr  = new SimpleString();   

//__FIX_ME__
//This pin group needs to be verified by the new method in the
//calling dispatcher
//   if (cal_type == EVf_DiagCal)
//   {
//      Composite_Pins = ev_PG_Allocate(BASE_SHMINFO);  //Create pin group for composite pulse (tepee tcal <<IPB>>)
//      Composite_Pins.UnionEquals(EV_Pgid(*Composite_Pin_Group));
//     (void) EVe_VerifyPinGroup(Composite_Pins);
//   }

   evPinIterator pinInfo(Cal_Pins);
   EV_Pgid temp_pin;
   int32 tstrchan, max_chan_num = 0;
   evC_PinResourceType pintype = EVc_NoPinResource;
   reg_names PecvxBdId = ev_name_to_reg_name("PEXBID");

   ev_SiteNumber siteNum;
   ev_SiteInfo loaded = EV_CURTP->GetLoadedSites();
   ev_SiteIterator siteIter(EV_CURTP->GetLoadedSites());
   set_active_sites(loaded);

   evC_board_types_t brdtype;
   int32 grpnum, brdnum;

   UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
   //NOTE: The following for statement looks screwy as we start the loop calling
   //the Next function for evPinIterator but if we start the loop calling the
   //Start function then we get the first pin twice.  The header file for this
   //object says that this is the proper way to use this object.
   for (temp_pin = pinInfo.Next(); !pinInfo.Done(); temp_pin = pinInfo.Next())  //Check group.
   {
      //Now iterate through all sites for the current temp_pin.
      for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
      {
         tstrchan = temp_pin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.

         if ((tstrchan < 0) || (tstrchan > PINS_PER_TPA))
         {
            TR_DEBUG2(TIMING_CAL, BIT_17, FALSE, "PinAttrs::Found INVALID tester channel #%d on site #%d  IGNORING...", tstrchan, (int)siteNum);
            continue;  //ignore invalid pins.
         }

         if (tstrchan > max_chan_num)
            max_chan_num = tstrchan;

         grpnum = tstrchan / EVc_PINS_PER_GROUP;
         //This next line is because config only stores board from 0 - 31
         brdnum = tstrchan < 512 ? grpnum : grpnum - 32;

                                       //thnum
         brdtype = ev_ts->UserConfig.head[0].pe_type[brdnum];

         //Don't enable upper board_to_cal for cards other than PECFX2 and PECHS
         if ((grpnum >= 32) && ((brdtype != EVb_PECFX2) && (brdtype != EVb_PECHS)))
            continue;

         if (ev_ts->GetUserBdStatus(PecvxBdId, ~0, brdnum) == INSTALLED)
            boards_to_cal[tstrchan / EVc_PINS_PER_GROUP] = TRUE;

         if (cal_type == EVf_DiagCal)
         {
            //Pay attention to pins enabled in config tool for diags.
        	 int inst_for_type = temp_pin.GetTCResource(siteNum);
            pintype = UtlResourceManager->GetLegacyResourceType( inst_for_type );//tstrchan
            switch(pintype)
            {
               case EVc_LogicPin:
               pins_to_cal[tstrchan] = TRUE;
               if (TR_DEBUG(TIMING_CAL, BIT_17, FALSE))
               {
                  printf("PinAttrs::Found");
                  switch (brdtype)
                  {
                     case EVb_PECFX:
                     printf(" STD");
                     break;
                     case EVb_PECFX2:
                     printf("  HD");
                     break;
                     case EVb_PECHS:
                     printf("  HD");
                     break;
                     case EVb_PECFXHV:
                     printf("  HV");
                     break;
                  }
                  printf(" pin type for channel #%4d on site #%d...\n", tstrchan, (int)siteNum);
               }
               break;
               case EVc_HighSpeedPin:
               pins_to_cal[tstrchan] = TRUE;
               TR_DEBUG2(TIMING_CAL, BIT_17, FALSE, "PinAttrs::Found  HS pin type for channel #%4d on site #%d...", tstrchan, (int)siteNum);
               break;
            }
         }
         else
            pins_to_cal[tstrchan] = TRUE;

      }  //Site Loop
   }  //Pin Loop

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit EVc_PinAttrs::EVc_PinAttrs");
};  //TimeCal class def


EVc_PinAttrs::
~EVc_PinAttrs()
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter EVc_PinAttrs::~EVc_PinAttrs");

   if (ErrStr != NULL)
      delete ErrStr;
   ErrStr = NULL;

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit EVc_PinAttrs::~EVc_PinAttrs");
}  //TimeCal class destructor



int32 EVc_PinAttrs::
GetData(EVc_TCalIntData datatype)
{
   switch (datatype)
   {
	  //case EVc_TestHeadNum: return 1;
      case EVc_TesterType: return(tester_type);
      case EVc_CalType: return(cal_type);
      case EVc_TMBD_SN: return(TesterBoards.TMBD_SN());
      case EVc_FACB_SN: return(TesterBoards.FACB_SN());
      default:
      printf("***UNSUPPORTED GetData type of %d! EVc_PinAttrs::GetData(EVc_TCalIntData)\n", datatype);
      return (0);
   }
}


int32 EVc_PinAttrs::
GetData(EVc_TCalIntData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_PinToCal:      return(pins_to_cal[tchan]);
      case EVc_FailBucket:    return(fail_bucket[tchan]);
      case EVc_CalValid:      return(cal_valid[tchan]);
      case EVc_MuxPin:        return(MUX_pins[tchan]);
      case EVc_DiffPin:       return(DIFF_pins[tchan]);
      case EVc_LV_Pin:        return(LV_pins[tchan]);
      case EVc_XOR_Pin:       return(XOR_pins[tchan]);
      case EVc_BoardToCal:    return(boards_to_cal[tchan]);
      case EVc_Tester_PEC_SN: return(TesterBoards.PEC_SN(tchan));
      case EVc_Tester_BoardType: return(TesterBoards.Board_Type(tchan));
      case EVc_Pin_LoadMode:  return(load_mode[tchan]);
//      case EVc_SS_Mode:       return(SSMode[tchan]);
      default:
      printf("***UNSUPPORTED GetData type of %d! EVc_PinAttrs::GetData(EVc_TCalIntData,  int32)\n", datatype);
      return(TR_NO_INT);
   }
}

void EVc_PinAttrs::
StuffData(EVc_TCalIntData datatype, int32 tchan, int32 inval)
{
   switch (datatype)
   {
      case EVc_PinToCal:   pins_to_cal[tchan] = inval; break;
      case EVc_FailBucket: fail_bucket[tchan] = inval; break;
      case EVc_CalValid:   cal_valid[tchan] = inval; break;
      case EVc_DiffPin:    DIFF_pins[tchan] = inval; break;
      case EVc_BoardToCal: boards_to_cal[tchan] = inval; break;
//      case EVc_Tester_PEC_SN:
//      TesterBoards.PEC_SN(tchan, inval);
//      break;
      default: printf("***UNSUPPORTED StuffData type of %d! EVc_PinAttrs::StuffData(EVc_TCalIntData, int32, int32)\n", datatype);
   }
}


boolean EVc_PinAttrs::
EVc_CalAction(EVc_TimeCalActions2 cal_act)
{
   switch (cal_act)
   {
      case EVc_GetUserModes:          return (GetUserModes());
      case EVc_SaveInitialCondition:  return(SaveInitialCondition());
      default:
      printf("***EVc_PinAttrs::EVc_CalAction  Unusported EVc_CalActions  %d\n", cal_act);
      return(FALSE);
   }
}
void EVc_PinAttrs::
EVc_CalAction(EVc_TimeCalActions cal_act)
{
   switch (cal_act)
   {
      case EVc_ListFailPins:
      ListFailPins(FALSE, FALSE);
      break;
      case EVc_ListFailPinsTMU:
      ListFailPins(FALSE, TRUE);
      break;
      case EVc_ListFailPinsPrev:
      ListFailPins(TRUE, FALSE);
      break;
      case EVc_RestoreInitialCondition:
      RestoreInitialCondition();
      break;
      case EVc_GatherSysInfo:
      GatherSysInfo();
      break;
      case EVc_RestoreCalLevels:
      RestoreCalLevels();
      break;
      default:
      printf("***EVc_PinAttrs::EVc_CalAction  Unusported EVc_CalActions  %d\n", cal_act);
      break;
   }
}


boolean EVc_PinAttrs::
EVc_CalAction(EVc_CalFileActions cal_act)
{
   switch (cal_act)
   {
      case EVc_CheckPinGroups: return(CheckPinGroups());
      case EVc_CheckFailPins: return(CheckFailPins());
      default:
      printf("***EVc_PinAttrs::EVc_CalAction  Unusported EVc_CalFileActions  %d\n", cal_act);
      return(FALSE);
   }
}


boolean EVc_PinAttrs::
GetUserModes()
{
   //No need to run in standard cal
   //No need to run in fixture cal as low-speed is resorted
   if ((GetData(EVc_CalType) == EVf_FixtureCal) || (GetData(EVc_CalType) == EVf_DiagCal))
      return true;

   TR_DEBUG0 (TIMING_CAL, BIT_0, FALSE, "\nEnter EVc_PinAttrs::GetUserModes\n");

   boolean retVal = TRUE;  //Assume PASS

   ev_SiteNumber siteNum;
   ev_SiteInfo active = EV_CURTP->GetActiveSites();
   ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
   set_active_sites(active);

   int32 pinCnt = 0, tstrchan;
   EV_Pgid temp_pin;

   evPinIterator pinInfo(Cal_Pins);
   for (temp_pin = pinInfo.Next(); !pinInfo.Done(); temp_pin = pinInfo.Next())  //Check group.
   {
      //Now iterate through all sites for the current temp_pin.
      for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
      {
         tstrchan = temp_pin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.
         int even_tstrchan = tstrchan - (tstrchan % 2);  // get the even and odd channels
         int odd_tstrchan = even_tstrchan + 1;           //    of a tester channel pair

         //If our load mode is VTT, Pull_Up_No_Load, Pull_Down_No_Load then we're going to
         //calibrate the On/Off transitions using VTT
         //If our load mode is anything else then we're going to calibrate the On/Off
         //transitions using the active loads.
         switch(lsModes[siteNum][pinCnt].loadMode)
         {
            //enum Load_mode  from Vx6_Attr.hxx
            //{ Lnorm, Loff, Lon, Dlow, Pull_down, Dhigh, Pull_up, ZRTD_Pull_down, ZRTD_Pull_up, PDownNoLoad, PUpNoLoad, LVtt };
            //  0      1     2    3     4          5      6        7               8             9            10         11

            //NOTE: The order shown here is the order in which the choices appear in
            //      the PatternSequenceTool.  The numbers match the Load_mode enum above
            //PatSeq
            //Mode          Vx6_Attr.LoSpeed.LoadMode
            //------------------------------
            //Normal          = 0
            //Pulldown        = 4  (PECFX ONLY)
            //Pullup          = 6  (PECFX ONLY)
            //AlwaysLoad      = 2
            //PullDownNoLoad  = 9
            //PullUpNoLoad    = 10
            //NoLoad          = 1
            //Vtt             = 11

            //PatSeq Mode     Vx6_Attr::Load_mode     ev_RTLS_pin_mode
            //---------------+-----------------------+---------------
            //Normal            Lnorm                  NO_TERMINATION
            //NoLoad            Loff                   LOAD_OFF_PIN
            //AlwaysLoad        Lon                    LOAD_ON_PIN
            //PullDownNoLoad    PDownNoLoad            PULL_DOWN_NO_LOAD
            //PullUpNoLoad      PUpNoLoad              PULL_UP_NO_LOAD
            //Vtt               LVtt                   LOAD_VTT

            case Vx6_Attr::Lnorm:        //Normal
            case Vx6_Attr::Loff:         //Off
            case Vx6_Attr::Pull_down:    //Pulldown
            case Vx6_Attr::Pull_up:      //Pullup
            case Vx6_Attr::Lon:          //AlwaysLoad
               load_mode[tstrchan] = EVc_IO_ACTIVE_LOAD;
               TR_DEBUG3 (TIMING_CAL, BIT_15, FALSE, "Calibrating loadboard site %d, pin %d (TC %d) in ACTIVE LOAD mode",
                          siteNum, pinCnt, tstrchan);
               break;
            case Vx6_Attr::PDownNoLoad:  //PullDownNoLoad
            case Vx6_Attr::PUpNoLoad:    //PullUpNoLoad
            case Vx6_Attr::LVtt:         //Vtt
               load_mode[tstrchan] = EVc_IO_VTT;
               TR_DEBUG3 (TIMING_CAL, BIT_15, FALSE, "Calibrating loadboard site %d, pin %d (TC %d) in VTT mode",
                          siteNum, pinCnt, tstrchan);
               break;
//               case Dlow:   myMode = DRIVE_LOW_PIN;  break;
//               case Dhigh:  myMode = DRIVE_HIGH_PIN;  break;
            default:
               load_mode[tstrchan] = EVc_IO_ACTIVE_LOAD;
               TR_DEBUG3 (TIMING_CAL, BIT_15, FALSE, "Calibrating loadboard site %d,  pin %d (TC %d) in DEFAULT ACTIVE LOAD mode",
                          siteNum, pinCnt, tstrchan);
         }
         // MUX mode
         if (lsModes[siteNum][pinCnt].muxMode)       // test mux mode attribute
         {
            MUX_pins[even_tstrchan] = TRUE;              // both even and odd channels of each
            MUX_pins[odd_tstrchan] = TRUE;               //    pair need to be set to muxed
            if (pins_to_cal[tstrchan])
            {
               TR_DEBUG2 (TIMING_CAL, BIT_15, FALSE, "Calibrating  loadboard pin pair TC %d and %d as MUX",
                          even_tstrchan, odd_tstrchan);
            }
         }  //If MUX mode

         // Drive Differential mode            
         if (lsModes[siteNum][pinCnt].diffMode)       // test diff mode attribute
         {
            DIFF_pins[tstrchan] = TRUE;
            if (pins_to_cal[tstrchan])
            {
               TR_DEBUG1 (TIMING_CAL, BIT_15, FALSE, "Calibrating TC %d as differential",
                          tstrchan);
            }
         }  //If DIFF mode
      }  //Site loop

      pinCnt++;
   }

   TR_DEBUG0 (TIMING_CAL, BIT_0, FALSE,"\nExit EVc_PinAttrs::GetUserModes\n");

   return(retVal);
}  //EVc_PinAttrs::GetUserModes


// Check enabled pins to make sure that they are enabled in 64 pin groupings.
boolean EVc_PinAttrs::
CheckPinGroups()
{
   int CompositeList[PINS_PER_TPA];
   char errorMsg[512];
   int pin_index = 0;
   for ( pin_index=0; pin_index < PINS_PER_TPA; pin_index++)
      CompositeList[pin_index] = 0;

   for (pin_index=0; pin_index < EVc_CompositePins().NumPins(); pin_index++)
      CompositeList[EVc_CompositePins().GetPin(pin_index)] = 1;

   int pin_group_enable(0);  // flag, is this pin grouping enabled or not?

   for (pin_index=0; pin_index < PINS_PER_TPA; pin_index++)
   {
      if ((pin_index % 64) == 0) // first channel of the 64 pin group determines the
      {                          // setting for the whole group
         pin_group_enable = CompositeList[pin_index];
      }
      else
      {  // every other pin in the group must match the setting determined by the first
         if (pin_group_enable != CompositeList[pin_index])
         {
            // warning - not all pins in this group are set the same way.
            int start = (pin_index - (pin_index % 64)), end = start + 63;
            sprintf (errorMsg, "Warning, not all pins in the pin grouping %d-%d are enabled. "
                               "The calibration composite pulse could be compromised, causing "
                               "calibration to fail or be inaccurate. Continue?",
                               start, end);
            boolean cont = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR,
                                                         "!ERROR_1_STR", 0, NULL, -1, (errorMsg)));
            return cont;
         }
      }
   }
   return TRUE;
}  //EVc_PinAttrs::CheckPinGroups()


static int LevelRegs[] = {
   EVp_VIL,		/* Vil */
   EVp_VIH,		/* Vih */
   EVp_VOL,		/* Vol */
   EVp_VOH,		/* Voh */
   EVp_IOL,		/* Iol */
   EVp_IOH,		/* Ioh */
   EVp_VREF,		/* Vref */
   EVp_CP_VIL_VIH,	/* VilVih */
   EVp_CP_VIH_VIL,	/* VihVil */
   EVp_CP_VREF_VIH,	/* OnHi */
   EVp_CP_VREF_VIL,	/* OnLo */
   EVp_CP_VIL_VREF,	/* OffHi */
   EVp_CP_VIH_VREF,	/* OffLo */
   FIRST_REG,		/* MaxCalLevel */
};

void EVc_PinAttrs::
SaveCalLevels()
{
   int32 pin, channel;
   EV_Pgid temp_pin;
   tr_float_t temp_value;
   int *group = NULL;
   EV_Pgid temp_ppin;
    
   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "\nEnter EVc_PinAttrs :: SaveCalLevels\n");

   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "Saving Levels setups for all pins in pin group");

   EVt_delay(100e-3, NULL, __FILE__, __LINE__);  //SPR 78009 - Add delay to allow levels to be written.

   double maxVal = 0.0;

//Loop through all pins in the CalPins group and save the current value
//of VIL, VIH, VOL, VOH, and VREF levels in the CAL_LEVELS array
//If they are out of a certain range, round them up / down as necessary.
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pins_to_cal[channel])
      {
         int32 brdnum = channel / 16;
         temp_pin = TCH(channel);

         temp_value = read_float (PEDVL , temp_pin, __FILE__, __LINE__);
         if (temp_value < -2)
            temp_value = -2;

                                 //thnum
         if (ev_ts->UserConfig.head[0].pe_type[brdnum] == EVb_PECFXHV)
            maxVal = 20.0;
         else
            maxVal = 6.2;
         if (temp_value > maxVal)
            temp_value = maxVal; //added because float errors can cause value to
         CAL_LEVELS[EVc_VIL][channel] = temp_value;

         temp_value = read_float (PEDVH , temp_pin, __FILE__, __LINE__);
         if (temp_value < -1.7)
            temp_value = -1.7;
         if (ev_ts->UserConfig.head[0].pe_type[brdnum] == EVb_PECFXHV)
            maxVal = 24.0;
         else
            maxVal = 6.5;
         if (temp_value > maxVal)
            temp_value = maxVal; //added because float errors can cause value to
         CAL_LEVELS[EVc_VIH][channel] = temp_value;

         temp_value = read_float (PECVL , temp_pin, __FILE__, __LINE__);
         if (temp_value < -2)
            temp_value = -2;
         if (ev_ts->UserConfig.head[0].pe_type[brdnum] == EVb_PECFXHV)
            maxVal = 24.0;
         else
            maxVal = 6.2;
         if (temp_value > maxVal)
            temp_value = maxVal; //added because float errors can cause value to
         CAL_LEVELS[EVc_VOL][channel] = temp_value;

         temp_value = read_float (PECVH , temp_pin, __FILE__, __LINE__);
         if (temp_value < -1.7)
            temp_value = -1.7;
         if (ev_ts->UserConfig.head[0].pe_type[brdnum] == EVb_PECFXHV)
            maxVal = 24.0;
         else
            maxVal = 6.5;
         if (temp_value > maxVal)
            temp_value = maxVal; //added because float errors can cause value to
         CAL_LEVELS[EVc_VOH][channel] = temp_value;

         temp_value = read_float (PEISRC , temp_pin, __FILE__, __LINE__);
         if (temp_value < 10e-3)
            temp_value = 10e-3;
         if (temp_value > 30.0e-3)
            temp_value = 30.0e-3;
         CAL_LEVELS[EVc_IOL][channel] = temp_value;

         temp_value = read_float (PEISNK , temp_pin, __FILE__, __LINE__);
         if (temp_value < -30.0e-3)
            temp_value = -30.3e-3;
         if (temp_value > -10e-3)
            temp_value = -10e-3;
         CAL_LEVELS[EVc_IOH][channel] = temp_value;

         if (load_mode[channel] == EVc_IO_ACTIVE_LOAD)
	 {
            temp_value = read_float (PEVREF, temp_pin, __FILE__, __LINE__);
	    write_float (PEVTRM, temp_pin, temp_value, __FILE__, __LINE__);
	 }
         else
            temp_value = read_float (PEVTRM, temp_pin, __FILE__, __LINE__);

         if (temp_value < -3)
            temp_value = -3;
         if (ev_ts->UserConfig.head[0].pe_type[brdnum] == EVb_PECFXHV)
            maxVal = 24.0;
         else
            maxVal = 6.5;
         if (temp_value > maxVal)
            temp_value = maxVal; //added because float errors can cause value to
         CAL_LEVELS[EVc_VREF][channel] = temp_value;


         if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
         {
            printf("Tester Channel  %d\n", channel);
            printf("Name %s\n", EV_NS(temp_pin.GetName()));
            printf("Save Level   Value\n");
            printf("Vil          %g\n", CAL_LEVELS[EVc_VIL][channel]);
            printf("Vih          %g\n", CAL_LEVELS[EVc_VIH][channel]);
            printf("Vol          %g\n", CAL_LEVELS[EVc_VOL][channel]);
            printf("Voh          %g\n", CAL_LEVELS[EVc_VOH][channel]);
            printf("Iol          %g\n", CAL_LEVELS[EVc_IOL][channel]);
            printf("Ioh          %g\n", CAL_LEVELS[EVc_IOH][channel]);
            printf("Vref         %g\n\n", CAL_LEVELS[EVc_VREF][channel]);
         }
      }  //If pins_to_cal[]
   }  //Pin Loop

   //For fixture cal we don't need to do checking as these levels
   //are over-written.
   if (GetData(EVc_CalType) == EVf_FixtureCal)
      return;

   UTLCalibration CalObject(CalID);
#define NO_CAL_LEVEL_FOUND -100

   // Process calibration levels
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pins_to_cal[channel])
      {
         if ((channel & 1) && (MUX_pins[channel - 1] == TRUE))
            continue;  		/* Don't care about levels on mux odd pins */

         CAL_LEVELS[EVc_VilVih][channel] = CalObject.GetVil2Vih(channel);
         CAL_LEVELS[EVc_VihVil][channel] = CalObject.GetVih2Vil(channel);

         CAL_LEVELS[EVc_OnHi][channel] = CalObject.GetVref2Vih(channel);
         CAL_LEVELS[EVc_OnLo][channel] = CalObject.GetVref2Vil(channel);

         CAL_LEVELS[EVc_OffLo][channel] = CalObject.GetVih2Vref(channel);
         CAL_LEVELS[EVc_OffHi][channel] = CalObject.GetVil2Vref(channel);

      }
   }

//Loop through all pins in the CalPins group, read the current value from the
//tester and save the value of VIL, VIH, and VREF levels in the CAL_LEVELS array
//If they are out of a certain range, round them up / down as necessary.
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
              
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pins_to_cal[channel])
      {
         if (((channel % 2) != 0) && (MUX_pins[channel - 1] == TRUE))
            continue;  //Skip levels checks on odd pins of MUX pin pairs.  -mpb-  981113

         temp_pin = evc_Pgid (TCH(channel));

         //Now check the Drive Transition calibration points that
         //were set up above when looping throught the CAR list.
         //If they are blank,  calculate them based on DVL, DVH, and VREF.

         //Check VREF vs VIH and VREF vs VIL to see if we can
         //calibrate I/O transitions.  If not, adjust VREF.
         if (((CAL_LEVELS[EVc_VREF][channel] + 50e-3) > CAL_LEVELS[EVc_VIH][channel]) || ((CAL_LEVELS[EVc_VREF][channel] - 50e-3) < CAL_LEVELS[EVc_VIL][channel]))
            CAL_LEVELS[EVc_VREF][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);

         //VIL -> VIH 
         if (CAL_LEVELS[EVc_VilVih][channel] == NO_CAL_LEVEL_FOUND)
         {
	     if (GetData(EVc_CalType)  == EVf_FocusCal_DCV)
	     {
		 if (GetData(EVc_DiffPin, channel))
		     CAL_LEVELS[EVc_VilVih][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
		 else
		     CAL_LEVELS[EVc_VilVih][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 4);
	     }
	     else
		 CAL_LEVELS[EVc_VilVih][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("VIL -> VIH for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting VIL -> VIH to default value of %1.3f\n\n", CAL_LEVELS[EVc_VilVih][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VIL][channel] + 50e-3) > CAL_LEVELS[EVc_VilVih][channel]) || (CAL_LEVELS[EVc_VilVih][channel] > (CAL_LEVELS[EVc_VIH][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate Vil to Vih at %1.3f with Vil = %1.3f and Vih = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_VilVih][channel], CAL_LEVELS[EVc_VIL][channel], CAL_LEVELS[EVc_VIH][channel]);
         }

         //VIH -> VIL
         if (CAL_LEVELS[EVc_VihVil][channel] == NO_CAL_LEVEL_FOUND)
         {
	    if (GetData(EVc_CalType) == EVf_FocusCal_DCV)
	    {
		if (GetData(EVc_DiffPin, channel))
		    CAL_LEVELS[EVc_VihVil][channel] = CAL_LEVELS[EVc_VIH][channel] - ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
		else
		    CAL_LEVELS[EVc_VihVil][channel] = CAL_LEVELS[EVc_VIH][channel] - ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 4);
	    }
	    else
		CAL_LEVELS[EVc_VihVil][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("VIH -> VIL for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting VIH -> VIL to default value of %1.3f\n\n", CAL_LEVELS[EVc_VihVil][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VIL][channel] + 50e-3) > CAL_LEVELS[EVc_VihVil][channel]) || (CAL_LEVELS[EVc_VihVil][channel] > (CAL_LEVELS[EVc_VIH][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate Vih to Vil at %1.3f with Vil = %1.3f and Vih = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_VihVil][channel], CAL_LEVELS[EVc_VIL][channel], CAL_LEVELS[EVc_VIH][channel]);
         }

         //Look at I/O OFF to ON-HI (Rising) Transition calibration point.
         if (CAL_LEVELS[EVc_OnHi][channel] == NO_CAL_LEVEL_FOUND)
         {
            CAL_LEVELS[EVc_OnHi][channel] = CAL_LEVELS[EVc_VREF][channel] + ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VREF][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("OFF -> ON_HI  for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting OFF -> ON_HI to default value of %1.3f\n\n", CAL_LEVELS[EVc_OnHi][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VREF][channel] + 50e-3) > CAL_LEVELS[EVc_OnHi][channel]) || (CAL_LEVELS[EVc_OnHi][channel] > (CAL_LEVELS[EVc_VIH][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate Off to On and Hi at %1.3f with Vref = %1.3f and Vih = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_OnHi][channel], CAL_LEVELS[EVc_VREF][channel], CAL_LEVELS[EVc_VIH][channel]);
         }

         //Look at I/O OFF to ON-LO (Falling)Transition calibration point.
         if (CAL_LEVELS[EVc_OnLo][channel] == NO_CAL_LEVEL_FOUND)
         {
            CAL_LEVELS[EVc_OnLo][channel] = CAL_LEVELS[EVc_VREF][channel] - ((CAL_LEVELS[EVc_VREF][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("OFF -> ON_LO  for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting OFF -> ON_LO to default value of %1.3f\n\n", CAL_LEVELS[EVc_OnLo][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VIL][channel] + 50e-3) > CAL_LEVELS[EVc_OnLo][channel]) || (CAL_LEVELS[EVc_OnLo][channel] > (CAL_LEVELS[EVc_VREF][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate Off to On and Lo at %1.3f with Vref = %1.3f and Vil = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_OnLo][channel], CAL_LEVELS[EVc_VREF][channel], CAL_LEVELS[EVc_VIL][channel]);
         }

         //Look at I/O ON-LO to OFF (Rising) Transition calibration points.
         if (CAL_LEVELS[EVc_OffHi][channel] == NO_CAL_LEVEL_FOUND)
         {
            CAL_LEVELS[EVc_OffHi][channel] = CAL_LEVELS[EVc_VIL][channel] + ((CAL_LEVELS[EVc_VREF][channel] - CAL_LEVELS[EVc_VIL][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("ON -> OFF_HI  for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting ON -> OFF_HI to default value of %1.3f\n\n", CAL_LEVELS[EVc_OffHi][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VIL][channel] + 50e-3) > CAL_LEVELS[EVc_OffHi][channel]) || (CAL_LEVELS[EVc_OffHi][channel] > (CAL_LEVELS[EVc_VREF][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate On to Off rising at %1.3f with Vil = %1.3f and Vref = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_OffHi][channel], CAL_LEVELS[EVc_VIL][channel], CAL_LEVELS[EVc_VREF][channel]);
         }

         //Look at I/O ON-HI to OFF (Falling) Transition calibration points.
         if (CAL_LEVELS[EVc_OffLo][channel] == NO_CAL_LEVEL_FOUND)
         {
            CAL_LEVELS[EVc_OffLo][channel] = CAL_LEVELS[EVc_VIH][channel] - ((CAL_LEVELS[EVc_VIH][channel] - CAL_LEVELS[EVc_VREF][channel]) / 2);
            if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
            {
               printf("ON -> OFF_LO  for channel %d (%s) is undefined\n", channel, EV_NS(temp_pin.GetName()));
               printf("Setting ON -> OFF_LO to default value of %1.3f\n\n", CAL_LEVELS[EVc_OffLo][channel]);
            }
         }

         if (((CAL_LEVELS[EVc_VREF][channel] + 50e-3) > CAL_LEVELS[EVc_OffLo][channel]) || (CAL_LEVELS[EVc_OffLo][channel] > (CAL_LEVELS[EVc_VIH][channel] - 50e-3)))
         {
            printf("** ERROR ** Channel %3d (%s), Cannot calibrate On to Off falling at %1.3f with Vih = %1.3f and Vref = %1.3f \n",
                   channel, EV_NS(temp_pin.GetName()), CAL_LEVELS[EVc_OffLo][channel], CAL_LEVELS[EVc_VIH][channel], CAL_LEVELS[EVc_VREF][channel]);
         }

         if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
         {
            printf("Tester Channel  %d\n", channel);
            printf("Name %s\n", EV_NS(temp_pin.GetName()));
            printf("Cal Level   Value\n");
            printf("Vil         %3.3gV\n", CAL_LEVELS[EVc_VIL][channel]);
            printf("Vih         %3.3gV\n", CAL_LEVELS[EVc_VIH][channel]);
            printf("Vol         %3.3gV\n", CAL_LEVELS[EVc_VOL][channel]);
            printf("Voh         %3.3gV\n", CAL_LEVELS[EVc_VOH][channel]);
            printf("Iol         %3.3gV\n", CAL_LEVELS[EVc_IOL][channel]);
            printf("Ioh         %3.3gV\n", CAL_LEVELS[EVc_IOH][channel]);
            printf("Vref        %3.3gV\n", CAL_LEVELS[EVc_VREF][channel]);
            printf("VilVih      %3.3gV\n", CAL_LEVELS[EVc_VilVih][channel]);
            printf("VihVil      %3.3gV\n", CAL_LEVELS[EVc_VihVil][channel]);
            printf("OnHi        %3.3gV\n", CAL_LEVELS[EVc_OnHi][channel]);
            printf("OnLo        %3.3gV\n", CAL_LEVELS[EVc_OnLo][channel]);
            printf("OffHi       %3.3gV\n", CAL_LEVELS[EVc_OffHi][channel]);
            printf("OffLo       %3.3gV\n\n", CAL_LEVELS[EVc_OffLo][channel]);
         }
      }  //if pins_to_cal
   }

   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "Exit EVc_PinAttrs :: SaveCalLevels\n");
}  //EVc_PinAttrs::SaveCalLevels()


//=========
// void EVc_PinAttrs::RestoreCalLevels()
// This should be called ONLY from fixture cal.
//=========
void EVc_PinAttrs::
RestoreCalLevels()
{
   int32 pin, channel;
   EV_Pgid temp_pin;
   tr_float_t temp_value;
   int *group = NULL;
   EV_Pgid temp_ppin;
    
   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "\nEnter EVc_PinAttrs :: RestoreCalLevels\n");

   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "Restoreing Levels setups for all pins in pin group");

   double tmpVal = 0.0;

//Loop through all pins in the CalPins group and restore value
//of VIL, VIH, VOL, VOH, and VREF levels to values in the CAL_LEVELS
//array
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pins_to_cal[channel])
      {
         temp_pin = TCH(channel);

         if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
         {
            printf("Restoring levels for tester channel  %d\n", channel);
            printf("Name %s\n", EV_NS(temp_pin.GetName()));
            printf("Level   Value\n");
         }

         tmpVal = CAL_LEVELS[EVc_VIL][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PEDVL , temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Vil     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_VIH][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PEDVH , temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Vih     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_VOL][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PECVL , temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Vol     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_VOH][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PECVH , temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Voh     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_IOL][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PEISRC, temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Iol     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_IOH][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            write_float (PEISNK, temp_pin, tmpVal, __FILE__, __LINE__);
            TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Ioh     %g", tmpVal);
         }

         tmpVal = CAL_LEVELS[EVc_VREF][channel];
         if ( tmpVal != TR_NO_FLOAT)
         {
            if (load_mode[channel] == EVc_IO_ACTIVE_LOAD)
            {
               write_float (PEVREF, temp_pin, tmpVal, __FILE__, __LINE__);
               TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Vref    %g", tmpVal);
            }
            else
            {
               write_float (PEVTRM, temp_pin, tmpVal, __FILE__, __LINE__);
               TR_DEBUG1(TIMING_CAL, BIT_16, FALSE, "Vtrm    %g", tmpVal);
            }
         }

         if (TR_DEBUG(TIMING_CAL, BIT_16, FALSE))
         {
            printf("Vil     %g\n", CAL_LEVELS[EVc_VIL][channel]);
            printf("Vih     %g\n", CAL_LEVELS[EVc_VIH][channel]);
            printf("Vol     %g\n", CAL_LEVELS[EVc_VOL][channel]);
            printf("Voh     %g\n", CAL_LEVELS[EVc_VOH][channel]);
            printf("Iol     %g\n", CAL_LEVELS[EVc_IOL][channel]);
            printf("Ioh     %g\n", CAL_LEVELS[EVc_IOH][channel]);
            printf("Vref    %g\n\n", CAL_LEVELS[EVc_VREF][channel]);
         }
      }  //If pins_to_cal[]
   }  //Pin Loop

   TR_DEBUG0 (TIMING_CAL, BIT_16, FALSE, "Exit EVc_PinAttrs :: RestoreCalLevels\n");
}  //EVc_PinAttrs::RestoreCalLevels()


void EVc_PinAttrs::
RestoreInitialCondition()
{
   if (!InitialConditionSaved) return;

   if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
      printf("\nEVc_PinAttrs :: RestoreInitialCondition Enter\n");
   else //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      printf("\nRestoring Original Tester Condition \n");

   int32 pinnum, location, loc;

   if (GetData(EVc_CalType) == EVf_FixtureCal)
      RestoreCalLevels();

   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      if (!pins_to_cal[pinnum]) continue;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      for (location = CPM_first, loc = 0; location < CPM_last; location += 4, loc++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         tr_write_int(CPMPTR_D2, ~0, location, 0);
         tr_write_int(FACPM, ~pinnum, InitialCondition.FACPM_data[pinnum][loc], 0);

         //Restore TSINT period timeset and pattern select.
         tr_write_int(TSCPMA, ~0, loc, 0);
         tr_write_int(TSCLTSA, ~0, InitialCondition.TSCLTSA_data[loc], 0);
      }

      tr_write_int(TGMODE, ~pinnum, InitialCondition.TGMODE_data[pinnum], 0);
      tr_write_int(PEMODE, ~pinnum, InitialCondition.PEMODE_data[pinnum], 0);
   }

   for (loc = CPM_first; loc < CPM_last; loc++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      tr_write_int(IGSTART, ~0, loc, 0);
      tr_write_int(IGINS, ~0, InitialCondition.IGINS_data[loc], 0);
      tr_write_int(IGDAT, ~0, InitialCondition.IGDAT_data[loc], 0);
      tr_write_int(DPACM, ~0, InitialCondition.DPACM_data[loc], 0);
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;

   tr_write_int(IGSTART, ~0, InitialCondition.IGSTART_data, 0);
   tr_write_int(TSCPMA,  ~0, InitialCondition.TSCPMA_data, 0);
   tr_write_int(CPATM1,  ~0, InitialCondition.CPATM1_data, 0);
   tr_write_int(CPAIFC,  ~0, InitialCondition.CPAIFC_data, 0);
   tr_write_int(CPASOC,  ~0, InitialCondition.CPASOC_data, 0);

   const int EV_MAX_OBJECT_LIST = 8192;

   {
      //  Blast and restore all pattern sequences.
      BaseSymbol *obj_list[EV_MAX_OBJECT_LIST];
      int NumObjects = EV_GetObjectPtrList(obj_list, EV_MAX_OBJECT_LIST, EV_PAT_SEQ, NULL, TRUE);
      for (int ii = 0; ii < NumObjects; ii++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         if(TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
            fprintf(stderr,"Number - %d\n", TR_GetNumOfNames(EV_PAT_SEQ));
         if (obj_list[ii] != NULL)
         {
            if(TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
               fprintf(stderr,"%d %s\n", ii, EV_NS((obj_list[ii])->GetName()));
//            ((EVO_PSeq *)obj_list[ii]) -> ForceReload ();
         }
      }
   }

   {
      //  Blast and restore all pattern setups.
      BaseSymbol *obj_list[EV_MAX_OBJECT_LIST];
      int NumObjects = EV_GetObjectPtrList(obj_list, EV_MAX_OBJECT_LIST, EV_PAT_SETUP, NULL, TRUE);
      for (int ii = 0; ii < NumObjects; ii++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         if(TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
            fprintf(stderr,"Number - %d\n", TR_GetNumOfNames(EV_PAT_SETUP));
         if (obj_list[ii] != NULL)
         {
            if(TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
               fprintf(stderr,"%d %s\n", ii, EV_NS((obj_list[ii])->GetName()));
            ((EVO_PatSetup *)obj_list[ii]) -> ForceReload ();
         }
      }
   }

   if(TR_DEBUG(TIMING_CAL, BIT_29, FALSE))
      EV_CURTP->ClearSSId(FALSE);
   else
      EV_CURTP->ClearSSId(TRUE);        
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "EVc_PinAttrs :: RestoreInitialCondition Exit");

   InitialConditionSaved = FALSE;
}  //EVc_PinAttrs::RestoreInitialCondition()


void EVc_PinAttrs::
ListFailPins(boolean prevfail, bool isTMUCal)
{
    EV_Pgid  temp_pin;
    int32 channel, numfails = 0;
    char calStr[32];

    if (isTMUCal == true) {
       strcpy(calStr, "TMU");
    }
    else {
       strcpy(calStr, "Timing");
    }

    if (prevfail)
        printf("The following pins previously failed and will not be run:\n");
    else
        printf("The following pins failed %s Calibration:\n", calStr);

    printf("\tSlot\tChan\tTester Chan\n");
    printf("\t----\t----\t-----------\n");
    for (channel = 0; channel < PINS_PER_TPA; channel++)
    {
        if (tr_sp->reset_flag != EVs_RUN_MODE) break;

	if (pins_to_cal[channel] && fail_bucket[channel])
        {
            // see /vobs/src/diags/allLib/TestHeadSetup.cxx
            unsigned int slot = PinToTestHeadSlot (channel);
            unsigned int chanMod = (channel < 512) ? channel % 16 : channel % 16 + 16;
            printf("\t%3d\t%3d\t%4d\n", slot, chanMod, channel);
            numfails++;
        }
    }

    if (!numfails)  //  This condition can occur if CTMU Cal fails due to Direct Path error or 
    {               //  zero External Factor values (LTXun16517)
        printf("\n\tNo pins failed\n");
    }

    printf("\n");
}  //EVc_PinAttrs::ListFailPins


boolean EVc_PinAttrs::
CheckFailPins()
{
    int32 channel;

    for (channel = 0; channel < PINS_PER_TPA; channel++)
    {
        if (tr_sp->reset_flag != EVs_RUN_MODE) break;

	if (pins_to_cal[channel] && fail_bucket[channel])
           return(TRUE);
    }

    return(FALSE);
}  //EVc_PinAttrs::CheckFailPins


//This function reads the system Board IDs for all installed boards.
//
void EVc_PinAttrs::
GatherSysInfo()
{
   int32 brdnum = 0, grpnum = 0, pinnum = 0;
   int32 startpin = 0, stoppin = 0, stoploop = 0;
   int32 Errors = 0, * ErrInt = &Errors;
   char tempstr[512];
   memset(tempstr, (char)0, sizeof( tempstr ));
   reg_names BdIDReg;
   tr_tpa_number TPA_NUM = 0;
   evC_board_types_t brdtype;
//   int32 tester_type = GetData(EVc_TesterType);

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_PinAttrs::GatherSysInfo ");

   //Stuff the TesterBoards struct with data from currently installed boards.

   for (grpnum = 0; grpnum < EVc_MAX_GROUPS; grpnum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      BdIDReg	= ev_name_to_reg_name("PEXBID");
      brdnum = grpnum < 32 ? grpnum : grpnum - 32;  //The brdnum for groups 32 - 63 match those in 0 - 31
      startpin = grpnum * 16;
      stoppin = startpin + 15;

      if (ev_ts->GetUserBdStatus(BdIDReg, ~0, brdnum) == INSTALLED)
      {
         brdtype = ev_ts->UserConfig.head[0].pe_type[brdnum];
         if ((grpnum >= 32) && ((brdtype != EVb_PECFX2) && (brdtype != EVb_PECHS)))
            continue;

         TesterBoards.Board_Type(grpnum, (evC_board_types_t)brdtype);

         if (!diagUseHW())
            TesterBoards.PEC_SN(grpnum, 11280000 + (brdnum * 2));
         else
            TesterBoards.PEC_SN(grpnum, ev_ts->GetBdSerialNum(BdIDReg, ~0, brdnum));

         if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
         {
            printf("Found ");
            switch (brdtype)
            {
               case EVb_PECFX:
               printf("PECFX    ");
               break;
               case EVb_PECFX2:
               printf("PECHD    ");
               break;
               case EVb_PECHS:
               if (brdnum < 32)
                  printf("PECHS    ");
               else
                  printf("PECHS/HD ");
               break;
               case EVb_PECFXHV:
               printf("PECFXHV  ");
               break;
            }
            printf(" #%2d -- ID Info =  0x%X for pins %4d - %4d\n", brdnum, TesterBoards.PEC_SN(grpnum), startpin, stoppin);
         }  //TIMING_CAL, BIT_1
      }
   }  //Group Loop

   BdIDReg = ev_name_to_reg_name("FACBID");
   if (!diagUseHW())
      TesterBoards.FACB_SN(21280000);
   else
      TesterBoards.FACB_SN(ev_ts->GetBdSerialNum(BdIDReg, ~0, 0));
   TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Found FACB - ID Info =  0x%X", TesterBoards.FACB_SN());

   BdIDReg = ev_name_to_reg_name("TMBBID");
   if (!diagUseHW())
      TesterBoards.TMBD_SN(31280000);
   else
      TesterBoards.TMBD_SN(ev_ts->GetBdSerialNum(BdIDReg, ~0, 0));
   TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Found TMBD - ID Info =  0x%X", TesterBoards.TMBD_SN());

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_PinAttrs::GatherSysInfo\n");
}  // EVc_PinAttrs::GatherSysInfo()
