//********************************************************************************************
//**                                                                                        **
//**                         Path Resistance Tests                                          **
//**                                                                                        **
//********************************************************************************************
#include "peic_diag_funcs.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"

#if !defined(diagCriteria_hxx)
#include <diagCriteria.hxx>
#endif

#if !defined(TESTSCAPE_OBJ_HXX)
#include <testScape_obj.hxx>
#include "Source/IDrivers/Ovi/ViBoardEnums.h"
#endif


#include "diagMaxLineFilter.hxx"

#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace DCV;

tm_rslt PathResistanceTest(PecVerOpt_struct PecVerOpt){

// | Description:  This test measures path and relay resistance of the following traces and relays on the PEC:
// |               1) Pin Driver-PPMU - Measures resistance of Pin Driver Output Resistance, DCL, MEAS and PPMU relays and traces per pin
// |               2)(disabled) OVI-Analog1-Analog3-OVI - Measures resistance of Analog1 and Analog3 relays and traces to OVI per board
// |               3) OVI-Analog1-CalForceHi-OVI - Measures resistance of CalForceHi and Analog1 relays and traces to OVI per board
// |               4) PPMU[0] to PPMU[x] over Bus Connect line - measures resistance of PPMU and Bus Connect relays and traces per pin
// |               0) (disabled) DCL Load-PPMU - Uses DCL Load to eliminate pin driver output resistance variation and measure only relay/trace resistance
// |
// |-------------------------------------------------------------------------------------------
 
   static const int   OPEN = 0, CLOSE = 1;
   TestscapeObjs      fx1;
   float	      expect = 0.0;
   float	      guardband = PecVerOpt.Guardband;//FLOAT(0.20);  // 20%
   double             resistance=0.0;
   char               datastr[1024];
   char               teststr[1024];
  
   int	       	      /*channel = 0,*/ num_pins = 0, pin_index = 0, pinTC = 0;   
   //int                relay_stress_cycles = 0;
   int                pec_slot = 0, ovi_slot = 0;
   float              value[MAX_TESTER_PINS_ARRAYSIZE];                 
   std::vector<ev_multi_float> ppmu_meas1;
   ppmu_meas1.resize(MAX_TESTER_PINS_ARRAYSIZE);
   std::vector<ev_multi_float> ppmu_meas2;
   ppmu_meas2.resize(MAX_TESTER_PINS_ARRAYSIZE);
   double             v1[MAX_TESTER_PINS_ARRAYSIZE], v2[MAX_TESTER_PINS_ARRAYSIZE];
   EV_Pgid            pin, test_pins = PecVerOpt.test_pins;
   float              min_limit = -2.0, max_limit = 7.0, result = 0.0;

   XS_VerifyPinGroup(test_pins);

// SETUP TEST LIMITS ----------------------------------------------------------
//     const float               limit_test1_hi=52.00;         // Roger's new adjusted value 11/07/05
//   const float               limit_test1_hi=53.00;         // Changed to higher limit on 1-26-06
   const float               limit_test1_hi=54.00;         // Changed for ppmu sense relay removal 6/20/2006
   const float               limit_test1_lo=45.0;          // Set so that un-cal'ed system does not fail
   const float               limit_test2_hi=5.796+2.604;         // (5.52*1.05 - Calculated * un-cal factor) + Good_Cpk_Offset 
   const float               limit_test2_lo=-0.72;     
   const float               limit_test3_hi=5.796+1.904;         // (5.52*1.05 - Calculated * un-cal factor) + Good_Cpk_Offset 
   const float               limit_test3_lo=-1.40;      
   //const float               limit_test4_hi=1.299;         // 1.12*1.16 - Calculated * un-cal factor - Maximum set for pin 1 to pin 15 measurement//
   float                     limit_test4_hi=1.50;         // Roger's new maximum adjusted value 11/07/05, scaling limit used
   float                     limit_test4_lo=0.001;         

   const float               limit_test0=1;                // Not Used (test not run)
   
   dcv_PinFilter     PinFilter;

   //relay_stress_cycles=25;

   DiagCriteriaFlt   Logger;
   // Logger.set(PercentError); obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
//    Logger.setTestIDIncrement(0);

   num_pins  = test_pins.NumPins();//pec.head->NumValidPins();
   
   if(num_pins > 0) {//if(num_pins > 0)
   
// START TEST ------------------------------------------------------------    
      
      tm_rslt  tstResult = NO_TEST, pinResult = NO_TEST;

////////////////////
// RESET hardware //
////////////////////////////////////////////////////////////////////////////////
      // Reset all voltages
      levels(test_pins, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Clear all the relays
      write_int(PERLY, test_pins, 0xAA);
      write_int(PECAL, test_pins, 0x2AA00);  
////////////////////////////////////////////////////////////////////////////////
      
// #if defined(SKIP_TEST)
// ////////////////////////////////////////////////////////////////////////////////
// //   TEST #0 - DCL/MEAS/PPMU RELAY RESISTANCE TEST USING PIN DRIVER LOAD
// //   a) DCL DRIVE 0V - PPMU Force 20mA to DCL Load. DCL Load Source 20mA, Measure voltage with PPMU
// //   b) DCL DRIVE 0V - PPMU Force -20mA to DCL Load. DCL Load Sink 20mA, Measure voltage with PPMU
// //   R=(v1-v2)/(i1-i2)
// ////////////////////////////////////////////////////////////////////////////////
      
//       sprintf (testNameBuff,"PecFx DCL to PPMU Path Resistance Test");
      
//       // Set drivers to HIZ
//       set_pins(test_pins, LS_OFF );//driver off
//       pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_NC, NO_TERMINATION );
      
//       // Reset all voltages
//       levels(test_pins, -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
//       //////////////////////////////////////////////////////////////////////
//       // STAGE A - DCL FORCE 0V - PPMU Force 20mA to DCL Load. DCL Sink 20mA, measure voltage with PPMU
//       //////////////////////////////////////////////////////////////////////
      
//       // STRESS RELAYS 
      
//       for (int ss=0; ss<relay_stress_cycles; ss++)  // Note: Relay open/close time spec = 0.250ms
//       {
//          // Connect all channels DCL output to the PPMU. 
//          connect_pins(test_pins, DCL_RELAY, 0.001 ); 
//          connect_pins(test_pins, MEAS_RELAY, 0.001 ); 
//          connect_pins(test_pins, PPMU_RELAY, 0.004 ); 
         
//          // Disconnect all channels DCL output to the PPMU. 
//          disconnect_pins(test_pins, DCL_RELAY|MEAS_RELAY|PPMU_RELAY, 0.004 ); 
//       }
      
//       // Connect all channels DCL output to the PPMU. 
//       connect_pins(test_pins, DCL_RELAY|MEAS_RELAY|PPMU_RELAY, 0.004 ); 
      
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
//       // Set load to source current, Vdut>Vcom
//       levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0.020, 0.020, -0.020, -0.020, -1.5, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
//       // Enable driver to drive 0V
//       set_pins(test_pins, LS_HIGH );//driver on
//       pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_NC, NO_TERMINATION );
      
//       // Enable DCL LOAD on all pins
//       if(1){
//          // Reset Pin Iterator
//          i.Start();
         
//          // Enable all pin write
//          fx1.WriteInt32Register(CBALL, 3);
         
//          // Write to DCL Control register to enable load on all pins
//          //fx1.WriteInt32Register(DCLCR, i.Pin(), 0x8); //LDDIS=0, LDCAL=X, LLEAK=X
//          fx1.WriteInt32Register(DCLCR, i.Pin(), 0xB); //LDCAL=1, LDDIS=0, LLEAK=X
         
//          // Disable all pin write
//          fx1.WriteInt32Register(CBALL, 2);
         
//          // Reset Pin Iterator
//          i.Start();
//       }
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
      
//       // Setup the PPMU to force current measure voltage, sink current
//       fx1.ppmuSet_I_Measure_V (test_pins, FX1_PPMU_I_RANGE_25MA, float(0.020), -2.0, 7.0);
      
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
//       // Measure current with PPMU
//       fx1.ppmuMeasure(test_pins, ppmu_meas1); 
      
      
//       //////////////////////////////////////////////////////////////////////
//       // STAGE B - DCL DRIVE 0V - PPMU Force -20mA to DCL Load. DCL Load Sink 20mA, Measure voltage with PPMU
//       //////////////////////////////////////////////////////////////////////
      
//       // Set DCL load to sink current (Vdut<Vcom)
//       levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0.020, 0.020, -0.020, -0.020, 1.5, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
//       // Setup the PPMU to force current measure voltage, source current
//       fx1.ppmuSet_I_Measure_V (test_pins, FX1_PPMU_I_RANGE_25MA, float(-0.020), -2.0, 7.0);
      
//       EVt_delay (20e-3, "", __FILE__, __LINE__);
      
//       // Measure voltage with PPMU
//       fx1.ppmuMeasure(test_pins, ppmu_meas2); 
      
      
//       ////////////////////////////////////////////////////////////////////////////////
//       // Reset hardware
//       ////////////////////////////////////////////////////////////////////////////////
      
//       // Reset ppmu, dcl
//       fx1.ppmuSet_V_Measure_I (test_pins, FX1_PPMU_I_RANGE_25MA, 0.0);
//       set_pins(test_pins, LS_OFF );//driver off
//       pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_NC, NO_TERMINATION ); 
      
//       // Test is complete, now its time to reset voltages and relays.
//       levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0.0, 0.0, -0.0, -0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
//       // Open all of the relays used in this checker.
//       connect_pins(test_pins, DCL_RELAY|MEAS_RELAY|PPMU_RELAY, 0.002 ); 
      
//       // Clear all the relays
//       disconnect_pins(test_pins, DCL_RELAY|MEAS_RELAY|PPMU_RELAY, 0.002 ); 
      
//       //////////////////////////////////////////////////////////////////////
//       // Calculate and OUTPUT RESULTS
//       //////////////////////////////////////////////////////////////////////
//       for (i.Start(); !i.Done(); i.Next())
//       {
//          // channel number is a good to have for debugging. i.Pin() is hard to read.
//          channel = i.Pin().GetTCNum(); 
//          sprintf (slotNumBuff, "PecFx in SLOT %d, CH %d", fx1.getSlotForPin (i.Pin()), channel%16);	
//          sprintf (testNameBuff,"DCL/MEAS/PPMU Relay Path Resistance (V1=%.3fV, V2=%.3fV)",ppmu_meas1[i.PinIndex()][1],ppmu_meas2[i.PinIndex()][1]);
//          resistance=((ppmu_meas1[i.PinIndex()][1]-ppmu_meas2[i.PinIndex()][1])/(0.020-(-0.020)));
//          //resistance=(results[i.PinIndex()][1]/(0.0015));
//          if (resistance>limit_test0) intTestStatus=CCV_FAILED;
//          if (resistance<0.01) intTestStatus=CCV_FAILED;
//          tester->DLog(AUTONUM, testNameBuff,resistance , 0.01, limit_test0, U_Ohms, slotNumBuff);
//       }
      
//       ////////////////////////////////////////////////////////////////////////////////
//       // OUTPUT FINAL TEST RESULT
      
//       if (intTestStatus == CCV_PASSED)
//          sprintf (testNameBuff, "PecFx DCL to PPMU Path Resistance Test PASSED");
//       else
//       {
//          tester->SetFailed();
//          testStatus = CCV_FAILED;
//          sprintf (testNameBuff, "PecFx DCL to PPMU Path Resistance Test FAILED");
//       }
      
//       tester->DLog(AUTONUM, testNameBuff, cardNameBuff);
//    }   
// #endif
   
      int loop_cnt = 0;
      int num_loops = (PecVerOpt.Factory_Relay_Test) ? PecVerOpt.Relay_loop_count : 1;

      //Create and presize virtual double array
      VDouble2dArray res_data(BASE_SHMINFO, 0);
      res_data.PreSize(PINS_PER_TPA, MAX_RELAY_LOOP);

   if(PecVerOpt.boardType == Pec_FX)
   {
////////////////////////////////////////////////////////////////////////////////
//   TEST #1 - Driver output, DCL/MEAS/PPMU RELAY RESISTANCE TEST - DRIVE VIA DCL
//   a) Drive 5V via DCL to PMU. Force nothing measure voltage with PPMU
//   b) Drive 5V via DCL to PMU. Force -25mA, measure voltage with PPMU
//   R=(v1-v2)/25mA
//   Note: DCL Output resistance is 50 +/- 1.0 Ohm
////////////////////////////////////////////////////////////////////////////////
      
      sprintf (datastr,"Check DCL to PPMU Path - Driver Impedance");
      sprintf (teststr,"DCL to PPMU");
  
      expect = 51.0;// limit_test1_lo + fabs(limit_test1_hi - limit_test1_lo) / 2;
      Logger.displaySubTitle(datastr);
      Logger.setTarget( expect );
      Logger.setUpper( limit_test1_hi );
      Logger.setLower( limit_test1_lo );
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(PecVerOpt.boardType));
      //      Logger.incrementTestID(1000);
      DiagMaxLineFilter::create()->reset();
      
      //////////////////////////////////////////////////////////////////////
      // RESET hardware
      //////////////////////////////////////////////////////////////////////

      if (PecVerOpt.Factory_Relay_Test)
         printf("  Running factory relay stress test for %d loops\n", num_loops);

      for (loop_cnt = 0; loop_cnt < num_loops; loop_cnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         if (PecVerOpt.Factory_Relay_Test/* && (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
            Logger.dlog_printf(".");
      // Set drivers to HIZ
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN ); 
      
      
#if DONT_USE_THIS
      // STRESS RELAYS 
      for (int ss = 0; ss < relay_stress_cycles; ss++) // Note: Relay open/close time spec = 0.250ms
      {  
         // Connect all channels DCL output to the PPMU. 
         write_int(PERLY, test_pins, 0xCC);  // Close MEAS and PPMU relays
         connect_pins( test_pins, DCL_RELAY, 0.004);
         
         // Disconect all channels DCL output to the PPMU. 
         write_int(PERLY, test_pins, 0x88);  // Open MEAS and PPMU relays
         disconnect_pins( test_pins, DCL_RELAY, 0.004);
      }
#endif
      
//////////////////////////////////////////////////////////////////////
// STAGE A - Drive 5V to PMU. Force 25mA, measure voltage with PPMU
//////////////////////////////////////////////////////////////////////
      
      // Connect all channels DCL output to the PPMU. 
      write_int(PERLY, test_pins, 0xCC);  // Close MEAS and PPMU relays
      connect_pins( test_pins, DCL_RELAY, 0.003);
      
      // Initialize all voltages
      levels(test_pins, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Enable driver to drive high
      set_pins(test_pins, LS_HIGH );
      pin_mode(test_pins, EV_DRIVER_DRON, EV_STROBE_MASK, LOAD_OFF_PIN );
      
       // Setup the PPMU to be a voltmeter for this test.
      current_ppmu(test_pins, 25.0e-3, 25.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 4e-3, ev_MinorId::NIL, __FILE__, __LINE__);

      // Measure voltage with PPMU
      test_voltage_ppmu(test_pins,
                        min_limit,
                        max_limit,
                        8.0,
                        numPpmuAvgs,
                        50.0e-3,
                        OO_NC,
                        EV_DONT_CARE,
                        ppmu_meas1.data(),
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);
      
      
//////////////////////////////////////////////////////////////////////
// STAGE B - Drive 5V to PMU. Force -25mA, measure voltage
//////////////////////////////////////////////////////////////////////
      
      // Setup the PPMU to force current measure voltage
      current_ppmu(test_pins, -25.0e-3, 25.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 4e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      
      // Measure voltage with PPMU
      test_voltage_ppmu(test_pins,
                        min_limit,
                        max_limit,
                        8.0,
                        numPpmuAvgs,
                        50.0e-3,
                        OO_NC,
                        EV_DONT_CARE,
                        ppmu_meas2.data(),
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);

      current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;
         pin   = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();
         
         if (EVt_CONNECTED_TO_TESTER == FALSE)  value[pinTC] = expect;
         else
         {
            value[pinTC] = (float)(ppmu_meas1[pin_index] - ppmu_meas2[pin_index]) / 0.05;
            res_data[pinTC][loop_cnt] = value[pinTC];
         }
         
         if( !Logger.between(pinTC, teststr, value[pinTC], teststr) )
            tstResult = FAIL;
         else if(tstResult != FAIL)
            tstResult = PASS;
      }

      //////////////////
      // Reset system //
      ////////////////////////////////////////////////////////////////////////////////

      // Set driver to high impedance.
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, NO_TERMINATION );

      // Test is complete, now its time to reset voltages and relays.
      levels(test_pins, 0.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Open all of the relays used in this checker.
      write_int(PERLY, test_pins, 0x88);  // Open MEAS and PPMU relays
      disconnect_pins( test_pins, DCL_RELAY, 0.002);
      }  //loop count

      if (PecVerOpt.Factory_Relay_Test)
      {
         Logger.dlog_printf("\n");
         Logger.setTarget( 0.0 );
         Logger.setUpper( 0.5);  //SPR 121771 change upper limit from 200 to 500 milli-ohms per Wai-Kong
         Logger.setLower( 0.0 );
         double min_res, max_res;
         double val_slope, std_deviation, average_res;
         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

            pin   = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
            ProcessRepeatInfo(&res_data[pinTC][0], num_loops, &min_res, &max_res, &val_slope, &std_deviation, &average_res);

            if (!Logger.between(pinTC, "Resistance Measurement Spread", max_res - min_res))
               tstResult = FAIL;
            Logger.dlog_printf("    Channel %4d stats:  Min = %-.3f  Max = %-.3f  Spread = %-.3f  Std Dev = %-.3f  Ave = %-.3f\n",
                      pinTC, min_res, max_res, max_res - min_res, std_deviation, average_res);
         }
      }  //if Factory_Relay_Test
   }  //if PECFX

////////////////////////////////////////////////////////////////////////////////
// END OF TEST # 1 - Driver output, DCL/MEAS/PPMU RELAY RESISTANCE TEST - DRIVE VIA DCL
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//  TEST #2 - ANALOG 1 and ANALOG 3 RELAY TEST
//  a) Force 5V with OVI connected to Analog1, force nothing measure voltage with OVI connected to Analog3
//  b) Force 5V with OVI connected to Analog1, force -20mA measure voltage with OVI connected to Analog3
//  res=(v1-v2)/20mA
////////////////////////////////////////////////////////////////////////////////
      
//      intTestStatus = CCV_PASSED;
      expect = limit_test2_lo + fabs(limit_test2_hi - limit_test2_lo) / 2;

      sprintf (datastr,"Check Analog1 to Analog3 Impedance");
      sprintf (teststr,"Analog1 to Analog3");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( expect );
      Logger.setUpper( limit_test2_hi );
      Logger.setLower( limit_test2_lo );
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(PecVerOpt.boardType));
      //     Logger.incrementTestID(1000);
      DiagMaxLineFilter::create()->reset();
      
      // Clear all the relays
      fx1.disconnectRelays();
      
      // Init PPMU
      fx1.ppmuSet_V_Measure_I (test_pins, FX1_PPMU_I_RANGE_25MA, 0.0);
      
      // Set drivers to HIZ
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN );
      
#if DONT_USE_THIS
      // Stress Relays
      for (int ss=0; ss<relay_stress_cycles; ss++)  // Note: Relay open/close time spec = 0.250ms
      {         
         write_int(PECAL, test_pins, 0xF);  // Close Analog Bus #1 and #3 for the PecFx
         EVt_delay (4e-3, "", __FILE__, __LINE__);
         
         write_int(PECAL, test_pins, 0xA);  // Open Analog Bus #1 and #3 for the PecFx
         EVt_delay (4e-3, "", __FILE__, __LINE__);
      }
#endif
//If this delay is not here something causes an OVI driver error which
//in turn hoses the serial buss requiring a restart_tester -mpb- 2006/10/23
EVt_delay (4e-3, "", __FILE__, __LINE__);
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         if ((pinTC % 16) != 0) continue;	// Test one pin per board

         pec_slot = fx1.getSlotForPin (pin);

	 resistance=0;
         
         //channel = pinTC; 
         ovi_slot = ((pec_slot/32)*32) + 2;
         
         ///////////////////////////////////////////////////////////////////////////////////
         // CONNECT THE OVI TO THE PEC
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviConnectAnalog(ovi_slot,VI_CHAN1,VI_LOCAL); //connects to Analog 1
         fx1.oviConnectAnalog(ovi_slot,VI_CHAN2,VI_LOCAL);  //connects to Analog 3
         
         write_int(PECAL, pin, 0xF);  // Close Analog Bus #1 and #3 for the PecFx
         
         ///////////////////////////////////////////////////////////////////////////////////
         //a) Force 5V with OVI connected to Analog1, force nothing measure voltage with OVI connected to Analog3
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviSetVoltage (ovi_slot, 1, 5.0, 1e-3 , -1e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, 0,  7.0, -2.0); //ch2 // voltage clamps
         fx1.oviGateOn (ovi_slot,1);
         fx1.oviGateOn (ovi_slot,2);
         EVt_delay (10e-3, "", __FILE__, __LINE__);
         
         // Read the OVI  
         fx1.oviMeasureVoltage (ovi_slot, 2,  v1); // Test measurement is here. 
         
         ///////////////////////////////////////////////////////////////////////////////////
         // b) Force 5V with OVI connected to Analog1, force -20mA measure voltage with OVI connected to Analog3
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviSetVoltage (ovi_slot, 1, 5.0, 50e-3 , -50e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, -20e-3,  7.0, -2.0/*, VI_RANGE_50MA, VI_RANGE_16V*/); //ch2
         fx1.oviGateOn (ovi_slot,1);
         fx1.oviGateOn (ovi_slot,2);
         EVt_delay (10e-3, "", __FILE__, __LINE__);
         
         // Read the OVI
         fx1.oviMeasureVoltage(ovi_slot, 2, v2); // Test measurement is here. 
         
         // Compute resistance
         if (EVt_CONNECTED_TO_TESTER == FALSE)  resistance = (limit_test2_hi+limit_test2_lo)/2;
         else              resistance = ((v1[0] - v2[0]) / 20e-3);
         
         ///////////////////////////////////////////////////////////////////////////////////
         // Output results
         ///////////////////////////////////////////////////////////////////////////////////

	    if( !Logger.between(pinTC, teststr, resistance, teststr) )
            tstResult = FAIL;
         else if(tstResult != FAIL)
            tstResult = PASS;
         
         
         ///////////////////////////////////////////////////////////////////////////////////
         // Cleanup
         ///////////////////////////////////////////////////////////////////////////////////
         fx1.oviSetVoltage (ovi_slot, 1, 0, 50e-3, -50e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, 0, 7.0, -2.0); //ch2
         fx1.oviSetVoltage (ovi_slot, 2, 0, 50e-3, -50e-3); //ch2
         fx1.oviDisconnect(ovi_slot,1);
         fx1.oviDisconnect(ovi_slot,2);
         fx1.oviGateOff (ovi_slot, 1);
         fx1.oviGateOff (ovi_slot, 2);
         EVt_delay (5e-3, "", __FILE__, __LINE__);
         
         write_int(PECAL, pin, 0xA);  // Open Analog Bus #1 and #3 for the PecFx
      }  //pin loop

////////////////////////////////////////////////////////////////////////////////
// END OF TEST #2 - ANALOG 1 and ANALOG 3 RELAY TEST
////////////////////////////////////////////////////////////////////////////////

   
////////////////////////////////////////////////////////////////////////////////
//  TEST #3 - CAL BUS RELAY TEST
//  a) Force 5V with OVI connected to Analog1, force nothing measure voltage with OVI connected to CalForceHi
//  b) Force 5V with OVI connected to Analog1, force -20mA measure voltage with OVI connected to CalForceHi
//  res=(v1-v2)/20mA
////////////////////////////////////////////////////////////////////////////////
      
      sprintf (datastr,"Check Analog1 to CalForceHi Impedance");
      sprintf (teststr,"Analog1 to CalForceHi");
      expect = limit_test3_lo + fabs(limit_test3_hi - limit_test3_lo) / 2;
      Logger.displaySubTitle(datastr);
      Logger.setTarget( expect );
      Logger.setUpper( limit_test3_hi );
      Logger.setLower( limit_test3_lo );
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(PecVerOpt.boardType));
      //      Logger.incrementTestID(1000);
      DiagMaxLineFilter::create()->reset();
      
      
      // Clear all the relays
      fx1.disconnectRelays();
      
      // Init PPMU
      fx1.ppmuSet_V_Measure_I (test_pins, FX1_PPMU_I_RANGE_25MA, 0.0);
      
      // Set drivers to HIZ
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN);
      
#if DONT_USE_THIS
      // Stress Relays
      for (int ss=0; ss<relay_stress_cycles; ss++)
      {
         // Note: Relay open/close time spec = 0.250ms
         fx1.setPinRelay (test_pins, FX1_ABUS3, CLOSE, -1); // Analog Bus #3 for the PecFx.
         fx1.setPinRelay (test_pins, FX1_ABUS3, OPEN, -1); // Analog Bus #3 for the PecFx.
      }
#endif      
//If this delay is not here something causes an OVI driver error which
//in turn hoses the serial buss requiring a restart_tester -mpb- 2006/10/23
      EVt_delay (4e-3, "", __FILE__, __LINE__);

      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();
         if ((pinTC % 16) != 0) continue;	// Test one pin per board
         resistance = 0;

         //channel = pinTC;
         pec_slot = fx1.getSlotForPin (pin);

         ovi_slot = ((pec_slot/32)*32) + 2;//OviSlotForCageSlot (pec_slot);
         
         ///////////////////////////////////////////////////////////////////////////////////
         // CONNECT THE OVI TO THE PEC
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviConnectAnalog(ovi_slot,VI_CHAN1,VI_LOCAL); //connects OVI CH1 to Analog 1
         fx1.oviSetRelays(ovi_slot, 2, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION); //connects OVI CH2 to CalBusHi
         
         fx1.setPinRelay (pin, FX1_ABUS1, CLOSE, -1); // Analog Bus #1 for the PecFx.
         fx1.setPinRelay (pin, FX1_CALBUSHI, CLOSE, -1); // Cal Bus Hi relay on the PecFx.
         
         ///////////////////////////////////////////////////////////////////////////////////
         //a) Force 5V with OVI connected to Analog1, force nothing measure voltage with OVI connected to CalForceHi
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviSetVoltage (ovi_slot, 1, 5.0, 1e-3 , -1e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, 0,  7.0, -2.0); //ch2 // voltage clamps
         fx1.oviGateOn (ovi_slot,1);
         fx1.oviGateOn (ovi_slot,2);
         EVt_delay (10e-3, "", __FILE__, __LINE__);
         
         // Read the OVI  
         fx1.oviMeasureVoltage (ovi_slot, 2,  v1); // Test measurement is here. 
         
         ///////////////////////////////////////////////////////////////////////////////////
         // b) Force 5V with OVI connected to Analog1, force -20mA measure voltage with OVI connected to CalForceHi
         ///////////////////////////////////////////////////////////////////////////////////
         
         fx1.oviSetVoltage (ovi_slot, 1, 5.0, 50e-3 , -50e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, -20e-3,  7.0, -2.0/*, VI_RANGE_50MA, VI_RANGE_16V*/); //ch2
         fx1.oviGateOn (ovi_slot,1);
         fx1.oviGateOn (ovi_slot,2);
         EVt_delay (10e-3, "", __FILE__, __LINE__);
         
         // Read the OVI
         fx1.oviMeasureVoltage (ovi_slot, 2,  v2); // Test measurement is here. 
         
         // Compute resistance
         if (EVt_CONNECTED_TO_TESTER == FALSE)  resistance = (limit_test3_hi+limit_test3_lo)/2;
         else              resistance = ((v1[0] - v2[0]) / 20e-3);
         
         ///////////////////////////////////////////////////////////////////////////////////
         // Output results
         ///////////////////////////////////////////////////////////////////////////////////

	    if( !Logger.between( pinTC, teststr, resistance, teststr ))
            tstResult = FAIL;
         else if(tstResult != FAIL)
            tstResult = PASS;
         
         
         ///////////////////////////////////////////////////////////////////////////////////
         // Cleanup
         ///////////////////////////////////////////////////////////////////////////////////
         fx1.oviSetVoltage (ovi_slot, 1, 0, 50e-3, -50e-3); //ch1 // current clamps
         fx1.oviSetCurrent (ovi_slot, 2, 0, 7.0, -2.0); //ch2
         fx1.oviSetVoltage (ovi_slot, 2, 0, 50e-3, -50e-3); //need to put back in voltage mode
         fx1.oviSetRelays(ovi_slot, 2, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
         fx1.oviDisconnect(ovi_slot,1);
         fx1.oviDisconnect(ovi_slot,2);
         fx1.oviGateOff (ovi_slot, 1);
         fx1.oviGateOff (ovi_slot, 2);
         EVt_delay (5e-3, "", __FILE__, __LINE__);
         
         fx1.setPinRelay (pin, FX1_ABUS1, OPEN, -1); // Analog Bus #1 for the PecFx.
         fx1.setPinRelay (pin, FX1_CALBUSHI, OPEN, -1); // Cal Bus Hi relay on the PecFx.
      }  //pin loop

////////////////////////////////////////////////////////////////////////////////
// END OF TEST #3 - CAL BUS RELAY TEST
////////////////////////////////////////////////////////////////////////////////
   
////////////////////////////////////////////////////////////////////////////////
// TEST #4 - BUS CONNECT RELAY TEST
//  a) Drive 5V via PPMU on CH0 to bus connect line. Force nothing measure voltage with PPMU on CH 1-15
//  b) Drive 5V via PPMU on CH0 to bus connect line. Force -20mA, measure voltage with PPMU on CH 1-15
//  Res=(v1-v2)/20mA
////////////////////////////////////////////////////////////////////////////////
      
      sprintf (datastr,"Check Bus Connect Impedance");
      sprintf (teststr,"Bus Connect");
//       expect = 2.6;
      switch(PecVerOpt.boardType)
      {
      case Pec_FX:
// 	 limit_test4_hi=1.50;
	 limit_test4_lo=0.001;         
	 expect = 2.6;
	 break;
      case Pec_HV:
	 limit_test4_hi=2.50;
	 limit_test4_lo=-0.85;         
	 expect = 0.0;
	 break;
      case Pec_HS:
	 limit_test4_hi=3.0;
	 limit_test4_lo=-0.100;         
	 expect = 0.5;
	 break;
      case Pec_HD:
	 limit_test4_hi=3.0;
	 limit_test4_lo=0.001;         
	 expect = 0.5;
	 break;
      }
      
      Logger.displaySubTitle(datastr);
      Logger.setTarget( expect );
      Logger.setLower( limit_test4_lo );
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(PecVerOpt.boardType));
      //      Logger.incrementTestID(1000);
      DiagMaxLineFilter::create()->reset();
      
      EV_Pgid channel_pins;
      // Set drivers to HIZ
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN);
      
#if DONT_USE_THIS
      // Stress Relays
      int ss = 0;
      for( ss = 0; ss < relay_stress_cycles; ss++ )  // Note: Relay open/close time spec = 0.250ms
      {
         write_int(PERLY, test_pins, 0x30);  // Close Bus Relay for the PecFx
         EVt_delay (4e-3, "", __FILE__, __LINE__);
         write_int(PERLY, test_pins, 0x20);  // Open Bus Relay for the PecFx
         EVt_delay (4e-3, "", __FILE__, __LINE__);
      }
#endif      
      // Reset all voltages
      levels(test_pins, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Open all of the relays used in this checker.
      
//SPR 121771 - remove the looping on this test 
//      if (PecVerOpt.Factory_Relay_Test)
//         printf("  Running factory relay stress test for %d loops\n", num_loops);

//SPR 121771 - remove the looping on this test 
//      for (loop_cnt = 0; loop_cnt < num_loops; loop_cnt++)
//      {
//         if (PecVerOpt.Factory_Relay_Test && (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON))
//            printf(".");
      // Set driver to high impedance.

      set_pins(test_pins, LS_OFF );
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN);
      
      // Initialize all voltages
      levels(test_pins, 0.0, 5.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      int channel_index = 0;
      for (channel_index = 0; channel_index < dcv_PINS_PER_PE_HD; channel_index++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

	 channel_pins = PinFilter.GetChannelPins(test_pins, channel_index);
	 XS_VerifyPinGroup(channel_pins);

	 if( channel_pins.NumPins() < 1 )  break;

         if(channel_index == 0) {
            //////////////////////////////////////////////////////////////////////
            // STAGE A - Drive 5V via PPMU on CH 0 to bus connect line. Force   //
            //           nothing measure voltage with PPMU on CH 1-15           //
            //////////////////////////////////////////////////////////////////////
            
            // PPMU DRIVING
            // CONNECT RELAYS ON MASTER DRIVING CHANNEL 0
            write_int(PERLY, channel_pins, 0x30);  // Close Bus Relay for the PecFx
            
            // Force 5V via CH0 PPMU
            voltage_ppmu(channel_pins, 5.0, 5.0e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);
         }else{  //do slave channel groups in parallel
            
            // CONNECT RELAYS ON SLAVE CHANNEL
            write_int(PERLY, channel_pins, 0x30);  // Close Bus Relay for the PecFx
            connect_pins(channel_pins, PPMU, 0.025, ev_MinorId::NIL, __FILE__, __LINE__ ); 
            
            // Setup the PPMU to be a voltmeter on slave channel
            // Measure voltage with PPMU
            current_ppmu(channel_pins, 0.0, 2.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            test_voltage_ppmu(channel_pins,
                              min_limit,
                              max_limit,
                              8.0,
                              numPpmuAvgs,
                              50.0e-3,
                              OO_NC,
                              EV_DONT_CARE,
                              ppmu_meas1.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);
            current_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            
            
            //////////////////////////////////////////////////////////////////////
            // STAGE B -  Drive 5V via PPMU on CH 0 to bus connect line.        //
            //            Force -20mA, measure voltage with PPMU on CH 1-15     //
            //////////////////////////////////////////////////////////////////////
               
            // Setup the PPMU to force current measure voltage
            current_ppmu(channel_pins, -20.0e-3, 25.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            
            // Measure voltage with PPMU
            test_voltage_ppmu(channel_pins,
                              min_limit,
                              max_limit,
                              8.0,
                              numPpmuAvgs,
                              50.0e-3,
                              OO_NC,
                              EV_DONT_CARE,
                              ppmu_meas2.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);
            
            current_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
            
            // DISCONNECT RELAYS ON SLAVE CHANNEL
            write_int(PERLY, channel_pins, 0x20);  // Open Bus Relay for the PecFx
            disconnect_pins(channel_pins, PPMU, 0.002, ev_MinorId::NIL, __FILE__, __LINE__ ); 

            // DATALOG RESULTS
            int32 real_channel=0;
            for(pin_index = 0; pin_index < channel_pins.NumPins(); pin_index++) {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;
               pin = channel_pins.GetPgid(pin_index);
               pinTC = pin.GetTCNum();

               real_channel = pinTC%16;
//                limit_test4_hi=(1.5-((15-real_channel)*0.040))*1.2; //bojan added 20% on 1/26/06
	       if(PecVerOpt.boardType == Pec_FX)
		  limit_test4_hi=(3.5-((15-real_channel)*0.040))*1.2; //added 2 ohm for ppmu sense relays removal(06/20/2006)
               Logger.setUpper( limit_test4_hi );

               if (EVt_CONNECTED_TO_TESTER == FALSE)
                  result = expect;
               else
               {
                  result = (float)(ppmu_meas1[pin_index] - ppmu_meas2[pin_index]) / 0.020;
                  res_data[pinTC][loop_cnt] = result;
               }
               
               pinResult = PASS;
               
               if( !Logger.between(pinTC, teststr, result, teststr) ){ 
                  tstResult = pinResult = FAIL;
               }else if(tstResult != FAIL)
                  tstResult = PASS;
               BreakPoint_Levels(pinResult, "Test Breakpoint");
            }//for(pin_index)
         }//slave channel
      }  //channel_index

      write_int(PERLY, test_pins, 0x2);  // Open Cal Bus Relay for the PecFx
      disconnect_pins(test_pins, PPMU_RELAY, 0.002, ev_MinorId::NIL, __FILE__, __LINE__ ); 
      
      //////////////////
      // Reset system //
      ////////////////////////////////////////////////////////////////////////////////
      // Set driver to high impedance.
      set_pins(test_pins, LS_OFF );
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, NO_TERMINATION);
      
      // Test is complete, now its time to reset voltages and relays.
      levels(test_pins, 0.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Clear all the relays
      write_int(PERLY, test_pins, 0xAA);
      write_int(PECAL, test_pins, 0x2AA00);
//      }  //loop count

//      if (PecVerOpt.Factory_Relay_Test)
//SPR 121771 - remove the looping on this test 
      if (0)
      {
         Logger.dlog_printf("\n");
         Logger.setTarget( 0.0 );
         Logger.setUpper( 0.5 );  //SPR 121771 change upper limit from 200 to 500 milli-ohms per Wai-Kong
         Logger.setLower( 0.0 );
         double min_res, max_res;
         double val_slope, std_deviation, average_res;
         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;
            if ((pin_index % 16) == 0)
               continue;  //Skip the first channel on each card as it's used above for the measure path.

            pin   = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
            ProcessRepeatInfo(&res_data[pinTC][0], num_loops, &min_res, &max_res, &val_slope, &std_deviation, &average_res);

            if (!Logger.between(pinTC, "Resistance Measurement Spread", max_res - min_res))
               tstResult = FAIL;
            Logger.dlog_printf("    Channel %4d stats:  Min = %-.3f  Max = %-.3f  Spread = %-.3f  Std Dev = %-.3f  Ave = %-.3f\n",
                      pinTC, min_res, max_res, max_res - min_res, std_deviation, average_res);
         }
      }  //if Factory_Relay_Test
////////////////////////////////////////////////////////////////////////////////
// END OF TEST #4 - BUS CONNECT RELAY TEST
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// TEST #5 - ANALOG2 and ANALOG4 RELAY TEST (sense relay connections)
//  a) Force 1V with OVI 1 connected to Analog1 and Analog2
//     Force 0mA with OVI 2 connected to Analog3 and Analog4
//     Measure Voltage with OVI1(v1) and Measure Voltage with OVI2(v2). 
//     delta1 = v1-v2.
//
//  b) Force 1V with OVI 1 connected to Analog1 and Analog2
//     Force 50mA with OVI 2 connected to Analog3 and Analog4
//     Measure Voltage with OVI1(v1) and Measure Voltage with OVI2(v2). 
//     delta2 = v1-v2. resAnalog24 = fabs(delta1-delta2)/50mA
//
///////////////////////////////////////////////////////////////////////////////
    if(PecVerOpt.boardType != Pec_FX){ //don't run on FX1 cards - Analog 2 and 4 relays do not exist

      //limits need to be determined
      expect = 0.0;
      float limit_hi =  1.0;
      float limit_lo = -1.0;

      double delta1 = 0.0, delta2 = 0.0, delta3 = 0.0, resAnalog24 = 0.0;

      sprintf (datastr,"Check Analog2 to Analog4 Impedance");
      sprintf (teststr,"Analog2 to Analog4");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( expect );
      Logger.setUpper( limit_hi );
      Logger.setLower( limit_lo );
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(PecVerOpt.boardType));
      DiagMaxLineFilter::create()->reset();
      
      // Clear all the relays
      fx1.disconnectRelays();
           
      // Set drivers to HIZ
      set_pins(test_pins, LS_OFF );//driver off
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN );
      
//If this delay is not here something causes an OVI driver error which
//in turn hoses the serial bus requiring a restart_tester -mpb- 2006/10/23
      EVt_delay (4e-3, "", __FILE__, __LINE__);
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         pec_slot = fx1.getSlotForPin (pin);

         if ((pinTC % 16) != 0) continue;

	 resistance=0;
         ovi_slot = ((pec_slot/32)*32) + 2;

         ///////////////////////////////////////////////////////////////////////////////////
	 // CONNECT THE OVIs TO THE PEC Analog Bus
	 ///////////////////////////////////////////////////////////////////////////////////
         
	 fx1.oviConnectAnalog(ovi_slot,VI_CHAN1, VI_REMOTE); //connects Analog 1 and 2
         fx1.oviConnectAnalog(ovi_slot,VI_CHAN2, VI_REMOTE); //connects Analog 3 and 4
         
	 write_int(PECAL, pin, 0xF);// Close Analog Bus #1 and #2 and, #3 and #4 on PEC	    
         
	 ///////////////////////////////////////////////////////////////////////////////////
	 // Force 1.0V  with OVI 1 connected to Analog1 and Analog2
	 // Force 0.0A  with OVI 2 connected to Analog3 and Analog4
	 // Measure voltage with OVI 1 and OVI 2	    
	 ///////////////////////////////////////////////////////////////////////////////////         
	 fx1.oviSetVoltage (ovi_slot, 1, 1.0, 70e-3 , -70e-3); //ch1 // 
	 fx1.oviSetCurrent (ovi_slot, 2, 0.0e-3,  7.0, -2.0); //ch2 //
	 // Add extra delay to avoid intermittent fail.
	 EVt_delay (5e-3, "", __FILE__, __LINE__);
	 fx1.oviGateOn (ovi_slot,1);
	 fx1.oviGateOn (ovi_slot,2);
	 EVt_delay (10e-3, "", __FILE__, __LINE__);	    
	 fx1.oviMeasureVoltage(ovi_slot, 1, v1);
	 fx1.oviMeasureVoltage(ovi_slot, 2, v2);
	 //printf("\n channel%d, v1 = %f\n",pinTC, v1[0]);
	 //printf("\n channel%d, v2 = %f\n",pinTC, v2[0]);
	 delta1 = fabs(v1[0] - v2[0]);

	 fx1.oviGateOff (ovi_slot, 1);
	 fx1.oviGateOff (ovi_slot, 2);
	 EVt_delay (5e-3, "", __FILE__, __LINE__);

	 ///////////////////////////////////////////////////////////////////////////////////
	 // Force 1V    with OVI 1 connected to Analog1 and Analog2
	 // Force 50mA  with OVI 2 connected to Analog3 and Analog4
	 // Measure voltage with OVI 1 and OVI 2	    
	 ///////////////////////////////////////////////////////////////////////////////////         
	 fx1.oviSetVoltage (ovi_slot, 1, 1.0, 70e-3 , -70e-3); //ch1 
	 fx1.oviSetCurrent (ovi_slot, 2, 50e-3,  7.0, -2.0); //ch2
	 // Add extra delay to avoid intermittent fail.
	 EVt_delay (5e-3, "", __FILE__, __LINE__);
	 fx1.oviGateOn (ovi_slot,1);
	 fx1.oviGateOn (ovi_slot,2);
	 EVt_delay (10e-3, "", __FILE__, __LINE__);	    
	 fx1.oviMeasureVoltage(ovi_slot, 1, v1);
	 fx1.oviMeasureVoltage(ovi_slot, 2, v2);
	 //printf("\n channel%d, v1 = %f\n",pinTC, v1[0]);
	 //printf("\n channel%d, v2 = %f\n",pinTC, v2[0]);
	 delta2 = fabs(v1[0] - v2[0]);

	 ///////////////////////////////////////////////////////////////////////////////////
	 // Calculate results
	 ///////////////////////////////////////////////////////////////////////////////////

	 //if sense relay is closed then Vdiff/Idiff = 0.1 Ohms;
	 //if sense relay is open then   Vdiff/Idiff = 1 Ohms to 2 Ohms;
	 resAnalog24 = fabs(delta1 - delta2) / 50.0e-3;
	 //	 printf("\n channel%d, analog24 resistance = %f\n", pinTC, resAnalog24);

         ///////////////////////////////////////////////////////////////////////////////////
         // Output results
         ///////////////////////////////////////////////////////////////////////////////////
	 if (!Logger.between(pinTC, teststr, resAnalog24,teststr))
	  //  if( !Logger.below( pinTC, teststr, resAnalog24, teststr))
	    tstResult = FAIL;
	 else if(tstResult != FAIL)
	    tstResult = PASS;

	 ///////////////////////////////////////////////////////////////////////////////////
	 // Cleanup
	 ///////////////////////////////////////////////////////////////////////////////////
	 fx1.oviSetVoltage (ovi_slot, 1, 0, 150e-3, -150e-3); //ch1 // current clamps
	 fx1.oviSetCurrent (ovi_slot, 2, 0, 7.0, -2.0); //ch2
	 fx1.oviSetVoltage (ovi_slot, 2, 0, 150e-3, -150e-3); //ch2
	 fx1.oviDisconnect(ovi_slot,1);
	 fx1.oviDisconnect(ovi_slot,2);
	 fx1.oviGateOff (ovi_slot, 1);
	 fx1.oviGateOff (ovi_slot, 2);
	 EVt_delay (5e-3, "", __FILE__, __LINE__);
	 write_int(PECAL, pin, 0xA);// Open Analog Bus #1, #2, #3, and #4 for the Pec
      }  //pin loop

      //////////////////
      // Reset system //
      //////////////////
      set_pins(test_pins, LS_OFF );
      pin_mode(test_pins, EV_DRIVER_DROFF, EV_STROBE_MASK, NO_TERMINATION);
      
      // Test is complete, now its time to reset voltages and relays.
      levels(test_pins, 0.0, 3.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );
      
      // Clear all the relays
      write_int(PERLY, test_pins, 0xAA);
      write_int(PECAL, test_pins, 0x2AA00);

    }
////////////////////////////////////////////////////////////////////////////////
// END OF TEST #5 - BUS CONNECT RELAY TEST
////////////////////////////////////////////////////////////////////////////////

   
   write_int(PPMUCR, test_pins, 0x2);//turn off go-nogo bit(fx1 object is setting it)
   Logger.displayFailPinList();
   return(tstResult);
   }//if (numPins > 0)
   return(NO_TEST);
}

