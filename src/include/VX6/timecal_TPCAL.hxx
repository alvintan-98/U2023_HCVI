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
// Module: timecal_TPCAL.cxx
// Created: February 11, 2005
// Description:
//             Code to deal with the setup of the LBTP.
//
// History:
//           050211  -mpb- Created from VX6 file.
//           060918  -mpb- SPR 110099 - Add MX20C TPTCal board type.
//           071126  -mpb- SPR 117579 - Add new arg to EVc_SetFXTPCAL2Relays function.
//
///////////////////////////////////////////////////////////////////////////////////
#if !defined(TIMECAL_TPCAL_HXX)
#define TIMECAL_TPCAL_HXX

#if !defined(TIMECAL_HXX)
#include <timecal.hxx>
#endif

#if !defined(TIMECALDEFS_HXX)
#endif

#define CBIT_TPCAL 7440
#define SER_TPCAL 7483
#define JTPCAL 3067
#define FXTPCAL 295
#define FXTPCAL2 1017
#define FXTPCAL3 1071
#define MX20CTPCAL 1058

class EVc_TPTCalClass : public EVc_TimeCal
{
   private:
      int32 errval, *errptr;
 //     int32 _tpcal_lb_pn;       // S/N of the LBTP
      int32 _pins_per_TP;       // How many pins per TP group?
      boolean _relay_lb_found;  // Was a new LBTP found?
      void *TCalData;  //To be used for a pointer to the TCalDataClass

      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      double T_45;  // Approx. 45% period
      double T_55;  // Approx. 55% period
      double DriverVariance[PINS_PER_TPA]; // Calibration factors to align the TP pulse
      double PreAdjustRise[PINS_PER_TPA];   // 
      double PreAdjustFall[PINS_PER_TPA];   // 
      double PostAdjustRise[PINS_PER_TPA];  // 
      double PostAdjustFall[PINS_PER_TPA];  // 

   public:
      int32 _tpcal_lb_pn;       // S/N of the LBTP
      int32 GetData(EVc_TCalIntData datatype);

      tr_float_t GetData(EVc_TCalFltData datatype, int32 tchan);
      void StuffData(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval);
      void SetTCalDataPtr(void *data_ptr);  //{ TCalData = data_ptr; }

/****************************************
*    TimeCal::EVc_LoadBoard_Type()
*    
*    Returns the type of loadboard installed
*****************************************/
      int32 EVc_LoadBoard_Type() { return _tpcal_lb_pn;};

/****************************************
*    TimeCal::LBTP_Reset()
*    
*****************************************/
      void EVc_LBTP_Reset();

/****************************************
*    TimeCal ::  SetupShortedLB ()
*    
*    Used to set up a shorted transmission line
*    between all (pingroup) through the DCL
*    path, to a presumed-installed LBTP <<IPB>>
****************************************/
//      void SetupShortedLB (EV_Pgid pin_group);
      void EVc_SetupShortedLB ();
      
/****************************************
*    TimeCal :: SetupCompositePulse()
*    Tee-Pee TCal setup routine: Sets up all shorted drivers to form a composite
*    reference pulse for the pin of interest to align its strobe to. <<IPB>>
****************************************/
     void EVc_SetupCompositePulse();


/****************************************
*    TimeCal :: LoadCompositeTiming()
*    
*    Load timing for composite pulse
****************************************/
      void EVc_LoadCompositeTiming(int32 compmkr = EVc_CT1, int32 channel = -1, boolean use_float = FALSE);  //, int32 slope = rising);

/****************************************
*    TimeCal :: SetTepeeComp()
*    
*    Performs setups for CompAlign during TPTCAL
****************************************/
      void EVc_SetTepeeComp(EV_Pgid  temp_pin, int32 calmkr, int32 caltype, boolean muxmd = FALSE);

/****************************************
*    TimeCal :: EVc_LoadGroupOffset()
*    
*    Load timing for group offset calibration
****************************************/
     void EVc_LoadGroupOffset(int32 timeset, int32 group, double offset);

/****************************************
*    TimeCal :: EVc_SetFXTPCAL2Relays()
*    
*    Configure relays on the FXTPCAL2 board for group offset calibration.
****************************************/
      void EVc_SetFXTPCAL2Relays (int group, boolean disconnect = FALSE);
      

/****************************************
*    TimeCal :: CheckTPContinuity()
*    
*    Check all pins continuity to the LBTP
****************************************/
//boolean CheckTPContinuity(EV_Pgid checkpins);
      boolean EVc_CheckTPContinuity();

      void EVc_DisconnectCompositePins();

      void EVc_SetupCompositePulseSlope(boolean InvertIt = FALSE);

      boolean MeasureTP_Length();

      //Characterzation functions
      void EVc_MeasureRiseFall(int pre_post);
      bool EVc_MeasureDriveAlign();

      EVc_TPTCalClass(EVc_PinAttrs &pin_attrs,
                      EVc_TCalPrims &tcal_prims,
                      CalDLOG *dlog);

};  //End of EVc_TPCalClass

#endif
