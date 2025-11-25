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
// Module:  levels_Cal_Comp.cxx
//
// Purpose: External functions for levels calibration
//
// History:
//          070201 -mpb- Rev. 1.0  Created from levels_Cal.cxx.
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

////********************************************************************////            
////*********************      Comparators       ***********************////
////********************************************************************//// 
tm_rslt CompCal(Opt_struct &Opt)
{
   EVc_SearchResults pin_result;

   tm_rslt  Tst_result = NO_TEST;
   tm_rslt  tst_rslt   = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
//   char bdname[16];
//   char testattr[64];
   int   pin_index = 0;
   int   looplimit = 0;
//   int   fail_cnt  = 0;
//   int   max_fail  = 50;
   int32   pinTC;
//   int32   thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float step      = 1.0;
//   float cvl_val   = 0.0;
//   float cvhval    = 0.0;
//   float setval    = 0.0;
   float testPoint = 0.0;
//   float vervalue  = 0.0;
//   float max_limit = 0.0;
//   float min_limit = 0.0;
   float addGain   = 1.0;
   float gainFactor = 0.0;
   float CMPpt[2] = { Opt.comp_high_pt, Opt.comp_low_pt};
//   float PMU_MeasDelay = 10e-3;
   float dac_offset = 0.0;

   float *measure = new float[MAX_TESTER_PINS_ARRAYSIZE];
   int *failInfo  = new int[MAX_TESTER_PINS_ARRAYSIZE];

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
      dac_offset = 1.75;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
//       test_pins = PEC_Config->GetValidPinsHV();
//       tb_test_pins = PEC_Config->GetValidPinsHV();
//      sprintf(bdname, "PECHV");
      dac_offset = 2.0;
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
//       test_pins = PEC_Config->GetValidPinsHS();
//       tb_test_pins = PEC_Config->GetValidPinsHS();
//      sprintf(bdname, "PECHS");
      dac_offset = 2.0;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
//       test_pins = PEC_Config->GetValidPinsHD();
//       tb_test_pins = PEC_Config->GetValidPinsHD();
//      sprintf(bdname, "PECHD");
      dac_offset = 2.0;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

//   tb_CVH = 1;//flag debug routine to tell it to use the CVH measure

   // don't run if no pins are configured or LB status is not good
   if ( test_pins.NumPins() > 0 )
   {
      levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);

      InitCalData(EVc_Comp_Cal, Opt, pin_result); 

      //****************************
      //  CVH CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();

      sprintf(datastr, "Calibrate PEC CVH");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      looplimit = 2;
//      tb_looplimit = looplimit;
//      tb_step = step;    
//      tb_CompStart = Opt.comp_high_pt; 

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      if (!Opt.useSerialMeas)
      {
         pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
         connect_pins(test_pins, DCL, 0.003);
      }
      else
         tr_write_int(PEMODE, test_pins, 0x400, 0);  //Make sure loads are in 'normal' mode.

      if (Opt.boardType == Pec_HV)
// 	  connect_pins(pin, DCL, 0.001);
          tr_write_int(PERLY, test_pins, 0x3, 0);  //Close DCL relay, bypass compare attenuator.


         //__HACK__HACK__HACK__  This should be taken care of by the cal
         //file loader if the board S/Ns don't match
      if (Opt.resetCalFactors)
      {
	 write_float(PECVHGN, test_pins, 1.0);
	 write_float(PECVLGN, test_pins, 1.0);
	 write_float(PECVHOF, test_pins, 0.0);
	 write_float(PECVLOF, test_pins, 0.0);    
	 write_float(PEISRCGN, test_pins, 1.0);
	 write_float(PEISNKGN, test_pins, 1.0);
	 write_float(PEISRCOF, test_pins, 0.0);
	 write_float(PEISNKOF, test_pins, 0.0);

         switch(Opt.boardType)
         {
	 case Pec_FX:
	 case Pec_HS:
	 case Pec_HD:
 	    write_float(PEVREFGN, test_pins, 1.0);
 	    write_float(PEVREFOF, test_pins, 0.0);
	    break;
	 case Pec_HV:
 	    write_float(PEVREFGNH, test_pins, 1.0);
 	    write_float(PEVREFOFH, test_pins, 0.0);
 	    write_float(PEVREFGNL, test_pins, 1.0);
 	    write_float(PEVREFOFL, test_pins, 0.0);
            break;
	 }
      }

      //loop through all cal points
      for ( loop = 0; loop < looplimit; loop++ )
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
         
//         tb_loop = loop;
         sprintf(datastr, "CVH @ %5.2fV", CMPpt[loop]);
         Logger.setTarget(CMPpt[loop]);

	 Logger.setUpper( CMPpt[loop] + GetCompAcc(CMPpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	 Logger.setLower( CMPpt[loop] - GetCompAcc(CMPpt[loop], Opt.guardband, Opt.boardType, Calibration) );

         testPoint = CMPpt[loop];
//         tb_testPoint = testPoint;

         if ( EVt_CONNECTED_TO_TESTER == TRUE )
            CompMeas(1/*CVH*/, testPoint, testPoint+0.5, testPoint-0.5, measure, failInfo, Opt);

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
	    pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;
//            tb_pin_index = pin_index;

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = CMPpt[loop];
            else
               value[loop][pinTC] =  measure[pin_index];

            expect[loop][pinTC] = CMPpt[loop];
            if ( !Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
               Tst_result  = FAIL;
               pin_result[loop][pinTC].cvh = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;
            BreakPoint_Levels(pin_result[loop][pinTC].cvh, "CVH Test Breakpoint");
         }  //pin_index

         Logger.incrementTestID(testPointInc);
      }  //loop

//      if ( Opt.Enable_Plot )
//         results->GeneratePlotFiles();

      disconnect_pins(test_pins, DCL, 0.001);

      gainFactor = 0.0;
//      sprintf(datastr, "%s CVH Gainfactor Check", EV_NS(bdname));
      sprintf(datastr, "CVH Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      int num_offsets;
      double offset_tot;
      //if (Opt.calLoopNum = 1)
      {
         num_offsets = 0;
         offset_tot = 0.0;
      }

      //Process all pin measurements
      for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
      {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ((pin_result[LOW][pinTC].cvh == PASS) && (pin_result[HIGH][pinTC].cvh == PASS))
         {
            tst_rslt = PASS;

               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

            //check for valid gainfactor (0.7 to 1.1)
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
//               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].cvh.gain = Opt.OldCalptr[pinTC].cvh.gain; 
               Opt.CResultsptr[pinTC].cvh.offset = Opt.OldCalptr[pinTC].cvh.offset;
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
			Opt.CResultsptr[pinTC].cvh.gain = gainFactor;
                     Opt.CResultsptr[pinTC].cvh.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].cvh.gain = gainFactor;
                     Opt.CResultsptr[pinTC].cvh.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                  }
               }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].cvh.gain *= addGain;
                  Opt.CResultsptr[pinTC].cvh.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
               }
            }
            
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d CVH gain = %f, offset = %f\n", pinTC, Opt.CResultsptr[pinTC].cvh.gain, Opt.CResultsptr[pinTC].cvh.offset);

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  CVH gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].cvh.gain, Opt.CResultsptr[pinTC].cvh.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].cvh.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).cvh.gain = 0;//Opt.CResultsptr[pinTC].cvh.gain;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).cvh.offset = Opt.CResultsptr[pinTC].cvh.offset;
            }
         }  //both measurements pass
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d CVH cal - one or both measurements failed\n", pinTC);  //SPR 161389
            Opt.CResultsptr[pinTC].cvh.gain = Opt.OldCalptr[pinTC].cvh.gain; 
            Opt.CResultsptr[pinTC].cvh.offset = Opt.OldCalptr[pinTC].cvh.offset;
         }
      }  //cal factor calc pin loop

      if (Opt.loopCal)
         printf("Average CVH offset = %fmV\n", (offset_tot / num_offsets) * 1000);

      //****************************
      ////  CVL CALIBRATION
      //****************************
//      tb_CVH = 0; //flag debug routine to tell it to use the CVL measure

      DiagMaxLineFilter::create()->reset();

      sprintf(datastr, "Calibrate PEC CVL");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);
      Logger.setUnit("V");

      looplimit = 2;

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.003);
      else
         tr_write_int(PEMODE, test_pins, 0x400, 0);  //Make sure loads are in 'normal' mode.

      if (Opt.boardType == Pec_HV)
	  //         connect_pins(test_pins, DCL, 0.005);
	  tr_write_int(PERLY, test_pins, 0x3, 0);  //Close DCL relay, bypass compare attenuator.

      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;
        sprintf(datastr, "CVL @ %5.2fV", CMPpt[loop]);
         Logger.setTarget(CMPpt[loop]);

	 Logger.setUpper( CMPpt[loop] + GetCompAcc(CMPpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	 Logger.setLower( CMPpt[loop] - GetCompAcc(CMPpt[loop], Opt.guardband, Opt.boardType, Calibration) );

         testPoint = CMPpt[loop];

//         tb_testPoint = testPoint;
         if ( EVt_CONNECTED_TO_TESTER == TRUE )
            CompMeas(0/*CVL*/, testPoint, testPoint+0.5, testPoint-0.5, measure, failInfo, Opt);

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
             
//            tb_pin_index = pin_index;

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = CMPpt[loop];
            else
               value[loop][pinTC] =  measure[pin_index];
            expect[loop][pinTC] = CMPpt[loop];

            if ( !Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) )
            {
               Tst_result  = FAIL;
               pin_result[loop][pinTC].cvl = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;
            BreakPoint_Levels(pin_result[loop][pinTC].cvl, "CVL Test Breakpoint");
         }  //pin_index

         Logger.incrementTestID(testPointInc);
      }  // loop

      disconnect_pins(test_pins, DCL, 0.001);

      if (Opt.boardType == Pec_HV)
	  //         disconnect_pins(test_pins, DCL, 0.005);
         tr_write_int(PERLY, test_pins, 0x2, 0);     //Open DCL relay, bypass compare attenuator.

      if ( Opt.Enable_Plot )
         results->GeneratePlotFiles();

      //// calculate CVL calibration factors        
      gainFactor = 0.0;
//      sprintf(datastr, "%s CVL Gainfactor Check", EV_NS(bdname));
      sprintf(datastr, "CVL Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      //if (Opt.calLoopNum = 1)
      {
         num_offsets = 0;
         offset_tot = 0.0;
      }

      //Process all pin measurements
      for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
      {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ((pin_result[LOW][pinTC].cvl == PASS) && (pin_result[HIGH][pinTC].cvl == PASS))
         {
            tst_rslt = PASS;
            gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

            //check for valid gainfactor (0.7 to 1.1)
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
//               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].cvl.gain = Opt.OldCalptr[pinTC].cvl.gain; 
               Opt.CResultsptr[pinTC].cvl.offset = Opt.OldCalptr[pinTC].cvl.offset;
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
                     Opt.CResultsptr[pinTC].cvl.gain = gainFactor;
                     Opt.CResultsptr[pinTC].cvl.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].cvl.gain = gainFactor;
                     Opt.CResultsptr[pinTC].cvl.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                  }
               }
               else if (!Opt.loopCal)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].cvl.gain *= addGain;
                  Opt.CResultsptr[pinTC].cvl.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
               }
            }
            
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d CVL gain = %f, offset= %f\n", pinTC, Opt.CResultsptr[pinTC].cvl.gain, Opt.CResultsptr[pinTC].cvl.offset);

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  CVL gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].cvl.gain, Opt.CResultsptr[pinTC].cvl.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].cvl.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).cvl.gain = Opt.CResultsptr[pinTC].cvl.gain;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).cvl.offset = Opt.CResultsptr[pinTC].cvl.offset;
            }
         }  //both measurements pass
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d CVL cal - one or both measurements failed\n", pinTC);  //SPR 161389
            Opt.CResultsptr[pinTC].cvl.gain = Opt.OldCalptr[pinTC].cvl.gain; 
            Opt.CResultsptr[pinTC].cvl.offset = Opt.OldCalptr[pinTC].cvl.offset;
         }
      }  //pin loop

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, 1.0, 2.0, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);                        

      Logger.displayFailPinList();
   }  //end pins>0

   delete [] failInfo;
   delete [] measure;
   if (results != NULL) delete results;

   return(Tst_result);
}  //end CompCal     
