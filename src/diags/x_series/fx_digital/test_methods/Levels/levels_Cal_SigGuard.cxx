////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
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
// Module:  levels_CkVrf.cxx
//
// Purpose: External functions for levels checker/verification.
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_funcs.hxx>
#include "diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

//***************************************************************************************
//// ***************************************************************************************************////
//// ********************              Transmission Clamps                       ***********************////
//// ***************************************************************************************************////
tm_rslt SignalGuardCal(Opt_struct &Opt)
{
//    struct TResult_struct
//    {
//       tm_rslt tch;
//       tm_rslt tcl;
//    };

//    struct TResult_struct pin_result[3][MAX_TESTER_PINS_ARRAYSIZE];   
   EVc_SearchResults pin_result;

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid      pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
//   char bdname[16];
//   char testattr[64];
   int pin_index = 0;
//   int thloop = ev_ts->UserConfig.test_head;
   int loop = 0;   
   int looplimit;
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
//   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float step = 1.0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float addGain = 1.0;
   float gainFactor = 0.0;
   float TCHpt[2] = { Opt.tch_high_pt, Opt.tch_low_pt};
   float TCLpt[2] = { Opt.tcl_high_pt, Opt.tcl_low_pt};
//   float PMU_MeasDelay = 10e-3;
   float dac_offset = 0.0;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt   Logger;
   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);   
//   tb_test_pins = test_pins;
   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
//       test_pins = PEC_Config->GetValidPins();
//       tb_test_pins = PEC_Config->GetValidPins();
//      sprintf(bdname, "PECFX");
      dac_offset = 2.5;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
//       test_pins = PEC_Config->GetValidPinsHV();
//       tb_test_pins = PEC_Config->GetValidPinsHV();
//      sprintf(bdname, "PECHV");
      dac_offset = 2.0;
      write_int(PEISRCTRMC, test_pins, 0xF300);  //set PGL currents used for clamps
      write_int(PEISNKTRMC, test_pins, 0xF300);  //set PGL currents used for clamps
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
//       test_pins = PEC_Config->GetValidPinsHS();
//       tb_test_pins = PEC_Config->GetValidPinsHS();
//      sprintf(bdname, "PECHS");
      dac_offset = 2.5;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
//       test_pins = PEC_Config->GetValidPinsHD();
//       tb_test_pins = PEC_Config->GetValidPinsHD();
//      sprintf(bdname, "PECHD");
      dac_offset = 2.5;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if ( test_pins.NumPins() > 0 )
   {
      diag_levels(test_pins, 0.0, 3.0, 1.0, 2.0, TR_NO_FLOAT, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);
      write_int(DCLCR, test_pins, 0x8000000); //enable clamps

      InitCalData(EVc_SigGuard_Cal, Opt, pin_result);

      //****************************
      ////  TCH CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();

      sprintf(datastr, "Calibrate PEC TCH");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += calLoopInc;
      Logger.setTestID(testID);

      looplimit = 2;

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      write_int(PETCL, test_pins, Tcl_MIN);

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

      //__HACK__HACK__HACK__  This should be taken care of by the cal
      //file loader if the board S/Ns don't match

      if (Opt.resetCalFactors)
      {
	 write_float(PETCHGN, test_pins, 1.0);
	 write_float(PETCLGN, test_pins, 1.0);
	 write_float(PETCHOF, test_pins, 0.0);
	 write_float(PETCLOF, test_pins, 0.0);     
      }

      //loop through all cal points
      for ( loop = 0; loop < looplimit; loop++ )
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;

         sprintf(datastr, "TCH @ %5.2fV",  TCHpt[loop]);
         Logger.setTarget( TCHpt[loop]);
         Logger.setUpper( TCHpt[loop] + GetClampAcc( TCHpt[loop], Opt.guardband, Opt.boardType, Calibration) );
         Logger.setLower( TCHpt[loop] - GetClampAcc( TCHpt[loop], Opt.guardband, Opt.boardType, Calibration) );

         diag_levels(test_pins, -1.0, 0.0, -0.75, -0.25, TR_NO_FLOAT,
		     5.0e-3, 10.0e-3, -5.0e-3, -10.0e-3,
		     -0.5, TR_NO_FLOAT, TCHpt[loop], TR_NO_FLOAT);
//          diag_levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
//                 TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
//                 TR_NO_FLOAT, TR_NO_FLOAT, TCHpt[loop], TR_NO_FLOAT);


         //If using the PPMU take the measurements here, otherwise the pins are
         //measured in the loop below
         if (!Opt.useSerialMeas)
         {
            //Connect PPMU, measure all pins, remove PPMU
            current_ppmu(test_pins, 1.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 10e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            test_voltage_ppmu(test_pins,
                              min_limit,
                              max_limit,
                              10.0,
                              numPpmuAvgs,
                              200.0e-3,
                              RSEQ,
                              EV_DONT_CARE,
                              ppmu_meas.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);
            current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
         }

         //Loop through all pins.  If using PPMU just check the measurements, otherwise
         //Use the specified measuring device.
         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index;
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;

            //NOTE: If you use the 'connect_pins' on PECHV cards the DCL and ATTEN BYPASS relays get
            //closed as well.  The bypass relay being closed seems to clamp the output voltage to at
            //0V for some reason, i.e. you can't go lower than 0V.
            if (Opt.useSerialMeas)
            {
            	connect_pins(pin, DCL, 0.005);
            }

            if (EVt_CONNECTED_TO_TESTER == FALSE)
               value[loop][pinTC] = TCHpt[loop];
            else
            {
               if (Opt.useSerialMeas)
               {
                  if (Opt.boardType == Pec_HV)
                  {
                     current_pmu(pin, 0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );

                     switch(Opt.measInstr)
                     {
                        case MeasUsingPMU:
			   value[loop][pinTC] = measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);//MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
			   break;
                        case MeasUsingDmm:
                        value[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                        break;
                     }
                  }
                  else
                  {
                     current_pmu(pin, 0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
                     value[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                  }

                  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, __FILE__, __LINE__, FALSE);
               }
               else
                  value[loop][pinTC] =  ppmu_meas[pin_index];
            }

            if ( !Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) )
            {
               Tst_result  = FAIL;
               pin_result[loop][pinTC].tch = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].tch, "TCH Test Breakpoint");

            if (Opt.useSerialMeas)
            {
            	disconnect_pins(pin, DCL, 0.001);
            }
         }//end for(pin_index)

         Logger.incrementTestID(testPointInc);
      }

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

//      if ( Opt.Enable_Plot )
//         results->GeneratePlotFiles();

      //// Calculate TCH calibration factors        
      gainFactor = 0.0;
//      sprintf(datastr, "%s TCH Gainfactor Check", EV_NS(bdname));
      sprintf(datastr, "TCH Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget(NOMGAIN);
      Logger.setUpper(GetMaxGain(Opt.boardType));
      Logger.setLower(GetMinGain(Opt.boardType));
      Logger.setUnit("");

      int num_offsets;
      double offset_tot; //, gainCheck;
      //if (Opt.calLoopNum = 1)
      {
         num_offsets = 0;
         offset_tot = 0.0;
      }

      //Process all pin measurements
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ((pin_result[LOW][pinTC].tch == PASS) && (pin_result[HIGH][pinTC].tch == PASS))
         {
            tst_rslt = PASS;
//             if (Opt.boardType == Pec_HV)
//                gainFactor = (value[LOW][pinTC] - value[HIGH][pinTC])/(TCHpt[LOW] - TCHpt[HIGH]);
//             else
               gainFactor = (TCHpt[LOW] - TCHpt[HIGH])/(value[LOW][pinTC] - value[HIGH][pinTC]);

//             gainCheck = (Opt.boardType == Pec_HV) ? 1/gainFactor : gainFactor;
            //check for valid gainfactor (0.7 to 1.1)
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].tch.gain = Opt.OldCalptr[pinTC].tch.gain; 
               Opt.CResultsptr[pinTC].tch.offset = Opt.OldCalptr[pinTC].tch.offset;
            }
            else
            {
               if (Tst_result != FAIL)  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offFactor = 0.0;
                  switch(Opt.boardType)
                  {
                     case Pec_HV:
			Opt.CResultsptr[pinTC].tch.gain = gainFactor;
//		     Opt.CResultsptr[pinTC].tch.gain = 1/gainFactor;
//                      offFactor = (value[LOW][pinTC] - Vmid) - (gainFactor * (TCHpt[LOW] - Vmid));
//                      Opt.CResultsptr[pinTC].tch.offset = -1 * (offFactor / gainFactor);
//                      Opt.CResultsptr[pinTC].tch.offset = Get_DAC_GainOff(pinTC, EVc_OffDAC_Info, Opt.CResultsptr[pinTC].tch.offset, Opt);  //get calibrated offset value
                     Opt.CResultsptr[pinTC].tch.offset = TCHpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].tch.gain = gainFactor;
                     Opt.CResultsptr[pinTC].tch.offset = TCHpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                  }
               }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].tch.gain *= addGain;
                  Opt.CResultsptr[pinTC].tch.offset += TCHpt[LOW] - (addGain * value[LOW][pinTC]);
               }
            }

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  TCH gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].tch.gain, Opt.CResultsptr[pinTC].tch.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].tch.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).tch.gain = Opt.CResultsptr[pinTC].tch.gain;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).tch.offset = Opt.CResultsptr[pinTC].tch.offset;
            }
         }  //both measurements pass
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d TCH cal - one or both measurements failed\n", pinTC); //SPR 161389
            Opt.CResultsptr[pinTC].tch.gain = Opt.OldCalptr[pinTC].tch.gain; 
            Opt.CResultsptr[pinTC].tch.offset = Opt.OldCalptr[pinTC].tch.offset;
         }
      }
      //end check for valid gainfactor

      //****************************
      ////  TCL CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();

      sprintf(datastr, "Calibrate PEC TCL");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += calLoopInc;
      Logger.setTestID(testID);
      Logger.setUnit("V");

      looplimit = 2;

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

      //loop through all cal points
      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;

         sprintf(datastr, "TCL @ %5.2fV", TCLpt[loop]);
         Logger.setTarget(TCLpt[loop]);
         Logger.setUpper( TCLpt[loop] + GetClampAcc(TCLpt[loop], Opt.guardband, Opt.boardType, Calibration) );
         Logger.setLower( TCLpt[loop] - GetClampAcc(TCLpt[loop], Opt.guardband, Opt.boardType, Calibration) );

         write_int(PETCH, test_pins, Tch_MAX);
         diag_levels(test_pins, 0.0, 3.0, 1.0, 2.0, TR_NO_FLOAT,
                5.0e-3, 10.0e-3, -5.0e-3, -10.0e-3,
                1.5, TCLpt[loop], TR_NO_FLOAT, TR_NO_FLOAT);

         //If using the PPMU take the measurements here, otherwise the pins are
         //measured in the loop below
         if (!Opt.useSerialMeas)
         {
            //Connect PPMU, measure all pins, remove PPMU
            current_ppmu(test_pins, -1.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 10e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            test_voltage_ppmu(test_pins,
                              min_limit,
                              max_limit,
                              8.0,
                              numPpmuAvgs,
                              200.0e-3,
                              RSEQ,
                              EV_DONT_CARE,
                              ppmu_meas.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);
            current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
         }

         //Loop through all pins.  If using PPMU just check the measurements, otherwise
         //Use the specified measuring device.
         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index;
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;

            //NOTE: If you use the 'connect_pins' on PECHV cards the DCL and ATTEN BYPASS relays get
            //closed as well.  The bypass relay being closed seems to clamp the output voltage to at
            //0V for some reason, i.e. you can't go lower than 0V.
            if (Opt.useSerialMeas)
            {
            	connect_pins(pin, DCL, 0.005);
            }

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = TCLpt[loop] ;
            else
            {
               if (Opt.useSerialMeas)
               {
                  if (Opt.boardType == Pec_HV)
                  {
                     current_pmu(pin, -0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );

                     switch(Opt.measInstr)
                     {
                        case MeasUsingPMU:
                           value[loop][pinTC] = measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__ );//MeasureVoltageAdc(pin, 15.0, PMU_MeasDelay, -2.0, 15.5);
                        break;
                        case MeasUsingDmm:
                        value[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                        break;
                     }
                  }
                  else
                  {
                     current_pmu(pin, -0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
                     value[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__ );
                  }

                  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, __FILE__, __LINE__, FALSE);
               }
               else
                  value[loop][pinTC] =  ppmu_meas[pin_index];
            }

            if (!Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr))
            {
               Tst_result  = FAIL;
               pin_result[loop][pinTC].tcl = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].tcl, "TCL Test Breakpoint");

            if (Opt.useSerialMeas)
            {
            	disconnect_pins(pin, DCL, 0.001);
            }
         }  //pin loop

         Logger.incrementTestID(testPointInc);
      }  //cal point loop

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

//      if ( Opt.Enable_Plot )
//         results->GeneratePlotFiles();

      //// Calculate TCL calibration factors        
      gainFactor = 0.0;
//      sprintf(datastr, "%s TCL Gainfactor Check", EV_NS(bdname));
      sprintf(datastr, "TCL Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );

      //if (Opt.calLoopNum = 1)
      {
         num_offsets = 0;
         offset_tot = 0.0;
      }

      //Process all pin measurements
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ( (pin_result[LOW][pinTC].tcl == PASS) && (pin_result[HIGH][pinTC].tcl == PASS) )
         {
            tst_rslt = PASS;
//             if (Opt.boardType == Pec_HV)
//                gainFactor = (value[LOW][pinTC] - value[HIGH][pinTC])/(TCLpt[LOW] - TCLpt[HIGH]);
//             else
               gainFactor = (TCLpt[LOW] - TCLpt[HIGH])/(value[LOW][pinTC] - value[HIGH][pinTC]);

//             gainCheck = (Opt.boardType == Pec_HV) ? 1/gainFactor : gainFactor;
            //check for valid gainfactor (0.7 to 1.1)
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].tcl.gain = Opt.OldCalptr[pinTC].tcl.gain; 
               Opt.CResultsptr[pinTC].tcl.offset = Opt.OldCalptr[pinTC].tcl.offset;
            }
            else
            {
               if (Tst_result != FAIL)  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offFactor = 0.0;
                  switch(Opt.boardType)
                  {
                     case Pec_HV:
			Opt.CResultsptr[pinTC].tcl.gain = gainFactor;
//			Opt.CResultsptr[pinTC].tcl.gain = 1/gainFactor;
//                      offFactor = (value[LOW][pinTC] - Vmid) - (gainFactor * (TCLpt[LOW] - Vmid));
//                      Opt.CResultsptr[pinTC].tcl.offset = -1 * (offFactor / gainFactor);
//                      Opt.CResultsptr[pinTC].tcl.offset = Get_DAC_GainOff(pinTC, EVc_OffDAC_Info, Opt.CResultsptr[pinTC].tcl.offset, Opt);  //get calibrated offset value
                     Opt.CResultsptr[pinTC].tcl.offset = TCLpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].tcl.gain = gainFactor; 
                     Opt.CResultsptr[pinTC].tcl.offset = TCLpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                  }
               }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].tcl.gain *= addGain;
                  Opt.CResultsptr[pinTC].tcl.offset += TCLpt[LOW] - (addGain * value[LOW][pinTC]);
               }
            }

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  TCL gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].tcl.gain, Opt.CResultsptr[pinTC].tcl.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].tcl.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).tcl.gain = Opt.CResultsptr[pinTC].tcl.gain;
	       (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).tcl.offset = Opt.CResultsptr[pinTC].tcl.offset;
            }
         }  //both measurements pass
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d TCL cal - one or both measurements failed\n", pinTC);  //SPR 161389
            Opt.CResultsptr[pinTC].tcl.gain = Opt.OldCalptr[pinTC].tcl.gain; 
            Opt.CResultsptr[pinTC].tcl.offset = Opt.OldCalptr[pinTC].tcl.offset;
         }
      }
      //end check for valid gainfactor

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ ); //--mk
      //      diag_levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
      //       TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
      
      Logger.displayFailPinList(); 
   }  //end pins>0

   if (results != NULL)
      delete results;

   return(Tst_result);
}  //end SignalGuardCal     
