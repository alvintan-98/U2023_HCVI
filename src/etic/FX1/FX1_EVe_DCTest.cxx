/********************************************************************************
    Created: Rajshri
    
    Module: FX1_EVe_DCTest.cxx

    Description:

    History:
    
************************************************************************************/

#include <etic/EVe_DCTest.hxx>
#include <tester_struct.h>
#include <etic/FX1_EVe_Utilities.hxx>
#include <FX1_tester_specific.hxx>

#if TPA

#include <reg_exceptions.h>
#include <stdio.h>
#include <ev_TM_vi.hxx>
extern void eve_disconnect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
extern void eve_connect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
extern void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num); 
extern void eve_GetChanSiteLists(EV_Pgid PinDef,
                             evTestCh *l1,ev_SiteNumber *s1, unsigned short *chan_num1,
                             evTestCh *l2,ev_SiteNumber *s2, unsigned short *chan_num2,
                             evTestCh *l3,ev_SiteNumber *s3, unsigned short *chan_num3,
                             evTestCh *l4,ev_SiteNumber *s4, unsigned short *chan_num4);

#define EV_PPMU_MEASURE_DELAY  .007
#define EV_CPMU_MEASURE_DELAY  .000450 //450us  
#define EVr_VRANGE_OFFSET   0e-3    /* Buffer for choosing voltage range */


static float EVr_RangeDelays[] = {
    200e-6,
    500e-6,
    1e-3,
    2e-3,
    4e-3,
    8e-3
};

// struct to hold the number of DC setups
struct DCTestSetupStruct {
    evTestCh          Chan_Arr[EV_MAX_POSSIBLE_TESTER_PINS]; // array to hold the tester channel for the setup
    int               num_channel;
    ev_dctest_setup_t dctest;
};

void EVe_DCTest::
MakePpmuMeasurementNormal(EV_Pgid pin_def, int NumofTch, evTestCh *TchArray, float Del, ev_RTLS_on_off St){
	
    int ii, dummy_rng =0;
    boolean meas_flag = TRUE;
    int NumFilteredChans = 0;
    evTestCh FilteredChans[PINS_PER_TPA * 4];
    
    // PPMU preconnect
    for( ii = 0 ; ii < NumofTch; ii++){ 
	evTestCh PpmuTch = TchArray[ii];
	if(! cxt -> used_dc_ref_tch [PpmuTch]) // CONNECT for DCRef is done in the Connect ETIC
	    FilteredChans[NumFilteredChans++] = PpmuTch;
    }
    ev_PpmuPreConnect(FilteredChans, NumFilteredChans,  St);
    
    ev_delay(Del);
    
    CheckBusyBit (PERLY, pin_def);
    // Perform PPMU measurements concurrently and store the measured values
    
    // First do auto-range determination for channels so designated
    for (ii = 0; ii < NumofTch; ii++) {       
	evTestCh PpmuTch = TchArray[ii];
	ev_dctest_setup_t ppmu_setup;
	ev_conf.GetDCTestSetup ((int) PpmuTch, ppmu_setup);
	
	tr_float_t meas_range = ppmu_setup.measure_range;
	float RetVal = 0.0;
	
	if (meas_range == TR_AUTO_RANGE) {
	    if (ppmu_setup.measure_unit == EVr_CURRENT_UNIT) {		    
		evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE);
		evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_2MA_RANGE);
		
		if (!ev_PpmuMakeMeasurement (pin_def, Averages)) {		    // valid measurement was obtained
		    RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, PpmuTch, RetVal, dummy_rng) : EVe_simulated_user_result;
		    int RangeIndex = 0;
		    for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			if (RetVal < ev_IRangeVals[RangeIndex])
			    break; // Find the current range based on the measured value
		    
		    evReg.Write (PPMUCR, PpmuTch, ev_IRangeBits[RangeIndex]);
		}		
	    } 
	    else if (ppmu_setup.measure_unit == EVr_VOLTAGE_UNIT) {
		evReg.Write(PPMUCR, PpmuTch, EVr_PPMU_VMEAS_MODE);
		if (tr_sp->hwp_to_hw) {
		    if (!ev_PpmuMakeMeasurement (pin_def, Averages)) 
		    	RetVal = evRead (PEPMEM, PpmuTch, RetVal, dummy_rng); // Read the result
		}
		else
		    RetVal = EVe_simulated_user_result;
	    }
	}
    }  // end of PPMU channel loop
    
    if (tr_sp->hwp_to_hw) {
    // Now perform the concurrent PPMU measurements
    	if (ev_PpmuMakeMeasurement (pin_def, Averages))
	    meas_flag = FALSE;
    }
    
    if (meas_flag) {
	for ( ii = 0 ; ii < NumofTch; ii++){ 
	    evTestCh PpmuTch = TchArray[ii];
	    
	    float RetVal = (tr_sp->hwp_to_hw) ? evReadDigital(PEPMEM, PpmuTch, RetVal, dummy_rng) : EVe_simulated_user_result;
	    MeasVal[PpmuTch] = RetVal;              // Initialize MeasVal with the first measurement for this pin
	    ResultAttr[PpmuTch] = TRUE;             // default to PASS

	    TR_DEBUG2 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() PARALLEL - PPMU Pins: tester_channel= %d, the measured value = %f",
		       (int)PpmuTch, MeasVal[PpmuTch]);
	}
    }
    
    ev_PpmuPostConnect(FilteredChans, NumFilteredChans, St);
    CheckBusyBit(PERLY, pin_def);
}

void EVe_DCTest::
MakePpmuMeasurementSerial(EV_Pgid pin_def, int NumofTch, evTestCh *TchArray, float Del, ev_RTLS_on_off St){

    int ii, dummy_rng = 0;
    boolean meas_flag = TRUE;
    float RetVal = 0.0;
    
    // PPMU preconnect
    if ((St == RSEQ) || (St == RSEQ_SWAP) || (St == RSEQ_SWAP_FROM)) {
	eve_disconnect (pin_def, MEAS_RELAY, 50e-6);
	eve_connect (pin_def, PPMU_RELAY,500e-6);
    }
    
    ev_delay(Del);

    for( ii = 0 ; ii < NumofTch; ii++){ 
	
	evTestCh PpmuTch = TchArray[ii];
	ev_dctest_setup_t ppmu_setup;
	ev_conf.GetDCTestSetup (PpmuTch, ppmu_setup);       
	
	if(! cxt -> used_dc_ref_tch [PpmuTch]) {// CONNECT for DCRef is done in the Connect ETIC
	    if (St == RSEQ_SWAP_FROM) {
		evWrite (PERLY, PpmuTch, EVr_DUT_RELAY_OFF | EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    else if (St == RSEQ_SWAP) {
		evWrite (PERLY, PpmuTch, EVr_MEAS_RELAY_ON | EVr_DUT_RELAY_OFF);
		ev_delay (250e-6);
	    }
	    else if (St == RSEQ) {
		evWrite (PERLY, PpmuTch, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	}
	
	// First do auto-range determination for channels so designated
	if (ppmu_setup.force_range == TR_AUTO_RANGE) {
	    evWrite(PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE | EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
	    
	    if (tr_sp->hwp_to_hw) {
	    	if (ev_PpmuMakeMeasurement (PpmuTch, Averages))
		    return;
	    }
	    
	    RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, PpmuTch, RetVal, dummy_rng) : EVe_simulated_user_result;
	    int RangeIndex = 0;
	    for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
		if (RetVal < ev_IRangeVals[RangeIndex])
		    break; // Find the current range based on the measured value
	    
	    evWrite (PPMUCR, PpmuTch, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
	}
	
	if (tr_sp->hwp_to_hw) {
	    if (ev_PpmuMakeMeasurement (PpmuTch, Averages))
	    	return;
	}
	
	RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, PpmuTch, RetVal, dummy_rng) : EVe_simulated_user_result;
	MeasVal[PpmuTch] = RetVal;            // Initialize MeasVal with the first measurement for this pin
	ResultAttr[PpmuTch] = TRUE;           // default to PASS		
	
	TR_DEBUG2 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() SERIAL - PPMU Pins: tester_channel= %d, the measured value = %f",
		   (int)PpmuTch, MeasVal[PpmuTch]);
	
	if(! cxt -> used_dc_ref_tch [PpmuTch]){ // DISCONNECT for DCRef is done in the Connect ETIC
	    if (St == RSEQ_SWAP_FROM) {
		evWrite (PERLY, PpmuTch, EVr_MEAS_RELAY_OFF | EVr_DUT_RELAY_ON);
		ev_delay (250e-6);
	    }
	    else if (St == RSEQ_SWAP) {
		evWrite (PERLY, PpmuTch, EVr_DUT_RELAY_ON | EVr_MEAS_RELAY_OFF);
		ev_delay (250e-6);
	    }
	    else if (St == RSEQ) {
		evWrite (PERLY, PpmuTch, EVr_MEAS_RELAY_OFF);
		ev_delay (250e-6);
	    }
	}
    } // end of Pin Loop
}

void EVe_DCTest::
Execute()
{
  MAX_AVERAGE(Averages);
  if (Action == VALIDATE) {

      Region_Timer rt( "EVe_DCTest::Execute -- VALIDATE", __FILE__, __LINE__, this);

      struct CompositeDCSetupStruct {
          int               first_pin;
          int               spacer;
          ev_dctest_setup_t dctest;
          ev_dcref_setup_t  dcref;
      };

      const int InitialNumSetups  = 20;
      int BlockSize               = sizeof(CompositeDCSetupStruct)/sizeof(int);
      if (BlockSize % 2) BlockSize++; // ensure that it's an even number of ints in size for alignment

      VIntArray   setup_arr(-1, BlockSize*InitialNumSetups, BlockSize*InitialNumSetups);
      
      int first_setup=0, cur_setup=0, setup_iter=0;
      CompositeDCSetupStruct *cur_ptr = NULL, *iter_ptr = NULL;

      TCSetupReqDone = FALSE;

      evTestCh Channel = -1;
      int Pin = -1;

      TPAPinIterator PinLoop(PinDef);
      while((Pin = PinLoop.Next()) != TR_NULL_PIN) {
          TPASinglePinIterator SLoop(Pin);
          while((Channel = SLoop.Next()) != TR_NULL_PIN) {	    

              cur_ptr  =  (CompositeDCSetupStruct *) &setup_arr[cur_setup];
              ev_conf.GetDCTestSetup (Channel, cur_ptr->dctest);
              ev_conf.GetDCRefSetup  (Channel, cur_ptr->dcref);

              // compare the retrieved setup with all previous setups
              for (setup_iter=first_setup; setup_iter != cur_setup; setup_iter+=BlockSize) {
                  iter_ptr =  (CompositeDCSetupStruct *) &setup_arr[setup_iter];
                  // compare the fields in order of priority, exit on first fail
                  if ((iter_ptr->dctest.force_unit    == cur_ptr->dctest.force_unit) &&
                      (iter_ptr->dctest.measure_unit  == cur_ptr->dctest.measure_unit) &&
                      (iter_ptr->dctest.force_value   == cur_ptr->dctest.force_value) &&
                      (iter_ptr->dctest.low_limit     == cur_ptr->dctest.low_limit) &&
                      (iter_ptr->dctest.high_limit    == cur_ptr->dctest.high_limit) &&
                      (iter_ptr->dctest.force_range   == cur_ptr->dctest.force_range) &&
                      (iter_ptr->dctest.measure_range == cur_ptr->dctest.measure_range) &&
                      (iter_ptr->dctest.low_clamp     == cur_ptr->dctest.low_clamp) &&
                      (iter_ptr->dctest.high_clamp    == cur_ptr->dctest.high_clamp) &&
                      (iter_ptr->dcref.force_unit     == cur_ptr->dcref.force_unit) &&
                      (iter_ptr->dcref.force_range    == cur_ptr->dcref.force_range))
                      break;
	      }          

              // if the setup doesn't match, initialize this pin with the channel and allocate a new SetupClass
	         if (setup_iter == cur_setup) {
		   if (cur_ptr->first_pin < 0) cur_ptr->first_pin = Pin;
                   cur_setup += BlockSize;
 	      }
	  }
      }
 
      // loop through the defined setups, if the pgid is initialized, send the data
      setup_iter = first_setup; 
      while (((setup_iter == first_setup) || (setup_iter < cur_setup))  && (!ev_tpa_pause_flag)) {

          iter_ptr =  (CompositeDCSetupStruct *) &setup_arr[setup_iter];
          while (TCSetupWaiting);
          Data.Send ((void*) iter_ptr, sizeof (CompositeDCSetupStruct));
          TCSetupWaiting = TRUE;
          int Done = Data.WaitTillReceived();
          while (TCSetupWaiting && Done);
          setup_iter += BlockSize;
      }

      // send complete flag to TriggerAfterHook
      TCSetupReqDone = TRUE;

  }
  else if (Action == IS_PMU) {
    Region_Timer rt( "EVe_DCTest::Execute -- IS_PMU", __FILE__, __LINE__, this);
    
    evTestCh Channel = 0;
    int Pin = 0;
    boolean use_ppmu = FALSE;
    
    // Generate PPMU and CPMU pgids by first looping on Pins and then on Tester Channels
    TPAPinIterator PinLoop(PinDef);
    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
	TPASinglePinIterator SLoop(Pin);
	while((Channel = SLoop.Next()) != TR_NULL_PIN){	    
	    if(Channel < MAX_TESTER_PINS){
		ev_dctest_setup_t setup;
		ev_conf.GetDCTestSetup (Channel, setup);
		
		if (setup.force_unit == EVr_VOLTAGE_UNIT){
		    use_ppmu = (within_ppmu_voltage_spec(FORCE_MODE, setup.force_value, setup.force_range, Channel) &&
				within_ppmu_current_spec(MEASURE_MODE, setup.measure_range, TR_NO_FLOAT, Channel) &&  // No current clamps for force voltage mode as of now
				within_ppmu_current_spec(MEASURE_MODE, setup.low_limit, setup.high_limit, Channel)); // FVMI	       
		}
		else if (setup.force_unit == EVr_CURRENT_UNIT){
		    use_ppmu = (within_ppmu_current_spec(FORCE_MODE, setup.force_value, setup.force_range, Channel) &&
				within_ppmu_voltage_spec(MEASURE_MODE, setup.measure_range, TR_NO_FLOAT, Channel) &&  	       
				within_ppmu_voltage_clamp_spec(MEASURE_MODE, setup.low_clamp, setup.high_clamp, Channel) &&  	       
				within_ppmu_voltage_spec(MEASURE_MODE, setup.low_limit, setup.high_limit, Channel));// FIMV	       
		}
	    }
	    
	    if (!use_ppmu)    break;
	}

	if (!use_ppmu)    break;
   }
    
    if(!use_ppmu)    Pmu_Used = TRUE;
  }
  else if (Action == TEST) {
    Region_Timer rt( "EVe_DCTest::Execute -- TEST", __FILE__, __LINE__, this);    
    
    int dummy_rng = 0, ii = 0;
    tr_float_t relay_delay;
    boolean meas_flag = TRUE; // meas_flag is normally TRUE, but is set to FALSE if a good PPMU measurement can't be made
    float delay_new = 0;
    
    evTestCh Channel = 0;
    int Pin = 0, NumPpmuTch = 0, NumCpmuTch = 0, NumVIRefTch = 0;
    evTestCh PpmuTch_Arr[MAX_TESTER_PINS_ARRAYSIZE]; // Array to hold the ppmu tester channels
    evTestCh CpmuTch_Arr[EV_MAX_POSSIBLE_TESTER_PINS]; // Array to hold the cpmu tester channels Digital + SSync External Clk  
    evTestCh RefVITch_Arr[MAX_DPS_ARRAYSIZE]; // Array to hold the OVI/VX16/HCOVI tester channels to used as DCRef pins
    ev_SiteNumber SiteIndex[MAX_TESTER_PINS_ARRAYSIZE];// Array to hold site information for the tester channels

    // Generate CPMU and PPMU tester channel array by first looping on Pins and then on Tester Channels
    TPAPinIterator PinLoop(PinDef);
    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
	TPASinglePinIterator SLoop(Pin);
	while((Channel = SLoop.Next()) != TR_NULL_PIN){	    
	    boolean use_ppmu = FALSE;
	    if(Channel < EV_MAX_POSSIBLE_TESTER_PINS){
		ev_dctest_setup_t setup;
		
		ev_conf.GetDCTestSetup (Channel, setup);
		
		if (setup.force_unit == EVr_VOLTAGE_UNIT){
		    use_ppmu = (within_ppmu_voltage_spec(FORCE_MODE, setup.force_value, setup.force_range, Channel) &&
				within_ppmu_current_spec(MEASURE_MODE, setup.measure_range, TR_NO_FLOAT, Channel) &&  // No current clamps for force voltage mode as of now
				within_ppmu_current_spec(MEASURE_MODE, setup.low_limit, setup.high_limit, Channel)); // FVMI	       
		}
		else if (setup.force_unit == EVr_CURRENT_UNIT){
		    use_ppmu = (within_ppmu_current_spec(FORCE_MODE, setup.force_value, setup.force_range, Channel) &&
				within_ppmu_voltage_spec(MEASURE_MODE, setup.measure_range, TR_NO_FLOAT, Channel) &&  	       
				within_ppmu_voltage_clamp_spec(MEASURE_MODE, setup.low_clamp, setup.high_clamp, Channel) &&  	       
				within_ppmu_voltage_spec(MEASURE_MODE, setup.low_limit, setup.high_limit, Channel));  // FIMV
		}
	    
		if ((use_ppmu)&& (Channel < MAX_TESTER_PINS)){
		    PpmuTch_Arr[NumPpmuTch++] = Channel;
		    SiteIndex[Channel] = SLoop.GetSite();
		}
		else{
		    CpmuTch_Arr[NumCpmuTch++] = Channel;
		    SiteIndex[Channel] = SLoop.GetSite();
		}
	    }
	    else{ // Reference Pin setup
		RefVITch_Arr[NumVIRefTch++] = Channel;
		SiteIndex[Channel] = SLoop.GetSite();
	    }
	}
    }
    /*************************BEGIN PPMU***********************/
    if(NumPpmuTch > 0){
    
	for( ii = 0 ; ii < NumPpmuTch; ii++){ // Setup PPMU channels
	    evTestCh PpmuTch = PpmuTch_Arr[ii];
	    ev_dctest_setup_t ppmu_setup;
	    ev_conf.GetDCTestSetup (PpmuTch, ppmu_setup);
	    relay_delay = 500e-6;
	    boolean HiZ_Enabled = FALSE;
	    
	    RTTS_TRACE8(EV_DC_TEST,"EVe_DCTest::Execute-PPMU(%d, %g, %g, %g, %g, %g, 0x%08X, %g)",
			(int) PpmuTch, (float)ppmu_setup.force_value, ppmu_setup.force_range, 
			(int)ppmu_setup.force_unit, ppmu_setup.low_clamp, ppmu_setup.high_clamp, State, Delay);
	    
	    if(ppmu_setup.force_unit == EVr_CURRENT_UNIT){ 	    

		int hiZ_val = evRead (PPMUCR, PpmuTch, hiZ_val);
			
		if(ppmu_setup.force_value != ev_multi_float(0.0)){ 
		    if((!(hiZ_val & EVr_PPMU_MASK)) && !(cxt -> used_dc_ref_tch [PpmuTch])){//PPMU in HiZ mode and it is not a DCRef pin ( HiZ mode not allowed on DCRef pins)
			evReg.Write (PERLY, PpmuTch, EVr_PPMU_RELAY_OFF);
			evReg.Write (PPMUCR, PpmuTch, ev_IRangeBits[0]); // Lowest Current Range
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VFORCE_MODE); //  and force voltage mode 
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_ENABLE);// now gate on PPMU
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IFORCE_MODE);// force current 
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VMEAS_MODE);// force current 
			evReg.Write (PEPPMUFI, PpmuTch, 0);// force 0A
		    }
		    else{// not HiZ
			evReg.Write (PPMUCR,PpmuTch, EVr_PPMU_IFORCE_MODE);// force current 	       
			evReg.Write (PPMUCR,PpmuTch, EVr_PPMU_VMEAS_MODE);// force current 	       
		    }
		}
		else{// FI = 0A  --   HiZ mod
		    evReg.Write (PPMUCR, PpmuTch, ev_IRangeBits[0]);// Lowest Current Range
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VFORCE_MODE);// and force  voltage mode
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VMEAS_MODE);// VoltMeas mode
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_DISABLE);//gate off PPMU
		    HiZ_Enabled = TRUE;
		    
		    int meas_val = evRead (PERLY, PpmuTch, meas_val);
		    if ((meas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK){
			evReg.Write (PERLY, PpmuTch, EVr_MEAS_RELAY_ON | EVr_PPMU_RELAY_ON);
		    }
		    else if ((meas_val & EVr_MEAS_RELAY_MASK) == 0){
			evReg.Write (PERLY, PpmuTch, EVr_MEAS_RELAY_ON);
		    }
		}
		    
		if (DisableVoltageClampFixes == false) {
		    evWrite (PPMUCR, PpmuTch, 0xC0); 
		}
		else {
		    if(F_SPECIFIED (ppmu_setup.low_clamp) || F_SPECIFIED (ppmu_setup.high_clamp))
			evWrite (PPMUCR, PpmuTch, 0xC0); 
		}

		if(F_SPECIFIED (ppmu_setup.low_clamp))
		    evWrite(PEPPCL, PpmuTch, ppmu_setup.low_clamp, dummy_rng);
		if(F_SPECIFIED (ppmu_setup.high_clamp))
		    evWrite(PEPPCH, PpmuTch, ppmu_setup.high_clamp, dummy_rng);
		    
		if(ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECFX){
		    if (ppmu_setup.force_range == TR_AUTO_RANGE)
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
		    else if (F_SPECIFIED (ppmu_setup.force_range)) {                   // Set the PECVX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (ppmu_setup.force_range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evReg.Write (PPMUCR, PpmuTch, ev_FIRangeBits[RangeIndex]);
		    }
		}

		if(ev_conf.GetFXBoardChanMap(PpmuTch) == EVb_PECFXHV) {
		    if (ppmu_setup.force_range == TR_AUTO_RANGE)
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
		    else if (F_SPECIFIED (ppmu_setup.force_range)) {                   // Set the PECVX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (ppmu_setup.force_range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evReg.Write (PPMUCR, PpmuTch, ev_PECHV_FIRangeBits[RangeIndex]);
		    }
		}
		
		if((ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECFX2)){
		    if (ppmu_setup.force_range == TR_AUTO_RANGE)
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
		    else if (F_SPECIFIED (ppmu_setup.force_range)) {                   // Set the PECVX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (ppmu_setup.force_range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evReg.Write (PPMUCR, PpmuTch, ev_PECHS_FIRangeBits[RangeIndex]);
		    }
		}
		    
		if ( ppmu_setup.force_value != ev_multi_float(TR_NO_FLOAT))
		    evWrite (PEPPMUFI, PpmuTch, ppmu_setup.force_value, dummy_rng);
		
		if(!HiZ_Enabled) { // If the ppmu is not in HiZ , Gate ON the PPMU
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_ENABLE);
		}

		if (relay_delay < 500e-6)
		    relay_delay = 500e-6;
	    }
	    else if(ppmu_setup.force_unit == EVr_VOLTAGE_UNIT){    
		
		evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VFORCE_MODE);  // force voltage 
		evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE);   // and measure current mode
		
		evWrite (PPMUCR, PpmuTch, 0x80); 
		evReg.Write(PEPPCH, PpmuTch, EVr_PPMU_CLAMP_HI);      // Set the PPMU clamps to highest value
		evReg.Write(PEPPCL, PpmuTch, EVr_PPMU_CLAMP_LO);      // Set the PPMU clamps to lowest value
		
		if (ppmu_setup.force_value != ev_multi_float(TR_NO_FLOAT))
		    evWrite (PEPPMUFV, PpmuTch, ppmu_setup.force_value, dummy_rng);
		
		int32 hiZ_val = evReadDigital (PPMUCR, PpmuTch, hiZ_val);
		if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
		    evReg.Write (PERLY, PpmuTch, EVr_PPMU_RELAY_OFF);
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_ENABLE);
		}
		
		if (relay_delay < 200e-6)
		    relay_delay = 200e-6;
	    }
	    
	    tr_float_t meas_range = ppmu_setup.measure_range;
	    
	    if (ppmu_setup.measure_unit == EVr_CURRENT_UNIT) {	    
		if(F_SPECIFIED(meas_range) && (meas_range != TR_AUTO_RANGE)) { // Set the PPMU I range based on the use's value
		    float i_range = FLOAT_ABSOLUTE(meas_range);
		    
		    int RangeIndex = 0;
		    if(ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECFX){
		    for ( RangeIndex = 0; RangeIndex <= ev_MaxIRangeIndex; RangeIndex++)
			if (i_range <= ev_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
			    break;                                         // that is greater that the users specified range		    
		    evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE); // Set current range to newly found range
		    evReg.Write (PPMUCR, PpmuTch, ev_IRangeBits[RangeIndex]); // Set current range to newly found range
		}

		    if(ev_conf.GetFXBoardChanMap(PpmuTch) == EVb_PECFXHV){
			for ( RangeIndex = 0; RangeIndex <= ev_PECHV_MaxIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
				break;                                         // that is greater that the users specified range		    
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE); // Set current range to newly found range
			evReg.Write (PPMUCR, PpmuTch, ev_PECHV_IRangeBits[RangeIndex]); // Set current range to newly found range
		    }

		    if((ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap (PpmuTch) == EVb_PECFX2)){
			for ( RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
				break;                                         // that is greater that the users specified range		    
			evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE); // Set current range to newly found range
			evReg.Write (PPMUCR, PpmuTch, ev_PECHS_IRangeBits[RangeIndex]); // Set current range to newly found range
		    }		    

		}
		else{  // no user specified measure range, set to highest range
		    evReg.Write(PPMUCR, PpmuTch, EVr_PPMU_IMEAS_MODE);
		    evReg.Write(PPMUCR, PpmuTch, EVr_PPMU_25MA_RANGE);
		}
	    } 
	    else if(ppmu_setup.measure_unit == EVr_VOLTAGE_UNIT){		
		
		evReg.Write (PPMUCR, PpmuTch, EVr_PPMU_VMEAS_MODE); // set voltage measure mode	   
	    }
	    
	    MeasResource[PpmuTch] = 1; //Using PPMU

	    TR_DEBUG8 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() - PPMU Pins: tester_channel= %d the setup is: \nforce_value = %f, force_range = %f, measurement_range = %f, \nlow_clamp = %f, high_clamp = %f, low_limit = %f, and high_limit = %f",
		       (int)PpmuTch, ppmu_setup.force_value, ppmu_setup.force_range, ppmu_setup.measure_range, ppmu_setup.low_clamp, ppmu_setup.high_clamp, 
		       ppmu_setup.low_limit, ppmu_setup.high_limit);
	}//for(int i = 0 ; i < NumPpmuTch; i++) SetUp PPMU Channels	
	    
	if (relay_delay > 0.0)
	    ev_delay (relay_delay);      
	
	if(F_SPECIFIED(Delay))
	    delay_new = Delay;
	else
	    delay_new = EV_PPMU_MEASURE_DELAY;

	if(MeasMethod == SERIAL){
	    MakePpmuMeasurementSerial(PinDef, NumPpmuTch, PpmuTch_Arr, delay_new, State);
	}
	else{
	    MakePpmuMeasurementNormal(PinDef, NumPpmuTch, PpmuTch_Arr, delay_new, State);
	}
	
	// Compare each measured value to the user's supplied limits and store the test Pass/Fail result
	if (meas_flag) {
	    
	    for( ii = 0 ; ii < NumPpmuTch; ii++){ 
		evTestCh PpmuTch = PpmuTch_Arr[ii];
		
		ev_dctest_setup_t setup;
		ev_conf.GetDCTestSetup (PpmuTch, setup);
		
		tr_float_t low_limit = setup.low_limit;
		tr_float_t high_limit = setup.high_limit;
		
		if (F_SPECIFIED(low_limit)){
		    if (MeasVal[PpmuTch] < low_limit) {
			ResultAttr[PpmuTch] = FALSE;
			Result[SiteIndex[PpmuTch]] = FALSE;
		    }
		}
		if (F_SPECIFIED(high_limit)) {
		    if (MeasVal[PpmuTch] > high_limit) {
			ResultAttr[PpmuTch] = FALSE;
			Result[SiteIndex[PpmuTch]] = FALSE;
		    }
		}
	    }
	}
	else {  // Could not make a good measurement... fail all pins and sites
	    for( ii = 0 ; ii < NumPpmuTch; ii++){ 
		evTestCh PpmuTch = PpmuTch_Arr[ii];
		MeasVal[PpmuTch] = TR_NO_FLOAT;
		ResultAttr[PpmuTch] = FALSE;
 		Result[SiteIndex[PpmuTch]] = FALSE;
	    }
	}
	
	// Power down and disconnect all PPMU and Meas relays
	bool need_delay = false;
	for( ii = 0 ; ii < NumPpmuTch; ii++){ 
	    evTestCh PpmuTch = PpmuTch_Arr[ii];
	    if(! cxt -> used_dc_ref_tch [PpmuTch]){ // Donot disturb setup for DCRef
		evReg.Write (PERLY, PpmuTch, EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF);
		evReg.Write (PPMUCR,  PpmuTch, EVr_PPMU_DISABLE); 
		evReg.Write (PPMUCR, PpmuTch, ev_IRangeBits[0]); // Lowest Current Range 
		need_delay = true;
	    }
	}
 	if (need_delay == true)
 	    ev_delay (250e-6);


	RTTS_TRACE0(EV_DC_TEST,"EVe_DCTest::Execute-PPMU complete");
    }
    /*************************END PPMU***********************/

    /*************************BEGIN CPMU*********************/
    
    if(NumCpmuTch > 0){
	
	boolean DidConnect = FALSE;
	tr_float_t new_frange = TR_NO_FLOAT;
	
	const int InitialNumSetups  = 5;
	int BlockSize               = sizeof(DCTestSetupStruct)/sizeof(int);
	if (BlockSize % 2) BlockSize++; /* ensure that its an even number of ints in size for alignment */
	
	VIntArray   setup_arr( 0, BlockSize*InitialNumSetups, BlockSize*InitialNumSetups);
	
	int cur_setup=0, setup_iter=0, first_chan = 0;
	DCTestSetupStruct *cur_ptr = NULL, *iter_ptr = NULL;
	
	for (ii = 0; ii < NumCpmuTch; ii++){
	    evTestCh CpmuTch = CpmuTch_Arr[ii];
	    cur_ptr  =  (DCTestSetupStruct *) &setup_arr[cur_setup];
	    ev_conf.GetDCTestSetup (CpmuTch, cur_ptr->dctest);
	    
	    // compare the retrieved setup with all previous setups
	    for (setup_iter = 0; setup_iter != cur_setup; setup_iter += BlockSize) {
		iter_ptr =  (DCTestSetupStruct *) &setup_arr[setup_iter];
		// compare the fields in order of priority, exit on match
		if ((iter_ptr->dctest.force_unit    == cur_ptr->dctest.force_unit) &&
		    (iter_ptr->dctest.measure_unit  == cur_ptr->dctest.measure_unit) &&
		    (iter_ptr->dctest.force_value   == cur_ptr->dctest.force_value) &&
		    (iter_ptr->dctest.low_limit     == cur_ptr->dctest.low_limit) &&
		    (iter_ptr->dctest.high_limit    == cur_ptr->dctest.high_limit) &&
		    (iter_ptr->dctest.force_range   == cur_ptr->dctest.force_range) &&
		    (iter_ptr->dctest.measure_range == cur_ptr->dctest.measure_range) &&
		    (iter_ptr->dctest.low_clamp     == cur_ptr->dctest.low_clamp) &&
		    (iter_ptr->dctest.high_clamp    == cur_ptr->dctest.high_clamp)){		    
		    break;
		}
	    }
	    
	    if(iter_ptr == NULL) // First time around the iter_ptr is NULL so catche the first tester channel
		first_chan = CpmuTch; 
	    else{
		if(iter_ptr->num_channel == 0)
		    iter_ptr->Chan_Arr[iter_ptr->num_channel++] = first_chan;
		iter_ptr->Chan_Arr[iter_ptr->num_channel++] = CpmuTch;
	    }
	    
	    // If only single tester channel is present then the iter_ptr is 
	    // is still NULL and there is no way to get the tester channel
	    // information stuffed in the struct. So create iter_ptr and
	    // stuff the information in the struct.
	    if(NumCpmuTch == 1){
		iter_ptr =  (DCTestSetupStruct *) &setup_arr[setup_iter];
		iter_ptr->Chan_Arr[iter_ptr->num_channel++] = first_chan;
	    }
	    
	    // If the setup doesn't match, create a new block for the setup.
	    if (setup_iter == cur_setup) {
		cur_setup += BlockSize;
	    }
	}

	//Connect
	for (ii = 0; ii < NumCpmuTch; ii++){
	    evTestCh CpmuTch = CpmuTch_Arr[ii];
	    evWrite (PERLY, CpmuTch, EVr_MEAS_RELAY_OFF);
	}	

	// Make the setup_iter to point to the first block
	// of setups and then loop through the defined setups
	setup_iter = 0; 
	while (setup_iter != cur_setup) {
	    
	    iter_ptr =  (DCTestSetupStruct *) &setup_arr[setup_iter];
	    
	    for(int jj = 0; jj< iter_ptr->num_channel; jj++){
		evTestCh CpmuTch = iter_ptr->Chan_Arr[jj];
		if(CpmuTch < MAX_TESTER_PINS)
		    evReg.Write(PERLY, CpmuTch, EVr_CAL_RELAY_ON); //Connect pin to DPMTX
	    }
	    
	    RTTS_TRACE7(EV_DC_TEST,"EVe_DCTest::Execute-CPMU(force_value = %g, %g, %g, %g, %g, 0x%08X, %g)",
			(float)iter_ptr->dctest.force_value, iter_ptr->dctest.force_range, 
			(int)iter_ptr->dctest.force_unit, iter_ptr->dctest.low_clamp, iter_ptr->dctest.high_clamp, State, Delay);
	    
	    tr_float_t delay = EVr_DELAY_VALUE(Delay, EVr_PMU_POWER_STATE_DELAY);
	    if (delay < EVr_PMU_POWER_STATE_DELAY)
		delay = EVr_PMU_POWER_STATE_DELAY;
	    if (F_SPECIFIED(delay))
		ev_conf.SetPmuDelay( 0 , delay);	    
	    
	    evTestCh cpmu_list[MAX_CPMU];
	    unsigned short chan_num = 0;
	    
	    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);

	    if (F_SPECIFIED(iter_ptr->dctest.force_range))
		new_frange = iter_ptr->dctest.force_range;
	    else
		new_frange = iter_ptr->dctest.force_value;
	    
	    if (F_SPECIFIED(iter_ptr->dctest.force_value)) {
		ev_VISettings vis1;
		if(iter_ptr->dctest.force_unit == EVr_VOLTAGE_UNIT){
		    vis1.ForceMode = ev_VISettings::VOLTAGE;
		    vis1.ForceValue = iter_ptr->dctest.force_value;
		    vis1.ForceRange = F_SPECIFIED (new_frange) ? new_frange : 7.999;
		    if(F_SPECIFIED(iter_ptr->dctest.low_clamp))
			vis1.ClampMin = iter_ptr->dctest.low_clamp;
		    if(F_SPECIFIED(iter_ptr->dctest.high_clamp))
			vis1.ClampMax = iter_ptr->dctest.high_clamp;
		    vis1.Bandwidth = ev_VISettings::LOW_BANDWIDTH;
		    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis1, NULL, FALSE);
		}
		else if(iter_ptr->dctest.force_unit == EVr_CURRENT_UNIT){
		    vis1.ForceMode = ev_VISettings::CURRENT;
		    vis1.ForceValue = iter_ptr->dctest.force_value;
		    vis1.ForceRange = F_SPECIFIED (new_frange) ? new_frange : 200e-6;
		    if(F_SPECIFIED(iter_ptr->dctest.low_clamp))
			vis1.ClampMin = iter_ptr->dctest.low_clamp;
		    if(F_SPECIFIED(iter_ptr->dctest.high_clamp))
			vis1.ClampMax = iter_ptr->dctest.high_clamp;
		    vis1.Bandwidth = ev_VISettings::LOW_BANDWIDTH;
		    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis1, NULL, FALSE);
		}
	    }	    

	    evTestCh      Tch_Cage1[MAX_TESTER_PINS_ARRAYSIZE], Tch_Cage2[MAX_TESTER_PINS_ARRAYSIZE], Tch_Cage3[MAX_TESTER_PINS_ARRAYSIZE], Tch_Cage4[MAX_TESTER_PINS_ARRAYSIZE]; //one pin at a time
	    ev_SiteNumber Site_Cage1[MAX_TESTER_PINS_ARRAYSIZE], Site_Cage2[MAX_TESTER_PINS_ARRAYSIZE], Site_Cage3[MAX_TESTER_PINS_ARRAYSIZE], Site_Cage4[MAX_TESTER_PINS_ARRAYSIZE];
	    unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;
	    
	    //get channel list and site list for each cage - 4 cages
	    eve_GetChanSiteLists(PinDef, Tch_Cage1, Site_Cage1, &chan_num1, Tch_Cage2, Site_Cage2, &chan_num2, Tch_Cage3, Site_Cage3, &chan_num3, Tch_Cage4, Site_Cage4, &chan_num4);
	    
	    //Make 4 measurements max for each RPC
	    float          res[MAX_CPMU];
	    evTestCh       vi_chan_list[MAX_CPMU];
	    evTestCh       test_chan_list[MAX_CPMU];
	    ev_SiteNumber  site_list[MAX_CPMU];
	    unsigned short ch_num = 0;
	    ev_VISettings  meas;

            if(chan_num)
            {           
                //connect all CPMUs to analog bus
                ev_VISettings abus;
                abus.AbusMode = ev_VISettings::ABUS_ON;
                ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
                ev_delay (1.0e-3); 
            }

	    for(int i1=0, i2=0, i3=0, i4=0; i1<chan_num1||i2<chan_num2||i3<chan_num3||i4<chan_num4; ){
		ch_num = 0;
		if(i1 < chan_num1)  {
		    evWrite (PECAL, Tch_Cage1[i1], EVr_PMU_RELAY_ON);
		    ev_PmuPreConnect(Tch_Cage1[i1], State, OVI1);  // perform any pre-measurement relay sequencing     
		    vi_chan_list[ch_num] = OVI1;
		    test_chan_list[ch_num] = Tch_Cage1[i1];
		    site_list[ch_num] = Site_Cage1[i1];
		    ch_num++;
		    i1++;
		}
		if(i2 < chan_num2) {
		    evWrite (PECAL, Tch_Cage2[i2], EVr_PMU_RELAY_ON);
		    ev_PmuPreConnect(Tch_Cage2[i2], State, OVI65);  // perform any pre-measurement relay sequencing
		    vi_chan_list[ch_num] = OVI65;
		    test_chan_list[ch_num] = Tch_Cage2[i2];
		    site_list[ch_num] = Site_Cage2[i2];
		    ch_num++;
		    i2++;
		}
		if(i3 < chan_num3) {
		    evWrite (PECAL, Tch_Cage3[i3], EVr_PMU_RELAY_ON);
		    ev_PmuPreConnect(Tch_Cage3[i3], State, OVI129);  // perform any pre-measurement relay sequencing
		    vi_chan_list[ch_num] = OVI129;
		    test_chan_list[ch_num] = Tch_Cage3[i3];
		    site_list[ch_num] = Site_Cage3[i3];
		    ch_num++;
		    i3++;
		}
		if(i4 < chan_num4) {
		    evWrite (PECAL, Tch_Cage4[i4], EVr_PMU_RELAY_ON);
		    ev_PmuPreConnect(Tch_Cage4[i4], State, OVI193); // perform any pre-measurement relay sequencing
		    vi_chan_list[ch_num] = OVI193;
		    test_chan_list[ch_num] = Tch_Cage4[i4];
		    site_list[ch_num] = Site_Cage4[i4]; 
		    ch_num++;
		    i4++;
		}


		if (F_SPECIFIED (Delay))
		    meas.MeasDelay = Delay + EV_CPMU_MEASURE_DELAY;
		else
	    	    meas.MeasDelay = EV_CPMU_MEASURE_DELAY;    
		    
		meas.MeasRange = iter_ptr->dctest.measure_range;
                
		if (iter_ptr->dctest.measure_unit == EVr_CURRENT_UNIT) {
		    meas.MeasMode = ev_VISettings::CURRENT;
		}
		else if(iter_ptr->dctest.measure_unit == EVr_VOLTAGE_UNIT){  
		    meas.MeasMode = ev_VISettings::VOLTAGE;
		}

		ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
		meas.Init();
		
		for(int kk = 0; kk < ch_num; kk++) {
		    MeasVal[test_chan_list[kk]] = (tr_sp->hwp_to_hw) ? res[kk] : EVe_simulated_user_result;
		    MeasResource[test_chan_list[kk]] = 2; //Using CPMU	      
		    // perform any post-measurement relay sequencing
		    ev_PmuPostConnect(test_chan_list[kk], State, vi_chan_list[kk]);

		    TR_DEBUG8 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() - CPMU Pins: tester_channel= %d the setup is: \nforce_value = %f, force_range = %f, measurement_range = %f, \nlow_clamp = %f, high_clamp = %f, low_limit = %f, and high_limit = %f",
			       (int)test_chan_list[kk],iter_ptr->dctest.force_value,iter_ptr->dctest.force_range,iter_ptr->dctest.measure_range,iter_ptr->dctest.low_clamp,iter_ptr->dctest.high_clamp, 
			       iter_ptr->dctest.low_limit,iter_ptr->dctest.high_limit);
		    
		    TR_DEBUG2 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() - CPMU Pins: tester_channel= %d, the measured value = %f",
			       (int)test_chan_list[kk], MeasVal[test_chan_list[kk]]);
		    
		    // perform limit checking and update boolean result return data
 		    ResultAttr[test_chan_list[kk]] = TRUE;             
		    
		    if (F_SPECIFIED(iter_ptr->dctest.low_limit))	{
			if (MeasVal[test_chan_list[kk]] < iter_ptr->dctest.low_limit) {
			    ResultAttr[test_chan_list[kk]] = FALSE;
			    Result[site_list[kk]] = FALSE;
			}
		    }
		    if (F_SPECIFIED(iter_ptr->dctest.high_limit)) {
			if (MeasVal[test_chan_list[kk]] > iter_ptr->dctest.high_limit) {
			    ResultAttr[test_chan_list[kk]] = FALSE;
			    Result[site_list[kk]] = FALSE;
			}
		    }
		}
	    }
	    setup_iter += BlockSize;
	}// while (setup_iter != cur_setup)

	RTTS_TRACE0(EV_DC_TEST,"EVe_DCTest::Execute-CPMU complete");
    }	
	/*************************END CPMU***********************/

        /*************************BEGIN VIREF***********************/
    if(NumVIRefTch > 0){
	
	
	for( ii = 0 ; ii < NumVIRefTch; ii++){ // Setup VIRef channels
	
	    evTestCh  vi_chan_list[1]; // one channel at a time

	    evTestCh VIRefTch = RefVITch_Arr[ii];
	    ev_dctest_setup_t VIRef_setup;
	    ev_conf.GetDCTestSetup (VIRefTch, VIRef_setup);
	    
	    tr_float_t new_frange = TR_NO_FLOAT;
	    float meas[1]; // measurement of one channel at a time
	    unsigned short chan_num = 0;
	    vi_chan_list[chan_num++] = VIRefTch;

	    ev_VISettings vis;
	    
	    if (F_SPECIFIED(VIRef_setup.force_range))
		new_frange = VIRef_setup.force_range;
	    else
		new_frange = VIRef_setup.force_value;

	    if (F_SPECIFIED(VIRef_setup.force_value)){
		if(VIRef_setup.force_unit == EVr_VOLTAGE_UNIT)
		    vis.ForceMode = ev_VISettings::VOLTAGE;
		else
		    vis.ForceMode = ev_VISettings::CURRENT;
		
		vis.ForceValue = VIRef_setup.force_value;
		vis.ForceRange = new_frange;

		if(F_SPECIFIED(VIRef_setup.high_clamp))
		   vis.ClampMax = VIRef_setup.high_clamp;
		if(F_SPECIFIED(VIRef_setup.low_clamp))
		   vis.ClampMin = VIRef_setup.low_clamp;

		vis.MeasRange = VIRef_setup.measure_range;

		if(VIRef_setup.measure_unit == EVr_VOLTAGE_UNIT)
		    vis.MeasMode  = ev_VISettings::VOLTAGE;
		if(VIRef_setup.measure_unit == EVr_CURRENT_UNIT)
		    vis.MeasMode  = ev_VISettings::CURRENT;
	    
		ev_vi_action_execute(vi_chan_list, chan_num, VI_SET_AND_MEASURE, &vis, meas);
		
		MeasVal[VIRefTch] = (tr_sp->hwp_to_hw) ? meas[0] : EVe_simulated_user_result;
		TR_DEBUG9 (EV_DC_TEST, BIT_0, 0, "\nEVe_DCTest::Execute() - VIRef Pins: tester_channel= %d the setup is: \nforce_value = %f, force_range = %f, measurement_range = %f, \nlow_clamp = %f, high_clamp = %f, low_limit = %f, \nhigh_limit = %f and measurement = %f",
			   (int)VIRefTch, VIRef_setup.force_value, VIRef_setup.force_range, VIRef_setup.measure_range, VIRef_setup.low_clamp, VIRef_setup.high_clamp, 
			   VIRef_setup.low_limit, VIRef_setup.high_limit, MeasVal[VIRefTch]);
	    }
	    
	    if(ev_VI_TM::ValidOVI(VIRefTch))
		MeasResource[VIRefTch] = 4;
	    else if(ev_VI_TM::ValidVI16(VIRefTch))
		MeasResource[VIRefTch] = 5;
	    else if(ev_VI_TM::ValidHCOVI(VIRefTch))
		MeasResource[VIRefTch] = 6;
	    else if(ev_VI_TM::ValidVI16B(VIRefTch))
		MeasResource[VIRefTch] = 7;
	}
	
	for( ii = 0 ; ii < NumVIRefTch; ii++){ // Setup VIRef channels
	    evTestCh VIRefTch = RefVITch_Arr[ii];
	    ev_dctest_setup_t VIRef_setup;
	    ev_conf.GetDCTestSetup (VIRefTch, VIRef_setup);
            ResultAttr[VIRefTch] = TRUE;
	    
	    tr_float_t low_limit = VIRef_setup.low_limit;
	    tr_float_t high_limit = VIRef_setup.high_limit;
	    
	    if (F_SPECIFIED(low_limit)){ // Check the measured value against the user defined limits
		if (MeasVal[VIRefTch] < low_limit) {
		    ResultAttr[VIRefTch] = FALSE;
		    Result[SiteIndex[VIRefTch]] = FALSE;
		}
	    }
	    if (F_SPECIFIED(high_limit)){
		if (MeasVal[VIRefTch] > high_limit) {
		    ResultAttr[VIRefTch] = FALSE;
		    Result[SiteIndex[VIRefTch]] = FALSE;
		}
	    }
	}
	
    }
    
    /*************************END VIREF***********************/


    TPADone = TRUE; // Signal TriggerAfterHook() to proceed

    // Send the set_up data to Ev_exec

    DCTest_Dlog_Pgid dlog_setup;

    while ((!TCSetupReqDone) && (!ev_tpa_pause_flag)) {
        if (TCSetupNum != -1) {
	    ev_dctest_setup_t dc_setup;
	    ev_conf.GetDCTestSetup (TCSetupNum, dc_setup);

	    dlog_setup.pgid = TCSetupNum;
	    dlog_setup.lo_lim = dc_setup.low_limit;
	    dlog_setup.hi_lim = dc_setup.high_limit;
	    dlog_setup.force_val = dc_setup.force_value;
	    dlog_setup.meas_unit = dc_setup.measure_unit;
	    dlog_setup.resource_used = MeasResource[TCSetupNum];

	    TCSetupNum = -1;  // reset tester channel number flag

	    Data.Send ((void *)&dlog_setup, sizeof(dlog_setup));

	    Data.WaitTillReceived();
	}
    }
  }
}

#endif

#if !defined(TPA)

#include <etic/EVe_Validate.hxx>
#include <etic/EVe_TestPinType.hxx>
//#include <tc_driver_comm.hxx>
#include <evIterator.hxx>

float get_irange(float i_range)
{
    int RangeIndex = 0;
    for ( RangeIndex = 0; RangeIndex < EV_VI_MAX_RANGE_INDEX; RangeIndex++)
	if (EVt_ABS(i_range) <= ev_VI_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
	    break;
    i_range =  ev_VI_IRangeVals[RangeIndex];
    
    return i_range;
}

boolean vi_meas_clamp_range_check(float i_range, float i_limit) 
{
    float vi_i_range = EVt_ABS (i_range);
    float vi_i_limit = EVt_ABS (i_limit);
    
    float hw_meas_range = get_irange(i_range);
    
    float hw_limit_range = get_irange(i_limit);
    
    if(hw_meas_range != hw_limit_range)
	return FALSE;

    return  TRUE;
}


void EVe_DCTest::
TriggerAfterHook() const
{
    if (Action == VALIDATE) {
        enum err_type_enum { ev_ERR_NO_ERROR, ev_ERR_MIXED_UNITS, ev_ERR_INVALID_SETUP, ev_ERR_INVALID_DCREF_SETUP, 
                             ev_ERR_DIFFERENT_FORCE_MODES, ev_NOT_DIGITAL_PIN_OR_VI_PIN, ev_ERR_UNDEFINED_PIN, ev_ERR_DPS1_IS_PS,
                             ev_DCREF_TEST_REQUIRES_PMU, ev_ERR_MIXED_DCREF_INSTRUMENTS, ev_ERR_INVALID_DCREF_ICLAMP_SETUP, 
			     ev_ERR_INVALID_DCREF_ICLAMP_DIFF_SETUP,ev_ERR_INVALID_DCREF_VCLAMP_SETUP};
        err_type_enum err_type = ev_ERR_NO_ERROR;
        EVe_DCTest *Ptr = (EVe_DCTest *)this;
        int sitenum = 0;
        boolean error_reported = FALSE;
        boolean fail_found = FALSE;
        boolean first_setup = TRUE;
        boolean use_ppmu   = FALSE;
        boolean is_dcref   = FALSE;
	float hw_meas_range = 0.0;			    
	float clamp_range = 0.0;

        struct CompositeDCSetupStruct {
            int               first_pin;
            int               is_vi_pin;
            ev_dctest_setup_t dctest;
            ev_dcref_setup_t  dcref;
        } comp_setup;

        while (!(Ptr->TCSetupReqDone)) {
            if (Ptr->TCSetupWaiting || first_setup) {
                while (!TCSetupWaiting);
                Ptr->Data.Receive ((void *)&comp_setup, sizeof (comp_setup));
                Ptr->TCSetupWaiting = FALSE;
                first_setup = FALSE;
	    }

	    evc_TesterResourceGroups groups;

	    EV_Pgid pgid = (EV_Pgid)comp_setup.first_pin;
 	    int Channel = pgid.GetTCNum();
	    
            if (!fail_found) {
                if (comp_setup.dctest.force_unit == EVr_VOLTAGE_UNIT) {

		    if(EV_CURTP -> HasPinAttr (comp_setup.first_pin, evAttr_PECHV) == TRUE)
			ev_ts->TesterHWConfig.tester_config.PpmuInFIMode = FALSE;
		    
                    if (comp_setup.dctest.measure_unit == EVr_CURRENT_UNIT) {
                        if (Ptr->GetTestType() == EVr_VOLTAGE_UNIT) { // test units previously set to voltage
                            err_type = ev_ERR_MIXED_UNITS;
                            fail_found = TRUE;
                        }
                        Ptr->SetTestType(EVr_CURRENT_UNIT);
			get_tester_resource_pins(groups, (EV_Pgid)comp_setup.first_pin, evOVI, evVI16, evVI16B, evHCOVI, ev_MaxResourceType);

			if(groups.GetMemberPins().Valid()){  // group contains AP pins
			    if (groups.GetNonMemberPins().Valid()) {  // group contains other pins too, error for mixed pins
				err_type = ev_ERR_UNDEFINED_PIN;
				fail_found = TRUE;
			    }
			}
			else if(groups.GetNonMemberPins().Valid()){ // standard Digital pins,
			    ev_RTLS_pin_type_flags pintype = (ev_RTLS_pin_type_flags) 0;
                            is_dcref = test_pin_type((EV_Pgid)comp_setup.first_pin, PT_DCREF, pintype, EV_EX_PASS);
                            
			    if (!is_dcref) { // if not DCREF, pick instrument based on value
				use_ppmu = (within_ppmu_V_spec(FORCE_MODE, comp_setup.dctest.force_value, comp_setup.dctest.force_range, Channel) &&
					    within_ppmu_I_spec(MEASURE_MODE, comp_setup.dctest.measure_range, TR_NO_FLOAT, Channel) &&  // No current clamps for force voltage mode as of now
					    within_ppmu_I_spec(MEASURE_MODE, comp_setup.dctest.low_limit, comp_setup.dctest.high_limit, Channel)); // FVMI   
			    }
                            else use_ppmu = TRUE; //Digital DCREF pins only allow selection of PPMU

			    if (use_ppmu) {
				if (fail_found || 
				    InvalidParameter((reg_names)EVp_PPMU_V,comp_setup.dctest.force_value,"ForceValue",(reg_names)EVp_PPMU_V,comp_setup.dctest.force_range,"ForceRange",0.0,comp_setup.first_pin,EVp_ABS_LESS_THAN,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PPMU_IR,comp_setup.dctest.measure_range,"MeasureRange",comp_setup.first_pin,"DCtest"))
				    fail_found = TRUE;
			    }
			    else {
				if (!fail_found) {
				    if (ev_ts -> DynamicConfig.GetDps1_Is_Ps () == TRUE) {
					err_type = ev_ERR_DPS1_IS_PS;
					fail_found = TRUE;
				    }
				}
			    
				if (fail_found || 
				    InvalidParameter((reg_names)EVp_PMU_V,comp_setup.dctest.force_value,"ForceValue",(reg_names)EVp_PMU_V,comp_setup.dctest.force_range,"ForceRange",0.0,comp_setup.first_pin,EVp_ABS_LESS_THAN,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_IR,comp_setup.dctest.measure_range,"MeasureRange",comp_setup.first_pin,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_IMIN,comp_setup.dctest.low_clamp,"LowClamp",comp_setup.first_pin,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_IMAX,comp_setup.dctest.high_clamp,"HighClamp",comp_setup.first_pin,"DCtest"))
				    fail_found = TRUE;
			    }
			    if (fail_found || 
				InvalidParameter((reg_names)EVp_FLT_VAL,comp_setup.dctest.low_limit,"LowLimit",comp_setup.first_pin,"DCtest") ||
				InvalidParameter((reg_names)EVp_FLT_VAL,comp_setup.dctest.high_limit,"HighLimit",comp_setup.first_pin,"DCtest"))
                                fail_found = TRUE;
			}
		    } 
		    else { err_type = ev_ERR_INVALID_SETUP;  fail_found = TRUE; } // generate an error for invalid measurement units
		}
                else if (comp_setup.dctest.force_unit == EVr_CURRENT_UNIT) {

		    if(EV_CURTP -> HasPinAttr (comp_setup.first_pin, evAttr_PECHV) == TRUE)
			ev_ts->TesterHWConfig.tester_config.PpmuInFIMode = TRUE;
		    
                    if (comp_setup.dctest.measure_unit == EVr_VOLTAGE_UNIT) {
                        if (Ptr->GetTestType() == EVr_CURRENT_UNIT) { // test units previously set to current
                            err_type = ev_ERR_MIXED_UNITS;
                            fail_found = TRUE;
                        }
                        Ptr->SetTestType(EVr_VOLTAGE_UNIT);
		
			get_tester_resource_pins(groups, (EV_Pgid)comp_setup.first_pin, evOVI, evVI16, evVI16B, evHCOVI, ev_MaxResourceType);
			
 			if(groups.GetMemberPins().Valid()){  // group contains AP pins
			    if (groups.GetNonMemberPins().Valid()) {  // group contains other pins too, error for mixed pins
				err_type = ev_ERR_UNDEFINED_PIN;
				fail_found = TRUE;
			    }
			}
			else if(groups.GetNonMemberPins().Valid()){ // standard Digital pins,
			    ev_RTLS_pin_type_flags pintype = (ev_RTLS_pin_type_flags) 0;
                            is_dcref = test_pin_type((EV_Pgid)comp_setup.first_pin, PT_DCREF, pintype, EV_EX_PASS);
                            
			    if (!is_dcref) { // if not DCREF, pick instrument based on value
				
				use_ppmu = (within_ppmu_I_spec(FORCE_MODE, comp_setup.dctest.force_value, comp_setup.dctest.force_range, Channel) &&
					    within_ppmu_V_spec(MEASURE_MODE, comp_setup.dctest.measure_range, TR_NO_FLOAT, Channel) &&           
					    within_ppmu_V_clamp_spec(MEASURE_MODE, comp_setup.dctest.low_clamp, comp_setup.dctest.high_clamp, Channel) &&           
					    within_ppmu_V_spec(MEASURE_MODE, comp_setup.dctest.low_limit, comp_setup.dctest.high_limit, Channel)); // FIMV  
			    }
                            else use_ppmu = TRUE; //Digital DCREF pins only allow selection of PPMU          

			    if (use_ppmu) {
				
				int32 ppmu_iforce_reg = PEPPMUFI;
				
				ppmu_iforce_reg = EVp_PPMU_IMAX;
				
				if (fail_found || 
				    InvalidParameter((reg_names)ppmu_iforce_reg,comp_setup.dctest.force_value,"ForceValue",(reg_names)ppmu_iforce_reg,comp_setup.dctest.force_range,"ForceRange",0.0,comp_setup.first_pin,EVp_ABS_LESS_THAN,"DCtest") ||
				    InvalidParameter((reg_names)get_ppmu_clamp_register(FALSE),comp_setup.dctest.low_clamp,"LowClamp",(reg_names)get_ppmu_clamp_register(TRUE),comp_setup.dctest.high_clamp,"HighClamp",EVr_PPMU_V_CLAMP_DIFF,comp_setup.first_pin,EVp_LESS_THAN,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PPMU_VR,comp_setup.dctest.measure_range,"MeasureRange",comp_setup.first_pin,"DCtest"))
				    fail_found = TRUE;
			    }
			    else {
				if (!fail_found) {
				    if (ev_ts -> DynamicConfig.GetDps1_Is_Ps () == TRUE) {
					err_type = ev_ERR_DPS1_IS_PS;
					fail_found = TRUE;
				    }
				}

				if (fail_found || 
				    InvalidParameter((reg_names)EVp_PMU_I,comp_setup.dctest.force_value,"ForceValue",(reg_names)EVp_PMU_I,comp_setup.dctest.force_range,"ForceRange",0.0,comp_setup.first_pin,EVp_ABS_LESS_THAN,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_VR,comp_setup.dctest.measure_range,"MeasureRange",comp_setup.first_pin,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_VMIN,comp_setup.dctest.low_clamp,"LowClamp",comp_setup.first_pin,"DCtest") ||
				    InvalidParameter((reg_names)EVp_PMU_VMAX,comp_setup.dctest.high_clamp,"HighClamp",comp_setup.first_pin,"DCtest"))
				    fail_found = TRUE;
			    }
			    if (fail_found || 
				InvalidParameter((reg_names)EVp_FLT_VAL,comp_setup.dctest.low_limit,"LowLimit",comp_setup.first_pin,"DCtest") ||
				InvalidParameter((reg_names)EVp_FLT_VAL,comp_setup.dctest.high_limit,"HighLimit",comp_setup.first_pin,"DCtest"))
                                fail_found = TRUE;
			}
		    }
                    else { err_type = ev_ERR_INVALID_SETUP; fail_found = TRUE; } // generate an error for invalid measurement units 
                }
                else { err_type = ev_ERR_INVALID_SETUP; fail_found = TRUE; } // generate an error for invalid force units 
            }
            // if checking a dc_ref pin, ensure that dc_ref and dc_test setups are compatible
            if (!fail_found) {
		
                ev_RTLS_pin_type_flags pin_type = (ev_RTLS_pin_type_flags) 0;
		
                // only check setup on valid DCREF pins
                if (test_pin_type((EV_Pgid)comp_setup.first_pin, PT_DCREF, pin_type, EV_EX_PASS)) {
		    
		    get_tester_resource_pins(groups, (EV_Pgid)comp_setup.first_pin, evOVI, evVI16, evVI16B, evHCOVI, ev_MaxResourceType);
		    boolean has_vi_pins = groups.GetMemberPins().Valid();
		    get_tester_resource_pins(groups,(EV_Pgid)comp_setup.first_pin,evDigitalPin,evHSPin,ev_MaxResourceType);
		    boolean has_digital_pins = groups.GetMemberPins().Valid();
   
                    if (groups.GetNonMemberPins().Valid()) { // check to make sure that the pin is a digital pin
		        get_tester_resource_pins(groups, (EV_Pgid)comp_setup.first_pin, evDigitalPin, evHSPin, evOVI, evVI16,evVI16B, evHCOVI, ev_MaxResourceType);
   			if(groups.GetNonMemberPins().Valid()){			
			    err_type = ev_NOT_DIGITAL_PIN_OR_VI_PIN;
			    fail_found = TRUE;
			}
                    }
    
                    if ( !fail_found && has_digital_pins && has_vi_pins) { // mixed dcref instruments not allowed
                        err_type = ev_ERR_MIXED_DCREF_INSTRUMENTS;
                        fail_found = TRUE;
                    }
                    if ( !fail_found && comp_setup.dcref.force_unit == EVr_INVALID_UNIT) { // dcref setup not defined - error
                        err_type = ev_ERR_INVALID_DCREF_SETUP;
                        fail_found = TRUE;
                    }
                    if ( !fail_found && comp_setup.dctest.force_unit != comp_setup.dcref.force_unit) { // dcref and dctest setups using different force mode
                        err_type = ev_ERR_DIFFERENT_FORCE_MODES;
                        fail_found = TRUE;
                    }
                    if ( !fail_found && !use_ppmu && !comp_setup.is_vi_pin) { // test setup is not valid for PPMU
                        err_type = ev_DCREF_TEST_REQUIRES_PMU;
                        fail_found = TRUE;
                    }

		    if(!fail_found && has_vi_pins) {
			if(comp_setup.dcref.force_unit == EVr_VOLTAGE_UNIT) {

			    hw_meas_range = get_irange (comp_setup.dctest.measure_range);
			    
			    float clamp_for_range = (EVt_ABS(comp_setup.dctest.low_clamp) > EVt_ABS(comp_setup.dctest.high_clamp)) ? EVt_ABS(comp_setup.dctest.low_clamp) : EVt_ABS(comp_setup.dctest.high_clamp);
			    clamp_range = get_irange (clamp_for_range);
			    
			    if(!vi_meas_clamp_range_check(hw_meas_range, clamp_range)) {
				err_type = ev_ERR_INVALID_DCREF_ICLAMP_SETUP;
				fail_found = TRUE;
			    }

			    if(!fail_found) {
				
				float min_iseparation = 0.04 * hw_meas_range;

				if((comp_setup.dctest.high_clamp - comp_setup.dctest.low_clamp) < min_iseparation) {
				    err_type = ev_ERR_INVALID_DCREF_ICLAMP_DIFF_SETUP;
				    fail_found = TRUE;
				}
			    }
			    
			}
			
			if(comp_setup.dcref.force_unit == EVr_CURRENT_UNIT) {
			    if(comp_setup.dctest.high_clamp - comp_setup.dctest.low_clamp < 0.25) {
				err_type = ev_ERR_INVALID_DCREF_VCLAMP_SETUP;
				fail_found = TRUE;
			    }
			}		
		    }
                }
            }
    
            // report any errors identified
            if (fail_found) {
    
                if ((err_type != ev_ERR_NO_ERROR) && (!error_reported)) {  // found invalid setup or mixed types, process error locally
    
                    char error_msg[512];
                    char pin_name[128];

                    int32 Channel = 0;

                    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
                    ev_SiteNumber site = Iter.Start(); 

                    ev_SiteInfo site_info(site);

	            evSinglePinIterator SLoop(comp_setup.first_pin,TRUE,&site_info);
	            Channel = SLoop.Next();	    

                    if (!ev_StuffPinNameFromChannel(pin_name, 128, sitenum, Channel)) { // retrieve pin name based on failing channel
                        err_type = ev_ERR_UNDEFINED_PIN;
                        fail_found = TRUE;
                        Ptr->SetSiteResult(FALSE);
                    }
		    else Ptr->SetSiteResult(FALSE,sitenum);

                    error_reported = TRUE;

                    switch (err_type) {
                        case ev_ERR_INVALID_SETUP: { sprintf(error_msg,"Invalid DC test setup (%s/%s) on pin %s\n   in pin_group %s.",
                                                             EV_NS(comp_setup.dctest.force_unit == EVr_CURRENT_UNIT ? "FI" : comp_setup.dctest.force_unit == EVr_VOLTAGE_UNIT ? "FV" : "F?"),
                                                             EV_NS(comp_setup.dctest.measure_unit == EVr_CURRENT_UNIT ? "MI" : comp_setup.dctest.measure_unit == EVr_VOLTAGE_UNIT ? "MV" : "M?"),
                                                             EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        case ev_ERR_DIFFERENT_FORCE_MODES: { 
                                                     sprintf(error_msg,"DCref setup force mode (%s) is different than \n   DCtest setup force mode (%s) \n   on pin %s in pin_group %s.",
                                                             EV_NS(comp_setup.dcref.force_unit == EVr_CURRENT_UNIT ? "FI" : comp_setup.dcref.force_unit == EVr_VOLTAGE_UNIT ? "FV" : "F?"),
                                                             EV_NS(comp_setup.dctest.force_unit == EVr_CURRENT_UNIT ? "FI" : comp_setup.dctest.force_unit == EVr_VOLTAGE_UNIT ? "FV" : "F?"),
                                                             EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        case ev_ERR_INVALID_DCREF_SETUP: { 
                                                     sprintf(error_msg,"DCref setup has invalid force mode (%s)\n   on pin %s in pin_group %s.",
                                                             EV_NS(comp_setup.dcref.force_unit == EVr_CURRENT_UNIT ? "FI" : comp_setup.dcref.force_unit == EVr_VOLTAGE_UNIT ? "FV" : "F?"),
                                                             EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef))); //SPR 161389 
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        case ev_NOT_DIGITAL_PIN_OR_VI_PIN:   { sprintf(error_msg,"DCref pin not a digital or OVI, VI16 or HCOVI pin : \n   Pin %s in pin_group %s.",
                                                             EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        case ev_ERR_MIXED_UNITS:   { sprintf(error_msg,"Mixed DC test return types found (FV/MI and FI/MV) in\n   in pin_group %s.",
                                                             EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        case ev_ERR_UNDEFINED_PIN: { sprintf(error_msg,"Tester channel number %d is not a currently defined pin\n   in pin_group %s.",
                                                             Channel, EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
		        case ev_ERR_DPS1_IS_PS:    { sprintf(error_msg,"Defined test setup requires the CPMU. The CPMU is not\n   available because OVI1 is assigned as a device power supply.\n   Pin_group : %s",
								EV_NS(evR_get_pin_name (Ptr->PinDef)));
			                             StoreTextError(error_msg,"DCtest");
						     break; 
                        }
		        case ev_DCREF_TEST_REQUIRES_PMU: {
                                                     sprintf(error_msg,"Defined test setup requires the CPMU. This is not\n   a valid test condition for a DCref pin.\n   Pin_group : %s",
                                                             EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
		        case ev_ERR_MIXED_DCREF_INSTRUMENTS: {
                                                     sprintf(error_msg,"DCref pin assigned mixed instruments in the adapterboard.\n   This is not a valid setup condition for a DCref pin.\n   Pin_group : %s",
                                                             EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
		        case ev_ERR_INVALID_DCREF_ICLAMP_SETUP: {
			                             sprintf(error_msg,"OVI, VI16 and VI16B require that the MeasureRange and, \n   HighClamp/LowClamp value resolve to same current range.\n  \
 The HighClamp value of %sA and the LowClamp value \n   of %sA resolve to %sA current range, and\n   the MeasureRange value of %sA resolves to %sA\n current range.",
							     EV_NS(feng(comp_setup.dctest.high_clamp, 2)), EV_NS(feng(comp_setup.dctest.low_clamp, 2)), 
							     EV_NS(feng(clamp_range, 2)), EV_NS(feng(comp_setup.dctest.measure_range, 2)), EV_NS(feng(hw_meas_range, 2))); 
                                                    StoreTextError(error_msg,"DCtest");
						    break;
		        }
		        case ev_ERR_INVALID_DCREF_ICLAMP_DIFF_SETUP: {
			                            sprintf(error_msg,"Please ensure that there is a minimum separation of %sA between \n   the HighClamp and LowClamp. The minimun separation should be \n   4 percent of the MeasureRange(%sA) which resolves to %sA \n   current range.", 
							    EV_NS(feng((0.04 * hw_meas_range), 2)), EV_NS(feng(comp_setup.dctest.measure_range, 2)), EV_NS(feng(hw_meas_range, 2)));
                                                    StoreTextError(error_msg,"DCtest");
						    break;
		        }
		        case ev_ERR_INVALID_DCREF_VCLAMP_SETUP: {
			                            sprintf(error_msg,"Please ensure that there is a minimum separation of 250mV between HighClamp and LowClamp for OVI, VI16 and VI16B.\n"); 
                                                     StoreTextError(error_msg,"DCtest");
                                                     break; 
                        }
                        default:                   { break;
                        }
                    }
                }
            }
        }
    }
    else if (Action == TEST){
        EVe_DCTest *Ptr = (EVe_DCTest *)this;
	while (TPADone == FALSE){
	    if (tr_sp->reset_flag != EVs_RUN_MODE) 
	    {
		break;
	    }

	}
        Ptr->DlogPgidDataCollected = FALSE;
    }
}

#endif
