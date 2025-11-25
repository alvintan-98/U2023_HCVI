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
// Module: timecal_Length.cxx
// Created: February 10, 2005
// Description:
//             Electrical Length measurement functions.
//
// History:
//            050210  -mpb- Created from VX6 file.
//            050805  -mpb- SPR 101471 - Change EVc_LBTP_LENGTH_MAX from 4.5nS
//                          to 5nS to allow slightly longer length in testbay.
//            051028  -mpb- SPR 103885 - Add code to LB_Length make sure that the
//                          diagnostic summary is filled out.  This is to support
//                          the release of dig_ck with focus cal.
//            051121  -mpb- SPR 105066 - Update limit for max LB length.
//            060117  -mpb- SPR 105967 - Increase upper limit of TDR reflected edge for focus cal.
//            060626  -mpb- SPR 108877 - Modify code to reduce stack usage.
//            060915  -mpb- SPR 110099 - Modify code to adjust limits for MX20C tester.
//            061113  -mpb- SPR 111265 - Add code for proper test ID numbers.
//            070213  -mpb- SPR 112289 - Update LB_LengthClass code for PEC_HS.
//            070308  -mpb- SPR 112289 - Update TP_LengthClass code for HS cards.
//            070418  -mpb- SPR 113468 - Add arrays of default length values for PECHV cards.
//            080108  -mpb- SPR 116117 - Add support for PECHD cards.
//
////////////////////////////////////////////////////////////////////////////////////
 
#if !defined(TIMECAL_LENGTH_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#if !defined(DEVICE_HXX)
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>
#endif

#if !defined(EVC_RUNTIME_HXX)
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

//A list of the one-way lengths from DCL to TP for 128 pins.
//Each entry is an average of all four crates on a 512 pin system
//with all PECFX cards.  This is to be used for PECHV cards.
static double TP_length_values_FX[128] =
{
   3.35402e-9, 3.20429e-9, 3.53679e-9, 3.34153e-9, 3.13927e-9, 2.89542e-9, 3.00567e-9, 2.80035e-9,  //0 - 7
   3.02346e-9, 2.82872e-9, 2.76901e-9, 2.50042e-9, 2.65119e-9, 2.48978e-9, 2.54501e-9, 2.44760e-9,  //8 - 15
   3.32711e-9, 3.19434e-9, 3.54125e-9, 3.30437e-9, 3.13244e-9, 2.88984e-9, 2.96775e-9, 2.80119e-9,  //16 - 23
   3.03376e-9, 2.78427e-9, 2.77519e-9, 2.50500e-9, 2.60940e-9, 2.48273e-9, 2.55499e-9, 2.39723e-9,  //24 - 31
   3.34557e-9, 3.20854e-9, 3.51709e-9, 3.31498e-9, 3.13652e-9, 2.88240e-9, 2.99195e-9, 2.80582e-9,  //32 - 39
   3.01533e-9, 2.80778e-9, 2.76602e-9, 2.49593e-9, 2.63404e-9, 2.48885e-9, 2.53087e-9, 2.41719e-9,  //40 - 47
   3.31809e-9, 3.18114e-9, 3.52113e-9, 3.28983e-9, 3.11983e-9, 2.86621e-9, 2.97088e-9, 2.77860e-9,  //48 - 55
   2.99847e-9, 2.78510e-9, 2.77123e-9, 2.48838e-9, 2.61571e-9, 2.46833e-9, 2.52130e-9, 2.40149e-9,  //56 - 63
   3.39563e-9, 3.19724e-9, 3.56370e-9, 3.33530e-9, 3.17792e-9, 2.87499e-9, 2.99726e-9, 2.84140e-9,  //64 - 71
   3.02109e-9, 2.86297e-9, 2.76957e-9, 2.54489e-9, 2.68880e-9, 2.48946e-9, 2.57606e-9, 2.44190e-9,  //72 - 79
   3.35062e-9, 3.17079e-9, 3.55978e-9, 3.27743e-9, 3.15680e-9, 2.86900e-9, 2.93606e-9, 2.81777e-9,  //80 - 87
   3.01747e-9, 2.80342e-9, 2.75764e-9, 2.53825e-9, 2.62663e-9, 2.46820e-9, 2.57930e-9, 2.37435e-9,  //88 - 95
   3.40287e-9, 3.24321e-9, 3.57259e-9, 3.35247e-9, 3.23270e-9, 2.91747e-9, 3.05840e-9, 2.87026e-9,  //96 - 103
   3.05192e-9, 2.86339e-9, 2.87356e-9, 2.54044e-9, 2.71994e-9, 2.52535e-9, 2.56860e-9, 2.45897e-9,  //104 - 111
   3.33528e-9, 3.21314e-9, 3.55528e-9, 3.31061e-9, 3.15536e-9, 2.91076e-9, 2.98054e-9, 2.80531e-9,  //112 - 119
   3.06947e-9, 2.79434e-9, 2.79151e-9, 2.55743e-9, 2.62418e-9, 2.51234e-9, 2.59086e-9, 2.40181e-9   //120 - 127
};

//A list of the one-way lengths from DCL to 'POGO' for 128 pins.
//Each entry is an average of all four crates on a 512 pin system
//with all PECFX cards.  This is to be used for PECHV cards.
static double LB_length_values_FX[128] =
{
   3.08013e-9, 2.88531e-9, 2.99769e-9, 2.83343e-9, 2.82208e-9, 2.59535e-9, 2.71295e-9, 2.48400e-9,  //0 - 7
   2.56937e-9, 2.44448e-9, 2.42650e-9, 2.20334e-9, 2.33780e-9, 2.13254e-9, 2.15322e-9, 2.03152e-9,  //8 - 15
   3.05186e-9, 2.87084e-9, 3.00514e-9, 2.79499e-9, 2.81609e-9, 2.59497e-9, 2.67370e-9, 2.48959e-9,  //16 - 23
   2.58149e-9, 2.40038e-9, 2.43328e-9, 2.20942e-9, 2.29464e-9, 2.12810e-9, 2.16554e-9, 1.97541e-9,  //24 - 31
   3.07165e-9, 2.88611e-9, 2.98161e-9, 2.80779e-9, 2.81698e-9, 2.59349e-9, 2.69781e-9, 2.48923e-9,  //32 - 39
   2.56256e-9, 2.42392e-9, 2.42300e-9, 2.20242e-9, 2.32389e-9, 2.12771e-9, 2.14301e-9, 2.00056e-9,  //40 - 47
   3.03948e-9, 2.85760e-9, 2.98324e-9, 2.77844e-9, 2.79476e-9, 2.57018e-9, 2.67406e-9, 2.46143e-9,  //48 - 55
   2.54320e-9, 2.39549e-9, 2.42504e-9, 2.18479e-9, 2.29896e-9, 2.10533e-9, 2.13069e-9, 1.98098e-9,  //56 - 63
   3.10656e-9, 2.89171e-9, 3.02170e-9, 2.83675e-9, 2.84755e-9, 2.59823e-9, 2.71851e-9, 2.51867e-9,  //64 - 71
   2.57721e-9, 2.46916e-9, 2.43696e-9, 2.23307e-9, 2.36548e-9, 2.14816e-9, 2.17521e-9, 2.03042e-9,  //72 - 79
   3.05821e-9, 2.86406e-9, 3.01099e-9, 2.77352e-9, 2.82578e-9, 2.58820e-9, 2.65308e-9, 2.48941e-9,  //80 - 87
   2.57140e-9, 2.40626e-9, 2.42567e-9, 2.22438e-9, 2.29446e-9, 2.12166e-9, 2.17620e-9, 1.96232e-9,  //88 - 95
   3.13092e-9, 2.92663e-9, 3.04334e-9, 2.84551e-9, 2.92255e-9, 2.63213e-9, 2.76532e-9, 2.56194e-9,  //96 - 103
   2.60057e-9, 2.48177e-9, 2.53370e-9, 2.25061e-9, 2.41065e-9, 2.16728e-9, 2.18352e-9, 2.04442e-9,  //104 - 111
   3.06559e-9, 2.89648e-9, 3.02037e-9, 2.80103e-9, 2.83431e-9, 2.61924e-9, 2.68493e-9, 2.48942e-9,  //112 - 119
   2.61942e-9, 2.40804e-9, 2.44887e-9, 2.26627e-9, 2.30925e-9, 2.15333e-9, 2.20104e-9, 1.98463e-9   //120 - 127
};


/****************************************************************************
 *                        Fusion TPCAL Length Measurements                  *
 ****************************************************************************/
EVc_TP_LengthClass::
EVc_TP_LengthClass(EVc_PinAttrs &pin_attrs,
                   EVc_TCalPrims &tcal_prims,
                   EVc_TPTCalClass &lbtp,    //Pointer to TP object
                   CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   LBTP(lbtp),
   CalPins(PinAttrs.EVc_CalPins()),
   CompositePins(PinAttrs.EVc_CompositePins())
{
   TCalData = NULL;
   int32 tchan;
   for (tchan = 0; tchan < PINS_PER_TPA; tchan++)
   {
      tp_length_values[tchan] = TR_NO_FLOAT;
      tp_length_offsets[tchan] = TR_NO_FLOAT;
   }

   search_vals = NULL;
   length_vals = NULL;
   lendat_vals = NULL;
   int32 rptcnt = 0;

   if (TR_SymbolExists("CalRepeatCount"))
   {
      BaseSymbol *symb;
      Expr *ee;

      symb = TR_FindSymbol ("CalRepeatCount");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            rptcnt = (int32)ee->GetValue();
//         printf("Found CalRepeatCount OP-VAR of value %d\n", rptcnt);
      }

   }
   else
      rptcnt = EVc_MaxSearchRpt;

   search_vals = new double[rptcnt];
   length_vals = new double[rptcnt];
   lendat_vals = new EVk_Quad_TDR_t[rptcnt];
   repeat_max = rptcnt;

}  //EVc_TP_LengthClass::EVc_TP_LengthClass


EVc_TP_LengthClass::
~EVc_TP_LengthClass()
{
   if (search_vals != NULL)
   {
      delete [] search_vals;
      search_vals = NULL;
   }

   if (length_vals != NULL)
   {
      delete [] length_vals;
      length_vals = NULL;
   }

   if (lendat_vals != NULL)
   {
      delete [] lendat_vals;
      lendat_vals = NULL;
   }
}  //EVc_TP_LengthClass::~EVc_TP_LengthClass

void EVc_TP_LengthClass::
SetTCalDataPtr(void *data_ptr)
{
   TCalData = data_ptr;

   EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;
   if (tcal_Data != NULL)
   {
      int32 tchan;
      boolean useFileData = FALSE;
      for (tchan = 0; tchan < PINS_PER_TPA; tchan++)
      {
         useFileData = PinToCal(tchan) ? FALSE : TRUE;
         //Stuff arrays with current values - useful for partial cal of a group
         tp_length_values[tchan] = tcal_Data->GetData(EVc_TP_Length, tchan, useFileData);
         tp_length_offsets[tchan] = tcal_Data->GetData(EVc_TP_LengthOffset, tchan, useFileData);
      }
   }
}


tr_float_t EVc_TP_LengthClass::
GetData(EVc_TCalFltData datatype, int32 tchan)
{
   switch(datatype)
   {
      case EVc_TP_LengthOffset:  return(tp_length_offsets[tchan]);
      case EVc_TP_Length:        return(tp_length_values[tchan]);
      case EVc_DUT_Length:
      {
         EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;
         if (tcal_Data != NULL)
            return(tcal_Data->GetData(datatype, tchan));
      }
      default:                   return(TR_NO_FLOAT);
   }
}


void EVc_TP_LengthClass::
StuffData(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval)
{
   switch(datatype)
   {
      case EVc_TP_LengthOffset:  tp_length_offsets[tchan] = inval;
      break;
      case EVc_TP_Length:        tp_length_values[tchan] = inval;
      break;
   }
}


void EVc_TP_LengthClass::
EVc_SetupQTDRPin(EV_Pgid chn,        //Channel we are running TDR on
                 int32 TDR_mode,
                 double &search_st,
                 double &search_sp)
{
   int32 search_comp_mode, pass_comp_mode;
   int32 pinTC = chn.GetTCNum();
   double pass_val = 0;
   double DriveHI = 0;
   double DriveLO = 0;

   if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECFX2)
   {
      search_comp_mode = T2_NOA;
      pass_comp_mode = T2_NOA;
   }
   else
   {
      search_comp_mode = T4_NOA;
      pass_comp_mode = T4_NOA;
   }

   //
   // This is what the comparator sees on the pin being calibrated:
   //
   //         /--------\                                            .
   //         |        |
   //         |        |
   //         |        |
   // --------/        \------------------------\        /--------  1.5V
   //                                           |        |
   //                                           |        |
   //                                           |        |
   //                                           \--------/
   //
   switch(TDR_mode)  //Setup TDR according to mode
   {
      case 1: //DCLO D1 RZ Rising (Positive Leading edge is TDR Incident edge)
              //DC-Mode LBTP participant pin setup (all other pins)
      //Transition is FAIL --> PASS
      //
      //         /--------\       .
      //         |        |
      //     ----+--------+-----  VOH @ 2.225V
      //         |        |
      // --------/        \------------------------\        /--------  1.5V
      //                                           |        |
      //                                           |        |
      //                                           |        |
      //                                           \--------/
      //
      //     -------------------  VOL @ -1V
      //

      tr_write_float(PECVH, chn, 2.225, 0);
      if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECFX2)
      {
         search_comp_mode = T2_ES2_HIGH;  //Use CVH
         pass_comp_mode = T2_ES2_FLOAT;
      }
      else
      {
         search_comp_mode = T4_ES2_HIGH;  //Use CVH
         pass_comp_mode = T4_ES2_FLOAT;
      }
      pass_val = T_50;
      DriveHI = T_25;
      DriveLO = T_75;
      search_st = DriveHI - 5e-9; //T_25 - 5e-9;
      search_sp = DriveHI + 5e-9; //T_25 + 5e-9;
      if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECHS)
      {
//         search_st -= 2e-9;
         search_sp += 7e-9;
      }
      break;

      case 2: //DCHI D1 RZ Falling (Negative Trailing edge is TDR Incident edge)
              //DC-Mode LBTP participant pin setup (all other pins)       
      //Transition is PASS --> FAIL
      //
      //         /--------\                                            .
      //         |        |
      //         |        |
      //         |        |
      // --------/        \------------------------\        /--------  1.5V
      //                                           |        |
      //                                       ----+--------+-----  VOH @ 0.775V
      //                                           |        |
      //                                           \--------/
      //
      //     -------------------  VOL @ -1V
      //
      {
         tr_write_float(PECVH, chn, 0.775, 0); 
         if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECFX2)
         {
            search_comp_mode = T2_ES2_HIGH;
            pass_comp_mode = T2_ES2_HIGH;
         }
         else
         {
            search_comp_mode = T4_ES2_HIGH;
            pass_comp_mode = T4_ES2_HIGH;
         }
         pass_val = T_25 - 5e-9;
         //Keep pluse widths the same
         DriveHI = T_IO + 1e-9;
         DriveLO = DriveHI + (T_75 - T_25);
         search_st = DriveLO - 5e-9;
         search_sp = DriveLO + 5e-9;
         if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECHS)
         {
//            search_st -= 2e-9;
            search_sp += 9e-9;
         }
      }
      break;

      case 3: //DCLO D0 RO Rising (Positive Trailing edge is TDR Incident edge)
              //DC-Mode LBTP participant pin setup (all other pins)       
      //Transition is PASS --> FAIL
      //
      //     -------------------  VOH @ 6V
      //
      //         /--------\       .
      //         |        |
      //     ----+--------+-----  VOL @ 2.225V
      //         |        |
      // --------/        \------------------------\        /--------  1.5V
      //                                           |        |
      //                                           |        |
      //                                           |        |
      //                                           \--------/
      //

      tr_write_float(PECVL, chn, 2.225, 0);
      search_comp_mode = T4_ES2_LOW;
      pass_comp_mode = T4_ES2_LOW;
      pass_val = 16e-9;
      DriveHI = 10e-9;  //24e-9;
      DriveLO = 18e-9;  //40e-9;
      break;

      case 4: //DCHI D0 RO Falling (Negative Leading edge is TDR Incident edge)
              //DC-Mode LBTP participant pin setup (all other pins)       
      //Transition is FAIL --> PASS
      //
      //     -------------------  VOH @ 6V
      //
      //         /--------\       .
      //         |        |
      //         |        |
      //         |        |
      // --------/        \------------------------\        /--------  1.5V
      //                                           |        |
      //                                       ----+--------+-----  VOL @ 0.775V
      //                                           |        |
      //                                           \--------/
      //

      tr_write_float(PECVL, chn, 0.775, 0);
      search_comp_mode = T4_ES2_LOW;
      pass_comp_mode = T4_ES2_LOW;
      pass_val = 16e-9;
      DriveHI = 8e-9;
      DriveLO = 24e-9;
      break;

      default:
      printf("EVc_SetupQTDRPin(): ERROR -- Unkown TDR mode: %d\n", TDR_mode);
      break;
   };

   if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECFX2)
   {
      tr_write_int(SETUP, ~pinTC, 0x14000000, 0);  //Select 3D, 1R with TG4R

      LoadTiming(chn, CAL_TIMESET,  //SEARCH timeset
                 T_IO, T1_ON_LOW,
                 DriveHI, T2_HIGH,
                 DriveLO, T3_LOW,
                 T_IO, T4_NOA,
                 -1, -1,
                 -1, search_comp_mode,
                 T_IO, T3_NOA,
                 T_IO, T4_NOA);
      LoadTiming(chn, CAL_TIMESET + 2,  //PASS timeset
                 T_IO, T1_ON_LOW,
                 DriveHI, T2_HIGH,
                 DriveLO, T3_LOW,
                 T_IO, T4_NOA,
                 -1, -1,
                 pass_val, pass_comp_mode,
                 T_IO, T3_NOA,
                 T_IO, T4_NOA);
   }
   else
   {
      LoadTiming(chn, CAL_TIMESET,  //SEARCH timeset
                 T_IO, T1_ON_LOW,
                 DriveHI, T2_HIGH,
                 DriveLO, T3_LOW,
                 T_IO, T4_NOA,
                 T_IO, T1_NOA,
                 T_IO, T2_NOA,
                 T_IO, T3_NOA,
                 -1, search_comp_mode);
      LoadTiming(chn, CAL_TIMESET + 2,  //PASS timeset
                 T_IO, T1_ON_LOW,
                 DriveHI, T2_HIGH,
                 DriveLO, T3_LOW,
                 T_IO, T4_NOA,
                 T_IO, T1_NOA,
                 T_IO, T2_NOA,
                 T_IO, T3_NOA,
                 pass_val, pass_comp_mode);
   }
}  //EVc_TP_LengthClass::EVc_SetupQTDRPin


void EVc_TP_LengthClass::
CheckLengthRepeatability(int32 inchan, VFile* rptfile)
{
   char     path[256];                             // Shared buffer for VFiles
   VFile rpt_cvh_IR (path, "TimeCal::Do_Length");  //file for CVH incident rising measurements
   VFile rpt_cvh_TF (path, "TimeCal::Do_Length");  //file for CVH reflected falling measurements
   VFile rpt_cvh_IF (path, "TimeCal::Do_Length");  //file for CVH incident falling measurements
   VFile rpt_cvh_RR (path, "TimeCal::Do_Length");  //file for CVH reflected rising measurements
   VFile rpt_len_meas(path, "TimeCal::Do_Length");  //file for complete length measurment repeatability
   int32 srchcnt;
   reg_names measmkr;
   int32 sstatus = 0;  //Used to store status set by time search.
   double max_search = 0;  //Maximum search value
   double min_search = 0;  //Minimum search value
   double sval_slope = 0;
   double std_deviation = 0;
   double average_search = 0;
   double Ltime, Ttime;
   double searchST;  // Edge Search Start
   double searchSP;  // Edge Search Stop

   EV_Pgid  temp_pin = TCH(inchan);

   char name[50];
   sprintf(name, "tp_length_repeat_CH%04d_th%d.xyp", inchan, 1);

   //Which marker is to be used in the time search
   if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFX2)
      measmkr = TGR2;
   else
      measmkr = TGR4;

   //First check the measured length (i.e. do both measurements and compute the measureed length
   rpt_len_meas.fileopen(name, -1, "wb");

   DLOG->DLOGflt.printf("  Channel %4d TP length measurement repeat test.\n", inchan);
   if (rpt_len_meas.file)
   {
      fprintf(rpt_len_meas.file, "plot_title TP Loadboard Measurement Search Repeatability\n");
      fprintf(rpt_len_meas.file, "x_title Search Number\n");
      fprintf(rpt_len_meas.file, "y_title Search Result\n");
      fprintf(rpt_len_meas.file, "y_unit nS\n");
      fprintf(rpt_len_meas.file, "lines\n");
      fprintf(rpt_len_meas.file, "number_sets 1\n");

      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
      {
         EVc_SetupQTDRPin(temp_pin, 1, searchST, searchSP);
         EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle

         Ltime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                   // First  Limit    
                                   searchST, searchSP,
                                   // Mux Drive  Status
                                   FALSE, &sstatus);

         if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECHS)
            Ttime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                      Ltime + 6e-9, Ltime + 1e-9,
                                      FALSE, &sstatus);
         else
            Ttime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                      Ltime + 10e-9, Ltime + 5e-9,
                                      FALSE, &sstatus);

         lendat_vals[srchcnt].CVH_Pos_Tpw = Ttime - Ltime;

         EVc_SetupQTDRPin(temp_pin, 2, searchST, searchSP);
         EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle

         Ltime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                   // First  Limit    
                                   searchST, searchSP,
                                   // Mux Drive  Status
                                   FALSE, &sstatus);

         if (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECHS)
            Ttime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                      Ltime + 10e-9, Ltime + 5e-9,
                                      FALSE, &sstatus);
         else
            Ttime = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                      Ltime + 6e-9, Ltime + 1e-9,
                                      FALSE, &sstatus);
         lendat_vals[srchcnt].CVH_Neg_Tpw = Ttime - Ltime;

         length_vals[srchcnt] = ((lendat_vals[srchcnt].CVH_Pos_Tpw / 2) + (lendat_vals[srchcnt].CVH_Neg_Tpw / 2)) / 2; 

         //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            DLOG->DLOGflt.dlog_printf("Channel %4d, TP Length reatability search #%3d = %10.6fnS\n", inchan, srchcnt, length_vals[srchcnt] * 1e9);
      }

      ProcessRepeatInfo(&length_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);
      DLOG->DLOGflt.printf("Channel %d TP Length measurement -  min_search = %10.6fnS, max_search = %10.6fnS\n",
                           inchan, min_search * 1e9, max_search * 1e9);
      DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                           fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);


      if (rpt_len_meas.file)
      {
         fprintf(rpt_len_meas.file, "data CH%04d_Length\n", inchan);

         for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
            fprintf(rpt_len_meas.file, "%d  %10.5f\n", srchcnt, length_vals[srchcnt] * 1e9);
      }

      rpt_len_meas.fileclose();
   }  //if (rpt_len_meas.fileopen())

if (rptfile->file) ; //DUMMY
#if DONT_RUN_THIS_YET
   EVc_SetupQTDRPin(temp_pin, 1, searchST, searchSP);

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVH Incident Rising Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               // First  Limit    
                                               searchST, searchSP,
                                               // Mux Drive  Status
                                               FALSE, &sstatus);

     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVH Rising - Leading Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   Ltime = search_vals[0];  //save first value for susequent searches.
   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVH Incident Rising Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVH_Pos_Ltime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVH Reflected Falling Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               Ltime + 6e-9, Ltime + 1e-9,
                                               FALSE, &sstatus);

      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVH Rising - Trailing Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVH Reflected Falling Edge min_search = %10.6fnS, max_search = %10.6fnSf\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVH_Pos_Ttime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   // *********************************** TDR #2: CVH Negative Incident ***********************************
   EVc_SetupQTDRPin(temp_pin, 2, searchST, searchSP);
   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVH Incident Falling Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               searchST, searchSP,
                                               FALSE, &sstatus);

     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVH Falling - Leading Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   Ltime = search_vals[0];  //save first value for susequent searches.
   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVH Incident Falling Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVH_Neg_Ltime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVH Reflected Rising Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               Ltime + 6e-9, Ltime + 1e-9,
                                               FALSE, &sstatus);

      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVH Falling - Trailing Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVH Reflected Rising Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVH_Neg_Ttime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }
#endif
//   tr_write_float(PECVH, ~inchan, 6.0, 0);  //Put CVH out of the way

#if THIS_IS_NO_LONGER_USED
   // *********************************** TDR #3: CVL Positive Incident ***********************************
   EVc_SetupQTDRPin(temp_pin, 3, searchST, searchSP);

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVL Incident Rising Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               90.0e-9, 110.0e-9,
                                               FALSE, &sstatus);

     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVL Rising - Leading Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVL Incident Rising Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVL_Pos_Ltime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVL Reflected Falling Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               110.0e-9, 90.0e-9,
                                               FALSE, &sstatus);

     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVL Rising - Trailing Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVL Reflected Falling Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVL_Pos_Ttime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   // *********************************** TDR #4: CVL Negative Incident ***********************************
   EVc_SetupQTDRPin(temp_pin, 4, searchST, searchSP);

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVL Incident Falling Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               90.0e-9, 110.0e-9,
                                               FALSE, &sstatus);

      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVL Falling - Leading Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVL Incident Falling Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVL_Neg_Ltime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }

   DLOG->DLOGflt.printf("  Channel %4d TP length search measure repeat test.  CVL Reflected Rising Edge\n", inchan);

   for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      search_vals[srchcnt] = CalibrationSearch(inchan, measmkr, CAL_TIMESET, FALSE,
                                               110.0e-9, 90.0e-9,
                                               FALSE, &sstatus);

      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("Channel %4d, QUAD TDR Setup#1 (CVL Falling - Trailing Edge), search #%2d = %10.6fnS\n", inchan, srchcnt, search_vals[srchcnt] * 1e9);
   }

   ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

   DLOG->DLOGflt.printf("Channel %d QTDR CVL Reflected Rising Edge min_search = %10.6fnS, max_search = %10.6fnS\n",
                        inchan, min_search * 1e9, max_search * 1e9);
   DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                        fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

   if (rptfile->file)
   {
      fprintf(rptfile->file, "data CH%d_CVL_Neg_Ttime\n", inchan);
      for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)
         fprintf(rptfile->file, "%d  %10.5f\n", srchcnt, search_vals[srchcnt] * 1e9);
   }
#endif

}  //void EVc_TP_LengthClass::CheckLengthRepeatability


void EVc_TP_LengthClass::
WriteSearchData(EVk_Quad_TDR_t *ltimes, EVk_Quad_TDR_t *ttimes)
{
   char     path[256];                             // Shared buffer for VFiles
   VFile    datfile(path, "TimeCal::Do_Length");
   int32 len_mode, channel;

   datfile.fileopen("length_data", -1, "wb");

   if (datfile.file)
   {
//      fprintf(data.file, "  %4d        %7.5f      %7.5f      %7.5f      %7.5f\n", channel,
//              QuadTDR[channel].CVH_Pos_Tpw * 1e9,
//              QuadTDR[channel].CVH_Neg_Tpw * 1e9,
//              QuadTDR[channel].CVL_Pos_Tpw * 1e9,
//              QuadTDR[channel].CVL_Neg_Tpw * 1e9);

//   for (int32 len_mode = 0; len_mode < 4; len_mode++)
      for (len_mode = 0; len_mode < 2; len_mode++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         switch(len_mode)
         {
            case 0:
            fprintf(datfile.file, "data CVH_Pos_Ltime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ltimes[channel].CVH_Pos_Tpw * 1e9);
            fprintf(datfile.file, "data CVH_Pos_Ttime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ttimes[channel].CVH_Pos_Tpw * 1e9);
            break;
            case 1:
            fprintf(datfile.file, "data CVH_Neg_Ltime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ltimes[channel].CVH_Neg_Tpw * 1e9);
            fprintf(datfile.file, "data CVH_Neg_Ttime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ttimes[channel].CVH_Neg_Tpw * 1e9);
            break;
            case 2:
            fprintf(datfile.file, "data CVL_Pos_Ltime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ltimes[channel].CVL_Pos_Tpw * 1e9);
            fprintf(datfile.file, "data CVL_Pos_Ttime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ttimes[channel].CVL_Pos_Tpw * 1e9);
            break;
            case 3:
            fprintf(datfile.file, "data CVL_Neg_Ltime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ltimes[channel].CVL_Neg_Tpw * 1e9);
            fprintf(datfile.file, "data CVL_Neg_Ttime\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, ttimes[channel].CVL_Neg_Tpw * 1e9);
            break;
         }
      }
#if DONT_DO_FOR_NOW
//   for (len_mode = 0; len_mode < 4; len_mode++)
      for (len_mode = 0; len_mode < 2; len_mode++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         switch(len_mode)
         {
            case 0:
            fprintf(datfile.file, "data CVH_Pos_Tpw\n");
            for (channel = 0; channel < PINS_PER_TPA; channel++)
               if (PinToCal(channel))
                  fprintf(datfile.file, "%d  %10.5f\n", channel, QuadTDR[channel].CVH_Pos_Tpw * 1e9);
            break;                                                                              
            case 1:                                                                             
            fprintf(datfile.file, "data CVH_Neg_Tpw\n");                                           
            for (channel = 0; channel < PINS_PER_TPA; channel++)                               
               if (PinToCal(channel))                                                        
                  fprintf(datfile.file, "%d  %10.5f\n", channel, QuadTDR[channel].CVH_Neg_Tpw * 1e9);
            break;                                                                              
            case 2:                                                                             
            fprintf(datfile.file, "data CVL_Pos_Tpw\n");                                           
            for (channel = 0; channel < PINS_PER_TPA; channel++)                               
               if (PinToCal(channel))                                                        
                  fprintf(datfile.file, "%d  %10.5f\n", channel, QuadTDR[channel].CVL_Pos_Tpw * 1e9);
            break;                                                                              
            case 3:                                                                             
            fprintf(datfile.file, "data CVL_Neg_Tpw\n");                                           
            for (channel = 0; channel < PINS_PER_TPA; channel++)                               
               if (PinToCal(channel))                                                        
                  fprintf(datfile.file, "%d  %10.5f\n", channel, QuadTDR[channel].CVL_Neg_Tpw * 1e9);
            break;
         }
      }
#endif
   }
}  //EVc_TP_LengthClass::WriteSearchData


/****************************************************************************
 *                        Fusion TCALP Length Measurements                  *
 ****************************************************************************/
boolean EVc_TP_LengthClass::
Execute()
{
   int32 channel;
   int32 sstatus = 0;  //Used to store status set by time search.
   int32 pincnt = 0;
   boolean pin_search;  //Used to keep track of the pins status for all searches.
   reg_names measmkr;  //Which marker is to be used in the time search

   double Ltime, Ttime;
   double min_length_search = 999.99;
   double temp_len = TR_NO_FLOAT;
   double ave_length = 0, meas_num = 0;
   double searchST;  // Edge Search Start
   double searchSP;  // Edge Search Stop
   EV_Pgid  temp_pin;
   boolean retval = RETURN_PASS;  //return value of function. 
   char outstr[500];

   char     path[256];                             // Shared buffer for VFiles
   VFile    meas(path, "TimeCal::Do_Length");
   VFile    rpt (path, "TimeCal::Do_Length");

   tr_float_t EVc_LBTP_LENGTH_MIN     = 0.0e-9;  //Min one-way length from DCL to TP
   tr_float_t EVc_LBTP_LENGTH_MIN_HS  = 4.0e-9;  //Special for PECHS
   tr_float_t EVc_LBTP_LENGTH_MIN_FX2 = 2.5e-9;  //Special for PECFX2
   tr_float_t EVc_LBTP_LENGTH_MAX     = 6.0e-9;  //Max one-way length from DCL to TP
   tr_float_t EVc_LBTP_LENGTH_MAX_HS  = 6.0e-9;  //Special for PECHS
   tr_float_t EVc_LBTP_LENGTH_MAX_FX2 = 4.5e-9;  //Special for PECFX2

   //If we're in a MX20C we have to allow for more length due to the 'Raptor' adapter
   //NOTE: No adjustment for PECHS - it is never installed in MX20C
   if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
      EVc_LBTP_LENGTH_MAX += 2.0e-9;

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      DLOG->SetTestTitle("TimeCal LBTP Length Measuerments");

   DLOG->SetParameters(16e-9, 10e-9, 20e-9);
   DLOG->DLOGflt.setTestIDIncrement(0);

   for (channel = 0; channel < PINS_PER_TPA; channel ++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      LtimeSearch[channel].CVH_Pos_Tpw = 0.0;  //Leading Edge time search of CVH rising
      LtimeSearch[channel].CVH_Neg_Tpw = 0.0;  //Leading Edge time search of CVH falling
      LtimeSearch[channel].CVL_Pos_Tpw = 0.0;  //Leading Edge time search of CVL rising 
      LtimeSearch[channel].CVL_Neg_Tpw = 0.0;  //Leading Edge time search of CVL falling
      TtimeSearch[channel].CVH_Pos_Tpw = 0.0;  //Trailing Edge time search of CVH rising 
      TtimeSearch[channel].CVH_Neg_Tpw = 0.0;  //Trailing Edge time search of CVH falling
      TtimeSearch[channel].CVL_Pos_Tpw = 0.0;  //Trailing Edge time search of CVL rising 
      TtimeSearch[channel].CVL_Neg_Tpw = 0.0;  //Trailing Edge time search of CVL falling
   }

   LBTP.EVc_LBTP_Reset();  //Reset the loadboard  
 
   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
   {
      if (rpt.fileopen("tp_length_rpt", -1, "wb"))
      {
         fprintf(rpt.file, "plot_title TP Loadboard Measurement Search Repeatability\n");
         fprintf(rpt.file, "x_title Search Number\n");
         fprintf(rpt.file, "y_title Search Result\n");
         fprintf(rpt.file, "y_unit nS\n");
         fprintf(rpt.file, "lines\n");
         fprintf(rpt.file, "number_sets 1\n");
      }

       if (meas.fileopen("tp_length_meas", -1, "wb"))
       {
          fprintf(meas.file, "plot_title TP Cal Length Measurement\n");
          fprintf(meas.file, "x_title Channel\n");
          fprintf(meas.file, "y_title TP Length Measurement\n");
          fprintf(meas.file, "y_unit nS\n");
          fprintf(meas.file, "lines\n");
          fprintf(meas.file, "user_grids\n");
          fprintf(meas.file, "user_grid_x_step 16\n");
          fprintf(meas.file, "number_sets 1\n");
          fprintf(meas.file, "data Tp_Length\n");
       }
   }

   //Note: SetupShortedLB is called in the main body of the standard cal
   //function prior to the LBTP continuity being checked.

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      tr_levels(CompositePins, 1.5, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
      EVt_delay(10e-3, NULL, __FILE__, __LINE__);
      EVc_ResetPEIC();

      if (TesterType() == EVX_VX6)
         pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      LoadTiming(CompositePins, CAL_TIMESET,  //SEARCH timeset - all other pins drive to termination level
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

      tr_write_int(PEMODE, CompositePins, 0x44A, 0);       //Put in DRIVE_LOW mode.
      tr_write_int(FAPFMSK, CompositePins, 0xFFFFFFFF, 0); //Mask all pin fails to relog
      tr_write_int(FAFMTMD, CompositePins, 0x300000, 0);   //Mask all pin fails to PFCNT
   }

   int32 test_id_save = DLOG->DLOGflt.getTestID();
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (PinToCal(channel))
      {
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            measmkr = TGR2;
         else
            measmkr = TGR4;

         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
         {
            //Stuff PECHV length with fudgie
            StuffData(EVc_TP_Length, channel, TP_length_values_FX[channel % 128]);
            continue;
         }

         pin_search = TRUE;  //Assume pass
         temp_pin = TCH(channel);
         DLOG->DLOGflt.setTestID(test_id_save);

         if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
         {
            tr_write_float(PEDVL, ~channel, 0.0, 0);  //Setup this pin to pulse.
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle
            if (TesterType() == EVX_VX6)
               pin_mode(temp_pin, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
            tr_write_int(PEMODE, ~channel, 0x8, 0);  //Put in "normal" mode.
         }

         if (!diagUseHW())
         {
            //Save data to structure
            StuffData(EVc_TP_LengthOffset, channel, (channel - 1024) * 1e-12);
            StuffData(EVc_TP_Length, channel, channel * 1e-12);

           // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               DLOG->DLOGflt.dlog_printf("  channel %4d -  length offset = %7.3fns \n", channel, (GetData(EVc_TP_Length, channel) * 1.0e+9));
//            else
//            {
//               if ((pincnt % PINS_PER_FARM) == 0)
//                  DLOG->DLOGflt.printf(".");
//
//               else if (TR_DEBUG(TIMING_CAL, BIT_1, FALSE))
//                  DLOG->DLOGflt.printf("%1x",pincnt);
//            }

            QuadTDR[channel].CVH_Pos_Tpw = 1e-9 + (channel * 1e-12);
            QuadTDR[channel].CVH_Neg_Tpw = 2e-9 + (channel * 1e-12);
            QuadTDR[channel].CVL_Pos_Tpw = 3e-9 + (channel * 1e-12);
            QuadTDR[channel].CVL_Neg_Tpw = 4e-9 + (channel * 1e-12);
            QuadTDR[channel].CVH_InvertOffset = 5e-9 + (channel * 1e-12);
            QuadTDR[channel].CVL_InvertOffset = 6e-9 + (channel * 1e-12);

            DLOG->DLOGflt.pass(channel);  //Update summary with pass
         }
         else
         {
// *********************************** TDR #1: CVH Positive Incident ***********************************
            EVc_SetupQTDRPin(temp_pin, 1, searchST, searchSP);
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle

            Ltime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                      // First  Limit    
                                      searchST, searchSP,
                                      // Mux Drive  Status
                                      FALSE, &sstatus);

            if (sstatus)
            {
               printf ("TP_Length Channel %d, time search #1 (CVH Leading Rise) failed\n", channel);
               pin_search = FALSE;
               DLOG->SetPinFail(channel);
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Do Length - time search #1 failed");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               sprintf(outstr, "QUAD TDR Setup#1 (CVH Rising) -- channel %d, Leading Edge Time (Ltime) = %7.3fns \nAfter Ltime Time_Search", channel, Ltime * 1e9);
               EV_BreakPoint(outstr);
            }

            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                         Ltime + 15e-9, Ltime + 1e-9,
                                         FALSE, &sstatus);
            else
            {
               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                  Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            Ltime + 15e-9, Ltime + 1e-9,
                                            FALSE, &sstatus);
               else
                  Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            Ltime + 10e-9, Ltime + 1e-9,
                                            FALSE, &sstatus);
            }

            if (sstatus)
            {
               printf ("TP_Length Channel %d, time search #2 (CVH Trailing Fall) failed\n", channel);
               pin_search = FALSE;
               DLOG->SetPinFail(channel);
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Do Length - time search #2 failed");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               sprintf(outstr, "QUAD TDR Setup#1 (CVH Falling)-- channel %d, Trailing Edge Time (Ttime) = %7.3fns \nAfter Ttime Time_Search", channel, Ttime * 1e9);
               EV_BreakPoint(outstr);
            }

            if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && EVt_CONNECTED_TO_TESTER)
            {
               LtimeSearch[channel].CVH_Pos_Tpw = Ltime;
               TtimeSearch[channel].CVH_Pos_Tpw = Ttime;
            }

            if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
            {
               RunShmooPlot(channel,
                            measmkr, 50, -100e-3, 3.5,
                            100, Ltime - 4e-9, Ttime + 5e-9,
                            EVc_NORM_SHMOO, EVc_USE_CVH);
            }

            QuadTDR[channel].CVH_Pos_Tpw = (Ttime - Ltime);

            TR_DEBUG3(TIMING_CAL, BIT_0, FALSE, "QTDR[CVH_POS]: Leading Rising Incident Edge @%7.3fns; Falling Reflection @%7.3fns; Tpw = %7.3fns\n",
                      Ltime / (1.0e-9), Ttime / (1.0e-9), QuadTDR[channel].CVH_Pos_Tpw / (1.0e-9));

// *********************************** TDR #2: CVH Negative Incident ***********************************
            EVc_SetupQTDRPin(temp_pin, 2, searchST, searchSP);
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle

            Ltime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                      searchST, searchSP,
                                      FALSE, &sstatus);

            if (sstatus)
            {
               printf ("TP_Length Channel %d, time search #3 (CVH Leading Fall) failed\n", channel);
               pin_search = FALSE;
               DLOG->SetPinFail(channel);
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Do Length - time search failed");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               sprintf(outstr, "QUAD TDR Setup #2 (CVH Falling) -- channel %d, Leading Edge Time (Ltime) = %7.3fns \nAfter Ltime Time_Search", channel, Ltime * 1e9);
               EV_BreakPoint(outstr);
            }

            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                         Ltime + 15e-9, Ltime + 1e-9,
                                         FALSE, &sstatus);
            else
            {
               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                  Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            Ltime + 15e-9, Ltime + 1e-9,
                                            FALSE, &sstatus);
               else
                  Ttime = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            Ltime + 10e-9, Ltime + 1e-9,
                                            FALSE, &sstatus);
            }

            if (sstatus)
            {
               printf ("TP_Length Channel %d, time search #4 (CVH Trailing Rise) failed\n", channel);
               pin_search = FALSE;
               DLOG->SetPinFail(channel);
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Do Length - time search failed");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               sprintf(outstr, "QUAD TDR Setup #2 (CVH Falling) -- channel %d, Trailing Edge Time (Ttime) = %7.3fns \nAfter Ttime Time_Search", channel, Ttime * 1e9);
               EV_BreakPoint(outstr);
            }

            if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
            {
               LtimeSearch[channel].CVH_Neg_Tpw = Ltime;
               TtimeSearch[channel].CVH_Neg_Tpw = Ttime;
            }

            if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
               RunShmooPlot(channel,
                            measmkr, 50, -100e-3, 3.5,
                            100, Ltime - 4e-9, Ttime + 5e-9,
                            EVc_NORM_SHMOO, EVc_USE_CVH);

            QuadTDR[channel].CVH_Neg_Tpw = (Ttime - Ltime);

            TR_DEBUG3(TIMING_CAL, BIT_0, FALSE, "QTDR[CVH_NEG]: Trailing Falling Incident Edge @%7.3fns; Rising Reflection @%7.3fns; Tpw = %7.3fns\n",
                      Ltime / (1.0e-9), Ttime / (1.0e-9), QuadTDR[channel].CVH_Neg_Tpw / (1.0e-9));

// *********************************************************************************************************

            tr_write_float(PECVH, ~channel, 6.0, 0);  //Put CVH out of the way

	    QuadTDR[channel].CVL_Pos_Tpw = QuadTDR[channel].CVH_Neg_Tpw;
	    QuadTDR[channel].CVL_Neg_Tpw = QuadTDR[channel].CVH_Pos_Tpw;

            //high pulse width / 2 is E-Length
            StuffData(EVc_TP_Length, channel, ((QuadTDR[channel].CVH_Pos_Tpw / 2) + (QuadTDR[channel].CVH_Neg_Tpw / 2)) / 2);

            //Delta of opposing pulse widths is the invert offset of the comparators
            //The div 2 should average out the rise/fall error
            QuadTDR[channel].CVH_InvertOffset = 0.0; // (QuadTDR[channel].CVH_Pos_Tpw - QuadTDR[channel].CVH_Neg_Tpw);  // / 2;
            QuadTDR[channel].CVL_InvertOffset = 0.0; // (QuadTDR[channel].CVL_Neg_Tpw - QuadTDR[channel].CVL_Pos_Tpw); // / 2;

           // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            {
               DLOG->DLOGflt.dlog_printf("\nChannel %4d -  \n", channel);
               DLOG->DLOGflt.dlog_printf("    QTDR[CVH_POS]: Tpw = %7.3fns\n", QuadTDR[channel].CVH_Pos_Tpw / (1.0e-9));
               DLOG->DLOGflt.dlog_printf("    QTDR[CVH_NEG]: Tpw = %7.3fns\n", QuadTDR[channel].CVH_Neg_Tpw / (1.0e-9));
               DLOG->DLOGflt.dlog_printf("Channel %4d -  Length Search (1/2 CVH_POS + 1/2 CVH_NEG) = %7.3fns\n", channel, GetData(EVc_TP_Length, channel) * 1.0e+9);
            }
//            else
//            {
//               if ((pincnt % PINS_PER_FARM) == 0)
//                  DLOG->DLOGflt.printf(".");
//
//               else if (TR_DEBUG(TIMING_CAL, BIT_1, FALSE))
//                  DLOG->DLOGflt.printf("%1x",pincnt);
//            }

            if (!pin_search)  //If at least one time search failed
            {

               StuffData(EVc_TP_Length, channel, TR_NO_FLOAT);
               FailBucket(channel, TRUE);
               CalValid(channel, FALSE);
               retval = RETURN_FAIL;  // at least one pin fails length out of range. 
            }
            else  //Process length data
            {
               temp_len = GetData(EVc_TP_Length, channel);

               if (meas.file)
                  fprintf(meas.file, "%4d  %7.3f\n", channel, temp_len * 1e9);

               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                  DLOG->SetParameters(EVc_LBTP_LENGTH_MIN_HS + ((EVc_LBTP_LENGTH_MAX_HS - EVc_LBTP_LENGTH_MIN_HS) / 2),
                                      EVc_LBTP_LENGTH_MIN_HS, EVc_LBTP_LENGTH_MAX_HS);
               else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
                  DLOG->SetParameters(EVc_LBTP_LENGTH_MIN_FX2 + ((EVc_LBTP_LENGTH_MAX_FX2 - EVc_LBTP_LENGTH_MIN_FX2) / 2),
                                      EVc_LBTP_LENGTH_MIN_FX2, EVc_LBTP_LENGTH_MAX_FX2);
               else
                  DLOG->SetParameters(EVc_LBTP_LENGTH_MIN + ((EVc_LBTP_LENGTH_MAX - EVc_LBTP_LENGTH_MIN) / 2),
                                      EVc_LBTP_LENGTH_MIN, EVc_LBTP_LENGTH_MAX);

               DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel));

               if ((!pin_search) || (!DLOG->DLOGflt.between(channel, "TPTCAL measured length", temp_len, "TPTCAL measured length")))
               {
                     StuffData(EVc_TP_Length, channel, TR_NO_FLOAT);
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     if (!pin_search)
                     {
                        DLOG->DLOGflt.printf("***ERROR***  Channel %d  TPTCAL Length search failed one or more time searches\n", channel);
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in TP Length - time search failed");
                     }
                     else
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in TP Length - measurement out of range");
               }
               else
                  DLOG->HaltOnTest("Timing Calibration -- Halt On Test in TP Length");
            }  //If no searches failed

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               sprintf(outstr, "After TPTCAL Invert Offset & E-Length Measure -- In Length Cal Pin Loop -- tester channel %d", channel);
               EV_BreakPoint(outstr);
            }

            //--------------------------------------------------------------------------------------------
            //----------------------------------- Search Repeatability -----------------------------------
            //--------------------------------------------------------------------------------------------
            if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
            {
               CheckLengthRepeatability(channel, &rpt);

               if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && EVt_CONNECTED_TO_TESTER)
               {
                  rpt.fileclose();
                  meas.fileclose();
               }
            }  //if (BIT_9)

            //Now restore pin back to termination timing and levels
            LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset - all other pins drive to termination level
                       T_IO, T1_ON_LOW,
                       T_IO, T2_NOA,
                       T_IO, T3_NOA,
                       T_IO, T4_NOA,
                       T_IO, T1_NOA,
                       T_IO, T2_NOA,
                       T_IO, T3_NOA,
                       T_IO, T4_NOA);
            LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                       T_IO, T1_ON_LOW,
                       T_IO, T2_NOA,
                       T_IO, T3_NOA,
                       T_IO, T4_NOA,
                       T_IO, T1_NOA,
                       T_IO, T2_NOA,
                       T_IO, T3_NOA,
                       T_IO, T4_NOA);

            tr_write_float(PECVL, ~channel, -1.0, 0);
            tr_write_float(PECVH, ~channel, 5.0, 0);
            tr_write_float(PEDVL, ~channel, 1.5, 0);  //Set pin back to TDR term level.
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //NEW for HS - Allow levels to settle
            tr_write_int(PEMODE, ~channel, 0xA, 0);  //Put in DRIVE_LOW mode.
         }  //if (diagUseHW())

         pincnt++;
      } //if pins_to_cal.
   }  //Pin Loop

   //Process length info for all channel that have a valid value
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      temp_len = (GetData(EVc_TP_Length, channel) - GetData(EVc_DUT_Length, channel));
      if (PinToCal(channel) && (!FailBucket(channel)))
      {
         ave_length = (temp_len + (ave_length * meas_num)) / (meas_num + 1);
         meas_num++;

         if (temp_len < min_length_search)
            min_length_search = temp_len;
      }
   }

   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && EVt_CONNECTED_TO_TESTER)
      WriteSearchData(&LtimeSearch[0], &TtimeSearch[0]);

   if (diagUseHW())
   {
      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         DLOG->DLOGflt.dlog_printf("  \nAverage TP Length = %7.3fnS\n\n", ave_length * 1e9);

      for (channel = 0; channel < PINS_PER_TPA; channel++)
         if (PinToCal(channel) && !(FailBucket(channel)))
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)  //Stuff PECHV length with fudgie
               StuffData(EVc_TP_LengthOffset, channel, TP_length_values_FX[channel % 128] - LB_length_values_FX[channel % 128]);
            else
               StuffData(EVc_TP_LengthOffset, channel, GetData(EVc_TP_Length, channel) - GetData(EVc_DUT_Length, channel));
//            StuffData(EVc_TP_LengthOffset, channel, (GetData(EVc_TP_Length, channel) - GetData(EVc_DUT_Length, channel)) - ave_length);

          //  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               DLOG->DLOGflt.dlog_printf("  Channel %4d -  length offset = %7.3fnS\n", channel, GetData(EVc_TP_LengthOffset, channel) * 1.0e+9);
         }  //Pin Loop
   }  //if (diagUseHW())

   tr_disconnect(CompositePins, (ev_RTLS_relays)DCL_RELAY, 5.0e-3);

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      DLOG->DLOGflt.dlog_printf("End of TPTCal electrical length measurements.\n");
//   else
//      printf("\n");

   return(retval);
}  //EVc_TP_LengthClass::Execute

// ***********************************************************************************
// ***********************************************************************************

class EVc_LengthCacheEntry
{
   public:
   char *filename;
   int version;
   EVc_LengthCacheEntry *next;

   EVc_LengthCacheEntry(char *filename_arg, int version_arg) : version(version_arg), next(NULL) { filename = strdup(filename_arg);}
   ~EVc_LengthCacheEntry() { free (filename); }
   char *GetFilename () { return filename; }
   void SetVersion (int version_arg) { version = version_arg;}
   int  GetVersion () { return version; }
   bool operator==(char *filename_arg) { return (strcmp(filename_arg, filename) == 0); }  
   bool operator!=(char *filename_arg) { return (strcmp(filename_arg, filename) != 0); }  
   
};

class EVc_LengthCache
{
      EVc_LengthCacheEntry *start;
      EVc_LengthCacheEntry *end;

   public:
      EVc_LengthCache() : start(NULL), end(NULL) {};
      ~EVc_LengthCache()
      {
         EVc_LengthCacheEntry* iter = start;

         while (iter != NULL)
         {
            EVc_LengthCacheEntry* next = iter->next;
            delete iter;
            iter = next;
         }
      };

      EVc_LengthCacheEntry* GetEntry(char *filename);
      int GetVersion (char *filename) ;

};

EVc_LengthCacheEntry* EVc_LengthCache::GetEntry(char *filename)
{
   EVc_LengthCacheEntry *iter;
   iter = start;

   while (iter != NULL)
   {
      if (*iter == filename)
         break; 
      iter = iter->next;
   }
   return iter;
}
int EVc_LengthCache::GetVersion (char *filename) 
{
   EVc_LengthCacheEntry *entry = GetEntry(filename);

   if (entry != NULL)
      return (entry->GetVersion());
   else 
      return 0;
}


//
// Do not delete this object, it is meant to remain in memory indefinitely
EVc_LengthCache *lengthCache = NULL;

EVc_LB_LengthClass::
EVc_LB_LengthClass(EVc_PinAttrs &pin_attrs,
                   EVc_TCalPrims &tcal_prims,
                   CalDLOG *dlog,
                   boolean flushLengthCache_arg,
                   char *cache_suffix_arg) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   flushLengthCache(flushLengthCache_arg),
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins())
{
   if (cache_suffix_arg)
      strncpy (cache_suffix, cache_suffix_arg, 255);
   else
      cache_suffix[0] = '\0';

   TCalData = NULL;
   int32 tchan;
   for (tchan = 0; tchan < PINS_PER_TPA; tchan++)
      lb_length_values[tchan] = TR_NO_FLOAT;

   search_vals = NULL;
   if (TR_SymbolExists("CalRepeatCount"))
   {
      BaseSymbol *symb;
      Expr *ee;
      int32 rptcnt = 0;

      symb = TR_FindSymbol ("CalRepeatCount");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            rptcnt = (int32)ee->GetValue();
      }

      search_vals = new double[rptcnt];  //used to hold repeatability data
      repeat_max = rptcnt;
   }
   else
   {
      search_vals = new double[EVc_MaxSearchRpt];  //used to hold repeatability data
      repeat_max = EVc_MaxSearchRpt;
   }

   if (lengthCache == NULL)
      lengthCache = new EVc_LengthCache;
}


EVc_LB_LengthClass::
~EVc_LB_LengthClass()
{
   if (search_vals != NULL)
   {
      delete [] search_vals;
      search_vals = NULL;
   }
}

void EVc_LB_LengthClass::
SetTCalDataPtr(void *data_ptr)
{
   TCalData = data_ptr;
}


/****************************************************************************
 *                                                                          *
 *                      CVH Level Search Routine                            *
 *                                                                          *
 ****************************************************************************/
//Search_CVH
//
//This function will use the VOH (CVH) voltage on the pincard to perform a fine search on
//an edge.  The voltage is moved from first_attempt to limit in gradually decreasing increments
//and the PASS / FAIL status is checked after each movement of the voltage.
//
//NOTE: - this is a placehoder until the etic search is available in VX6
tr_float_t EVc_LB_LengthClass::
Search_CVH(int32 pin_num,
           tr_float_t first_attempt,
           tr_float_t limit,
           tr_float_t start_incr,
           tr_float_t stop_incr,
           int32 *status)
{
    tr_float_t last_pass_value(0.0);
    tr_float_t increment = start_incr;
    tr_float_t attempt = first_attempt;
    boolean terminate(false), search_incr(false), init_cond(false), trans_found(false);
    boolean first_exe = TRUE;
    int32 fail_cnt/*, dummy_rd*/;
    int32 errval, *errptr = &errval;
    EV_Pgid temp_pin = TCH(pin_num);

    TR_DEBUG0(TIMING_CAL, BIT_1, FALSE, "Search_CVH -- Enter");
    TR_DEBUG5(TIMING_CAL, BIT_1, FALSE, "channel %d,  first attempt = %6.3fV, limit = %6.3fV, start_incr = %6.3f, stop_incr = %6.3f",
              pin_num, first_attempt, limit, start_incr, stop_incr);

    tr_write_int(CPATM1, ~0, 0x4, 0);    //Mode = Stop disabled
    search_incr = (first_attempt < limit) ? TRUE : FALSE;  //Does search increment or decrement?
    SetMask(temp_pin, EVc_UnMask);

    do
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE)
          return FALSE;

       tr_write_float(PECVH, ~pin_num, attempt, 0);
       EVt_delay(0.1e-3, NULL, __FILE__, __LINE__);

       TCalPrims.EVc_CalAction(EVc_StartPat);
       /*dummy_rd =*/ tr_read_int(TPA_0, TSFS, ~0, errptr);
       TCalPrims.EVc_CalAction(EVc_StopPat);

       fail_cnt = tr_read_int(TPA_0, PFCNT, ~pin_num, errptr);  //Read number of fails recorded by the TSINT
       TR_DEBUG4(TIMING_CAL, BIT_1, FALSE, "-- Channel %4d  fail count = %d for a CVH value of %6.3fV, increment = %6.3fV",
                 pin_num, fail_cnt, attempt, increment);

       if (TR_DEBUG(TIMING_CAL, BIT_23, FALSE))
          EV_BreakPoint("Averaging Time_Search -- After pattern run\n");

       if (first_exe)
       {
          init_cond = (fail_cnt < 200) ? FALSE : TRUE;  //Is our initial condition a FAIL or PASS?
          first_exe = FALSE;
       }

       if (init_cond == 0)  //i.e. PASS
          trans_found =  (fail_cnt < 200) ? FALSE : TRUE;
       else
          trans_found =  (fail_cnt > 200) ? FALSE : TRUE;

       if (trans_found)
       {
         //If a transition was detected, we halve the increment value and check to see if the new
         //increment value is less than the stop increment value.  If it is, then the search is done
         //and we back up the value to one stop increment before the transition.  If the new increment
         //is greater that the stop increment then we back up the search value in preperation for the
         //next iteration of the search

          increment /= 2;  //Halve increment value
          if (increment >= stop_incr)
          {
             //If we haven't gone below the final increment value, back up to prepare for the next search
             if (search_incr)
                attempt -= (increment * 8);
             else
                 attempt += (increment * 8);

             trans_found = FALSE;
          }
          else //We're done!
          {  //Back up to last value before transition
             if (search_incr)
                last_pass_value = attempt - increment;
             else
                last_pass_value = attempt + increment;
             TR_DEBUG2(TIMING_CAL, BIT_1, FALSE, "Channel %4d CVH search last PASS value = %6.3fV", pin_num, last_pass_value);
          }
       }
       else
       {
         //If a transition was not detected, bump the search value and save the fail count for
         //the previous pattern run.  Also check to make sure the new search value doesn't exceed
         //the specified search limit.

         if (search_incr)
         {
            attempt += increment;
            terminate = (attempt > limit) ? TRUE : FALSE;
         }
         else
         {
            attempt -= increment;
            terminate = (attempt < limit) ? TRUE : FALSE;
         }
       }
    }
    while ((increment >= stop_incr) && (!terminate));

   SetMask(temp_pin, EVc_Mask);

    if (terminate)
    {
	*status = 1;
        printf("Channel %d CVH search terminated due to exceeding limit -- value = %6.3fV, limit = %6.3fV\n", pin_num, attempt, limit);
	return(0);
    }
    else
    {
	*status = 0;
        TR_DEBUG2(TIMING_CAL, BIT_1, FALSE, "Search_CVH EXIT -- Channel %4d CVH search last pass value = %6.3fV", pin_num, last_pass_value);
	return(last_pass_value);
    }
}  //EVc_LB_LengthClass::Search_CVH

boolean EVc_LB_LengthClass::
Execute()  //LB_Offsets()
{
   int version = EV_CURTP->GetLengthCacheVersion(); // Used to force remeasure of lengths, bump to not use cached values

   char calFilePath[1024];

   int32 sstatus = 0, channel;
   int32 dcl_condition;
   EV_Pgid temp_pin;
   boolean retval = RETURN_PASS;  //return value of function. 
   reg_names smkr = TGR2;

   double user_lb_offset[PINS_PER_TPA];   //Holds the loadboard offset for each pin
   //double Rdclclose_delta[PINS_PER_TPA];  //Holds repeatablility data
   double temp_search_result, volt_search_result;
   boolean use_user_offset[PINS_PER_TPA], load_from_file[PINS_PER_TPA];
   int32 cnt;
   double compare_tweak = 0.375;  //375mV to add to result of CVH search
   double upper_CVH_limit = 2.0;  //Upper limit of level search
   double expected_CVH    = 1.5;
   double lower_CVH_limit = 1.0;  //Lower limit of level search

   //Vars used in search repeatability
   int32 srchcnt;
//   double search_vals[EVc_MaxSearchRpt];  //used to hold repeatability data
//   double search_vals[1024];  //used to hold repeatability data
   double max_search;  //Maximum search value
   double min_search;  //Minimum search value
   double sval_slope;
   double std_deviation;
   double average_search;

   //boolean adapter_installed = FALSE;
   int adapter_Rev = 0;
   evc_RunTime::GetEX2HFiAdapter(adapter_Rev);
   /*if (adapter_Rev != 0)
      adapter_installed = TRUE;*/

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   {
      if (CalType() == EVf_FocusCal)
         DLOG->SetTestTitle("FocusCal: DUT Board Length Measurements");
      else if (CalType() == EVf_FixtureCal)
         DLOG->SetTestTitle("FixtureCal: DUT Board Length Measurements");
      else
         DLOG->SetTestTitle("TimeCal DUT Board Length Measurements");
   }

   DLOG->DLOGflt.setAttributeColumnWidth(32);
   // SPR 103885  Mark test as passing for summary.  If any pin fails the
   //             test will be marked as failing.
   DLOG->DLOGflt.pass();
   DLOG->DLOGflt.setTestIDIncrement(0);

   for (cnt = 0; cnt < PINS_PER_TPA; cnt++)
   {
      use_user_offset[cnt] = FALSE;
      load_from_file[cnt] = FALSE;
      user_lb_offset[cnt] = 0.0;
   }

   calpath(calFilePath);
   const char *adapterboardName(0);
   const char *programName = EV_CURTP->GetProgName();
   BaseSymbol *loadboard = EV_CURTP->GetActiveLoadboard();
   if (loadboard)
      adapterboardName = loadboard->GetName();
   bool useDutLengthFile = FALSE;
   char dutLengthFilePath[1024], dutLengthFileName[1024];
   memset(dutLengthFilePath, (char)0, sizeof(dutLengthFilePath));
   memset(dutLengthFileName, (char)0, sizeof(dutLengthFileName));

   if (((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
       && programName && adapterboardName)
   {
      if (strlen(cache_suffix))
         snprintf (dutLengthFileName, sizeof(dutLengthFileName), "lengths_%s_%s_%s",  programName, adapterboardName, cache_suffix);
      else
         snprintf (dutLengthFileName, sizeof(dutLengthFileName), "lengths_%s_%s",  programName, adapterboardName);
      snprintf (dutLengthFilePath, sizeof(dutLengthFilePath), "%s/%s", calFilePath, dutLengthFileName);
      useDutLengthFile = TRUE;
   }
   //The following vars are used for saving data to a file in xyPlot format
   
   char name[50];
   char path[256];
   VFile data(path, "TimeCal::LB_Offsets");
   VFile rpt (path, "TimeCal::LB_Offsets");
   VFile levsrch(path, "TimeCal::LB_Offsets");

   if (!diagUseHW())
      DLOG->DLOGflt.setUpper(40e-9);  //Set higher upper limit for simulate mode

   if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
   {
      if (TR_DEBUG(TIMING_CAL, BIT_8, FALSE))
      {
         if (data.fileopen("pin_cap_data", -1, "wb"))
         {
            fprintf(data.file, "plot_title Pin Capacitance\n");
            fprintf(data.file, "x_title Channel\n");
            fprintf(data.file, "y_title Capacitance\n");
            fprintf(data.file, "y_unit pF\n");
            fprintf(data.file, "lines\n");
            fprintf(data.file, "user_grids\n");
            fprintf(data.file, "user_grid_x_step 16\n");
            fprintf(data.file, "number_sets 1\n");
            fprintf(data.file, "data Pin_Capacitance\n");
         }
      }
   }

   EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;
   signed int filetime = (tcal_Data != NULL) ? tcal_Data->GetTimeStamp(EVc_TimeStampFile) : 0;

   if (CalType() == EVf_FixtureCal)
   {
      ev_SiteNumber siteNum;
      ev_SiteInfo active = EV_CURTP->GetActiveSites();
      ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
      set_active_sites(active);

      int32 pinCnt = 0, tstrChan;
      EV_Pgid tempPin;

      evPinIterator pinInfo(CalPins);
      for (tempPin = pinInfo.Next(); !pinInfo.Done(); tempPin = pinInfo.Next())  //Check group.
      {
         //Now iterate through all sites for the current tempPin.
         for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
         {
            tstrChan = tempPin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.
            double tempVal = GetData(tstrChan);
            if (tempVal != -100)
            {
               user_lb_offset[tstrChan] = tempVal;
               use_user_offset[tstrChan] = true;

               if (PinToCal(tstrChan))
                  DLOG->DLOGflt.pass(tstrChan);  // SPR 103885  Mark channel as passing for summary.

               double std_cal_len = 0;

               //Since the user only supplies the Pogo->DUT length we need to add the DCL->Pogo
               //length to the user-specified length.
               if (tcal_Data != NULL)
               {
                  //Get DCL->Pogo length from std cal file
                  std_cal_len = tcal_Data->GetData(EVc_DUT_Length, tstrChan);
                  //Stuff focus cal data structure with DCL->DUT length
                  tcal_Data->StuffData(EVc_DUT_FocusLength, tstrChan, std_cal_len + user_lb_offset[tstrChan]);
               }

               //Stuff local data structure with new LB length - this is used during
               //the normalization process.
               StuffData(tstrChan, std_cal_len + user_lb_offset[tstrChan]);
                  
               TR_DEBUG2(TIMING_CAL, BIT_0, FALSE, "Found user-specified LB_Offset for channel %d = %10.5fnS", tstrChan, user_lb_offset[tstrChan] * 1e9);
            }
         }  //Site loop

         pinCnt++;

      }  //Pin loop

   }  //if EVf_FixtureCal

   // open focus cal DUT lengths measurement file if available
   if ((CalType() == EVf_FocusCal || (CalType() == EVf_FixtureCal))
       && useDutLengthFile && !flushLengthCache
       && (version == lengthCache->GetVersion(dutLengthFilePath)))
   {
      ifstream dutLengthFile(dutLengthFilePath);
      if (dutLengthFile.good())
      {
         if ((CalType() != EVf_FixtureCal) ||
             ((CalType() == EVf_FixtureCal) && (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))))
            DLOG->DLOGflt.printf("Reading DUT length measurements from: %s\n", dutLengthFileName);

         while (!dutLengthFile.eof())
         {
            long timestamp = 0;
            int chanIdx = -1;
            tr_float_t dutLength = TR_NO_FLOAT;
            char line[1024];


            dutLengthFile.getline(line, 1024);


            if (!strlen(line)) // skip blank lines
               continue;

            if (strlen(line) >= 2)            
               if (!strncmp (line, "/*", 2))
                  continue;
            if (strlen(line) >= 13)
               if (!strncmp (line, "File Revision", 13))
                  continue;

            if (strlen(line) >= 21)
               if (!strncmp (line, "System Cal timestamp: ", 21))
               {
                  sscanf (line, "System Cal timestamp: %ld", &timestamp);
                  if (timestamp != filetime)
                  {
                     printf ("Timestamp in lengths file does not match system calibration\n");
                     break;
                  }
                  continue;
               }
            // Must be a channel / length line if none of the above lines matched
            sscanf (line, "%d %f", &chanIdx, &dutLength);

            if ((chanIdx == -1) || (dutLength == TR_NO_FLOAT))          
               printf ("Illegal line in file: %s \"%s\"\n", dutLengthFileName, line);

            if ((chanIdx != -1) && (dutLength != TR_NO_FLOAT) && !use_user_offset[chanIdx])
            {
               load_from_file[chanIdx] = TRUE;
               StuffData(chanIdx, dutLength);
	       tcal_Data->StuffData(EVc_DUT_FocusLength, chanIdx, dutLength);
               TR_DEBUG2(TIMING_CAL, BIT_15, FALSE, "Channel %4d  -- using previous LB length measurement  %fnS",
                         chanIdx, GetData(chanIdx) * 1e9);
               if (PinToCal(chanIdx))
                  DLOG->DLOGflt.pass(chanIdx);  // SPR 103885  Mark channel as passing for summary.
            }
         }
         int chanIdx;
         // check to see if there are any pins left to get lengths for
         for (chanIdx = 0; chanIdx < PINS_PER_TPA; chanIdx++)
         {
            if (PinToCal(chanIdx) && !FailBucket(chanIdx)
                && !use_user_offset[chanIdx] && !load_from_file[chanIdx])
               break;
         }
         // if we don't need to do any measurements, exit
         if (chanIdx == PINS_PER_TPA)
         {
#if __IMPLEMENT_THIS_LATER__
            FindMaxLB_Length();
#endif
            return TRUE;
         }
      }
   }

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (PinToCal(channel) && (FailBucket(channel)))
      {
         PinAttrs.EVc_CalAction(EVc_ListFailPins);
         break;
      }
   }

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      EVc_ResetPEIC();

      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
      {
         tr_levels(CalPins, 0, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //Initial levels setup
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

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
         tr_levels(CompositePins, 0, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //Initial levels setup
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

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

   tr_write_int(FAFMTMD, CompositePins, FORCE_ON_LO, 0);  //Force all channels ON and LOW

   int32 test_id_save = DLOG->DLOGflt.getTestID();

//====================================
//Begin measurement section
//====================================
   for (dcl_condition = 0; dcl_condition < 2; dcl_condition++)  //0 = Incident Edge, 1 = Reflected Edge
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      DLOG->DLOGflt.setUnit("S");

     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      {
         DLOG->DLOGflt.dlog_printf("  DUT Board Length Measurements -- ");
         if (dcl_condition == 0)
            DLOG->DLOGflt.dlog_printf("Incident Edge\n");
         else
            DLOG->DLOGflt.dlog_printf("Reflected Edge\n");
      }

      if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
      {
         if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
            tr_write_int(PERLY, CalPins, 0x3, 0);
         else
            tr_write_int(PERLY, CompositePins, 0x3, 0);

         EVt_delay(1e-3, NULL, __FILE__, __LINE__);
      }
	    
      for (channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
            continue;
            
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         DLOG->DLOGflt.setTestID(test_id_save);
         if (PinToCal(channel) && !FailBucket(channel)
             && !use_user_offset[channel]
             && !load_from_file[channel])
         {
            //We don't need to do LB offset cal on ODD pins of MUX pairs as the
            //EVEN pins length cal is used for LB offset calculation on ODD pins.
            if (((channel % 2) != 0) && MuxPin(channel - 1))
               continue;

            DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel));

            temp_pin = TCH(channel);
            tr_write_int(FAFMTMD, temp_pin, FORCE_CLEAR, 0);  //Clear force low on drive

            if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            {
               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
               {
                  tr_write_int(SETUP, ~channel, 0x14000000, 0);  //Select 3D, 1R with TG4R

                  LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                             T_25, T1_HIGH,
                             T_IO, T2_ON_LOW,
                             T_75, T3_LOW,
                             T_IO, T4_NOA,
                               -1, -1,           //don't overwrite drive T3
                               -1, T2_ES2_HIGH,  //SEARCH marker
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
                  LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                             T_25, T1_HIGH,
                             T_IO, T2_ON_LOW,
                             T_75, T3_LOW,
                             T_50, T4_NOA,
                               -1, -1,           //don't overwrite drive T3
                             T_50, T2_ES2_HIGH,  //PASS
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
               }
               else
               {
                  LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                             T_25, T1_HIGH,
                             T_IO, T2_NOA,
                             T_IO, T3_ON_LOW,
                             T_75, T4_LOW,
                             T_IO, T1_NOA,
                               -1, T2_ES2_HIGH,  //SEARCH marker
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
                  LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                             T_25, T1_HIGH,
                             T_50, T2_NOA,
                             T_IO, T3_ON_LOW,
                             T_75, T4_LOW,
                             T_IO, T1_NOA,
                             T_50, T2_ES2_HIGH,  //PASS
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
               }
            }

            lb_search_result[dcl_condition][channel] = -999;           // initialize.
            if ((CalType() != EVf_FocusCal) || (CalType() != EVf_FixtureCal))
               StuffData(channel, -TR_NO_FLOAT);

            if (!diagUseHW())
            {
               if (dcl_condition == 0)
                  lb_search_result[dcl_condition][channel] = T_25;
               else
                  lb_search_result[dcl_condition][channel] = T_25 + (10.0e-12  * channel);
            }
            else
            {
               if (dcl_condition)
               {
                  //
                  // Reflected edge
                  //
                  //
                  // Test ID info
                  //  Initial reflected edge 
                  //    xx01yxxxx to xx17yxxxx  for PECFX
                  //    xx01yxxxx                for all others
                  //
                  //  CVH Search 1
                  //    xx20yxxxx
                  //
                  //  CVH Search 2
                  //    xx21yxxxx
                  //
                  //  Final reflected edge 
                  //    xx30yxxxx to xx45yxxxx  for PECFX
                  //    xx30yxxxx               for all others
                  //
                  //  where 'y' = card type
                  //
                  int32 REFLECTED_TEST_ID_INC        =  100000;
                  int32 INIT_REFLECTED_TEST_ID_BASE  =  100000;
                  int32 CVH_SEARCH_TEST_ID           = 2000000;
                  int32 CVH_FINAL_TEST_ID            = 2100000;
                  int32 FINAL_REFLECTED_TEST_ID_BASE = 3000000;

                  double REFLECTED_LO_LIM_HS = T_25 + 3.5e-9;
                  double REFLECTED_HI_LIM_HS = T_25 + 9.5e-9;
                  double REFLECTED_EXPECT_HS = (REFLECTED_HI_LIM_HS + REFLECTED_LO_LIM_HS) / 2;

                  double REFLECTED_LO_LIM_FX2 = T_25 + 0.5e-9;
                  double REFLECTED_HI_LIM_FX2 = T_25 + 6.5e-9;
                  double REFLECTED_EXPECT_FX2 = (REFLECTED_HI_LIM_FX2 + REFLECTED_LO_LIM_FX2) / 2;

                  tr_write_float(PECVH, ~channel, 1.875, 0);  //Make length measurement at 62.5% of the rising edge.  -mpb- 10/15/98
                  EVt_delay(1e-3, NULL, __FILE__, __LINE__);

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- Before Initial Reflected Edge Time_Search");

                  temp_search_result = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                         T_50 + 5e-9, T_25 - 5e-9,
                                                         FALSE, &sstatus);

                  if (sstatus)
                  {
                     printf ("Dut Length Channel %d, time search failed\n", channel);
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     DLOG->SetPinFail(channel);
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in LP Length Measurement - Reflected Edge - time search failed");
                  }
                  else
                  {
                     // Check value of initial reflected edge measurement
                     double expval = lb_search_result[0][channel] + 5e-9;  //Use value of incident edge as a starting point.
                     double expLoLim, expHiLim;

                     if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                     {
                        //Need to adjust limits for MX20C type
                        if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))  //Allow more of a window for focus cal
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        else
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        expLoLim = expval - 5e-9;
                     }
                     else
                     {
                        if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))  //Allow more of a window for focus cal
                        {
                           expLoLim = expval - 5e-9;
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        }
                        else
                        {
                           if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                           {
                              expval   = REFLECTED_EXPECT_HS;
                              expLoLim = REFLECTED_LO_LIM_HS;
                              expHiLim = REFLECTED_HI_LIM_HS;
                           }
                           else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
                           {
                              expval   = REFLECTED_EXPECT_FX2;
                              expLoLim = REFLECTED_LO_LIM_FX2;
                              expHiLim = REFLECTED_HI_LIM_FX2;
                           }
                           else
                           {
                              expLoLim = expval - 5e-9;
                              expHiLim = expval + 3e-9;
                           }
                        }
                     }

                     DLOG->SetParameters(expval, expLoLim, expHiLim);

                     //if PECFX we need to modify the test ID on a mod 16 basis 
                     int32 modChan = (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX) ? (channel % 16) : 0;

                     DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + INIT_REFLECTED_TEST_ID_BASE + (modChan * REFLECTED_TEST_ID_INC));

                     if (!DLOG->TestFloat(channel, "LB Length Measurement - Initial Reflected Edge Search", temp_search_result, "LB Length - Initial Reflected Edge Search"))
                     {
                        FailBucket(channel, TRUE);
                        CalValid(channel, FALSE);
                        retval = RETURN_FAIL;
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in LB Length Measurement - Reflected Edge - measurement out of range");
                     }
                     else
                        DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Loadboad Length Measurement - Reflected Edge");
                  }
                  //For the reflected edge search we want to make sure we take into account
                  //variations in the user loadboard impeadance.  To do this we need to measure
                  //the level of the reflection.  First get a measured point at 62.5% of the
                  //waveform.  Then we set up the compare time to me the first measurement - 750pS
                  //and perform a level search at this point to find the plateau level.  Next we
                  //set the compare level to this point and perform another time search with this
                  //new level and the result  as our reflected edge mesaurement.

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- After Initial Reflected Edge Time_Search");

                  if (FailBucket(channel))
                      continue;

                  //Set compare marker to the first search value - 750pS
                  LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                             -1, -1,
                             -1, -1,
                             -1, -1,
                             -1, -1,
                             -1, -1,
                             temp_search_result - 750e-12, -1,  //SEARCH marker
                             -1, -1,
                             -1, -1);

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- Before Search_CVH");

                  DLOG->DLOGflt.setUnit("V");

                  //Find new level and add 12.5% of the 0V to 3V transition (375mV) to it.
                  volt_search_result = Search_CVH(channel, 1.0, 2.1, 0.1, 1.1e-3, &sstatus);

                  if (sstatus)
                  {
                     printf ("Dut Length Channel %d, time search failed\n", channel);
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     DLOG->SetPinFail(channel);
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in LP Length Measurement - Level Search Result - level search failed");
                  }
                  else
                  {
                     // Check value of level found by CVH search
                     DLOG->SetParameters(expected_CVH, lower_CVH_limit, upper_CVH_limit);
                     DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + CVH_SEARCH_TEST_ID);

                     if (!DLOG->TestFloat(channel, "Level Search Result", volt_search_result, "LB Length - Level Search"))
                     {
                        FailBucket(channel, TRUE);
                        CalValid(channel, FALSE);
                        retval = RETURN_FAIL;
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in LB Length Measurement - Level Search Result - measurement out of range");
                     }
                     else
                        DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Loadboad Length Measurement - Reflected Edge Levels Search");
                     if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
                     {
                        if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
                        {
                           sprintf(name, "lb_cvhlrpt_CH%04d.xyp", channel);

                           if (levsrch.fileopen(name, -1, "wb"))
                           {
                              fprintf(levsrch.file, "plot_title Channel %d Loadboard Measurement Search Repeatability -- CVH Level Search\n", channel);
                              fprintf(levsrch.file, "x_title Search Number\n");
                              fprintf(levsrch.file, "y_title Search Result\n");
                              fprintf(levsrch.file, "y_unit V\n");
                              fprintf(levsrch.file, "lines\n");
                              fprintf(levsrch.file, "number_sets 1\n");
                           }
                        }

                        DLOG->DLOGflt.printf("  Begin LB length CVH level search repeat test for channel %4d.\n", channel);
                        for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)  //Get average of all searches
                        {
                           if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                           search_vals[srchcnt] = Search_CVH(channel, 1.2, 1.9, 0.1, 1.1e-3, &sstatus);
                          // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                              DLOG->DLOGflt.dlog_printf("    CVH search #%d = %10.7fV\n", srchcnt, search_vals[srchcnt]);
                        }

                        ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

                        if (levsrch.file)
                        {
                           fprintf(levsrch.file, "data CH%04d_CVH_Search\n", channel);

                           for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++) //Save all searches to the file
                           {
                              if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                              fprintf(levsrch.file, " %4d  %10.7f\n", srchcnt, search_vals[srchcnt]);
                           }

                           levsrch.fileclose();
                        }

                        DLOG->DLOGflt.printf("Channel %4d, LB Measurements, CVH Search,  min_search = %10.6fV, max_search = %10.6fV\n",
                                             channel, min_search, max_search);

                        DLOG->DLOGflt.printf("    spread = %10.6fmV, slope = %10.6f, standard deviation = %10.6fmV, average_search = %10.6fV\n",
                                             fabs(min_search - max_search) * 1e3, sval_slope * 1e3, std_deviation * 1e3, average_search);
                     }  //if BIT_9
                  }

                  volt_search_result += compare_tweak;  //Add in CVH adjustment

                  // Check value of new level
                  DLOG->SetParameters(expected_CVH + compare_tweak, lower_CVH_limit + compare_tweak, upper_CVH_limit + compare_tweak);
                  DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + CVH_FINAL_TEST_ID);

                  DLOG->TestFloat(channel, "New Compare Level", volt_search_result, "New Compare Level");

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- After Search_CVH");

                  tr_write_float(PECVH, ~channel, volt_search_result, 0);  //Program new level
                  EVt_delay(1e-3, NULL, __FILE__, __LINE__);

                  DLOG->DLOGflt.setUnit("S");

                  //===============================================================================
                  //Rerun the time search at the new level and store this value
                  lb_search_result[dcl_condition][channel] = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                                               T_50 + 5e-9, T_25 - 5e-9,
                                                                               FALSE, &sstatus);

                  if (sstatus)
                  {
                     printf ("Dut Length Channel %d, time search failed\n", channel);
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     DLOG->SetPinFail(channel);
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in LP Length Measurement - Reflected Edge - time search failed");
                  }
                  else
                  {
                     // Check value of final reflected edge measurement
                     //

                     //if PECFX we need to modify the test ID on a mod 16 basis 
                     int32 modChan = (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX) ? (channel % 16) : 0;

                     DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + FINAL_REFLECTED_TEST_ID_BASE + (modChan * REFLECTED_TEST_ID_INC));

                     double expval = lb_search_result[0][channel] + 5e-9;
                     double expLoLim, expHiLim;

                     if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                     {
                        if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))  //Allow more of a window for focus cal
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        else
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        expLoLim = expval - 5e-9;
                     }
                     else
                     {
                        if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))  //Allow more of a window for focus cal
                        {
                           expLoLim = expval - 5e-9;
                           expHiLim = expval + 15e-9;  //May need to revise these later
                        }
                        else
                        {
                           if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                           {
                              expval   = REFLECTED_EXPECT_HS;
                              expLoLim = REFLECTED_LO_LIM_HS;
                              expHiLim = REFLECTED_HI_LIM_HS;
                           }
                           else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
                           {
                              expval   = REFLECTED_EXPECT_FX2;
                              expLoLim = REFLECTED_LO_LIM_FX2;
                              expHiLim = REFLECTED_HI_LIM_FX2;
                           }
                           else
                           {
                              expLoLim = expval - 5e-9;
                              expHiLim = expval + 3e-9;
                           }
                        }
                     }

                     DLOG->SetParameters(expval, expLoLim, expHiLim);  //May need to revise these later

                     if (!DLOG->TestFloat(channel, "LB Length Measurement - Reflected Edge", lb_search_result[dcl_condition][channel], "LB Length  - Reflected Edge Search"))
                     {
                        FailBucket(channel, TRUE);
                        CalValid(channel, FALSE);
                        retval = RETURN_FAIL;
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in LB Length Measurement - Reflected Edge - measurement out of range");
                     }
                     else
                        DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Loadboad Length Measurement - Reflected Edge");
                  }

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- After Secondary Reflected Edge Time_Search");

                  if (FailBucket(channel))
                      continue;
               }  //Reflected edge
               else
               {
                  //
                  // Incident edge
                  //
                  //Test ID info
                  //  Incident edge value
                  //    xx00yxxxxx
                  //  where 'y' = card type
                  //
                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- Before Incident Edge Time_Search");

                  tr_write_float(PECVH, ~channel, 0.375, 0);  //Make length measurement at 12.5% of the rising edge.  -mpb- 10/15/98
                  EVt_delay(1e-3, NULL, __FILE__, __LINE__);

                  lb_search_result[dcl_condition][channel] = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                                               T_50, 1e-9,
                                                                               FALSE, &sstatus);
                  if (sstatus)
                  {
                     printf ("Dut Length Channel %d, time search failed\n", channel);
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     DLOG->SetPinFail(channel);
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in LB Length Measurement - Incident Edge - time search failed");
                  }
                  else
                  {
                     // Check value of incident edge measurement
                     if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
                        DLOG->SetParameters(T_25, T_25 - 7e-9, T_25 + 8e-9);  //__HACK__ Add extra +3nS for PEC_HS for now.
                     else
                        DLOG->SetParameters(T_25, T_25 - 7e-9, T_25 + 5e-9);
                     if (!DLOG->TestFloat(channel, "LB Length Measurement - Incident Edge", lb_search_result[dcl_condition][channel], "LB Length - Incident Edge Search"))
                     {
                        FailBucket(channel, TRUE);
                        CalValid(channel, FALSE);
                        retval = RETURN_FAIL;
                        DLOG->HaltOnError("Timing Calibration -- Halt On Error in LB Length Measurement - Incident Edge - measurement out of range");
                     }
                     else
                        DLOG->HaltOnTest("Timing Calibration -- Halt On Test in LB Length Measurement - Incident Edge");
                  }

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- After Incident Edge Time_Search");
               }  // Incident edge
            }  //if diagUseHW

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- After Time_Search");

/***********************************************************************************************/

            //Run shmoo plot if BIT_7 is set
            if ((TR_DEBUG(TIMING_CAL, BIT_7, FALSE)) && (!dcl_condition))
            {
               if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
                  //Allow more of a window for focus cal
                  RunShmooPlot(channel, TGR2,
                               25, -100e-3, 3.5,
                               50, 12e-9, 30e-9,
                               EVc_LBLENGTH_TDR, EVc_USE_CVH);
               else
                  RunShmooPlot(channel, TGR2,
                               50, -100e-3, 3.5,
                               100, lb_search_result[dcl_condition][channel] - 2e-9, lb_search_result[dcl_condition][channel] + 10e-9,
                               EVc_LBLENGTH_TDR, EVc_USE_CVH);
            }

/***********************************************************************************************/

            //Run capacitence check if BIT_8 is set
            if ((TR_DEBUG(TIMING_CAL, BIT_8, FALSE)) && (dcl_condition))
            {
               tr_float_t time1, time2, delta_t, c_value;
               const tr_float_t i_value = 1.0e-3;
               const tr_float_t vmeas_1 = 1.0;
               const tr_float_t vmeas_2 = 2.0;
               const tr_float_t delta_v = vmeas_2 - vmeas_1;

               tr_disconnect(temp_pin, (ev_RTLS_relays)DCL_RELAY, 100e-6);
               tr_levels(temp_pin, 0, 1.0, -1.0, -1.0, -i_value, 0, i_value, 0, 3.0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
               EVt_delay(5e-3, NULL, __FILE__, __LINE__);
               if (TesterType() == EVX_VX6)
                  pin_mode(temp_pin, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
               {
                  LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                             T_25, T1_OFF,
                               -1, T2_ON_LOW,
                             T_50, T3_ON,
                             T_IO, T1_NOA,
                             T_IO, T4_NOA,
                             T_IO, T2_ES2_HIGH,  //SEARCH marker
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
                  LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                             T_25, T1_OFF,
                             T_75, T2_ON_LOW,
                             T_50, T3_ON,
                             T_IO, T4_NOA,
                             T_IO, T1_NOA,
                             T_IO, T2_ES2_HIGH,
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
               }
               else
               {
                  LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                             T_25, T1_OFF,
                             T_IO, T2_NOA,
                               -1, T3_ON_LOW,
                             T_50, T4_ON,
                             T_IO, T1_NOA,
                             T_IO, T2_ES2_HIGH,  //SEARCH marker
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
                  LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                             T_25, T1_OFF,
                             T_IO, T2_NOA,
                             T_75, T3_ON_LOW,
                             T_50, T4_ON,
                             T_IO, T1_NOA,
                             T_IO, T2_ES2_HIGH,
                             T_IO, T3_NOA,
                             T_IO, T4_NOA);
               }

               tr_write_float(PECVH, ~channel, 1.0, 0);  //First measure point is at 1V
               EVt_delay(1e-3, NULL, __FILE__, __LINE__);

               time1 = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                         48.0e-9, 16.0e-9,
                                         FALSE, &sstatus);

               if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                  EV_BreakPoint("Capacitance measurement -- after time search #1");

               tr_write_float(PECVH, ~channel, 2.0, 0);  //Second measure point is at 2V
               EVt_delay(1e-3, NULL, __FILE__, __LINE__);

               time2 = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                         48.0e-9, 16.0e-9,
                                         FALSE, &sstatus);

               if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                  EV_BreakPoint("Capacitance measurement -- after time search #2");

               delta_t = time2 - time1;
               c_value = (delta_t * i_value) /delta_v;

               DLOG->DLOGflt.printf("Channel %4d  Capacitance = %8.4fpF,  Time 1 = %7.3fnS,  Time 2 = %7.3fnS\n",
                                    channel, c_value * 1e12, time1 * 1e9, time2 * 1e9);
               DLOG->DLOGflt.printf("               Delta_T = %7.3fnS,  Delta_V = %6.3fV, Current = %6.3fmA\n",
                                    delta_t * 1e9, delta_v, i_value * 1e3);
               if (data.file)
                  fprintf(data.file, "%4d  %8.4f\n", channel, c_value * 1e12);
            }

/***********************************************************************************************/

            //Run measurement repeatability
            if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
            {
               if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
               {
                  if (dcl_condition)
                  {
                     sprintf(name, "lb_rflrpt_CH%04d.xyp", channel);

                     if (rpt.fileopen(name, -1, "wb"))
                     {
                        fprintf(rpt.file, "plot_title Channel %d Loadboard Measurement Search Repeatability -- Reflected Edge\n", channel);
                        fprintf(rpt.file, "x_title Search Number\n");
                        fprintf(rpt.file, "y_title Search Result\n");
                        fprintf(rpt.file, "y_unit nS\n");
                        fprintf(rpt.file, "lines\n");
                        fprintf(rpt.file, "number_sets 1\n");
                     }
                  }
                  else
                  {
                     sprintf(name, "lb_inirpt_CH%04d.xyp", channel);

                     if (rpt.fileopen(name, -1, "wb"))
                     {
                        fprintf(rpt.file, "plot_title Channel %d Loadboard Measurement Search Repeatability -- Incident Edge\n", channel);
                        fprintf(rpt.file, "x_title Search Number\n");
                        fprintf(rpt.file, "y_title Search Result\n");
                        fprintf(rpt.file, "y_unit nS\n");
                        fprintf(rpt.file, "lines\n");
                        fprintf(rpt.file, "number_sets 1\n");
                     }
                  }
               }

               // __DEBUG__
               double temp_val = 0;
               int32 num_search_fails = 0;
               int32 oo_range_fails = 0;

               DLOG->DLOGflt.printf("  Begin LB length search ");

               if (dcl_condition)
                  DLOG->DLOGflt.printf("(reflected edge) ");
               else
                  DLOG->DLOGflt.printf("(incident edge) ");

               DLOG->DLOGflt.printf("repeat test for channel %4d.\n", channel);

               for (srchcnt = 0; srchcnt < repeat_max; srchcnt++)  //Get average of all searches
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                  if (TesterType() == EVX_VX6)
                     pin_mode(temp_pin, EV_DRIVER_NC, EV_STROBE_STATE, PM_NC, __FILE__, __LINE__, FALSE );

                  if (dcl_condition) // Reflected edge.
                     temp_val = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                  T_50, T_25 - 2e-9,
                                                  FALSE, &sstatus);
                  else  // Incident edge.
                     temp_val = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                  T_50, T_25 - 2e-9,
                                                  FALSE, &sstatus);
                  // __DEBUG__
                  if (sstatus ||
                      ((temp_val < (lb_search_result[dcl_condition][channel] - 1e-9)) ||
                       (temp_val > (lb_search_result[dcl_condition][channel] + 1e-9))))
                  {
                     printf("Mesaurement #%d is out of range at %10.7fnS\n", srchcnt, temp_val * 1e9);
                     if (sstatus)
                        num_search_fails++;
                     else
                        oo_range_fails++;
                     search_vals[srchcnt] =  search_vals[0];
                  }
                  else
                     search_vals[srchcnt] =  temp_val;

                 // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                  {
                     if (dcl_condition)
                        DLOG->DLOGflt.dlog_printf("    Reflected edge measurement #%4d = %10.7fnS\n", srchcnt, search_vals[srchcnt] * 1e9);
                     else
                        DLOG->DLOGflt.dlog_printf("    Incident edge measurement #%4d = %10.7fnS\n", srchcnt, search_vals[srchcnt] * 1e9);
                  }

                  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                     EV_BreakPoint("LB_Offset -- Repeatability");
               }

               ProcessRepeatInfo(&search_vals[0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search);

               if (rpt.file)
               {
                  if (dcl_condition)  //reflected edge
                     fprintf(rpt.file, "data CH%04d_Reflected\n", channel);
                  else
                     fprintf(rpt.file, "data CH%04d_Incident\n", channel);

                  for (srchcnt = 0; srchcnt < repeat_max; srchcnt++) //Save all searches to the file
                  {
                     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                     fprintf(rpt.file, " %4d  %10.7fnS\n", srchcnt, search_vals[srchcnt] * 1e9);
                  }
               }

               // __DEBUG__
               if ((num_search_fails != 0) || (oo_range_fails != 0))
               {
                  printf("There were ");
                  if (num_search_fails != 0)
                  {
                     printf("%d search failures ", num_search_fails);
                     if (oo_range_fails != 0)
                        printf(" and ");
                  }
                  if (oo_range_fails != 0)
                     printf("%d out-of-range failures", oo_range_fails);
                  printf("\n");
               }

               if (dcl_condition)
                  DLOG->DLOGflt.printf("Channel %4d, LB Measurements, Reflected Edge,  min_search = %10.6fnS, max_search = %10.6fnS\n",
                                       channel, min_search * 1e9, max_search * 1e9);
               else
                  DLOG->DLOGflt.printf("Channel %4d, LB Measurements, Incident Edge, min_search = %10.6fnS, max_search = %10.6fnS\n",
                                       channel, min_search * 1e9, max_search * 1e9);

               DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                      fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e12);

               if ((TR_DEBUG(TIMING_CAL, BIT_31, FALSE)) && diagUseHW())
                  rpt.fileclose();
            }  //if BIT_9

/***********************************************************************************************/

            if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
            {
               LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);
               LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                          T_IO, T1_ON_LOW,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA,
                          T_IO, T1_NOA,
                          T_IO, T2_NOA,
                          T_IO, T3_NOA,
                          T_IO, T4_NOA);

               tr_write_float (PECVH, ~channel, -1.0, 0);
            }
         }  //if pins_to_cal

         tr_write_int(FAFMTMD, temp_pin, FORCE_ON_LO, 0);  //For pin back to inactive state.
      }  //Pin Loop
   }  //for dcl_condition

//====================================
//End measurement section
//====================================

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
         tr_write_int(PERLY, CalPins, 0x2, 0);
      else
         tr_write_int(PERLY, CompositePins, 0x2, 0);
   }

//====================================
//Process measurements
//====================================
   ofstream dutLengthFile;
   if (useDutLengthFile)
   {
      dutLengthFile.open(dutLengthFilePath); // cache DUT lengths in a file so we don't have to take these measurements again
      if (dutLengthFile.good())
      {
         char tb[32];
         time_t currentTime;
         time (&currentTime);
         if ((CalType() != EVf_FixtureCal) ||
             ((CalType() == EVf_FixtureCal) && (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))))
            DLOG->DLOGflt.printf("Saving DUT length measurements to: %s\n", dutLengthFileName); 
         dutLengthFile << "/*------------------------------------------------------------------*/" << endl;
         dutLengthFile << "/* Fusion FOCUS CAL DUT Board Lengths                               */" << endl;
         dutLengthFile << "/*------------------------------------------------------------------*/" << endl;
         dutLengthFile << "/*****  File name: " << dutLengthFileName << endl;
         dutLengthFile << "/*------------------------------------------------------------------*/" << endl;
         dutLengthFile << "/*****  BuildId: " <<  EV_NS(ev_GetBuildId()) << endl;
         dutLengthFile << "/*------------------------------------------------------------------*/" << endl;
         dutLengthFile << "/*" << endl;
         dutLengthFile << "/*             Created:" << endl;
         dutLengthFile << "/*              " << EV_NS(ctime_r(&currentTime, tb));
         dutLengthFile << "/*" << endl;
         dutLengthFile << "/*------------------------------------------------------------------*/" << endl;
         dutLengthFile << endl;
         dutLengthFile << "File Revision 1.0" << endl;
         dutLengthFile << "System Cal timestamp: " << filetime << endl;
         dutLengthFile << endl;
      }
   }

   //
   // Datalog final length values
   //
   //Test ID info
   //  Final length value
   //    xx50xxxxxx to xx65xxxxxx  for PECFX
   //    xx50xxxxxx                for all others
   //
   int32 FINAL_LENGTH_TEST_ID_BASE = 5000000;
   int32 FINAL_LENGTH_TEST_ID_INC  =  100000;

   //Minimum and maximum one-way length from the DCL node to the DUT board interface
   double EVc_MIN_DCL_POGO_LENGTH = 1.2e-9;
   double EVc_MIN_DCL_POGO_LENGTH_HS = 4.0e-9;
   double EVc_MIN_DCL_POGO_LENGTH_FX2 = 2.6e-9;

   double EVc_MAX_DCL_POGO_LENGTH = 3.5e-9;
   double EVc_MAX_DCL_POGO_LENGTH_HS = 5.5e-9;
   double EVc_MAX_DCL_POGO_LENGTH_FX2 = 3.8e-9;

   double EVc_MIN_DCL_POGO_LENGTH_FCAL = 1.2e-9;
   double EVc_MAX_DCL_POGO_LENGTH_FCAL = 12.0e-9;

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (PinToCal(channel) && (!FailBucket(channel)))
      {
         if (((channel % 2) != 0) && MuxPin(channel - 1))  //No need to display mux pins as they aren't run above.
            continue;

         //Set default test ID
         DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + FINAL_LENGTH_TEST_ID_BASE);

         if (!diagUseHW())
         {
            //Set up simulated length value in results array
            DLOG->DLOGflt.pass(channel);  //Update summary with pass

            if (!use_user_offset[channel] && !load_from_file[channel])
               StuffData(channel, 1e-9 + (channel * 1e-12));

          //  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            {
               if (!use_user_offset[channel] && !load_from_file[channel])
                  DLOG->DLOGflt.dlog_printf("  channel %4d -  LB Length Measurement (Simulated) = %7.3fns \n", channel, GetData(channel) * 1.0e+9);
               else if (use_user_offset[channel])
                  DLOG->DLOGflt.dlog_printf("  channel %4d -  LB Length Measurement (From LB) = %7.3fns \n", channel, GetData(channel) * 1.0e+9);
               else if (load_from_file[channel])
                  DLOG->DLOGflt.dlog_printf("  channel %4d -  LB Length Measurement (From File) = %7.3fns \n", channel, GetData(channel) * 1.0e+9);
            }

            //Stuff focus cal data structure with DCL->DUT length
            if (tcal_Data != NULL)
               tcal_Data->StuffData(EVc_DUT_FocusLength, channel, GetData(channel));
         }  //if simulate
         else
         {
            if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
            {
               DLOG->SetParameters(EVc_MIN_DCL_POGO_LENGTH_FCAL + ((EVc_MAX_DCL_POGO_LENGTH_FCAL - EVc_MIN_DCL_POGO_LENGTH_FCAL) / 2),
                                   EVc_MIN_DCL_POGO_LENGTH_FCAL,
                                   EVc_MAX_DCL_POGO_LENGTH_FCAL);

               //If we have a measured pin then datalog it
               if (!use_user_offset[channel] && !load_from_file[channel])
               {
                  //NOTE: This point in the code should not be reached on HV pins but
                  //let's protect against it anywayz.
                  if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
                     continue;

                  //Stuff data array with the measured one-way length
                  // (reflected_search - incedent_search) / 2
                  StuffData(channel, (lb_search_result[1][channel] - lb_search_result[0][channel]) / 2);

                  //Stuff focus cal data structure with DCL->DUT length
                  if (tcal_Data != NULL)
                     tcal_Data->StuffData(EVc_DUT_FocusLength, channel, GetData(channel));

                  if (!DLOG->TestFloat(channel, "LB Length Measurement - Measured Length", GetData(channel), "LB Length - Measured Length"))
                  {
                     StuffData(channel, 0);  //Set length to 0
                     FailBucket(channel, TRUE);
                     CalValid(channel, FALSE);
                     retval = RETURN_FAIL;
                     DLOG->HaltOnError("Timing Calibration -- Halt On Error in Loadboad Offset Measurement -- Length Value Out Of Range");
                  }
               }

               DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Loadboad Offset Measurement");
            }  //if EVf_FocusCal or EVf_FixtureCal
            else
            {
               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               {
                  StuffData(channel, LB_length_values_FX[channel % 128]);  //Stuff PECHV length with fudgie
                  continue;
               }
               else
                  StuffData(channel, (lb_search_result[1][channel] - lb_search_result[0][channel]) / 2);

               double min_length = EVc_MIN_DCL_POGO_LENGTH;
               double max_length = EVc_MAX_DCL_POGO_LENGTH;
               switch (ev_ts->UserConfig.FX_BoardChan_Map[channel])
               {
                  case EVb_PECHS:
                     min_length = EVc_MIN_DCL_POGO_LENGTH_HS;
                     max_length = EVc_MAX_DCL_POGO_LENGTH_HS;
                  break;
                  case EVb_PECFX2:
                     min_length = EVc_MIN_DCL_POGO_LENGTH_FX2;
                     max_length = EVc_MAX_DCL_POGO_LENGTH_FX2;
                  break;
                  default:
                     int32 modChan = channel % 16;
                     min_length = LB_length_values_FX[modChan] - 1.0e-9;
                     max_length = LB_length_values_FX[modChan] + 1.0e-9;
                     //Update test ID on mod 16 basis
                     DLOG->DLOGflt.setTestID(test_id_save + GetTestID_Off(channel) + FINAL_LENGTH_TEST_ID_BASE + (modChan * FINAL_LENGTH_TEST_ID_INC));
                  break;
               }

               if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                  max_length += 4e-9;

               DLOG->SetParameters(min_length + ((max_length - min_length) / 2),
                                   min_length,
                                   max_length);

               if (!DLOG->TestFloat(channel, "LB Length Measurement - Measured Length", GetData(channel), "LB Length - Measured Length"))
               {
                  StuffData(channel, 0);  //Set length to 0
                  FailBucket(channel, TRUE);
                  CalValid(channel, FALSE);
                  retval = RETURN_FAIL;
                  DLOG->HaltOnError("Timing Calibration -- Halt On Error in Loadboad Offset Measurement -- Length Value Out Of Range");
               }
               else
                  DLOG->HaltOnTest("Timing Calibration -- Halt On Test in Loadboad Offset Measurement");
            }  //if !EVf_FocusCal
         }  //if diagUseHW()

         //===============================================
         // store data in cache file, so we don't have to retake these measurements
         if (((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
             && useDutLengthFile && !use_user_offset[channel])
            if (dutLengthFile.good())
            {
               dutLengthFile << channel << " " << GetData(channel) << endl;
            }
      }  //if pins_to_cal
   }  //Pin Loop

   if (useDutLengthFile)
      dutLengthFile.close();

#if __IMPLEMENT_THIS_LATER__
   FindMaxLB_Length();
#endif

   DLOG->DLOGflt.setAttributeColumnWidth(20);

   return(retval);
}  //EVc_LB_LengthClass::Execute()

