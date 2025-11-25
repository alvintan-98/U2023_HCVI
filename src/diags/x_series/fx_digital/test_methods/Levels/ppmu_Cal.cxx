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
// Module:  ppmu_Cal.cxx
//
// Purpose: External functions for PPMU calibration.
//
// History:
//          061130 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_funcs.hxx>
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include "diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

static const int NUM_PPMU_AVGS = 100;

////******************************************************************************////            
////*****************     PPMU Voltage Calibration      **************************////
////******************************************************************************////

tm_rslt PpmuVoltageMeasCal(Opt_struct Opt)
{
   tm_rslt           Tst_result          = NO_TEST;
//   boolean           save_cal_factors    = TRUE;
   float             addGain             = 1.0;
   int               pins;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              testattr[64];
   dcv_PinFilter     PinFilter;

   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);
   

   EVc_SearchResults pin_result;
   
//   float expect[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins, cage_pins;
   XS_VerifyPinGroup(test_pins);

   int          pin_index = 0;
   int          cage_index = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head;   

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   int          pepmem_index = 0;
//   float        forceVoltage = 0.0;
//   float        voltageForce = 0.0;
   float        PEPMEM_pt[NUM_CAL_POINTS];
   float        ppmu_meas_range;
   float        ppmuStart = Opt.ppmu_vm_low_pt;
   float        ppmuStop  = Opt.ppmu_vm_high_pt;
   float        ppmu_value[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];
   float        gainFactor = 0.0;
   float        max_limit     = 0.0;
   float        min_limit     = 0.0;
   //float        dac_offset = 0.0;

   PEPMEM_pt[LOW] = ppmuStart;
   PEPMEM_pt[HIGH] = ppmuStop;
//   const char *STIMSG[] = { "OK", "WARNING", "ERROR"};

   /*switch(Opt.boardType)
   {
      case Pec_FX:
	 dac_offset = 2.5;
	 break;
      case Pec_HV:
	 dac_offset = 2.0;
	 break;
      case Pec_HS:
	 dac_offset = 2.5;
	 break;
      case Pec_HD:
	 dac_offset = 2.5;
	 break;
   }*/

   // don't run if no pins are configured
      pins = test_pins.NumPins();
      
      if ( pins > 0 ) {//if (pins>0)
	 InitCalData(EVc_PpmuMV_Cal, Opt, pin_result); //initialize and load calfactors
	 ppmu_meas_range = reg_limits[PEPMEM + PEPMEM_range[Opt.boardType].start].max_limit;
 	 pepmem_index = 0;
 
	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 0.0e-3, 10.0e-3, -0.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);
	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);

	 write_int(DCLCR, test_pins, 0xC); //disable loads
        write_int(DCLCR, test_pins, 0xC000000); //disable clamps
       	 
	 boolean pmu_measure_good = TRUE;
	 pinTC = 0;
	    
//// ***********************               
////  PPMU VM CALIBRATION
//// ***********************
 
	 double pmu_result[NUM_CAL_POINTS];
//	 double start_time = ev_GetTime();
     	 snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Voltage Measure");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 DiagMaxLineFilter::create()->reset();
         pepmem_index = 0;
	 
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }

	 for ( int loop = 0; loop < NUM_CAL_POINTS; loop++ ) {
	    for( cage_index = 0; cage_index < ev_ts->TesterHWConfig.tester_config.InstalledDigitalCages.GetDigitalNumCage(); cage_index++ ) {
 	       cage_pins = PinFilter.GetCagePins(test_pins, cage_index);
 	       if( cage_pins.NumPins() > 0 ) {

		   XS_VerifyPinGroup(cage_pins);

                  pin = cage_pins.GetPgid(0);
                  pinTC = pin.GetTCNum();
                  ppmu_value[loop][pinTC] = 0.0;

                  Logger.setTarget(PEPMEM_pt[loop]);
                  Logger.setUpper( max_limit = PEPMEM_pt[loop] + GetPpmuMeasureAcc(PEPMEM_pt[loop], (evR_PEPMEM_enum)(pepmem_index+PEPMEM_range[Opt.boardType].start), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
                  Logger.setLower( min_limit = PEPMEM_pt[loop] - GetPpmuMeasureAcc(PEPMEM_pt[loop], (evR_PEPMEM_enum)(pepmem_index+PEPMEM_range[Opt.boardType].start), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
                  snprintf(datastr, sizeof(datastr), "DVM Meas @ %6.2fV", PEPMEM_pt[loop]);

//                  voltage_pmu( cage_pins, PEPMEM_pt[loop], PEPMEM_pt[loop], 200e-3, -200e-3, 200e-3,
//                               APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

//                  current_ppmu(cage_pins, 0.0, 5.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 20e-3, ev_MinorId::NIL, __FILE__, __LINE__);

                  voltage_pmu( cage_pins, PEPMEM_pt[loop], PEPMEM_pt[loop], 20e-3, -20e-3, 20e-3,
                               APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

                  current_ppmu(cage_pins, 0.0, 5.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 15e-3, ev_MinorId::NIL, __FILE__, __LINE__);

                  pmu_result[loop] = MeasureVoltageDmm (pin, 25.0);
                  if ( EVt_CONNECTED_TO_TESTER == FALSE )
                     pmu_result[loop] = PEPMEM_pt[loop];
	    
                  if ( !Logger.between(pinTC, "datastr", pmu_result[loop], DLOG_SCALE_AUTO, datastr )) {
                     pin_result[loop][pinTC].ppmumv = FAIL;
                     Tst_result  = FAIL;
                     pmu_measure_good = FALSE;
                     Opt.CResultsptr[pinTC].Valid  = 0;// 0=bad cal; 1=good cal
                     BreakPoint_Levels(pin_result[loop][pinTC].ppmumv, "PMU measurement");
                  } else {//else
                     snprintf(datastr, sizeof(datastr), "PPMU MV Cal @ %6.2fV", PEPMEM_pt[loop]);
                     if (PEPMEM_pt[loop] < 0)
                        sprintf(testattr, " PPMU MV @ %6.3f mV", PEPMEM_pt[loop] * 1000);
                     else
                        sprintf(testattr, " PPMU MV @ %6.3f V", PEPMEM_pt[loop]);

                     Logger.setTarget(pmu_result[loop]);
                     Logger.setUpper( max_limit = pmu_result[loop] + GetPpmuMeasureAcc(pmu_result[loop], (evR_PEPMEM_enum)(pepmem_index+PEPMEM_range[Opt.boardType].start), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
                     Logger.setLower( min_limit = pmu_result[loop] - GetPpmuMeasureAcc(pmu_result[loop], (evR_PEPMEM_enum)(pepmem_index+PEPMEM_range[Opt.boardType].start), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );

                     test_voltage_ppmu(cage_pins,
                                       min_limit,
                                       max_limit,
                                       ppmu_meas_range,
                                       100,
                                       200.0e-3,
                                       RSEQ,
                                       EV_DONT_CARE,
                                       ppmu_meas.data(),
                                       ev_MinorId::NIL,
                                       __FILE__,
                                       __LINE__);
	       
                     for ( pin_index = 0; pin_index < cage_pins.NumPins(); pin_index++ ) {
                        if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
		  
                        pin = cage_pins.GetPgid(pin_index);
                        pinTC = pin.GetTCNum();
                        if ( EVt_CONNECTED_TO_TESTER == FALSE )
                           ppmu_value[loop][pinTC] = PEPMEM_pt[loop];
                        else
                           ppmu_value[loop][pinTC] = ppmu_meas[pin_index];
		  
                        if ( !Logger.between(pinTC, "", ppmu_value[loop][pinTC], DLOG_SCALE_AUTO, testattr )) {
                           pin_result[loop][pinTC].ppmumv = FAIL;
                           Tst_result  = FAIL;
                           Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
                        } else if ( Tst_result != FAIL )
                           Tst_result = PASS;
                        BreakPoint_Levels(pin_result[loop][pinTC].ppmumv, "PPMU Voltage Measure Cal");
                     }//for(pin_index)
                  }

                  current_ppmu(cage_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, ev_MinorId::NIL, __FILE__, __LINE__);
                  voltage_pmu( cage_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                               REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

               } //if(cage_pins>0)
            }//for(cage_index)	 
            Logger.incrementTestID(100000);
	 }  //cal point loop

//// Calculate  calibration factors        
	 
	 for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	    	    
	    pin = test_pins.GetPgid(pin_index);
	    pinTC = pin.GetTCNum();
	    
	    if ( pmu_measure_good && (pin_result[HIGH][pinTC].ppmumv == PASS) && (pin_result[LOW][pinTC].ppmumv == PASS) ) {
	       gainFactor = ( (pmu_result[HIGH] - pmu_result[LOW])/(ppmu_value[HIGH][pinTC] - ppmu_value[LOW][pinTC]) );

	       if ( Opt.resetCalFactors ) {
		  Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain = gainFactor;
		  Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset = pmu_result[LOW] - Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain * ppmu_value[LOW][pinTC];
	       } else {
		  addGain = gainFactor; 
		  Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain *= addGain;
		  Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset += pmu_result[LOW] - addGain * ppmu_value[LOW][pinTC];
	       }
	    } else {
	       Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain = Opt.OldCalptr[pinTC].ppmum[pepmem_index].gain; 
	       Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset = Opt.OldCalptr[pinTC].ppmum[pepmem_index].offset;
	    }
	    //end check for valid gainfactor
	 }  //pin loop	 
 	 evK_load_caltable(EVk_LEVELS_KEY,  Opt.CResultsptr,  sizeof(Opt.CResultsptr[0]), ev_GetMaxTesterPin(), thloop);
 	 if ( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("calfile written - break after PPMU Voltage Measure Cal");
      }//if(pins>0)
      Logger.displayFailPinList(); 
      return(Tst_result);   
}  //PpmuVoltageMeasCal
//// ***** end VM Cal ************************************************                  	 

tm_rslt PpmuVoltageForceCal(Opt_struct Opt)
{
   tm_rslt           Tst_result          = NO_TEST;
//   boolean           save_cal_factors    = TRUE;
   float             addGain             = 1.0;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              bdname[16];
   char              testattr[64];

   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);
   
   EVc_SearchResults pin_result;
  
   float expect[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   int          pin_index = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head;   
   static const int32 MAX_MEAS_LOOPS = 5;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   float sorted_ppmu_meas[MAX_MEAS_LOOPS][MAX_TESTER_PINS_ARRAYSIZE];                 
   
   for(int ii = 0; ii < MAX_MEAS_LOOPS; ii++)
      for(int jj = 0; jj < MAX_TESTER_PINS_ARRAYSIZE; jj++)
	 sorted_ppmu_meas[ii][jj] = 0.0;
   
   int32        numMeasurements = 1;
   int32        measIndex = 0;
   //int          pepmem_index = 0;
//   float        forceVoltage = 0.0;
//   float        voltageForce = 0.0;
   //float        PEPMEM_pt[NUM_CAL_POINTS];
   //float        ppmu_meas_range;
   float        ppmuStart = Opt.ppmu_vm_low_pt;
   float        ppmuStop  = Opt.ppmu_vm_high_pt;
   float        ppmu_value[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];
   float        gainFactor = 0.0;
   float        max_limit     = 0.0;
   float        min_limit     = 0.0;
   float        dac_offset = 0.0;

   //PEPMEM_pt[LOW] = ppmuStart;
   //PEPMEM_pt[HIGH] = ppmuStop;
//   const char *STIMSG[] = { "OK", "WARNING", "ERROR"};
		  
   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
	 dac_offset = 2.5;
	 sprintf(bdname, "PECFX");
	 break;
      case Pec_HV:
	 dac_offset = 2.0;
	 numMeasurements = MAX_MEAS_LOOPS;
	 sprintf(bdname, "PECHV");
	 break;
      case Pec_HS:
	 dac_offset = 2.5;
	 sprintf(bdname, "PECHS");
	 break;
      case Pec_HD:
	 dac_offset = 2.5;
	 sprintf(bdname, "PECHD");
	 break;
   } 

   // don't run if no pins are configured or LB status is not good
   if (test_pins.NumPins() > 0)
   {
      //ppmu_meas_range = reg_limits[PEPMEM + PEPMEM_range[Opt.boardType].start].max_limit;
      //pepmem_index = 0;

      levels(test_pins, 0.0, 3.0, 1.0, 2.0, 0.0e-3, 0.0e-3, -0.0e-3, -0.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);
      write_int(PETCL, test_pins, 0x0);  
      write_int(PETCH, test_pins, 0xFFFF);
      write_int(DCLCR, test_pins, 0xC); //disable loads
        write_int(DCLCR, test_pins, 0xC000000); //disable clamps
	 
// **************************** Calibration Structure Initialization *****************************     
      InitCalData(EVc_PpmuFV_Cal, Opt, pin_result); //initialize and load calfactors
	 
      if ( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("before cal - default cal factors loaded");
      boolean pmu_measure_good = TRUE;
      pinTC = 0;

      if ( pmu_measure_good )
      {
//// ********************************
////  PPMU VF CALIBRATION
//// ********************************      
	    float PPMUVFpt[NUM_CAL_POINTS] = {Opt.ppmu_vf_low_pt, Opt.ppmu_vf_high_pt};
	    snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Voltage Force");
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
            int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
            if (Opt.calLoopNum > 0)
               testID += (Opt.calLoopNum * calLoopInc);
            Logger.setTestID(testID);
	    DiagMaxLineFilter::create()->reset();


	    for ( int loop = 0; loop < 2; loop++ ) {//loop through cal points
	       snprintf(datastr, sizeof(datastr), "PPMU VF Cal @ %5.2fV", PPMUVFpt[loop]);
               if (PPMUVFpt[loop] < 0)
                  sprintf(testattr, " FV @ %6.3f mV", PPMUVFpt[loop] * 1000);
               else
                  sprintf(testattr, " FV @ %6.3f V", PPMUVFpt[loop]);
	       
	       Logger.setTarget(PPMUVFpt[loop]);
	       Logger.setUpper( max_limit = PPMUVFpt[loop] + GetPpmuForceAcc(PPMUVFpt[loop], Opt.ppmu_guardband, (dcv_BoardType)Opt.boardType, Opt.Execution_Mode) );
	       Logger.setLower( min_limit = PPMUVFpt[loop] - GetPpmuForceAcc(PPMUVFpt[loop], Opt.ppmu_guardband, (dcv_BoardType)Opt.boardType, Opt.Execution_Mode) );

	       voltage_ppmu(test_pins, PPMUVFpt[loop], 10.0e-3, APPLY, 10e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	       

//for HV cards take 5 measurements and sort. Then throw away highest and lowest 2 measurements.
//This is to insure that cal does not see spike.
	       for(measIndex = 0; measIndex < numMeasurements; measIndex++)
	       { 
		  test_voltage_ppmu(test_pins,
				    min_limit,
				    max_limit,
				    PPMUVFpt[loop],
				    100,
				    500.0e-3,
				    RSEQ,
				    EV_DONT_CARE,
				    ppmu_meas.data(),
				    ev_MinorId::NIL,
				    __FILE__,
				    __LINE__);

	       //copy measurements into array to sort		  
		  for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }		     
		     sorted_ppmu_meas[measIndex][pin_index] = ppmu_meas[pin_index];
		  }
	       }

	       //sort array of measurements
	       float value = 0.0;
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
		  for(int xx = 1; xx < numMeasurements; xx++)
		     {
			value = sorted_ppmu_meas[xx][pin_index];
			int yy = xx - 1;
			while( (yy >= 0) && (sorted_ppmu_meas[yy][pin_index] > value) )
			{
			   sorted_ppmu_meas[yy+1][pin_index] = sorted_ppmu_meas[yy][pin_index];
			   yy = yy - 1;
			}
			sorted_ppmu_meas[yy+1][pin_index] = value;
		     }
	       }
	       //done sorting
	       

	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
		  
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
		  
		  pin = test_pins.GetPgid(pin_index);
		  pinTC = pin.GetTCNum();
		  
		  if ( EVt_CONNECTED_TO_TESTER == FALSE )
		     ppmu_value[loop][pinTC] = PPMUVFpt[loop];
		  else
		     ppmu_value[loop][pinTC] = sorted_ppmu_meas[(numMeasurements-1)/2][pin_index];// ppmu_meas[pin_index];


		  //		     ppmu_value[loop][pinTC] = MeasureVoltageDmm (Opt.levelsMeterMan, pin, 25.0);

		  
		  expect[loop][pinTC] = PPMUVFpt[loop];
		  
		  if ( !Logger.between(pinTC, testattr, ppmu_value[loop][pinTC], DLOG_SCALE_AUTO, testattr) ) {
		     pin_result[loop][pinTC].ppmufv = FAIL;
		     Tst_result  = FAIL;
		     Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
		  } else if ( Tst_result != FAIL )
		     Tst_result = PASS;
		  BreakPoint_Levels(pin_result[loop][pinTC].ppmufv, "PPMU Voltage Force Cal");
	       }//for(pin_index)
	       
	       write_int(PECAL, test_pins, 0xA0AA); // cleanup
	       write_int(PERLY, test_pins, 0xAA);//open CAL/PPMU/MEAS/DCL relays

	       voltage_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

               Logger.incrementTestID(100000);
	    }  //cal point loop
	    //	 }
	 //// *****************end VF CAL************************************************************
	 
	 //// Calculate  calibration factors        
	    Logger.displaySubTitle("Gainfactor Check");
            Logger.setTestIDIncrement(0);
	    Logger.setTarget( NOMGAIN );
	    Logger.setUpper( GetMaxGain(Opt.boardType) );
	    Logger.setLower( GetMinGain(Opt.boardType) );
	    Logger.setUnit("");

	    for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	       
	       pin = test_pins.GetPgid(pin_index);
	       pinTC = pin.GetTCNum();
	       
	       //check for valid gainfactor (0.7 to 1.1)
	       if ( (pin_result[LOW][pinTC].ppmufv == PASS) && (pin_result[HIGH][pinTC].ppmufv == PASS) ) {
                     gainFactor = (expect[LOW][pinTC] - expect[HIGH][pinTC])/(ppmu_value[LOW][pinTC] - ppmu_value[HIGH][pinTC]);

		  if ( !Logger.between(pinTC, "", gainFactor, DLOG_SCALE_AUTO, "PPMU FV Gainfactor Check") ) {
		     pin_result[LOW][pinTC].ppmufv = FAIL;
		     pin_result[HIGH][pinTC].ppmufv = FAIL;
		     Tst_result  = FAIL;
		     Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
		     Opt.CResultsptr[pinTC].ppmufv.gain = Opt.OldCalptr[pinTC].ppmufv.gain;
		     Opt.CResultsptr[pinTC].ppmufv.offset = Opt.OldCalptr[pinTC].ppmufv.offset;
		  } else {
		     if ( Tst_result != FAIL )  Tst_result = PASS;
		     if ( Opt.resetCalFactors ) {
 			Opt.CResultsptr[pinTC].ppmufv.gain = gainFactor;
			Opt.CResultsptr[pinTC].ppmufv.offset = expect[LOW][pinTC] - (Opt.CResultsptr[pinTC].ppmufv.gain * ppmu_value[LOW][pinTC]) + (dac_offset*(1.0-Opt.CResultsptr[pinTC].ppmufv.gain));
 		     } else {
 			addGain = gainFactor;
			Opt.CResultsptr[pinTC].ppmufv.gain *= gainFactor;
 			Opt.CResultsptr[pinTC].ppmufv.offset += expect[LOW][pinTC] - (addGain * ppmu_value[LOW][pinTC]) + (dac_offset*(1.0-addGain));
 		     }
// 		     cout<<"gain = "<<Opt.CResultsptr[pinTC].ppmufv.gain<<"   offset = "<<Opt.CResultsptr[pinTC].ppmufv.offset<<endl;
		  }
	       } else {
		  Opt.CResultsptr[pinTC].ppmufv.gain = Opt.OldCalptr[pinTC].ppmufv.gain;
		  Opt.CResultsptr[pinTC].ppmufv.offset = Opt.OldCalptr[pinTC].ppmufv.offset;
	       }
	    }//pin_index
	    if ( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("PPMU Vf - after calfactors generated");
	 }//endif(dvm_measure_good)
   }  //if (test_pins.NumPins() > 0)
   Logger.displayFailPinList(); 
   evK_load_caltable(EVk_LEVELS_KEY,  Opt.CResultsptr,  sizeof(Opt.CResultsptr[0]), ev_GetMaxTesterPin(), thloop);
   return(Tst_result);   
}  //PpmuVoltageForceCal

//// *****************************************************************************////
//// ***************        PPMU Clamp Calibration         ***********************////
//// *****************************************************************************////

tm_rslt PpmuClampCal(Opt_struct Opt){
   tm_rslt           Tst_result          = NO_TEST;
//   boolean           save_cal_factors    = TRUE;
   float             addGain = 1.0;
   int               pins;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   float max_limit = 0.0;
   float min_limit = 0.0;
   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

   EVc_SearchResults pin_result;

   float        value[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   int          pin_index = 0;
   int32        pinTC;
//   int32        thloop = ev_ts->UserConfig.test_head;
   float        dac_offset = 0.0;
   float        clampI = 50.0e-6;
   float        clampSeparation = 1.0;
   boolean      useOvi = FALSE;

   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
	 dac_offset = 2.5;
	 clampI = 5.0e-6;
	 clampSeparation = 1.0;
	 break;
      case Pec_HV:
	 dac_offset = 2.0;
	 clampI = 5.0e-6;
	 clampSeparation = 4.0;
	 useOvi = FALSE;
	 write_int(PEISRCPMUC, test_pins, 0xF300);  //set PGL currents used for clamps
	 write_int(PEISNKPMUC, test_pins, 0xF300);  //set PGL currents used for clamps
	 break;
      case Pec_HS:
	 dac_offset = 2.5;
	 clampI = 5.0e-6;
	 clampSeparation = 4.0;
	 break;
      case Pec_HD:
	 dac_offset = 2.5;
	 clampI = 5.0e-6;
	 clampSeparation = 4.0;
	 break;
   } 

      pins = test_pins.NumPins();
      
      if ( pins > 0 ) {//if (pins>0)
	 
	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 0.0e-3, 0.0e-3, -0.0e-3, -0.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);
	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC); //disable loads
         write_int(DCLCR, test_pins, 0xC000000); //disable clamps

 // **************************** Calibration Structure Initialization *****************************     
	 InitCalData(EVc_PpmuClamp_Cal, Opt, pin_result); //initialize and load calfactors
	 
	 snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Clamp High");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 DiagMaxLineFilter::create()->reset();
	 
	 float PPCHpt[2] = {Opt.ppch_low_pt, Opt.ppch_high_pt}; 
	 float PPCLpt[2] = {Opt.ppcl_low_pt, Opt.ppcl_high_pt};

	 ////  PPCH CALIBRATION
	 pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
	 set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
	 
	 for ( int loop = 0; loop < 2; loop++ ) {
	    snprintf(datastr, sizeof(datastr), "PPCH @ %5.2fV", PPCHpt[loop]);
	    Logger.setTarget(PPCHpt[loop]);
	    Logger.setUpper( max_limit = PPCHpt[loop] + GetPpmuClampAcc(PPCHpt[loop],  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	    Logger.setLower( min_limit = PPCHpt[loop] - GetPpmuClampAcc(PPCHpt[loop],  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	    
	    if(!useOvi){
  	    current_ppmu(test_pins, clampI, clampI, ((PPCHpt[loop] - clampSeparation) > Opt.PPCL_MIN) ? (PPCHpt[loop] - clampSeparation) : Opt.PPCL_MIN,
			 PPCHpt[loop], POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);	    

	    test_voltage_ppmu(test_pins,
			      min_limit,
			      max_limit,
			      PPCHpt[loop],
			      NUM_PPMU_AVGS,
			      200.0e-3,
			      RSEQ,
			      EV_DONT_CARE,
			      ppmu_meas.data(),
			      ev_MinorId::NIL,
			      __FILE__,
			      __LINE__);
	    }

	    for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	       
	       pin = test_pins.GetPgid(pin_index);
	       pinTC = pin.GetTCNum();
	       
               if (useOvi){
		  current_ppmu(pin, 1.0e-9, clampI, ((PPCHpt[loop] - clampSeparation) > Opt.PPCL_MIN) ? (PPCHpt[loop] - clampSeparation) : Opt.PPCL_MIN,
			       PPCHpt[loop], POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);	    
		  current_pmu(pin, clampI, clampI, 15.5, -2.5, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
	       }

	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  value[loop][pinTC] = PPCHpt[loop] ;
	       else
		  if(useOvi)
		     value[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);//measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		  else
		     value[loop][pinTC] = ppmu_meas[pin_index];

	       if ( !Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
		  Tst_result  = FAIL;
		  pin_result[loop][pinTC].ppch = FAIL;
		  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
	       } else if ( Tst_result != FAIL )
		  
		  Tst_result = PASS;
	       BreakPoint_Levels(pin_result[loop][pinTC].ppch, "PPCH Test Breakpoint");

	       if(useOvi){
		  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3,
			      __FILE__, __LINE__, FALSE);
		  current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
	       }
	    }
	    if(!useOvi)
	    {	    
	       current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
	    }
            Logger.incrementTestID(100000);
	 }  //cal point loop
	 
//// Calculate PPCH calibration factors        
	 float gainFactor = 0.0;
	 Logger.displaySubTitle("Gainfactor Check");
         Logger.setTestIDIncrement(0);

	 Logger.setTarget( NOMGAIN );
	 Logger.setUpper( GetMaxGain(Opt.boardType) );
	 Logger.setLower( GetMinGain(Opt.boardType) );
	 Logger.setUnit("");
	 
	 for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	    
	    pin = test_pins.GetPgid(pin_index);
	    pinTC = pin.GetTCNum();
	    
	    //check for valid gainfactor (0.7 to 1.1)
	    if ( (pin_result[LOW][pinTC].ppch == PASS) && (pin_result[HIGH][pinTC].ppch == PASS) ) {
	       gainFactor = (PPCHpt[LOW] - PPCHpt[HIGH])/(value[LOW][pinTC] - value[HIGH][pinTC]);
	       if ( !Logger.between(pinTC, "", gainFactor, DLOG_SCALE_AUTO, "PPCL Gainfactor Check") ) {
		  Tst_result  = FAIL;
		  pin_result[LOW][pinTC].ppch = FAIL;
		  pin_result[HIGH][pinTC].ppch = FAIL;
		  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
		  Opt.CResultsptr[pinTC].ppch.gain = Opt.OldCalptr[pinTC].ppch.gain;
		  Opt.CResultsptr[pinTC].ppch.offset = Opt.OldCalptr[pinTC].ppch.offset;
	       } else {
		  if ( Tst_result != FAIL )  Tst_result = PASS;
		  if ( Opt.resetCalFactors ) {
		     Opt.CResultsptr[pinTC].ppch.gain = gainFactor;
		     Opt.CResultsptr[pinTC].ppch.offset = (PPCHpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset));
		  } else {
		     addGain = gainFactor;
		     Opt.CResultsptr[pinTC].ppch.gain *= gainFactor;
		     Opt.CResultsptr[pinTC].ppch.offset += (PPCHpt[LOW] - (value[LOW][pinTC] * addGain) + ((1 - addGain) * dac_offset));
		  }
	       }
	    } else {
	       Opt.CResultsptr[pinTC].ppch.gain = Opt.OldCalptr[pinTC].ppch.gain;
	       Opt.CResultsptr[pinTC].ppch.offset = Opt.OldCalptr[pinTC].ppch.offset;
	    }
	    //end check for valid gainfactor
	 }

         Logger.incrementTestID(100000);  //Make sure we bump the test ID so PPCL is unique
	 
	 ////  PPCL CALIBRATION

	 Logger.setUnit("V");
	 snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Clamp Low");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
		 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 DiagMaxLineFilter::create()->reset();
	 
	 for ( int loop = 0; loop < 2; loop++ ) {
	    snprintf(datastr, sizeof(datastr), "PPCL @ %5.2fV", PPCLpt[loop]);
	    Logger.setTarget(PPCLpt[loop]);
	    Logger.setUpper( max_limit = PPCLpt[loop] + GetPpmuClampAcc(PPCLpt[loop],  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	    Logger.setLower( min_limit = PPCLpt[loop] - GetPpmuClampAcc(PPCLpt[loop],  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
   
	    if(!useOvi){
	    current_ppmu(test_pins, -clampI, clampI, PPCLpt[loop], ((PPCLpt[loop] + clampSeparation) < Opt.PPCH_MAX) ? (PPCLpt[loop] + clampSeparation) : Opt.PPCH_MAX,
			 POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	    
	    test_voltage_ppmu(test_pins,
			      min_limit,
			      max_limit,
			      PPCLpt[loop],
			      NUM_PPMU_AVGS,
			      200.0e-3,
			      RSEQ,
			      EV_DONT_CARE,
			      ppmu_meas.data(),
			      ev_MinorId::NIL,
			      __FILE__,
			      __LINE__);
	    }
    
	    for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	       
	       pin = test_pins.GetPgid(pin_index);
	       pinTC = pin.GetTCNum();

               if (useOvi){
		  current_ppmu(pin, -1.0e-9, clampI, PPCLpt[loop], ((PPCLpt[loop] + clampSeparation) < Opt.PPCH_MAX) ? (PPCLpt[loop] + clampSeparation) : Opt.PPCH_MAX,
			       POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		  current_pmu(pin, -clampI, clampI, 15.5, -2.5, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
	       }
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  value[loop][pinTC] = PPCLpt[loop] ;
	       else
		  if(useOvi)
		     value[loop][pinTC] = MeasureVoltageDmm(pin, 25.0);
		  else
		     value[loop][pinTC] = ppmu_meas[pin_index];
	       
	       if ( !Logger.between(pinTC, "", value[loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
		  Tst_result  = FAIL;
		  pin_result[loop][pinTC].ppcl = FAIL;
		  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal
	       } else if ( Tst_result != FAIL )
		  Tst_result = PASS;
	       BreakPoint_Levels(pin_result[loop][pinTC].ppcl, "PPCL Test Breakpoint");

	    if(useOvi)
	       current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, __FILE__, __LINE__, FALSE);

	    current_ppmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);

	    }
	    write_int(PEPPCL, test_pins, 0x0);  
	    write_int(PEPPCH, test_pins, 0xFFFF);

            Logger.incrementTestID(100000);
	 }  //cal point loop

	 //// Calculate PPCL calibration factors        
	 Logger.displaySubTitle("Gainfactor Check");
         Logger.setTestIDIncrement(0);

	 Logger.setTarget( NOMGAIN );
	 Logger.setUpper( GetMaxGain(Opt.boardType) );
	 Logger.setLower( GetMinGain(Opt.boardType) );
	 Logger.setUnit("");

	 for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
	    
	    pin = test_pins.GetPgid(pin_index);
	    pinTC = pin.GetTCNum();
	    
	    //check for valid gainfactor (0.7 to 1.1)
	    if ( (pin_result[LOW][pinTC].ppcl == PASS) && (pin_result[HIGH][pinTC].ppcl == PASS) ) {
	       gainFactor = (PPCLpt[LOW] - PPCLpt[HIGH])/(value[LOW][pinTC] - value[HIGH][pinTC]);
	       if ( !Logger.between(pinTC, "", gainFactor, DLOG_SCALE_AUTO, "PPCL Gainfactor Check") ) {
		  Tst_result  = FAIL;
		  pin_result[LOW][pinTC].ppcl = FAIL;
		  pin_result[HIGH][pinTC].ppcl = FAIL;
		  Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
		  Opt.CResultsptr[pinTC].ppcl.gain = Opt.OldCalptr[pinTC].ppcl.gain;
		  Opt.CResultsptr[pinTC].ppcl.offset = Opt.OldCalptr[pinTC].ppcl.offset;
	       } else {
		  if ( Tst_result != FAIL )  Tst_result = PASS;
		  if ( Opt.resetCalFactors ) {
		     Opt.CResultsptr[pinTC].ppcl.gain = gainFactor;	  
		     Opt.CResultsptr[pinTC].ppcl.offset = (PPCLpt[LOW] - (value[LOW][pinTC] * gainFactor) + ((1 - gainFactor) * dac_offset));
		  } else {
		     addGain = gainFactor;
		     Opt.CResultsptr[pinTC].ppcl.gain *= gainFactor;	  
		     Opt.CResultsptr[pinTC].ppcl.offset += (PPCLpt[LOW] - (value[LOW][pinTC] * addGain) + ((1 - addGain) * dac_offset));
		  }
	       }
	    } else {
	       Opt.CResultsptr[pinTC].ppcl.gain = Opt.OldCalptr[pinTC].ppcl.gain;
	       Opt.CResultsptr[pinTC].ppcl.offset = Opt.OldCalptr[pinTC].ppcl.offset;
	    }
	    //end check for valid gainfactor
	    	 }
      } //PPMU Voltage Clamp Calibration Enable
      //   }
   Logger.displayFailPinList(); 
   return(Tst_result);   
}//end PPMU_Clamp_CalVer

//// *****************************************************************************////
//// ***************   end  PPMU Clamp Calibration         ***********************////
//// *****************************************************************************////

tm_rslt PpmuICal(Opt_struct Opt){
   tm_rslt           Tst_result          = NO_TEST;
//   boolean           save_cal_factors    = TRUE;
//   float             addGain = 1.0;
   int               pins;
   char              datastr[1024];
   char              tmpStr[1024];
   char              testattr[64];
   float             max_limit = 0.0;
   float             min_limit = 0.0;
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

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   EV_Pgid      channel_pins;
   dcv_PinFilter     PinFilter;

   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head;   

   int          pin_index      = 0;
//   int          board_index    = 0;
   int          peppmufi_index = 0;
   int          peppmufi_start = 0;
   int          peppmufi_stop  = 0;
   int          pepmem_index   = 0;
   int          pepmem_start   = 0;
   int          pepmem_stop    = 0;
//   int          ppmucm_index   = 0;
   int          ppmucm_start   = 0;
   //int          ppmucm_stop    = 0;
   int          index_offset   = 0; //used to shift the index to the first current range(skipping voltage ranges in PEPMEM register)
   int32        numMeasurements = 1;
   int32        measIndex = 0;
//   double       forceVoltage   = 0.0;
   double       R1_res         = 0.0;
   double       R2_res         = 0.0;
   double       R3_res         = 0.0;
   double       R4_res         = 0.0;
   double       R5_res         = 0.0;

   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_FX;//80.6
	 R2_res = DCV_R2_PPMU_RES_FX;
	 R3_res = DCV_R3_PPMU_RES_FX;
	 R4_res = DCV_R4_PPMU_RES_FX;
	 R5_res = DCV_R5_PPMU_RES_FX;
	 break;
      case Pec_HV:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HV;
	 R2_res = DCV_R2_PPMU_RES_HV;
	 R3_res = DCV_R3_PPMU_RES_HV;
	 R4_res = DCV_R4_PPMU_RES_HV;
	 numMeasurements = 5;
	 break;
      case Pec_HS:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HS;
	 R2_res = DCV_R2_PPMU_RES_HS;
	 R3_res = DCV_R3_PPMU_RES_HS;
	 R4_res = DCV_R4_PPMU_RES_HS;
	 R5_res = DCV_R5_PPMU_RES_HS;
	 break;
      case Pec_HD:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HS;
	 R2_res = DCV_R2_PPMU_RES_HS;
	 R3_res = DCV_R3_PPMU_RES_HS;
	 R4_res = DCV_R4_PPMU_RES_HS;
	 R5_res = DCV_R5_PPMU_RES_HS;
	 break;
   } 
      pins = test_pins.NumPins(); 

      if ( pins > 0 ) {//if (pins>0)      
	 float        PPMUCM_pt[MAX_NUM_CAL_POINTS] = {-1.0, 5.0, 0.0};
	
	 if (Opt.boardType == Pec_HV){
	    PPMUCM_pt[0] = -1.0;
	    PPMUCM_pt[1] = 20.0;
	 }
	 
	 float        PEPMEM_pt[EV_PEPMEM_MAX_INDEX][MAX_NUM_CAL_POINTS];
	 float        PEPPMUFI_pt[EV_PEPPMUFI_MAX_INDEX][MAX_NUM_CAL_POINTS];
	 
	 float ppmu_resistor = 1.0;
	 float ppmu_res_nom  = 1.0;
	 float res_tol       = 0.0;
	 float voltageForce  = 0.0;
	 
	 float   m_range[EV_PEPMEM_MAX_INDEX];
	 float   f_range[EV_PEPPMUFI_MAX_INDEX];
	 float   dac_offset[EV_PEPPMUFI_MAX_INDEX];
	 char    meas_range[EV_PEPMEM_MAX_INDEX][1024];
	 char    force_range[EV_PEPPMUFI_MAX_INDEX][1024];
	 
	 std::vector<ev_multi_float> ppmu_meas;
	 ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
	 
	 static const int32 MAX_MEAS_LOOPS = 5;
	 float sorted_ppmu_meas[MAX_MEAS_LOOPS][MAX_TESTER_PINS_ARRAYSIZE];                 

	 for(int ii = 0; ii < MAX_MEAS_LOOPS; ii++)
	    for(int jj = 0; jj < MAX_TESTER_PINS_ARRAYSIZE; jj++)
	       sorted_ppmu_meas[ii][jj] = 0.0;

	 float  ppmu_value[EV_PEPMEM_MAX_INDEX][MAX_NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];
	 float  expectValue[EV_PEPMEM_MAX_INDEX][MAX_NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];      
	 
//         int peppmufi_reg_index_start = PEPPMUFI_range[Opt.boardType].start;

         peppmufi_start = ppmucm_start = 0;
	 peppmufi_stop  = PEPPMUFI_range[Opt.boardType].stop - PEPPMUFI_range[Opt.boardType].start;
	 int pepmemI_reg_index_start   = PEPMEM_range[Opt.boardType].start + index_offset;
	 pepmem_start   = index_offset;
	 pepmem_stop    = PEPMEM_range[Opt.boardType].stop - PEPMEM_range[Opt.boardType].start;
	 //ppmucm_stop    = PEPPMUFI_range[Opt.boardType].stop - PEPPMUFI_range[Opt.boardType].start;
	 
	 sprintf(meas_range[pepmem_start],   "Range A");
	 sprintf(meas_range[pepmem_start+1], "Range B");
	 sprintf(meas_range[pepmem_start+2], "Range C");
	 sprintf(meas_range[pepmem_start+3], "Range D");
	 sprintf(meas_range[pepmem_start+4], "Range E");
	 
	 for ( pepmem_index = pepmem_start; pepmem_index < pepmem_stop; pepmem_index++ )
	    m_range[pepmem_index] = reg_limits[PEPMEM+pepmem_index+PEPMEM_range[Opt.boardType].start].max_limit * 0.95;
	 
	 sprintf(force_range[peppmufi_start],   "Range A");
	 sprintf(force_range[peppmufi_start+1], "Range B");
	 sprintf(force_range[peppmufi_start+2], "Range C");
	 sprintf(force_range[peppmufi_start+3], "Range D");
	 sprintf(force_range[peppmufi_start+4], "Range E");
	 
	 for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ){
	    f_range[peppmufi_index] = reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit * 0.95;
	    dac_offset[peppmufi_index]  = reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit;
	 }

	 EVc_SearchResults pin_result;
	 
	 
	 for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ){
	    PEPPMUFI_pt[peppmufi_index][HIGH]  =  reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit - ( (100.0 - Opt.ppmu_i_high_pt)/100.0 * (reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit * 2.0) ); 
	    PEPPMUFI_pt[peppmufi_index][LOW]   =  reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit - ( (100.0 - Opt.ppmu_i_low_pt)/100.0 * (reg_limits[PEPPMUFI+peppmufi_index+PEPPMUFI_range[Opt.boardType].start].max_limit * 2.0) ); 
	 }
	 
	 
	 for ( pepmem_index = pepmem_start; pepmem_index < pepmem_stop; pepmem_index++ ) {
	    PEPMEM_pt[pepmem_index][HIGH] = reg_limits[PEPMEM+pepmem_index+PEPMEM_range[Opt.boardType].start].max_limit - ( (100.0 - Opt.ppmu_i_high_pt)/100.0 * (reg_limits[PEPMEM+pepmem_index+PEPMEM_range[Opt.boardType].start].max_limit * 2.0) );
	    PEPMEM_pt[pepmem_index][LOW]  = reg_limits[PEPMEM+pepmem_index+PEPMEM_range[Opt.boardType].start].max_limit - ( (100.0 - Opt.ppmu_i_low_pt)/100.0 * (reg_limits[PEPMEM+pepmem_index+PEPMEM_range[Opt.boardType].start].max_limit * 2.0) );
	 }
	 
	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);
	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC000000); //disable clamps
	 
	 // **************************** Calibration Structure Initialization *****************************     
	 if ( Opt.Enable_PPMU_CMRR_Cal )  InitCalData(EVc_PpmuCMRR_Cal, Opt, pin_result); //initialize and load calfactors
	 if ( Opt.Enable_PPMU_IM_Cal )    InitCalData(EVc_PpmuMI_Cal, Opt, pin_result);   //initialize and load calfactors
	 if ( Opt.Enable_PPMU_IF_Cal ) 	  InitCalData(EVc_PpmuFI_Cal, Opt, pin_result);   //initialize and load calfactors

	 write_int(DCLCR, test_pins, 0xC); //disable loads
	 

//// ***********************
////  PPMU CMRR CALIBRATION
//// ***********************
	    if ( Opt.Enable_PPMU_CMRR_Cal && Opt.resetCalFactors ) {
	       snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU CMRR");
	       Logger.displaySubTitle(datastr);
               Logger.setTestIDIncrement(0);
               int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
               if (Opt.calLoopNum > 0)
                  testID += (Opt.calLoopNum * calLoopInc);
               Logger.setTestID(testID);
	       Logger.setUnit("");
	       Logger.setDisableScaling(FALSE);
	       Logger.setScale(DLOG_SCALE_AUTO);
	       DiagMaxLineFilter::create()->reset();
	       	       
	       for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ) {
		  for ( int loop = 0; loop < NUM_CAL_POINTS;  loop++ ) { // Hi/Lo points for each range
		     if ( test_pins.NumPins()>0 ) { //go
			snprintf(datastr, sizeof(datastr), " CMRR Cal@%6.2fV (%s)", PPMUCM_pt[loop], force_range[peppmufi_index]);
			
			Logger.setTarget(0.0); 
      			Logger.setUpper( max_limit = GetPpmuMeasureAcc(0.0, (evR_PEPMEM_enum)(pepmemI_reg_index_start+peppmufi_index), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
			Logger.setLower( min_limit = -GetPpmuMeasureAcc(0.0, (evR_PEPMEM_enum)(pepmemI_reg_index_start+peppmufi_index), Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
			
			if ( loop==1 )
			   voltage_ppmu(test_pins, PPMUCM_pt[loop], PPMUCM_pt[loop], APPLY, 
					10e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
			else
			   voltage_ppmu(test_pins, PPMUCM_pt[loop], PPMUCM_pt[loop], APPLY,
					10e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
			
			write_int(PERLY, test_pins, 0xEC);//open BUS, close PPMU/MEAS relays
			write_int(PETCL, test_pins, 0x0);  
			write_int(PETCH, test_pins, 0xFFFF);
			write_int(DCLCR, test_pins, 0xC000000); //disable clamps

			test_current_ppmu(test_pins,
					  min_limit, 
					  max_limit, 
					  f_range[peppmufi_index],
					  NUM_PPMU_AVGS,
					  200e-3,
					  OO_NC,
					  EV_DONT_CARE,
					  ppmu_meas.data(),
					  ev_MinorId::NIL,
					  __FILE__,
					  __LINE__);
			
			for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
			   pin = test_pins.GetPgid(pin_index);
			   pinTC = pin.GetTCNum();
			   
			   if ( EVt_CONNECTED_TO_TESTER == FALSE )
			      ppmu_value[peppmufi_index][loop][pinTC] = loop * 1.0e-12 * pinTC * peppmufi_index;
			   else
			      ppmu_value[peppmufi_index][loop][pinTC] = ppmu_meas[pin_index];
			   
			   if ( !Logger.between( pinTC, "", ppmu_value[peppmufi_index][loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
			      pin_result[loop][pinTC].ppmucm[peppmufi_index] = FAIL;
			      Tst_result  = FAIL;
			      Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
			   } else if ( Tst_result != FAIL )
			      Tst_result = PASS;
			   BreakPoint_Levels(pin_result[loop][pinTC].ppmucm[peppmufi_index], "PPMU CMRR Cal");
			}

			voltage_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE,
				     3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

			write_int(PECAL, test_pins, 0x2AA00); // cleanup  //nbg
			write_int(PERLY, test_pins, 0xAA);//open CAL/PPMU/MEAS/DCL relays  //nbg
		     }
                     
                     Logger.incrementTestID(100000);
		  }//for(loop)
	       } //for(peppmufi_index)
	       
	       // Calculate the rest of the calibration factors
	       for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ) {
		  for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		     pin = test_pins.GetPgid(pin_index);
		     pinTC = pin.GetTCNum();
		     if ( (pin_result[HIGH][pinTC].ppmucm[peppmufi_index] == PASS) && (pin_result[LOW][pinTC].ppmucm[peppmufi_index] == PASS) ) {
			snprintf(datastr, sizeof(datastr), "CMRR (%s)", force_range[peppmufi_index] );
			Opt.CResultsptr[pinTC].ppmucm[peppmufi_index].offset = -(ppmu_value[peppmufi_index][HIGH][pinTC] - ppmu_value[peppmufi_index][LOW][pinTC])/(PPMUCM_pt[1]-PPMUCM_pt[0]);
			Logger.setTarget(0.0);
			Logger.setUpper( GetPpmuCMRRAcc(0.0, (evR_PEPPMUFI_enum)(peppmufi_index+PEPPMUFI_range[Opt.boardType].start), Opt.ppmu_guardband) );
			Logger.setLower( -GetPpmuCMRRAcc(0.0,(evR_PEPPMUFI_enum)(peppmufi_index+PEPPMUFI_range[Opt.boardType].start), Opt.ppmu_guardband) );
			if ( !Logger.between( pinTC, "",  Opt.CResultsptr[pinTC].ppmucm[peppmufi_index].offset, DLOG_SCALE_AUTO, datastr) ) {
			   Tst_result  = FAIL;
			   Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
			   Opt.CResultsptr[pinTC].ppmucm[peppmufi_index].offset = Opt.OldCalptr[pinTC].ppmucm[peppmufi_index].offset;
			} else if ( Tst_result != FAIL )
			   Tst_result = PASS;
		     } else
			Opt.CResultsptr[pinTC].ppmucm[peppmufi_index].offset = Opt.OldCalptr[pinTC].ppmucm[peppmufi_index].offset;
		  }
                  
                  Logger.incrementTestID(100000);
	       } //for(pepmem_index)
	       evK_load_caltable(EVk_LEVELS_KEY,  Opt.CResultsptr,  sizeof(Opt.CResultsptr[LOW]), ev_GetMaxTesterPin(), thloop);   // write cal table to TPA
	       if ( TR_DEBUG(LEVELS, BIT_2, FALSE) )  EV_BreakPoint("calfile written - break after PPMU CMRR Cal");
	    }//end CMRR

    
//// ***********************
////  PPMU IM CALIBRATION
//// ***********************
	    
         if ( Opt.Enable_PPMU_IM_Cal && Opt.resetCalFactors) {
	    
	     Logger.setUnit("A");
	     Logger.setDisableScaling(FALSE);
	     Logger.setScale(DLOG_SCALE_AUTO);

	    //need to allow HV PEICs to cool before proceeding
	    if(Opt.boardType == Pec_HV)
	       EVt_delay(10.0, "delay for temperature settling", __FILE__, __LINE__);

	    int numCalPts = NUM_CAL_POINTS;
	    if (Opt.boardType == Pec_HV)
	       numCalPts = 3;//3rd point is for offset measurement at 0A
	    
            for ( pepmem_index = pepmem_start; pepmem_index < pepmem_stop; pepmem_index++ ) {
	       snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Current Measure %s", meas_range[pepmem_index]);
	       Logger.displaySubTitle(datastr);
               Logger.setTestIDIncrement(0);
               int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
               if (Opt.calLoopNum > 0)
                  testID += (Opt.calLoopNum * calLoopInc);
               Logger.setTestID(testID);
	       DiagMaxLineFilter::create()->reset();
	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	       		       
	       for ( int loop = 0; loop < numCalPts;  loop++ ) { // Hi/Lo points for each range
		  for ( int pingroup_index = 0; pingroup_index < dcv_PINS_PER_PE_HD; pingroup_index++ ) {
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		     
		     channel_pins = PinFilter.GetChannelPins(test_pins, pingroup_index);
		     XS_VerifyPinGroup(channel_pins);

/******/		     //NEED to break out here if no pins are in group
		     if( channel_pins.NumPins() < 1 ) continue;

  	           if(loop != 2){
		     if( pepmem_index == pepmem_start){
			write_int(PECAL, channel_pins, 0x30000); // close LINK relay and connect resistor
                        ppmu_res_nom = R1_res;
		     }else if( pepmem_index == pepmem_start + 1){
			write_int(PECAL, channel_pins, 0xC000); // close LINK relay and connect resistor
                        ppmu_res_nom = R2_res;
		     }else if( pepmem_index == pepmem_start + 2){
			write_int(PECAL, channel_pins, 0x3000); // close LINK relay and connect resistor
                        ppmu_res_nom = R3_res;
		     }else if( pepmem_index == pepmem_start + 3){
			write_int(PECAL, channel_pins, 0xC00); // close LINK relay and connect resistor
                        ppmu_res_nom = R4_res;
		     }else if( pepmem_index == pepmem_start + 4){
			write_int(PECAL, channel_pins, 0x300); // close LINK relay and connect resistor
                        ppmu_res_nom = R5_res;
		     }
		   }  
		     write_int(PECAL, channel_pins, 0xAA);//open CAL Force and Analog relays
  	           if(loop != 2)
		     write_int(PERLY, channel_pins, 0xF8);//close PPMU & CAL, open MEAS relay
		   else
		     write_int(PERLY, channel_pins, 0xE8);//close PPMU, open MEAS relay

  	           if(loop != 2)
		     voltageForce = (PEPMEM_pt[pepmem_index][loop] * ppmu_res_nom); 
		   else{
		     voltageForce = 0.0; // at cal point 3 we should have VF = 0.0V, no resistor connected
		     PEPMEM_pt[pepmem_index][loop] = 0.0;
		   }

		     voltage_ppmu(channel_pins, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
		     
		     snprintf(datastr, sizeof(datastr), "IM Cal @ %9.2fuA", (PEPMEM_pt[pepmem_index][loop]*1000000) );
                     if (PEPMEM_pt[pepmem_index][loop] < 1e-3)
                        sprintf(testattr, " IM Cal @ %9.2f uA", (PEPMEM_pt[pepmem_index][loop]*1000000));
                     else
                        sprintf(testattr, " IM Cal @ %9.2f mA", (PEPMEM_pt[pepmem_index][loop]*1000));

		     //for HV cards take 5 measurements and sort. Then throw away highest and lowest 2 measurements.
		     //This is to insure that cal does not see spike.
		     for(measIndex = 0; measIndex < numMeasurements; measIndex++)
		     { 
			test_current_ppmu(channel_pins,
					  -50.0e-3,
					  50.0e-3,
					  m_range[pepmem_index],
					  NUM_PPMU_AVGS,
					  100e-3,
					  OO_NC,
					  EV_DONT_CARE,
					  ppmu_meas.data(),
					  ev_MinorId::NIL,
					  __FILE__,
					  __LINE__);
	
			//copy measurements into array to sort		  
			for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
			   if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }		     
			   sorted_ppmu_meas[measIndex][pin_index] = ppmu_meas[pin_index];
			}
		     }
		     
		     //sort array of measurements
		     float value = 0.0;
		     for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
			for(int xx = 1; xx < numMeasurements; xx++)
			{
			   value = sorted_ppmu_meas[xx][pin_index];
			   int yy = xx - 1;
			   while( (yy >= 0) && (sorted_ppmu_meas[yy][pin_index] > value) )
			   {
			      sorted_ppmu_meas[yy+1][pin_index] = sorted_ppmu_meas[yy][pin_index];
			      yy = yy - 1;
			   }
			   sorted_ppmu_meas[yy+1][pin_index] = value;
			}
		     }
		     //done sorting		     
		     
		     for ( pin_index = 0; pin_index < channel_pins.NumPins(); pin_index++ ) {

			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
			
			pin = channel_pins.GetPgid(pin_index);
			pinTC = pin.GetTCNum();

			if (pepmem_index == pepmem_start)
                           ppmu_resistor = Opt.CResultsptr[pinTC].calR5.offset;  //calibrated 80.6;
                        else if (pepmem_index == pepmem_start + 1)
			   ppmu_resistor = Opt.CResultsptr[pinTC].calR4.offset;  //calibrated 1000.0;
                        else if (pepmem_index == pepmem_start + 2)
			   ppmu_resistor = Opt.CResultsptr[pinTC].calR3.offset;  //calibrated 10000.0;
                        else if (pepmem_index == pepmem_start + 3)
			   ppmu_resistor = Opt.CResultsptr[pinTC].calR2.offset;  //calibrated 100000.0;
                        else if (pepmem_index == pepmem_start + 4)
			   ppmu_resistor = Opt.CResultsptr[pinTC].calR1.offset;  //calibrated 1000000.0;
			expectValue[pepmem_index][loop][pinTC] = (PEPMEM_pt[pepmem_index][loop]*ppmu_res_nom)/ppmu_resistor;
			Logger.setTarget(expectValue[pepmem_index][loop][pinTC]);
			Logger.setUpper( max_limit =  expectValue[pepmem_index][loop][pinTC] + GetPpmuMeasureAcc(expectValue[pepmem_index][loop][pinTC], (evR_PEPMEM_enum)pepmem_index, Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );
			Logger.setLower( min_limit =  expectValue[pepmem_index][loop][pinTC] - GetPpmuMeasureAcc(expectValue[pepmem_index][loop][pinTC], (evR_PEPMEM_enum)pepmem_index, Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );
			
			if ( EVt_CONNECTED_TO_TESTER == FALSE )
			   ppmu_value[pepmem_index][loop][pinTC] = expectValue[pepmem_index][loop][pinTC];
			else
			   ppmu_value[pepmem_index][loop][pinTC] = sorted_ppmu_meas[(numMeasurements-1)/2][pin_index];
			
			if ( !Logger.between( pinTC, "", ppmu_value[pepmem_index][loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
			   
			   pin_result[loop][pinTC].ppmumi[pepmem_index] = FAIL;
			   Tst_result  = FAIL;
			   Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
			} else if ( Tst_result != FAIL )
			   Tst_result = PASS;
			BreakPoint_Levels(pin_result[loop][pinTC].ppmumi[pepmem_index], "PPMU Current Measure Cal");
		     }

		     voltage_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE,
				  2e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		     write_int(PECAL, channel_pins, 0x2AA00); // cleanup
		     write_int(PERLY, channel_pins, 0xAA);//open CAL and PPMU relays
		  }//for(pin_index)

                  Logger.incrementTestID(100000);
	       }  //cal point loop
	       
	       //// Calculate the rest of the calibration factors    
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		  
		  pin = test_pins.GetPgid(pin_index);
		  pinTC = pin.GetTCNum();
		  if ( (pin_result[HIGH][pinTC].ppmumi[pepmem_index] == PASS) && (pin_result[LOW][pinTC].ppmumi[pepmem_index] == PASS) ) {
			Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain = (expectValue[pepmem_index][HIGH][pinTC] - expectValue[pepmem_index][LOW][pinTC])/(ppmu_value[pepmem_index][HIGH][pinTC] - ppmu_value[pepmem_index][LOW][pinTC]);

			if (Opt.boardType == Pec_HV)//use 0.0A point as offset
			   Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset = -ppmu_value[pepmem_index][2][pinTC];
			else
			   Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset = (expectValue[pepmem_index][HIGH][pinTC] - (Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain * ppmu_value[pepmem_index][HIGH][pinTC]));

		  } else {
		     Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain = Opt.OldCalptr[pinTC].ppmum[pepmem_index].gain; 
		     Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset = Opt.OldCalptr[pinTC].ppmum[pepmem_index].offset;
		  }
	       }
	    } //for(pepmem_index)
	 }
//// ***********************
//// END PPMU IM CALIBRATION
//// ***********************

//// ***********************
////  PPMU IF CALIBRATION
//// ***********************

      if ( Opt.Enable_PPMU_IF_Cal ) {

	 DiagMaxLineFilter::create()->reset();
	 Logger.setDisableScaling(FALSE);
	 Logger.setScale(DLOG_SCALE_AUTO);

	 for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ) {
	     Logger.setUnit("A");  //needs to be inside of range loop.
	    snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Current Force %s", force_range[peppmufi_index]);
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
            int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
            if (Opt.calLoopNum > 0)
               testID += (Opt.calLoopNum * calLoopInc);
            Logger.setTestID(testID);
	    DiagMaxLineFilter::create()->reset();

	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	    	    
            if (peppmufi_index == peppmufi_start)
               ppmu_res_nom = R1_res;
            else if (peppmufi_index == peppmufi_start + 1)
               ppmu_res_nom = R2_res;
            else if (peppmufi_index == peppmufi_start + 2)
               ppmu_res_nom = R3_res;
            else if (peppmufi_index == peppmufi_start + 3)
               ppmu_res_nom = R4_res;
            else if (peppmufi_index == peppmufi_start + 4)
               ppmu_res_nom = R5_res;

	    double dmm_resolution = 0.0000001;
	    boolean useDmm = FALSE;
	    if( (Opt.useSerialMeas == TRUE) && (Opt.measInstr == MeasUsingDmm) )
	       useDmm = TRUE;

	    for ( int loop = 0; loop < NUM_CAL_POINTS;  loop++ ) { // Hi/Lo points for each range
	       for ( int pingroup_index = 0; pingroup_index < dcv_PINS_PER_PE_HD; pingroup_index++ ) {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		  
		  snprintf(datastr, sizeof(datastr), "IF Cal @ %9.2fuA", (PEPPMUFI_pt[peppmufi_index][loop]*1000000) );
		  
		  channel_pins = PinFilter.GetChannelPins(test_pins, pingroup_index);
		  XS_VerifyPinGroup(channel_pins);
	  

		  if(channel_pins.NumPins() > 0){
	       if(!useDmm){
		  if (peppmufi_index == peppmufi_start){
		     write_int(PECAL, channel_pins, 0x30000); // close LINK relay and connect resistor
		  }else if (peppmufi_index == peppmufi_start + 1){
		     write_int(PECAL, channel_pins, 0xC000); // close LINK relay and connect resistor
		  }else if (peppmufi_index == peppmufi_start + 2){
		     write_int(PECAL, channel_pins, 0x3000); // close LINK relay and connect resistor
		  }else if (peppmufi_index == peppmufi_start + 3){
		     write_int(PECAL, channel_pins, 0xC00); // close LINK relay and connect resistor
		  }else if (peppmufi_index == peppmufi_start + 4){
		     write_int(PECAL, channel_pins, 0x300); // close LINK relay and connect resistor
		  }
	       }
		  write_int(PECAL, channel_pins, 0xAA);//open CAL Force and Analog relays
		  write_int(PERLY, channel_pins, 0xF8);//close CAL and PPMU relays, open meas relay
		  EVt_delay(0.002, "delay", __FILE__, __LINE__);
		  
		  ////  FORCE CURRENT ETIC  ////

		  current_ppmu(channel_pins, PEPPMUFI_pt[peppmufi_index][loop], f_range[peppmufi_index],
			       TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		  		  
//for HV cards take 5 measurements and sort. Then throw away highest and lowest 2 measurements.
//This is to insure that cal does not see spike.
	       for(measIndex = 0; measIndex < numMeasurements; measIndex++)
	       { 	  
		  test_voltage_ppmu(channel_pins,
				    min_limit,
				    max_limit,
				    10.0,
				    NUM_PPMU_AVGS,
				    100e-3,
				    RSEQ,
				    EV_DONT_CARE,
				    ppmu_meas.data(),
				    ev_MinorId::NIL,
				    __FILE__,
				    __LINE__);

	       //copy measurements into array to sort		  
		  for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }		     
		     sorted_ppmu_meas[measIndex][pin_index] = ppmu_meas[pin_index];
		  }
	       }

	       //sort array of measurements
	       float value = 0.0;
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {		     
		  for(int xx = 1; xx < numMeasurements; xx++)
		     {
			value = sorted_ppmu_meas[xx][pin_index];
			int yy = xx - 1;
			while( (yy >= 0) && (sorted_ppmu_meas[yy][pin_index] > value) )
			{
			   sorted_ppmu_meas[yy+1][pin_index] = sorted_ppmu_meas[yy][pin_index];
			   yy = yy - 1;
			}
			sorted_ppmu_meas[yy+1][pin_index] = value;
		     }
	       }
	       //done sorting

		  for ( pin_index = 0; pin_index < channel_pins.NumPins(); pin_index++ ) {
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		     
		     pin = channel_pins.GetPgid(pin_index);
		     pinTC = pin.GetTCNum();
		     
		     if (peppmufi_index == peppmufi_start){
			ppmu_resistor = Opt.CResultsptr[pinTC].calR5.offset;  //calibrated 80.6;
			dmm_resolution = 0.0000001;
		     }
                     else if (peppmufi_index == peppmufi_start + 1){
			ppmu_resistor = Opt.CResultsptr[pinTC].calR4.offset;  //calibrated 1000.0;
			dmm_resolution = 0.00000001;
		     }
                     else if (peppmufi_index == peppmufi_start + 2){
			ppmu_resistor = Opt.CResultsptr[pinTC].calR3.offset;  //calibrated 10000.0;
			dmm_resolution = 0.00000001;
		     }
                     else if (peppmufi_index == peppmufi_start + 3){
			ppmu_resistor = Opt.CResultsptr[pinTC].calR2.offset;  //calibrated 100000.0;
			dmm_resolution = 0.00000001;
		     }
                     else if (peppmufi_index == peppmufi_start + 4){
			ppmu_resistor = Opt.CResultsptr[pinTC].calR1.offset;  //calibrated 1000000.0;
			dmm_resolution = 0.0000001;
		     }

                     Logger.setTarget(PEPPMUFI_pt[peppmufi_index][loop]);
                     Logger.setUpper( max_limit =  PEPPMUFI_pt[peppmufi_index][loop] + GetPpmuForceAcc(PEPPMUFI_pt[peppmufi_index][loop], (evR_PEPPMUFI_enum)(peppmufi_index+PEPPMUFI_range[Opt.boardType].start), Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );
                     Logger.setLower( min_limit =  PEPPMUFI_pt[peppmufi_index][loop] - GetPpmuForceAcc(PEPPMUFI_pt[peppmufi_index][loop], (evR_PEPPMUFI_enum)(peppmufi_index+PEPPMUFI_range[Opt.boardType].start), Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );

		     if ( EVt_CONNECTED_TO_TESTER == FALSE )
			ppmu_value[peppmufi_index][loop][pinTC] = PEPPMUFI_pt[peppmufi_index][loop];
		     else{
			if(useDmm)
			   ppmu_value[peppmufi_index][loop][pinTC] = MeasureCurrentDmm(pin, PEPPMUFI_pt[peppmufi_index][loop], dmm_resolution);
			else
			   ppmu_value[peppmufi_index][loop][pinTC] = (float)sorted_ppmu_meas[(numMeasurements-1)/2][pin_index]/ppmu_resistor; 
		     }
		     if ( !Logger.between( pinTC, "", ppmu_value[peppmufi_index][loop][pinTC], DLOG_SCALE_AUTO, datastr) ) {
			pin_result[loop][pinTC].ppmufi[peppmufi_index] = FAIL;
			Tst_result  = FAIL;
			Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal
		     } else if ( Tst_result != FAIL )
			Tst_result = PASS;
		     BreakPoint_Levels(pin_result[loop][pinTC].ppmufi[peppmufi_index], "PPMU Current Force Cal");
		  }

		  current_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT,
			       TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		  
		  write_int(PECAL, channel_pins, 0x2AA00); // cleanup
		  write_int(PERLY, channel_pins, 0xAA);//open CAL/PPMU/MEAS/DCL relays
		  }
	       }//for(pingroup_index)

               Logger.incrementTestID(100000);
	    }  //cal point loop
	    
	    //// Calculate the rest of the calibration factors    
	    float gainFactor = 1.0;
	    float addGain = 1.0;
	    double addOffset = 0.0;
        snprintf(tmpStr, sizeof(tmpStr), "IF Gainfactor Check (%s)", force_range[peppmufi_index]);
	    Logger.displaySubTitle("IF Gainfactor Check");
        Logger.setTestIDIncrement(0);

        Logger.setTarget( NOMGAIN );
	    Logger.setUpper( GetMaxGain(Opt.boardType) );
	    Logger.setLower( GetMinGain(Opt.boardType) );
	    Logger.setUnit("");

	    for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	       	       
	       pin = test_pins.GetPgid(pin_index);
	       pinTC = pin.GetTCNum();
	       
//check for valid gainfactor (0.7 to 1.1)
	       if ( (pin_result[HIGH][pinTC].ppmufi[peppmufi_index] == PASS) && (pin_result[LOW][pinTC].ppmufi[peppmufi_index] == PASS) ) {
		  gainFactor = (PEPPMUFI_pt[peppmufi_index][HIGH] - PEPPMUFI_pt[peppmufi_index][LOW]) / (ppmu_value[peppmufi_index][HIGH][pinTC] - ppmu_value[peppmufi_index][LOW][pinTC]);
		  if ( !Logger.between(pinTC, "", gainFactor, DLOG_SCALE_AUTO, tmpStr) ) {
		     Tst_result  = FAIL;
		     pin_result[LOW][pinTC].ppmufi[peppmufi_index] = FAIL;
		     pin_result[HIGH][pinTC].ppmufi[peppmufi_index] = FAIL;
		     Opt.CResultsptr[pinTC].Valid = 0;// 0=bad cal; 1=good cal 
		     Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain = Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].gain; 
		     Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset = Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].offset;
		  } else {
		     if ( Tst_result != FAIL )  Tst_result = PASS;
 		     if ( Opt.resetCalFactors ) {
			Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain = gainFactor;
			addOffset = (1 - gainFactor) * dac_offset[peppmufi_index];
			Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset = (PEPPMUFI_pt[peppmufi_index][HIGH] - (Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain * ppmu_value[peppmufi_index][HIGH][pinTC]) + addOffset );
		     } else {
			addGain = gainFactor;
			Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain *= addGain;
			addOffset = (1 - addGain) * dac_offset[peppmufi_index];
			Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset += (PEPPMUFI_pt[peppmufi_index][HIGH] - (addGain * ppmu_value[peppmufi_index][HIGH][pinTC]) + addOffset );
		     }
		  }
	       } else {
		  Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain = Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].gain; 
		  Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset = Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].offset;
	       }
	       //end check for valid gainfactor
	    }
	 } //for(peppmufi_index)
      }//end PPMU FI Calibration
      evK_load_caltable(EVk_LEVELS_KEY,  Opt.CResultsptr,  sizeof(Opt.CResultsptr[LOW]), ev_GetMaxTesterPin(), thloop);   // write cal table to TPA

      }//if(pins>0)
      Logger.displayFailPinList(); 
      if (results != NULL) delete results;
      return(Tst_result);   
}
//// *****************************************************************************////
//// ***************    end PPMU Current Calibration       ***********************////
//// *****************************************************************************////


tm_rslt PpmuResCal(Opt_struct Opt)
{
   const int32 MAX_CRATE = 200;     

   double     expected;
   double     computed_resistance;
   double     forcedCurrent;
   double     oviCurrentRange;
   //double     oviCurrentClamp;
   double     oviVoltageClamp;
   double     negativeVolts;
   double     positiveVolts;

   int32      ii = 0, pinTC = 0;
   int32      pecalResistorRelay = 0x0;
   int        rIndex;
   int        pec_slot;
   int        pin_index = 0;  //, pepmem_index = 0, peppmufi_index = 0, board_index = 0;
   boolean    pinPass = TRUE;
   boolean    slot_done[MAX_CRATE];

   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              tmpStr[1024];

   EV_Pgid pin, inv_pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   int32 num_pins = 0;
   tm_rslt retval = NO_TEST;

   snprintf(datastr, sizeof(datastr), "PPMU Resistor Cal ");

   EVc_SearchResults pin_result;

   num_pins = test_pins.NumPins();
      
   if ( num_pins > 0 ) {//if (pins>0)        
      int  calResIndex_start = 0;
      int  calResIndex_stop  = 2;//just do the two smallest resistors
 

  //initialize calfactors
      InitCalData(EVc_PpmuResistor_Cal, Opt, pin_result);   //initialize and load calfactors
//
//*********************************************************************************************************
//  	Test #1:  Cal Resistor Subtest via Calibration Bus and OVI CHAN1 FI, DVM MV.
//*********************************************************************************************************
//
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("Ohm");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);
		   
         float rValue[MAX_CRATE][rMaxIndex];
	 for ( rIndex = calResIndex_start; rIndex < rMaxIndex; rIndex++ ) {
	    for( ii = 0; ii < (MAX_CRATE); ii++ )
	       for ( pin_index = 0; pin_index < num_pins; pin_index++ ) {
		  pin = test_pins.GetPgid(pin_index);
		  pinTC = pin.GetTCNum();
		  pec_slot = PinToTestHeadSlot(pinTC);
		  switch ( rIndex ){
		  case calRes_RngA: // small R
		     rValue[pec_slot][rIndex] = Opt.CResultsptr[pinTC].calR5.offset;
		     break;
		  case calRes_RngB: 
		     rValue[pec_slot][rIndex] = Opt.CResultsptr[pinTC].calR4.offset;
		     break;
		  case calRes_RngC: 
		     rValue[pec_slot][rIndex] = Opt.CResultsptr[pinTC].calR3.offset;
		     break;
		  case calRes_RngD: 
		     rValue[pec_slot][rIndex] = Opt.CResultsptr[pinTC].calR2.offset;
		     break;
		  case calRes_RngE: // 1.0M ohms
		     rValue[pec_slot][rIndex] = Opt.CResultsptr[pinTC].calR1.offset;
		     break;
	          default:
		     rValue[pec_slot][rIndex] = 1.0;
		  }
	       }
	 }


	 int32 loop = 0;

	 snprintf(datastr, sizeof(datastr), "Calibrate PEC PPMU Cal-Resistor via Cal Bus");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         int32 testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 DiagMaxLineFilter::create()->reset();
	 

	 write_int(PECAL, test_pins, 0x2AA00); //open all cal resistor relays
	 write_int(DCLCR, test_pins, 0xC000000); //disable clamps

	 for ( rIndex = calResIndex_start; rIndex < calResIndex_stop; rIndex++ ) {
	    for( ii = 0; ii < (MAX_CRATE); ii++ )
	       slot_done[ii] = FALSE;
	    for ( pin_index = 0; pin_index < num_pins; pin_index++ ) {
	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
               
	       pin = test_pins.GetPgid(pin_index);
	       pinTC = pin.GetTCNum();
	       pec_slot = PinToTestHeadSlot(pinTC);
	       
	       if(!slot_done[pec_slot]){
		  slot_done[pec_slot] = TRUE;
		  printf(".");  //A little something to let us know that the cal is running

		  sprintf (tmpStr,"PPMU Cal-Resistor ");
		  switch ( rIndex ) { //NOTE : DVM has input impedance of 10M ohm. This results in 10% error for 1M resistor, 1% for 100K and 0.1% for 10K.
		     //The resistors are 0.1% rated.
		  case calRes_RngE: // 1.0M ohms
		     expected = Opt.CResultsptr[pinTC].calR1.offset;   
		     Logger.setTarget( expected );
		     Logger.setUpper( expected + GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     Logger.setLower( expected - GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     pecalResistorRelay = 0x300;
		     // Ovi Method FVMI
		     oviCurrentRange = 10.0e-6;
		     //oviCurrentClamp = 7.0e-6; // uA
		     // Ovi Method FIMV
		     forcedCurrent = 5.0e-6;
		     oviVoltageClamp = 7.0; // Vdc
		     strcat(tmpStr, "1M Ohm");
		     break;
		  case calRes_RngD: // 100K ohms
		     // Ovi Method FVMI
		     expected = Opt.CResultsptr[pinTC].calR2.offset;//R4_res;
		     Logger.setTarget( expected );
		     Logger.setUpper( expected + GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     Logger.setLower( expected - GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     pecalResistorRelay = 0xC00;
		     oviCurrentRange = 100.0e-6;
		     //oviCurrentClamp = 70.0e-6; // uA
		     // Ovi Method FIMV
		     forcedCurrent = 50.0e-6;
		     oviVoltageClamp = 7.0; // Vdc
		     strcat(tmpStr, "100K Ohm");
		     break;
		  case calRes_RngC: // 10.0K ohms
		     // Ovi Method FVMI
		     expected = Opt.CResultsptr[pinTC].calR3.offset;//R3_res;
		     Logger.setTarget( expected );
		     Logger.setUpper( expected + GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     Logger.setLower( expected - GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     pecalResistorRelay = 0x3000;
		     oviCurrentRange = 1000.0e-6;
		     //oviCurrentClamp = 700.0e-6; //uA
		     // Ovi Method FIMV
		     forcedCurrent = 500.0e-6;
		     oviVoltageClamp = 7.0; // Vdc
		     strcat(tmpStr, "10K Ohm");
		     break;
		  case calRes_RngB: // 1.0K ohms
		     // Ovi Method FVMI
		     expected = Opt.CResultsptr[pinTC].calR4.offset;//R2_res;
		     Logger.setTarget( expected );
		     Logger.setUpper( expected + GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     Logger.setLower( expected - GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     pecalResistorRelay = 0xC000;
		     oviCurrentRange = 10.0e-3;
		     //oviCurrentClamp = 7.0e-3; //mA
		     // Ovi Method FIMV
		     forcedCurrent = 5.0e-3;
		     oviVoltageClamp = 7.0; // Vdc
		     strcat(tmpStr, "1.0K Ohm");
		     break; 
		  case calRes_RngA: // 80.6 ohms 
		     // Ovi Method FVMI
		     expected = Opt.CResultsptr[pinTC].calR5.offset;//R1_res;
		     Logger.setTarget( expected );
		     Logger.setUpper( expected + GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     Logger.setLower( expected - GetResistorAcc((ppmuCalRes)rIndex, Opt.boardType, Opt.guardband) );
		     pecalResistorRelay = 0x30000;
		     oviCurrentRange = 20.0e-3;  //100.0e-3;
		     //oviCurrentClamp = 20.0e-3;  //70.0e-3; // mA
		     // Ovi Method FIMV
		     forcedCurrent = 20.0e-3;  //50.0e-3;
		     oviVoltageClamp = 7.0; // Vdc
		     strcat(tmpStr, "80.6 Ohm");
		     break;
		  }// switch rIndex
	   	       
		  // Only set for one PEC, exclusively
		  write_int(PECAL, pin, pecalResistorRelay); //close appropriate cal resistor relay
	       
		  current_pmu(pin, forcedCurrent, oviCurrentRange, oviVoltageClamp, -oviVoltageClamp , oviVoltageClamp, APPLY, 3e-3, __FILE__, __LINE__, FALSE );
		  if (Opt.boardType == Pec_HV)
		     write_int(PERLY, pin, 0xAAAA); //open all relays
		  else if (Opt.boardType == Pec_HS)
		     write_int(PERLY, pin, 0xAA); //open all relays
		  else
		     write_int(PERLY, pin, 0x20); //open BUS relay
	       
		  //Measure voltage with DVM
		  positiveVolts  = MeasureVoltageDmm(pin, 10.0);

		  current_pmu(pin, -forcedCurrent, oviCurrentRange, oviVoltageClamp, -oviVoltageClamp , oviVoltageClamp, APPLY, 3e-3, __FILE__, __LINE__, FALSE );
		  if (Opt.boardType == Pec_HS)
		     write_int(PERLY, pin, 0xAA); //open all relays
		  else
		     write_int(PERLY, pin, 0x20); //open BUS relay
		  
		  //Measure voltage with DVM
		  negativeVolts  = MeasureVoltageDmm(pin, 10.0);
		  
		  // Ohms Law - calculate R
		  if ( EVt_CONNECTED_TO_TESTER == FALSE )  computed_resistance = expected;
		  else                                   computed_resistance = (positiveVolts - negativeVolts) /  (fabs(forcedCurrent)*(2.0));
		  
		  pinPass = FALSE;
		  if ( !Logger.between( pinTC, datastr, computed_resistance, tmpStr ) )
		     {
			pin_result[loop][pinTC].resmeas = FAIL;
			retval = FAIL;
		     }
		  else if ( retval != FAIL ) {
		     pin_result[loop][pinTC].resmeas = PASS;
		     pinPass = TRUE;
		     retval = PASS;
		  }
		  
		  BreakPoint_Levels(pin_result[loop][pinTC].resmeas, "Cal resistor measurements");

		  //  Remove OVI
		  current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, __FILE__, __LINE__, FALSE );
	       
	       //  Open the Cal Resistor relay we are done with this resistor for this PEC    
		  write_int(PECAL, pin, 0x2AA00); //open all cal resistor relays

		  if ( pinPass && (rIndex < calResIndex_stop) )
		     rValue[pec_slot][rIndex] = computed_resistance;
		  else
		     rValue[pec_slot][rIndex] = expected;
	       }//slot done	    
	    } // for pin_index...

            Logger.incrementTestID(100000);
            printf("\n");

	 } // rIndex

//// ***************************************************************************************************////
//// ********************              Path Resistance Measurement               ***********************////
//// ***************************************************************************************************////
	 
////////////////////////////////////////////////////////////////////////////////
//   PATH RESISTANCE - finding path resistance from ppmu
//                     relay to analog_1 relay(PPMU cal resistors)
//   a) PPMU FV  - PPMU Force 0V.
//   b) OVI FI   - Force -25mA with ovi to PPMU. Measure Voltage with DVM(voltA)
//   c) OVI FI   - Force 25mA with ovi to PPMU. Measure Voltage with DVM(voltB)
//   d) Path R   = (voltA-voltB)/50.0e-3

////////////////////////////////////////////////////////////////////////////////      

	 snprintf(datastr, sizeof(datastr), "Calibrate PPMU BUS_CONNECT to ANALOG1 Path Resistance");

	 float  ppmuForceVoltage = 0.0;
	 float  expect = 0.0;
	 float  oviCurrent = 25.0e-3;
	 double pathR = 0.0;
	 
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         testID = Logger.getTestID() + getTestID_Off(Opt.boardType);
         if (Opt.calLoopNum > 0)
            testID += (Opt.calLoopNum * calLoopInc);
         Logger.setTestID(testID);
	 DiagMaxLineFilter::create()->reset();

	 Logger.setTarget( expect );
	 Logger.setUpper( 5.0 );
	 Logger.setLower( -5.0 );
	 
	 oviVoltageClamp = 7.0;
	 // Set drivers to HIZ
	 pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC );
	 set_pins(test_pins, LS_OFF );//driver off
	 
	 // Reset all voltages
	 levels(test_pins, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__ );

	 write_int(PECAL, test_pins, 0xAA);//open CAL Force and Analog relays
	 write_int(PECAL, test_pins, 0x30000); // connect resistor
	 write_int(DCLCR, test_pins, 0xC000000); //disable clamps

	 for ( pin_index = 0; pin_index < num_pins; pin_index++ ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return NO_TEST; }
          
	    pin = test_pins.GetPgid(pin_index);
	    pinTC = pin.GetTCNum();
	    pec_slot = PinToTestHeadSlot(pinTC);

	    if ((pinTC % PINS_PER_PE) == 0)
               printf(".");  //A little something to let us know that the cal is running
	    

	    voltage_ppmu(pin, ppmuForceVoltage, 25.0e-3, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	    current_pmu(pin, -oviCurrent, oviCurrent, oviVoltageClamp, -oviVoltageClamp , oviVoltageClamp, APPLY, 3e-3, __FILE__, __LINE__, FALSE );
	    	    
	    //Measure voltage with DVM
	    negativeVolts  = MeasureVoltageDmm(pin, 10.0);

	    current_pmu(pin, oviCurrent, oviCurrent, oviVoltageClamp, -oviVoltageClamp , oviVoltageClamp, APPLY, 3e-3, __FILE__, __LINE__, FALSE );

	    //Measure voltage with DVM
	    positiveVolts  = MeasureVoltageDmm(pin, 10.0);

	    pathR = (positiveVolts-negativeVolts)/(oviCurrent*2.0);

	    if ( !Logger.between( pinTC, "PPMU  Path Resistance", pathR, "PPMU  Path Resistance" ) ) {
	       Opt.CResultsptr[pinTC].calR1.offset  = rValue[pec_slot][calRes_RngE];
	       Opt.CResultsptr[pinTC].calR2.offset  = rValue[pec_slot][calRes_RngD];
	       Opt.CResultsptr[pinTC].calR3.offset  = rValue[pec_slot][calRes_RngC];
	       Opt.CResultsptr[pinTC].calR4.offset  = rValue[pec_slot][calRes_RngB];
	       Opt.CResultsptr[pinTC].calR5.offset  = rValue[pec_slot][calRes_RngA];                     
               pin_result[loop][pinTC].resmeas = FAIL;
	       retval = FAIL;
	    } else {
	       if ( retval != FAIL )
		  retval = PASS;
	       Opt.CResultsptr[pinTC].calR1.offset  = rValue[pec_slot][calRes_RngE] + pathR;
	       Opt.CResultsptr[pinTC].calR2.offset  = rValue[pec_slot][calRes_RngD] + pathR;
	       Opt.CResultsptr[pinTC].calR3.offset  = rValue[pec_slot][calRes_RngC] + pathR;
	       Opt.CResultsptr[pinTC].calR4.offset  = rValue[pec_slot][calRes_RngB] + pathR;
	       Opt.CResultsptr[pinTC].calR5.offset  = rValue[pec_slot][calRes_RngA] + pathR;                     
               pin_result[loop][pinTC].resmeas = PASS;
	    }

            BreakPoint_Levels(pin_result[loop][pinTC].resmeas, "Path resistance measurements");

	    current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	    voltage_ppmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	 }

         printf("\n");

	 write_int(PECAL, test_pins, 0x20000); // disconnect resistors
      }// end if(numpins>0)
   return(retval);
}
//// *****************************************************************************////
//// ***************    end PPMU Resistor Calibration      ***********************////
//// *****************************************************************************////
