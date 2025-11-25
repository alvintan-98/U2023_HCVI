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
// Module:  levels_CkVrf_PGL.cxx
//
// Purpose: External functions for levels checker/verification.
//
// History:
//          070131 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_CkVrf_PGL.hxx>
#include "diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;


#if __NO_LONGER_USED__
////***************************************************************************////            
////******    Programmable Loads ISRC  Debug loop defs                   ******////
////***************************************************************************////  
static const char *BP_PGL1 = {
   " At breakpoint for Programmable Load Current Source (ISRC) Test. This test is used\n\
  to test the Current source circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\n\
          next Current (I) value. Loop rolls around.\n\
	  so user can manually set all test set values\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          PPMU measure current (I) value on selected channel"

};

static boolean LoopPGL1_a(int phase)
{   
   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_LdStart + (tb_step * tb_loop);

      levels(tb_test_pins, 2.0, 5.0, 3.0, 4.0, tb_setval, tb_LRange, -tb_setval, -tb_LRange,
             0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "All Channels PGL Source Current (ISRC) Set to = %4.2fMA \n",tb_setval*1000);

   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}


static boolean LoopPGL1_b(int phase)
{
   if ( phase == 1 ) {
      voltage_ppmu(tb_test_pins, 0.0, 2.0, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU

      test_current_ppmu(tb_test_pins,-3.0,8.0,tb_setval,numPpmuAvgs,50e-3,OO_NC,EV_DONT_CARE,tb_ppmu_meas,ev_MinorId::NIL,__FILE__,__LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_ppmu_meas[tb_pin_index] = tb_setval;

      tb_meas =  tb_ppmu_meas[tb_pin_index];  

      fprintf(stdout, "Channel %d Expected Source Current = %2.3fMA    measured = %2.3fMA\n",tb_pinTC,tb_setval*1000, tb_meas*1000);

      voltage_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsPGL1[] = {
   { "Loop1",  LoopPGL1_a},
   { "Loop2",  LoopPGL1_b}
};
////***************************************************************************////            
////******    Programmable Loads ISNK Debug loop defs                    ******////
////***************************************************************************////  
static const char *BP_PGL2 = {
   " At breakpoint for Programmable Load Current Sink (ISNK) Test. This test is used\n\
  to test the Current sink circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\n\
          next Current (I) value. Loop rolls around.\n\
	  so user can manually set all test set values\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          PPMU measure current (I) value on selected channel"

};

static boolean LoopPGL2_a(int phase)
{   
   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_LdStart + (tb_step * tb_loop);

      levels(tb_test_pins, -1.0, 0.0, -0.75, -0.5, tb_setval, tb_LRange, -tb_setval, -tb_LRange,
             0.0, TR_NO_FLOAT, TR_NO_FLOAT);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "All Channels PGL Source (ISNK) Set to = %4.2fMA \n",tb_setval*1000);

   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}

static boolean LoopPGL2_b(int phase)
{   
   if ( phase == 1 ) {
      voltage_ppmu(tb_test_pins, 5.0, 5.0, APPLY, 10e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU

      test_current_ppmu(tb_test_pins,-3.0,8.0,tb_setval,numPpmuAvgs,20e-3,OO_NC,EV_DONT_CARE,tb_ppmu_meas,ev_MinorId::NIL,__FILE__,__LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_ppmu_meas[tb_pin_index] = tb_setval;

      tb_meas =  tb_ppmu_meas[tb_pin_index];  

      fprintf(stdout, "Channel %d Expected Sink Current = %2.3fMA    measured = %2.3fMA\n",tb_pinTC,tb_setval*1000, tb_meas*1000);

      voltage_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsPGL2[] = {
   { "Loop1",  LoopPGL2_a},
   { "Loop2",  LoopPGL2_b}
};


////***************************************************************************////            
////******    Programmable Loads VTRM / VREF            Debug loop defs  ******////
////***************************************************************************////  


static const char *BP_PGL3 = {
   " At breakpoint for Programmable Load VTRM/VREF Test. This test is used\n\
  to test the Commutation Voltage circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\
          next Voltage value. Loop rolls around.\n\
	  so user can manually set all test values\n\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          PPMU measure Voltage value on selected channel"
};

static boolean LoopPGL3_a(int phase)
{ 
   if ( phase == 1 ) {
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;
      tb_setval = (tb_LdStart + tb_step * tb_loop); 

      levels(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT,  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, tb_setval, TR_NO_FLOAT, TR_NO_FLOAT);               
      tb_loop = tb_loop + 1;

      fprintf(stdout, "All Channels Votage Set to = %4.2fV \n",tb_setval);      
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop1\n");
   } else {
   }
   return TRUE;
}


static boolean LoopPGL3_b(int phase)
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

      fprintf(stdout, "Channel %d Expected Voltage = %2.3fV    measured = %2.3fV\n",tb_pinTC,tb_setval,tb_meas);

      current_ppmu(tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
   } else if ( phase == 0 ) {
      fprintf(stdout, "End  Loop2\n");
   } else {
   }
   return TRUE;
}



static evR_DiagLoopDef LoopDefsPGL3[] = {
   { "Loop1",  LoopPGL3_a},
   { "Loop2",  LoopPGL3_b}
};
#endif

////***************************************************************************////            
////**************            Programmable Loads             ******************////
////***************************************************************************////  
tm_rslt PglTest(Opt_struct &Opt)
{
   struct evD_diag_setup {
      float start;
      float stop;
      int num_points;
   };

   evD_diag_setup LD_Setups = {
      Opt.pgl_low_pt, Opt.pgl_high_pt, Opt.pgl_num_pts    // Low current range(start, stop, num_points)
   }; 

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
   unsigned const buflen=64;
   char gbstr[buflen];
   int pin_index = 0;
   int looplimit = 0;
   int loop = 0;
//   int thloop = ev_ts->UserConfig.test_head;   
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   int32 pmuMeasRpts = 1000;
   float step(0.0);
   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
   float RLimit = 0.0;
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
   float LRange = 0.0;
//   float PMU_MeasDelay = 10e-3;

   DiagCriteriaFlt   Logger;
   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("A");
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
      sprintf(bdname, "PECHV");
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   if (test_pins.NumPins() > 0)
   {
//       levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

      boolean  useOvi = FALSE;
      boolean  usePpmu_FX2_HS_HV = FALSE;
      dcv_PinFilter measPinFilter;
      dcv_PinFilter testPinFilter;
      EV_Pgid measPins, measPin;
      EV_Pgid testPins;
      int32 cardPin(0), measPin1(0), measPin2(0), measPinTC(0);
      int32 maxCardPin(0);
      boolean measPin1_Found = FALSE;
      boolean measPin2_Found = FALSE;

//      if( (Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HD) || (Opt.boardType == Pec_HV) ) //use ovi
//       if (Opt.boardType == Pec_HV) //always use ovi
// 	 useOvi = TRUE;
//      else if ((!Opt.useSerialMeas) && ((Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HD)))
//      else
      if ((Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HD) || (Opt.boardType == Pec_HV))
      {
         usePpmu_FX2_HS_HV = TRUE;
         useOvi = FALSE;
         //try more averaging with OVI so force using OVI
//          useOvi = TRUE;
//          usePpmu_FX2_HS = FALSE;

         if( (Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HV) )
            maxCardPin = 16;
         else
            maxCardPin = 32;

         //Find first and second measure pins for new PPMU loop
         //on PECHS/FX2 cards
         for (cardPin = 0; cardPin < maxCardPin; cardPin++)
         {
            testPins = testPinFilter.GetChannelPins(test_pins, cardPin);
            if (testPins.NumPins() > 0)
            {
               if (!measPin1_Found)
               {
                  measPin1 = cardPin;
                  measPin1_Found = TRUE;
               }
               else if (!measPin2_Found)
               {
                  measPin2 = cardPin;
                  measPin2_Found = TRUE;
                  break;  //We've found both of our measure pins - we're outta here!
               }
            }
         }

         if (!measPin2_Found)
         {
            printf("Only one pin specified - using OVI to measure ISRC/ISNK\n");
            useOvi = TRUE;
         }
      }
      else
	 useOvi = Opt.useSerialMeas;

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      if(!usePpmu_FX2_HS_HV)
      if( (Opt.boardType == Pec_FX) || (Opt.boardType == Pec_HV) )
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
      else
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

      if (!Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
	 connect_pins(test_pins, DCL, 0.005);

      if ( (LD_Setups.num_points > 0) && (LD_Setups.num_points <= 500) )
      {
         results->SetNumPts(LD_Setups.num_points);
         looplimit = LD_Setups.num_points;
         if ( LD_Setups.num_points > 1 )
            step = ((LD_Setups.stop - LD_Setups.start) / (LD_Setups.num_points - 1));
         else
            step = 0;
      }
      else
         looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step; 
      LRange = LD_Setups.stop - 1e-3; 
//      tb_LRange = LRange;
      RLimit = 25e-3;//LRange * 1.2;  //2007/11/26 SPR 117466 25mA range per Wai-Kong -mpb- 

//      tb_LdStart= LD_Setups.start; 

      if (Opt.guardband < 100)
         snprintf(gbstr, sizeof(gbstr), "  Guardband = %d%c", Opt.guardband, 0x25);
      else
         snprintf(gbstr, sizeof(gbstr), " ");

      //////////////
      ////ISRC Ck/Ver
      //////////////
      DiagMaxLineFilter::create()->reset();

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC ISRC");
      else
         sprintf(datastr, "Check PEC ISRC");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      results->SetFileName("ISRCError");
      results->SetPlotComment("ISRCError");
      results->SetUnitsX("A");
      results->SetUnitsY("mA");

      connect_pins(test_pins, DCL, 0.005);

      //loop through all check/verify points
      for ( loop = 0; loop < looplimit; loop++ )
      {// for (loop = 0; loop < 2; loop++)
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		
//         tb_loop = loop;
         setval = LD_Setups.start + (step * loop); 
//         tb_setval = setval; //TestBay Variable
         sprintf(datastr,"ISRC @ %4.2f mA", setval*1000); 
         snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( setval );
         Logger.setUpper( max_limit = (setval + GetPGLAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode)) );
         Logger.setLower( min_limit = (setval - GetPGLAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode)) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable

	 if (!usePpmu_FX2_HS_HV)
	    levels(test_pins, 2.0, 5.0, 3.0, 4.0,
		   setval, LRange, -setval, -LRange,
		   5.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);

         if (usePpmu_FX2_HS_HV)
         {
            //SPR 125801 - For PECHS/FX2 cards it was decided that the PPMU should be
            //used to measure the load currents due to issues with the OVI sourcing 
            //current in the 5mA to 10mA range.  This code block will use the first
            //pin found to measure all other pins on a card and then the second pin found
            //will be used to measure the first.  This is done on a per-card basis so
            //we take advantage of parallel measurements
	     std::vector<ev_multi_float> ppmu_meas1;
	     ppmu_meas1.resize(MAX_TESTER_PINS_ARRAYSIZE);

            //Loop through all card pins and measure using the first card pin specified
            for (cardPin = 0; cardPin < maxCardPin; cardPin++)
            {
               if ( tr_sp->reset_flag != EVs_RUN_MODE )
               {
                  if (results != NULL)
                     delete results;
                  return NO_TEST;
               }

               if (cardPin == measPin1)
               {
                  measPins = measPinFilter.GetChannelPins(test_pins, measPin1);
                  XS_VerifyPinGroup(measPins);
                  continue;  //We've found the first measure pin, go to the next one
               }
               else
               {
                  //Set up to measure the current set of pins using the first measure pin
                  testPins = testPinFilter.GetChannelPins(test_pins, cardPin);
                  XS_VerifyPinGroup(testPins);
               }

               if (testPins.NumPins() > 0)
               {
                  //SETUP
                  read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)
		  levels(testPins, 2.0, 5.0, 3.0, 4.0,
			 setval, LRange, -setval, -LRange,
			 5.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
  		  if( (Opt.boardType == Pec_HV) )
 		     pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
 		  else
 		     pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

                  voltage_ppmu(measPins, 0.0, 25.e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
                  write_int(PERLY, testPins, 0xBF);  //Close BUS, MEAS and PE relay
                  write_int(PERLY, measPins, 0xFF);  //Close PPMU, BUS, MEAS and PE relay

                 //MEASURE
                  test_current_ppmu(measPins,
                                    -3.0,
                                    8.0,
                                    RLimit,
                                    numPpmuAvgs,
                                    50e-3,
                                    OO_NC,
                                    EV_DONT_CARE,
                                    ppmu_meas1.data(),
                                    ev_MinorId::NIL,
                                    __FILE__,
                                    __LINE__);

                  //TEAR-DOWN
                  voltage_ppmu(measPins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
                  write_int(PERLY, testPins, 0xAA);  //Open BUS, MEAS and PE relay
                  write_int(PERLY, measPins, 0xAA);  //Open BUS, MEAS and PE relay
		  levels(testPins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
			 0.0, LRange, 0.0, -LRange,
			 TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);

		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
		  
		  //For each measPin, transfer the measurement into the appropriate
                  //spot in the results array for the card pin being measured
                  for (pin_index = 0; pin_index < testPins.NumPins(); pin_index++)
                  {
                     pin   = testPins.GetPgid(pin_index); 
                     pinTC = pin.GetTCNum();

                     //Loop through test_pins to find out where in the final results matrix
                     //the current result goes.
                     for (int32 pinIndex2 = 0; pinIndex2 < test_pins.NumPins(); pinIndex2++)
                     {
                        measPin   = test_pins.GetPgid(pinIndex2); 
                        measPinTC = measPin.GetTCNum();
                        if (measPinTC == pinTC)
                        {
                           ppmu_meas[pinIndex2] = ppmu_meas1[pin_index];
                           pinIndex2 = test_pins.NumPins();  //Terminate loop
                        }
                     }
                  }
               }  //if (testPins.NumPins() > 0)
            }  //cardPin loop
            //Now measure the original measure pin using the secondary measure pin.
            //set of measure pins
            measPins = measPinFilter.GetChannelPins(test_pins, measPin2);
            XS_VerifyPinGroup(measPins);
            testPins = testPinFilter.GetChannelPins(test_pins, measPin1);
            XS_VerifyPinGroup(testPins);

	    read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)
	    levels(testPins, 2.0, 5.0, 3.0, 4.0,
		   setval, LRange, -setval, -LRange,
		   5.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll
	    if( (Opt.boardType == Pec_HV) )
	       pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
	    else
	       pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll
	    pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

            voltage_ppmu(measPins, 0.0, 25.0e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
            write_int(PERLY, testPins, 0xBF);  //Close BUS, MEAS and PE relay
            write_int(PERLY, measPins, 0xFF);  //Close BUS, MEAS and PE relay

            test_current_ppmu(measPins,
                              -3.0,
                              8.0,
                              RLimit,
                              numPpmuAvgs,
                              50e-3,
                              OO_NC,
                              EV_DONT_CARE,
                              ppmu_meas1.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);

            voltage_ppmu(measPins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
            write_int(PERLY, testPins, 0xAA);  //Open BUS, MEAS and PE relay
            write_int(PERLY, measPins, 0xAA);  //Open BUS, MEAS and PE relay
	    levels(testPins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
		   0.0, LRange, 0.0, -LRange,
		   TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll
	    pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll
	    pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
           
	    //For each measPin, transfer the measurement into the appropriate
            //spot in the results array for the card pin being measured
            for (pin_index = 0; pin_index < testPins.NumPins(); pin_index++)
            {
               pin   = testPins.GetPgid(pin_index); 
               pinTC = pin.GetTCNum();

               //Loop through test_pins to find out where in the final results matrix
               //the current result goes.
               for (int32 pinIndex2 = 0; pinIndex2 < test_pins.NumPins(); pinIndex2++)
               {
                  measPin   = test_pins.GetPgid(pinIndex2); 
                  measPinTC = measPin.GetTCNum();
                  if (measPinTC == pinTC)
                  {
                     ppmu_meas[pinIndex2] = ppmu_meas1[pin_index];
                     pinIndex2 = test_pins.NumPins();  //Terminate loop
                  }
               }
            }
         }  //if (usePpmu_FX2_HS_HV)
         else if (!useOvi)
         {
            //Use PPMU to measure PGL currents.  This is currently valid only on
            //PECFX cards as all other cards have integrated PPMUs which preclude
            //this from being done.
            voltage_ppmu(test_pins, 0.0, 2.0, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU

            test_current_ppmu(test_pins,
                              -3.0,
                              8.0,
                              RLimit,
                              numPpmuAvgs,
                              50e-3,
                              OO_NC,
                              EV_DONT_CARE,
                              ppmu_meas.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);

            voltage_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
         }

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index; //TestBay Variable

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

//             if (useOvi)
//                   write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
            {
               if (useOvi && !usePpmu_FX2_HS_HV)
               {
                  write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay
                 voltage_pmu(pin, 0.0, 3.0, RLimit, -RLimit, RLimit, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

                  results->data[loop][pinTC] =  -(measure_current_pmu(pin, RLimit, pmuMeasRpts, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__ ));

                  voltage_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,  REMOVE, 1e-3, __FILE__, __LINE__, FALSE);

                  write_int(PERLY, pin, 0xA);  //open MEAS and PE relay
               }
               else
                  results->data[loop][pinTC] =  -ppmu_meas[pin_index];
            }

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            tst_rslt = PASS;

            if ( !Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr ) )
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL1);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsPGL1, sizeof(LoopDefsPGL1)/sizeof(LoopDefsPGL1[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL1);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsPGL1, sizeof(LoopDefsPGL1)/sizeof(LoopDefsPGL1[0]));
//               tb_DlogStr[0]='\0';
            }

//             if (useOvi)
//                   write_int(PERLY, pin, 0xA);  //open MEAS and PE relay
         }//pin_index

         Logger.incrementTestID(testPointInc);
      }//loop

      if (!useOvi && !usePpmu_FX2_HS_HV)
         disconnect_pins(test_pins, DCL, 0.005);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      //////////////
      ////ISNK Ck/Ver
      //////////////

      DiagMaxLineFilter::create()->reset();

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC ISNK");
      else
         sprintf(datastr, "Check PEC ISNK");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      results->SetFileName("ISNKError");
      results->SetPlotComment("ISNKError");
      results->SetUnitsX("A");
      results->SetUnitsY("mA");

      if (!useOvi && !usePpmu_FX2_HS_HV)
         connect_pins(test_pins, DCL, 0.005);

      for ( loop = 0; loop < looplimit; loop++ )
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;

         setval = LD_Setups.start + (step * loop);
//         tb_setval = setval;
         sprintf(datastr,"ISNK @ %4.2f mA", setval*1000);
         snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( setval);
         Logger.setUpper( max_limit = (setval + GetPGLAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode)) );
         Logger.setLower( min_limit = (setval - GetPGLAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode)) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable

	 if(!usePpmu_FX2_HS_HV){
	    read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)
	    levels(test_pins, -1.0, 0.0, -0.75, -0.5,
		   setval, LRange, -setval, -LRange,
		   3.0, TR_NO_FLOAT, TR_NO_FLOAT);
	 }

         if (usePpmu_FX2_HS_HV)
         {
            //SPR 125801 - For PECHS/FX2 cards it was decided that the PPMU should be
            //used to measure the load currents due to issues with the OVI sourcing 
            //current in the 5mA to 10mA range.  This code block will use the first
            //pin found to measure all other pins on a card and then the second pin found
            //will be used to measure the first.  This is done on a per-card basis so
            //we take advantage of parallel measurements

	     std::vector<ev_multi_float> ppmu_meas1;
	     ppmu_meas1.resize(MAX_TESTER_PINS_ARRAYSIZE);

            //Loop through all card pins and measure using the first card pin specified
            for (cardPin = 0; cardPin < maxCardPin; cardPin++)
            {
               measPin1 = (cardPin + 1) % maxCardPin; // SPR169733
               if ( tr_sp->reset_flag != EVs_RUN_MODE )
               {
                  if (results != NULL)
                     delete results;
                  return NO_TEST;
               }

               {
                  //Set up to measure the current set of pins using the first measure pin
                  testPins = testPinFilter.GetChannelPins(test_pins, cardPin);
                  XS_VerifyPinGroup(testPins);

                  // SPR169733
                  measPins = measPinFilter.GetChannelPins(test_pins, measPin1);
                  XS_VerifyPinGroup(measPins);
               }

               if (testPins.NumPins() > 0)
               {
                  //SETUP
                  read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)

		  levels(testPins, -1.0, 0.0, -0.75, -0.5,
			 setval, LRange, -setval, -LRange,
			 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  if( (Opt.boardType == Pec_HV) )
 		     pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
 		  else
 		     pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

                  voltage_ppmu(measPins, 5.0, 25.e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
                  write_int(PERLY, testPins, 0xBF);  //Close BUS, MEAS and PE relay
                  write_int(PERLY, measPins, 0xFF);  //Close PPMU, BUS, MEAS and PE relay

                  //MEASURE
                  test_current_ppmu(measPins,
                                    -3.0,
                                    8.0,
                                    RLimit,
                                    numPpmuAvgs,
                                    50e-3,
                                    OO_NC,
                                    EV_DONT_CARE,
                                    ppmu_meas1.data(),
                                    ev_MinorId::NIL,
                                    __FILE__,
                                    __LINE__);

                  //TEAR-DOWN
                  voltage_ppmu(measPins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
                  write_int(PERLY, testPins, 0xAA);  //Open BUS, MEAS and PE relay
                  write_int(PERLY, measPins, 0xAA);  //Open BUS, MEAS and PE relay
		  levels(testPins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
			 0.0, LRange, 0.0, -LRange,
			 TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(testPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
		  if (usePpmu_FX2_HS_HV)
		    read_int(PEFWSYNC, test_pins); //sync firmware poll
 		  pin_mode(measPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

                  //For each measPin, transfer the measurement into the appropriate
                  //spot in the results array for the card pin being measured
                  for (pin_index = 0; pin_index < testPins.NumPins(); pin_index++)
                  {
                     pin   = testPins.GetPgid(pin_index); 
                     pinTC = pin.GetTCNum();

                     //Loop through test_pins to find out where in the final results matrix
                     //the current result goes.
                     for (int32 pinIndex2 = 0; pinIndex2 < test_pins.NumPins(); pinIndex2++)
                     {
                        measPin   = test_pins.GetPgid(pinIndex2); 
                        measPinTC = measPin.GetTCNum();
                        if (measPinTC == pinTC)
                        {
                           ppmu_meas[pinIndex2] = ppmu_meas1[pin_index];
                           pinIndex2 = test_pins.NumPins();  //Terminate loop
                        }
                     }
                  }
               }  //if (testPins.NumPins() > 0)
            }  //cardPin loop

         }  //if (usePpmu_FX2_HS_HV)
         else if (!useOvi)
         {
            voltage_ppmu(test_pins, 5.0, 5.0, APPLY, 50e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU

            test_current_ppmu(test_pins,
                              -3.0,
                              8.0,
                              RLimit,
                              numPpmuAvgs,
                              50e-3,
                              OO_NC,
                              EV_DONT_CARE,
                              ppmu_meas.data(),
                              ev_MinorId::NIL,
                              __FILE__,
                              __LINE__);

            voltage_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
         }

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index; //TestBay Variable

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

//             if (useOvi)
//                   write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay


            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC]  = setval;
            else
            {
               if (useOvi && !usePpmu_FX2_HS_HV)
               {
                  write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay
		  voltage_pmu(pin, 5.0, 5.0, RLimit, -RLimit, RLimit,  APPLY, 1e-3, __FILE__, __LINE__, FALSE);

		  results->data[loop][pinTC] =  (measure_current_pmu(pin, RLimit, pmuMeasRpts, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__ ));

		  voltage_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,  TR_NO_FLOAT,  REMOVE, 1e-3, __FILE__, __LINE__, FALSE);

                  write_int(PERLY, pin, 0xA);  //Open MEAS and PE relay
               }
               else
                  results->data[loop][pinTC] =  ppmu_meas[pin_index];
            }

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            tst_rslt = PASS;

            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr ) )
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL2);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsPGL2, sizeof(LoopDefsPGL2)/sizeof(LoopDefsPGL2[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL1);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsPGL2, sizeof(LoopDefsPGL2)/sizeof(LoopDefsPGL2[0]));
//               tb_DlogStr[0]='\0';
            }

//             if (useOvi)
//                   write_int(PERLY, pin, 0xA);  //Open MEAS and PE relay
         }//pin_index

         Logger.incrementTestID(testPointInc);
      }//loop

      if (!useOvi)
         disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE );

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();
      // ends programmable load calibration        

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );
      levels(test_pins, 0.0, 5.0,  1.0, 4.0,
             0.01, 0.01 ,-0.01, -0.01,
             0.0, TR_NO_FLOAT, TR_NO_FLOAT);

      Logger.displayFailPinList();
   }  //if (pins>0)

   //Run VREF checker/verification
   tm_rslt vref_rslt = NO_TEST;

   if(Opt.boardType == Pec_HV)
      vref_rslt = VRefTestHV(Opt);
   else
      vref_rslt = VRefVTrmTest(Opt);

   if ((Tst_result != FAIL) && (Tst_result != NO_TEST))
      Tst_result = vref_rslt;

   if (results != NULL)
      delete results;

   return(Tst_result);   
}  //end PGL

////***************************************************************************////            
////**************            VTerm/VRef             ******************////
////***************************************************************************////  
tm_rslt VRefVTrmTest(Opt_struct &Opt)
{
   struct evD_diag_setup {
      float start;
      float stop;
      int num_points;
   };

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
   unsigned const buflen=64;
   char gbstr[buflen];
   int pin_index = 0;
   int looplimit = 0;
   int loop = 0;
//   int thloop = ev_ts->UserConfig.test_head;   
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float step(0.0);
   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float PMU_MeasDelay = 10e-3;

   DiagCriteriaFlt   Logger;
//   if ( Opt.showErrorAsPercent )  Logger.set(PercentError);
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
      sprintf(bdname, "PECHV");
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   if (test_pins.NumPins() > 0)
   {
      if (Opt.vtrm && (Opt.boardType == Pec_HV))
      {
         printf("VTRM not valid for PECHV cards - Check/Verify not run!\n");
         return(NO_TEST);
      }

      //******************************
      //   VREF/VTRM
      //******************************
      DiagMaxLineFilter::create()->reset();

      levels(test_pins, 0, 3, 1.0, 2.0, 0.01 ,0.01 ,-0.01, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 

//      tb_LdStart = Opt.vtrm_high_pt;
      if (Opt.vtrm)
      {  //for vtrm; has different range from vref 
         results->SetFileName("VTRMError");
         results->SetPlotComment("VTRMError");
         results->SetUnitsX("V");
         results->SetUnitsY("mV");

         if (Opt.Execution_Mode == Verification)
            sprintf(datastr, "Verify PEC VTRM");
         else
            sprintf(datastr, "Check PEC VTRM");

         Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

         if ( (Opt.vtrm_num_pts > 0) && (Opt.vtrm_num_pts <= 500) )
         {
            results->SetNumPts(Opt.vtrm_num_pts);
            looplimit = Opt.vtrm_num_pts;
            if ( Opt.vtrm_num_pts > 1 )
               step = ((Opt.vtrm_high_pt - Opt.vtrm_low_pt) / (Opt.vtrm_num_pts - 1));
            else step = 0;
         }
         else
            looplimit = 0;

//         tb_looplimit = looplimit;
//         tb_step = step; 

      }
      else  //for vref; has different range from vtrm
      {
         results->SetFileName("VREFError");
         results->SetPlotComment("VREFError");
         results->SetUnitsX("V");
         results->SetUnitsY("mV");

         if (Opt.Execution_Mode == Verification)
            sprintf(datastr, "Verify PEC VREF");
         else
            sprintf(datastr, "Check PEC VREF");

         Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

         if ( (Opt.vref_num_pts > 0) && (Opt.vref_num_pts <= 500) )
         {
            results->SetNumPts(Opt.vref_num_pts);
            looplimit = Opt.vref_num_pts;
            if ( Opt.vref_num_pts > 1 )
               step = ((Opt.vref_high_pt - Opt.vref_low_pt) / (Opt.vref_num_pts - 1));
            else step = 0;
         }
         else
            looplimit = 0;

//         tb_looplimit = looplimit;
//         tb_step = step; 

      }

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      if ( Opt.vtrm )
         pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT,  __FILE__, __LINE__, FALSE );
      else
	 if( (Opt.boardType == Pec_FX) || (Opt.boardType == Pec_HV) )
	    pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
	 else
	    pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

      //For some stupid reason this makes the DMM measure fail
      if (Opt.boardType != Pec_HV)
         connect_pins(test_pins, DCL, 0.005);

//       if (Opt.boardType == Pec_HV)
//       {
//          if (Opt.Execution_Mode == Checker)
//          {
//             //__HACK__HACK__HACK__  This should be taken care of by the cal
//             //file loader if the board S/Ns don't match
//             write_float(PEISRCGN, test_pins, 1.0);
//             write_float(PEISNKGN, test_pins, 1.0);
//             write_float(PEISRCOF, test_pins, 0.0);
//             write_float(PEISNKOF, test_pins, 0.0);
//             write_float(PEVREFGNH, test_pins, 1.0);
//             write_float(PEVREFGNL, test_pins, 1.0);
//             write_float(PEVREFOFH, test_pins, 0.0);
//             write_float(PEVREFOFL, test_pins, 0.0);
//          }
//       }

      if (Opt.guardband < 100)
        snprintf(gbstr, sizeof(gbstr), "  Guardband = %d%c", Opt.guardband, 0x25);
     else
        snprintf(gbstr, sizeof(gbstr), " ");

      //loop through all check/verify points
      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;
         if ( Opt.vtrm )
         {
            setval = Opt.vtrm_low_pt + step * loop; 
//            tb_setval = setval;
//            tb_LdStart = Opt.vtrm_low_pt; 
            sprintf(datastr, "VTRM @ %5.2fV", setval);
            snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));
            if (Opt.guardband < 100) {
               char gbstr2[buflen];
               snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
               strncpy(gbstr, gbstr2, buflen);
            }
            Logger.setUpper( max_limit = setval + GetVtrmAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
            Logger.setLower( min_limit = setval - GetVtrmAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//            tb_max_limit = max_limit;//TestBay Variable
//            tb_min_limit = min_limit;//TestBay Variable
         }
         else
         {
            setval = Opt.vref_low_pt + step * loop;  
//            tb_setval = setval; 
//            tb_VPGL2Start = Opt.vref_low_pt; 
            sprintf(datastr, "VREF @ %5.2fV", setval);
            snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));
            if (Opt.guardband < 100) {
               char gbstr2[buflen];
               snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
               strncpy(gbstr, gbstr2, buflen);
            }
            Logger.setUpper( max_limit = setval + GetVrefAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
            Logger.setLower( min_limit = setval - GetVrefAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//            tb_max_limit = max_limit;//TestBay Variable
//            tb_min_limit = min_limit;//TestBay Variable
         }
         Logger.setTarget( setval );

         levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT,  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                TR_NO_FLOAT, TR_NO_FLOAT, setval, TR_NO_FLOAT, TR_NO_FLOAT);               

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

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
            {
               if (Opt.boardType == Pec_HV)
                  write_int(PERLY, pin, 0x30);  //Close BUS relay
               else
                  connect_pins(pin, DCL, 0.005);
            }

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                     if (Opt.boardType == Pec_HV)
                        results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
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
            tst_rslt = PASS;
            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
            {
              if (Opt.boardType == Pec_HV)
                  write_int(PERLY, pin, 0x20);
               else
            	   disconnect_pins(pin, DCL, 0.001, __FILE__, __LINE__, FALSE );
            }
         }  //for pin_index

         Logger.incrementTestID(testPointInc);
      }  //for loop

      disconnect_pins(test_pins, DCL, 0.001);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            

      Logger.displayFailPinList();
   }  //test_pins.NumPins() > 0

   if (results != NULL) delete results;
   return(Tst_result);   
}  //VRefVTrmTest

////***************************************************************************////            
////**************            HVTerm(PECHS/HD)               ******************////
////***************************************************************************////  
tm_rslt HVTrmTest(Opt_struct &Opt)
{
   struct evD_diag_setup {
      float start;
      float stop;
      int num_points;
   };

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
   unsigned const buflen=64;
   char gbstr[buflen];
   int pin_index = 0;
   int looplimit = 0;
   int loop = 0;
//   int thloop = ev_ts->UserConfig.test_head;   
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float step(0.0);
   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float RLimit = 0.0;
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float PMU_MeasDelay = 10e-3;

   DiagCriteriaFlt   Logger;
//   if ( Opt.showErrorAsPercent )  Logger.set(PercentError);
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
      sprintf(bdname, "PECHV");
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   if (test_pins.NumPins() > 0)
   {
      if( (Opt.boardType != Pec_HS) && (Opt.boardType != Pec_HD) )
      {
         printf("HVTRM not valid for PECFX/PECHV cards - Check/Verify not run!\n");
         return(NO_TEST);
      }

      //******************************
      //   HVTRM
      //******************************
      DiagMaxLineFilter::create()->reset();

      levels(test_pins, 0, 3, 1.0, 2.0, 0.01 ,0.01 ,-0.01, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);

      {  //for vtrm; has different range from vref 
         results->SetFileName("HVTRMError");
         results->SetPlotComment("HVTRMError");
         results->SetUnitsX("V");
         results->SetUnitsY("mV");

         if (Opt.Execution_Mode == Verification)
            sprintf(datastr, "Verify PEC HVTRM");
         else
            sprintf(datastr, "Check PEC HVTRM");

         Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

         if ( (Opt.hvtrm_num_pts > 0) && (Opt.hvtrm_num_pts <= 500) )
         {
            results->SetNumPts(Opt.hvtrm_num_pts);
            looplimit = Opt.hvtrm_num_pts;
            if ( Opt.hvtrm_num_pts > 1 )
               step = ((Opt.hvtrm_high_pt - Opt.hvtrm_low_pt) / (Opt.hvtrm_num_pts - 1));
            else step = 0;
         }
         else
            looplimit = 0;

//         tb_looplimit = looplimit;
//         tb_step = step; 

      }

      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT,  __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
         
      write_int(DCLCR, test_pins, 0x3000000); //put vterm into high voltage mode

// 	 if (Opt.Execution_Mode == Checker)
// 	 {
//           //__HACK__HACK__HACK__  This should be taken care of by the cal
//           //file loader if the board S/Ns don't match
// 	     write_float(PEHVTRMGN, test_pins, 1.0);
// 	     write_float(PEHVTRMOF, test_pins, 0.0);
// 	 }

      if (Opt.guardband < 100)
         snprintf(gbstr, sizeof(gbstr), "  Guardband = %d%c", Opt.guardband, 0x25);
      else
         snprintf(gbstr, sizeof(gbstr), " ");

      //loop through all check/verify points
      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;

            setval = Opt.hvtrm_low_pt + step * loop; 
//            tb_setval = setval;
//            tb_LdStart = Opt.hvtrm_low_pt; 
            sprintf(datastr, "HVTRM @ %5.2fV", setval);
            snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));
            if (Opt.guardband < 100) {
               char gbstr2[buflen];
               snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
               strncpy(gbstr, gbstr2, buflen);
            }
            Logger.setUpper( max_limit = setval + GetHVtrmAcc(setval, Opt.guardband, Opt.Execution_Mode) );
            Logger.setLower( min_limit = setval - GetHVtrmAcc(setval, Opt.guardband, Opt.Execution_Mode) );
//            tb_max_limit = max_limit;//TestBay Variable
//            tb_min_limit = min_limit;//TestBay Variable

         Logger.setTarget( setval );

	 write_float(PEHVTRM, test_pins, setval); //levels statement does not support HVTRM yet
	 connect_pins(test_pins, DCL, 0.005);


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

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

  //           if (Opt.useSerialMeas)
//                   connect_pins(pin, DCL, 0.005);

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                        results->data[loop][pinTC] = MeasureVoltageAdc(pin, 15.0, PMU_MeasDelay, -3.0, 15.0);
                     break;
                     case MeasUsingDmm:
                     results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                     break;
                  }
               }
               else
                  results->data[loop][pinTC] = ppmu_meas[pin_index];
            }
            tst_rslt = PASS;
            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
            	disconnect_pins(pin, DCL, 0.001, __FILE__, __LINE__, FALSE );
         }  //for pin_index

         Logger.incrementTestID(testPointInc);
      }  //for loop


      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      write_int(DCLCR, test_pins, 0x2000000); //put vterm into normal mode
      write_int(DCLCR, test_pins, 0x8000000); //enable clamps
     
      write_float(PEHVTRM, test_pins, 0.0); //levels statement does not support HVTRM yet

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );

      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            

      Logger.displayFailPinList();
   }  //test_pins.NumPins() > 0

   if (results != NULL) delete results;
   return(Tst_result);   
}  //HVTrmTest

////***************************************************************************////            
////**************            VRef (PECHV)                   ******************////
////***************************************************************************////  
tm_rslt VRefTestHV(Opt_struct &Opt)
{
   struct evD_diag_setup {
      float start;
      float stop;
      int num_points;
   };

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
   char bdname[16];
   char gbstr[64];
   int pin_index = 0;
   int looplimit = 0;
   int loop = 0;
//   int thloop = ev_ts->UserConfig.test_head;   
   int32 pinTC;
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
   float step(0.0);
   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float PMU_MeasDelay = 10e-3;

   DiagCriteriaFlt   Logger;
//   if ( Opt.showErrorAsPercent )  Logger.set(PercentError);
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

//   tb_test_pins = test_pins;

   sprintf(bdname, "PECHV");
   Tcl_MIN = 0x17FF;
   Tch_MAX = 0xE7FF;


   if (test_pins.NumPins() > 0)
   {
      int32 ii = 0;
      for( ii = 0; ii < 2; ii++){ //loop through vref_lo and vref_hi references

      DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);
      //******************************
      //   VREF
      //******************************
      DiagMaxLineFilter::create()->reset();

      levels(test_pins, 0, 3, 1.0, 2.0, 0.00 ,0.01 ,-0.00, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);
      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 
      if( (Opt.boardType == Pec_FX) || (Opt.boardType == Pec_HV) )
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
      else
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      write_int(DCLCR, test_pins, 0xC006000);//disable transmisson clamps/enable resistive loads 

      if(ii)//Vref_H
	 write_int(DCLCR2, test_pins, 0x2C);
      else
	 write_int(DCLCR2, test_pins, 0x25);
      
//      tb_LdStart = Opt.vtrm_high_pt;

      if (ii)//Vref_H
      {
         results->SetFileName("VREFH_Error");
         results->SetPlotComment("VREFH_Error");
      }
      else
      {
         results->SetFileName("VREFL_Error");
         results->SetPlotComment("VREFL_Error");
      }

      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
      {
         if(ii)//Vref_H
            sprintf(datastr, "Verify PEC VREF_H");
         else
            sprintf(datastr, "Verify PEC VREF_L");
      }
      else
      {
         if(ii)//Vref_H
            sprintf(datastr, "Check PEC VREF_H");
         else
            sprintf(datastr, "Check PEC VREF_L");
      }

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ( (Opt.vref_num_pts > 0) && (Opt.vref_num_pts <= 500) )
      {
	 results->SetNumPts(Opt.vref_num_pts);
	 looplimit = Opt.vref_num_pts;
	 if ( Opt.vref_num_pts > 1 )
	    step = ((Opt.vref_high_pt - Opt.vref_low_pt) / (Opt.vref_num_pts - 1));
	 else step = 0;
      }
      else
	 looplimit = 0;

//      tb_looplimit = looplimit;
//      tb_step = step; 

      //For some stupid reason this makes the DMM measure fail
      connect_pins(test_pins, DCL, 0.005);


      //loop through all check/verify points
      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;
 
	 setval = Opt.vref_low_pt + step * loop;  
//	 tb_setval = setval; 
//	 tb_VPGL2Start = Opt.vref_low_pt; 
	 sprintf(datastr, "VREF @ %5.2fV", setval);
	 Logger.setUpper( max_limit = setval + GetVrefAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
	 Logger.setLower( min_limit = setval - GetVrefAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//	 tb_max_limit = max_limit;//TestBay Variable
//	 tb_min_limit = min_limit;//TestBay Variable
         Logger.setTarget( setval );

	 if(ii){
	    write_float(PEVREFH, test_pins, setval);
	    sprintf(datastr, "VREF_H @ %5.2fV", setval);
	 }else{
	    write_float(PEVREFL, test_pins, setval);
	    sprintf(datastr, "VREF_L @ %5.2fV", setval);
	 }
         if (Opt.guardband < 100)
            snprintf(gbstr, sizeof(gbstr), "%s  Guardband = %d%c", EV_NS(datastr), Opt.guardband, 0x25);
         else
            snprintf(gbstr, sizeof(gbstr), EV_NS(datastr));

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

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
//            tb_pin_index = pin_index; //TestBay Variable

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
	       write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay 

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                        results->data[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
                     break;
                     case MeasUsingDmm:
                     results->data[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
                     break;
                  }
               }
               else
                  results->data[loop][pinTC] = ppmu_meas[pin_index];
            }

            tst_rslt = PASS;
            if (!Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr))
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Error!");
//               DLog.HaltOnError(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PGL3);strcat(tb_DlogStr," - Halt On Test!");
//               DLog.HaltOnTest(tb_DlogStr, LoopDefsPGL3, sizeof(LoopDefsPGL3)/sizeof(LoopDefsPGL3[0]));
//               tb_DlogStr[0]='\0';
            }

            if (Opt.useSerialMeas)
            {
	       write_int(PERLY, pin, 0xA);  //Open MEAS and PE relay 
            }
         }  //for pin_index

         Logger.incrementTestID(testPointInc);
      }  //for loop

      if (!Opt.useSerialMeas)
      disconnect_pins(test_pins, DCL, 0.001);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );
      write_int(PERLY, test_pins, 0x2);     //Open DCL relay, bypass compare attenuator.
      write_int(DCLCR, test_pins, 0xC004000); //disable clamp/disable resistive load
      write_int(DCLCR2, test_pins, 0x24); //disconnect resistor
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            


      if (results != NULL) delete results;
      }  //VREF H/L loop
      Logger.displayFailPinList();
   }  //test_pins.NumPins() > 0

   return(Tst_result);   
}  //VRefTestHV

