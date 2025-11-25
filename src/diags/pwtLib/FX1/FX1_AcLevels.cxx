// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author:      Mwangi Kanyi
// Module:      Levels PGL Checker
// Created:     05/31/05
//
//******************************************************************************************************
///////////////////////////////////////////////////////////////////////////////////

//      TR_DEBUG bit usage: 

//      LEVELS bits:
//        BIT_0:   create xyplots for data analysis
//        BIT_1:   Perform additional characterization tests
//        BIT_2:   Breakpoint before execution of search routine


///////////////////////////////////////////////////////////////////////////////////

#include "AcLevels.hxx"
#include "diagLoaders.hxx"
#include "diagLevels.hxx"
#include "PecThConfig.hxx"
#include "etic/EVe_TimeSearch.hxx"

using namespace DCV;

void runLevelsCheck(Vx6DiagContext& ctx) {
   AcLevels diag(ctx);
   diag.executeTest();
}

static float GetAcPGLAcc(int guardband)   //returns voltage error
//static float GetAcPGLAcc(float pglI, float r50ohm, int guardband)   //returns voltage error
{
//    const float driverAcc = 12.0e-3;
//    const float compAcc   = 15.0e-3;
   
//    if( pglI < 5.0e-3)
//       return((float)guardband/100 * (((fabs(pglI) * 0.005 + 25.0e-6) * r50ohm) + driverAcc + compAcc));
//    else
//       return((float)guardband/100 * (((fabs(pglI) * 0.005 + 100.0e-6) * r50ohm) + driverAcc + compAcc));
//       return((float)guardband/100 * 70.0e-3);  // -jnn- released R12.1.4 value
   return((float)guardband/100 * 85.0e-3);  //  -jnn- 050425 - Added about 20% margin to account for very unlinear dacs as per Wai-kong
}


// Execute test 

void AcLevels::executeTest() {
   XYPlotFile   *results = new XYPlotFile;
   int32        pin_index = 0, loop = 0, pinTC = 0;
   char         datastr[1024];
   char         filestr[1024];
   int          num_pins = 0;
   EV_Pgid      pin, test_pins;
   double       measured[4][MAX_TESTER_PINS_ARRAYSIZE];
   double       driveR[MAX_TESTER_PINS_ARRAYSIZE];
   boolean      tst_pass = TRUE;
   tm_rslt      DiagResult = NO_TEST;
   
   const float     loadI = 20.0e-3;
   const float     driveZoutTyp = 50.0;
   const float     driveZoutMax = 52.5;
   const float     driveZoutMin = 47.5;
   const float     TCL_MIN   = -2.0;
   const float     TCH_MAX   =  5.0;
   
   
   float guardband = ((GenericFloat_1 == TR_NO_FLOAT) ? 100.0 : GenericFloat_1);
   
   boolean  pinRslt[MAX_TESTER_PINS_ARRAYSIZE];
   int jj = 0;
   for(jj = 0; jj < MAX_TESTER_PINS; jj++) pinRslt[jj] = TRUE;
//   PinData results;

   
//START HERE
   DiagCriteriaFlt   Logger;
   DiagCriteriaFlt   Logger_2;
   // if( GenericBoolean_3 )  Logger.set(PercentError); // Obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test            ");
   Logger.setAttributeColumnWidth(28);
   Logger_2.set(FloatFormat);
   // if( GenericBoolean_3 )  Logger_2.set(PercentError); // Obsolete
   Logger_2.setTarget( 0.0 );
   Logger_2.setUpper( 0.035 * 0.01 * guardband); //noise spec (35mV)
   Logger_2.setLower( 0.00 );
   
   test_pins = pinInfo.pinGroup;
   num_pins = test_pins.NumPins();
   DiagMaxLineFilter::create()->reset();
   
   levels(test_pins, -1.18, 2.0, TR_NO_FLOAT, TR_NO_FLOAT, loadI, loadI, 
//   levels(test_pins, 0.5, 2.0, TR_NO_FLOAT, TR_NO_FLOAT, loadI, loadI, 
          -loadI, -loadI, 1.0, TCL_MIN, TCH_MAX, ev_MinorId::NIL, __FILE__, __LINE__);
   
   Logger.setTarget( driveZoutTyp );
   Logger.setUpper( driveZoutMax );
   Logger.setLower( driveZoutMin );
   
   EVt_delay (3e-3, "", __FILE__, __LINE__);// delay for level settling
   connect_pins(test_pins, DCL, 0.002 ); 
   set_pins(test_pins, LS_LOW );//driver low

   UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
   
   for( loop = 0; loop < 2; loop++ ) {//get V0 and V1
      switch( loop ) {
         case 0: // measure V0
         pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, ev_MinorId::NIL, __FILE__, __LINE__ ); 
         break;
         case 1: // measure V1
         pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, LOAD_ON_PIN, ev_MinorId::NIL, __FILE__, __LINE__ ); 
         break;
         default:
         break;
      }
      
      for( pin_index = 0; pin_index < num_pins; pin_index++ ) {
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
         
         if( UtlResourceManager->GetLegacyResourceType( pinTC ) == EVc_LogicPin ) {	
            current_pmu(pin, 0.0, 2e-6, 3.0, -1.5 , 1.5, APPLY, 3e-3, __FILE__, __LINE__, FALSE );
            measured[loop][pinTC] = measure_voltage_pmu (pin, 3.0, 3, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, __FILE__, __LINE__, FALSE );
         }
      }
   }	// end for(loop)
   //measure current
   set_pins(test_pins, LS_OFF );//driver off
   pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_NC, LOAD_ON_PIN, ev_MinorId::NIL, __FILE__, __LINE__ ); //driver OFF / load ON
   
   double pgl_I[MAX_TESTER_PINS_ARRAYSIZE];
   
   for( pin_index = 0; pin_index < num_pins; pin_index++ ) { // measure ISRC current
      pin = test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();
     
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
      
      pgl_I[pinTC] = 1.0;//initialize
      voltage_pmu(pin, -0.18, 2.0, -0.03, -0.028, 0.028, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);
//      voltage_pmu(pin, 1.5, 2.0, -0.03, -0.028, 0.028, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      if( UtlResourceManager->GetLegacyResourceType( pinTC ) == EVc_LogicPin ) {	
         pgl_I[pinTC] = -measure_current_pmu(pin, 0.030, 10, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__ );
      }
      
      // calculate impedance
      driveR[pinTC] = (measured[1][pinTC] - measured[0][pinTC]) / pgl_I[pinTC];//(V1 - V0)/pgl_I
      if( EVt_CONNECTED_TO_TESTER == FALSE ) {
         driveR[pinTC] = driveZoutTyp;
      }
      
      tst_pass = TRUE;
      
      if( !Logger.between( pinTC, "Output Impedance", driveR[pinTC] ) ) {
         DiagResult = FAIL;
         tst_pass = FALSE;
         pinRslt[pinTC] = FALSE;//don't run in subsequent tests
         BreakOnFail::create()->now("Halt After Fail!"); 
      } else if( DiagResult != FAIL )
         DiagResult = PASS;
      
      voltage_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, ev_MinorId::NIL, __FILE__, __LINE__);
   } //for(pin_index)...
   //end of driver output impedance check
   
   //GenericInt       = # of vectors
   //GenericInt_1     = # of tst points within range
   //GenericFloat     = pattern Timeout delay
   //GenericFloat_1   = guardband
   //GenericFloat_2   = start point for accuracy tests
   //GenericFloat_3   = stop point for accuracy tests
   //GenericFloat_4   = % of fails to "throw away" in search
   //GenericBoolean   = enable additional tests for testbay
   //GenericBoolean_1 = enable accuracy test datalog
   //GenericBoolean_2 = enable noise test datalog
   //GenericBoolean_3 = display error in % if TRUE
   
   boolean run_default = FALSE;
   if( (GenericFloat_2 == TR_NO_FLOAT)|| //start point undefined
       (GenericFloat_3 == TR_NO_FLOAT)|| //end point undefined
       (GenericInt_1   == TR_NO_INT) )   //number of test points undefined
      run_default = TRUE;
   
   int32  num_vectors = ((GenericInt == TR_NO_INT) ? 10000 : GenericInt); //GenericInt = # of vectors  
   int32  throw_away  = (int32)(((GenericFloat_4 == TR_NO_FLOAT) ? 0.0 : GenericFloat_4) * 0.01 * num_vectors); //% of fails to throw away during search
   int32  first_fail  = 2 + (throw_away);
   int32  last_pass   = (num_vectors * 2) - (throw_away);
   float  startI      = ((GenericFloat_2 == TR_NO_FLOAT) ? 0.0035 : GenericFloat_2);
   float  stopI       = ((GenericFloat_3 == TR_NO_FLOAT) ? 0.0065 : GenericFloat_3);
   
   int     num_points = ((GenericInt_1 == TR_NO_INT) ? 4 : GenericInt_1); // number of tst points within range
   float   patTimeout = ((GenericFloat == TR_NO_FLOAT) ? 0.01 : GenericFloat);
   int32   status[MAX_TESTER_PINS_ARRAYSIZE];
//   double  results[2][PINS_PER_TPA];
//   double  expected_cmp[MAX_TESTER_PINS_ARRAYSIZE];
   double  dvl_no_I    = 0.0;
   double  step_I      = 0.0;
   double  prog_PGL_I  = 0.0;
   double  exp_no_adj  = 0.0;
   int     loop_cnt    = 0, tst = 0, tst_pt = 0;
   int32   fail_cnt    = 0;
   double  mult        = 1.0;
   float   vref_v      = 0.0;
   double  tst_val[4]  = {100.0e-6, 4.8e-3, 5.2e-3, 14.0e-3};
//    int32   regs[1];//--mk
//    int32   timesets[1];  //--mk
//    regs[0] = PECVL; //--mk
//    timesets[0] = 0;//--mk
   if( run_default )  num_points = 4;
   DiagLoaders   load;
   BreakInTest::create()->now("Halt On Test Before Pattern Load !!!", 0);
   load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);
   BreakInTest::create()->now("Halt On Test After Pattern Load !!!", 0);
   TimeCalSearchOptions::create()->SetUseCalibratedValues(TRUE);   
   TimeCalSearchOptions::create()->SetPatternTimeout(patTimeout);   
   
   disconnect_pins(test_pins, PMU, 3.0e-3,  ev_MinorId::NIL, __FILE__, __LINE__);

   write_int(TSSMODE, test_pins, 0x300); //ignore stop on fail
   write_int(CPASOC, test_pins, 0x2710); //clear stop on modes      

//**************************
//Additional Test Start         
//**************************
   
   if( TR_DEBUG(LEVELS, BIT_1, FALSE) || GenericBoolean ){
      int add_loop = 0;
      levels(test_pins, -1.18, 2.0, -1.0, 1.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 2.0,
//      levels(test_pins, 0.0, 0.5, -1.0, 1.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 2.0,
             TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
      write_int(PETCH, test_pins, 0xFFF8);
      write_int(PETCL, test_pins, 0x0);
      
      for( add_loop = 0; add_loop < 5; add_loop++ ) {
         switch( add_loop ) {
            case 0: // measure DriveLo
            pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            sprintf(datastr, "Drive_Low_noise_measure");
            break;
            case 1: // measure DriveHi
            pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, DRIVE_HIGH_NO_LOAD, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            sprintf(datastr, "Drive_High_noise_measure");
            break;
            case 2: // PULL DOWN, Driver OFF
            pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_NC, PULL_DOWN_PIN, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            sprintf(datastr, "PullDown_DriverOff_noise_measure");
            break;
            case 3: // PULL UP, Driver OFF
            pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_NC, PULL_UP_PIN, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            sprintf(datastr, "PullUp_DriverOff_noise_measure");
            break;
            case 4: // NORMAL, Driver ON
            levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                   TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
            pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, NO_TERMINATION, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            sprintf(datastr, "NormalMode_DriveOn_noise_measure");
            break;
            default:
            break;
         }
         
         for( loop_cnt = 0; loop_cnt < 2; loop_cnt++ ) {  //find upper and lower limits for each test point
            fail_cnt = loop_cnt ? last_pass : first_fail;
            
            for( pin_index = 0; pin_index < num_pins; pin_index++ ) {
               pin = test_pins.GetPgid(pin_index);
               pinTC = pin.GetTCNum();   
               
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
               
               if(pinRslt[pinTC]){ //skip search if pin failed output impedance measurement   
                  dvl_no_I = measured[0][pinTC]; 
                  
                  if( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("Before Search");
                  
                  results->data[loop_cnt][pinTC] = CalibrationSearch(pinTC,	    // Search Pin
                                                                    PECVL,	    // Search Marker
                                                                    0,	    // Search Timeset
                                                                    FALSE,       // Set if compare muxed
                                                                    -2.0,        // Location of first attempt
                                                                    2.5,	    // Limit of search
                                                                    FALSE,	    // Set if drive muxed
                                                                    &status[0],  // return pass/fail result
                                                                    fail_cnt);   // How many fails to count
                  
               }
            }//for(pin_index)
         }// end for(loop)
         
         for( pin_index = 0; pin_index < num_pins; pin_index++ ) {
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();   
            
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
            
            if(pinRslt[pinTC]){ //skip search if pin failed output impedance measurement   
               tst_pass = TRUE;
               results->pin_passed[pinTC] = TRUE; 
               if( !Logger_2.between(pinTC, datastr, fabs(results->data[1][pinTC]-results->data[0][pinTC]))  ) {
                  DiagResult = FAIL;
                  tst_pass = FALSE;
                  results->pin_passed[pinTC] = FALSE; 
                  BreakOnFail::create()->now("Halt After Fail!"); 
               } else if( DiagResult != FAIL )
                  DiagResult = PASS;
            }
         }
         if( TR_DEBUG(LEVELS, BIT_0, FALSE) ){
            results->SetFileName(datastr);
            results->SetPlotComment(datastr);
            results->SetPlotMode(1); //noise plot
            results->CreateXYPlotFile();
         }              
      }//add_loop
   }//end Additional Test
   
   
   pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, LOAD_ON_PIN, ev_MinorId::NIL, __FILE__, __LINE__ ); //driver OFF / load ON
   levels(test_pins, -1.18, 2.0, TR_NO_FLOAT, TR_NO_FLOAT, loadI, loadI, 
//   levels(test_pins, 0.5, 2.0, TR_NO_FLOAT, TR_NO_FLOAT, loadI, loadI, 
          -loadI, -loadI, 1.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
   
   for( tst = 0; tst < 2; tst++ ) {  //do ISRC and ISNK
      mult = tst ? -1.0 : 1.0;
//      vref_v = tst ? -2.5 : 2.5;
      vref_v = tst ? -1.5 : 3.5;
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
             TR_NO_FLOAT, TR_NO_FLOAT, vref_v, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
      
      if( num_points > 1 )  step_I = ((stopI - startI) / (num_points - 1));
      else                  step_I = 0; 
      
      for( tst_pt = 0; tst_pt < num_points; tst_pt++ ) {
         if( run_default )  prog_PGL_I = tst_val[tst_pt];
         else  prog_PGL_I = startI + step_I * tst_pt;      

         if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
         
         levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, prog_PGL_I, prog_PGL_I, 
                -prog_PGL_I, -prog_PGL_I, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
         
         for( loop_cnt = 0; loop_cnt < 2; loop_cnt++ ) { //find upper and lower limits for each test point
            fail_cnt = loop_cnt ? last_pass : first_fail;
            
            for( pin_index = 0; pin_index < num_pins; pin_index++ ) {
               pin = test_pins.GetPgid(pin_index);
               pinTC = pin.GetTCNum();   
               
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
               
               if(pinRslt[pinTC]){ //skip search if pin failed output impedance measurement   
                  dvl_no_I = measured[0][pinTC];
                  
                  if( EVt_CONNECTED_TO_TESTER == FALSE ) {
                     dvl_no_I = -1.18;  driveR[pinTC] = driveZoutTyp;
//                     dvl_no_I = 0.5;  driveR[pinTC] = driveZoutTyp;
                  }
                  results->expected[0][pinTC] = dvl_no_I + (driveR[pinTC] * prog_PGL_I * mult); //error contribution due to cvh/cvl, dps, and pgl(isrc/isnk)    
                  exp_no_adj = dvl_no_I + (driveZoutTyp * prog_PGL_I * mult);
                  
                  if( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("Before Search");
                  
                  
                   results->data[loop_cnt][pinTC] = CalibrationSearch(pinTC,	    // Search Pin
                                                                     PECVL,	    // Search Marker
                                                                     0,	    // Search Timeset
                                                                     FALSE,       // Set if compare muxed
                                                                     -1.5,        // Location of first attempt
                                                                     2.0,	    // Limit of search
                                                                     FALSE,	    // Set if drive muxed
                                                                     &status[0],  // return pass/fail result
                                                                     fail_cnt);   // How many fails to count
                  
//                   results->data[loop_cnt][pinTC] = EyeSearch(pinTC,	    // Search Pin
//                                                              regs,	    // Search Marker
//                                                              timesets,	    // Search Timeset
//                                                              FALSE,       // Set if compare muxed
//                                                              -2.0,        // Location of first attempt
//                                                              1.0,	    // Limit of search
//                                                              FALSE,	    // Set if drive muxed
//                                                              &status[0],  // return pass/fail result
//                                                              fail_cnt);   // How many fails to count
                  if( EVt_CONNECTED_TO_TESTER == FALSE )  results->data[loop_cnt][pinTC] = results->expected[0][pinTC];
                  
                  if( GenericBoolean_1 )
                  {
                     Logger.setTarget( results->expected[0][pinTC] );
//                      Logger.setUpper( results->expected[0][pinTC] + GetAcPGLAcc(prog_PGL_I, driveR[pinTC], guardband) );
//                      Logger.setLower( results->expected[0][pinTC] - GetAcPGLAcc(prog_PGL_I, driveR[pinTC], guardband) );
                     Logger.setUpper( results->expected[0][pinTC] + GetAcPGLAcc((int) guardband) );
                     Logger.setLower( results->expected[0][pinTC] - GetAcPGLAcc((int) guardband) );
                     
                     if( loop_cnt )//upper/lower
                     {
                        results->SetPlotMode(3); //accuracy plot upper 
                        if( tst ){
                           sprintf(datastr, "upper ISNK @ %.4f", mult * prog_PGL_I);
                           sprintf(filestr, "AcLevels_accuracy_upper_ISNK_@_%.4f.xyp", mult * prog_PGL_I);
                        }else{
                           sprintf(datastr, "upper ISRC @ %.4f", mult * prog_PGL_I);
                           sprintf(filestr, "AcLevels_accuracy_upper_ISRC_@_%.4f.xyp", mult * prog_PGL_I);
                        }
                     }else{
                        results->SetPlotMode(2); //accuracy plot lower 
                        if( tst ){
                           sprintf(datastr, "lower ISNK @ %.4f", mult * prog_PGL_I);
                           sprintf(filestr, "AcLevels_accuracy_lower_ISNK_@_%.4f.xyp", mult * prog_PGL_I);
                        }else{
                           sprintf(datastr, "lower ISRC @ %.4f", mult * prog_PGL_I);
                           sprintf(filestr, "AcLevels_accuracy_lower_ISRC_@_%.4f.xyp", mult * prog_PGL_I);
                        }
                     }

                     tst_pass = TRUE;
                     results->pin_passed[pinTC] = TRUE; 
                     
                     if( !Logger.between(pinTC, datastr, results->data[loop_cnt][pinTC]) ) {
                        DiagResult = FAIL;
                        tst_pass = FALSE;
                        results->pin_passed[pinTC] = FALSE; 
                        BreakOnFail::create()->now("Halt After Fail!"); 
                     } else if( DiagResult != FAIL )
                        DiagResult = PASS;
                  }//GenericBoolean_1
               }//pinRslt
            }//pin_index
            
            if( TR_DEBUG(LEVELS, BIT_0, FALSE) ){
               results->SetFileName(filestr);
               results->SetPlotComment(filestr);
//                results->SetPlotMode(2); //accuracy plot
               results->CreateXYPlotFile();
            }                        
         }//loop_cnt - upper/lower
         
         if( GenericBoolean_2 ) {
            for( pin_index = 0; pin_index < num_pins; pin_index++ ) {
               pin = test_pins.GetPgid(pin_index);
               pinTC = pin.GetTCNum();   
               
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;         
               
               if(pinRslt[pinTC]){ //skip search if pin failed output impedance measurement   
                  
                  if( tst ){
                     sprintf(datastr, "ISNK @ %.4f noise", mult * prog_PGL_I);
                     sprintf(filestr, "AcLevels_noise_ISNK_@_%.4f.xyp", mult * prog_PGL_I);
                  }else{
                     sprintf(datastr, "ISRC @ %.4f noise", mult * prog_PGL_I);
                     sprintf(filestr, "AcLevels_noise_ISRC_@_%.4f.xyp", mult * prog_PGL_I);
                  }
                  
                  tst_pass = TRUE;
                  results->pin_passed[pinTC] = TRUE; 
                  if( !Logger_2.between(pinTC, datastr, fabs(results->data[1][pinTC]-results->data[0][pinTC]))  ) {
                     DiagResult = FAIL;
                     tst_pass = FALSE;
                     results->pin_passed[pinTC] = FALSE; 
                     BreakOnFail::create()->now("Halt After Fail!"); 
                  } else if( DiagResult != FAIL )
                     DiagResult = PASS;
               }
            }//pin_index
            if( TR_DEBUG(LEVELS, BIT_0, FALSE) ){
               results->SetFileName(filestr);
               results->SetPlotComment(filestr);
               results->SetPlotMode(1); //noise plot
               results->CreateXYPlotFile();
            }
         }//Boolean_2
      }//for(tst_pt)
   }//for(tst)
   delete results;
}
