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
// Module:  levels_Cal_Drive.cxx
//
// Purpose: Functions for levels cal
//
// History:
//          070131 -mpb- Rev. 1.0  Created.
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
//static boolean Use_MultiSeg = FALSE;  //TRUE;
//static boolean debugPrint = FALSE;

////******************************************************************************////            
////*****************              Drivers              **************************////
////******************************************************************************////
tm_rslt DriverCal(Opt_struct &Opt)
{
#if __USE_INIT_CAL_DATA_FUNC__
   struct TResult_struct
   {
      tm_rslt dvh;
      tm_rslt dvl;
   };

   struct TResult_struct pin_result[3][MAX_TESTER_PINS_ARRAYSIZE];
#endif
   EVc_SearchResults pin_result;

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt   = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
//   char testattr[64];
   int pin_index = 0;
   int looplimit = 0;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float step    = 1.0;
//   float dvl_val = 0.0;
//   float dvh_val = 0.0;
//   float setval  = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
   float addGain = 1.0;
   float gainFactor = 0.0;
   float DVHpt[2];
   float DVLpt[2];
   float PMU_MeasDelay = 10e-3;
   float calFloor = 0.0;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt  Logger;
   // if (Opt.showErrorAsPercent)  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

//   tb_test_pins = test_pins;

   //Stuff cal point arrays
   DVHpt[0] = Opt.dvh_high_pt;
   DVHpt[1] = Opt.dvh_low_pt;
   DVLpt[0] = Opt.dvl_high_pt;
   DVLpt[1] = Opt.dvl_low_pt;

   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
      sprintf(bdname, "PECFX");
      calFloor = 2.5;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
      sprintf(bdname, "PECHV");
      calFloor = 2.0;
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      calFloor = 2.0;
      //Need to update these later!
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      calFloor = 2.0;
      //Need to update these later!
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0)
   {
      levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);

      //Initialize cal data (if Opt.resetCalFactors is set), init measurement results,
      //and load cal structure.
      InitCalData(EVc_DriverCal, Opt, pin_result);

      //****************************
      //  DVH CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();               

      sprintf(datastr, "Calibrate PEC DVH");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      looplimit = 2;

      //Set pins to static HIGH level and connect DCL relay
      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_HIGH_NO_LOAD, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_HIGH, "", __FILE__, __LINE__ );
      //For some stupid reason this makes the DMM measure fail
      if (Opt.boardType != Pec_HV)
         connect_pins(test_pins, DCL, 0.005, __FILE__, __LINE__, FALSE );                        

//       if (Opt.resetCalFactors)
//       {
//             write_float(PEDVHGN, test_pins, 1.0);
//             write_float(PEDVLGN, test_pins, 1.0);
//             write_float(PEDVHOF, test_pins, 0.0);
//             write_float(PEDVLOF, test_pins, 0.0);
//       }

      //loop through all cal points
      for ( loop = 0; loop < looplimit; loop++ )
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

//         tb_loop = loop;

         sprintf(datastr, "DVH @ %5.2f V", DVHpt[loop]);
         Logger.setTarget( DVHpt[loop] );
         Logger.setUpper( DVHpt[loop] + GetDriveAcc(DVHpt[loop], Opt.guardband, Opt.boardType, Calibration ) );
         Logger.setLower( DVHpt[loop] - GetDriveAcc(DVHpt[loop], Opt.guardband, Opt.boardType, Calibration ) );

         //Set DVH = cal point, DVL = DVH - min_separation
         levels(test_pins, DVHpt[loop] - Opt.dvh_dvl_diff, DVHpt[loop],
                TR_NO_FLOAT, TR_NO_FLOAT,
                0,0,0,0,
                TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

         //If using the PPMU take the measurements here, otherwise the pins are
         //measured in the loop below

         if (!Opt.useSerialMeas)
         {
            //Connect PPMU, measure all pins, remove PPMU
            current_ppmu(test_pins, 0.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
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
         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
//            tb_pin_index = pin_index; //TestBay Variable

            if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

            pin   = test_pins.GetPgid(pin_index);
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            //NOTE: If you use the 'connect_pins' on PECHV cards the DCL and ATTEN BYPASS relays get
            //closed as well.  The bypass relay being closed seems to clamp the output voltage to at
            //0V for some reason, i.e. you can't go lower than 0V.
            if (Opt.useSerialMeas)
//             {
//                if (Opt.boardType == Pec_HV)
	       tr_write_int(PERLY, ~pinTC, 0xF, 0);  //Close PE and MEAS relays
//                else
//                   connect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
//             }

            expect[loop][pinTC] = DVHpt[loop];

            if (EVt_CONNECTED_TO_TESTER == FALSE)
               value[loop][pinTC] = DVHpt[loop];
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                     if (Opt.boardType == Pec_HV)
                        value[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
                     else
                        value[loop][pinTC] = MeasureVoltageAdc(pin, 6.5, PMU_MeasDelay, -2.5, 7.0);
                     break;
                     case MeasUsingDmm:
                     value[loop][pinTC] = MeasureVoltageDmm (pin, 25.0);
                     break;
                  }
               }
               else
                  value[loop][pinTC] = ppmu_meas[pin_index];
            }

            if (!Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr))
            {
               Tst_result                      = FAIL;
               pin_result[loop][pinTC].dvh     = FAIL;
               Opt.CResultsptr[pinTC].Valid = 0;
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].dvh, "DVH  Test Breakpoint");

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xA, 0);  //open PE and MEAS relays
 //            {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, ~pinTC, 0x220, 0);  //Open PE and MEAS relays
//                else
//                   disconnect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
//             }
         }  //pin loop

         Logger.incrementTestID(testPointInc);
     }  //cal point loop

//      if ( Opt.Enable_Plot )
//         results->GeneratePlotFiles();

      //Set pins to OFF and disconnect DCL relay
      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE );

      //// Calculate DVH calibration factors        
      gainFactor = 0.0;
      sprintf(datastr, "DVH Gainfactor Check");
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
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //Check for valid measurements
         if ((pin_result[LOW][pinTC].dvh == PASS) && (pin_result[HIGH][pinTC].dvh == PASS))
         {
            tst_rslt = PASS;
//             if (Opt.boardType == Pec_HV)
//                gainFactor = (value[LOW][pinTC] - value[HIGH][pinTC])/(expect[LOW][pinTC] - expect[HIGH][pinTC]);
//             else
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

//             gainCheck = (Opt.boardType == Pec_HV) ? 1/gainFactor : gainFactor;
            //check for valid gainfactor (0.7 to 1.1)
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
//               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].dvh.gain = Opt.OldCalptr[pinTC].dvh.gain; 
               Opt.CResultsptr[pinTC].dvh.offset = Opt.OldCalptr[pinTC].dvh.offset;
            }
            else
            {
               if ( Tst_result != FAIL )  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offFactor = 0.0;
                  switch(Opt.boardType)
                  {
                     case Pec_HV:
                     Opt.CResultsptr[pinTC].dvh.gain = gainFactor;
//                      offFactor = (value[LOW][pinTC] - Vmid) - (gainFactor * (expect[LOW][pinTC] - Vmid));
//                      Opt.CResultsptr[pinTC].dvh.offset = -1 * (offFactor / gainFactor);
//                      Opt.CResultsptr[pinTC].dvh.offset = Get_DAC_GainOff(pinTC, EVc_OffDAC_Info, Opt.CResultsptr[pinTC].dvh.offset, Opt);  //get calibrated offset value
                     Opt.CResultsptr[pinTC].dvh.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].dvh.gain = gainFactor;
                     Opt.CResultsptr[pinTC].dvh.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                  }
               }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].dvh.gain   *= addGain;
		  if (TR_DEBUG(LEVELS, BIT_4, FALSE))
		     printf("Channel %4d DVH addGain = %f, addOffset = %f\n", pinTC, addGain, expect[LOW][pinTC] - (addGain * value[LOW][pinTC]));
                  Opt.CResultsptr[pinTC].dvh.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
//                   Opt.CResultsptr[pinTC].dvh.offset += -(value[HIGH][pinTC] - (expect[HIGH][pinTC] * Opt.CResultsptr[pinTC].dvh.gain) + ((Opt.CResultsptr[pinTC].dvh.gain - 1) * calFloor));//value[LOW][pinTC] - (addGain * expect[LOW][pinTC]);//DVHpt[0]);
               }
            }

            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d DVH gain = %f, offset = %f\n", pinTC, Opt.CResultsptr[pinTC].dvh.gain, Opt.CResultsptr[pinTC].dvh.offset);

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  DVH gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].dvh.gain, Opt.CResultsptr[pinTC].dvh.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].dvh.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).dvh.gain = Opt.CResultsptr[pinTC].dvh.gain;
	       (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).dvh.offset = Opt.CResultsptr[pinTC].dvh.offset;
            }
         }  //both measurements pass
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d DVH cal - one or both measurements failed\n", pinTC); //SPR 161389
            Opt.CResultsptr[pinTC].dvh.gain = Opt.OldCalptr[pinTC].dvh.gain; 
            Opt.CResultsptr[pinTC].dvh.offset = Opt.OldCalptr[pinTC].dvh.offset;
         }
      }  //cal factor calc pin loop
      if (Opt.loopCal)
         printf("Average DVH offset = %fmV\n", (offset_tot / num_offsets) * 1000);

      //****************************
      ////  DVL CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();               

      Logger.setUnit("V");
      sprintf(datastr, "Calibrate PEC DVL");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      looplimit = 2;

      //Set pins to static LOW level and connect DCL relay
      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_LOW, "", __FILE__, __LINE__ );
      //For some stupid reason this makes the DMM measure fail
      if (Opt.boardType != Pec_HV)
         connect_pins(test_pins, DCL, 0.005, __FILE__, __LINE__, FALSE );

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);

      if (Opt.resetCalFactors)
      {
	 write_float(PEDVHGN, test_pins, 1.0);
	 write_float(PEDVLGN, test_pins, 1.0);
	 write_float(PEDVHOF, test_pins, 0.0);
	 write_float(PEDVLOF, test_pins, 0.0);    
      }
      
      //loop through all cal points
      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;

         sprintf(datastr, "DVL @ %5.2f V", DVLpt[loop]);                     
         Logger.setTarget( DVLpt[loop] );
         Logger.setUpper(  DVLpt[loop] + GetDriveAcc(DVLpt[loop], Opt.guardband, Opt.boardType, Calibration ) );
         Logger.setLower(  DVLpt[loop] - GetDriveAcc(DVLpt[loop], Opt.guardband, Opt.boardType, Calibration ) );

         levels(test_pins, DVLpt[loop], DVLpt[loop] + Opt.dvh_dvl_diff,
                TR_NO_FLOAT, TR_NO_FLOAT,
                0,0,0,0,
                TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

         //If using the PPMU take the measurements here, otherwise the pins are
         //measured in the loop below
         if (!Opt.useSerialMeas)
         {
            //Connect PPMU, measure all pins, remove PPMU
            current_ppmu(test_pins, 0.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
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

         //Process all pin measurements
         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
//            tb_pin_index = pin_index; //TestBay Variable

            if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xF, 0);  //Close PE and MEAS relays
//             {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, ~pinTC, 0x330, 0);  //Close PE and BUS relays
//                else
//                   connect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
//             }

            expect[loop][pinTC] = DVLpt[loop];

            if (EVt_CONNECTED_TO_TESTER == FALSE)
               value[loop][pinTC] = DVLpt[loop];
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                     if (Opt.boardType == Pec_HV)
                        value[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
                     else
                        value[loop][pinTC] = MeasureVoltageAdc(pin, 6.5, PMU_MeasDelay, -2.5, 7.0);
                     break;
                     case MeasUsingDmm:
                     value[loop][pinTC] = MeasureVoltageDmm (pin, 25.0);
                     break;
                  }
               }
               else
                  value[loop][pinTC] = ppmu_meas[pin_index];
            }

            if (!Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr))
            {
               Tst_result                       = FAIL;
               pin_result[loop][pinTC].dvl      = FAIL;
               Opt.CResultsptr[pinTC].Valid  = 0;// 0=bad cal; 1=good cal 
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].dvl, "DVL Test Breakpoint");

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xA, 0);  //open PE and MEAS relays
//             {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, ~pinTC, 0x220, 0);  //Open PE and BUS relays
//                else
//                   disconnect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
//             }
         }  //pin loop

         Logger.incrementTestID(testPointInc);
      }  // DVL cal point loop

//      if ( Opt.Enable_Plot )
//         results->GeneratePlotFiles();

      //Set pins to OFF and disconnect DCL relay
      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      //// Calculate DVL calibration factors
      gainFactor = 0.0;
      sprintf(datastr, "DVL Gainfactor Check");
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

      for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
      {
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //Check for valid measurements
         if ( (pin_result[LOW][pinTC].dvl == PASS) && (pin_result[HIGH][pinTC].dvl == PASS) )
         {
            tst_rslt = PASS;
//             if (Opt.boardType == Pec_HV)
//                gainFactor = (value[LOW][pinTC] - value[HIGH][pinTC])/(expect[LOW][pinTC] - expect[HIGH][pinTC]);
//             else
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

            //check for valid gainfactor (0.7 to 1.1)
//             gainCheck = (Opt.boardType == Pec_HV) ? 1/gainFactor : gainFactor;
            if (!Logger.between(pinTC, "", gainFactor, datastr))
            {
               Tst_result = tst_rslt = FAIL;
//               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].dvl.gain = Opt.OldCalptr[pinTC].dvl.gain; 
               Opt.CResultsptr[pinTC].dvl.offset = Opt.OldCalptr[pinTC].dvl.offset;
            }
            else
            {
               if ( Tst_result != FAIL )  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offFactor = 0.0;
                  switch(Opt.boardType)
                  {
                     case Pec_HV:
                     Opt.CResultsptr[pinTC].dvl.gain = gainFactor;
//                      offFactor = (value[LOW][pinTC] - Vmid) - (gainFactor * (expect[LOW][pinTC] - Vmid));
//                      Opt.CResultsptr[pinTC].dvl.offset = -1 * (offFactor / gainFactor);
//                      Opt.CResultsptr[pinTC].dvl.offset = Get_DAC_GainOff(pinTC, EVc_OffDAC_Info, Opt.CResultsptr[pinTC].dvl.offset, Opt);  //get calibrated offset value
                     Opt.CResultsptr[pinTC].dvl.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                     break;
                     default:
                     Opt.CResultsptr[pinTC].dvl.gain = gainFactor;
                     Opt.CResultsptr[pinTC].dvl.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                  }
               }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].dvl.gain   *= addGain;
                  Opt.CResultsptr[pinTC].dvl.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
		  if (TR_DEBUG(LEVELS, BIT_4, FALSE))
		     printf("Channel %4d DVL addGain = %f, addOffset = %f\n", pinTC, addGain, expect[LOW][pinTC] - (addGain * value[LOW][pinTC]));
               }
            }

            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d DVL gain = %f, offset= %f\n", pinTC, Opt.CResultsptr[pinTC].dvl.gain, Opt.CResultsptr[pinTC].dvl.offset);

            if (Opt.loopCal)
            {
               printf("Channel %4d loop %d  DVL gain = %f, offset = %fmV\n", pinTC, Opt.calLoopNum, Opt.CResultsptr[pinTC].dvl.gain, Opt.CResultsptr[pinTC].dvl.offset * 1000);
               //if (Opt.calLoopNum > 1)
               {
                  offset_tot += Opt.CResultsptr[pinTC].dvl.offset;
                  num_offsets++;
               }
               Opt.calData->pin_used[pinTC] = TRUE;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).dvl.gain = Opt.CResultsptr[pinTC].dvl.gain;
               (*Opt.calData->caldat[Opt.calLoopNum][pinTC]).dvl.offset = Opt.CResultsptr[pinTC].dvl.offset;
            }
         }
         else
         {
            if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d DVL cal - one or both measurements failed\n", pinTC); //SPR 161389
            Opt.CResultsptr[pinTC].dvl.gain = Opt.OldCalptr[pinTC].dvl.gain; 
            Opt.CResultsptr[pinTC].dvl.offset = Opt.OldCalptr[pinTC].dvl.offset;
         }
      }  //cal factor calc pin loop
      if (Opt.loopCal)
         printf("Average DVL offset = %fmV\n", (offset_tot / num_offsets) * 1000);

      levels(test_pins, 0.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT);

      Logger.displayFailPinList();
   }  //test_pins.NumPins() > 0

   return(Tst_result);
}  //DriverCal (Parallel)
