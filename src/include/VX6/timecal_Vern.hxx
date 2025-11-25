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
// Module: VX6_timecal_Vern.hxx
// Created: February 11, 2005
// Description:
//          VX6 vernier calibration class.
//
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_VERN_HXX)
#define TIMECAL_VERN_HXX

#if !defined(TIMECAL_HXX)
#include <timecal.hxx>
#endif

class EVc_VernCalClass : public EVc_TimeCal
{
   public:
      enum VCO_Types
      {
         VCO_Pin,
         VCO_PinAll,
         VCO_CT
      };
   private:
      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      double Marker_error;

      int32 Current_PEC_SN(int32 brdnum);
      int32 File_PEC_SN(int32 brdnum);

      boolean Measure_Marker_Linearity(EV_Pgid temp_pin, int32 dacnum);
      void LoadVernTiming(EV_Pgid temp_pin, int32 dac_number);

    public:
      int32 CalVCO(int32 vcotype, int32 inchan);
      int32 GetVCO_Info(int32 vcotype, int32 inchan);
      int FindSweetSpot(int32 nomBP, int32 maxBP);
    private:

      boolean CalVern();

      char *MkrName(int inmkr);

      //Per chip values
      int vco_ct[EVc_MAX_GROUPS];    //Reg 64 Bits 0 - 4 for CT PATI
      int vco[PINS_PER_TPA / 4];     //Reg 64 Bits 0 - 4 for Channel PATI

      void StuffVCO_Dat(int32 vcotype, int32 inchan, int32 inval);
      int32 GetVCO_Dat(int32 vcotype, int32 inchan);

   public:
      int32 GetData(EVc_TCalIntData datatype, int32 tchan);

/****************************************
*    EVc_VernCalClass :: Execute()
*    
*    Runs Vernier Calibration for all markers.
****************************************/
      boolean Execute();

      EVc_VernCalClass(EVc_PinAttrs &pin_attrs,
                       EVc_TCalPrims &tcal_prims,
                       CalDLOG *dlog);

      ~EVc_VernCalClass();

};  //End of EVc_VernCalClass

#endif

