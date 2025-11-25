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
// Module:  ppmu_CkVrf.cxx
//
// Purpose: External functions for PPMU checker/verification.
//
// History:
//          061130 -mpb- Rev. 1.0  Created.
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

static float  pmu_voltage_max = 16.0;


//static float tb_m_range[EV_PEPMEM_MAX_INDEX];
////////// Test Bay debug declarations ////////////
//static float tb_results;
//static float tb_start_point = 0.0;
//static float tb_tst_point    = 0.0;
//static EV_Pgid  tb_pin1;
//static int tb_loopstep = 0;
//static int tb_loopstart = 0;
//static int tb_slot = 1;
//static double tb_pmu_tst_point = 0.0;
//static STISTATUS tb_result;
//static StiSba* tb_sba = (StiSba*)GetIDriverPointer(TH_SLOT_SBA);
//static int tb_MeterManGpib = 22;
//static StiMeterMan* tb_meterMan = (StiMeterMan*)GetIDriverPointer(BOX_METERMAN);
//static char  tb_meas_range[EV_PEPMEM_MAX_INDEX][1024];
//static int tb_ppmum_index = 0;
//static int tb_ppmuf_index = 0;

///////// End Test Bay debug declarations ///////////
#if __NO_LONGER_USED
////***************************************************************************////            
////******    PPMU Measure / Force Voltage Debug loop defs  ******////
////***************************************************************************////  


static const char *BP_PPMU1 = {
   " \n\n At breakpoint for PPMU Voltage Measure Test. This test is used\n\
  to test the PPMU measure voltage circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to measure\n\
          the next PMU (OVI) Voltage level. DMM connected to backplane calbus thru SSBA.\n\
	  The Parametric Measurement Unit (PMU = OVI) is also connected to the calbus.\n\
	  The Digital Pincard is alo connected to the calbus even though no measurement\n\
	  is to be performed by the pincard at this time. The DMM measures the OVI voltage and saves this value\n\
	  This measured value will be used to compare against what the pincard measures later\n\
	  This loop disconnects all instruments from the calbus when finished\n\
	  This Loop rolls around.so user can manually set all test values\n\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          This loop is the same as Loop1 but does not disconnect the DMM or PMU. The Digital Pincard\n\
	  is disconnected for this loop.This allows the user to debug\n\
	  the measure path with everything but the pincard connected\n\n\
  loop3 = This loop keeps all instruments connected to the calbus\n\n\
  Loop4 = This loop tells the Digital Pincard's PPMU to measure the PMU (OVI) voltage\n\n"
};


static boolean LoopPPMU1_a(int phase)
{
   if ( phase == 1 ) {
      fprintf(stdout, "========================================== Start ==============================================\n");
// This loop is the same as the actual test code: DMM to crate backplane calbus thru SSBA with PMU and Digital pincard also connected
// to the calbus. The DMM will measure the PMU (OVI) force voltage.All instruments are removed from calbus at end of test.
      tb_loop = tb_loop + tb_loopstep;
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = tb_loopstart;

      voltage_pmu( tb_test_pins, tb_tst_point, tb_tst_point, 200e-3, -200e-3, 200e-3,
                   APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

      fprintf(stdout, "PMU (OVI) Votage Set to = %2.3fV \n",tb_tst_point);

      tb_result = tb_sba->ConnectDVMVoltage (tb_slot); // connect system DMM thru SSBA to backplane Cal Bus
      fprintf(stdout, "DMM set to Voltage measure mode and connected thru SSBA to backplane...\n");
      tb_result =   tb_meterMan->BoxInit (tb_MeterManGpib); // Initialize DMM
      write_int(PECAL, tb_pin, 0xF0); //Connect Calbus to selected Pincard Cal force hi/lo relay
      fprintf(stdout, "Pincard in slot %d channel %d connected to Backplane, DMM, & PMU (OVI) using Pincard hi/lo force relays connected...\n",tb_slot,tb_pinTC);
      tb_pmu_tst_point = tb_meterMan->MeasureVoltageDC34401A(tb_MeterManGpib, 10.0, 1.0); //Use DMM to measure the OVI voltage with

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_pmu_tst_point = tb_tst_point;

      fprintf(stdout, "System DMM measured PMU (OVI) Voltage = %2.3fV \n",tb_pmu_tst_point);
      //measure path all setup to Pin Cards front end
      write_int(PECAL, tb_pin, 0xA0); //disconnect Calbus to selected Pincard Cal force hi/lo relay
      fprintf(stdout, "Pincard disconnected from backplane by disconnecting Pincard hi/lo force relays...\n\n");
      tb_sba->DisconnectDVM(); // Discaonnect DMM from Backplane Cal Bus
      fprintf(stdout, "DMM disconnected from backplane by SSBA...\n");
      fprintf(stdout," DMM ->>---SSBA ->>----+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       +-- Backplane Calbus\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"               OVI->>--+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"      Dig Pincard ->>--+\n");                  

      tb_tst_point = (tb_start_point + tb_step * tb_loop); 

   } else if ( phase == 0 ) {
      fprintf(stdout, "Now Disconnecting DMM, PMU (OVI), and Digital Pincard From Cal Bus \n");
      voltage_pmu( tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                   REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      write_int(PECAL, tb_pin, 0xA0); //Disconnect Calbus to selected Pincard Cal force hi/lo relay
      tb_sba->DisconnectDVM(); // Discaonnect DMM from Backplane Cal Bus
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}

static boolean LoopPPMU1_b(int phase)
{
// OVI forces voltage onto backplane but does not connect the Digital pincard.All instruments are left connected to the calbus except
// the Digital pincard at end of test.    
   if ( phase == 1 ) {
      fprintf(stdout, "\n========================================== Start ==============================================\n");

      tb_loop = tb_loop + 1;
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      voltage_pmu( tb_test_pins, tb_tst_point, tb_tst_point, 200e-3, -200e-3, 200e-3,
                   APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

      fprintf(stdout, "PMU (OVI) Votage Set to = %4.2fV \n",tb_tst_point);

      tb_result = tb_sba->ConnectDVMVoltage (tb_slot); // Connect system DMM thru SSBA to backplane Cal Bus
      fprintf(stdout, "DMM set to Voltage measure mode and connected thru SSBA to backplane & OVI...\n");
      tb_result =   tb_meterMan->BoxInit (tb_MeterManGpib); // Initialize System DMM
      write_int(PECAL, tb_pin, 0xA0); //Selected Pincard Disconnected from backplane by Pincard Cal force hi/lo relay
      fprintf(stdout, "Pincard NOT connected to Backplane, DMM, & PMU (OVI) using Pincard hi/lo force relays disconnect...\n");
      tb_pmu_tst_point = tb_meterMan->MeasureVoltageDC34401A(tb_MeterManGpib, 10.0, 1.0); //Use DMM to measure the OVI voltage with

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_pmu_tst_point = tb_tst_point;
                                                                                   //measure path all setup to backplane
      fprintf(stdout, "System DMM measured = %4.2fV \n",tb_pmu_tst_point);
      fprintf(stdout, "Pin Card Disconnected but System DMM & OVI Still connected to backplane thru SSBA \n\n");
                                                                                   //measure path all setup to Pin Cards front end
      fprintf(stdout," DMM ->>---SSBA ->>----+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       +-- Backplane Calbus\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"               OVI->>--+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"Dig Pin(not connected) |\n");                  

      tb_tst_point = (tb_start_point + tb_step * tb_loop); 

   } else if ( phase == 0 ) {
      fprintf(stdout, "Now Disconnecting DMM, PMU (OVI), and Digital Pincard From Cal Bus \n");
      voltage_pmu( tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                   REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      write_int(PECAL, tb_pin, 0xA0); //Disconnect Calbus to selected Pincard Cal force hi/lo relay
      tb_sba->DisconnectDVM(); // Discaonnect DMM from Backplane Cal Bus
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}
static boolean LoopPPMU1_c(int phase)
{
// All instruments are left connected to the calbus  
   if ( phase == 1 ) {
      fprintf(stdout, "\n========================================== Start ==============================================\n");

      tb_loop = tb_loop + 1;
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      voltage_pmu( tb_test_pins, tb_tst_point, tb_tst_point, 200e-3, -200e-3, 200e-3,
                   APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      tb_loop = tb_loop + 1;

      fprintf(stdout, "PMU (OVI) Votage Set to = %4.2fV \n",tb_tst_point);

      tb_result = tb_sba->ConnectDVMVoltage (tb_slot); // Connect system DMM thru SSBA to backplane Cal Bus
      fprintf(stdout, "DMM set to Voltage measure mode and connected thru SSBA to backplane...\n");
      tb_result =   tb_meterMan->BoxInit (tb_MeterManGpib); // Initialize System DMM
      write_int(PECAL, tb_pin, 0xF0); //Selected Pincard connected to backplane by Pincard's Cal force hi/lo relay
      fprintf(stdout, "Pincard in slot %d channel %d connected to Backplane, DMM, & PMU (OVI) using Pincard hi/lo force relays connected...\n",tb_slot,tb_pinTC);
      tb_pmu_tst_point = tb_meterMan->MeasureVoltageDC34401A(tb_MeterManGpib, 10.0, 1.0); //Use DMM to measure the OVI voltage with

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_pmu_tst_point = tb_tst_point;
                                                                                   //measure path all setup to Pin Cards front end
      fprintf(stdout, "System DMM measured = %4.2fV \n",tb_pmu_tst_point);
      fprintf(stdout, "Pincard left connected to backplane calbus as well as PMU (OVI), and DMM thru SSBA \n\n");
      fprintf(stdout," DMM ->>---SSBA ->>----+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       +-- Bacckplane Calbus\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"               OVI->>--+\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"                       |\n");
      fprintf(stdout,"      Dig Pincard ->>--+\n");                  

      tb_tst_point = (tb_start_point + tb_step * tb_loop); 
   } else if ( phase == 0 ) {
      fprintf(stdout, "Now Disconnecting DMM, PMU (OVI), and Digital Pincard From Cal Bus \n");
      voltage_pmu( tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                   REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      write_int(PECAL, tb_pin, 0xA0); //Disconnect Calbus to selected Pincard Cal force hi/lo relay
      tb_sba->DisconnectDVM(); // Discaonnect DMM from Backplane Cal Bus
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}

static boolean LoopPPMU1_d(int phase)
{

   if ( phase == 1 ) {
// Digital pincards PPMU now measures OVI voltage to be used as comparison against DMM's value. Do the DMM and PPMU measure the
// same OVI value....	
      fprintf(stdout, "\n========================================== Start ==============================================\n\n");
      fprintf(stdout, "Now Use Pincard PPMU to measure PMU (OVI) Test voltage... \n");

      tb_loop = tb_loop + tb_loopstep;
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = tb_loopstart;

      voltage_pmu( tb_test_pins, tb_tst_point, tb_tst_point, 200e-3, -200e-3, 200e-3,
                   APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      tb_loop = tb_loop + tb_loopstep;

      write_int(PETCL, tb_test_pins, 0x0);  
      write_int(PETCH, tb_test_pins, 0xFFFF);

      EVt_delay(0.005, "delay", __FILE__, __LINE__);
      read_int(PERLY, TCH(0)); //dummy read to sync TC and TPA
      tb_max_limit = tb_tst_point + 1.0;//GetPpmuForceAcc(tb_tst_point, Pec_HV, 0);
      tb_min_limit = tb_tst_point - 1.0;//GetPpmuForceAcc(tb_tst_point, Pec_HV, 0);

      test_voltage_ppmu(tb_test_pins,
                        tb_min_limit,
                        tb_max_limit,
                        tb_m_range[0],
                        10,
                        50.0e-3,
                        RSEQ,
                        EV_DONT_CARE,
                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);



      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_results = tb_tst_point;
      else
         tb_results = tb_ppmu_meas[tb_pin_index];

      fprintf(stdout, "PPMU chan %d measured = %2.3f upper limit= %2.3f  lower limit = %2.3f\n",tb_pinTC,tb_results,tb_max_limit, tb_min_limit);

      tb_tst_point = (tb_start_point + tb_step * tb_loop); 
   } else if ( phase == 0 ) {
      fprintf(stdout, "Now Disconnecting DMM, PMU (OVI), and Digital Pincard From Cal Bus \n");
      voltage_pmu( tb_test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
                   REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
      write_int(PECAL, tb_pin, 0xA0); //Disconnect Calbus to selected Pincard Cal force hi/lo relay
      tb_sba->DisconnectDVM(); // Discaonnect DMM from Backplane Cal Bus
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}


static evR_DiagLoopDef LoopDefsPPMU1[] = {
   { "Loop1", LoopPPMU1_a},
   { "Loop2", LoopPPMU1_b},
   { "Loop3", LoopPPMU1_c},
   { "Loop4", LoopPPMU1_d}
};


static const char *BP_PPMU2 = {
   " At breakpoint for PPMU Voltage Force Test. This test is used\n\
  to test the PPMU measure voltage circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to measure\n"
};


static boolean LoopPPMU2_a(int phase)
{

   if ( phase == 1 ) {
// Digital pincards PPMU now measures OVI voltage to be used as comparison against DMM's value. Do the DMM and PPMU measure the
// same OVI value....	
      fprintf(stdout, "\n========================================== Start ==============================================\n\n");
      fprintf(stdout, "Now Use Pincard PPMU to measure PPMU Force Voltage... \n");

      tb_loop = tb_loop + tb_loopstep;

      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      fprintf(stdout, "tb_loop = %d  tb_looplimit = %d tb_tst_point= %2.3f... \n",tb_loop,tb_looplimit,tb_tst_point);

      voltage_ppmu(tb_test_pins, tb_tst_point, 5.0e-3, APPLY,  //tmp mk
                   5e-3, ev_MinorId::NIL, __FILE__, __LINE__);

      write_int(PETCL, tb_test_pins, 0x0);  
      write_int(PETCH, tb_test_pins, 0xFFFF);

      tb_max_limit = tb_tst_point + 1.0;//GetPpmuForceAcc(tb_tst_point, Pec_HV, 0);
      tb_min_limit = tb_tst_point - 1.0;//GetPpmuForceAcc(tb_tst_point, Pec_HV, 0);
      test_voltage_ppmu(tb_test_pins,
                        tb_min_limit,
                        tb_max_limit,
                        tb_tst_point,
                        10,
                        50.0e-3,
                        RSEQ,
                        EV_DONT_CARE,
                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_results = tb_tst_point;
      else
         tb_results = tb_ppmu_meas[tb_pin_index];

      fprintf(stdout, "PPMU chan %d measured = %2.3f upper limit= %2.3f  lower limit = %2.3f\n",tb_pinTC,tb_results,tb_max_limit, tb_min_limit);

      tb_tst_point = (tb_start_point + tb_step * tb_loop); 
   } else if ( phase == 0 ) {
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsPPMU2[] = {
   { "Loop1", LoopPPMU2_a}
};

#endif

////******************************************************************************////            
////*****************     PPMU Voltage Test             **************************////
////******************************************************************************////


tm_rslt PpmuVoltageTest(Opt_struct Opt){
// -- Test Function: PPMU Voltage Measure Checker: The PMU (OVI) is set to force a voltage, The system DMM measures this voltage and makes this the expected variable value
// The Digital Pincard PPMU is connected to the backplane calbus and the PPMU then measures the PMU voltage. The measured PPMU voltage is
// compared against the previous DMM expect value reading. The Loop routines will allow the user to isolate different test apperatus to determine
// what circuitry/ apperatus is inducing a failure.

   tm_rslt           Tst_result          = NO_TEST;
   tm_rslt           tst_rslt            = FAIL;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              testattr[64];

   float  start_point   = 0.0;
   float  stop_point    = 0.0;
   float  step          = 1.0;
   float  tst_point     = 0.0;
//   double pmu_tst_point = 0.0;
   float  max_limit     = 0.0;
   float  min_limit     = 0.0;
   float  m_range;
   int  ppmuMeasAverages = 10;

   //for DVM
//   const char *STIMSG[] = { "OK", "WARNING", "ERROR"};
//   int slot = 1;
//   int cage = 0;
//   STISTATUS result;
   //end for DVM

   boolean usePpmu = TRUE;
   boolean useOvi  = FALSE;
   boolean useDvm  = FALSE;

   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);
 
   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   int          pepmem_index = 0;

   int          pin_index = 0;
   int32        pinTC;
//   int32        thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   boolean      use_ppmu = FALSE;

      if ( test_pins.NumPins() > 0 ) { // don't run if no pins are configured  

	  levels(test_pins, 0.0, 3.0, 1.0, 2.0, 0.0e-3, 0.0e-3, -0.0e-3, -0.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT, 0, __FILE__, __LINE__);

	 pepmem_index = PEPMEM_range[Opt.boardType].start;
	 m_range = reg_limits[PEPMEM + PEPMEM_range[Opt.boardType].start].max_limit;
	 
	 int looplimit = 0;
	 int loopstart = 0;
//	 int loopstop  = 0;
	 int loopstep  = 0;
	 
	 std::vector<ev_multi_float> ppmu_meas;
	 ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
//	 char         meas_range[1024];
	 
	 
//	 double       start_time = ev_GetTime();
	 
// 	 const char *STIMSG[] = { "OK", "WARNING", "ERROR"};
//	 tb_test_pins = test_pins;
	 
 	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC); //disable loads
        write_int(DCLCR, test_pins, 0xC000000); //disable clamps

	if (Opt.boardType == Pec_HV){
	    write_int(PPMUCR, test_pins, 0x80);//disable ppmu clamps
	    ppmuMeasAverages = 100;
	} 	 

	 if ( Opt.vmchk ) {
            if (Opt.Execution_Mode == Verification)
               sprintf(datastr, "Verify PEC PPMU Voltage Measure");
            else
               sprintf(datastr, "Check PEC PPMU Voltage Measure");
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
            Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));
	    DiagMaxLineFilter::create()->reset();
	    
	    start_point = Opt.ppmu_vm_low_pt; 
	    stop_point  = Opt.ppmu_vm_high_pt; 
	    results->SetFileName("VMError");
	    results->SetPlotTitle("VMError");
	    results->SetUnitsX("V");
	    results->SetUnitsY("mV");

	    if ( Opt.ppmu_vm_num_pts > 0 ) {
	       
	       results->SetNumPts(Opt.ppmu_vm_num_pts);
	       loopstart = 0;
	       looplimit = Opt.ppmu_vm_num_pts;
	       loopstep = 1;
	       if ( Opt.ppmu_vm_num_pts > 1 )
		  step = ((stop_point - start_point) / (Opt.ppmu_vm_num_pts - 1));
	       else step = 0; 
	    }
//	    tb_looplimit = looplimit;
//	    tb_loopstep = loopstep;
//	    tb_start_point = start_point;

	    //special_case_values is used for the HV card only due to the dual spec for this level. 
	    //It is to test ppmu voltage measure at values with and without the clamps enabled.
	    float  special_case_values_ppmu[5] = {reg_limits[R07PEPMEM].min_limit, reg_limits[R06PEPMEM].min_limit, 0.0, reg_limits[R06PEPMEM].max_limit, reg_limits[R07PEPMEM].max_limit};  
	    
	    for ( loop = loopstart; loop < looplimit; loop = loop + loopstep ) {  //  hi/lo points
//	       tb_loop = loop;
	       pin = test_pins.GetPgid(0);
//	       tb_pin = pin;
	       tst_point = start_point + step * loop; 

	       if( (Opt.boardType == Pec_HV) && (looplimit == 5) ){//running special case
		  tst_point = special_case_values_ppmu[loop];
		  if( (tst_point >= reg_limits[R06PEPMEM].min_limit) && (tst_point <= reg_limits[R06PEPMEM].max_limit) )
		     write_int(PEPMEM, test_pins, 0xC0);//enable ppmu clamps
		  else
		     write_int(PEPMEM, test_pins, 0x80);//disable ppmu clamps
	       }

               if (Opt.Execution_Mode == Verification)
               {
                  if (tst_point < 0)
                     sprintf(testattr, " PPMU MV @ %6.3f mV", tst_point * 1000);
                  else
                     sprintf(testattr, " PPMU MV @ %6.3f V", tst_point);
		  if( Opt.boardType == Pec_HV )  use_ppmu = FALSE;
               }
               else
               {
                  if (tst_point < 0)
                     sprintf(testattr, " PPMU MV @ %6.3f mV", tst_point * 1000);
                  else
                     sprintf(testattr, " PPMU MV @ %6.3f V", tst_point);
               }
	       
	       if (Opt.useSerialMeas){ //try using ovi
		  use_ppmu = FALSE;
		  if( tst_point > pmu_voltage_max ) //if tst_point is above the max voltage the OVI can supply then use ppmu
		     use_ppmu = TRUE;
	       }else
		  use_ppmu = TRUE;

	       if( (Opt.Execution_Mode == Verification) && (Opt.boardType == Pec_HV) ){ //if tst_point is above the max voltage the OVI can supply then use ppmu
		  if( (tst_point > pmu_voltage_max) )
		     use_ppmu = TRUE;
		  else
		     use_ppmu = FALSE;
	       }

	       if( !use_ppmu ){
		  voltage_pmu( test_pins, tst_point, tst_point, 20e-3, -20e-3, 20e-3, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		  current_ppmu(test_pins, 0.0, 5.0e-3, TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 2e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	       }else
		  voltage_ppmu(test_pins, tst_point, 5.0e-3, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);

	       Logger.setTarget( tst_point );
	       Logger.setUpper( max_limit = tst_point + GetPpmuMeasureAcc(tst_point, (evR_PEPMEM_enum)pepmem_index, Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );
	       Logger.setLower( min_limit = tst_point - GetPpmuMeasureAcc(tst_point, (evR_PEPMEM_enum)pepmem_index, Opt.ppmu_guardband, 0.0, 0.0, Opt.Execution_Mode) );

	       test_voltage_ppmu(test_pins,
				 min_limit,
				 max_limit,
				 m_range,
				 ppmuMeasAverages,
				 50.0e-3,
				 RSEQ,
				 EV_DONT_CARE,
				 ppmu_meas.data(),
				 ev_MinorId::NIL,
				 __FILE__,
				 __LINE__);
	       
	       current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 2e-3, ev_MinorId::NIL, __FILE__, __LINE__);

	       if( !use_ppmu )
                 voltage_pmu( test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	       
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		  pin = test_pins.GetPgid(pin_index);
//		  tb_pin1 = pin;
		  pinTC = pin.GetTCNum();
//		  tb_pinTC = pinTC;
		  results->pin_passed[pinTC] = TRUE;
		  results->expected[loop][0] = tst_point;
//		  tb_tst_point = tst_point;
		  
		  if ( EVt_CONNECTED_TO_TESTER == FALSE )
		     results->data[loop][pinTC] = tst_point;
		  else
		     results->data[loop][pinTC] = ppmu_meas[pin_index];

		  tst_rslt = PASS;
		  if ( !Logger.between( pinTC, "", results->data[loop][pinTC], DLOG_SCALE_AUTO, testattr ) ) {
		     Tst_result = tst_rslt = FAIL;
		     results->pin_passed[pinTC] = FALSE; 
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU1);strcat(tb_DlogStr," - Halt On Error!");
//		     DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU1, sizeof(LoopDefsPPMU1)/sizeof(LoopDefsPPMU1[0]));
//		     tb_DlogStr[0]='\0';
		  } else if ( Tst_result != FAIL ) {
		     Tst_result = PASS;
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU1);strcat(tb_DlogStr," - Halt On Test!");
//		     DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU1, sizeof(LoopDefsPPMU1)/sizeof(LoopDefsPPMU1[0]));
//		     tb_DlogStr[0]='\0';
		  }
	       }//for(pin_index = 0;

               Logger.incrementTestID(testPointInc);
	    }//for loop

	    if (Opt.boardType == Pec_HV)
	       write_int(PEPMEM, test_pins, 0x80);//disable ppmu clamps

	    if ( Opt.generatePlotData != NO_FILE )
	       results->GeneratePlotFiles();
	 
	    Logger.displayFailPinList();  
	 }//if(Opt.vmchk)

	 if ( Opt.vfchk ) {
            if (Opt.Execution_Mode == Verification)
               sprintf(datastr, "Verify PEC PPMU Voltage Force");
            else
               sprintf(datastr, "Check PEC PPMU Voltage Force");
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
            Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));
	    DiagMaxLineFilter::create()->reset();
	    
	    results->SetFileName("VFError");
	    results->SetPlotTitle("VFError");
	    results->SetUnitsX("V");
	    results->SetUnitsY("mV");

	    if ( Opt.ppmu_vf_num_pts > 0 ) {
	       results->SetNumPts(Opt.ppmu_vf_num_pts);
	       loopstart = 0;
	       looplimit = Opt.ppmu_vf_num_pts;
	       loopstep = 1;
	       if ( Opt.ppmu_vf_num_pts > 1 )
		  step = ((Opt.ppmu_vf_high_pt - Opt.ppmu_vf_low_pt) / (Opt.ppmu_vf_num_pts - 1));
	       else step = 0;
	    }
//	    tb_looplimit = looplimit;
//	    tb_loopstep = loopstep;
//	    tb_loopstart = loopstart;
//	    tb_start_point = Opt.ppmu_vf_low_pt;
//	    tb_step = step;

	    //need to allow HV PEICs to cool before proceeding
	    if ((Opt.boardType == Pec_HV) && ( EVt_CONNECTED_TO_TESTER == TRUE ))
	       EVt_delay(60.0, "delay for temperature settling", __FILE__, __LINE__);
	    
	    for ( loop = 0; loop < looplimit; loop++ ) {  //  hi/lo points
//	       tb_loop = loop;
	       tst_point = Opt.ppmu_vf_low_pt + step * loop;
//	       tb_tst_point = tst_point;        
	       Logger.setTarget( tst_point );
	       Logger.setUpper( max_limit = tst_point + GetPpmuForceAcc(tst_point, (dcv_BoardType)Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	       Logger.setLower( min_limit = tst_point - GetPpmuForceAcc(tst_point, (dcv_BoardType)Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );

               if (Opt.Execution_Mode == Verification)
               {
                  if (tst_point < 0)
                     sprintf(testattr, " PPMU FV @ %6.3f mV", tst_point * 1000);
                  else
                     sprintf(testattr, " PPMU FV @ %6.3f V", tst_point);
               }
               else
               {
                  if (tst_point < 0)
                     sprintf(testattr, " PPMU FV @ %6.3f mV", tst_point * 1000);
                  else
                     sprintf(testattr, " PPMU FV @ %6.3f V", tst_point);
               }

	       voltage_ppmu(test_pins, tst_point, 5.0e-3, APPLY, 
			    5e-3, ev_MinorId::NIL, __FILE__, __LINE__);

	     if(usePpmu)	       
	       test_voltage_ppmu(test_pins,
				 min_limit,
				 max_limit,
				 tst_point,
				 ppmuMeasAverages,
				 50.0e-3,
				 RSEQ,
				 EV_DONT_CARE,
				 ppmu_meas.data(),
				 ev_MinorId::NIL,
				 __FILE__,
				 __LINE__);
	       
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {// for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
//		  tb_pin_index = pin_index; 

		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

		  pin = test_pins.GetPgid(pin_index);
		  pinTC = pin.GetTCNum();
//		  tb_pinTC = pinTC;

	       if(useOvi){
		  current_pmu (pin, 0.0, 2e-3, tst_point, -3.0, 14.5, APPLY, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		  ppmu_meas[pin_index] = measure_voltage_pmu (pin, tst_point, 3, 5.0e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		  current_pmu (pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	       }
	       if(useDvm){
		  ppmu_meas[pin_index] = MeasureVoltageDmm(pin, 10.0);
	       }


		  results->pin_passed[pinTC] = TRUE;
		  results->expected[loop][0] = tst_point;
		  if ( EVt_CONNECTED_TO_TESTER == FALSE )
		     results->data[loop][pinTC] = tst_point;
		  else
		     results->data[loop][pinTC] = ppmu_meas[pin_index];
		  tst_rslt = PASS;
		  
		  if ( !Logger.between( pinTC, "", results->data[loop][pinTC], DLOG_SCALE_AUTO, testattr ) ) {
		     Tst_result = tst_rslt = FAIL;
		     results->pin_passed[pinTC] = FALSE; 
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU2);strcat(tb_DlogStr," - Halt On Error!");
//		     DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU2, sizeof(LoopDefsPPMU2)/sizeof(LoopDefsPPMU2[0]));
//		     tb_DlogStr[0]='\0';
		  } else if ( Tst_result != FAIL ) {
		     Tst_result = PASS;
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU2);strcat(tb_DlogStr," - Halt On Test!");
//		     DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU2, sizeof(LoopDefsPPMU2)/sizeof(LoopDefsPPMU2[0]));
//		     tb_DlogStr[0]='\0';
		  }
	       }// for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
	       voltage_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE,
			    3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

               Logger.incrementTestID(testPointInc);
	    }//for(loop = loopstart;
	    if ( Opt.generatePlotData != NO_FILE )
	       //	    if ( Opt.Enable_Plot )
	       results->GeneratePlotFiles();
	    
	    Logger.displayFailPinList(); 
	 }//vfchk
      } //if(pins>0)
      if (results != NULL) 
	 delete results;
   return(Tst_result);     
}  //end PPMU MV/FV test

////******************************************************************************////            
////*****************  end PPMU Voltage Test            **************************////
////******************************************************************************////

//// *****************************************************************************////
//// ***************        PPMU Clamp Test                ***********************////
//// *****************************************************************************////

#if __NO_LONGER_USED__
static const char *BP_PPMU3 = {
   " At breakpoint for PPMU Clamp Hi Check. This test is used\n\
  to test the PPMU Clamp Hi circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to measure\n\n"
};

static boolean LoopPPMU3_a(int phase)
{
   if ( phase == 1 ) {
// Digital pincards PPMU now measures OVI voltage to be used as comparison against DMM's value. Do the DMM and PPMU measure the
// same OVI value....	
      fprintf(stdout, "\n========================================== Start ==============================================\n\n");
      fprintf(stdout, "Force voltage and current set to be above the set clamp value. Check that clamp keeps voltage at specified clamp level... \n");

//      if ( (tb_loop >= tb_looplimit) )
//         tb_loop = tb_loopstart;


//      current_ppmu(tb_test_pins, 2.0e-6, 2.0e-6, ((tb_tst_point - 1.0) > -2.0) ? (tb_tst_point - 1.0) : -2.0,
//                   tb_tst_point, POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
//      tb_loop = tb_loop + tb_loopstep;


//      test_voltage_ppmu(tb_test_pins,
//                        tb_max_limit,
//                        tb_min_limit,
//                        10,
//                        10,
//                        50.0e-3,
//                        OO_NC,
//                        EV_DONT_CARE,
//                        tb_ppmu_meas,
//                        ev_MinorId::NIL,
//                        __FILE__,
//                        __LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
//         tb_results = tb_tst_point;
      else
//         tb_results = tb_ppmu_meas[tb_pin_index];

//      fprintf(stdout, "PPMU chan %d measured = %2.3f with upper limit of %2.3f and lower limit of %2.3f \n",tb_pinTC,tb_results,tb_max_limit,tb_min_limit);

//      tb_tst_point = (tb_start_point + tb_step * tb_loop); 
   } else if ( phase == 0 ) {
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsPPMU3[] = {
   { "Loop1", LoopPPMU3_a}
};
static const char *BP_PPMU4 = {
   " At breakpoint for PPMU Clamp Lo Check. This test is used\n\
  to test the PPMU Clamp Lo circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to measure\n"
};
static boolean LoopPPMU4_a(int phase)
{

   if ( phase == 1 ) {
// Digital pincards PPMU now measures OVI voltage to be used as comparison against DMM's value. Do the DMM and PPMU measure the
// same OVI value....	
      fprintf(stdout, "\n========================================== Start ==============================================\n\n");
      fprintf(stdout, "Force voltage and current set to be below the set clamp value. Check that clamp keeps voltage at specified clamp level... \n");

//      if ( (tb_loop >= tb_looplimit) )
//         tb_loop = tb_loopstart;


//      current_ppmu(tb_test_pins, -2.0e-6, 2.0e-6, tb_tst_point, ((tb_tst_point + 1.0) < 7.0) ? (tb_tst_point + 1.0) : 7.0,
                   APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
//      tb_loop = tb_loop + tb_loopstep;


//      test_voltage_ppmu(tb_test_pins,
//                        tb_max_limit,
//                        tb_min_limit,
                        10,
                        10,
                        50.0e-3,
                        OO_NC,
                        EV_DONT_CARE,
//                        tb_ppmu_meas,
                        ev_MinorId::NIL,
                        __FILE__,
                        __LINE__);

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
//         tb_results = tb_tst_point;
      else
//         tb_results = tb_ppmu_meas[tb_pin_index];

//      fprintf(stdout, "PPMU chan %d measured = %2.3f with upper limit of %2.3f and lower limit of %2.3f \n",tb_pinTC,tb_results,tb_max_limit,tb_min_limit);

//      tb_tst_point = (tb_start_point + tb_step * tb_loop); 

   } else if ( phase == 0 ) {
      fprintf(stdout, "\n========================================== End ==============================================\n");
   } else {
   }
   return TRUE;
}

static evR_DiagLoopDef LoopDefsPPMU4[] = {
   { "Loop1", LoopPPMU4_a}
};
#endif

tm_rslt PpmuClampTest(Opt_struct Opt){
// -- Test Function: PPMU Voltage Clamp Checker: Set PPMU to force current that would cause the voltage to exceed the clamp value.
// Use the PPMU to measure voltage. The measured value should not go above (PPCH) or below (PPCL) set clamp values. The loop tool will allow
// the user to continually loop through all iterations of the set/measure values. This allows the user to stop and debug at a known location.
   tm_rslt           Tst_result          = NO_TEST;
   tm_rslt  tst_rslt            = FAIL;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              testattr[64];
   float step         = 1.0;
   float max_limit = 0.0;
   float currentI  = 50.0e-6;
   float min_limit = 0.0;
   float setval = 0.0;
//   float value = 0.0;
   boolean      useOvi = FALSE;

   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_NONE);

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);
   
   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);
   
   int          pin_index = 0;
   int32        pinTC;
   int32        ii;
//   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);
   float        clampSeparation = 1.0;


   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
	 currentI  = 5.0e-6;
	 clampSeparation = 1.0;
	 break;
      case Pec_HV:
	 currentI  = 5.0e-6;
	 clampSeparation = 4.0;
	 useOvi = FALSE;
	 if (Opt.Execution_Mode == Verification){
	 write_int(PEISRCPMUC, test_pins, 0xF300);  //set PGL currents used for clamps
	 write_int(PEISNKPMUC, test_pins, 0xF300);  //set PGL currents used for clamps
	 }else{
	 write_int(PEISRCPMUC, test_pins, 0xBFFF);  //set PGL currents used for clamps
	 write_int(PEISNKPMUC, test_pins, 0xBFFF);  //set PGL currents used for clamps
	 }
	 break;
      case Pec_HS:
	 currentI  = 5.0e-6;
	 clampSeparation = 4.0;
	 break;
      case Pec_HD:
	 currentI  = 5.0e-6;
	 clampSeparation = 4.0;
	 break;
   }
   
//   tb_test_pins = test_pins;
      
 
      if ( test_pins.NumPins() > 0 ) { // don't run if no pins are configured
	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC); //disable loads
        write_int(DCLCR, test_pins, 0xC000000); //disable clamps
	 
         if (Opt.Execution_Mode == Verification)
            sprintf(datastr,"Verify PEC PPMU Clamp High");
         else
            sprintf(datastr,"Check PEC PPMU Clamp High");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));
	 DiagMaxLineFilter::create()->reset();

	 results->SetFileName("PPCH");
	 results->SetPlotTitle("PPCH");
	 results->SetUnitsX("V");
	 results->SetUnitsY("mV");

	 pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE ); 
	 set_pins(test_pins, LS_OFF, "",  __FILE__, __LINE__);

	 if ( Opt.ppch_num_pts > 0 ) {
	    results->SetNumPts(Opt.ppch_num_pts);
	    if ( Opt.ppch_num_pts > 1 )
	       step = ((Opt.ppch_high_pt - Opt.ppch_low_pt) / (Opt.ppch_num_pts - 1));
	    else step   = 0; 
//	    tb_step = step;
//	    tb_start_point = Opt.ppch_low_pt;
//	    tb_looplimit = Opt.ppch_num_pts;
	    for ( ii = 0; ii < Opt.ppch_num_pts; ii++ ) {
//	       tb_loop = ii;
	       	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	       
	       setval = Opt.ppch_low_pt + step * ii;
//	       tb_tst_point = setval;
	       Logger.setTarget( setval );
	       Logger.setUpper( max_limit = setval + GetPpmuClampAcc(setval, Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	       Logger.setLower( min_limit = setval - GetPpmuClampAcc(setval, Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
//	       tb_max_limit = max_limit;
//	       tb_min_limit = min_limit;

               if (Opt.Execution_Mode == Verification)
               {
                  if (fabs(setval) < 0)
                     sprintf(testattr, " PPMU Clamp High @ %6.3f mV", setval * 1000);
                  else
                     sprintf(testattr, " PPMU Clamp High @ %6.3f V", setval);
               }
               else
               {
                  if (fabs(setval) < 0)
                     sprintf(testattr, " PPMU Clamp High @ %6.3f mV", setval * 1000);
                  else
                     sprintf(testattr, " PPMU Clamp High @ %6.3f V", setval);
               }

	       if(!useOvi || (setval > 16.0)){
		  current_ppmu(test_pins, currentI, currentI, ((setval - clampSeparation) > Opt.PPCL_MIN) ? (setval - clampSeparation) : Opt.PPCL_MIN,
			       setval, POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

	       test_voltage_ppmu(test_pins,
				 max_limit,
				 min_limit,
				 setval,
				 100,
				 50.0e-3,
				 RSEQ,
				 EV_DONT_CARE,
				 ppmu_meas.data(),
				 ev_MinorId::NIL,
				 __FILE__,
				 __LINE__);
	       }
	       
	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
//		  tb_pin_index = pin_index;
		  
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

		  pin = test_pins.GetPgid(pin_index);
		  pinTC =  pin.GetTCNum();
//		  tb_pinTC = pinTC;
               
		  if (useOvi && !(setval > 16.0)){
		     current_ppmu(pin, 1.0e-9, currentI, ((setval - clampSeparation) > Opt.PPCL_MIN) ? (setval - clampSeparation) : Opt.PPCL_MIN,
				  setval, POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);	    
		     current_pmu(pin, currentI, currentI, 15.5, -2.5, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
		  }		  

		  results->pin_passed[pinTC] = TRUE;
		  results->expected[ii][0] = setval;
		  if ( EVt_CONNECTED_TO_TESTER == FALSE ) {
		     results->data[ii][pinTC] = setval;
		  } else
		     if (useOvi && !(setval > 16.0))
			results->data[ii][pinTC] = MeasureVoltageDmm(pin, 25.0);//measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		     else
			results->data[ii][pinTC] = ppmu_meas[pin_index];
		  
		  tst_rslt = PASS;
		  if ( !Logger.between( pinTC, "", results->data[ii][pinTC], DLOG_SCALE_AUTO, testattr) ) {
		     Tst_result = tst_rslt = FAIL;
		     results->pin_passed[pinTC] = FALSE; 
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU3);strcat(tb_DlogStr," - Halt On Error!");
//		     DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU3, sizeof(LoopDefsPPMU3)/sizeof(LoopDefsPPMU3[0]));
//		     tb_DlogStr[0]='\0';
		  } else if ( Tst_result != FAIL ) {
		     Tst_result = PASS;
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU3);strcat(tb_DlogStr," - Halt On Test!");
//		     DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU3, sizeof(LoopDefsPPMU3)/sizeof(LoopDefsPPMU3[0]));
//		     tb_DlogStr[0]='\0';
		  }
	   
		  if(useOvi && !(setval > 16.0)){
		     current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3,
				 __FILE__, __LINE__, FALSE);
	    
		     current_ppmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
		  }
	       }

	       if(!useOvi)	    
		  current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);

               Logger.incrementTestID(testPointInc);
	    }
	    if ( Opt.generatePlotData != NO_FILE )
	       results->GeneratePlotFiles();
	 }
	 
	 //  PPCL VERIFICATION
         if (Opt.Execution_Mode == Verification)
            sprintf(datastr,"Verify PEC PPMU Clamp Low");
         else
            sprintf(datastr,"Check PEC PPMU Clamp Low");
	 Logger.displaySubTitle(datastr);
         Logger.setTestIDIncrement(0);
         Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));
	 DiagMaxLineFilter::create()->reset();

	 results->SetFileName("PPCL");
	 results->SetPlotTitle("PPCL");
	 results->SetUnitsX("V");
	 results->SetUnitsY("mV");

	 if ( Opt.ppcl_num_pts > 0 ) {	    
	    results->SetNumPts(Opt.ppcl_num_pts);
	    if ( Opt.ppcl_num_pts > 1 )
	       step = (( Opt.ppcl_high_pt - Opt.ppcl_low_pt) / ( Opt.ppcl_num_pts - 1));
	    else step   = 0; 
//	    tb_step = step;
//	    tb_start_point = Opt.ppcl_low_pt;
//	    tb_looplimit = Opt.ppcl_num_pts;
	    for ( ii = 0; ii <  Opt.ppcl_num_pts; ii++ ) {
//	       tb_loop = ii;
	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	       
	       setval =  Opt.ppcl_low_pt + step * ii;
//	       tb_tst_point = setval;
	       Logger.setTarget( setval );
	       Logger.setUpper( max_limit = setval + GetPpmuClampAcc(setval,  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
	       Logger.setLower( min_limit = setval - GetPpmuClampAcc(setval,  Opt.ppmu_guardband, Opt.boardType, Opt.Execution_Mode) );
//	       tb_max_limit = max_limit;
//	       tb_min_limit = min_limit;     

               if (Opt.Execution_Mode == Verification)
               {
                  if (fabs(setval) < 0)
                     sprintf(testattr, " PPMU Clamp Low @ %6.3f mV", setval * 1000);
                  else
                     sprintf(testattr, " PPMU Clamp Low @ %6.3f V", setval);
               }
               else
               {
                  if (fabs(setval) < 0)
                     sprintf(testattr, " PPMU Clamp Low @ %6.3f mV", setval * 1000);
                  else
                     sprintf(testattr, " PPMU Clamp Low @ %6.3f V", setval);
               }

	       if(!useOvi || (setval > 16.0)){
		  current_ppmu(test_pins, -currentI, currentI, setval, ((setval + clampSeparation) < Opt.PPCH_MAX) ? (setval + clampSeparation) : Opt.PPCH_MAX,
			       POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

	       test_voltage_ppmu(test_pins,
				 max_limit,
				 min_limit,
				 setval,
				 100,
				 50.0e-3,
				 RSEQ,
				 EV_DONT_CARE,
				 ppmu_meas.data(),
				 ev_MinorId::NIL,
				 __FILE__,
				 __LINE__);
	       }

	       for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ ) {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

		  pin = test_pins.GetPgid(pin_index);
		  pinTC = pin.GetTCNum();

		  if (useOvi && !(setval > 16.0)){
		     current_ppmu(pin, -1.0e-9, currentI, setval, ((setval + clampSeparation) < Opt.PPCH_MAX) ? (setval + clampSeparation) : Opt.PPCH_MAX,
				  POWER_UP, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		     current_pmu(pin, -currentI, currentI, 15.5, -2.5, 15.5, APPLY, 10e-3, __FILE__, __LINE__, FALSE );
	       }
		  
		  results->pin_passed[pinTC] = TRUE;
		  results->expected[ii][0] = setval;
		  if ( EVt_CONNECTED_TO_TESTER == FALSE ) {
		     results->data[ii][pinTC] = setval;
		  } else
		     if(useOvi && !(setval > 16.0))
			results->data[ii][pinTC] = MeasureVoltageDmm(pin, 25.0);//measure_voltage_pmu(pin, 15.5, 10, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		     else
			results->data[ii][pinTC] = ppmu_meas[pin_index];

		  tst_rslt = PASS;
		  if ( !Logger.between( pinTC, "", results->data[ii][pinTC], DLOG_SCALE_AUTO, testattr) ) {
		     Tst_result = tst_rslt = FAIL;
		     results->pin_passed[pinTC] = FALSE; 
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU4);strcat(tb_DlogStr," - Halt On Error!");
//		     DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU4, sizeof(LoopDefsPPMU4)/sizeof(LoopDefsPPMU4[0]));
//		     tb_DlogStr[0]='\0';
		  } else if ( Tst_result != FAIL ) {
		     Tst_result = PASS;
//		     strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU4);strcat(tb_DlogStr," - Halt On Test!");
//		     DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU4, sizeof(LoopDefsPPMU4)/sizeof(LoopDefsPPMU4[0]));
//		     tb_DlogStr[0]='\0';
		  }
		  
		  if(useOvi && !(setval > 16.0)){
		     current_pmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1e-3,
				 __FILE__, __LINE__, FALSE);

		     current_ppmu(pin, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
		  }		  
	       }
	       if(!useOvi)	    
		  current_ppmu(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 1.0e-3, ev_MinorId::NIL, __FILE__, __LINE__);

               Logger.incrementTestID(testPointInc);
	    }//for ii
	    if ( Opt.generatePlotData != NO_FILE )
	       //	    if ( Opt.Enable_Plot )
	       results->GeneratePlotFiles();
	 }//if numpts
	 write_int(PEPPCL, test_pins, 0x0);  
	 write_int(PEPPCH, test_pins, 0xFFFF);
      }//if pins>0
   Logger.displayFailPinList();  
   if (results != NULL) delete results;
   return(Tst_result);     
}
//// *****************************************************************************////
//// ***************    end PPMU Clamp Test                ***********************////
//// *****************************************************************************////

//// *****************************************************************************////
//// ***************        PPMU Current Measure Test      ***********************////
//// *****************************************************************************////

#if __NO_LONGER_USED__
static const char *BP_PPMU5 = {
   " At breakpoint for PPMU Current Measure Test. This test is used\n\
  to test the PPMU Current Measure(IM) circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to measure\n"
};

static boolean LoopPPMU5_a(int phase)
{
   if ( phase == 1 ) {// when loop is selected
      fprintf(stdout, "\n\n");   
//      switch ( tb_ppmum_index ) {
      
      case EV_PE_R25mA:
      case EV_PE_R25mA_HV:
      case EV_PE_R32mA_HS:
         fprintf(stdout, "ppmu range = 25mA:  Cal Force and analog relay open: PPMU and Link relay closed: ppmu cal resistor = 80.6 Ohms \n");
         break;

      case EV_PE_R2mA:
      case EV_PE_R2mA_HV:
      case EV_PE_R2mA_HS:
         fprintf(stdout, "ppmu range = 2mA:   Cal Force and analog relay open: PPMU and Link relay closed: ppmu cal resistor = 1k Ohm\n");
         break;

      case EV_PE_R200uA:
      case EV_PE_R200uA_HV:
      case EV_PE_R200uA_HS:
         fprintf(stdout, "ppmu range = 200uA: Cal Force and analog relay open: PPMU and Link relay closed: ppmu cal resistor = 10k Ohm\n");
         break;

      case EV_PE_R20uA:
      case EV_PE_R20uA_HV:
      case EV_PE_R20uA_HS:
         fprintf(stdout, "ppmu range = 20uA:  Cal Force and analog relay open: PPMU and Link relay closed: ppmu cal resistor = 100k Ohm\n");
         break;

      case EV_PE_R2uA:
      case EV_PE_R2uA_HS:
         fprintf(stdout, "ppmu range = 2uA :  Cal Force and analog relay open: PPMU and Link relay closed: ppmu cal resistor = 1M Ohm\n");
         break;

      default:
         break;
      }
 
//      fprintf(stdout, "Chan %d PPMU set to force voltage value of %2.3f  into Cal Resistor\n", tb_pinTC,tb_tst_point);
//      fprintf(stdout, "Chan %d PPMU measured  current value= %2.3f with upper limit of %2.3f and lower limit of %2.3f \n",tb_pinTC,tb_results,tb_max_limit,tb_min_limit);
      fprintf(stdout, " test now held at settings above....\n");
   } else if ( phase == 0 ) { //when loop is deselected.
      fprintf(stdout, " Exiting setting....\n\n"); 
   } else { //While selected
   }
   return TRUE;
}


static evR_DiagLoopDef LoopDefsPPMU5[] = {
   { "Loop1", LoopPPMU5_a}
};
#endif

tm_rslt PpmuImTest(Opt_struct Opt){
// -- Test Function:PPMU Current Measure Checker:
//    At the following ranges:
//      For PECFX and PECHV
//      -------------------
//      Range A :  25mA : 80.6 ohm load
//      Range B :   2mA :   1K ohm load
//      Range C : 200uA :  10K ohm load
//      Range D :  20uA : 100K ohm load
//      Range E :   2uA :   1M ohm load  (PECFX Only)
//
//      For PECHS and PECFX2
//      -------------------
//      Range A :  10mA : 53.6 ohm load
//      Range B :   2mA :  750 ohm load
//      Range C : 200uA : 7.5K ohm load
//      Range D :  20uA :  75K ohm load
//      Range E :   2uA : 750K ohm load
//
// The PPMU will force a voltage accross the selected resistor. The PPMU will measure current and compare against expected value (ppmu force
// voltage x (Resistor value +/- Resistor tolerance)).The Loop tool will allow the user to stop at any range and see all set elements. The user can
// then debug while the program stays set at the desired range value. Reading of IM will be reported to the screen as well. Multiple test points
// within each range will be performed to assure circuitry functionality throughout each range.

   tm_rslt           Tst_result          = NO_TEST;
   tm_rslt  tst_rslt            = FAIL;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              testattr[64];
   float step         = 1.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float setval = 0.0;
//   float value = 0.0;
   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("A");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);
   dcv_PinFilter     PinFilter;

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   EV_Pgid      channel_pins;
   int          pin_index = 0;
//   int          board_index = 0;
   int          ppmu_ave = 0;
   int32        pinTC;
   int32        ii;
//   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   int    pepmem_index = 0;
   int    index_offset = 0;
   float  start_point = 0.0;
   float  stop_point = 0.0;
   float  tst_point    = 0.0;
   float  ppmu_resistor = 1.0;
   float  ppmu_res_nom  = 1.0;
   float  res_tol = 0.0;
   float  voltageForce = 0.0;
   float  m_range;

   double     R1_res         = 0.0;
   double     R2_res         = 0.0;
   double     R3_res         = 0.0;
   double     R4_res         = 0.0;
   double     R5_res         = 0.0;

   char   plot_range[EV_PEPMEM_MAX_INDEX][1024];
   char   meas_range[EV_PEPMEM_MAX_INDEX][1024];

   switch(Opt.boardType)
   {
      case Pec_FX:
	 index_offset = 1;
	 break;
      case Pec_HV:
	 index_offset = 1;
	 break;
      case Pec_HS:
	 index_offset = 1;
	 break;
      case Pec_HD:
	 index_offset = 1;
	 break;
   }

      if ( test_pins.NumPins() > 0 ) {//if (pins>0)  
	 sprintf(meas_range[PEPMEM_range[Opt.boardType].start + index_offset],   "Range A");
	 sprintf(meas_range[PEPMEM_range[Opt.boardType].start + index_offset+1], "Range B");
	 sprintf(meas_range[PEPMEM_range[Opt.boardType].start + index_offset+2], "Range C");
	 sprintf(meas_range[PEPMEM_range[Opt.boardType].start + index_offset+3], "Range D");
	 sprintf(meas_range[PEPMEM_range[Opt.boardType].start + index_offset+4], "Range E");
	
	 sprintf(plot_range[PEPMEM_range[Opt.boardType].start + index_offset],   "Range_A");
	 sprintf(plot_range[PEPMEM_range[Opt.boardType].start + index_offset+1], "Range_B");
	 sprintf(plot_range[PEPMEM_range[Opt.boardType].start + index_offset+2], "Range_C");
	 sprintf(plot_range[PEPMEM_range[Opt.boardType].start + index_offset+3], "Range_D");
	 sprintf(plot_range[PEPMEM_range[Opt.boardType].start + index_offset+4], "Range_E");

  	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC); //disable loads
         write_int(DCLCR, test_pins, 0xC000000); //disable clamps

         //Set proper resistor values depending on board type
	 switch(Opt.boardType){
	 case Pec_FX:
	    R1_res = DCV_R1_PPMU_RES_FX;
	    R2_res = DCV_R2_PPMU_RES_FX;
	    R3_res = DCV_R3_PPMU_RES_FX;
	    R4_res = DCV_R4_PPMU_RES_FX;
	    R5_res = DCV_R5_PPMU_RES_FX; 
	    break;
	 case Pec_HV:
	    R1_res = DCV_R1_PPMU_RES_HV;
	    R2_res = DCV_R2_PPMU_RES_HV;
	    R3_res = DCV_R3_PPMU_RES_HV;
	    R4_res = DCV_R4_PPMU_RES_HV;
	    break;
	 case Pec_HS:
	 case Pec_HD:
	    R1_res = DCV_R1_PPMU_RES_HS;
	    R2_res = DCV_R2_PPMU_RES_HS;
	    R3_res = DCV_R3_PPMU_RES_HS;
	    R4_res = DCV_R4_PPMU_RES_HS;
	    R5_res = DCV_R5_PPMU_RES_HS;
	    break;
	 default:
	    break;
	 }	 

	 //need to allow HV PEICs to cool before proceeding
	 if ((Opt.boardType == Pec_HV) && ( EVt_CONNECTED_TO_TESTER == TRUE ))

	    EVt_delay(10.0, "delay for temperature settling", __FILE__, __LINE__);

         //Loop through ck/vrf ranges by indexing into the array PEPMEM_range based on board
         //type to find the beginning and end ranges
	 for ( pepmem_index = PEPMEM_range[Opt.boardType].start + index_offset; pepmem_index < PEPMEM_range[Opt.boardType].stop; pepmem_index++ )
         {
            //Determine start and stop ck/vrf points based on specified hardware limits from RDBU (reg_limits)
            //and specified test points, Opt.ppmu_i_high_pt, Opt.ppmu_i_low_pt, both of which are a percentage
            //of the range to test.
	    stop_point  = reg_limits[PEPMEM+pepmem_index].max_limit - ( (100.0 - Opt.ppmu_i_high_pt)/100.0 * (reg_limits[PEPMEM+pepmem_index].max_limit * 2.0) );
	    start_point = reg_limits[PEPMEM+pepmem_index].max_limit - ( (100.0 - Opt.ppmu_i_low_pt)/100.0 * (reg_limits[PEPMEM+pepmem_index].max_limit * 2.0) );
	    m_range     = reg_limits[PEPMEM+pepmem_index].max_limit * 0.95;

	    if (Opt.Execution_Mode == Verification)
	       snprintf(datastr, sizeof(datastr), "Verify PEC PPMU Current Measure %s", meas_range[pepmem_index]);
	    else
	       snprintf(datastr, sizeof(datastr), "Check PEC PPMU Current Measure %s", meas_range[pepmem_index]);
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
	    Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType)); 
            DiagMaxLineFilter::create()->reset();
	    
      strcat(plot_range[pepmem_index], ".IMErr");
	    results->SetFileName(plot_range[pepmem_index]);
	    results->SetPlotTitle(plot_range[pepmem_index]);
	    results->SetUnitsX("A");
	    results->SetUnitsY("mA");
	    
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	    	    
	    if ( Opt.ppmu_i_num_pts > 0 ) {
	       results->SetNumPts(Opt.ppmu_i_num_pts);
	       if ( Opt.ppmu_i_num_pts > 1 )
		  step = ((stop_point - start_point) / (Opt.ppmu_i_num_pts - 1));
	       else step = 0; 

               //loop through specified number of test points
	       for ( ii = 0; ii < Opt.ppmu_i_num_pts; ii++ ) {
//		  tb_loop = ii;

                  tst_point = start_point + step * ii;

                  //Set up test comment string
                  //NOTE: This doesn't need separate ck/vrf string any more
                  if (Opt.Execution_Mode == Verification)
                  {
                     if (fabs(tst_point) < 1.0e-3)
                        snprintf(testattr, sizeof(testattr), "PPMU MI %s @ %6.3fuA", EV_NS(meas_range[pepmem_index]), tst_point * 1.0e6);
                     else
                        snprintf(testattr, sizeof(testattr), "PPMU MI %s @ %6.3fmA", EV_NS(meas_range[pepmem_index]), tst_point * 1.0e3);
                  }
                  else
                  {
                     if (fabs(tst_point) < 1.0e-3)
                        snprintf(testattr, sizeof(testattr), "PPMU MI %s @ %6.3fuA", EV_NS(meas_range[pepmem_index]), tst_point * 1.0e6);
                     else
                        snprintf(testattr, sizeof(testattr), "PPMU MI %s @ %6.3fmA", EV_NS(meas_range[pepmem_index]), tst_point * 1.0e3);
                  }

		  for ( int pingroup_index = 0; pingroup_index < dcv_PINS_PER_PE_HD; pingroup_index++ ) {
		     
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		     
		     
		     channel_pins = PinFilter.GetChannelPins(test_pins, pingroup_index); 
		     XS_VerifyPinGroup(channel_pins);

		      if( channel_pins.NumPins() < 1 ) break;
		     
		     if( pepmem_index == PEPMEM_range[Opt.boardType].start + index_offset){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x30000); // close LINK relay and connect resistor
		     }else if( pepmem_index == PEPMEM_range[Opt.boardType].start + index_offset + 1){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0xC000); // close LINK relay and connect resistor
		     }else if( pepmem_index == PEPMEM_range[Opt.boardType].start + index_offset + 2){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x3000); // close LINK relay and connect resistor
		     }else if( pepmem_index == PEPMEM_range[Opt.boardType].start + index_offset + 3){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0xC00); // close LINK relay and connect resistor
		     }else if( pepmem_index == PEPMEM_range[Opt.boardType].start + index_offset + 4){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x300); // close LINK relay and connect resistor
		     }
		  
		     write_int(PECAL, channel_pins, 0xAA);//open CAL Force and Analog relays
		     write_int(PERLY, channel_pins, 0xF8);//close PPMU relay, open CAL & MEAS relay
		     read_int(PERLY, TCH(0)); //dummy read to sync TC and TPA    // TWH

                     //Set up nominal resistor values
                     int32 baseVal = PEPMEM_range[Opt.boardType].start + index_offset;
                     if (pepmem_index == baseVal)
                        ppmu_res_nom = R1_res;
		     else if (pepmem_index == baseVal + 1)
                        ppmu_res_nom = R2_res;
                     else if (pepmem_index == baseVal + 2)
                        ppmu_res_nom = R3_res;
                     else if (pepmem_index == baseVal + 3)
                        ppmu_res_nom = R4_res;
                     else if (pepmem_index == baseVal + 4)
                        ppmu_res_nom = R5_res;

                     voltageForce = (tst_point * ppmu_res_nom);
		     voltage_ppmu(channel_pins, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU

		     sprintf(datastr, meas_range[pepmem_index]);
//		     tb_max_limit = max_limit;
		    		     		     
		     test_current_ppmu(channel_pins,
				       min_limit,
				       max_limit,
				       m_range,
				       ppmu_ave,
				       50e-3,
				       OO_NC,
				       EV_DONT_CARE,
				       ppmu_meas.data(),
				       ev_MinorId::NIL,
				       __FILE__,
				       __LINE__);
		     
		     float expectI = 0.0;
                     float deltaI, MI_Spec;
		     
		     for ( pin_index = 0; pin_index < channel_pins.NumPins(); pin_index++ ) {
			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
			
			pin = channel_pins.GetPgid(pin_index);
			pinTC = pin.GetTCNum();
//			tb_pinTC = pinTC;
//			tb_results = ppmu_meas[pin_index];
		     
			if (Opt.Execution_Mode == Verification)  //if Verify use calibrated values
                        {
                           if (pepmem_index == baseVal)                             //            PECFX/HV      PECHS/FX2
                              ppmu_resistor = Opt.CResultsptr[pinTC].calR5.offset;  //calibrated      80.6 or     53.6
                           else if (pepmem_index == baseVal + 1)
                              ppmu_resistor = Opt.CResultsptr[pinTC].calR4.offset;  //calibrated    1000.0 or    750.0
                           else if (pepmem_index == baseVal + 2)
                              ppmu_resistor = Opt.CResultsptr[pinTC].calR3.offset;  //calibrated   10000.0 or   7500.0
                           else if (pepmem_index == baseVal + 3)
                              ppmu_resistor = Opt.CResultsptr[pinTC].calR2.offset;  //calibrated  100000.0 or  75000.0
                           else if (pepmem_index == baseVal + 4)
                              ppmu_resistor = Opt.CResultsptr[pinTC].calR1.offset;  //calibrated 1000000.0 or 750000.0
                        }
                        else
                           ppmu_resistor = ppmu_res_nom;  //use nominal values for checker
			
			// The expected I will be the nominal expected current (tst_point).
			// The datalogged current will be the actual I measured minus the delta I of nominal vs calibrated
                        expectI = tst_point;	

			deltaI = (voltageForce/ppmu_resistor) - tst_point;
//			tb_tst_point = (tst_point*ppmu_res_nom)/ppmu_resistor;
			
                        MI_Spec = GetPpmuMeasureAcc(expectI, (evR_PEPMEM_enum)pepmem_index, Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode);
                        max_limit =  expectI + MI_Spec;
                        min_limit =  expectI - MI_Spec;

//			tb_max_limit = max_limit;
//			tb_min_limit = min_limit;
//			tb_ppmum_index = pepmem_index;

                        Logger.setTarget(expectI);
                        Logger.setUpper(max_limit);
                        Logger.setLower(min_limit);

			results->pin_passed[pinTC] = TRUE;
			results->expected[ii][0] = expectI;

			if ( EVt_CONNECTED_TO_TESTER == FALSE ) {
			   results->data[ii][pinTC] = expectI;
//			   tb_results = tst_point;
			} else 
			   results->data[ii][pinTC] = (float)ppmu_meas[pin_index] - deltaI;

                        // NOTE: Is this var really used for anything?????
			tst_rslt = PASS;
			
			if ( !Logger.between( pinTC, "", results->data[ii][pinTC], DLOG_SCALE_AUTO, testattr ) ) {
			   Tst_result = tst_rslt = FAIL;
			   results->pin_passed[pinTC] = FALSE; 
//			   strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU5);strcat(tb_DlogStr," - Halt On Error!");
//			   DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU5, sizeof(LoopDefsPPMU5)/sizeof(LoopDefsPPMU5[0]));
//			   tb_DlogStr[0]='\0';
			} else if ( Tst_result != FAIL ) {
			   Tst_result = PASS;
//			   strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU5);strcat(tb_DlogStr," - Halt On Test!");
//			   DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU5, sizeof(LoopDefsPPMU5)/sizeof(LoopDefsPPMU5[0]));
//			   tb_DlogStr[0]='\0';
			}
			
		     }
		     voltage_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE,
				  1e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		     write_int(PECAL, channel_pins, 0x2AA00); // cleanup
		     write_int(PERLY, channel_pins, 0xAA);
		  }//for(pingroup_index)

                  Logger.incrementTestID(testPointInc);
	       }  //for numpts
	    }
	    if ( Opt.generatePlotData != NO_FILE )
	       //	    if ( Opt.Enable_Plot )
	       results->GeneratePlotFiles();
	 }//for(pepmem_index)
      }//pins>0
   Logger.displayFailPinList();  
   if (results != NULL) delete results;
   return(Tst_result);     
}  //end PPMU IM test


//// *****************************************************************************////
//// ***************    end PPMU Current Measure Test      ***********************////
//// *****************************************************************************////

//// *****************************************************************************////
//// ***************        PPMU Current Force Test        ***********************////
//// *****************************************************************************////

#if __NO_LONGER_USED__
static const char *BP_PPMU6 = {
   "At breakpoint for PPMU Current Force Test. This test is used to test the PPMU Current Force (IF) circuitry\n\n Loop1 = Select & Deselect Loop1 Button to measure\n"
};

static boolean LoopPPMU6_a(int phase)
{
   if ( phase == 1 ) {// when loop is selected
//      switch ( tb_ppmuf_index ) {
      
      case  EV_PE_RANGE_A:
      case  EV_PE_RANGE_F:
      case  EV_PE_RANGE_J:
         fprintf(stdout, "ppmu range = 25mA: Cal Force, Analog, and Meas Relays open: PPMU, Cal,and Link Relays closed: ppmu cal resistor = 80.6 Ohm/n");
         break;

      case  EV_PE_RANGE_B:
      case  EV_PE_RANGE_G:
      case  EV_PE_RANGE_K:
         fprintf(stdout, "ppmu range = 2mA:  Cal Force, Analog, and Meas Relays open: PPMU, Cal,and Link Relays closed: ppmu cal resistor = 1k Ohm/n");
         break;

      case  EV_PE_RANGE_C:
      case  EV_PE_RANGE_H:
      case  EV_PE_RANGE_L:
         fprintf(stdout, "ppmu range = 200uA:Cal Force, Analog, and Meas Relays open: PPMU, Cal,and Link Relays closed: ppmu cal resistor = 10k Ohm/n");
         break;

      case  EV_PE_RANGE_D:
      case  EV_PE_RANGE_I:
      case  EV_PE_RANGE_M:
         fprintf(stdout, "ppmu range = 20uA: Cal Force, Analog, and Meas Relays open: PPMU, Cal,and Link Relays closed: ppmu cal resistor = 100k Ohm/n");
         break;

      case  EV_PE_RANGE_E:
      case  EV_PE_RANGE_N:
         fprintf(stdout, "ppmu range = 2uA:  Cal Force, Analog, and Meas Relays open: PPMU, Cal,and Link Relays closed: ppmu cal resistor = 1M Ohm/n");
         break;

      default:
         break;
      }
//      fprintf(stdout, "Chan %d PPMU set to force Current value of %2.3f  into Cal Resistor/n",tb_pinTC, tb_tst_point);
//      fprintf(stdout, "Chan %d PPMU measured Voltage value= %2.3f with upper limit of %2.3f and lower limit of %2.3f \n",tb_pinTC,tb_results,tb_max_limit,tb_min_limit);
      fprintf(stdout, "Test now held at settings above....\n");
   } else if ( phase == 0 ) {   //when loop is deselected.
   } else {   //While selected
   }
   return TRUE;
}


static evR_DiagLoopDef LoopDefsPPMU6[] = {
   { "Loop1", LoopPPMU6_a}
};

#endif

tm_rslt PpmuIfTest(Opt_struct Opt){
// -- Test Function:PPMU Current Force Checker:
//    At the following ranges:
//      For PECFX and PECHV
//      -------------------
//      Range A :  25mA : 80.6 ohm load
//      Range B :   2mA :   1K ohm load
//      Range C : 200uA :  10K ohm load
//      Range D :  20uA : 100K ohm load
//      Range E :   2uA :   1M ohm load  (PECFX Only)
//
//      For PECHS and PECFX2
//      -------------------
//      Range A :  10mA : 53.6 ohm load
//      Range B :   2mA :  750 ohm load
//      Range C : 200uA : 7.5K ohm load
//      Range D :  20uA :  75K ohm load
//      Range E :   2uA : 750K ohm load
//
// The PPMU will force a currentr thru the selected resistor. The PPMU will measure voltage and compare against expected value (ppmu force
// currentr x (Resistor value +/- Resistor tolerance)).The Loop tool will allow the user to stop at any range and see all set elements. The user can
// then debug while the program stays set at the desired range value. Reading of IF will be reported to the screen as well. Multiple test points
// within each range will be performed to assure circuitry functionality throughout each range.

   tm_rslt           Tst_result          = NO_TEST;
   tm_rslt           tst_rslt            = FAIL;
   int               pins;
   DiagCriteriaFlt   Logger;
   char              datastr[1024];
   char              testattr[64];
   float step         = 1.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float setval = 0.0;
//   float value = 0.0;

   // if ( Opt.showErrorAsPercent )   Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("A");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);
   dcv_PinFilter     PinFilter;

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   EV_Pgid      channel_pins;
   int          pin_index = 0;
//   int          board_index = 0;
   int32        pinTC;
   int32        ii;
//   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   std::vector<ev_multi_float> ppmu_meas;
   ppmu_meas.resize(MAX_TESTER_PINS_ARRAYSIZE);

   int          peppmufi_index = 0;
   //int          index_offset = 0;
   int          ppmu_ave = 0;
   float        start_point = 0.0;
   float        stop_point = 0.0;
   float        tst_point    = 0.0;
   float        ppmu_resistor = 1.0;
   float        ppmu_res_nom = 1.0;
   float        res_tol = 0.001;
//   float        voltageForce = 0.0;
//   float        PEPPMUFI_pt[EV_PEPPMUFI_MAX_INDEX][NUM_CAL_POINTS];
   double     R1_res         = 0.0;
   double     R2_res         = 0.0;
   double     R3_res         = 0.0;
   double     R4_res         = 0.0;
   double     R5_res         = 0.0;   
   float      f_range;

   double     dmm_resolution = 0.0000001;   

   char    fplot_range[EV_PEPPMUFI_MAX_INDEX][1024];
   char    force_range[EV_PEPPMUFI_MAX_INDEX][1024];

   //0=FX 1=HV 2=HS 3=HD
   /*switch(Opt.boardType)
   {
      case Pec_FX:
	 index_offset = 1;
	 break;
      case Pec_HV:
	 index_offset = 2;
	 break;
      case Pec_HS:
	 index_offset = 1;
	 break;
      case Pec_HD:
	 index_offset = 1;
	 break;
   } */
      pins = test_pins.NumPins();
   
      if ( pins > 0 ) {//if (pins>0)
	 sprintf(force_range[PEPPMUFI_range[Opt.boardType].start],   "Range A");
	 sprintf(force_range[PEPPMUFI_range[Opt.boardType].start+1], "Range B");
	 sprintf(force_range[PEPPMUFI_range[Opt.boardType].start+2], "Range C");
	 sprintf(force_range[PEPPMUFI_range[Opt.boardType].start+3], "Range D");
	 sprintf(force_range[PEPPMUFI_range[Opt.boardType].start+4], "Range E");

	 sprintf(fplot_range[PEPPMUFI_range[Opt.boardType].start],   "Range_A");
	 sprintf(fplot_range[PEPPMUFI_range[Opt.boardType].start+1], "Range_B");
	 sprintf(fplot_range[PEPPMUFI_range[Opt.boardType].start+2], "Range_C");
	 sprintf(fplot_range[PEPPMUFI_range[Opt.boardType].start+3], "Range_D");
	 sprintf(fplot_range[PEPPMUFI_range[Opt.boardType].start+4], "Range_E");

	 switch(Opt.boardType)
         {
	 case Pec_FX:
	    R1_res = DCV_R1_PPMU_RES_FX;
	    R2_res = DCV_R2_PPMU_RES_FX;
	    R3_res = DCV_R3_PPMU_RES_FX;
	    R4_res = DCV_R4_PPMU_RES_FX;
	    R5_res = DCV_R5_PPMU_RES_FX; 
	    break;
	 case Pec_HV:
	    R1_res = DCV_R1_PPMU_RES_HV;
	    R2_res = DCV_R2_PPMU_RES_HV;
	    R3_res = DCV_R3_PPMU_RES_HV;
	    R4_res = DCV_R4_PPMU_RES_HV;
	    break;
	 case Pec_HS:
	 case Pec_HD:
	    R1_res = DCV_R1_PPMU_RES_HS;
	    R2_res = DCV_R2_PPMU_RES_HS;
	    R3_res = DCV_R3_PPMU_RES_HS;
	    R4_res = DCV_R4_PPMU_RES_HS;
	    R5_res = DCV_R5_PPMU_RES_HS;
	    break;
	 default:
	    break;
	 }

	 boolean useDmm = FALSE;
	 if( (Opt.useSerialMeas == TRUE) && (Opt.measInstr == MeasUsingDmm) )
	    useDmm = TRUE;

	 levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

	 write_int(PETCL, test_pins, 0x0);  
	 write_int(PETCH, test_pins, 0xFFFF);
	 write_int(DCLCR, test_pins, 0xC); //disable loads
        write_int(DCLCR, test_pins, 0xC000000); //disable clamps
	 
	 for ( peppmufi_index = PEPPMUFI_range[Opt.boardType].start; peppmufi_index < PEPPMUFI_range[Opt.boardType].stop; peppmufi_index++ ){
	    stop_point  =  reg_limits[PEPPMUFI+peppmufi_index].max_limit - ( (100.0 - Opt.ppmu_i_high_pt)/100.0 * (reg_limits[PEPPMUFI+peppmufi_index].max_limit * 2.0) );
	    start_point =  reg_limits[PEPPMUFI+peppmufi_index].max_limit - ( (100.0 - Opt.ppmu_i_low_pt)/100.0 * (reg_limits[PEPPMUFI+peppmufi_index].max_limit * 2.0) );
	    f_range     =  reg_limits[PEPPMUFI+peppmufi_index].max_limit * 0.95;

	    if (Opt.Execution_Mode == Verification)
	       snprintf(datastr, sizeof(datastr), "Verify PEC PPMU Current Force %s", force_range[peppmufi_index]);
	    else
	       snprintf(datastr, sizeof(datastr), "Check PEC PPMU Current Force %s", force_range[peppmufi_index]);
	    Logger.displaySubTitle(datastr);
            Logger.setTestIDIncrement(0);
	    Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));
	    DiagMaxLineFilter::create()->reset();

	    strcat(fplot_range[peppmufi_index], ".IFErr");
	    results->SetFileName(fplot_range[peppmufi_index]);
	    results->SetPlotTitle(fplot_range[peppmufi_index]);
	    results->SetUnitsX("A");
	    results->SetUnitsY("mA");
	    
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
	    	    
	    if ( Opt.ppmu_i_num_pts > 0 ) {
	       
	       results->SetNumPts(Opt.ppmu_i_num_pts);
	       if ( Opt.ppmu_i_num_pts > 1 )
		  step = ((stop_point - start_point) / (Opt.ppmu_i_num_pts - 1));
	       else step = 0; 
	       for ( ii = 0; ii < Opt.ppmu_i_num_pts; ii++ ) {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }

		  tst_point = start_point + step * ii;
		  
                  //Set up test comment string
                  //NOTE: This doesn't need separate ck/vrf string any more
                  if (Opt.Execution_Mode == Verification)
                  {
                     if (fabs(tst_point) < 1.0e-3)
                        snprintf(testattr, sizeof(testattr), "PPMU FI %s @ %6.3fuA", EV_NS(force_range[peppmufi_index]), tst_point * 1.0e6);
                     else
                        snprintf(testattr, sizeof(testattr), "PPMU FI %s @ %6.3fmA", EV_NS(force_range[peppmufi_index]), tst_point * 1.0e3);
                  }
                  else
                  {
                     if (fabs(tst_point) < 1.0e-3)
                        snprintf(testattr, sizeof(testattr), "PPMU FI %s @ %6.3fuA", EV_NS(force_range[peppmufi_index]), tst_point * 1.0e6);
                     else
                        snprintf(testattr, sizeof(testattr), "PPMU FI %s @ %6.3fmA", EV_NS(force_range[peppmufi_index]), tst_point * 1.0e3);
                  }

		  for ( int pingroup_index = 0; pingroup_index < dcv_PINS_PER_PE_HD; pingroup_index++ ) {
		     if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
		     sprintf(datastr, force_range[peppmufi_index]);                                           
		     
		     Logger.setTarget(tst_point);

		     channel_pins = PinFilter.GetChannelPins(test_pins, pingroup_index);     
		     XS_VerifyPinGroup(channel_pins);

		     if( channel_pins.NumPins() < 1 ) break;
		  if(!useDmm){
		     if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x30000); // close LINK relay and connect resistor
		     }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 1){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0xC000); // close LINK relay and connect resistor
		     }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 2){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x3000); // close LINK relay and connect resistor
		     }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 3){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0xC00); // close LINK relay and connect resistor
		     }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 4){
			ppmu_ave = 10;
			write_int(PECAL, channel_pins, 0x300); // close LINK relay and connect resistor
		     }
		  }
		     write_int(PECAL, channel_pins, 0xAA);//open CAL Force and Analog relays
		     write_int(PERLY, channel_pins, 0xF8);//close CAL and PPMU relays, open meas relay
		     EVt_delay(0.002, "delay", __FILE__, __LINE__);

		     ////  FORCE CURRENT ETIC  ////
		     current_ppmu(channel_pins, tst_point, f_range,
				  TR_NO_FLOAT, TR_NO_FLOAT, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
		     		     
		     if(!useDmm)
		     test_voltage_ppmu(channel_pins,
				       min_limit,
				       max_limit,
				       10.0,
				       ppmu_ave,
				       100e-3,
				       RSEQ,
				       EV_DONT_CARE,
				       ppmu_meas.data(),
				       ev_MinorId::NIL,
				       __FILE__,
				       __LINE__);
		     
		     for ( pin_index = 0; pin_index < channel_pins.NumPins(); pin_index++ ) {
			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; return NO_TEST; }
			pin = channel_pins.GetPgid(pin_index);
			pinTC = pin.GetTCNum();
//			tb_pinTC = pinTC;
//			tb_ppmuf_index = peppmufi_index;
			
			results->pin_passed[pinTC] = TRUE;
			results->expected[ii][0] = tst_point;
			if ( EVt_CONNECTED_TO_TESTER == FALSE ) {
//			   tb_results = tst_point;
			   results->data[ii][pinTC] = tst_point;
			} else {
			   if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start){   //       PECFX/HV      PECHS/FX2
			      ppmu_resistor = Opt.CResultsptr[pinTC].calR5.offset;  //calibrated      80.6 or     53.6
			      ppmu_res_nom = R1_res;
			      dmm_resolution = 0.0000001;
			   }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 1){
			      ppmu_resistor = Opt.CResultsptr[pinTC].calR4.offset;  //calibrated    1000.0 or    750.0
			      ppmu_res_nom = R2_res;
			      dmm_resolution = 0.00000001;
			   }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 2){
			      ppmu_resistor = Opt.CResultsptr[pinTC].calR3.offset;  //calibrated   10000.0 or   7500.0
			      ppmu_res_nom = R3_res;
			      dmm_resolution = 0.00000001;
			   }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 3){
			      ppmu_resistor = Opt.CResultsptr[pinTC].calR2.offset;  //calibrated  100000.0 or  75000.0
			      ppmu_res_nom = R4_res;
			      dmm_resolution = 0.00000001;
			   }else if (peppmufi_index == PEPPMUFI_range[Opt.boardType].start + 4){
			      ppmu_resistor = Opt.CResultsptr[pinTC].calR1.offset;  //calibrated 1000000.0 or 750000.0
			      ppmu_res_nom = R5_res;
			      dmm_resolution = 0.0000001;
			   }
			   
			   if ( Opt.Execution_Mode == Checker )
                              ppmu_resistor = ppmu_res_nom;//use nominal values for checker

			   if(useDmm)
			      results->data[ii][pinTC] = MeasureCurrentDmm(pin, tst_point, dmm_resolution);
			   else
			      results->data[ii][pinTC] = (float)ppmu_meas[pin_index]/ppmu_resistor; 

//			   tb_results = results->data[ii][pinTC];
			}
			tst_rslt = PASS;
			
			Logger.setUpper( max_limit =  tst_point + GetPpmuForceAcc(tst_point, (evR_PEPPMUFI_enum)peppmufi_index, Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );
			Logger.setLower( min_limit =  tst_point - GetPpmuForceAcc(tst_point, (evR_PEPPMUFI_enum)peppmufi_index, Opt.ppmu_guardband, ppmu_resistor, res_tol, Opt.Execution_Mode) );

//			tb_max_limit = max_limit;
//			tb_min_limit = min_limit;
			
			if ( !Logger.between( pinTC, "", results->data[ii][pinTC], DLOG_SCALE_AUTO, testattr ) ) {
			   Tst_result = tst_rslt = FAIL;
			   results->pin_passed[pinTC] = FALSE; 
//			   strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU6);strcat(tb_DlogStr," - Halt On Error!");
//			   DLog.HaltOnError(tb_DlogStr, LoopDefsPPMU6, sizeof(LoopDefsPPMU6)/sizeof(LoopDefsPPMU6[0]));
//			   tb_DlogStr[0]='\0';
			} else if ( Tst_result != FAIL ) {
			   Tst_result = PASS;
//			   strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_PPMU6);strcat(tb_DlogStr," - Halt On Test!");
//			   DLog.HaltOnTest(tb_DlogStr, LoopDefsPPMU6, sizeof(LoopDefsPPMU6)/sizeof(LoopDefsPPMU6[0]));
//			   tb_DlogStr[0]='\0';
			}
			
		     }

		     current_ppmu(channel_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  TR_NO_FLOAT, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);

		     write_int(PECAL, channel_pins, 0x2AA00); // cleanup
		     write_int(PERLY, channel_pins, 0xAA);//open CAL and PPMU relays
		  }//for(pingroup_index)

                  Logger.incrementTestID(testPointInc);
	       }
	    }
	    if ( Opt.generatePlotData != NO_FILE )
	       results->GeneratePlotFiles();
	 }//for(peppmufi_index)
      }
   Logger.displayFailPinList();  
   if (results != NULL) delete results;
   return(Tst_result);   
}//end PPMU_IF_Ver 
//// *****************************************************************************////
//// ***************     end PPMU Current Force Test       ***********************////
//// *****************************************************************************////


