////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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
// Module:  levels_CkVrf_SigGuard.cxx
//
// Purpose: External functions for levels checker/verification.
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_funcs.hxx>
#include "diagMaxLineFilter.hxx"

// Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

#if __NO_LONGER_USED__
//// ***************************************************************************************************////
//// ********************           Transmission Clamp  Debug loop defs                   **************////
//// ***************************************************************************************************////

static const char *BP_TC1 = {
   " At breakpoint for Programmable Load ISRC/ISNK/ Test. This test is used\n\
  to test the Current source / sink circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\
          next Current (I) value. Loop rolls around.\n\
	  so user can manually set all test levels\n\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          PPMU measure current (I) value on selected channel"

};

static boolean LoopTC1_a(int phase)
{

   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_TCStart + tb_step * tb_loop;

      diag_levels(tb_test_pins, -1, 0.0, -0.75, -0.25, TR_NO_FLOAT, 0, 0, -0, -0, 
             -0.5, TR_NO_FLOAT, tb_setval, TR_NO_FLOAT);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "All TCH Transmission Clamp Set to = %4.2fV\n",tb_setval);

   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}

static boolean LoopTC1_b(int phase)
{

   if ( phase == 1 ) {
      current_ppmu(tb_test_pins, 1.0e-3, 2.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      test_voltage_ppmu(tb_test_pins,
                        tb_min_limit,
                        tb_max_limit,
                        10.0,
                        numPpmuAvgs,
                        200.0e-3,
                        RSEQ,
                        EV_DONT_CARE,
                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_ppmu_meas[tb_pin_index]= tb_setval;

      tb_meas = tb_ppmu_meas[tb_pin_index];

      fprintf(stdout, "Channel %d Expected TCH Clamp Voltage  = %2.3f    measured = %2.3f\n",tb_pinTC,tb_setval, tb_meas);

      current_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}



static evR_DiagLoopDef LoopDefsTC1[] = {
   { "Loop1", LoopTC1_a},
   { "Loop2", LoopTC1_b}
};

static const char *BP_TC2 = {
   " At breakpoint for Programmable Load ISRC/ISNK/ Test. This test is used\n\
  to test the Current source / sink circuitry\n\n\
  Loop2 = Setect & Deselect Loop1 Button to set\n\
          next Current (I) value. Loop rolls around.\n\
	  so user can manually set all test levels\n\n\
  Loop3 = Select & Deselect Loop2 Button to have\n\
          PPMU measure current (I) value on selected channel"

};


static boolean LoopTC2_a(int phase)
{

   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_TCStart + tb_step * tb_loop;

      diag_levels(tb_test_pins, 0, 3, 1.0, 2.0, TR_NO_FLOAT, 0, 0, -0, -0, 2.75, tb_setval, TR_NO_FLOAT, TR_NO_FLOAT);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "TCL Transmission Clamp Set to = %4.2fV\n",tb_setval);

   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}


static boolean LoopTC2_b(int phase)
{

   if ( phase == 1 ) {
      current_ppmu(tb_test_pins, -1.0e-3, 2.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      test_voltage_ppmu(tb_test_pins,
                        tb_min_limit,
                        tb_max_limit,
                        10.0,
                        numPpmuAvgs,
                        200.0e-3,
                        RSEQ,
                        EV_DONT_CARE,
                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_ppmu_meas[tb_pin_index]= tb_setval;

      tb_meas = tb_ppmu_meas[tb_pin_index];

      fprintf(stdout, "Channel %d Expected TCL Clamp Voltage  = %2.3f    measured = %2.3f\n",tb_pinTC,tb_setval, tb_meas);

      current_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsTC2[] = {
   { "Loop1", LoopTC2_a},
   { "Loop2", LoopTC2_b}
};
#endif

//******************************************************************************

tm_rslt SignalGuardTest(Opt_struct &Opt)
{
   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
   unsigned const buflen=64;
   char gbstr[buflen];
   int looplimit;
   int pin_index = 0;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float step = 1.0;
//   float addGain = 1.0;
   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float PMU_MeasDelay = 10e-3;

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
      sprintf(bdname, "PECFX");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
	 Opt.useSerialMeas = TRUE;
      sprintf(bdname, "PECHV");
      if (Opt.Execution_Mode == Verification){
	 write_int(PEISRCTRMC, test_pins, 0xF300);  //set PGL currents used for clamps
	 write_int(PEISNKTRMC, test_pins, 0xF300);  //set PGL currents used for clamps
      }else{
	 write_int(PEISRCTRMC, test_pins, 0xBFFF);  //set PGL currents used for clamps
	 write_int(PEISNKTRMC, test_pins, 0xBFFF);  //set PGL currents used for clamps
      }
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
	 Opt.useSerialMeas = TRUE;
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
	 Opt.useSerialMeas = TRUE;
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured
   if ( test_pins.NumPins() > 0 )
   {
      diag_levels(test_pins, 0.0, 3.0, 1.0, 2.0, TR_NO_FLOAT, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);
      write_int(DCLCR, test_pins, 0x8000000); //enable clamps

      if (Opt.guardband < 100)
         sprintf(gbstr, "  Guardband = %d%c", Opt.guardband, 0x25);
      else
         sprintf(gbstr, " ");

      ////
      ////  TCH CHECKER/VERIFICATION
      ////
      DiagMaxLineFilter::create()->reset();
      results->SetFileName("TCHError");
      results->SetPlotComment("TCHError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC TCH");
      else
         sprintf(datastr, "Check PEC TCH");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ((Opt.tch_num_pts > 0) && (Opt.tch_num_pts <= 500))
      {
         results->SetNumPts(Opt.tch_num_pts);
         looplimit = Opt.tch_num_pts;
         if ( Opt.tch_num_pts > 1 )
            step = ((Opt.tch_high_pt - Opt.tch_low_pt) / (Opt.tch_num_pts - 1));
         else
            step = 0;
      }
      else
         looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step; 

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

      //loop through all check/verify points
      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;
         setval = Opt.tch_low_pt + step * loop;
//         tb_setval = setval;
//         tb_TCStart = Opt.tch_low_pt;
         Logger.setTarget( setval );
         Logger.setUpper( max_limit = setval + GetClampAcc( setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
         Logger.setLower( min_limit = setval - GetClampAcc( setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;
//         tb_min_limit = min_limit;
         sprintf(datastr,"TCH @ %4.2f V", setval); 
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }

         if (Opt.boardType == Pec_HV)
         {
            diag_levels(test_pins, -1, 0.0, -0.75, -0.25, TR_NO_FLOAT,
                   5.0e-3, 10.0e-3, -5.0e-3, -10.0e-3,
			-0.5, TR_NO_FLOAT, setval, TR_NO_FLOAT);
         }
         else
            diag_levels(test_pins, -1, 0.0, -0.75, -0.25, TR_NO_FLOAT,
                   0, 0, -0, -0, -0.5,
                   TR_NO_FLOAT, setval, TR_NO_FLOAT);

         write_int(PETCL, test_pins, Tcl_MIN);  

         if (!Opt.useSerialMeas)
         {
           current_ppmu(test_pins, 1.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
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

         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index;
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;

            if (Opt.useSerialMeas)
            {
            	connect_pins(pin, DCL, 0.005);
            }

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
            {
               if (Opt.useSerialMeas)
               {
                  if (Opt.boardType == Pec_HV)
                  {                // IVal,  IRng,  VRng, VlmiL, VLmiH, state, delay
                     current_pmu(pin, 0.001, 0.002, 15.5, -3.0,  15.5,  APPLY, 10e-3, __FILE__, __LINE__, FALSE );

                     switch(Opt.measInstr)
                     {
                        case MeasUsingPMU:
//                         if (Opt.boardType == Pec_HV)
//                            results->data[loop][pinTC] = MeasureVoltagePmu(pinTC, 15.0, PMU_MeasDelay, -2.0, 15.5);
//                         else
//                            results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.5, 15.5);
			   results->data[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                      break;
                        case MeasUsingDmm:
                        results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                        break;
                     }
                  }
                  else
                  {
                     current_pmu(pin, 0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
                     results->data[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                  }

                  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, __FILE__, __LINE__, FALSE);
               }
               else
                  results->data[loop][pinTC] =  ppmu_meas[pin_index];
            }

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            tst_rslt = PASS;

            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_TC1);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsTC1, sizeof(LoopDefsTC1)/sizeof(LoopDefsTC1[0]));
//               tb_DlogStr[0]='\0';
            }
            else if (Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_TC1);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsTC1, sizeof(LoopDefsTC1)/sizeof(LoopDefsTC1[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
            {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, pin, 0x2, 0);  //Open PE and Attn. Bypass relays
//                else
                  disconnect_pins(pin, DCL, 0.001);
            }
         }//end for(pin_index)

         Logger.incrementTestID(testPointInc);
      }  //for loop

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      ////
      ////  TCL CHECKER/VERIFICATION
      ////
      DiagMaxLineFilter::create()->reset();

      results->SetFileName("TCLError");
      results->SetPlotComment("TCLError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
//         sprintf(datastr, "%s TCL Verify", EV_NS(bdname));
         sprintf(datastr, "Verify PEC TCL");
      else
//         sprintf(datastr, "%s TCL Check", EV_NS(bdname));
         sprintf(datastr, "Check PEC TCL");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ((Opt.tcl_num_pts > 0) && (Opt.tcl_num_pts <= 500))
      {
         results->SetNumPts(Opt.tcl_num_pts);
         looplimit = Opt.tcl_num_pts;
         if (Opt.tcl_num_pts > 1)
            step = ((Opt.tcl_high_pt - Opt.tcl_low_pt) / (Opt.tcl_num_pts - 1));
         else
            step = 0; 
      }
      else
         looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step; 

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

      //loop through all check/verify points
      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
        
         write_int(PETCH, test_pins, Tch_MAX);
         setval = Opt.tcl_low_pt + step * loop;
//         tb_setval = setval;
//         tb_TCStart = Opt.tcl_low_pt;
         Logger.setTarget( setval );
         Logger.setUpper( max_limit = setval + GetClampAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
         Logger.setLower( min_limit = setval - GetClampAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;
//         tb_min_limit = min_limit;
         sprintf(datastr,"TCL @ %4.2f V", setval); 
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }

         if (Opt.boardType == Pec_HV)
            diag_levels(test_pins, 0, 3, 1.0, 2.0, TR_NO_FLOAT,
                   5.0e-3, 10.0e-3, -5.0e-3, -10.0e-3,
                   2.75, setval, TR_NO_FLOAT, TR_NO_FLOAT);
         else
            diag_levels(test_pins, 0, 3, 1.0, 2.0, TR_NO_FLOAT,
                   0, 0, 0, 0,
                   2.75, setval, TR_NO_FLOAT, TR_NO_FLOAT);

         if (!Opt.useSerialMeas)
         {
            current_ppmu(test_pins, -1.0e-3, 2.0e-3, Opt.PPCL_MIN, Opt.PPCH_MAX, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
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

         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index;
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;

            if (Opt.useSerialMeas)
            {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, pin, 0x3, 0);  //Close  PE and Attn. Bypass relays
//                else
                  connect_pins(pin, DCL, 0.005);
            }

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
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
//                         if (Opt.boardType == Pec_HV)
//                            results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 15.0, PMU_MeasDelay, -2.0, 15.5);
//                         else
//                            results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.5, 15.5);
			   results->data[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                        break;
                        case MeasUsingDmm:
                        results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                        break;
                     }
                  }
                  else
                  {
                     current_pmu(pin, -0.001, 0.002, 15.5, -3.0, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
                     results->data[loop][pinTC] =  measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                  }

                  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, __FILE__, __LINE__, FALSE);
               }
               else
                  results->data[loop][pinTC] =  ppmu_meas[pin_index];
            }

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            tst_rslt = PASS;

            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_TC2);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsTC2, sizeof(LoopDefsTC2)/sizeof(LoopDefsTC2[0]));
//               tb_DlogStr[0]='\0';
            }
            else if (Tst_result != FAIL)
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_TC2);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsTC2, sizeof(LoopDefsTC2)/sizeof(LoopDefsTC2[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
            {
//                if (Opt.boardType == Pec_HV)
//                   tr_write_int(PERLY, pin, 0x2, 0);  //Open  PE and Attn. Bypass relays
//                else
                  disconnect_pins(pin, DCL, 0.001);
            }
         }  //pin loop

         Logger.incrementTestID(testPointInc);
      }  //measurement loop

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ ); //--mk
      //      diag_levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
      //       TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
//       if ( !(Opt.boardType == Pec_FX) )
// 	 write_int(DCLCR, test_pins, 0xC000000); //disable clamps
      Logger.displayFailPinList(); 
   }  //end pins>0

   if (results != NULL)
      delete results;

   return(Tst_result);
}  //end SignalGuardTest     

//// ***************************************************************************************************////
//// ********************              Transmission Clamps (end)                 ***********************////
//// ***************************************************************************************************////
