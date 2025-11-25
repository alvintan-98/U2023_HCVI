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
// Module: VX6_timecal_Slew.hxx
// Created: February 11, 2005
// Description:
//             Include file for EVc_SlewCalClass class.
//
// History:
//            050211  -mpb- Created from VX6 file.
//            070420  -mpb-  SPR 113468 - Update for PECHV rise/fall.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_SLEW_HXX)
#define TIMECAL_SLEW_HXX

#if !defined(TIMCAL_HXX)
#include <timecal.hxx>
#include "include/etic/EVe_Levels.hxx"
#include "include/etic/EVe_PinMode.hxx"
#endif

#if !defined(VFILE_HXX)
#endif


class EVc_SlewCalClass : public EVc_TimeCal
{
   private:

      double dvl_Val;
      double dvh_Val;
      double First_Measure_Point; 
      double Second_Measure_Point;
      double factor_12_5;  //12.5% of whole voltage swing or 25% of rising incident
      double factor_25;  //25% of whole voltage swing
      double factor_50;  //50% of whole voltage swing
      double factor_75;      //75% of whole voltage swing
      double factor_87_5;    //87.5% of whole voltage swing or 75% of falling incident
      double cal_PT_25_Incident_Rise;
      double cal_PT_75_Incident_Rise;
      double cal_PT_25_Incident_Fall;
      double cal_PT_75_Incident_Fall;
      double cal_PT_25_Reflected_Rise;
      double cal_PT_75_Reflected_Rise;
      double cal_PT_25_Reflected_Fall;
      double cal_PT_75_Reflected_Fall;
      double cal_PT_25;
      double cal_PT_75;
      double edge_VSwing;  //The voltage delta of the whole edge we're looking at
      double rise_meas_pt_1;
      double rise_meas_pt_2;
      double fall_meas_pt_1;
      double fall_meas_pt_2;
      double rf_VSwing;  //The voltage delta between out two measure points

      double slew_Period ;
      double slew_T_IO;
      double slew_T_25;
      double slew_T_50;
      double slew_T_75;

      double Max_RF_Error;
      double min_rf;
      double max_rf;

      boolean Measure_Whole_Edge;
      boolean chan_OK[PINS_PER_TPA];

      double search_vals[EVc_MaxSearchRpt];  //used to hold repeatability data

      enum EVc_RiseFall
      {
         EVc_NoData = -1,
         EVc_Rise = 0,
         EVc_Fall = 1
      };

      int32 min_rf_chan;
      int32 max_rf_chan;
      int32 test_id_save;
      EVc_RiseFall  min_rf_type;
      EVc_RiseFall  max_rf_type;

      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.
//       dcv_PinFilter PinFilter;

      int32 rf_caldat[PINS_PER_TPA];

      double GetRF_Offset(int32 inchan, double comp_v1, double comp_v2, double *rise, double *fall, boolean *chan_stat);
      void RF_Char(int32 inchan);

      boolean Find_RF_Match(EV_Pgid &inPins, EVc_RiseFall rf);
      boolean Find_Initial_RF(EV_Pgid &inPins, int32 inVal);
      void Tweak_PecHV_RF(int32 inchan, int32 twkval, EVc_RiseFall rf);

   public:
      int32 GetData(int32 tchan) { return(rf_caldat[tchan]); }

      boolean Execute();

      EVc_SlewCalClass(EVc_PinAttrs &pin_attrs,
                       EVc_TCalPrims &tcal_prims,
                       CalDLOG *dlog);

};

#endif
