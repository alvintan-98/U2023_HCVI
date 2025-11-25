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
// Module:  levels_Cal_PGL.cxx
//
// Purpose: External functions for levels calibration
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_Cal_PGL.hxx>
#include "diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

// ////***************************************************************************////            
// ////*********************     Programmable Loads        ***********************////
// ////***************************************************************************////  
tm_rslt PGLCal(Opt_struct &Opt)
{
   EVc_SearchResults pin_result;

   tm_rslt   Tst_result = NO_TEST;
   tm_rslt   tst_rslt   = FAIL;
   EV_Pgid   pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

//   boolean redoCal = TRUE;
   char datastr[1024];
//   char bdname[16];
//   char testattr[64];
   int looplimit = 0;
//   int boardtypeIndex;
   int pin_index = 0;
   int32 pglMult[MAX_TESTER_PINS_ARRAYSIZE]; //multipler of 1.0 (HV card only)
   int32 pglMultWP = 0x8000;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
//   float step;
//   float setval = 0.0;
//   float vervalue = 0.0;
//   float max_limit = 0.0;
//   float min_limit = 0.0;
   float RLimit = 0.0;
   float expected = 0.0;  
   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float addGain = 1.0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
   float CalPt[2] = { Opt.pgl_high_pt, Opt.pgl_low_pt};
//   float PMU_MeasDelay = 10e-3;
   float calFloor = 0.0;
//   float iMax = 24.0e-3;
//   float iMid = iMax/2.0;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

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
      calFloor = 0;  //45mA max hardware current
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
      calFloor = 0;//45;  //45mA max hardware current
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      calFloor = 0;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      calFloor = 0;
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

      int32 ii = 0;

      for( ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++ ) //initialize array values
	 pglMult[ii] = 0x2;


      //      if (Opt.resetCalFactors)
      InitCalData(EVc_IsrcIsnk_Cal, Opt, pin_result);
	 
      //      if (Opt.resetCalFactors)
	 for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++){
	    pin   = test_pins.GetPgid(pin_index); 
	    pinTC = pin.GetTCNum();
	    write_int(DCLCALRF, pin, ((pglMult[pinTC] & 0x3) << 13) | pglMultWP); //set PGL multiplier
	    //	       cout<<"PGL Multiplier = "<<hex<<pglMult[pinTC]<<endl;
	 }

      boolean  usePpmu_FX2_HS_HV = FALSE;

      dcv_PinFilter measPinFilter;
      dcv_PinFilter testPinFilter;
      EV_Pgid measPins, measPin;
      EV_Pgid testPins;
      int32 cardPin(0), measPin1(0), measPin2(0), measPinTC(0);
      int32 maxCardPin(0);
      boolean measPin1_Found = FALSE;
      boolean measPin2_Found = FALSE;
      if ((Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HD) || (Opt.boardType == Pec_HV))
      {
         usePpmu_FX2_HS_HV = TRUE;
         if( (Opt.boardType == Pec_HS) || (Opt.boardType == Pec_HV) )
            maxCardPin = 16;
         else
            maxCardPin = 32;

         //Find first and second measure pins for new PPMU loop
         //on PECHS/FX2/HV cards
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
            usePpmu_FX2_HS_HV = FALSE;
         }
      }

      //****************************
      ////ISRC CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();
      //ISRC Cal
      sprintf(datastr, "Calibrate PEC ISRC");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      looplimit = 2;

      if (!usePpmu_FX2_HS_HV)
	 if( (Opt.boardType == Pec_FX) || (Opt.boardType == Pec_HV) )
	    pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
	 else
	    pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      RLimit = 25e-3;//LRange * 1.2;  //2007/11/26 SPR 117466 25mA range per Wai-Kong -mpb- 

      if (!Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
          connect_pins(test_pins, DCL, 0.005);
 
      for ( loop = 0; loop < looplimit; loop++ )
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
//	 tb_loop = loop;
         expected = CalPt[loop];

         sprintf(datastr, "ISRC @ %5.2fmA", expected*1000);
         Logger.setTarget( expected );
         Logger.setUpper(  expected + GetPGLAcc(expected, Opt.guardband, Opt.boardType, Calibration) );
         Logger.setLower(  expected - GetPGLAcc(expected, Opt.guardband, Opt.boardType, Calibration) );

	 if(!usePpmu_FX2_HS_HV)
	    levels(test_pins, 2.0, 5.0, 3.0, 4.0,
		   expected, RangeVal, -expected, -RangeVal,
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
		 if (usePpmu_FX2_HS_HV)
		   read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)

		  levels(testPins, 2.0, 5.0, 3.0, 4.0,
			 expected, RangeVal, -expected, -RangeVal,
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
			 0.0, RangeVal, 0.0, -RangeVal,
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

	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)

	    read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)

	    levels(testPins, 2.0, 5.0, 3.0, 4.0,
		   expected, RangeVal, -expected, -RangeVal,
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
		   0.0, RangeVal, 0.0, -RangeVal,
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
         else if (!Opt.useSerialMeas)
         {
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

         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

//            tb_pin_index = pin_index; //TestBay Variable

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            expect[loop][pinTC] = expected;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = expected;
            else
            {
               if (Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
               {
                  write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay
                  voltage_pmu(pin, 0.0, 3.0, RLimit, -RLimit, RLimit,  APPLY, 10e-3, __FILE__, __LINE__, FALSE);
                  value[loop][pinTC] =  -(measure_current_pmu(pin, RLimit, 1000, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__ ));
                  voltage_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,  REMOVE, 1e-3, __FILE__, __LINE__, FALSE);
                  write_int(PERLY, pin, 0xA);  //open MEAS and PE relay
               }
               else
                  value[loop][pinTC] =  -ppmu_meas[pin_index];
            }

            if (!Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr))
            {
               Tst_result                   = FAIL;
               pin_result[loop][pinTC].isrc = FAIL;
               Opt.CResultsptr[pinTC].Valid        = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].isrc, "ISRC Test Breakpoint"); 
         }  //pin_index	    

         Logger.incrementTestID(testPointInc);
      }  //test point loop

      if (!Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
         disconnect_pins(test_pins, DCL, 0.001);

      // Calculate ISRC calibration factors
      float gainFactor = 0.0;
      sprintf(datastr, "ISRC Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ((pin_result[LOW][pinTC].isrc == PASS) && (pin_result[HIGH][pinTC].isrc == PASS))
         {
            tst_rslt = PASS;
            gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);


            if (!Logger.between(pinTC, "", gainFactor, datastr) /*&& (Opt.boardType != Pec_HV)*/)
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].isrc.gain = Opt.OldCalptr[pinTC].isrc.gain; 
               Opt.CResultsptr[pinTC].isrc.offset = Opt.OldCalptr[pinTC].isrc.offset;
            }
            else
            {
               if (Tst_result != FAIL)  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offPrime = 0.0;
//                  double gainPrime = 1/gainFactor;
                  switch(Opt.boardType)
		  {
		     case Pec_HV:
			Opt.CResultsptr[pinTC].isrc.gain = gainFactor;
			Opt.CResultsptr[pinTC].isrc.offset =  expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
			break;
                     default:
			Opt.CResultsptr[pinTC].isrc.gain = gainFactor;
			Opt.CResultsptr[pinTC].isrc.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
		  }
		  Opt.CResultsptr[pinTC].pglMult = pglMult[pinTC];  //Store multiplier
	       }
               else if (!Opt.loopCal || !Opt.resetCalFactors)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].isrc.gain   *= addGain; 
                  Opt.CResultsptr[pinTC].isrc.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
		  if (TR_DEBUG(LEVELS, BIT_4, FALSE))
                     printf("Channel %4d ISRC addGain = %f, addOffset = %f\n", pinTC, addGain, expect[LOW][pinTC] - (addGain * value[LOW][pinTC]));
               }
            }  //if valid gainfactor
	    if (TR_DEBUG(LEVELS, BIT_4, FALSE))
               printf("Channel %4d ISRC gain = %f, offset = %f\n", pinTC, Opt.CResultsptr[pinTC].isrc.gain, Opt.CResultsptr[pinTC].isrc.offset);
         }  //if both meaurements passed
         else
         {
            Opt.CResultsptr[pinTC].isrc.gain = Opt.OldCalptr[pinTC].isrc.gain; 
            Opt.CResultsptr[pinTC].isrc.offset = Opt.OldCalptr[pinTC].isrc.offset;
         }              
      }  //pin loop for ISRC Gainfactor Check

      //****************************
      ////ISNK CALIBRATION
      //****************************
      DiagMaxLineFilter::create()->reset();

      sprintf(datastr, "Calibrate PEC ISNK");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);
      Logger.setUnit("A");

      looplimit = 2;

      if (!Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
         connect_pins(test_pins, DCL, 0.005);

      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;
         expected = CalPt[loop];

	 if(!usePpmu_FX2_HS_HV)
	    levels(test_pins, -1.0, 0.0, -0.75, -0.5,
		   expected, RangeVal, -expected, -RangeVal,
		   0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);

         sprintf(datastr, "ISNK @ %5.2fmA", expected*1000);
         Logger.setTarget( expected );
         Logger.setUpper(  expected + GetPGLAcc(expected, Opt.guardband, Opt.boardType, Calibration) );
         Logger.setLower(  expected - GetPGLAcc(expected, Opt.guardband, Opt.boardType, Calibration) );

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
		 if (usePpmu_FX2_HS_HV)
		   read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)
		 
		  levels(testPins, -1.0, 0.0, -0.75, -0.5,
			 expected, RangeVal, -expected, -RangeVal,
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
			 0.0, RangeVal, 0.0, -RangeVal,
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
	    if (usePpmu_FX2_HS_HV)
	      read_int(PEFWSYNC, test_pins); //sync firmware poll(back-to-back levels statements can cause corrupt levels)

	    levels(test_pins, -1.0, 0.0, -0.75, -0.5,
		   expected, RangeVal, -expected, -RangeVal,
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

            voltage_ppmu(measPins, 5.0, 25.0e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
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
		   0.0, RangeVal, 0.0, -RangeVal,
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
         }  //if (usePpmu_FX2_HS)
         else if (!Opt.useSerialMeas)
         {
            voltage_ppmu(test_pins, 5.0, 5.0, APPLY, 10e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
            test_current_ppmu(test_pins,
                              -3.0,
                              8.0,
                              20.0e-3,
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

         for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index; //TestBay Variable
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            expect[loop][pinTC] = expected;
            if (EVt_CONNECTED_TO_TESTER == FALSE)
               value[loop][pinTC] = expected;
            else
            {
               if (Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
               {
                  write_int(PERLY, pin, 0xF);  //Close MEAS and PE relay

                  voltage_pmu(pin, 5.0, 5.0, RLimit, -RLimit, RLimit, APPLY, 10e-3,  __FILE__, __LINE__, FALSE);
                  value[loop][pinTC] =  (measure_current_pmu(pin, RLimit, 1000, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__ ));
                  voltage_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,  TR_NO_FLOAT,  REMOVE, 1e-3, __FILE__, __LINE__, FALSE);

                  write_int(PERLY, pin, 0xA);  //open MEAS and PE relay
               }
               else
                  value[loop][pinTC] =  ppmu_meas[pin_index];
            }

            if (!Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr))
            {
               Tst_result                   = FAIL;
               pin_result[loop][pinTC].isnk = FAIL;
               Opt.CResultsptr[pinTC].Valid        = 0;// 0=bad cal; 1=good cal
            } else if ( Tst_result != FAIL )
               Tst_result = PASS;

            BreakPoint_Levels(pin_result[loop][pinTC].isnk, "ISNK Test Breakpoint");
         }//pin_index
         Logger.incrementTestID(testPointInc);
      }  //test point loop

      if (!Opt.useSerialMeas && !usePpmu_FX2_HS_HV)
         disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE );

      //// Calculate ISNK calibration factors  
      gainFactor = 0.0;
      sprintf(datastr, "ISNK Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );

      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //check for valid gainfactor (0.7 to 1.1)
         if ((pin_result[LOW][pinTC].isnk == PASS) && (pin_result[HIGH][pinTC].isnk == PASS))
         {
            tst_rslt = PASS;
            gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

            if (!Logger.between(pinTC, "", gainFactor, datastr)) ///* && (Opt.boardType != Pec_HV)*/)
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE; 
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
               Opt.CResultsptr[pinTC].isnk.gain = Opt.OldCalptr[pinTC].isnk.gain; 
               Opt.CResultsptr[pinTC].isnk.offset = Opt.OldCalptr[pinTC].isnk.offset;
            }
            else
            {
               if ( Tst_result != FAIL )  Tst_result = PASS;

               if (Opt.resetCalFactors || Opt.loopCal)
               {
//                  double offPrime = 0.0;
//                  double gainPrime = 1/gainFactor;
                  switch(Opt.boardType)
		  {
		     case Pec_HV:
			Opt.CResultsptr[pinTC].isnk.gain = gainFactor;
			Opt.CResultsptr[pinTC].isnk.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
		     break;
                     default:
			Opt.CResultsptr[pinTC].isnk.gain = gainFactor;
			Opt.CResultsptr[pinTC].isnk.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
		  }
		  
		  Opt.CResultsptr[pinTC].pglMult = pglMult[pinTC];  //Store multiplier
               }
               else if (!Opt.loopCal)
               {
                  addGain = gainFactor;
                  Opt.CResultsptr[pinTC].isnk.gain   *= addGain; 
                  Opt.CResultsptr[pinTC].isnk.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
               }
            }  //if both measurements passed
         }
         else
         {
            Opt.CResultsptr[pinTC].isnk.gain = Opt.OldCalptr[pinTC].isnk.gain; 
            Opt.CResultsptr[pinTC].isnk.offset = Opt.OldCalptr[pinTC].isnk.offset;
         }
      }  //pin loop for ISNK Gainfactor Check

      levels(test_pins, 0.0, 5.0,  1.0, 4.0, 0.01 ,0.01 ,-0.01, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);
      // ends programmable load calibration

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );

      Logger.displayFailPinList();
   }  //end pins>0

   if (results != NULL)
      delete results;

   if ( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("break before VREF Cal, after ISRC/ISNK Cal");

   //Run VREF calibration
   tm_rslt vref_rslt = NO_TEST;
   
   if(Opt.boardType == Pec_HV)
      vref_rslt = VRefCalHV(Opt);
   else
      vref_rslt = VRefVTrmCal(Opt);

   if ((Tst_result != FAIL) && (Tst_result != NO_TEST))
      Tst_result = vref_rslt;

   return(Tst_result);   
}  //end PGLCal


tm_rslt VRefVTrmCal(Opt_struct &Opt)
{
   EVc_SearchResults pin_result;

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
//   char testattr[64];
   int pin_index = 0;
   int looplimit = 0;
//   int boardtypeIndex;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
//   float step;
//   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float addGain = 1.0;
   float PMU_MeasDelay = 10e-3;
   float calFloor = 0.0;

   float REFpt[2];
   if ( Opt.vtrm )
   {
      REFpt[0] = Opt.vtrm_high_pt;
      REFpt[1] = Opt.vtrm_low_pt;
   }
   else
   {
      REFpt[0] = Opt.vref_high_pt;
      REFpt[1] = Opt.vref_low_pt;
   }

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt Logger;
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
      if ( Opt.vtrm )
         calFloor = 2.5;
      else
         calFloor = 1.75;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
      calFloor = 2.5;
      Tcl_MIN = 0x17FF;
      Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      if ( Opt.vtrm )
         calFloor = 2.0;
      else
         calFloor = 2.0;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      if ( Opt.vtrm )
         calFloor = 2.0;
      else
         calFloor = 2.0;
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0)
   {
      if ( Opt.vtrm )
      {
         if (Opt.boardType == Pec_HV)
         {
            printf("VTRM not valid for PECHV cards - Calibration not run!\n");
            return(NO_TEST);
         }
         sprintf(datastr, "Calibrate PEC VTRM");
      }
      else
         sprintf(datastr, "Calibrate PEC VREF");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      InitCalData(EVc_VrefVtrm_Cal, Opt, pin_result); //initialize cal structure

      //******************************
      //   VREF/VTRM
      //******************************
      DiagMaxLineFilter::create()->reset();

      levels(test_pins, 0, 3, 1.0, 2.0, 0.01 ,0.01 ,-0.01, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);
      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX);

      looplimit = 2;

      if ( Opt.vtrm )
         pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT,  __FILE__, __LINE__, FALSE );
      else
      if( (Opt.boardType == Pec_FX) || (Opt.boardType == Pec_HV) )
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
      else
	 pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

      if (Opt.boardType == Pec_HV)
	 connect_pins(pin, DCL, 0.005);
         //__HACK__HACK__HACK__  This should be taken care of by the cal
         //file loader if the board S/Ns don't match
      if (Opt.resetCalFactors)
      {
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

      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;
         if ( Opt.vtrm ){
            sprintf(datastr, "VTRM @ %5.2fV", REFpt[loop]);
	    Logger.setUpper( REFpt[loop] + GetVtrmAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	    Logger.setLower( REFpt[loop] - GetVtrmAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	 }else {
            sprintf(datastr, "VREF @ %5.2fV", REFpt[loop]);
	    Logger.setUpper( REFpt[loop] + GetVrefAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	    Logger.setLower( REFpt[loop] - GetVrefAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	 }

         Logger.setTarget( REFpt[loop] );

         levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT,  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                TR_NO_FLOAT, TR_NO_FLOAT, REFpt[loop], TR_NO_FLOAT, TR_NO_FLOAT);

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
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index; //TestBay Variable
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
            {
               if (Opt.boardType == Pec_HV)
                  tr_write_int(PERLY, ~pinTC, 0x30, 0);  //Close BUS relay
               else
                  connect_pins(pin, DCL, 0.005);
            }

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = REFpt[loop];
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

            expect[loop][pinTC] = REFpt[loop];
            if (!Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) )
            {
               Tst_result  = FAIL;
               if ( Opt.vtrm )
                  pin_result[loop][pinTC].vtrm = FAIL;
               else
                  pin_result[loop][pinTC].vref = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;
            if ( Opt.vtrm )
               BreakPoint_Levels(pin_result[loop][pinTC].vtrm, "VTRM Test Breakpoint");
            else
               BreakPoint_Levels(pin_result[loop][pinTC].vref, "VREF Test Breakpoint"); 

            if (Opt.useSerialMeas)
            {
               if (Opt.boardType == Pec_HV)
                  tr_write_int(PERLY, ~pinTC, 0x20, 0);  //Open BUS relay
               else
                  disconnect_pins(pin, DCL, 0.005);
            }
         }  //for pin_index

         Logger.incrementTestID(testPointInc);
      }  //cal point loop

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

      // Calculate calibration factors        
      float gainFactor = 0.0;
      if(Opt.vtrm)
         sprintf(datastr, "VTRM Gainfactor Check");
      else
         sprintf(datastr, "VREF Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         if (Opt.vtrm)
         {//calculate vtrm gain & offset
            if ((pin_result[LOW][pinTC].vtrm == PASS) && (pin_result[HIGH][pinTC].vtrm == PASS))
            {
               tst_rslt = PASS;
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

               if (!Logger.between(pinTC, "", gainFactor, datastr))
               {
                  Tst_result = tst_rslt = FAIL;
                  results->pin_passed[pinTC] = FALSE; 
                  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
                  Opt.CResultsptr[pinTC].vtrm.gain = Opt.OldCalptr[pinTC].vtrm.gain; 
                  Opt.CResultsptr[pinTC].vtrm.offset = Opt.OldCalptr[pinTC].vtrm.offset;
               }
               else
               {
                  if (Tst_result != FAIL)
                     Tst_result = PASS;

                  if (Opt.resetCalFactors || Opt.loopCal)
                  {
                     Opt.CResultsptr[pinTC].vtrm.gain = gainFactor;
                     Opt.CResultsptr[pinTC].vtrm.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                  }
                  else if (!Opt.loopCal || !Opt.resetCalFactors)
                  {
                     addGain = gainFactor;
                     Opt.CResultsptr[pinTC].vtrm.gain *= addGain;
                     Opt.CResultsptr[pinTC].vtrm.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
                  }
               }
            }
            else
            {
               Opt.CResultsptr[pinTC].vtrm.gain = Opt.OldCalptr[pinTC].vtrm.gain; 
               Opt.CResultsptr[pinTC].vtrm.offset = Opt.OldCalptr[pinTC].vtrm.offset;
            }
         }
         else
         {//calculate vref gain & offset
            if ((pin_result[LOW][pinTC].vref == PASS) && (pin_result[HIGH][pinTC].vref == PASS))
            {
               tst_rslt = PASS;
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

               if (!Logger.between(pinTC, "", gainFactor, datastr))
               {
                  Tst_result = tst_rslt = FAIL;
                  results->pin_passed[pinTC] = FALSE; 
                  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
                  Opt.CResultsptr[pinTC].vref.gain = Opt.OldCalptr[pinTC].vref.gain; 
                  Opt.CResultsptr[pinTC].vref.offset = Opt.OldCalptr[pinTC].vref.offset;
               }
               else
               {
                  if ( Tst_result != FAIL )
                     Tst_result = PASS;

                  if (Opt.resetCalFactors || Opt.loopCal)
                  {
                     Opt.CResultsptr[pinTC].vref.gain = gainFactor;
                     Opt.CResultsptr[pinTC].vref.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                  }
                  else if (!Opt.loopCal || !Opt.resetCalFactors)
                  {
                     addGain = gainFactor;
                     Opt.CResultsptr[pinTC].vref.gain *= addGain;
                     Opt.CResultsptr[pinTC].vref.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
                  }
               }
            }
            else
            {
               Opt.CResultsptr[pinTC].vref.gain = Opt.OldCalptr[pinTC].vref.gain; 
               Opt.CResultsptr[pinTC].vref.offset = Opt.OldCalptr[pinTC].vref.offset;
            }
         }
      }  //pin loop for Gainfactor Check

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            

      if (Opt.boardType == Pec_HV)
	 disconnect_pins(pin, DCL, 0.001);

      Logger.displayFailPinList();
   }  //if (pins>0)

   if (results != NULL) delete results;
   return(Tst_result);   
}  //VRefVTrmCal


//***************************************************************************************************
tm_rslt HVTrmCal(Opt_struct &Opt)
{
   EVc_SearchResults pin_result;

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
//   char testattr[64];
   int pin_index = 0;
   int looplimit = 0;
//   int boardtypeIndex;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   //int32 Tcl_MIN = 0;
   //int32 Tch_MAX = 0;
//   float step;
//   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float RLimit = 0.0;
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   float addGain = 1.0;
   float PMU_MeasDelay = 10e-3;
   float calFloor = 0.0;

   float REFpt[2];

   REFpt[0] = Opt.hvtrm_high_pt;
   REFpt[1] = Opt.hvtrm_low_pt;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt Logger;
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
      if ( Opt.vtrm )
         calFloor = 2.5;
      else
         calFloor = 1.75;
      //Tcl_MIN = 0x0;
      //Tch_MAX = 0xFFFF;
      //Tcl_MIN = 0x0;
      //Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
      calFloor = 2.5;
      //Tcl_MIN = 0x17FF;
      //Tch_MAX = 0xE7FF;
      break;
      case Pec_HS:
      calFloor = 2.5;
      //Tcl_MIN = 0x0;
      //Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      calFloor = 2.5;
      //Tcl_MIN = 0x0;
      //Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0)
   {
      if( (Opt.boardType != Pec_HS) && (Opt.boardType != Pec_HD) )
      {
         printf("HVTRM not valid for PECFX/PECHV cards - Calibration not run!\n");
         return(NO_TEST);
      }
      
      sprintf(datastr, "Calibrate PEC HVTRM");
      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
      if (Opt.calLoopNum > 0)
         testID += (Opt.calLoopNum * calLoopInc);
      Logger.setTestID(testID);

      InitCalData(EVc_HVtrm_Cal, Opt, pin_result); //initialize cal structure

      //******************************
      //   HVTRM
      //******************************
      DiagMaxLineFilter::create()->reset();

      levels(test_pins, 0, 3, 1.0, 2.0, 0.01 ,0.01 ,-0.01, -0.01, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);

      looplimit = 2;

      pin_mode(test_pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT,  __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      write_int(DCLCR, test_pins, 0xC000000); //disable clamps

      write_int(DCLCR, test_pins, 0x3000000); //put vterm into high voltage mode

      if (!Opt.useSerialMeas)
         connect_pins(test_pins, DCL, 0.005);

//          //__HACK__HACK__HACK__  This should be taken care of by the cal
//          //file loader if the board S/Ns don't match
//       if (Opt.resetCalFactors)
//       {
// 	 switch(Opt.boardType)
// 	 {
// 	 case Pec_HS:
// 	 case Pec_HD:
// 	    write_float(PEHVTRMGN, test_pins, 1.0);
// 	    write_float(PEHVTRMOF, test_pins, 0.0);
// 	    break;
// 	 }
//       }

      for (loop = 0; loop < looplimit; loop++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
//         tb_loop = loop;
            sprintf(datastr, "HVTRM @ %5.2fV", REFpt[loop]);

         Logger.setUpper( REFpt[loop] + GetHVtrmAcc(REFpt[loop], Opt.guardband, Calibration) );
         Logger.setLower( REFpt[loop] - GetHVtrmAcc(REFpt[loop], Opt.guardband, Calibration) );
         Logger.setTarget( REFpt[loop] );

	 write_float(PEHVTRM, test_pins, REFpt[loop]); //levels statement does not support HVTRM yet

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
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
            
//            tb_pin_index = pin_index; //TestBay Variable
            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            if (Opt.useSerialMeas)
            {
            	connect_pins(pin, DCL, 0.005);
            }

            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               value[loop][pinTC] = REFpt[loop];
            else
            {
               if (Opt.useSerialMeas)
               {
                  switch(Opt.measInstr)
                  {
                     case MeasUsingPMU:
                        value[loop][pinTC] = MeasureVoltageAdc(pin, 6.5, PMU_MeasDelay, -2.5, 15.0);
                     break;
                     case MeasUsingDmm:
                     value[loop][pinTC] = MeasureVoltageDmm (pin, 25.0);
                     break;
                  }
               }
               else
                  value[loop][pinTC] = ppmu_meas[pin_index];
            }

            expect[loop][pinTC] = REFpt[loop];
            if (!Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) )
            {
               Tst_result  = FAIL;
                  pin_result[loop][pinTC].hvtrm = FAIL;
               Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
            }
            else if ( Tst_result != FAIL )
               Tst_result = PASS;
               BreakPoint_Levels(pin_result[loop][pinTC].hvtrm, "HVTRM Test Breakpoint");

            if (Opt.useSerialMeas)
            	disconnect_pins(pin, DCL, 0.005);
         }  //for pin_index

         Logger.incrementTestID(testPointInc);
      }  //cal point loop

      if (!Opt.useSerialMeas)
         disconnect_pins(test_pins, DCL, 0.001);

      // Calculate calibration factors        
      float gainFactor = 0.0;
      sprintf(datastr, "HVTRM Gainfactor Check");
      Logger.displaySubTitle(datastr);
      Logger.setTarget( NOMGAIN );
      Logger.setUpper( GetMaxGain(Opt.boardType) );
      Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
         
         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         {//calculate vtrm gain & offset
            if ((pin_result[LOW][pinTC].hvtrm == PASS) && (pin_result[HIGH][pinTC].hvtrm == PASS))
            {
               tst_rslt = PASS;
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(value[LOW][pinTC] - value[HIGH][pinTC]);

               if (!Logger.between(pinTC, "", gainFactor, datastr))
               {
                  Tst_result = tst_rslt = FAIL;
                  results->pin_passed[pinTC] = FALSE; 
                  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
                  Opt.CResultsptr[pinTC].vtrmHV.gain = Opt.OldCalptr[pinTC].vtrmHV.gain; 
                  Opt.CResultsptr[pinTC].vtrmHV.offset = Opt.OldCalptr[pinTC].vtrmHV.offset;
               }
               else
               {
                  if (Tst_result != FAIL)
                     Tst_result = PASS;

                  if (Opt.resetCalFactors || Opt.loopCal)
                  {
                     Opt.CResultsptr[pinTC].vtrmHV.gain = gainFactor;
                     Opt.CResultsptr[pinTC].vtrmHV.offset = expect[HIGH][pinTC] - (value[HIGH][pinTC] * gainFactor) + ((1 - gainFactor) * calFloor);
                  }
                  else if (!Opt.loopCal || !Opt.resetCalFactors)
                  {
                     addGain = gainFactor;
                     Opt.CResultsptr[pinTC].vtrmHV.gain *= addGain;
                     Opt.CResultsptr[pinTC].vtrmHV.offset += expect[LOW][pinTC] - (addGain * value[LOW][pinTC]);
                  }
               }
            }
            else
            {
               Opt.CResultsptr[pinTC].vtrmHV.gain = Opt.OldCalptr[pinTC].vtrmHV.gain; 
               Opt.CResultsptr[pinTC].vtrmHV.offset = Opt.OldCalptr[pinTC].vtrmHV.offset;
            }
         }
      
      }  //pin loop for Gainfactor Check

      write_int(DCLCR, test_pins, 0x2000000); //put vterm into normal mode
      write_float(PEHVTRM, test_pins, 0.0); //levels statement does not support HVTRM yet
      write_int(DCLCR, test_pins, 0x8000000); //enable clamps

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            

      Logger.displayFailPinList();
   }  //if (pins>0)

   if (results != NULL) delete results;
   return(Tst_result);   
}  //HVTrmCal


//***************************************************************************************************

tm_rslt VRefCalHV(Opt_struct &Opt)
{
   EVc_SearchResults pin_result;

   tm_rslt Tst_result = NO_TEST;
   tm_rslt tst_rslt = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   char datastr[1024];
//   char testattr[64];
   int pin_index = 0;
   int looplimit = 0;
//   int boardtypeIndex;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
//   float step;
//   float setval = 0.0;
//   float vervalue = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;

   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float expected = 0.0;  
//   float RangeVal   = 20e-3;
//   float IdealRange = 25e-3;
//   float LRange = 0.0;
   //float addGain = 1.0;
   float PMU_MeasDelay = 10e-3;
   float dac_offset = 2.0;

   float REFpt[2];

   REFpt[0] = Opt.vref_high_pt;
   REFpt[1] = Opt.vref_low_pt;

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   DiagCriteriaFlt Logger;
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
   Tcl_MIN = 0x17FF;
   Tch_MAX = 0xE7FF;

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0){
      InitCalData(EVc_VrefVtrm_Cal, Opt, pin_result); //initialize cal structure
      
      int32 ii = 0;
      for( ii = 0; ii < 2; ii++){ //loop through vref_lo and vref_hi references
         if(ii)
            sprintf(datastr, "Calibrate PEC VREF_H");
         else
            sprintf(datastr, "Calibrate PEC VREF_L");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 	 
	 //******************************
	 //   VREF for PECHV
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
	 {
	    write_int(DCLCR2, test_pins, 0x2C);
	 }else{
	    write_int(DCLCR2, test_pins, 0x25);
	 }

	 looplimit = 2;

	 if (!Opt.useSerialMeas)
	    connect_pins(test_pins, DCL, 0.005);


// // 	    tr_write_int(PERLY, test_pins, 0x3, 0);     //Close DCL relay, bypass compare attenuator.
//          //__HACK__HACK__HACK__  This should be taken care of by the cal
//          //file loader if the board S/Ns don't match
// 	 if (Opt.resetCalFactors)
// 	 {
//  	    write_float(PEVREFGNH, test_pins, 1.0);
//  	    write_float(PEVREFOFH, test_pins, 0.0);
//  	    write_float(PEVREFGNL, test_pins, 1.0);
//  	    write_float(PEVREFOFL, test_pins, 0.0);
// 	 }

	 for (loop = 0; loop < looplimit; loop++)
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	    	    
//	    tb_loop = loop;
 	    if(ii)
 	       sprintf(datastr, "VREF_H @ %5.2fV", REFpt[loop]);
 	    else
 	       sprintf(datastr, "VREF_L @ %5.2fV", REFpt[loop]);

	    Logger.setUpper( REFpt[loop] + GetVrefAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	    Logger.setLower( REFpt[loop] - GetVrefAcc(REFpt[loop], Opt.guardband, Opt.boardType, Calibration) );
	    Logger.setTarget( REFpt[loop] );

	    if(ii){
	       write_float(PEVREFH, test_pins, REFpt[loop]);
 	       sprintf(datastr, "VREF_H @ %5.2fV", REFpt[loop]);
	    }else{
	       write_float(PEVREFL, test_pins, REFpt[loop]);
 	       sprintf(datastr, "VREF_L @ %5.2fV", REFpt[loop]);
	    }
	    
	    if (!Opt.useSerialMeas){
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
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	       	       
//	       tb_pin_index = pin_index; //TestBay Variable
	       pin   = test_pins.GetPgid(pin_index); 
//	       tb_pin = pin; //TestBay Variable
	       pinTC = pin.GetTCNum();
//	       tb_pinTC = pinTC; //TestBay Variable
	       
	       if (Opt.useSerialMeas)
	       {
		  tr_write_int(PERLY, ~pinTC, 0xF, 0);  //Close MEAS and PE relay
	       }

	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  value[loop][pinTC] = REFpt[loop];
	       else
	       {
		  if (Opt.useSerialMeas)
		  {
		     switch(Opt.measInstr)
		     {
		     case MeasUsingPMU:
                        value[loop][pinTC] = MeasureVoltageAdc(pinTC, 6.5, PMU_MeasDelay, -2.0, 15.5);
			break;
                     case MeasUsingDmm:
			value[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
			break;
		     }
		  }
		  else
		     value[loop][pinTC] = ppmu_meas[pin_index];
	       }

	       expect[loop][pinTC] = REFpt[loop];
	       if (!Logger.between( pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) )
	       {
		  Tst_result  = FAIL;
		  pin_result[loop][pinTC].vref = FAIL;
		  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
	       }
	       else if ( Tst_result != FAIL )
		  Tst_result = PASS;
	    
               if(ii)
                  BreakPoint_Levels(pin_result[loop][pinTC].vref, "VREF_H Test Breakpoint");
               else
                  BreakPoint_Levels(pin_result[loop][pinTC].vref, "VREF_L Test Breakpoint"); 

	       if (Opt.useSerialMeas)
		  tr_write_int(PERLY, ~pinTC, 0xA, 0);  //open MEAS and PE relay
// 	       {
//                   tr_write_int(PERLY, ~pinTC, 0x20, 0);  //Open BUS relay
// 	       }
	    }  //for pin_index

            Logger.incrementTestID(testPointInc);
	 }  //cal point loop
      
	 if (!Opt.useSerialMeas)
	    disconnect_pins(test_pins, DCL, 0.001);

      // Calculate calibration factors        
	 double gainFactor = 0.0;
//         double offFactor = 0.0;
         if(ii)
            sprintf(datastr, "VREF_H Gainfactor Check");
         else
            sprintf(datastr, "VREF_L Gainfactor Check");
         Logger.displaySubTitle(datastr);
	 Logger.setTarget( NOMGAIN );
	 Logger.setUpper( GetMaxGain(Opt.boardType) );
	 Logger.setLower( GetMinGain(Opt.boardType) );
      Logger.setUnit("");

	 for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
	 {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	    
	    pin = test_pins.GetPgid(pin_index);
	    pinTC = pin.GetTCNum();

            //calculate vref gain & offset
            if ((pin_result[LOW][pinTC].vref == PASS) && (pin_result[HIGH][pinTC].vref == PASS))
            {
               tst_rslt = PASS;
               gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC]) / (value[LOW][pinTC] - value[HIGH][pinTC]);
//	       double gainPrime = 1/gainFactor;
//	       double offPrime = 0.0;
	       
               if (!Logger.between(pinTC, "", gainFactor, datastr)){
		  Tst_result = tst_rslt = FAIL;
                  results->pin_passed[pinTC] = FALSE; 
                  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
                  if(ii)
                  {
                     Opt.CResultsptr[pinTC].vrefH.gain = Opt.OldCalptr[pinTC].vrefH.gain; 
                     Opt.CResultsptr[pinTC].vrefH.offset = Opt.OldCalptr[pinTC].vrefH.offset;
                  }
                  else
                  {
                     Opt.CResultsptr[pinTC].vrefL.gain = Opt.OldCalptr[pinTC].vrefL.gain; 
                     Opt.CResultsptr[pinTC].vrefL.offset = Opt.OldCalptr[pinTC].vrefL.offset;
                  }
               }
               else
               {
                  if ( Tst_result != FAIL )
                     Tst_result = PASS;

                  if (Opt.resetCalFactors || Opt.loopCal)
                  {
                     if(ii)
                     {
                        Opt.CResultsptr[pinTC].vrefH.gain = gainFactor;
			Opt.CResultsptr[pinTC].vrefH.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     }
                     else
                     {
                        Opt.CResultsptr[pinTC].vrefL.gain = gainFactor;
			Opt.CResultsptr[pinTC].vrefL.offset = expect[LOW][pinTC] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset);
                     }
                  }
                  /*else if (!Opt.loopCal || !Opt.resetCalFactors)
                  {
                     addGain = gainFactor;
                  }*/
               }
            }
            else
            {
               if(ii)
               {
                  Opt.CResultsptr[pinTC].vrefH.gain = Opt.OldCalptr[pinTC].vrefH.gain; 
                  Opt.CResultsptr[pinTC].vrefH.offset = Opt.OldCalptr[pinTC].vrefH.offset;
               }
               else
               {
                  Opt.CResultsptr[pinTC].vrefL.gain = Opt.OldCalptr[pinTC].vrefL.gain; 
                  Opt.CResultsptr[pinTC].vrefL.offset = Opt.OldCalptr[pinTC].vrefL.offset;
               }
            }
	 }  //pin loop for Gainfactor Check

	 pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
	 set_pins(test_pins, LS_OFF , "", __FILE__, __LINE__ );

	 tr_write_int(PERLY, test_pins, 0x2, 0);     //Open DCL relay, bypass compare attenuator.
	 write_int(DCLCR, test_pins, 0xC004000); //disable clamp/disable resistive load
	 write_int(DCLCR2, test_pins, 0x24); //disconnect resistors
      }

      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);            

      Logger.displayFailPinList();
   }  //if (pins>0)

   if (results != NULL) delete results;
   return(Tst_result);   
}  //VRefVTrmCal

//***************************************************************************************************
