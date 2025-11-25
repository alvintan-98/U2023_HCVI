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
// Module: timecal_CompAlign.cxx
// Created: February 4, 2005
// Description:
//             Compare Align function.
//
// History:
//            050204  -mpb- Created from VX6 file.
//            060923  -mpb- SPR 110099 - Increase search range to accommodate MX20C.
//            061113  -mpb- SPR 111265 - Add code for proper test ID numbers. 
//            070308  -mpb- SPR 112289 - Update for HS cards.
//            070330  -mpb- SPR 112289 - Update for HV cards.
//            071126  -mpb- SPR 117579 - Add code to disconnect dot from TPCAL relay tree.
//            080108  -mpb- SPR 116117 - Add support for PECHD cards.
//            080328  -mpb- SPR 118772 - Update GetSearchValue function.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_COMPALIGN_HXX)
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>
#endif

#if !defined(EVE_CAPTURECAL_HXX)
#include <etic/EVe_CaptureCal.hxx>  //For ev_capture_cal function
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#include "tester_struct.h"              // for ev_ts
#include <verilogSim.hxx>

// Turning on the invert bit on the TP pulse has an inherent skew associated with it.
// Characterization shows this to be about 32ps. This factor is used to correct for
// that skew.
const double RISE_FALL_CORRECTION_FACTOR = 0;
//const double RISE_FALL_CORRECTION_FACTOR = 32e-12; // 32ps

EVc_CompAlignClass::
EVc_CompAlignClass(EVc_PinAttrs &pin_attrs,
                   EVc_TCalPrims &tcal_prims,
                   EVc_TPTCalClass &tp_ptr,
                   CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   LBTP(tp_ptr)
{
   int32 pinnum, datnum;

   //Initialize COMP search result arrays
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
      for (datnum = 0; datnum < EVc_MAX_COMP_SEARCH_INDEX; datnum++)
      {
         comp_search_results[pinnum].CT1_Searches[datnum] = TR_NO_FLOAT;
         comp_mux_search_results[pinnum].CT1_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_search_results[pinnum].CT1_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_mux_search_results[pinnum].CT1_Searches[datnum] = TR_NO_FLOAT;

         comp_search_results[pinnum].CT2_Searches[datnum] = TR_NO_FLOAT;
         comp_mux_search_results[pinnum].CT2_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_search_results[pinnum].CT2_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_mux_search_results[pinnum].CT2_Searches[datnum] = TR_NO_FLOAT;

         comp_search_results[pinnum].CT3_Searches[datnum] = TR_NO_FLOAT;
         comp_mux_search_results[pinnum].CT3_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_search_results[pinnum].CT3_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_mux_search_results[pinnum].CT3_Searches[datnum] = TR_NO_FLOAT;

         comp_search_results[pinnum].CT4_Searches[datnum] = TR_NO_FLOAT;
         comp_mux_search_results[pinnum].CT4_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_search_results[pinnum].CT4_Searches[datnum] = TR_NO_FLOAT;
         comp_ZRTD_mux_search_results[pinnum].CT4_Searches[datnum] = TR_NO_FLOAT;
      }

    //Initialize data name array
   strcpy(Comp_Cal_Names[0][EVc_COMP_ES_LOW_SEARCH],   "Edge Strobe Low         ");
   strcpy(Comp_Cal_Names[0][EVc_COMP_ES_LOWI_SEARCH],  "Edge Strobe Low Invert  ");
   strcpy(Comp_Cal_Names[0][EVc_COMP_ES_HIGH_SEARCH],  "Edge Strobe High        ");
   strcpy(Comp_Cal_Names[0][EVc_COMP_ES_HIGHI_SEARCH], "Edge Strobe High Invert ");
   strcpy(Comp_Cal_Names[0][EVc_COMP_WIN_LOW_SEARCH],  "Open Window Low         ");
   strcpy(Comp_Cal_Names[0][EVc_COMP_WIN_HIGH_SEARCH], "Open Window High        ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_ES_LOW_SEARCH],   "Edge Strobe Low         ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_ES_LOWI_SEARCH],  "Edge Strobe Low Invert  ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_ES_HIGH_SEARCH],  "Edge Strobe High        ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_ES_HIGHI_SEARCH], "Edge Strobe High Invert ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_WIN_LOW_SEARCH],  "Close Window Low        ");
   strcpy(Comp_Cal_Names[1][EVc_COMP_WIN_HIGH_SEARCH], "Close Window High       ");
}

void EVc_CompAlignClass::
SetTCalDataPtr(void *data_ptr)
{
   TCalData = data_ptr;
}

tr_float_t EVc_CompAlignClass::
GetTP_LengthData(int32 data_type, int32 tchan)
{
   EVc_TCalDataClass *data_ptr = (EVc_TCalDataClass*)TCalData;
   if (data_ptr != NULL)
   {
      switch(data_type)
      {
         case EVc_TP_LengthOffset:
            return (data_ptr->GetData(EVc_TP_LengthOffset, tchan));
         case EVc_TP_Length:
            return (data_ptr->GetData(EVc_TP_Length, tchan));
         default:
            return(0);
      }
   }
   else
      return(0);
}


tr_float_t EVc_CompAlignClass::
GetSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum)
{
   switch(mkrnum)
   {
      case EVc_CT1:
      switch(datatype)
      {
         case EVc_CompSearch:        return(comp_search_results[tchan].CT1_Searches[searchnum]);
         case EVc_CompMuxSearch:     return(comp_mux_search_results[tchan].CT1_Searches[searchnum]);
         case EVc_CompSearchZRTD:    return(comp_ZRTD_search_results[tchan].CT1_Searches[searchnum]);
         case EVc_CompMuxSearchZRTD: return(comp_ZRTD_mux_search_results[tchan].CT1_Searches[searchnum]);
         default:                    return(0);
      }
      case EVc_CT2:
      switch(datatype)
      {
         case EVc_CompSearch:        return(comp_search_results[tchan].CT2_Searches[searchnum]);
         case EVc_CompMuxSearch:     return(comp_mux_search_results[tchan].CT2_Searches[searchnum]);
         case EVc_CompSearchZRTD:    return(comp_ZRTD_search_results[tchan].CT2_Searches[searchnum]);
         case EVc_CompMuxSearchZRTD: return(comp_ZRTD_mux_search_results[tchan].CT2_Searches[searchnum]);
         default:                    return(0);
      }
      case EVc_CT3:
      switch(datatype)
      {
         case EVc_CompSearch:        return(comp_search_results[tchan].CT3_Searches[searchnum]);
         case EVc_CompMuxSearch:     return(comp_mux_search_results[tchan].CT3_Searches[searchnum]);
         case EVc_CompSearchZRTD:    return(comp_ZRTD_search_results[tchan].CT3_Searches[searchnum]);
         case EVc_CompMuxSearchZRTD: return(comp_ZRTD_mux_search_results[tchan].CT3_Searches[searchnum]);
         default:                    return(0);
      }
      case EVc_CT4:
      switch(datatype)
      {
         case EVc_CompSearch:        return(comp_search_results[tchan].CT4_Searches[searchnum]);
         case EVc_CompMuxSearch:     return(comp_mux_search_results[tchan].CT4_Searches[searchnum]);
         case EVc_CompSearchZRTD:    return(comp_ZRTD_search_results[tchan].CT4_Searches[searchnum]);
         case EVc_CompMuxSearchZRTD: return(comp_ZRTD_mux_search_results[tchan].CT4_Searches[searchnum]);
         default:                    return(0);
      }
      default:                    return(0);
   }
}


void EVc_CompAlignClass::
StuffSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval)
{
   switch(mkrnum)
   {
      case EVc_CT1:
      switch(datatype)
      {
         case EVc_CompSearch:        comp_search_results[tchan].CT1_Searches[searchnum] = inval;           break;
         case EVc_CompMuxSearch:     comp_mux_search_results[tchan].CT1_Searches[searchnum] = inval;       break;
         case EVc_CompSearchZRTD:    comp_ZRTD_search_results[tchan].CT1_Searches[searchnum] = inval;      break;
         case EVc_CompMuxSearchZRTD: comp_ZRTD_mux_search_results[tchan].CT1_Searches[searchnum] = inval;  break;
      }
      break;
      case EVc_CT2:                  
      switch(datatype)               
      {                              
         case EVc_CompSearch:        comp_search_results[tchan].CT2_Searches[searchnum] = inval;           break;
         case EVc_CompMuxSearch:     comp_mux_search_results[tchan].CT2_Searches[searchnum] = inval;       break;
         case EVc_CompSearchZRTD:    comp_ZRTD_search_results[tchan].CT2_Searches[searchnum] = inval;      break;
         case EVc_CompMuxSearchZRTD: comp_ZRTD_mux_search_results[tchan].CT2_Searches[searchnum] = inval;  break;
      }
      break;
      case EVc_CT3:                  
      switch(datatype)               
      {                              
         case EVc_CompSearch:        comp_search_results[tchan].CT3_Searches[searchnum] = inval;           break;
         case EVc_CompMuxSearch:     comp_mux_search_results[tchan].CT3_Searches[searchnum] = inval;       break;
         case EVc_CompSearchZRTD:    comp_ZRTD_search_results[tchan].CT3_Searches[searchnum] = inval;      break;
         case EVc_CompMuxSearchZRTD: comp_ZRTD_mux_search_results[tchan].CT3_Searches[searchnum] = inval;  break;
      }
      break;
      case EVc_CT4:                  
      switch(datatype)               
      {                              
         case EVc_CompSearch:        comp_search_results[tchan].CT4_Searches[searchnum] = inval;           break;
         case EVc_CompMuxSearch:     comp_mux_search_results[tchan].CT4_Searches[searchnum] = inval;       break;
         case EVc_CompSearchZRTD:    comp_ZRTD_search_results[tchan].CT4_Searches[searchnum] = inval;      break;
         case EVc_CompMuxSearchZRTD: comp_ZRTD_mux_search_results[tchan].CT4_Searches[searchnum] = inval;  break;
      }
      break;
   }
}

tr_float_t EVc_CompAlignClass::
Get_WFC_Data(EVc_TCalFltData datatype, int32 tchan)
{
   switch(datatype)
   {
      case EVc_WFCaptHigh: return (wfcapt_comphi[tchan]);
      case EVc_WFCaptLow:  return (wfcapt_complo[tchan]);
      default:             return (0);
   }
}


void EVc_CompAlignClass::
Stuff_WFC_Data(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval)
{
   switch(datatype)
   {
      case EVc_WFCaptHigh: wfcapt_comphi[tchan] = inval; break;
      case EVc_WFCaptLow:  wfcapt_complo[tchan] = inval; break;
   }
}

double EVc_CompAlignClass::
GetGroupAveLength(int32 grpnum)
{
   int32 pincnt, basechan = grpnum * PINS_PER_FARM;
   int32 totPins = 0;
   double total = 0.0, aveVal = 0.0;

   for (pincnt = 0; pincnt < PINS_PER_FARM; pincnt++)
   {
      if ((PinToCal(basechan + pincnt)) && (!FailBucket(basechan + pincnt)))
      {
         total += GetTP_LengthData(EVc_TP_Length, basechan + pincnt);
         TR_DEBUG2(TIMING_CAL, BIT_26, FALSE," CompAlign -- channel %4d DCL->TP length = %fnS",
                   basechan + pincnt, GetTP_LengthData(EVc_TP_Length, basechan + pincnt) * 1e9);
         totPins++;
      }
   }

   if (totPins > 0)
      aveVal = total / totPins;

   TR_DEBUG3(TIMING_CAL, BIT_21, FALSE," CompAlign -- average DCL->TP length for group %d = %fnS (ave of %d pins)",
             grpnum, aveVal * 1e9, totPins);
   return(aveVal);
}

// -----


void EVc_CompAlignClass::
CheckCompRepeatability(int32 rptchan, int32 cmpmkr, int32 cmpmode, VFile* rptfile, VFile* rptallfile, VFile* deltafile)
{
   int32 srchcnt = 0;
   int32 sstatus = 0;  //Status of time search
   double search_vals[EVc_MaxSearchRpt];  //used to hold repeatability data
   memset( search_vals, 0, sizeof( search_vals ));
   double max_search = 0.0;  //Maximum search value
   double min_search = 0.0;  //Minimum search value
   double sval_slope = 0.0;
   double std_deviation = 0.0;
   double average_search = 0.0;
   char  path[256] = "";  // Buffer for VFiles
   double rise_fall_correction = 0.0; // rise/fall correction for falling edge TP pulse

   if ((cmpmode != EVc_COMP_ES_LOW_SEARCH) &&  (cmpmode != EVc_COMP_ES_HIGH_SEARCH) &&
       (cmpmode != EVc_COMP_ES_LOWI_SEARCH) &&  (cmpmode != EVc_COMP_ES_HIGHI_SEARCH))
      return;

   DLOG->DLOGflt.printf("  Channel %d compare search measure repeat test.  Compare mode CT %d %s\n",
                        rptchan, cmpmkr + 1, EV_NS(Comp_Cal_Names[cmpmkr % 2][cmpmode]));

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      switch (cmpmkr)
      {
         case EVc_CT1:
         case EVc_CT3:
         switch (cmpmode)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_WIN_LOW_SEARCH:
            case EVc_COMP_WIN_HIGH_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            search_vals[srchcnt] = TimeCalSearch(rptchan, cmpmkr, CAL_TIMESET, FALSE,
                                                 T_25 + 10e-9, T_25 - 3e-9,
                                                 FALSE, &sstatus) + rise_fall_correction;
            break;
         }
         break;
         case EVc_CT2:
         case EVc_CT4:
         switch (cmpmode)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            search_vals[srchcnt] = TimeCalSearch(rptchan, cmpmkr, CAL_TIMESET, FALSE,
                                                 T_25 + 10e-9, T_25 - 3e-9,
                                                 FALSE, &sstatus) + rise_fall_correction;
            break;
            case EVc_COMP_WIN_LOW_SEARCH:
            case EVc_COMP_WIN_HIGH_SEARCH:
            search_vals[srchcnt] = TimeCalSearch(rptchan, cmpmkr, CAL_TIMESET, FALSE,
                                                 T_25 - 3e-9, T_25 + 10e-9,
                                                 FALSE, &sstatus) + rise_fall_correction;
            break;
         }
      }  //switch cmpmkr

      DLOG->DLOGflt.dlog_printf("Channel %4d, CT%d %s, search #%3d = %10.6fnS\n", rptchan, cmpmkr + 1, EV_NS(Comp_Cal_Names[cmpmkr % 2][cmpmode]), srchcnt, search_vals[srchcnt] * 1e9);

      if (sstatus)
         continue;
   }  //Repeat loop

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %4d CT %d %s min_search = %10.6fnS, max_search = %10.6fnS\n",
                        rptchan, cmpmkr + 1, EV_NS(Comp_Cal_Names[cmpmkr % 2][cmpmode]), min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e9);

   if (rptfile->file && rptallfile->file && deltafile->file)
   {
      switch (cmpmkr)
      {
         case EVc_CT1:
         case EVc_CT3:
         switch (cmpmode)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES1_L\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES1_L\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES1_L\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_HIGH_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES1_H\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES1_H\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES1_H\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_LOWI_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES1_L_I\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES1_L_I\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES1_L_I\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_HIGHI_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES1_H_I\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES1_H_I\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES1_H_I\n", cmpmkr + 1);
            break;
            case EVc_COMP_WIN_LOW_SEARCH:
            fprintf(rptfile->file, "data CT%d_OW_L\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_OW_L\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_OW_L\n", cmpmkr + 1);
            break;
            case EVc_COMP_WIN_HIGH_SEARCH:
            fprintf(rptfile->file, "data CT%d_OW_H\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_OW_H\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_OW_H\n", cmpmkr + 1);
            break;
         }
         break;
         case EVc_CT2:
         case EVc_CT4:
         switch (cmpmode)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES2_L\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES2_L\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES2_L\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_HIGH_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES2_H\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES2_H\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES2_H\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_LOWI_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES2_L_I\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES2_L_I\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES2_L_I\n", cmpmkr + 1);
            break;
            case EVc_COMP_ES_HIGHI_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES2_H_I\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_ES2_H_I\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_ES2_H_I\n", cmpmkr + 1);
            break;
            case EVc_COMP_WIN_LOW_SEARCH:
            fprintf(rptfile->file, "data CT%d_ES2_H\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_CW_L\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_CW_L\n", cmpmkr + 1);
            break;
            case EVc_COMP_WIN_HIGH_SEARCH:
            fprintf(rptfile->file, "data CT%d_CW_H\n", cmpmkr + 1);
            fprintf(rptallfile->file, "data CT%d_CW_H\n", cmpmkr + 1);
            fprintf(deltafile->file, "data CT%d_CW_H\n", cmpmkr + 1);
            break;
         }
         break;
      }  //switch cmpmkr

      double first_val = search_vals[0];
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
      {
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
         fprintf(rptallfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
         fprintf(deltafile->file, "%d  %10.5f\n", srchcnt, (search_vals[srchcnt] - first_val) * 1e12);
      }
   }  //if rptfile.file
}  //EVc_CompAlignClass::CheckCompRepeatability


void EVc_CompAlignClass::
SetupCompareLevels(int32 inchan, int32, int32 inmode)
{
   const tr_float_t TP_CAL_VOL = 1.5;
   const tr_float_t TP_CAL_VOH = 1.5;

   switch(inmode)
   {
      case EVc_COMP_ES_LOW_SEARCH:
      case EVc_COMP_ES_LOWI_SEARCH:
      case EVc_COMP_WIN_LOW_SEARCH:
      tr_write_float(PECVH, ~inchan, -1.0, 0);
      tr_write_float(PECVL, ~inchan, TP_CAL_VOL, 0);
      break;
      case EVc_COMP_ES_HIGH_SEARCH:
      case EVc_COMP_ES_HIGHI_SEARCH:
      case EVc_COMP_WIN_HIGH_SEARCH:
      tr_write_float(PECVH, ~inchan, TP_CAL_VOH, 0);
      tr_write_float(PECVL, ~inchan, -1.0, 0);
      break;
      default:
      break;
   }
               
   EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.
}  //EVc_CompAlignClass::SetupCompareLevels


void EVc_CompAlignClass::
WriteSearchDataFile()
{
   char  path[256] = "";  // Buffer for VFiles
   VFile data(path, "TimeCal::CompAlign");

   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
   {
      data.fileopen("comp_data.xyp", -1, "wb");
      if (data.file)
      {
         int mkrnum, comp_mode, ctnum, channel;

         for (mkrnum = 0; mkrnum < 4; mkrnum++)
         {
            ctnum = mkrnum + 1;

            switch (mkrnum)
            {
               case EVc_CT1:
               case EVc_CT3:
               for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  switch(comp_mode)
                  {
                     case EVc_COMP_ES_LOW_SEARCH:
                     fprintf(data.file, "data CT%d_ESL\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT1, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_ES_HIGH_SEARCH:
                     fprintf(data.file, "data CT%d_ESH\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT1, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_WIN_LOW_SEARCH:
                     fprintf(data.file, "data CT%d_OWL\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT1, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_WIN_HIGH_SEARCH:
                     fprintf(data.file, "data CT%d_OWH\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT1, comp_mode) * 1e9);
                     break;
                  }
               }  //for comp_mode
               break;
               case EVc_CT2:
               case EVc_CT4:
               for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                  switch(comp_mode)
                  {
                     case EVc_COMP_ES_LOW_SEARCH:
                     fprintf(data.file, "data CT%d_ESL\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT2, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_ES_HIGH_SEARCH:
                     fprintf(data.file, "data CT%d_ESH\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT2, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_WIN_LOW_SEARCH:
                     fprintf(data.file, "data CT%d_CWL\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT2, comp_mode) * 1e9);
                     break;
                     case EVc_COMP_WIN_HIGH_SEARCH:
                     fprintf(data.file, "data CT%d_CWH\n", ctnum);
                     for (channel = 0; channel < PINS_PER_TPA; channel++)
                        if (PinToCal(channel))
                           fprintf(data.file, " %4d  %10.5f\n", channel, GetSearchData(EVc_CompSearch, channel, EVc_CT2, comp_mode) * 1e9);
                     break;
                  }
               }  //for comp_mode
               break;
            }
         }  //for mkrnum
      }  //if data.file
   }
}  //EVc_CompAlignClass::WriteSearchData();


#if NO_LONGER_USED
int EVc_CompAlignClass::
PulseSlope(int comp_mode, int mkrnum)
{
   switch (comp_mode)
   {
      case EVc_COMP_ES_LOW_SEARCH:
      case EVc_COMP_ES_HIGHI_SEARCH:
      return(0);
      case EVc_COMP_ES_HIGH_SEARCH:
      case EVc_COMP_ES_LOWI_SEARCH:
      return(1);
      case EVc_COMP_WIN_LOW_SEARCH:
      if ((mkrnum == EVc_CT1) || (mkrnum == EVc_CT3))
         return(0);  //Open WIN Low
      else
         return(1);  //Close WIN Low
      case EVc_COMP_WIN_HIGH_SEARCH:
      if ((mkrnum == EVc_CT1) || (mkrnum == EVc_CT3))
         return(1);  //Open WIN High
      else
         return(0);  //Close WIN High
   }
   return(1);
}  //EVc_CompAlignClass::PulseSlope()
#endif

double EVc_CompAlignClass::
GetSearchValue(int32 inchan, reg_names inmkr, int32 inmode, boolean comp_mux, int32 *status)
{
   double search_comp = 0;
   double rise_fall_correction = 0.0; // rise/fall correction for falling edge TP pulse
   double sStart(0.0), sLimit(0.0);
   int32 shmoo_chan;

//   if ((inmode == EVc_COMP_ES_LOW_SEARCH) || (inmode == EVc_COMP_OW_LOW_SEARCH) ||
//       (inmode == EVc_COMP_ES_LOW_SEARCH) || (inmode == EVc_COMP_CW_HIGH_SEARCH))
//      rise_fall_correction = RISE_FALL_CORRECTION_FACTOR;

   if (comp_mux)
      shmoo_chan = inchan + 1;  //If doing a MUX search, use ODD channel
   else
      shmoo_chan = inchan;

   //Edge Strobe
   //  -------- --------------- -------
   //          X               X
   //  -------- --------------- -------
   //       Tx_H               Tx_L
   //         ^^^^^
   //         FPPPP
   //         <----
   //     Tx ES High or Low
   //
   //  <------------------------------->
   //  0   8   16  24  32  40  48  56  
   //

   //Open Window Strobe
   //  -------- -------------- --------
   //          X              X
   //  -------- -------------- --------
   //       Tx_H              Tx_L
   //
   //         ^^^^^   ^
   //         FPPPP
   //         <----
   //    T1/3 OW      T4 CW High or Low
   //
   //  <------------------------------->
   //  0   8   16  24  32  40  48  56  
   //
   if ((inmkr == TGR1) || (inmkr == TGR3))
   {
      switch(inmode)
      {
         case EVc_COMP_ES_LOW_SEARCH:
         case EVc_COMP_ES_HIGH_SEARCH:
         case EVc_COMP_WIN_LOW_SEARCH:
         case EVc_COMP_WIN_HIGH_SEARCH:
         switch (ev_ts->UserConfig.FX_BoardChan_Map[inchan])
         {
            case EVb_PECHS:
            sStart = T_25 + 20e-9;
            sLimit = T_25 - 3e-9;
            break;
            case EVb_PECFXHV:
            sStart = T_50;
            sLimit = T_25 - 3e-9;
            break;
            default:
            sStart = T_25 + 15e-9;
            sLimit = T_25 - 3e-9;
            break;
         }
         break;
         //For "inverted" compare measurements we want to keep the PASS->FAIL
         //signature in the search so we reverse the search direction
         case EVc_COMP_ES_LOWI_SEARCH:
         case EVc_COMP_ES_HIGHI_SEARCH:
         switch (ev_ts->UserConfig.FX_BoardChan_Map[inchan])
         {
            case EVb_PECHS:
            sStart = T_25 - 3e-9;
            sLimit = T_25 + 20e-9;
            break;
            case EVb_PECFXHV:
            sStart = T_25 - 3e-9;
            sLimit = T_50;
            break;
            default:
            sStart = T_25 - 3e-9;
            sLimit = T_25 + 15e-9;
            break;
         }
         break;
      }
   }
   else if ((inmkr == TGR2) || (inmkr == TGR4))
   {
      switch(inmode)
      {
         case EVc_COMP_ES_LOW_SEARCH:
         case EVc_COMP_ES_HIGH_SEARCH:
         switch (ev_ts->UserConfig.FX_BoardChan_Map[inchan])
         {
            case EVb_PECHS:
            sStart = T_25 + 20e-9;
            sLimit = T_25 - 3e-9;
            break;
            case EVb_PECFXHV:
            sStart = T_50;
            sLimit = T_25 - 3e-9;
            break;
            default:
            sStart = T_25 + 15e-9;
            sLimit = T_25 - 15e-9;
            break;
         }
         break;
         case EVc_COMP_ES_LOWI_SEARCH:
         case EVc_COMP_ES_HIGHI_SEARCH:
         case EVc_COMP_WIN_LOW_SEARCH:
         case EVc_COMP_WIN_HIGH_SEARCH:
         //Edge or Close Window Strobe High
         //  -------- --------------- -------
         //          X               X
         //  -------- --------------- -------
         //       T2_H               T4_L
         //
         //   ^   ^^^^^
         //       PPPPF
         //       ---->
         // T1/3 OW T2/4 CW High or Low
         //
         //  <------------------------------->
         //  0   8   16  24  32  40  48  56  
         //
         switch (ev_ts->UserConfig.FX_BoardChan_Map[inchan])
         {
            case EVb_PECHS:
            sStart = T_25 - 3e-9;
            sLimit = T_25 + 20e-9;
            break;
            case EVb_PECFXHV:
            sStart = T_25;
            sLimit = T_50;
            break;
            default:
            sStart = T_25 - 3e-9;
            sLimit = T_25 + 15e-9;
            break;
         }
         break;
      }
   }

   search_comp = CalibrationSearch(inchan, inmkr, CAL_TIMESET, comp_mux,
                                   sStart, sLimit,
                                   FALSE, status) + rise_fall_correction;

   int32 shmoo_type = (comp_mux == TRUE) ? EVc_MUX_SHMOO : EVc_NORM_SHMOO;

   if ((TR_DEBUG(TIMING_CAL, BIT_7, FALSE)) &&
       ((inmode == EVc_COMP_ES_LOW_SEARCH) ||  (inmode == EVc_COMP_ES_HIGH_SEARCH) ||
        (inmode == EVc_COMP_ES_LOWI_SEARCH) ||  (inmode == EVc_COMP_ES_HIGHI_SEARCH)))
   {
      if ((inmode == EVc_COMP_ES_LOW_SEARCH) || (inmode == EVc_COMP_ES_LOWI_SEARCH))
      {
         RunShmooPlot(shmoo_chan,  inmkr,
                      50, -100e-3, 3.5,
                      100, search_comp - 2e-9, search_comp + 2e-9,
                      shmoo_type, EVc_USE_CVL);
      }
      else if ((inmode == EVc_COMP_ES_HIGH_SEARCH) || (inmode == EVc_COMP_ES_HIGHI_SEARCH))
      {
         RunShmooPlot(shmoo_chan, inmkr,
                      50, -100e-3, 3.5,
                      100, search_comp - 2e-9, search_comp + 2e-9,
                      shmoo_type, EVc_USE_CVH);
      }
   }

   TR_DEBUG2(TIMING_CAL, BIT_12, FALSE," CompAlign -- channel %4d raw search value = %fnS",
             inchan, search_comp * 1e9);

   return(search_comp);
}  //EVc_CompAlignClass::GetSearchValue


boolean EVc_CompAlignClass::
ProcessResult(int32 inchan, double result, int32 inmkr, int32 inmode, EVc_CompSearchType stype, int32 status)
{
   boolean retval = RETURN_PASS;

   char tmpbuff[1024];
   char srchmode[16];

   if (stype == EVc_CompNorm)
      strcpy(srchmode, "Norm");
   else if (stype == EVc_CompMux)
      strcpy(srchmode, "MUX ");
   else if (stype == EVc_CompZRTD)
      strcpy(srchmode, "ZRTD");
   else if (stype == EVc_CompMuxZRTD)
      strcpy(srchmode, "MUX ZRTD");

   if (status)
   {
      printf("*** Channel %4d  T%d %s %s time search failed to converge!\n", inchan, inmkr + 1, EV_NS(Comp_Cal_Names[inmkr % 2][inmode]), srchmode);
      DLOG->SetPinFail(inchan);
   }

//   if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFXHV)
//      DLOG->DLOGflt.setUpper(T_25 + 20e-9);
//   else
//      DLOG->DLOGflt.setUpper(T_25 + 10e-9);

   sprintf(tmpbuff, "CT%d %s %s", inmkr + 1, EV_NS(Comp_Cal_Names[inmkr % 2][inmode]), EV_NS(srchmode));

   // diana, LIN26 - not possible for tmpbuff to be null, remove EV_NS to clear
   // string const error
   if (status || (!DLOG->TestFloat(inchan, tmpbuff, result, tmpbuff)))
   {
      FailBucket(inchan, TRUE);      // keep track of all failing pins.
      CalValid(inchan, FALSE);
      retval = RETURN_FAIL;

      if (diagUseHW())
      {
         if (stype == EVc_CompMux)
            StuffSearchData(EVc_CompMuxSearch, inchan, inmkr, inmode, 999.0);
         else
            StuffSearchData(EVc_CompSearch, inchan, inmkr, inmode, 999.0);
      }

      if (status)
      {
         sprintf(tmpbuff, "Timing Calibration -- Halt On Error in %s Comp Align - time search failed", EV_NS(srchmode));
         DLOG->HaltOnError(tmpbuff);
      }
      else
      {
         sprintf(tmpbuff, "Timing Calibration -- Halt On Error in %s Comp Align - measurement out of range", EV_NS(srchmode));
         DLOG->HaltOnError(tmpbuff);
      }
   }
   else
   {
      sprintf(tmpbuff, "Timing Calibration -- Halt On Test in %s Comp Align", EV_NS(srchmode));
      DLOG->HaltOnTest(tmpbuff);
   }

   return(retval);
}  //ProcessResult


static void Set_16_ChanMode(int32 inChan)
{
   tr_write_int(PEBIBBMD, ~inChan, 0x80000000, 0);
   tr_write_int(_PSTREV4, ~inChan, 0x80000000, 0);
}


static void Set_32_ChanMode(int32 inChan)
{
   tr_write_int(PEBIBBMD, ~inChan, 0xC0000000, 0);
   tr_write_int(_PSTREV4, ~inChan, 0xC0000000, 0);
}

//Align all compare edges.
boolean EVc_CompAlignClass::
Execute()
{
   boolean retval = RETURN_PASS;  //Return value of function

   EV_Pgid temp_pin;
   int32 channel = 0;  //Tester channel number of temp_pin
   int32 comp_mode = 0;  //Which compare mode we are calibrating
   int32 mkrnum = 0;  //Which marker are we using for compare.
   int32 ctnum = 1;  //Keeps track of CT1/CT2 - for datalog only?
   int32 pincnt = 0;
   int32 sstatus = 0;  //Status of time search
   int32 lastchan = 0;  //Keeps track of last channel calibrated.
   const int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
   int grpnum = 0;
   int cur_grp = -1;
   double ave_grp_length = 0.0;  //Average DCL->TP length for group
   double tp_length;             //Per pin distance from DCL to the TP.
   double search_comp = 0.0;     //Storage place for time search value.
   double raw_search_comp = 0.0; //Store the unmodified time search value for WF capture

   char WFCaptureCalGood[PINS_PER_TPA];
   memset (WFCaptureCalGood, char (FALSE), sizeof (WFCaptureCalGood));
   char  path[256] = "";                                // Buffer for VFiles

   VFile rpt (path, "TimeCal::CompAlign");
   VFile rptall (path, "TimeCal::CompAlign");
   VFile delta (path, "TimeCal::CompAlign");

   enum EVc_PulseSlopes
   {
      EVc_RO,
      EVc_RZ,
      EVc_MaxSlope
   };

#define MaxCompSearch 3
   //         [slope][mkr][search]
   int CalList[2][4][MaxCompSearch] =
   {
      {  //RO List
         { EVc_COMP_ES_LOW_SEARCH, EVc_COMP_ES_HIGHI_SEARCH, EVc_COMP_WIN_LOW_SEARCH },    //CT1
         { EVc_COMP_ES_LOW_SEARCH, EVc_COMP_ES_HIGHI_SEARCH, EVc_COMP_WIN_HIGH_SEARCH },   //CT2
         { EVc_COMP_ES_LOW_SEARCH, EVc_COMP_ES_HIGHI_SEARCH, EVc_COMP_WIN_LOW_SEARCH },    //CT3
         { EVc_COMP_ES_LOW_SEARCH, EVc_COMP_ES_HIGHI_SEARCH, EVc_COMP_WIN_HIGH_SEARCH }    //CT4
      },
      {  //RZ List
         { EVc_COMP_ES_HIGH_SEARCH, EVc_COMP_ES_LOWI_SEARCH, EVc_COMP_WIN_HIGH_SEARCH },  //CT1
         { EVc_COMP_ES_HIGH_SEARCH, EVc_COMP_ES_LOWI_SEARCH, EVc_COMP_WIN_LOW_SEARCH },   //CT2
         { EVc_COMP_ES_HIGH_SEARCH, EVc_COMP_ES_LOWI_SEARCH, EVc_COMP_WIN_HIGH_SEARCH },  //CT3
         { EVc_COMP_ES_HIGH_SEARCH, EVc_COMP_ES_LOWI_SEARCH, EVc_COMP_WIN_LOW_SEARCH }    //CT4
      }
   };

   DLOG->SetTestTitle("TimeCal Compare Marker Alignment");
   DLOG->DLOGflt.setAttributeColumnWidth(30);
   DLOG->DLOGint.setAttributeColumnWidth(30);
   DLOG->SetParameters(T_25, T_25 - 10e-9, T_25 + 10e-9);
   DLOG->DLOGflt.setTestIDIncrement(100000);

   if ((!diagUseHW()) && (!TCalPrims.PecHV_Found()))
      DLOG->DLOGflt.setUpper(30e-9);  //Set higher upper limit for simulate mode

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      //Do initial setup here
      //Mask fails on all pins
      tr_write_int(CBALL, -1, 3, 0);
      tr_write_int(FAFMTMD, -1, 0x300000, 0);  //Mask all fails into RELOG
      tr_write_int(FAPFM, -1, 0xFFFFFFFF, 0);
      tr_write_int(CBALL, -1, 2, 0);

      if (LBTP.EVc_MeasureDriveAlign() == FALSE) // do measurements on drivers for TP pulse pre-align
	retval = RETURN_FAIL;

      SetupCompositePulse();  //Set up modes of all pins defined in CompositePins to produce the composite pulse.
      LoadCompositeTiming(1);  //Load timing for composite pulse.
      int cnt;
      for (cnt = 0; cnt < PINS_PER_TPA; cnt++)
      {
         tr_write_int(SETUP, ~cnt, TCalPrims.GetDefaultRTD_Int(cnt) | 0x1000, 0);  //Set DEFAULT RTD
         EVc_ResetPEIC(cnt);
      }
//         tr_write_int(DCLCR, ~cnt, 0x54A, 0);
   }

   //PinsPerSegment  if FX1 then 16, otherwise, 64.  This may have to
   //be updated at a later date to deal with other possible configurations
   //or maybe make 16 the default instead.
   int PPS = (TesterType() == EVX_FX1) ? 16 : 64;
   int pslope = EVc_RZ, SegmentEnabled = -1;

   //The idea here is to have the most efficient loop possible.  In the FX tester we don't have
   //an 'INVERT' bit so we have to write all of the markers in composite pins for the segment
   //being tested.  In order to minimize the switching I made this a two pass setup.  The first
   //pass will set up an RO pulse and calibrated all low compares.  The second pass will set up
   //a RZ pulse and calibrate all the high compares.  The first inner loop will go through all
   //pins.  For the first pin in each segment the appropriate pulse will be set up.  The second
   //inner loop will go through each marker.  The third inner loop will go through each mode.
   //For even pins we need to calibrate compare MUX as well so we have an additional set of
   //the second and third inner loops for even pins only.  The reason that there is not just
   //one set of marker/mode loops that incorporates MUX is that we would be constantly switching
   //back and forth between drive and compare on the odd pin (this is the measure pin in compare
   //MUX) so this would take more time.  On the other hand, when doing the single pass we don't
   //have to set up the compare voltages multiple times.  Seems like a wash to me.
   int32 test_id_save = DLOG->DLOGflt.getTestID();
   for (pslope = 0; pslope < EVc_MaxSlope; pslope++)
   {
      if (pslope == 0)
         printf("PASS 1 (RO)\n");
      else
      {
         printf("\nPASS 2 (RZ)\n");
         test_id_save += 100;  //Bump test ID up for RZ pass.
      }

      LoadCompositeTiming(pslope);

      pincnt = 0;
      cur_grp = -1;
      for (channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (PinToCal(channel))
         {
            DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel));

            //If this is a new group find the average length of the DCL->TP path for all pins
            //in the group.  This value will be used later to adjust the compare search value.
            grpnum = channel / PINS_PER_FARM;
            if (cur_grp != grpnum)
            {
               ave_grp_length = GetGroupAveLength(grpnum);
               cur_grp = grpnum;
               LBTP.EVc_SetFXTPCAL2Relays (grpnum, TRUE);  //Disconnect group from TPCAL relay matrix.
            }
            temp_pin = TCH(channel);
            int segment = channel / PPS;            /* which segment is in use? */
            if (segment != SegmentEnabled)
            {
               //Force all pins to drive low and then clear the force on all
               //pins in this segment
               SegmentEnabled = segment;
               tr_write_int (CBALL, ~0, 3, 0);
               tr_write_int (FAFMTMD, ~0, FORCE_OFF_LO, 0); /* __HACK__ SPR 120327 - Toggle drive ON/OFF to get rid of intermettent fails above pin 512 in drive align*/
               tr_write_int (FAFMTMD, ~0, FORCE_ON_LO, 0); /* force drive low */
               tr_write_int (CBALL, ~0, 2, 0);
               int start = segment * PPS;
               int end = (segment + 1) * PPS;
               /* enable all pins in the segment */
               for (int ii = start; ii < end; ii++)
               {
                  tr_write_int (FAFMTMD, ~ii, FORCE_CLEAR, 0);
                  //if we're running above pin 512 (PECHD) reset we need to reload the 32
                  //channel mode and the group drive timing because it gets clobbered
                  //when calibrating CT3 & CT4 in 16 channel mode.
                  if (ii > 511)
                  {
                     Set_32_ChanMode(ii);
                     tr_write_int(SETUP, ~ii, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
                     LoadCompositeTiming(pslope, ii);
                  }
                  else if (ev_ts->UserConfig.FX_BoardChan_Map[ii] == EVb_PECFX2)
                     tr_write_int(SETUP, ~ii, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
               }
            }

            if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            {
               tr_write_int(PEPINFUN, ~channel, 0xC, 0);  //Set DRIVE_LO_PIN

               if (channel > 0)
               {
                  //Reset marker mode for PECHD pins as this gets
                  //mucked with when we're calibrating window mode.
                  if (ev_ts->UserConfig.FX_BoardChan_Map[lastchan] == EVb_PECFX2)
                  {
                     tr_write_int(SETUP, ~lastchan, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
                     Set_32_ChanMode(lastchan);  //Make sure we reset 32 channel mode for PECHD pins before we reload timing
                  }
                  //Reset previous channel timing for composite pulse and move compare levels out of the way.
                  LoadCompositeTiming(pslope, lastchan);
                  tr_write_float(PEDVL, ~lastchan, 0.0, 0);
                  tr_write_float(PECVH, ~lastchan, -1.0, 0);
                  tr_write_float(PECVL, ~lastchan, -1.0, 0);

               }

               tr_write_float(PEDVL, ~channel, 1.5, 0);  //Terminate current channel at 50% of composite

               if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && (pslope == EVc_RZ))
               {
                  char name[64];
                  sprintf(name, "comp_delta_CH%04d.xyp", channel);
                  delta.fileopen(name, -1, "wb");

                  if (delta.file)
                  {
                     fprintf(delta.file, "plot_title Channel %d Compare Align Measurement Search Repeatability - Delta From First Measurement\n", channel);
                     fprintf(delta.file, "x_title Search Number\n");
                     fprintf(delta.file, "y_title Search Result\n");
                     fprintf(delta.file, "y_unit pS\n");
                     fprintf(delta.file, "lines\n");
                     fprintf(delta.file, "number_sets 4\n");
                  }

                  sprintf(name, "comp_repeat_CH%04d_all.xyp", channel);
                  rptall.fileopen(name, -1, "wb");

                  if (rptall.file)
                  {
                     fprintf(rptall.file, "plot_title Channel %d Compare Align Measurement Search Repeatability\n", channel);
                     fprintf(rptall.file, "x_title Search Number\n");
                     fprintf(rptall.file, "y_title Search Result\n");
                     fprintf(rptall.file, "y_unit nS\n");
                     fprintf(rptall.file, "lines\n");
                     fprintf(rptall.file, "number_sets 4\n");
                  }
               }
            }
         
if (pslope == EVc_RZ)
//This seems to be needed here for some stupid reason.
//Otherwise the even pins fail high compare strobe on the
//second pass through the loop.
EVc_ResetPEIC(channel + 1);
            for (mkrnum = 0; mkrnum < 4; mkrnum++)
            {
               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
               {
                  switch (mkrnum)
                  {
                     case EVc_CT1:
                     //The first time through make sure we're in 32-channel mode
                     Set_32_ChanMode(channel);
                     break; 
                     case EVc_CT3:
                     if (channel < 512)
                     {
                        //For PECFX pins 0 - 511 we need to set up the composite pulse timing
                        //while in 16 channel mode. 
                        Set_16_ChanMode(channel);
                        int segment = channel % 16;
                        int32 start = segment * PPS;
                        int32 end = (segment + 1) * PPS;
                        /* enable all pins in the segment */
                        for (int ii = start; ii < end; ii++)
                           LoadCompositeTiming(pslope, ii);
                     }
                     else
                        continue;
                     break; 
                     case EVc_CT4:
                     if (channel >= 512)
                        continue;
                     break;
                  }
               }

               reg_names regname = TGD1;
               switch(mkrnum)
               {
                  case EVc_CT1: regname = TGR1; break;
                  case EVc_CT2: regname = TGR2; break;
                  case EVc_CT3: regname = TGR3; break;
                  case EVc_CT4: regname = TGR4; break;
               }

               ctnum = mkrnum + 1;

//               for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
               int tmpcnt;
               for (tmpcnt = 0; tmpcnt < MaxCompSearch; tmpcnt++)
               {
                  comp_mode = CalList[pslope][mkrnum][tmpcnt];
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                  if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
                  {
                     //Moved out of here with new loop sturcture
//                     LoadCompositeTiming(PulseSlope(comp_mode, mkrnum));
                     SetTepeeComp(temp_pin, mkrnum, comp_mode);//Setup a composite pulse comparator (pin of interest during TP TCAL)
                     SetupCompareLevels(channel, mkrnum, comp_mode);
                  }

                  if (!diagUseHW())
                  {
                     search_comp = 16e-9 + (comp_mode * 1e-9) + (channel * 1e-12);
                     if (TCalPrims.PecHV_Found())
                        search_comp += 35e-9;
                     raw_search_comp = search_comp;
                  }
                  else
                  {
                     tp_length = GetTP_LengthData(EVc_TP_Length, channel);
                     //Get search value and subtract the DCL->TP length for the channel as well as
                     //the average DCL->TP length for all driving channels in the group before storing.

                     raw_search_comp = GetSearchValue(channel, regname, comp_mode, FALSE, &sstatus);
                     search_comp = raw_search_comp - tp_length - ave_grp_length;
                     TR_DEBUG3(TIMING_CAL, BIT_12, FALSE," CompAlign -- channel %4d DCL->TP length = %fnS, average group length = %fnS",
                               channel, tp_length * 1e9, ave_grp_length * 1e9);
                  }

/***********************************************************************************************/
//START Repeatability Check
                  if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
                  {

                     if ((comp_mode == EVc_COMP_ES_LOW_SEARCH) ||  (comp_mode == EVc_COMP_ES_HIGH_SEARCH) ||
                         (comp_mode == EVc_COMP_ES_LOWI_SEARCH) ||  (comp_mode == EVc_COMP_ES_HIGHI_SEARCH))
                     {
                        if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
                        {
                           char name[64];
                           sprintf(name, "comp_repeat_CH%04d_CT%d.xyp", channel, mkrnum + 1);
                           rpt.fileopen(name, -1, "wb");

                           if (rpt.file)
                           {
                              fprintf(rpt.file, "plot_title Channel %d Compare Align Measurement Search Repeatability\n", channel);
                              fprintf(rpt.file, "x_title Search Number\n");
                              fprintf(rpt.file, "y_title Search Result\n");
                              fprintf(rpt.file, "y_unit nS\n");
                              fprintf(rpt.file, "lines\n");
                              fprintf(rpt.file, "number_sets 1\n");
                           }
                        }

                        CheckCompRepeatability(channel, mkrnum, comp_mode, &rpt, &rptall, &delta);

                        if (rpt.file)
                           rpt.fileclose();
                     }
                  }
//END Repeatability Check
/***********************************************************************************************/

                  StuffSearchData(EVc_CompSearch, channel, ctnum - 1, comp_mode, search_comp);

                  if (!ProcessResult(channel, search_comp, mkrnum, comp_mode, EVc_CompNorm, sstatus))
                     retval = RETURN_FAIL;
                  else if (TCalPrims.PecHV_Found())
                     //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
                     //before storage for backward compatability.
                     StuffSearchData(EVc_CompSearch, channel, ctnum - 1, comp_mode, search_comp - 35e-9);

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("In Compare Pin Loop");

/***********************************************************************************************/
#if DO_ZRTD_CAL
//ZRTD
                  if (TesterType() == EVX_VX6)
                  {
                     if ((channel % 2) == 0)
                        EVc_SetupPEDIFF(TCH(channel), EVc_Set_ZRTD_EvenChan);
                     else
                        EVc_SetupPEDIFF(TCH(channel), EVc_Set_ZRTD_OddChan);

                     //Get search value and subtract the DCL->TP length for the channel as well as the
                     //average DCL->TP length for all driving channels in the group before storing.
                     raw_search_comp = GetSearchValue(channel, regname, comp_mode, FALSE, &sstatus);
                     search_comp = raw_search_comp - GetTP_LengthData(EVc_TP_Length, channel) - ave_grp_length;

                     StuffSearchData(EVc_CompSearchZRTD, channel, ctnum - 1, comp_mode, search_comp);

                     if (!ProcessResult(channel, search_comp, mkrnum, comp_mode, EVc_CompZRTD, sstatus))
                        retval = RETURN_FAIL;

                     if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                        EV_BreakPoint("In Compare Pin Loop - ZRTD calibration");

                     EVc_SetupPEDIFF(TCH(channel), EVc_Reset_Comp_Mode);
                  }
#endif
/***********************************************************************************************/

                  //If calibrating ES2 High mode, also do waveform capture calibration.
                  if ((mkrnum == EVc_CT2) && (comp_mode == EVc_COMP_ES_HIGH_SEARCH))
                  {
                     if (diagUseHW())
                     {
                        tr_write_float(PECVL, ~channel, 1.5, 0);  //Enable CVL for WF Capture cal
                        if (TR_DEBUG (STD_CAL, BIT_24, 0))
                        {
                           char buff[256];
                           sprintf (buff, "Before WFCapture cal for t_pin %d : raw_search_comp %sS",  
                                    channel, EV_NS(feng (raw_search_comp, 0)));
                           EV_BreakPoint (buff);
                        }

                        float Rise = TR_NO_FLOAT;
                        float Fall = TR_NO_FLOAT;
                        char tmpbuff[1024];
                        if (ev_capture_cal (channel, 1, Rise, Fall))
                        {
                           if (Fall != TR_NO_FLOAT)
                           {
                              Stuff_WFC_Data(EVc_WFCaptLow, channel, raw_search_comp - Fall);  //Stuff directly into focus structure
                              WFCaptureCalGood[channel] = char (TRUE);

                              if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                              {
                                 DLOG->DLOGflt.printf("Channel %4d WF Capture FALL value = %6.3fnS\n", channel, Fall * 1e9);
                                 DLOG->DLOGflt.printf("Channel %4d WF Capture LOW cal factor = %6.3fnS\n", channel, (raw_search_comp - Fall) * 1e9);
                              }
                           }
                           else if (Rise != TR_NO_FLOAT)
                           {
                              Stuff_WFC_Data(EVc_WFCaptLow, channel, raw_search_comp - Rise);     /* Make them even */
                           }
                           if (Rise != TR_NO_FLOAT)
                           {
                              Stuff_WFC_Data(EVc_WFCaptHigh, channel, raw_search_comp - Rise);
                              WFCaptureCalGood[channel] = char (TRUE);

                              if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                              {
                                 DLOG->DLOGflt.printf("Channel %4d WF Capture RISE value = %6.3fnS\n", channel, Rise * 1e9);
                                 DLOG->DLOGflt.printf("Channel %4d WF Capture HIGH cal factor = %6.3fnS\n", channel, (raw_search_comp - Rise) * 1e9);
                              }
                           }
                           else if (Fall != TR_NO_FLOAT)
                           {
                              Stuff_WFC_Data(EVc_WFCaptHigh, channel, raw_search_comp - Fall);    /* Make them even */
                           }

                           sprintf(tmpbuff, "Timing Calibration -- Halt On Test after Waveform Capture Comp Align - Channel %d", channel);
                           DLOG->HaltOnTest(tmpbuff);
                        }
                        else
                        {
                           retval = RETURN_FAIL;
                           FailBucket(channel, TRUE);
                           CalValid(channel, FALSE);
                           DLOG->DLOGflt.fail(channel);
                           DLOG->DLOGflt.printf("*** Channel %4d Waveform Capture Calbration failed!\n", channel);
                           sprintf(tmpbuff, "Timing Calibration -- Halt On Error after Waveform Capture Comp Align - Channel %d Failed!", channel);
                           DLOG->HaltOnError(tmpbuff);
                        }
                        if (TR_DEBUG (STD_CAL, BIT_25, 0))
                        {
                           char buff[256];
                           sprintf (buff, "WFCapture cal for t_pin %d : raw_search_comp %sS, Rise %sS, Fall %sS",  
                                    channel, EV_NS(feng (raw_search_comp, 0)), EV_NS(feng (Rise, 0)), EV_NS(feng (Fall, 0)));
                           EV_BreakPoint (buff);
                        }
                     }  //if connected to tester
                     else
                     {
                        if ((mkrnum == EVc_CT2) && (comp_mode == EVc_COMP_ES_HIGH_SEARCH))
                        {
                           Stuff_WFC_Data(EVc_WFCaptLow, channel, channel * 1e-9);
                           Stuff_WFC_Data(EVc_WFCaptHigh, channel, (channel + 10000) * 1e-9);
                        }
                     }
                  }  //if ((mkrnum == EVc_CT2) && (comp_mode == EVc_COMP_ES_HIGH_SEARCH))
               }  //for comp_mode
            }  //for mkrnum

            if (delta.file)
               delta.fileclose();

            if (rptall.file)
               rptall.fileclose();

            /*********************  Compare MUX code:   *****************/

            //MUX mode compare uses ODD pin TGEN to look at the EVEN pin comparator output,
            //therefore the EVEN pin does not go back driving the composite pulse until the
            //MUX compare is calibrated on the ODD pin.  The actual MUX is done at the FARMNT
            //board input.
            if ((channel % 2) == 0)  //if EVEN pin
            {
               int32 oddchan = channel + 1;

               //if we're testing a PECFX2 pin above 512 we only have CT1 and CT2 so we
               //need to tweak the TestID to make sure it's correct
               if ((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
                  DLOG->DLOGflt.setTestID(test_id_save + DLOG->DLOGflt.getTestID() + 600000);

               if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               {
                  if (TesterType() == EVX_VX6)
                     EVc_SetupMUX(channel, EVc_CompCal, TRUE);
                  else
                     EVc_SetupMUX(oddchan, EVc_CompCal, TRUE);
               }

               for (mkrnum = 0; mkrnum < 4; mkrnum++)
               {
                  if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
                  {
                     switch (mkrnum)
                     {
                        case EVc_CT1:
                        Set_32_ChanMode(channel);
                        break; 
                        case EVc_CT3:
                        if (channel < 512)
                           Set_16_ChanMode(channel);
                        else
                           continue;
                        break; 
                        case EVc_CT4:
                        if (channel >= 512)
                           continue;
                        break;
                     }
                  }

                  reg_names regname = TGD1;
                  switch(mkrnum)
                  {
                     case EVc_CT1: regname = TGR1; break;
                     case EVc_CT2: regname = TGR2; break;
                     case EVc_CT3: regname = TGR3; break;
                     case EVc_CT4: regname = TGR4; break;
                  }

                  ctnum = mkrnum + 1;

//                  for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
                  int tmpcnt;
                  for (tmpcnt = 0; tmpcnt < MaxCompSearch; tmpcnt++)
                  {
                     comp_mode = CalList[pslope][mkrnum][tmpcnt];
                     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                     ctnum = mkrnum + 1;

                     if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
                     {

                     //Moved out of here with new loop sturcture
//                        LoadCompositeTiming(PulseSlope(comp_mode, mkrnum));

                        //In compare MUX the signal is seen on the even pin compare and THEN
                        //muxed over to the odd pin TGEN for strobing. Therefore we need to
                        //set up the compare levels on the even channel PEIC comparator.
                        SetTepeeComp(temp_pin, mkrnum, comp_mode, TRUE);  //Setup a composite pulse comparator (pin of interest during TP TCAL)
                        SetupCompareLevels(channel, mkrnum, comp_mode);
                     }
                     if (!diagUseHW())
                     {
                        search_comp = 16e-9 + (comp_mode * 1e-9) + (channel * 1e-12);
                        if (TCalPrims.PecHV_Found())
                           search_comp += 35e-9;
                     }
                     else
                     {
                        //Even though this is MUX the signal still comes in the even channel so
                        //we still want the even channel line length
                        tp_length = GetTP_LengthData(EVc_TP_Length, channel);

                        //Get search value and subtract the DCL->TP length for the even channel as well as
                        //the average DCL->TP length for all driving channels in the group before storing.
                        search_comp = GetSearchValue(channel, regname, comp_mode, TRUE, &sstatus) - tp_length - ave_grp_length;
                        TR_DEBUG3(TIMING_CAL, BIT_12, FALSE," CompAlign -- channel %4d DCL->TP length = %fnS, average group length = %fnS",
                                  channel, tp_length * 1e9, tp_length * 1e9);
                     }

                     StuffSearchData(EVc_CompMuxSearch, oddchan, mkrnum, comp_mode, search_comp);

                     if (!ProcessResult(channel, search_comp, mkrnum, comp_mode, EVc_CompMux, sstatus))
                        retval = RETURN_FAIL;
                     else if (TCalPrims.PecHV_Found())
                        //SPR 118772 - Since T_25 is 50nS when a PECHV is installed, subtract 35nS from search value
                        //before storage for backward compatability.
                        StuffSearchData(EVc_CompMuxSearch, oddchan, mkrnum, comp_mode, search_comp - 35e-9);

                     if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                        EV_BreakPoint("In MUX Compare Pin Loop");

/***********************************************************************************************/
#if DO_ZRTD_CAL
//ZRTD
                     if (TesterType() == EVX_VX6)
                     {
                        EVc_SetupPEDIFF(TCH(channel), EVc_Set_ZRTD_OddChan);

                        //Get search value and subtract the DCL->TP length for the even channel as well as
                        //the average DCL->TP length for all driving channels in the group before storing.
                        search_comp = GetSearchValue(channel, regname, comp_mode, TRUE, &sstatus) - GetTP_LengthData(EVc_TP_Length, channel) - ave_grp_length;

                        StuffSearchData(EVc_CompSearchZRTD, channel, ctnum - 1, comp_mode, search_comp);

                        if (!ProcessResult(channel, search_comp, mkrnum, comp_mode, EVc_CompMuxZRTD, sstatus))
                           retval = RETURN_FAIL;

                        if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                           EV_BreakPoint("In Compare Pin Loop - Mux ZRTD calibration");

                        EVc_SetupPEDIFF(TCH(channel), EVc_Set_CompMux_EvenChan);  //Enable channel 'A' Comp MUX.
                     }
#endif
/***********************************************************************************************/
                  }  //for comp_mode (MUX)
               }  //for mkrnum (MUX)

               if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               {
                  if (TesterType() == EVX_VX6)
                     EVc_SetupMUX(channel, EVc_CompCal, FALSE);
                  else
                     EVc_SetupMUX(oddchan, EVc_CompCal, FALSE);
//                  LoadCompositeTiming(PulseSlope(comp_mode, mkrnum), oddchan);
                  LoadCompositeTiming(pslope, oddchan);  //Restore drive pulse timing to ODD pin
               }
            }  //if EVEN pin

//            if ((!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && ((pincnt % PINS_PER_FARM) == 0))
//               DLOG->DLOGflt.printf(".");

            lastchan = channel;

            if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
               tr_write_int(PEPINFUN, ~channel, 0xA, 0);  //Reset to LOAD_OFF_PIN

            pincnt++;

            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
               //Make sure we're in 32 channel mode
               Set_32_ChanMode(channel);
         }  //if PinToCal
      }  //Pin Loop
   }  //Slope Loop
      //Need to write tester-specific functions for VX6 / FX1
   LBTP.EVc_SetupCompositePulseSlope(FALSE);		// restore to non inverted drives

   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
      WriteSearchDataFile();

   DLOG->DLOGflt.dlog_printf("\n");

   DisconnectCompositePins();

   return (retval);
}  //EVc_CompAlignClass::Execute()
