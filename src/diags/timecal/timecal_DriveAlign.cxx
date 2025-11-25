////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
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
// Module: timecal_DriveAlign.cxx
// Created: February 4, 2005
// Description:
//             Drive Align function.
//
// History:
//            050204  -mpb- Created from VX6 file.
//            050805  -mpb- SPR 101471 - Fix some inconsistancies in SetupDriveTiming.
//            050321  -mpb- SPR 103885 - Add code to make sure that the diagnostic summary
//                          is filled out.  This is to support the release of dig_ck with focus cal.
//            060923  -mpb- SPR 110099 - Increase search range for MUX to accomodate MX20C.
//            061113  -mpb- SPR 111265 - Add code for proper test ID numbers.
//            070308  -mpb- SPR 112289 - Update for PECHS cards.
//            070330  -mpb- SPR 112289 - Update for PECHV cards.
//            071129  -mpb- SPR 117649 - Update for PECHS differential drive cal.
//            080111  -mpb- SPR 116117 - Add support for PECHD cards.
//            080827  -mpb- SPR 120573 - Add support for different user termination modes.
//            110620  -mpb- SPR 135746 - Convert over to Unison environment. 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_DRIVEALIGN_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(FOCUSCALMEASUREMENTS_HXX)
#include <FocusCalMeasurements.hxx>
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>
#endif

#if !defined(PECTHCONFIG_HXX)
#include "dcvPinFilter.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#endif

#include "tester_struct.h"              // for ev_ts

#include <verilogSim.hxx>

#if !defined(EVE_ACTIVESITES_HXX)
#include <etic/EVe_Sites.hxx>  //For set_active_sites.
#endif

#if !defined(EVITERATOR_HXX)
#include <evIterator.hxx>  //evPinIterator
#endif

using namespace std;
using namespace DCV;

class myTimer {
double startTime;
char label[128];
public:
myTimer (const char *labelArg) { startTime = ev_GetTime(); strncpy (label, labelArg, 128); };
~myTimer() { printf ("%s took %ss to run\n", label, feng(ev_GetTime() - startTime, 3)); };
};

extern void EVc_SelectPECHV_Atten(int32 inChan, boolean onOff);
extern void EVc_SelectPECHV_Atten(EV_Pgid inPins, boolean onOff);

EVc_DriveAlignClass::
EVc_DriveAlignClass(EVc_PinAttrs &pin_attrs,
                    EVc_TCalPrims &tcal_prims,
                    CalDLOG *dlog,
                    boolean flushDriverCache_arg) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   flushDriverCache(flushDriverCache_arg),
   CalPins(PinAttrs.EVc_CalPins()),
   CompositePins(PinAttrs.EVc_CompositePins())
{
   TCalData = NULL;
   int32 pinnum, datnum, mkrnum;

   //Initialize DRIVE search result arrays
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
         for(datnum = 0; datnum < EVc_MAX_DRIVE_SEARCH_INDEX; datnum++)
         {
            drive_search_results[pinnum][mkrnum][datnum] = TR_NO_FLOAT;
            drive_mux_search_results[pinnum][mkrnum][datnum] = TR_NO_FLOAT;
         }

      diff_drive_rf_cal[pinnum] = EVc_FINE_MID;
   }

   //Initialize data name array
   strcpy(Drive_Cal_Names[EVc_DRIVE_RISE_SEARCH]    , "Drive Rise");
   strcpy(Drive_Cal_Names[EVc_DRIVE_FALL_SEARCH]    , "Drive Fall");
   strcpy(Drive_Cal_Names[EVc_DRIVE_ON_RISE_SEARCH] , "Drive On Rise");
   strcpy(Drive_Cal_Names[EVc_DRIVE_ON_FALL_SEARCH] , "Drive On Fall");
   strcpy(Drive_Cal_Names[EVc_DRIVE_OFF_RISE_SEARCH], "Drive Off Rise");
   strcpy(Drive_Cal_Names[EVc_DRIVE_OFF_FALL_SEARCH], "Drive Off Fall");
}


void EVc_DriveAlignClass::
SetTCalDataPtr(void *data_ptr)
{
   TCalData = data_ptr;
}

tr_float_t EVc_DriveAlignClass::
GetCompSearch(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum)
{
   EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;
   if (tcal_Data != NULL)
      return (tcal_Data->GetData( datatype, tchan, mkrnum, searchnum));
   else
      return(0);
}
//GetCompSearch(EVc_MarkerData , int32 , int32 , int32 )
//{ return(16e-9); }  //Dummy for now.

tr_float_t EVc_DriveAlignClass::
CalLevel(int32 tchan, EVc_CalLevelNames levelname) { return PinAttrs.EVc_CalLevel(tchan, levelname); }

tr_float_t EVc_DriveAlignClass::
GetSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum)
{
   switch(datatype)
   {
      case EVc_DriveSearch:    return(drive_search_results[tchan][mkrnum][searchnum]);
      case EVc_DriveMuxSearch: return(drive_mux_search_results[tchan][mkrnum][searchnum]);
   }
   return 0;
}


void EVc_DriveAlignClass::
StuffSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval)
{
   switch(datatype)
   {
      case EVc_DriveSearch:
      drive_search_results[tchan][mkrnum][searchnum] = inval;
      break;
      case EVc_DriveMuxSearch:
      drive_mux_search_results[tchan][mkrnum][searchnum] = inval;
      break;
   }
}


void EVc_DriveAlignClass::
DriveAlignInit()
{
   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV))
         tr_levels(CalPins, 0.0, 2.0, -1.0, -1.0, 0.0, 0, 0.0, 0, 1.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //All comps out of the way
      else  //Standard cal
         tr_levels(CompositePins, 0.0, 3.0, -1.0, -1.0, 0.0, 0, 0.0, 0, 1.5, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //All comps out of the way
      EVt_delay(5e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.

      EVc_ResetPEIC();
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      //Mask fails on ALL pins.
      tr_write_int(CBALL, ~0, 3, 0);
      tr_write_int(FAFMTMD, ~0, 0x300000, 0);  //Mask all fails into RELOG
      tr_write_int(FAPFM, ~0, 0xFFFFFFFF, 0);
      tr_write_int(CBALL, ~0, 2, 0);

      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV))
      {
         LoadTiming(CalPins, CAL_TIMESET,  //SEARCH timeset
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
         LoadTiming(CalPins, CAL_TIMESET + 2,  //PASS timeset
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
      }
      else
      {
         dcv_PinFilter PinFilter;
         EV_Pgid HD_Pins = PinFilter.GetHdPins(CalPins);
         if (HD_Pins.NumPins() > 0) 
            write_int(SETUP, HD_Pins, 0x14000000, __FILE__, __LINE__);  //Select 3D1R, T4R

         LoadTiming(CompositePins, CAL_TIMESET,  //SEARCH timeset
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
         LoadTiming(CompositePins, CAL_TIMESET + 2,  //PASS timeset
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
      }
   }

   int32 channel;
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (!PinToCal(channel)) 
         continue;

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
         EVc_SelectPECHV_Atten(channel, FALSE);  //Bypass attenuator
   }
}  //DriveAlignInit

void EVc_DriveAlignClass::
SetupDrivePinMode(int32 searchnum)
{
   if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
   {
      switch (searchnum)
      {
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_FALL_SEARCH:
            pin_mode(CalPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
            break;
         default:
            pin_mode(CalPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT, __FILE__, __LINE__, FALSE );
      }
      return;
   }  //If standard cal

   //If focus cal

   EV_Pgid tempPin;
   int32 pinCnt, tChan, numPins = CalPins.NumPins();

   switch (searchnum)
   {
      case EVc_DRIVE_RISE_SEARCH:
      case EVc_DRIVE_FALL_SEARCH:
         pin_mode(CalPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
         break;
      default:
      {
         ev_SiteNumber siteNum;
         ev_SiteInfo active = EV_CURTP->GetActiveSites();
         ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
         set_active_sites(active);

         evPinIterator pinInfo(CalPins);
         for (tempPin = pinInfo.Next(); !pinInfo.Done(); tempPin = pinInfo.Next())  //Check group.
         {
            //Now iterate through all sites for the current temp_pin.
            for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
            {
               tChan = tempPin.GetTCNum(siteNum);

               //SPR124673 - Insure invalid pins are filted
               if ((tChan < 0) || (tChan > PINS_PER_TPA))
                  continue;

               int loadMode = PinAttrs.GetData(EVc_Pin_LoadMode, tChan);
            
               switch(loadMode)
               {
                  case EVc_IO_ACTIVE_LOAD:
                     pin_mode(tempPin, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
                     break;
                  case EVc_IO_VTT:
                     pin_mode(tempPin, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT, __FILE__, __LINE__, FALSE );
                     //__HACK__  Make sure PECFX2 VTRM is programmed.
                     tr_write_float(PEVTRM, tempPin, CalLevel(tChan, EVc_VREF), 0);
                     break;
               }
            }  //Site loop
         }  //Pin loop
      }
   }
}  //SetupDrivePinMode


//EVc_DriveAlignClass::SetupDriveAlign
//This function sets up the basic levels on all pins and also does a low-speed force
//of all pins to the proper state for each type of drive calibration.
void EVc_DriveAlignClass::
SetupDriveAlign(int32 searchnum, int32)
{
   int32 force_mode = FORCE_CLEAR;

   switch (searchnum)
   {
      case EVc_DRIVE_RISE_SEARCH:
	  if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
         tr_levels(CalPins, 0.0, 3.0, -1, -1, 0.0, 0, 0.0, 0, 1.5, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x448, 0);  //Set both IO and Driver to NORM

      force_mode = FORCE_DRIVE_LO | FORCE_IO_ON;
      break;

      case EVc_DRIVE_FALL_SEARCH:
	  if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
         tr_levels(CalPins, 0.0, 3.0, -1, -1, 0.0, 0, 0.0, 0, 1.5, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);

//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x448, 0);  //Set both IO and Driver to NORM

      force_mode = FORCE_DRIVE_HI | FORCE_IO_ON;
      break;

      case EVc_DRIVE_ON_RISE_SEARCH:
//      case EVc_DRIVE_ON_HIGH_SEARCH:
      //On-Rising waveform
      /*
      //          ----------------------           DVH
      //         /                      \
      //  -------                        --------- DVL / VTERM
      //       ON                      OFF
      */

//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x20448, 0);
      force_mode = FORCE_DRIVE_HI | FORCE_IO_OFF;

      if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
      {
         tr_levels(CalPins, -1.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0, TR_NO_FLOAT, 0, 0.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
	 //__HACK__  Make sure VTRM is programmed.
	 tr_write_float(PEVTRM, CalPins, 0.0, 0);
      }

      force_mode = FORCE_DRIVE_HI | FORCE_IO_OFF;
      break;
      case EVc_DRIVE_ON_FALL_SEARCH:
//      case EVc_DRIVE_ON_LOW_SEARCH:
      //On-Falling waveform
      //
      //  -------                        --------- DVH / VTERM
      //         \                      /
      //          ----------------------           DVL
      //        ON                     OFF

//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x20448, 0);
      force_mode = FORCE_DRIVE_LO | FORCE_IO_OFF;

      if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
      {
         tr_levels(CalPins, 0.0, 1.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0, TR_NO_FLOAT, 0, 3.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
	 //__HACK__  Make sure VTRM is programmed.
	 tr_write_float(PEVTRM, CalPins, 3.0, 0);
      }

      force_mode = FORCE_DRIVE_LO | FORCE_IO_OFF;
      break;
      case EVc_DRIVE_OFF_RISE_SEARCH:
      //Off-Rising waveform
      //
      //          ----------------------           DVH / VTERM
      //         /                      \          .
      //  -------                        --------- DVL
      //        OFF                     ON

//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x20448, 0);
      force_mode = FORCE_DRIVE_LO | FORCE_IO_ON;

      if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
      {
         tr_levels(CalPins, 0.0, 1.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0, TR_NO_FLOAT, 0, 3.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
	 //__HACK__  Make sure VTRM is programmed.
	 tr_write_float(PEVTRM, CalPins, 3.0, 0);
      }

      force_mode = FORCE_DRIVE_LO | FORCE_IO_ON;
      break;
      case EVc_DRIVE_OFF_FALL_SEARCH:
      //OFF-Falling waveform
      //
      //  -------                        --------- DVH
      //         \                      /             
      //          ----------------------           DVL / VTERM
      //         OFF                  ON

//SPR 120537 - Use pin_mode now.
//      tr_write_int(PEMODE, CalPins, 0x20448, 0);
      force_mode = FORCE_DRIVE_HI | FORCE_IO_ON;

      if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FocusCal_DCV))
      {
         tr_levels(CalPins, -1.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0, TR_NO_FLOAT, 0, 0.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
	 //__HACK__  Make sure VTRM is programmed.
	 tr_write_float(PEVTRM, CalPins, 0.0, 0);
      }

      force_mode = FORCE_DRIVE_HI | FORCE_IO_ON;
      break;
      default:
      force_mode = FORCE_CLEAR;
      break;
   }

   SetupDrivePinMode(searchnum);

   if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV))
      tr_write_int(FAFMTMD, CalPins,  0x20 | force_mode, 0);
   else
      tr_write_int(FAFMTMD, CompositePins,  0x20 | force_mode, 0);

   EVt_delay(1e-3, NULL, __FILE__, __LINE__);

   //If I/O cal then leave drive in HI or LO state due to cal in pull UP/DOWN mode.
   switch (searchnum)
   {
      case EVc_DRIVE_RISE_SEARCH:
      case EVc_DRIVE_FALL_SEARCH:
      tr_write_int(FAFMTMD, CalPins, FORCE_CLEAR, 0);  //Clear out forced values
      break;
      case EVc_DRIVE_ON_RISE_SEARCH:
      case EVc_DRIVE_OFF_FALL_SEARCH:
      tr_write_int(FAFMTMD, CalPins, 0x20 | FORCE_DRIVE_HI, 0);  //Leave force drive HI
      break;
      case EVc_DRIVE_ON_FALL_SEARCH:
      case EVc_DRIVE_OFF_RISE_SEARCH:
      tr_write_int(FAFMTMD, CalPins, 0x20 | FORCE_DRIVE_LO, 0);  //Leave force drive LO
      break;
   }

   EVc_DisableClamps();  //Make sure clamps are disabled for PECHV pins.
}  //SetupDriveAlign


void EVc_DriveAlignClass::
SetupLevels(EV_Pgid inpin, int32 drmode, boolean invert)
{
   int32 tchan = inpin.GetTCNum();
   tr_float_t compare_pt = 0.0;

   if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV))
   {
      switch(drmode)
      {
         case EVc_DRIVE_RISE_SEARCH:
         compare_pt = CalLevel(tchan, EVc_VilVih);
         break;
         case EVc_DRIVE_FALL_SEARCH:
         compare_pt = CalLevel(tchan, EVc_VihVil);
         break;
         case EVc_DRIVE_ON_RISE_SEARCH:
         compare_pt = CalLevel(tchan, EVc_OnHi);
         break;
         case EVc_DRIVE_ON_FALL_SEARCH:
         compare_pt = CalLevel(tchan, EVc_OnLo);
         break;
         case EVc_DRIVE_OFF_RISE_SEARCH:
         compare_pt = CalLevel(tchan, EVc_OffHi);
         break;
         case EVc_DRIVE_OFF_FALL_SEARCH:
         compare_pt = CalLevel(tchan, EVc_OffLo);
         break;
      }

      switch(drmode)
      {
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_ON_RISE_SEARCH:
         case EVc_DRIVE_OFF_RISE_SEARCH:
         if (invert)
            tr_levels(inpin,
                   CalLevel(tchan, EVc_VIL), CalLevel(tchan, EVc_VIH),
                   compare_pt, TR_NO_FLOAT,
                   CalLevel(tchan,EVc_IOH), 0,  //UOX - had to reverse IOH, IOL order 
                   CalLevel(tchan,EVc_IOL), 0,  //for tr_levels
                   CalLevel(tchan,EVc_VREF),
                   TR_NO_FLOAT, TR_NO_FLOAT);
         else
            tr_levels(inpin,
                   CalLevel(tchan, EVc_VIL), CalLevel(tchan, EVc_VIH),
                   TR_NO_FLOAT, compare_pt,
                   CalLevel(tchan,EVc_IOH), 0,  //UOX - had to reverse IOH, IOL order 
                   CalLevel(tchan,EVc_IOL), 0,  //for tr_levels
                   CalLevel(tchan,EVc_VREF),
                   TR_NO_FLOAT, TR_NO_FLOAT);
         break;
         case EVc_DRIVE_FALL_SEARCH:
         case EVc_DRIVE_ON_FALL_SEARCH:
         case EVc_DRIVE_OFF_FALL_SEARCH:
         if (invert)
            tr_levels(inpin,
                   CalLevel(tchan, EVc_VIL), CalLevel(tchan, EVc_VIH),
                   TR_NO_FLOAT, compare_pt,
                   CalLevel(tchan, EVc_IOH), 0,  //UOX - had to reverse IOH, IOL order 
                   CalLevel(tchan, EVc_IOL), 0,  //for tr_levels
                   CalLevel(tchan, EVc_VREF),
                   TR_NO_FLOAT, TR_NO_FLOAT);
         else
            tr_levels(inpin,
                   CalLevel(tchan, EVc_VIL), CalLevel(tchan, EVc_VIH),
                   compare_pt, TR_NO_FLOAT,
                   CalLevel(tchan, EVc_IOH), 0,  //UOX - had to reverse IOH, IOL order 
                   CalLevel(tchan, EVc_IOL), 0,  //for tr_levels
                   CalLevel(tchan, EVc_VREF),
                   TR_NO_FLOAT, TR_NO_FLOAT);
         break;
      }
   }  //if (CalType() == EVf_FocusCal)
   else
   {
      switch(drmode)
      {
         case EVc_DRIVE_RISE_SEARCH:
         write_float (PECVH, inpin, 0.75f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVH to 25% of DVL->DVH
         break;
         case EVc_DRIVE_FALL_SEARCH:
         write_float (PECVL, inpin, 2.25f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVL to 25% of DVH->DVL
         break;
         case EVc_DRIVE_ON_RISE_SEARCH:
         write_float (PECVH, inpin, 0.75f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVH to 25% of VREF->DVH
         break;
         case EVc_DRIVE_ON_FALL_SEARCH:
         write_float (PECVL, inpin, 2.25f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVL to 25% of VREF->DVL
         break;
         case EVc_DRIVE_OFF_RISE_SEARCH:
         write_float (PECVH, inpin, 0.75f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVH to 25% of DVL->VREF
         break;
         case EVc_DRIVE_OFF_FALL_SEARCH:
         write_float (PECVL, inpin, 2.25f, ev_MinorId(0), __FILE__, __LINE__);  //Write CVL to 25% of DVH->VREF
         break;
      }

      if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFXHV)
      {
         write_float(PEISRC, inpin,  24.0e-3f, ev_MinorId(0), __FILE__, __LINE__);
         write_float(PEISNK, inpin, -24.0e-3f, ev_MinorId(0), __FILE__, __LINE__);
      }
   }

   EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.
}  //EVc_DriveAlignClass::SetupLevels


void EVc_DriveAlignClass::
SetupDriveTiming(EV_Pgid inpin, int32 searchnum, int32 tstmkr, int32 pintype, boolean invert)
{
   int32 tchan = inpin.GetTCNum();
   int32 da_1 = T1_NOA, da_2 = T2_NOA, da_3 = T3_NOA, da_4 = T4_NOA;   //Drive actions
   int32 ca_1 = T1_NOA, ca_2 = T2_NOA, ca_3 = T3_NOA, ca_4 = T4_NOA;   //Compare actions
   double dt_1, dt_2, dt_3, dt_4;  //Drive times
   double ct_1, ct_2, ct_3, ct_4;  //Compare times
   double pass_time = T_50;
   double io_tweak = (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFXHV) ? 10e-9 : 0.0;
   double compSearch = 0.0;

   dt_1 = dt_2 = dt_3 = dt_4 = T_IO;
   ct_1 = ct_2 = ct_3 = ct_4 = T_IO;

   if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
   {
      if (tstmkr == EVc_T4)
      {
         tr_write_int(SETUP, ~tchan, 0x1C000000, 0);  //Select 3D1R, T1D, T2D, T4D, T1R
         if (pintype == EVc_DriveMuxSearch)
            tr_write_int(SETUP, ~(tchan - 1), 0x1C000000, 0);  //Select 3D1R, T1D, T2D, T4D, T1R
         ca_2 = -1;           //Don't clobber T4 drive action
      }
      else
      {
         tr_write_int(SETUP, ~tchan, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
         if (pintype == EVc_DriveMuxSearch)
            tr_write_int(SETUP, ~(tchan - 1), 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
         ca_1 = -1;           //Don't clobber T3 drive action
      }
   }

   switch (searchnum)
   {
      case EVc_DRIVE_RISE_SEARCH:
      if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
      {
         if (tstmkr == EVc_T4)
         {
            ca_1 = T1_ES1_HIGH;  //Use CT1 ES1_HIGH
            ct_1 = T_50;         //Set pass time to T_50
         }
         else
         {
            ca_2 = T2_ES2_HIGH;  //Use CT2 ES2_HIGH
            ct_2 = T_50;         //Set pass time to T_50
         }
      }
      else
      {
         ca_4 = T4_ES2_HIGH;  //Use CT4 ES2_HIGH
         ct_4 = T_50;         //Set pass time to T_50
      }
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ DVL
         //        T1_H             T2_L
         //  T4
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_ON_LOW;
         else
            da_4 = T4_ON_LOW;
         dt_1 = T_25;  //Search Marker
         da_1 = T1_HIGH;
         dt_2 = T_75;
         da_2 = T2_LOW;
         break;
         case EVc_T2:
         //T2 rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ DVL
         //        T2_H             T3_L
         //  T1
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         da_1 = T1_ON_LOW;
         dt_2 = T_25;  //Search Marker
         da_2 = T2_HIGH;
         dt_3 = T_75;
         da_3 = T3_LOW;
         break;
         case EVc_T3:
         //T3 rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ DVL
         //        T3_H             T4_L
         //  T2
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_LOW;
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_LOW;
         }
         da_2 = T2_ON_LOW;
         dt_3 = T_25;  //Search Marker
         da_3 = T3_HIGH;
         break;
         case EVc_T4:
         //T4 rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ DVL
         //        T4_H             T1_L
         //  T3
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_ON_LOW;
         else
            da_3 = T3_ON_LOW;
         dt_4 = T_25;  //Search Marker
         da_4 = T4_HIGH;
         dt_1 = T_75;
         da_1 = T1_LOW;
         break;
      }
      break;  //EVc_DRIVE_RISE_SEARCH

      case EVc_DRIVE_FALL_SEARCH:
      if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
      {
         if (tstmkr == EVc_T4)
         {
            ca_1 = T1_ES1_LOW;  //Use CT1 ES1_LOW
            ct_1 = T_50;        //Set pass time to T_50
         }
         else
         {
            ca_2 = T2_ES2_LOW;  //Use CT2 ES2_LOW
            ct_2 = T_50;        //Set pass time to T_50
         }
      }
      else
      {
         ca_4 = T4_ES2_LOW;  //Use CT4 ES2_LOW
         ct_4 = T_50;         //Set pass time to T_50
      }
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 falling waveform \n");
         //
         //  -------                   ------ DVH
         //         \                 /      
         //          -----------------        DVL
         //       T1_L               T2_H
         //   T4
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_ON_HIGH;
         else
            da_4 = T4_ON_HIGH;
         dt_1 = T_25;  //Search Marker
         da_1 = T1_LOW;
         dt_2 = T_75;
         da_2 = T2_HIGH;
         break;
         case EVc_T2:
         //T3 falling waveform \n");
         //
         //  -------                   ------ DVH
         //         \                 /      
         //          -----------------        DVL
         //       T2_L               T3_H
         //   T1
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         da_1 = T1_ON_HIGH;
         dt_2 = T_25;  //Search Marker
         da_2 = T2_LOW;
         dt_3 = T_75;
         da_3 = T3_HIGH;
         break;
         case EVc_T3:
         //T3 falling waveform \n");
         //
         //  -------                   ------ DVH
         //         \                 /      
         //          -----------------        DVL
         //       T3_L               T4_H
         //   T2
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_HIGH;
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_HIGH;
         }
         da_2 = T2_ON_HIGH;
         dt_3 = T_25;  //Search Marker
         da_3 = T3_LOW;
         break;
         case EVc_T4:
         //T4 falling waveform \n");
         //
         //  -------                   ------ DVH
         //         \                 /      
         //          -----------------        DVL
         //       T4_L                   T1_H
         //   T3
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_ON_HIGH;
         else
            da_3 = T3_ON_HIGH;
         dt_4 = T_25;  //Search Marker
         da_4 = T4_LOW;
         dt_1 = T_75;
         da_1 = T1_HIGH;
         break;
      }
      break;  //EVc_DRIVE_FALL_SEARCH

      case EVc_DRIVE_ON_RISE_SEARCH:
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 On-Rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ VREF
         //       T1_ON            T2_OFF
         //   T4_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_RISE_SEARCH)
            da_1 = T1_ON;
         else  //ON_HIGH
            da_1 = T1_ON_HIGH;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_OFF;
         else
            da_4 = T4_OFF;
         dt_1 = T_25;  //Search Marker
         dt_2 = T_75;
         da_2 = T2_OFF;
         dt_2 -= io_tweak;  //Back off trailing edge
         break;
         case EVc_T2:
         //T2 On-Rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ VREF
         //       T2_ON             T3_OFF
         //   T1_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_RISE_SEARCH)
            da_2 = T2_ON;
         else
            da_2 = T2_ON_HIGH;
         da_1 = T1_OFF;
         dt_2 = T_25;  //Search Marker
         dt_3 = T_75;
         da_3 = T3_OFF;
         dt_3 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T3:
         //T3 On-Rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ VREF
         //       T3_ON             T4_OFF
         //   T2_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_RISE_SEARCH)
            da_3 = T3_ON;
         else  //ON_HIGH
            da_3 = T3_ON_HIGH;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_OFF;
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_OFF;
         }
         da_2 = T2_OFF;
         dt_3 = T_25;  //Search Marker
         dt_4 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T4:
         //T4 On-Rising waveform \n");
         //
         //          ----------------        DVH
         //         /                \       .
         //  -------                  ------ VREF
         //       T4_ON            T1_OFF
         //   T3_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_RISE_SEARCH)
            da_4 = T4_ON;
         else  //ON_HIGH
            da_4 = T4_ON_HIGH;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_OFF;
         else
            da_3 = T3_OFF;
         dt_4 = T_25;  //Search Marker
         dt_1 = T_75;
         da_1 = T1_OFF;
         dt_1 -= io_tweak;  //Back of trailing edge
         break;
      }
      break;  //EVc_DRIVE_ON_RISE_SEARCH

      case EVc_DRIVE_ON_FALL_SEARCH:
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 On-Falling waveform \n");
         //
         //  -------                  ------ VREF
         //         \                /
         //          ----------------        DVL
         //       T1_ON            T2_OFF
         //   T4_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_FALL_SEARCH)
            da_1 = T1_ON;
         else  //ON_LOW
            da_1 = T1_ON_LOW;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_OFF;
         else
            da_4 = T4_OFF;
         dt_1 = T_25;  //Search Marker
         dt_2 = T_75;
         da_2 = T2_OFF;
//         dt_2 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T2:
         //T2 On-Falling waveform \n");
         //
         //  -------                  ------ VREF
         //         \                /
         //          ----------------        DVL
         //       T2_ON            T3_OFF
         //   T1_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_FALL_SEARCH)
            da_2 = T2_ON;
         else  //ON_LOW
            da_2 = T2_ON_LOW;;
         da_1 = T1_OFF;
         dt_2 = T_25;  //Search Marker
         dt_3 = T_75;
         da_3 = T3_OFF;
//         dt_3 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T3:
         //T3 On-Falling waveform \n");
         //
         //  -------                  ------ VREF
         //         \                /
         //          ----------------        DVL
         //       T3_ON            T4_OFF
         //   T2_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_FALL_SEARCH)
            da_3 = T3_ON;
         else  //ON_LOW
            da_3 = T3_ON_LOW;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_OFF;
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_OFF;
         }
         da_2 = T2_OFF;
         dt_3 = T_25;  //Search Marker
//         dt_4 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T4:
         //T4 On-Falling waveform \n");
         //
         //  -------                  ------ VREF
         //         \                /
         //          ----------------        DVL
         //       T4_ON            T1_OFF
         //   T3_OFF
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (searchnum == EVc_DRIVE_ON_FALL_SEARCH)
            da_4 = T4_ON;
         else  //ON_LOW
            da_4 = T4_ON_LOW;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_OFF;
         else
            da_3 = T3_OFF;
         dt_4 = T_25;  //Search Marker
         dt_1 = T_75;
         da_1 = T1_OFF;
//         dt_1 -= io_tweak;  //Back of trailing edge
         break;
      }
      break;  //EVc_DRIVE_ON_FALL_SEARCH

      case EVc_DRIVE_OFF_RISE_SEARCH:
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 Off-Rising waveform \n");
         //
         //           ---------------         VREF
         //          /               \        .
         //  --------                 ------- DVL
         //        T1_OFF           T2_ON
         //   T4_ON_LOW
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_ON_LOW;
         else
            da_4 = T4_ON_LOW;
         dt_1 = T_25;  //Search Marker
         da_1 = T1_OFF;
         dt_2 = T_75;
         da_2 = T2_ON;
         dt_2 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T2:
         //T2 Off-Rising waveform \n");
         //
         //           ---------------         VREF
         //          /               \        .
         //  --------                 ------- DVL
         //        T2_OFF           T3_ON
         //   T1_ON_LOW
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         da_1 = T1_ON_LOW;
         dt_2 = T_25;  //Search Marker
         da_2 = T2_OFF;
         dt_3 = T_75;
         da_3 = T3_ON;
         dt_3 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T3:
         //T3 Off-Rising waveform \n");
         //
         //           ---------------         VREF
         //          /               \        .
         //  --------                 ------- DVL
         //        T3_OFF           T4_ON
         //   T2_ON_LOW
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_ON;
            dt_1 -= io_tweak;  //Back of trailing edge
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_ON;
            dt_4 -= io_tweak;  //Back of trailing edge
         }
         da_2 = T2_ON_LOW;
         dt_3 = T_25;  //Search Marker
         da_3 = T3_OFF;
         break;
         case EVc_T4:
         //T4 Off-Rising waveform \n");
         //
         //           ---------------         VREF
         //          /               \        .
         //  --------                 ------- DVL
         //        T4_OFF           T1_ON
         //   T3_ON_LOW
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_ON_LOW;
         else
            da_3 = T3_ON_LOW;
         dt_4 = T_25;  //Search Marker
         da_4 = T4_OFF;
         dt_1 = T_75;
         da_1 = T1_ON;
         dt_1 -= io_tweak;  //Back of trailing edge
         break;
      }
      break;  //EVc_DRIVE_OFF_RISE_SEARCH

      case EVc_DRIVE_OFF_FALL_SEARCH:
      switch (tstmkr)
      {
         case EVc_T1:
         //T1 Off-Falling waveform \n");
         //
         //  --------                 ------- VREF
         //          \               /
         //           ---------------         DVH
         //         T1_OFF           T2_ON
         //   T4_ON_HIGH
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_3 = T3_ON_HIGH;
         else
            da_4 = T4_ON_HIGH;
         dt_1 = T_25;  //Search Marker
         da_1 = T1_OFF;
         dt_2 = T_75;
         da_2 = T2_ON;
//         dt_2 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T2:
         //T2 Off-Falling waveform \n");
         //
         //  --------                 ------- VREF
         //          \               /
         //           ---------------         DVH
         //         T2_OFF           T3_ON
         //   T1_ON_HIGH
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         da_1 = T1_ON_HIGH;
         dt_2 = T_25;  //Search Marker
         da_2 = T2_OFF;
         dt_3 = T_75;
         da_3 = T3_ON;
//         dt_3 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T3:
         //T3 Off-Falling waveform \n");
         //
         //  --------                 ------- VREF
         //          \               /
         //           ---------------         DVH
         //         T3_OFF           T4_ON
         //   T2_ON_HIGH
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            dt_1 = T_75;
            da_1 = T1_ON;
         }
         else
         {
            dt_4 = T_75;
            da_4 = T4_ON;
         }
         da_2 = T2_ON_HIGH;
         dt_3 = T_25;  //Search Marker
         da_3 = T3_OFF;
//         dt_4 -= io_tweak;  //Back of trailing edge
         break;
         case EVc_T4:
         //T4 Off-Falling waveform \n");
         //
         //  --------                 ------- VREF
         //          \               /
         //           ---------------         DVH
         //         T4_OFF           T1_ON
         //   T3_ON_HIGH
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
            da_2 = T2_ON_HIGH;
         else
            da_3 = T3_ON_HIGH;
         dt_4 = T_25;  //Search Marker
         da_4 = T4_OFF;
         dt_1 = T_75;
         da_1 = T1_ON;
//         dt_1 -= io_tweak;  //Back of trailing edge
         break;
      }
      break;  //EVc_DRIVE_OFF_FALL_SEARCH
   }

   LoadTiming(inpin, CAL_TIMESET,      //Load SEARCH timeset
              dt_1, da_1,
              dt_2, da_2,
              dt_3, da_3,
              dt_4, da_4,
              ct_1, ca_1,
              ct_2, ca_2,
              ct_3, ca_3,
              ct_4, ca_4);
   LoadTiming(inpin, CAL_TIMESET + 2,  //Load PASS timeset
              dt_1, da_1,
              dt_2, da_2,
              dt_3, da_3,
              dt_4, da_4,
              ct_1, ca_1,
              ct_2, ca_2,
              ct_3, ca_3,
              ct_4, ca_4);

   if (pintype == EVc_DriveSearch)
   {
      //Now setup the compare timing for the search pin
      switch(searchnum)
      {
         //           --------------
         //          /////          \			.
         //  --------                -----------
         //          ^^^^^          
         //          PPPPF          
         //          ---->          
         //          Tx_H           Tx_L
         //              ^
         //            ES2 High
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_ON_RISE_SEARCH:
         case EVc_DRIVE_OFF_RISE_SEARCH:
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH);
            //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
            if (TCalPrims.PecHV_Found())
               compSearch += 35.0e-9;
            if (tstmkr == EVc_T4)
            {
               LoadTiming(inpin, CAL_TIMESET,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          compSearch, T1_ES1_HIGH,
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }
            else
            {
               compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH);
               //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
               if (TCalPrims.PecHV_Found())
                  compSearch += 35.0e-9;
               LoadTiming(inpin, CAL_TIMESET,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          compSearch, T2_ES2_HIGH,
                          -1, -1,
                          -1, -1);
            }
         }
         else
         {
            compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH);
            //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
            if (TCalPrims.PecHV_Found())
               compSearch += 35.0e-9;
            LoadTiming(inpin, CAL_TIMESET,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       compSearch, T4_ES2_HIGH);
         }
         break;
         //  ------------             -----------
         //          \\\\\           /
         //           ---------------
         //          ^^^^^
         //          PPPPF
         //          ---->
         //          Tx_L            Tx_H
         //              ^ 
         //              ES2 Low
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_FALL_SEARCH:
         case EVc_DRIVE_ON_FALL_SEARCH:
         case EVc_DRIVE_OFF_FALL_SEARCH:
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            if (tstmkr == EVc_T4)
            {
               compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT1, EVc_COMP_ES_LOW_SEARCH);
               //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
               if (TCalPrims.PecHV_Found())
                  compSearch += 35.0e-9;
               LoadTiming(inpin, CAL_TIMESET,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          compSearch, T1_ES1_LOW,
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }
            else
            {
               compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT2, EVc_COMP_ES_LOW_SEARCH);
               //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
               if (TCalPrims.PecHV_Found())
                  compSearch += 35.0e-9;
               LoadTiming(inpin, CAL_TIMESET,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          compSearch, T2_ES2_LOW,
                          -1, -1,
                          -1, -1);
            }
         }
         else
         {
            compSearch = GetCompSearch(EVc_CompSearch, tchan, EVc_CT4, EVc_COMP_ES_LOW_SEARCH);
            //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
            if (TCalPrims.PecHV_Found())
               compSearch += 35.0e-9;
            LoadTiming(inpin, CAL_TIMESET,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       compSearch, T4_ES2_LOW);
         }
         break;
      }
   }
   else if (pintype == EVc_DriveMuxSearch)
   {
      EV_Pgid even_pin = TCH(tchan - 1);
      int32 even_chan = even_pin.GetTCNum();
      int32 dt1_event(T1_NOA), ct_event(T1_ES1_FLOAT);
      double ct_time(0.0);

      switch (searchnum)  //Set up driver on the EVEN pin.
      {
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_ON_FALL_SEARCH:
         case EVc_DRIVE_OFF_RISE_SEARCH:
         dt1_event = T1_LOW;
         break;
         case EVc_DRIVE_FALL_SEARCH:
         case EVc_DRIVE_ON_RISE_SEARCH:
         case EVc_DRIVE_OFF_FALL_SEARCH:
         dt1_event = T1_HIGH;
         break;
      }

      switch (searchnum)  //Set up comparator on the EVEN pin.
      {
         //           --------------
         //          /////          \			.
         //  --------                -----------
         //          ^^^^^          
         //          PPPPF          
         //          ---->          
         //          Tx_H           Tx_L
         //              ^
         //            ES2 High
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_ON_RISE_SEARCH:
         case EVc_DRIVE_OFF_RISE_SEARCH:
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            if (tstmkr == EVc_T4)
            {
               ct_event = T1_ES1_HIGH;
               ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH);
            }
            else
            {
               ct_event = T2_ES2_HIGH;
               ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH);
            }
         }
         else
         {
            ct_event = T4_ES2_HIGH;
            ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH);
         }
         break;
         //  ------------             -----------
         //          \\\\\           /
         //           ---------------
         //          ^^^^^
         //          FPPPP
         //          <---
         //          Tx_L            Tx_H
         //              ^ 
         //              ES2 Low
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_FALL_SEARCH:
         case EVc_DRIVE_ON_FALL_SEARCH:
         case EVc_DRIVE_OFF_FALL_SEARCH:
         if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
         {
            if (tstmkr == EVc_T4)
            {
               ct_event = T1_ES1_LOW;
               ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT1, EVc_COMP_ES_LOW_SEARCH);
            }
            else
            {
               ct_event = T2_ES2_LOW;
               ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT2, EVc_COMP_ES_LOW_SEARCH);
            }
         }
         else
         {
            ct_event = T4_ES2_LOW;
            ct_time = GetCompSearch(EVc_CompSearch, even_chan, EVc_CT4, EVc_COMP_ES_LOW_SEARCH);
         }
         break;
      }

      //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, add 35nS to stored search value
      if (TCalPrims.PecHV_Found())
         ct_time += 35.0e-9;

      if (ev_ts->UserConfig.FX_BoardChan_Map[tchan] == EVb_PECFX2)
      {
         if (tstmkr == EVc_T4)
         {
            LoadTiming(even_pin, CAL_TIMESET,  //Search Timeset
                       T_IO, dt1_event,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       ct_time, ct_event,
                       -1, -1,
                       -1, -1,
                       -1, -1);
            LoadTiming(even_pin, CAL_TIMESET + 2,  //PASS Timeset
                       T_IO, dt1_event,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       pass_time, ct_event,
                       -1, -1,
                       -1, -1,
                       -1, -1);
            //Make sure strobes on ODD pins don't happen
            LoadTiming(inpin, CAL_TIMESET,  //Search Timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, T1_NOA,
                       -1, -1,
                       -1, -1,
                       -1, -1);
            LoadTiming(inpin, CAL_TIMESET + 2,  //PASS Timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, T1_NOA,
                       -1, -1,
                       -1, -1,
                       -1, -1);
         }
         else
         {
            LoadTiming(even_pin, CAL_TIMESET,  //Search Timeset
                       T_IO, dt1_event,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       ct_time, ct_event,
                       -1, -1,
                       -1, -1);
            LoadTiming(even_pin, CAL_TIMESET + 2,  //PASS Timeset
                       T_IO, dt1_event,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       pass_time, ct_event,
                       -1, -1,
                       -1, -1);
            //Make sure strobes on ODD pins don't happen
            LoadTiming(inpin, CAL_TIMESET,  //Search Timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, T2_NOA,
                       -1, -1,
                       -1, -1);
            LoadTiming(inpin, CAL_TIMESET + 2,  //PASS Timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, T2_NOA,
                       -1, -1,
                       -1, -1);
         }
      }  //PECFX2 (PECHD)
      else
      {
         LoadTiming(even_pin, CAL_TIMESET,  //Search Timeset
                    T_IO, dt1_event,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    ct_time, ct_event);
         LoadTiming(even_pin, CAL_TIMESET + 2,  //PASS Timeset
                    T_IO, dt1_event,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    pass_time, ct_event);
         //Make sure strobes on ODD pins don't happen
         LoadTiming(inpin, CAL_TIMESET,  //Search Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
         LoadTiming(inpin, CAL_TIMESET + 2,  //PASS Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
      }  //!PECFX2 (PECHD)
   }  //else if (pintype == EVc_DriveMuxSearch)
   else if (pintype == EVc_DriveXorSearch)
   {
      EV_Pgid comp_pin, static_pin, odd_pin;
      int32 comp_chan;
      if ((tchan & 1) == 1)  //if ODD pin
      {
         comp_pin = TCH(tchan - 1);  //Always compare on EVEN pin
         odd_pin = TCH(tchan);
      }
      else
      {
         comp_pin = TCH(tchan);  //Always compare on EVEN pin
         static_pin = TCH(tchan + 1);
         odd_pin = TCH(tchan + 1);
      }
      comp_chan = comp_pin.GetTCNum();

      //Set up driver on the static pin.  If invert, since this
      //is XOR we set the driver ON and HIGH, else ON and LOW
      int32 drivevnt = invert ? T1_ON_HIGH : T1_ON_LOW;
      LoadTiming(static_pin, CAL_TIMESET,  //Search Timeset
                 T_IO, drivevnt,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1);
      LoadTiming(static_pin, CAL_TIMESET + 2,  //PASS Timeset
                 T_IO, drivevnt,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1);

      double compval;
      int32 compevnt;
      switch (searchnum)  //Set up comparator on the EVEN pin.
      {
         //           --------------
         //          /////          \			.
         //  --------                -----------
         //          ^^^^^          
         //          PPPPF          
         //          ---->          
         //          Tx_H           Tx_L
         //              ^
         //            ES2 High
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_RISE_SEARCH:
         case EVc_DRIVE_ON_RISE_SEARCH:
         case EVc_DRIVE_OFF_RISE_SEARCH:
         if (invert)
         {
            compevnt = T4_ES2_LOW;
            compval = GetCompSearch( EVc_CompSearch, comp_chan, EVc_CT4, EVc_COMP_ES_LOW_SEARCH);
         }
         else
         {
            compevnt = T4_ES2_HIGH;
            compval = GetCompSearch( EVc_CompSearch, comp_chan, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH);
         }
         LoadTiming(comp_pin, CAL_TIMESET,  //Search Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    compval, compevnt);
         LoadTiming(comp_pin, CAL_TIMESET + 2,  //PASS Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    T_50, compevnt);
         //Make sure strobes on ODD pins don't happen
         LoadTiming(odd_pin, CAL_TIMESET,  //Search Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
         LoadTiming(odd_pin, CAL_TIMESET + 2,  //PASS Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
         break;
         //  ------------             -----------
         //          \\\\\           /
         //           ---------------
         //          ^^^^^
         //          FPPPP
         //          <---
         //          Tx_L            Tx_H
         //              ^ 
         //              ES2 Low
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         case EVc_DRIVE_FALL_SEARCH:
         case EVc_DRIVE_ON_FALL_SEARCH:
         case EVc_DRIVE_OFF_FALL_SEARCH:
         if (invert)
         {
            compevnt = T4_ES2_HIGH;
            compval = GetCompSearch( EVc_CompSearch, comp_chan, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH);
         }
         else
         {
            compevnt = T4_ES2_LOW;
            compval = GetCompSearch( EVc_CompSearch, comp_chan, EVc_CT4, EVc_COMP_ES_LOW_SEARCH);
         }
         LoadTiming(comp_pin, CAL_TIMESET,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    compval, compevnt);
         LoadTiming(comp_pin, CAL_TIMESET + 2,  //PASS Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    T_50, compevnt);
         //Make sure strobes on ODD pins don't happen
         LoadTiming(odd_pin, CAL_TIMESET,  //Search Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
         LoadTiming(odd_pin, CAL_TIMESET + 2,  //PASS Timeset
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, T4_NOA);
      }
   }  //else if (pintype == EVc_DriveXorSearch)
}  //EVc_DriveAlignClass::SetupDriveTiming

void EVc_DriveAlignClass::
WriteCharData(const VFile& fileptr)
{
   int drive_mode, mkrnum, channel;

   if (fileptr.file)
   {
      for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_SEARCH_INDEX; drive_mode++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         switch(drive_mode)
         {
            case EVc_DRIVE_RISE_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_Rise\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {
                 
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
            case EVc_DRIVE_FALL_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_Fall\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
            case EVc_DRIVE_ON_RISE_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_On_Rise\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
            case EVc_DRIVE_ON_FALL_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_On_Fall\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
            case EVc_DRIVE_ON_HIGH_SEARCH:
            break;
            case EVc_DRIVE_ON_LOW_SEARCH:
            break;
            case EVc_DRIVE_OFF_RISE_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_Off_Rise\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
            case EVc_DRIVE_OFF_FALL_SEARCH:
            for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               fprintf(fileptr.file, "data T%d_Off_Fall\n", mkrnum + 1);
               for (channel = 0; channel < PINS_PER_TPA; channel++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  if (PinToCal(channel))
                     fprintf(fileptr.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode) * 1e9);
               }
            }
            break;
         }
      }
   }
}  //EVc_DriveAlignClass::WriteCharData



boolean EVc_DriveAlignClass::
DiffPinsToCal()
{
   int32 diffCnt;
   for (diffCnt = 0; diffCnt < PINS_PER_TPA; diffCnt++)  //Look for any Diff pins.
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (DiffPin(diffCnt) && PinToCal(diffCnt))
      {
         if (DiffPin(diffCnt))
         {
            if (TR_DEBUG(TIMING_CAL, BIT_15, FALSE))
               DLOG->DLOGflt.printf("channel %4d is a DIFF pin, will perform DIFF cal", diffCnt);
         }
         return(TRUE);
      }
   }
   return(FALSE);
}

boolean EVc_DriveAlignClass::
Execute()
{
   char calfilePath[1024];
   char focusMeasurementFileName[1024];
   char testDesc[64];
   int version = EV_CURTP->GetDriverCacheVersion(); // Used to force remeasure of drivers, bump to not use cached values   
   memset(focusMeasurementFileName, (char)0, sizeof(focusMeasurementFileName));
   int32 channel;
   int32 drive_mode, mkrnum;

   EV_Pgid temp_pin;

   //boolean meas_failed;
   boolean retval = RETURN_PASS;  //Return value of function.
   //Vars used in search repeatability
   double max_search;  //Maximum search value
   double min_search;  //Minimum search value
   double sval_slope;
   double std_deviation;
   double average_search;

   EVc_CalLevelNames levelType[EVc_MAX_DRIVE_SEARCH_INDEX], startLevelType[EVc_MAX_DRIVE_SEARCH_INDEX];

   levelType[EVc_DRIVE_RISE_SEARCH] = EVc_VilVih;
   levelType[EVc_DRIVE_FALL_SEARCH] = EVc_VihVil;
   levelType[EVc_DRIVE_ON_RISE_SEARCH] = EVc_OnHi;
   levelType[EVc_DRIVE_ON_FALL_SEARCH] = EVc_OnLo;
   levelType[EVc_DRIVE_OFF_RISE_SEARCH] = EVc_OffHi;
   levelType[EVc_DRIVE_OFF_FALL_SEARCH] = EVc_OffLo;
   startLevelType[EVc_DRIVE_RISE_SEARCH] = EVc_VIL;
   startLevelType[EVc_DRIVE_FALL_SEARCH] = EVc_VIH;
   startLevelType[EVc_DRIVE_ON_RISE_SEARCH] = EVc_VREF;
   startLevelType[EVc_DRIVE_ON_FALL_SEARCH] = EVc_VREF;
   startLevelType[EVc_DRIVE_OFF_RISE_SEARCH] = EVc_VIL;
   startLevelType[EVc_DRIVE_OFF_FALL_SEARCH] = EVc_VIH;

   DLOG->DLOGflt.setUnit("S");
   DLOG->DLOGflt.setDisableScaling(FALSE);
   DLOG->DLOGflt.setScale(DLOG_SCALE_AUTO);

   if ((CalType() == EVf_FocusCal_DCV) || (CalType() == EVf_FocusCal))
      DLOG->SetTestTitle("FocusCal: Drive Marker Alignment");
   else
      DLOG->SetTestTitle("TimeCal Drive Marker Alignment");

   DLOG->DLOGflt.setAttributeColumnWidth(15);
   DLOG->DLOGint.setAttributeColumnWidth(15);
   DLOG->DLOGflt.setTestIDIncrement(0);
   calpath (calfilePath);
   snprintf (focusMeasurementFileName, sizeof(focusMeasurementFileName), "%s/FocusCalMeasurements", calfilePath);
   //
   // Delete the cached focus cal measurements if we are running system cal
   if (CalType() != EVf_FocusCal && focusCalMeasurementTable)
   {
      delete focusCalMeasurementTable;
      focusCalMeasurementTable = NULL;
   }
   //
   // If we are running focus cal, create the measurements cache if it doesn't exist already
   if (CalType() == EVf_FocusCal && !focusCalMeasurementTable)
   {
      EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;
      signed int timestamp = (tcal_Data != NULL) ? tcal_Data->GetTimeStamp(EVc_TimeStampFile) : 0;
      focusCalMeasurementTable = new FocusCalMeasurementTable(timestamp);

      if (!flushDriverCache)
      {
         ifstream focusMeasurementFile (focusMeasurementFileName);
         if (focusMeasurementFile.good())
         {
             DLOG->DLOGflt.dlog_printf("Reading stored focus cal measurements from file: %s\n", focusMeasurementFileName);

            focusMeasurementFile >> *focusCalMeasurementTable;
            focusMeasurementFile.close();
         }
      }
   }

   //The following code will save the search data to a file in xyPlot format
   char  buf[256];                          // Temporary storage for VFile
   VFile data(  buf, "TimeCal::DriveAlign");
   VFile rpt(   buf, "TimeCal::DriveAlign");
   VFile spread(buf, "TimeCal::DriveAlign");

   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
   {
      if (data.fileopen("drive_data.xyp", -1, "wb"))
      {
         fprintf(data.file, "plot_title Drive Search Value\n");
         fprintf(data.file, "x_title Channel\n");
         fprintf(data.file, "y_title Search Result\n");
         fprintf(data.file, "y_unit nS\n");
         fprintf(data.file, "lines\n");
         fprintf(data.file, "user_grids\n");
         fprintf(data.file, "user_grid_x_step 16\n");
         fprintf(data.file, "number_sets 8\n");
      }
   }

   if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && diagUseHW())
   {
      if (rpt.fileopen("drive_rpt_data.xyp", -1, "wb"))
      {
         fprintf(rpt.file, "plot_title Drive Search Repeatability\n");
         fprintf(rpt.file, "x_title Search Number\n");
         fprintf(rpt.file, "y_title Search Result\n");
         fprintf(rpt.file, "y_unit nS\n");
         fprintf(rpt.file, "lines\n");
         fprintf(rpt.file, "user_grids\n");
         fprintf(rpt.file, "user_grid_x_step 16\n");
         fprintf(rpt.file, "number_sets 8\n");
      }

      if (spread.fileopen("drive_rpt_spread.xyp", -1, "wb"))
      {
         fprintf(spread.file, "plot_title Drive Search Repeatability Spread For %d Measurements\n", EVc_MaxSearchRpt);
         fprintf(spread.file, "x_title Channel\n");
         fprintf(spread.file, "y_title Search Spread\n");
         fprintf(spread.file, "y_unit pS\n");
         fprintf(spread.file, "lines\n");
         fprintf(spread.file, "user_grids\n");
         fprintf(spread.file, "user_grid_x_step 16\n");
         fprintf(spread.file, "number_sets 8\n");
      }
   }

   //Call initialization function
   DriveAlignInit();

   if (CalType() == EVf_FocusCal)
   {
      if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
      {
         //SPR 78819 - We're potentially adding some pins to the CalPins group after the initial
         //            disconnect statement has been called so do it here to make sure that the
         //            relays are open.  -mpb- 2003/10/14
         tr_disconnect(CalPins, (ev_RTLS_relays) (MEAS_RELAY | DCL_RELAY), 1e-3);

         //Need to make sure that the necessary PECHV relays are closed so we can
         //look at the drive with the compare.
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            if (!PinToCal(channel)) 
               continue;

            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               EVc_SelectPECHV_Atten(channel, FALSE);  //Bypass attenuator
         }
      }
   }

   for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
   {
      for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_SEARCH_INDEX; drive_mode++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         int32 test_id_save = DLOG->DLOGflt.getTestID();

         reg_names smkr;
         switch(mkrnum)
         {
            case EVc_T1: smkr = TGD1; break;
            case EVc_T2: smkr = TGD2; break;
            case EVc_T3: smkr = TGD3; break;
            case EVc_T4: smkr = TGD4; break;
         }

         //Don't do these two modes.
         if ((drive_mode == EVc_DRIVE_ON_HIGH_SEARCH) || (drive_mode == EVc_DRIVE_ON_LOW_SEARCH))
            continue;

         if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
         {
            if (spread.file)
            {
               switch(drive_mode)
               {
                  case EVc_DRIVE_RISE_SEARCH:
                  fprintf(spread.file, "data T%d_Rise\n", mkrnum + 1);
                  break;
                  case EVc_DRIVE_FALL_SEARCH:
                  fprintf(spread.file, "data T%d_Fall\n", mkrnum + 1);
                  break;
               }
            }
         }

         if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            SetupDriveAlign(drive_mode, mkrnum);

//            if ((CalType() == EVf_FocusCal)/* && (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/
//                || (CalType() != EVf_FocusCal))
//            DLOG->DLOGflt.dlog_printf("  Calibrate T%d %s\n", mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]));
	 printf("  Calibrate T%d %s\n", mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]));

/***********************************************************************************************/
         memset(xor_pins, 0, sizeof(xor_pins));
         boolean xor_found = FALSE;
         //
         // Initialize channel
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

//SKIP I/O mode searches for PECHV for now
if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) &&
    ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
{
   search_pins[channel] = 0; // skip this channel
   continue;
}

            if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
               continue; // skip I/O cal in XOR and LV modes.

            search_pins[channel] = 1; // start off assuming we will measure this channel
            xor_pins[channel] = 0;    //assume non-XOR pin.

            if (!PinToCal(channel)) 
               search_pins[channel] = 0; // skip this channel
            //
            // Skip normal mode measurement of odd pins in Focus cal
            // if even pin is MUX, XOR, or DIFF
            if (((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV)) &&
		((channel % 2) != 0) &&
                (MuxPin(channel - 1) || XOR_Pin(channel - 1) || DiffPin(channel - 1)))
	    {
               search_pins[channel] = 0; // skip this channel
	    }

            if (!search_pins[channel]) continue;

            if (((channel & 1) == 0) && XOR_Pin(channel))
            {
               xor_found = TRUE;
               xor_pins[channel] = 1;
            }

            //
            // Test to see if we already have this measurement
            if (CalType() == EVf_FocusCal && !TR_DEBUG(TIMING_CAL, BIT_10, FALSE))
            {
               int flags = (DiffPin(channel) ? FLG_DIFF : 0) | (LV_Pin(channel) ? FLG_LV : 0) | (XOR_Pin(channel) ? FLG_XOR : 0);
               if (PinAttrs.GetData(EVc_Pin_LoadMode, channel) == EVc_IO_VTT)
               {
                  switch (drive_mode)
                  { 
                     case EVc_DRIVE_RISE_SEARCH:
                     case EVc_DRIVE_FALL_SEARCH:
                        //do nothing
                        break;
                     default:
                        flags |= FLG_IO_VTT;
                  }
               }

               double level = CalLevel(channel, levelType[drive_mode]);
               double start_level = CalLevel(channel, startLevelType[drive_mode]);
               double measurement = focusCalMeasurementTable->get (channel, drive_mode, mkrnum, version, flags, level, start_level);
               if (measurement != TR_NO_FLOAT) // No need to do this measurement, we have it in the database
               {
                  TR_DEBUG4(TIMING_CAL, BIT_15, FALSE, "Channel %4d  T%d %s -- using previous measurement %fnS",
                            channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), measurement * 1e9);
                  StuffSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode, measurement);
                  search_pins[channel] = 0;
                  DLOG->DLOGflt.pass(channel);  // SPR 103885  Mark channel as passing for summary.
                  continue;
               }
               else
               {
                  TR_DEBUG3(TIMING_CAL, BIT_15, FALSE, "Channel %4d  T%d %s -- previous measurement not found so remeasuring",
                            channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]));
               }
            }

            if ((EVt_CONNECTED_TO_TESTER) || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            {
               temp_pin = TCH(channel);  //Get PGID for tester channel
               SetupDriveTiming(temp_pin, drive_mode, mkrnum);  //Set up drive timing in pin being tested.
               SetupLevels(temp_pin, drive_mode);

               int even_chan = channel - (channel % 2), odd_chan = even_chan + 1;
               if (TesterType() == EVX_VX6)
               {
                  if
                     (XOR_Pin(even_chan))
                  {
                     //Set Drive XOR
                     //Force odd channel to OFF
                     //Disable search on odd channel
//                     EVc_SetupPEDIFF(TCH(even_chan), 0x1092);
                     tr_write_int(FAFMTMD, ~odd_chan, FORCE_OFF_LO, 0);
                     search_pins[odd_chan] = 0;
                  }
                  else if (DiffPin(even_chan))
                  {
                     //Drive DIFF
                     //Force odd channel to OFF
                     //Disable search on odd channel
                     EVc_SetupPEDIFF(TCH(even_chan), 0x900000); //Set differential mode
                     tr_write_int(FAFMTMD, ~odd_chan, FORCE_OFF_LO, 0);
                     search_pins[odd_chan] = 0;
                  }
               }  //if (TesterType() == EVX_VX6)
            }
         }

         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            sstatus[channel] = 0;
            xor_sstatus[channel] = 0;
         }

/***********************************************************************************************/
         //
         // Parallel time search
         if (diagUseHW())
            CalibrationSearch_Parallel (search_pins, parallel_results, smkr, CAL_TIMESET, FALSE,
                                        2e-9, T_50 - 5e-9, FALSE, sstatus);
/***********************************************************************************************/

         //If any XOR pins measure the inverted signal
         if (xor_found)
         {
            int32 odd_chan;
            for (channel = 0; channel < PINS_PER_TPA; channel+=2, odd_chan = channel-1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

               if ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH))
                  continue; // skip I/O cal in XOR and LV modes.

               if (xor_pins[channel])
               {
                  temp_pin = TCH(channel);  //Get PGID for tester channel
                  if (drive_mode == EVc_DRIVE_RISE_SEARCH)
                     tr_write_float (PECVH, ~channel, -1.0, 0);  //Reset CVH on compare pin
                  else
                     tr_write_float (PECVL, ~channel, -1.0, 0);  //Reset CVH on compare pin
                  SetupDriveTiming(temp_pin, drive_mode, mkrnum, EVc_DriveXorSearch, TRUE);  //Set up drive timing in pin being tested.
                  SetupLevels(temp_pin, drive_mode, TRUE);
                  odd_chan = channel + 1;
                  //Force odd channel to OFF and HIGH
                  tr_write_int(FAFMTMD, ~odd_chan, FORCE_OFF_HI, 0);
               }
            }

            if (diagUseHW())
               CalibrationSearch_Parallel (xor_pins, xor_results, smkr, CAL_TIMESET, FALSE,
                                           T_25 - 3e-9, T_25 + 10e-9, FALSE, xor_sstatus);
         }

         //
         // Store search results
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
//__HACK__HACK__HACK__  2007/04/17 -mpb-
//Having trouble with getting I/O searches to work on PECHV due
//to very long OFF transition times.  For now substitute DRIVE_RISE_SEARCH
//for all I/O mode search values.  PECHV ONLY!
if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) &&
    ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
{
   StuffSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode, GetSearchData(EVc_DriveSearch, channel, mkrnum, EVc_DRIVE_RISE_SEARCH));
   continue;
}

            if (!search_pins[channel])
               continue;

            if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
               continue; // skip I/O cal in XOR and LV modes.

            double results = (diagUseHW() ? parallel_results[channel] : 17e-9 + (mkrnum * 1e-9) + (drive_mode * 10e-9) + (channel * 1e-12));   

            //If sim and PECHV in config add fake offset
            if ((!diagUseHW()) && (TCalPrims.PecHV_Found()))
               results += 35.0e-9;

            if (xor_pins[channel])
            {
               if ((TR_DEBUG(TIMING_CAL, BIT_15, FALSE))/* && !(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
                   DLOG->DLOGflt.dlog_printf("Channel %4d  T%d %s   Norm = %fnS, Inv = %fns, Ave = %fnS, Diff = %fpS\n",
                         channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]),
                         results * 1e9, xor_results[channel] * 1e9,
                         ((results + xor_results[channel]) / 2) * 1e9,
                         (results - xor_results[channel]) * 1e12);
               results = (results + xor_results[channel]) / 2;
            }

            StuffSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode, results);
            //
            // Store measurement results in the Focus Cal measurement file
            if (CalType() == EVf_FocusCal && (!sstatus[channel] || (XOR_Pin(channel) && !xor_sstatus[channel])))
            {
               int flags = (DiffPin(channel) ? FLG_DIFF : 0) | (LV_Pin(channel) ? FLG_LV : 0) | (XOR_Pin(channel) ? FLG_XOR : 0);
               if (PinAttrs.GetData(EVc_Pin_LoadMode, channel) == EVc_IO_VTT)
               {
                  switch (drive_mode)
                  { 
                     case EVc_DRIVE_RISE_SEARCH:
                     case EVc_DRIVE_FALL_SEARCH:
                        //do nothing
                        break;
                     default:
                        flags |= FLG_IO_VTT;
                  }
               }
               double level = CalLevel(channel, levelType[drive_mode]);
               double start_level = CalLevel(channel, startLevelType[drive_mode]);
               double tmpResults = results;
               //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
               //before storage for backward compatability.
               if (TCalPrims.PecHV_Found())
                  tmpResults -= 35.0e-9;

               focusCalMeasurementTable->add (channel, drive_mode, mkrnum, version, flags, level, start_level, tmpResults);          
            }
         } // channel loop
/***********************************************************************************************/
         //
         // Parallel Repeatability Test
         if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && ((drive_mode == EVc_DRIVE_RISE_SEARCH) || (drive_mode == EVc_DRIVE_FALL_SEARCH)))
         {
            DLOG->DLOGflt.printf("  Begin drive search measure repeat test for all channels\n");
            int32 srchcnt = 0;
            for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
               CalibrationSearch_Parallel (search_pins, search_parallel_results[srchcnt], smkr, CAL_TIMESET, FALSE,
                                           T_25 - 3e-9, T_25 + 10e-9, FALSE, sstatus);

            }

            for (channel = 0; channel < PINS_PER_TPA; channel++)
            {
               // if we are not calibrating this pin or if odd chan and the corresponding even pin is a Mux pin
               if (!PinToCal(channel) || ((channel % 2 != 0) && (MuxPin(channel - 1))))
                  continue;
   
               //Copy values for current channel from repeat array into search_vals
               for (int index = 0; index < EVc_MaxSearchRpt; index++)
                  search_vals[index] = search_parallel_results[index][channel];

//               if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               {
                     for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
                        DLOG->DLOGflt.dlog_printf("Channel %4d, T%d %s, search #%3d = %10.6fnS\n",
                        channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), srchcnt, 
                        search_vals[srchcnt] * 1e9);
               }
   
               ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);
   
               if (rpt.file)
               {
                  switch(drive_mode)
                  {
                     case EVc_DRIVE_RISE_SEARCH:
                     fprintf(rpt.file, "data CH%d_T%d_Rise\n", channel, mkrnum + 1);
                     break;
                     case EVc_DRIVE_FALL_SEARCH:
                     fprintf(rpt.file, "data CH%d_T%d_Fall\n", channel, mkrnum + 1);
                     break;
                  }
               }
   
               for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)  //Get average of all searches
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
   
                  if (rpt.file)
                  {
                     switch(drive_mode)
                     {
                        case EVc_DRIVE_RISE_SEARCH:
                        case EVc_DRIVE_FALL_SEARCH:
                        fprintf(rpt.file, " %4d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
                        break;
                     }
                  }
               }
   
               DLOG->DLOGflt.printf("Channel %4d, T%d %s,  min_search = %10.6fnS, max_search = %10.6fnS\n",
                                    channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), min_search * 1e9, max_search * 1e9);
               DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                                    fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e9);
   
               if (spread.file)
               {
                  switch(drive_mode)
                  {
                     case EVc_DRIVE_RISE_SEARCH:
                     case EVc_DRIVE_FALL_SEARCH:
                     fprintf(spread.file, " %4d  %10.5f\n", channel, fabs(min_search - max_search) * 1e12);
                     break;
                  }
               }
            } // channel loop
         }  //if (BIT_9)
/***********************************************************************************************/
         //
         //
         // Test pass/fail status of search results
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            // if we are not calibrating this pin or if odd chan and the corresponding even pin is a Mux pin or Diff pin
            if (!search_pins[channel])
               continue;

            if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
               continue; // skip I/O cal in XOR and LV modes.

            int32 testIdOff = GetTestID_Off(channel);
            DLOG->DLOGflt.setTestID(test_id_save + testIdOff);

            //SPR 112289 - since we're subtracting out any assosciated length difference
            //from the compare search values before they're stored they should be close
            //to the T_25 value, therefore we'll just use that value.
            double targVal = T_25;
            double tempUpper = targVal, tempLower = targVal - 5e-9;
            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               tempUpper += 7e-9;
            else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
            {
               tempUpper += 10e-9;
               tempLower -= 20e-9;
            }
            else
            {
               tempUpper += 5e-9;

               if (TCalPrims.PecHV_Found())
               {
                  tempUpper += 5e-9;
                  tempLower -= 5e-9;
               }
            }

            DLOG->SetParameters(targVal, tempLower, tempUpper);
            if (!diagUseHW())
            {
               //Set higher upper limit for simulate mode
               if (TCalPrims.PecHV_Found())
                  DLOG->DLOGflt.setUpper(130e-9);
               else
                  DLOG->DLOGflt.setUpper(100e-9);
            }

            tr_float_t tempdat = GetSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode);
   
            if (sstatus[channel] || (XOR_Pin(channel) && xor_sstatus[channel]))
            {
               printf ("Time search failed for channel %d\n", channel);
               DLOG->SetPinFail(channel);
            }

            snprintf(testDesc, sizeof(testDesc), "T%d %s", mkrnum + 1, (char *)EV_NS(Drive_Cal_Names[drive_mode]));
            if (sstatus[channel] || (!DLOG->TestFloat(channel, (char *)EV_NS(Drive_Cal_Names[drive_mode]), tempdat, testDesc)))
            {
               //meas_failed = TRUE;
               FailBucket(channel, TRUE);
               CalValid(channel, FALSE);
               retval = RETURN_FAIL;
               if (sstatus[channel])
                  DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align - time search failed");
               else
                  DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align - measurement out of range");

	       if (sstatus[channel])
	       {
		   //For some reason the datalogger forgets this
		   //information if the search fails.
		   DLOG->DLOGflt.setUnit("S");
		   DLOG->DLOGflt.setDisableScaling(FALSE);
		   DLOG->DLOGflt.setScale(DLOG_SCALE_AUTO);
	       }
            }
            else
            {
               //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
               //before storage for backward compatability.
               if (TCalPrims.PecHV_Found())
               {
//                  tempdat -= 35.0e-9;
                  StuffSearchData(EVc_DriveSearch, channel, mkrnum, drive_mode, tempdat - 35.0e-9);
               }
               DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Drive Align");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
            {
               switch(drive_mode)
               {
                  case EVc_DRIVE_RISE_SEARCH:
                  case EVc_DRIVE_ON_RISE_SEARCH:
                  case EVc_DRIVE_OFF_RISE_SEARCH:

                  RunShmooPlot(channel, smkr,
                               50, -100e-3, 3.5,
                               100, 19e-9, 23e-9,
                               EVc_LBLENGTH_TDR, EVc_USE_CVH);
                  break;
                  case EVc_DRIVE_FALL_SEARCH:
                  case EVc_DRIVE_ON_FALL_SEARCH:
                  case EVc_DRIVE_OFF_FALL_SEARCH:
                  RunShmooPlot(channel, smkr,
                               50, -100e-3, 3.5,
                               100, 19e-9, 23e-9,
                               EVc_LBLENGTH_TDR, EVc_USE_CVL);
                  break;
               }
            }

            if ((TR_DEBUG(TIMING_CAL, BIT_15, FALSE))/* && !(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
            {
               DLOG->DLOGflt.dlog_printf("Channel %4d  T%d %s =  %fnS\n",
                      channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), tempdat * 1e9);
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "In DriveAlign Pin Loop - after search!!!!!");
               EV_BreakPoint(outstr);
            }

            DLOG->DLOGflt.setTestID(test_id_save);  //Reset test ID to base
         } // channel loop
/***********************************************************************************************/
         //
         // Reset timing and levels
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            if (!search_pins[channel])
               continue;
   
            if ((EVt_CONNECTED_TO_TESTER) || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            {
               temp_pin = TCH(channel);  //Get PGID for tester channel
               write_float (PECVL, temp_pin, -1.0f, ev_MinorId(0), __FILE__, __LINE__);   //Reset CVL on compare pin
               write_float (PECVH, temp_pin, -1.0f, ev_MinorId(0), __FILE__, __LINE__);  //Reset CVH on compare pin
               EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.
   
               LoadTiming(temp_pin, CAL_TIMESET,
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
               LoadTiming(temp_pin, CAL_TIMESET + 2,
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);

               EVc_SetupPEDIFF(TCH(channel), 0x800000);  //Reset differential mode
               tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0);

            }  //If connected_to_tester
         }  //Pin Loop

         DLOG->DLOGflt.incrementTestID(100000);

      }  //for drive_mode
   }  //for mkrnum

   if (data.file)
      WriteCharData(data);

   // *********************************************************************************
   // *******************************  Drive MUX code:  *******************************
   // *********************************************************************************

   boolean domux = ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV)) ? FALSE : TRUE;
   int32 muxcnt = 0;
   for (muxcnt = 0; muxcnt < PINS_PER_TPA; muxcnt++)  //Look for any MUX pins.
      mux_search_pins[muxcnt] = (PinToCal(muxcnt) && (muxcnt % 2) &&
                                 (MuxPin(muxcnt) || XOR_Pin(muxcnt) || (CalType() != EVf_FocusCal) || (CalType() != EVf_FocusCal_DCV))) ? 1 : 0;

   if (!domux)
   {
      //
      //First, look for a pin to be calibrated in MUX mode:
      for (muxcnt = 0; muxcnt < PINS_PER_TPA; muxcnt++)  //Look for any MUX pins.
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
   
         if ((MuxPin(muxcnt) || XOR_Pin(muxcnt)) && PinToCal(muxcnt))
         {
            if (MuxPin(muxcnt))
            {
               if (TR_DEBUG(TIMING_CAL, BIT_15, FALSE))
                  DLOG->DLOGflt.printf("channel %4d is a mux pin, will perform mux cal", muxcnt);
            }
            if (XOR_Pin(muxcnt))
            {
               if (TR_DEBUG(TIMING_CAL, BIT_15, FALSE))
                  DLOG->DLOGflt.printf("channel %4d is a XOR pin, will perform XOR cal", muxcnt);
            }
               
            domux = TRUE;
            break;
         }
      }
   }
   //
   //Any MUX pins found?  If so, calibrate them!
   if (domux)
   {
      int32 even_chan;
      EV_Pgid  odd_pin, even_pin;

      EVc_SetupMUX(-1, EVc_DriveCal, FALSE);  //Disable Drive MUX on all pins

      for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         reg_names smkr;
         switch(mkrnum)
         {
            case EVc_T1: smkr = TGD1; break;
            case EVc_T2: smkr = TGD2; break;
            case EVc_T3: smkr = TGD3; break;
            case EVc_T4: smkr = TGD4; break;
         }

         for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_SEARCH_INDEX; drive_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            if ((drive_mode == EVc_DRIVE_ON_HIGH_SEARCH) || (drive_mode == EVc_DRIVE_ON_LOW_SEARCH))
               continue;

            int32 test_id_save = DLOG->DLOGflt.getTestID();

            if ((CalType() == EVf_FocusCal) /*&& (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/
                || (CalType() != EVf_FocusCal))
               DLOG->DLOGflt.printf("  Calibrate T%d %s MUX\n", mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]));

            if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               SetupDriveAlign(drive_mode, mkrnum);

            memset(xor_pins, 0, sizeof(xor_pins));
            boolean xor_found = FALSE;
            //
            // Initialize channel
            for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel-1)
            {
               //For some reason the datalogger forgets this
               //information if you have non-contiguous pins.
               DLOG->DLOGflt.setUnit("S");
	       DLOG->DLOGflt.setDisableScaling(FALSE);
	       DLOG->DLOGflt.setScale(DLOG_SCALE_AUTO);

               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

//SKIP I/O mode searches for PECHV for now
if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) &&
    ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
{
   mux_search_pins[channel] = 0; // skip this channel
   continue;
}
               if (!PinToCal(channel))
                  continue;  //skip even-numbered or non-mux channels

               if (!MuxPin(even_chan) && !XOR_Pin(channel) && ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV)))
                  continue; // skip non-mux pins in Focus Cal

               if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                  continue; // skip I/O cal in XOR and LV modes.

               mux_search_pins[channel] = 1;
               xor_pins[channel] = 0;    //assume non-XOR pin.

               //NOTE: This was commented out for some reason without an explanation - I put it back in
               //      to prevent odd channels from running if the even channel has failed or has an
               //      invalid standard cal (probably means it failed also).  -mpb- 09/04/98
               if (FailBucket(even_chan))
               {
                  if ((mkrnum == 0) && (drive_mode == EVc_DRIVE_RISE_SEARCH))
                     DLOG->DLOGflt.printf("**Channel %4d (EVEN channel Mux Pair for channel %4d) failed previously, "
                                          "will skip DRIVE searches on channel %4d. \n",
                                          even_chan, channel, channel);
                  mux_search_pins[channel] = 0;
                  CalValid(channel, FALSE);
                  continue;                // bad channel, so get next channel.
               }

               if (XOR_Pin(channel))
               {
                  xor_found = TRUE;
                  xor_pins[channel] = 1;
               }

               //
               // Test to see if we already have this measurement
               if (CalType() == EVf_FocusCal && !TR_DEBUG(TIMING_CAL, BIT_10, FALSE))
               {
                  int flags = (DiffPin(channel) ? FLG_DIFF : 0) | FLG_MUX | (LV_Pin(channel) ? FLG_LV : 0) | (XOR_Pin(channel) ? FLG_XOR : 0);
                  if (PinAttrs.GetData(EVc_Pin_LoadMode, channel) == EVc_IO_VTT)
                  {
                     switch (drive_mode)
                     { 
                        case EVc_DRIVE_RISE_SEARCH:
                        case EVc_DRIVE_FALL_SEARCH:
                           //do nothing
                           break;
                        default:
                           flags |= FLG_IO_VTT;
                     }
                  }

                  double level = CalLevel(even_chan, levelType[drive_mode]);
                  double start_level = CalLevel(even_chan, startLevelType[drive_mode]);
                  double measurement = focusCalMeasurementTable->get (channel, drive_mode, mkrnum, version, flags, level, start_level);
                  if (measurement != TR_NO_FLOAT) // No need to do this measurement, we have it in the database
                  {
                     TR_DEBUG4(TIMING_CAL, BIT_15, FALSE, "Channel %4d  T%d %s -- using previous measurement %fnS",
                               channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), measurement * 1e9);
                     StuffSearchData(EVc_DriveMuxSearch, channel, mkrnum, drive_mode, measurement);
                     mux_search_pins[channel] = 0;
                     DLOG->DLOGflt.pass(channel);  // SPR 103885  Mark channel as passing for summary.
                     continue;
                  }
                  else
                  {
                     TR_DEBUG3(TIMING_CAL, BIT_15, FALSE, "Channel %4d  T%d %s -- previous measurement not found so remeasuring",
                               channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]));
                  }
               }

               odd_pin = TCH(channel);  //Get PGID for tester channel
               if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               {
                  if (XOR_Pin(even_chan))
                     SetupDriveTiming(odd_pin, drive_mode, mkrnum, EVc_DriveXorSearch);    //Set drive timing on ODD pin
                  else
                  {
                     EVc_SetupMUX(channel, EVc_DriveCal, TRUE);
                     SetupDriveTiming(odd_pin, drive_mode, mkrnum, EVc_DriveMuxSearch);    //Set drive timing on ODD pin
                  }
                  SetupLevels(TCH(even_chan), drive_mode);                //Set compare levels on even pin

                  if (TesterType() == EVX_VX6)
                  {
                     if (XOR_Pin(even_chan))
                     {
                        //Set Drive XOR
                        //Force even channel to ON
                        //Disable search on odd channel
                        EVc_SetupPEDIFF(TCH(channel), 0x1092); // Reset differential mode
                        tr_write_int(PEMODE, ~even_chan, 0x50, 0);  //drive ON
                     }
                     else if (DiffPin(even_chan))
                     {
                        //NOTE: This is only really done when a pin is MUX and DIFF.  If pin is a pure DIFF
                        //pin we won't even get to this sction of the code.
                        EVc_SetupPEDIFF(TCH(channel), 0x19D2);
                        tr_write_int(FAFMTMD, ~channel, FORCE_OFF_LO, 0);
                     }
                  }  //if (TesterType() == EVX_VX6)
               }
            }
/***********************************************************************************************/
            //
            // Parallel time search
            if (diagUseHW())
               CalibrationSearch_Parallel (mux_search_pins, parallel_results, smkr, CAL_TIMESET, FALSE,
                                           1e-9, T_25 + 15e-9, TRUE, sstatus);

/***********************************************************************************************/

            //If any XOR pins measure the inverted signal
            if (xor_found)
            {
               for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel-1)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                  if ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH))
                     continue; // skip I/O cal in XOR and LV modes.

                  if (xor_pins[channel])
                  {
                     if (drive_mode == EVc_DRIVE_RISE_SEARCH)
                        tr_write_float (PECVH, ~even_chan, -1.0, 0);  //Reset CVH on compare pin
                     else
                        tr_write_float (PECVL, ~even_chan, -1.0, 0);  //Reset CVH on compare pin
                     temp_pin = TCH(channel);  //Get PGID for tester channel
                     SetupDriveTiming(temp_pin, drive_mode, mkrnum, EVc_DriveXorSearch, TRUE);  //Set up drive timing in pin being tested.
                     SetupLevels(TCH(even_chan), drive_mode, TRUE);
                     //Force even channel to HIGH
                     tr_write_int(FAFMTMD, ~even_chan, FORCE_DRIVE_HI | 0x20, 0);
                  }
               }

               if (diagUseHW())
                  CalibrationSearch_Parallel (xor_pins, xor_results, smkr, CAL_TIMESET, FALSE,
                                              T_25 - 3e-9, T_25 + 10e-9, TRUE, xor_sstatus);
            }

            //
            // Store search results
            for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel-1)
            {
//__HACK__HACK__HACK__  2007/04/17 -mpb-
//Having trouble with getting I/O searches to work on PECHV due
//to very long OFF transition times.  For now substitute DRIVE_RISE_SEARCH
//for all I/O mode search values.  PECHV ONLY!
if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) &&
    ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
{
   StuffSearchData(EVc_DriveMuxSearch, channel, mkrnum, drive_mode, GetSearchData(EVc_DriveMuxSearch, channel, mkrnum, EVc_DRIVE_RISE_SEARCH));
   continue;
}

               if (!mux_search_pins[channel])
                  continue;

               if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                  continue; // skip I/O cal in XOR and LV modes.

               double results = (diagUseHW() ? parallel_results[channel] : 19e-9 + (mkrnum * 1e-9) + (drive_mode * 10e-9) + (channel * 1e-12));   

               //If sim and PECHV in config add fake offset
               if ((!diagUseHW()) && (TCalPrims.PecHV_Found()))
                  results += 35.0e-9;

               if (xor_pins[channel])
               {
                  if ((TR_DEBUG(TIMING_CAL, BIT_15, FALSE))/* && !(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
                      DLOG->DLOGflt.dlog_printf("Channel %4d  T%d %s   Norm = %fnS, Inv = %fns, Ave = %fnS, Diff = %fpS\n",
                            channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]),
                            results * 1e9, xor_results[channel] * 1e9,
                            ((results + xor_results[channel]) / 2) * 1e9,
                            (results - xor_results[channel]) * 1e12);
                  results = (results + xor_results[channel]) / 2;
               }

               StuffSearchData(EVc_DriveMuxSearch, channel, mkrnum, drive_mode, results);
               //
               // Store measurement results in the Focus Cal measurement file
               if (CalType() == EVf_FocusCal && (!sstatus[channel] || (XOR_Pin(channel) && !xor_sstatus[channel])))
               {
                  int flags = (DiffPin(channel) ? FLG_DIFF : 0) | FLG_MUX | (LV_Pin(channel) ? FLG_LV : 0) | (XOR_Pin(channel) ? FLG_XOR : 0);
                  if (PinAttrs.GetData(EVc_Pin_LoadMode, channel) == EVc_IO_VTT)
                  {
                     switch (drive_mode)
                     { 
                        case EVc_DRIVE_RISE_SEARCH:
                        case EVc_DRIVE_FALL_SEARCH:
                           //do nothing
                           break;
                        default:
                           flags |= FLG_IO_VTT;
                     }
                  }
                  double level = CalLevel(even_chan, levelType[drive_mode]);
                  double start_level = CalLevel(even_chan, startLevelType[drive_mode]);
                  double tmpResults = results;
                  //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
                  //before storage for backward compatability.
                  if (TCalPrims.PecHV_Found())
                     tmpResults -= 35.0e-9;

                  focusCalMeasurementTable->add (channel, drive_mode, mkrnum, version, flags, level, start_level, tmpResults);
               }
            } // channel loop
/***********************************************************************************************/
            //
            // Test pass/fail status of search results
            for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel-1)
            {
               if (!mux_search_pins[channel])
                  continue;

               if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                  continue; // skip I/O cal in XOR and LV modes.

               int32 testIdOff = GetTestID_Off(channel);
               DLOG->DLOGflt.setTestID(test_id_save + testIdOff);

               //SPR 112289 - since we're subtracting out any assosciated length difference
               //from the compare search values before they're stored they should be close
               //to the T_25 value, therefore we'll just use that value.
               double temp_comp = T_25;
               if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                  DLOG->SetParameters(temp_comp, temp_comp - 5e-9, temp_comp + 7e-9);
               else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
                  //SPR 118772 - PECHV has a slow edge and more voltage swing range so we need
                  //to allow for a lower low limit.
                  DLOG->SetParameters(temp_comp, temp_comp - 25e-9, temp_comp + 5e-9);
               else
                  DLOG->SetParameters(temp_comp, temp_comp - 5e-9, temp_comp + 5e-9);

               if (!diagUseHW())
               {
                  //Set higher upper limit for simulate mode
                  if (TCalPrims.PecHV_Found())
                     DLOG->DLOGflt.setUpper(130e-9);
                  else
                     DLOG->DLOGflt.setUpper(100e-9);
               }

               tr_float_t tempdat = GetSearchData(EVc_DriveMuxSearch, channel, mkrnum, drive_mode);

               if (sstatus[channel] || (XOR_Pin(channel) && xor_sstatus[channel]))
               {
                  printf ("Time search failed for channel %d\n", channel);
                  DLOG->SetPinFail(even_chan);
                  DLOG->SetPinFail(channel);
               }

               if ((sstatus[channel] || (XOR_Pin(channel) && xor_sstatus[channel])) ||
                   (!DLOG->TestFloat(even_chan, (char *)EV_NS(Drive_Cal_Names[drive_mode]), tempdat, (char *)EV_NS(Drive_Cal_Names[drive_mode]))))
               {
                  //meas_failed = TRUE;
                  FailBucket(even_chan, TRUE);
                  FailBucket(channel, TRUE);
                  CalValid(even_chan, FALSE);
                  CalValid(channel, FALSE);
                  DLOG->SetPinFail(channel);
                  retval = RETURN_FAIL;
                  if (sstatus[channel] || (XOR_Pin(channel) && xor_sstatus[channel]))
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Mux Align - time search failed");
                  else
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Mux Align - measurement out of range");
               }
               else
               {
                  //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
                  //before storage for backward compatability.
                  if (TCalPrims.PecHV_Found())
                  {
//                     tempdat -= 35.0e-9;
                     StuffSearchData(EVc_DriveMuxSearch, channel, mkrnum, drive_mode, tempdat - 35.0e-9);
                  }
                  DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Drive Mux Align");
                  DLOG->DLOGflt.pass(channel);
               }

               if ((TR_DEBUG(TIMING_CAL, BIT_15, FALSE))/* && !(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
               {
                   DLOG->DLOGflt.dlog_printf("Channel %4d  T%d %s =  %fnS\n",
                         channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), tempdat * 1e9);
               }

               DLOG->DLOGflt.setTestID(test_id_save);  //Reset test ID to base
            } // channel loop
/***********************************************************************************************/
            //
            // Parallel Repeatability tests on Mux Pins
            if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && ((drive_mode == EVc_DRIVE_RISE_SEARCH) || (drive_mode == EVc_DRIVE_FALL_SEARCH)))
            {
               DLOG->DLOGflt.printf("  Begin drive MUX search repeat test for all channels\n");
               int32 srchcnt = 0;
               for ( srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
                  CalibrationSearch_Parallel (mux_search_pins, search_parallel_results[srchcnt], smkr, CAL_TIMESET, FALSE,
                                              T_25 - 3e-9, T_25 + 10e-9, TRUE, sstatus);

               }

               for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel-1)
               {
                  if (!PinToCal(channel) || FailBucket(even_chan))
                     continue;  //skip pins we aren't calibration and failed pins

                  if (!MuxPin(even_chan) && ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV)))
                     continue; // skip non-mux pins in Focus Cal

                  if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                     continue; // skip I/O cal in XOR and LV modes.

                  //Copy values for current channel from repeat array into search_vals
                  for (int index = 0; index < EVc_MaxSearchRpt; index++)
                     search_vals[index] = search_parallel_results[index][channel];

//                  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                  {
                     for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
                        DLOG->DLOGflt.dlog_printf("Channel %4d, T%d %s, MUX search #%3d = %10.6fnS\n",
                        channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), srchcnt, 
                        search_vals[srchcnt] * 1e9);
                  }

                  ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

                  DLOG->DLOGflt.printf("Channel %4d, T%d %s,  min_search = %10.6fnS, max_search = %10.6fnS\n",
                                       channel, mkrnum + 1, EV_NS(Drive_Cal_Names[drive_mode]), min_search * 1e9, max_search * 1e9);
                  DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                                       fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e9);
               } // channel loop
            }  //if (BIT_9)
// ***********************************************************************************************
            //
            // Restore tester settings
            for (channel = 1, even_chan = 0; channel < PINS_PER_TPA; channel+=2, even_chan = channel - 1)
            {
               if (!mux_search_pins[channel])
                  continue;

               if ((XOR_Pin(channel) || LV_Pin(channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                  continue; // skip I/O cal in XOR and LV modes.

               odd_pin = TCH(channel);  //Get PGID for tester channel
               even_pin = TCH(even_chan);
               if ((EVt_CONNECTED_TO_TESTER) || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               {
                  LoadTiming(even_pin, CAL_TIMESET,  //Search Timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
                  LoadTiming(odd_pin, CAL_TIMESET,  //Search Timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
                  LoadTiming(even_pin, CAL_TIMESET + 2,  //PASS Timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
                  LoadTiming(odd_pin, CAL_TIMESET + 2,  //PASS Timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
                  tr_write_float (PECVL, ~even_chan, -1.0, 0);  //Reset CVH on compare pin
                  tr_write_float (PECVH, ~even_chan, -1.0, 0);  //Reset CVH on compare pin
                  EVc_SetupMUX(channel, EVc_DriveCal, FALSE);
                  tr_write_int(FAFMTMD, ~even_chan, FORCE_CLEAR, 0); // connected to tester
                  tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0); // connected to tester
               }
            }  //Pin Loop

            DLOG->DLOGflt.incrementTestID(100000);
         }  //for drive_mode
      }  //for mkrnum
   }  //if domux

   // *********************************************************************************
   // ********************************  END MUX code:  ********************************
   // *********************************************************************************

   //If a pin hasn't failed by the time the program has made it this far, the cal is valid.
   //Kind of a __HACK__, but I'm not sure of a better way to do this at the moment.
   //Only update the status of pins in the pin_to_cal set.  -mpb- 981106
   for (channel = 0; channel < PINS_PER_TPA; channel++)
      if ((PinToCal(channel)) && (!FailBucket(channel)))
         CalValid(channel, TRUE);

   //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      DLOG->DLOGflt.printf("Drive Align is FINISHED. \n");

   if (CalType() == EVf_FocusCal && focusCalMeasurementTable->getModified())
   {
      ofstream focusMeasurementFile (focusMeasurementFileName);
      if (focusMeasurementFile.good())
      {
         DLOG->DLOGflt.dlog_printf("Saving focus cal measurements in file: %s\n", focusMeasurementFileName);

         focusMeasurementFile << *focusCalMeasurementTable;
         focusMeasurementFile.close();
      }
   }

   if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FocusCal_DCV))
   {
      dcv_PinFilter PinFilter;
      EV_Pgid HV_Pins;
      HV_Pins =  PinFilter.GetHvPins(CalPins);
      EVc_SelectPECHV_Atten(HV_Pins, FALSE);  //Bypass attenuator
   }

   return (retval);
}  //EVc_DriveAlignClass::Execute()

