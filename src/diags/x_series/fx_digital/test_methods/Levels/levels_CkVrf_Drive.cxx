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
// Module:  levels_CkVrf_Drive.cxx
//
// Purpose: External functions for levels checker/verification.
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
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

#if __NO_LONGER_USED__

////******************************************************************************////            
////*****************       Drivers Debug loop defs                  *************////
////******************************************************************************////

static const char *BP_Drv1 = {
   " At breakpoint for Driver Hi Test. This test is used\n\
  to test the Driver voltage output\n\n				\
  Loop1 = Setect & Deselect Loop1 Button to set\n		\
          next Driver value. Loop rolls around.\n		\
	      so user can manually set all test set values\n	\
  Loop2 = Select & Deselect Loop2 Button to have\n		\
          PPMU measure Driver value on selected channel"

};

static boolean LoopDrv1_a(int phase)
{
   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_DRVStart + tb_step * tb_loop;

      levels(tb_test_pins, tb_setval - tb_dvhdvlDiff, tb_setval, TR_NO_FLOAT, TR_NO_FLOAT,0,0,0,0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "All channels Driver voltage Set to = %4.2f \n",tb_setval);   
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}

static boolean LoopDrv1_b(int phase)
{  
   if ( phase == 1 ) {
      current_ppmu(tb_test_pins, 0.0e-3, 2.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      test_voltage_ppmu(tb_test_pins,
                        tb_min_limit,
                        tb_max_limit,
                        8.0,
                        numPpmuAvgs,
                        200.0e-3,
                        RSEQ,
                        EV_DONT_CARE,
                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__); 

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_ppmu_meas[tb_pin_index] = tb_setval;

      tb_meas =  tb_ppmu_meas[tb_pin_index];  
      fprintf(stdout, "Chan %d Driver voltage Expected = %2.3f V   measured = %2.3f V\n",tb_pinTC, tb_setval,tb_meas);

      current_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);                   
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsDrv1[] = {
   { "Loop1",  LoopDrv1_a},
   { "Loop2",  LoopDrv1_b}
};
#endif

tm_rslt DriverTest(Opt_struct &Opt)
{
   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid   pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

//   boolean   loadcalfile = FALSE;  //mk
   char datastr[1024];
   char bdname[16];
   unsigned const buflen=64;
   char gbstr[buflen];
   int pin_index = 0;
   int looplimit = 0;
//   int thloop = ev_ts->UserConfig.test_head;
   int loop = 0;
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float step    = 1.0;
   float dvl_val = 0.0;
   float dvh_val = 0.0;
   double setval  = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
   float PMU_MeasDelay = 10e-3;
   float dvh_max = 0.0;
   float dvh_min = 0.0;
   float dvl_max = 0.0;
   float dvl_min = 0.0;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt  Logger;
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
      sprintf(bdname, "PECFX");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      dvh_max = reg_limits[PEDVH].max_limit;
      dvh_min = reg_limits[PEDVH].min_limit;
      dvl_max = reg_limits[PEDVL].max_limit;
      dvl_min = reg_limits[PEDVL].min_limit;
      break;
      case Pec_HV:
      sprintf(bdname, "PECHV");
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      dvh_max = reg_limits[R01PEDVH].max_limit;
      dvh_min = reg_limits[R01PEDVH].min_limit;
      dvl_max = reg_limits[R01PEDVL].max_limit;
      dvl_min = reg_limits[R01PEDVL].min_limit;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      dvh_max = reg_limits[R02PEDVH].max_limit;
      dvh_min = reg_limits[R02PEDVH].min_limit;
      dvl_max = reg_limits[R02PEDVL].max_limit;
      dvl_min = reg_limits[R02PEDVL].min_limit;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      dvh_max = reg_limits[R02PEDVH].max_limit;
      dvh_min = reg_limits[R02PEDVH].min_limit;
      dvl_max = reg_limits[R02PEDVL].max_limit;
      dvl_min = reg_limits[R02PEDVL].min_limit;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0)
   {
      levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
            
      //****************************
      ////  DVH CHECKER/VERIFY
      //****************************
      DiagMaxLineFilter::create()->reset();               

      results->SetFileName("DvhError");
      results->SetPlotComment("DvhError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC DVH");
      else
         sprintf(datastr, "Check PEC DVH");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ((Opt.dvh_num_pts > 0) && (Opt.dvh_num_pts <= 500))
      {
         results->SetNumPts(Opt.dvh_num_pts);
         looplimit = Opt.dvh_num_pts;

         //Set up measurement step
         if ( Opt.dvh_num_pts > 1 )
            step = ((Opt.dvh_high_pt - Opt.dvh_low_pt) / (Opt.dvh_num_pts - 1));
         else
            step = 0;
      }
      else
         looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step;    

      //Force all pins to static HIGH level
      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_HIGH_NO_LOAD, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_HIGH, "", __FILE__, __LINE__ );

      connect_pins(test_pins, DCL, 0.005, __FILE__, __LINE__, FALSE );                        

      if (Opt.guardband < 100)
         sprintf(gbstr, "  Guardband = %d%c", Opt.guardband, 0x25);
      else
         sprintf(gbstr, " ");

      //loop through all check/verify points
      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;

         setval = Opt.dvh_low_pt + step * loop;
	 
	 if( (setval > OVI_MAX_VOLTAGE) && (Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) )  setval = OVI_MAX_VOLTAGE;
    
//	 tb_DRVStart = Opt.dvh_high_pt;
	 dvh_val = setval;
	 //make sure test points are valid
	 /*dvh_val*/  if( dvh_val >= dvh_max )  dvh_val = dvh_max;
	 /*dvh_val*/  if( dvh_val <= dvh_min )  dvh_val = dvh_min;
	 dvl_val = dvh_val-Opt.dvh_dvl_diff;
	 /*dvl_val*/  if( dvl_val >= dvl_max )  dvl_val = dvl_max;
	 /*dvl_val*/  if( dvl_val <= dvl_min )  dvl_val = dvl_min;
//         tb_setval = dvh_val; //TestBay Variable
	 

         levels(test_pins, dvl_val, dvh_val, TR_NO_FLOAT, TR_NO_FLOAT,
                0,0,0,0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);


//         tb_dvhdvlDiff = Opt.dvh_dvl_diff;

         sprintf(datastr,"DVH @ %4.2f V", dvh_val);
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( dvh_val );
         Logger.setUpper( max_limit = dvh_val + GetDriveAcc(dvh_val, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
         Logger.setLower( min_limit = dvh_val - GetDriveAcc(dvh_val, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable

         //If using the PPMU, take the measurements here, otherwise the pins are
         //measured in the loop below
         if (!Opt.useSerialMeas)
         {
	    //	    cout<<"using PPMU..."<<endl;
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
         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
            pin = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xF, 0);  //Close PE and MEAS relays

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = dvh_val;
            tst_rslt = PASS;

            if (EVt_CONNECTED_TO_TESTER == FALSE)
               results->data[loop][pinTC] = dvh_val;
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
			//			cout<<"using PMU..."<<endl;
                     if (Opt.boardType == Pec_HV)
                        results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 16.0);
                     else
                        results->data[loop][pinTC] = MeasureVoltageAdc(pin, 6.5, PMU_MeasDelay, -2.5, 7.0);
                     break;
                     case MeasUsingDmm:
			//			cout<<"using DVM..."<<endl;
                     results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                     break;
                  }
               }
               else
                  results->data[loop][pinTC] = ppmu_meas[pin_index];
            }

            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_Drv1);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsDrv1, sizeof(LoopDefsDrv1)/sizeof(LoopDefsDrv1[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_Drv1);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsDrv1, sizeof(LoopDefsDrv1)/sizeof(LoopDefsDrv1[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xA, 0);  //open PE and MEAS relays
         }// for pin_index

         Logger.incrementTestID(testPointInc);
      }// loop

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE );

//****************************
////  DVL CHECKER/VERIFY
//****************************
      DiagMaxLineFilter::create()->reset();               

      results->SetFileName("DvlError");
      results->SetPlotComment("DvlError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC DVL");
      else
         sprintf(datastr, "Check PEC DVL");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ( (Opt.dvl_num_pts > 0) && (Opt.dvl_num_pts <= 500) )
      {
         results->SetNumPts(Opt.dvl_num_pts);
         looplimit = Opt.dvl_num_pts;
         if ( Opt.dvl_num_pts > 1 )
            step = ((Opt.dvl_high_pt - Opt.dvl_low_pt) / (Opt.dvl_num_pts - 1));
         else
            step = 0;
      } else
         looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step;    

      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_LOW, "", __FILE__, __LINE__ );
      connect_pins(test_pins, DCL, 0.005, __FILE__, __LINE__, FALSE );

      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;

         setval = Opt.dvl_low_pt + step * loop;
	 if( (setval > OVI_MAX_VOLTAGE) && (Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) )  setval = OVI_MAX_VOLTAGE;

//         tb_DRVStart = Opt.dvl_high_pt;
	 dvl_val = setval;
 
	 //make sure test point is valid
	 /*dvl_val*/  if( dvl_val >= dvl_max )  dvl_val = dvl_max;
	 /*dvl_val*/  if( dvl_val <= dvl_min )  dvl_val = dvl_min;
	 dvh_val = dvl_val+Opt.dvh_dvl_diff;
	 /*dvh_val*/  if( dvh_val >= dvh_max )  dvh_val = dvh_max;
	 /*dvh_val*/  if( dvh_val <= dvh_min )  dvh_val = dvh_min;

//         tb_setval = dvl_val; //TestBay Variable

         levels(test_pins, dvl_val, dvh_val, TR_NO_FLOAT, TR_NO_FLOAT,
                0,0,0,0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

         sprintf(datastr,"DVL @ %4.2f V", dvl_val);
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( dvl_val );
         Logger.setUpper( max_limit = dvl_val + GetDriveAcc(dvl_val, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
         Logger.setLower( min_limit = dvl_val - GetDriveAcc(dvl_val, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable

         if (!Opt.useSerialMeas)
         {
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

         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
	       tr_write_int(PERLY, ~pinTC, 0xF, 0);  //Close PE and MEAS relays

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = dvl_val;
            tst_rslt = PASS;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = dvl_val;
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                     if (Opt.boardType == Pec_HV)
                        results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 16.0);
                     else
                        results->data[loop][pinTC] = MeasureVoltageAdc(pin, 6.5, PMU_MeasDelay, -2.5, 7.0);
                     break;
                     case MeasUsingDmm:
                     results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                     break;
                  }
               }
               else
                  results->data[loop][pinTC] = ppmu_meas[pin_index];
            }

            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_Drv1);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsDrv1, sizeof(LoopDefsDrv1)/sizeof(LoopDefsDrv1[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_Drv1);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsDrv1, sizeof(LoopDefsDrv1)/sizeof(LoopDefsDrv1[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
 	       tr_write_int(PERLY, ~pinTC, 0xA, 0);  //open PE and MEAS relays

         }// for pin_index

         Logger.incrementTestID(testPointInc);
      }// loop

      current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE ); 

      levels(test_pins, 0.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT);

      Logger.displayFailPinList();
   }  //end pins>0

   if (results != NULL) delete results;

   return(Tst_result);
}
