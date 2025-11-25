// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCARECtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_AREC_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Author:		Brett Werner and David L. Boudreau
// |
// | Description:	This module verifies functional operation of the Asynchronous
// |				Receive Memory.  The test is performed in 3 steps:
// |					1) Trigger Multiplexer Test using Dut trigger
// |					2) Pattern Trigger Test
// |					3) CPU Trigger Test
// |
// |			Trigger Multiplexer Test:
// |
// |			Pattern Trigger Test:
// |
// |			CPU Trigger Test:	
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02_Aug-2001    DL.B  Released
// | 27-Dec-2001	DL.B  Debugged AREC CPU Trigger and verified arec load API
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif

	enum lay_trig {zero_trans_to_one , one_trans_to_zero };
	enum rot_dir {arec_left, arec_right};
	enum signal_polarity {arec_normal, arec_inverted};
	enum arec_output_state {NO_ACTION, RESET_OUTPUT_SUPPRESSION, SET_OUTPUT_SUPPRESSION};

	struct arec_data	
	{	
		DDP_FORMAT			format_strobe,
							format_trigger,
							format_data;	
		
		DDP_PIN_VALUE		initial_pin_state_of_strobe,
							initial_pin_state_of_trigger,
							initial_pin_state_of_data;

							lay_trig trigger_goes;
		
		DDP_ASYNC_TRIGGER	trigger_type_polarity;	
		DDP_ASYNC_STROBE	strobe_polarity;		
						

							signal_polarity strb_polar;
							signal_polarity trg_polar;
		const char *		burst_here;

		edge_delays 		strobe_edges,
							trigger_edges,
							data_edges;


		int 				trigger_incident_with_sample;

		int 				C0_div,
							T0_div;
	}; // arec_data
	

	void form_walking_one_arec ( int num_data_points,  int trigger_channel,  int strobe_channel ,
								 int trigger_element, unsigned short wave_data[],  arec_data arec_tst_params);

	void rotate_array (rot_dir direction, int times, int data_points ,unsigned short array_to_rot[]);
	 
	void Set_strobe_trigger_data_delays_format ( int strobe_chan,  int trigger_chan,
												 arec_data arec_tst_params );	// sets up the strobe and trigger delays and format

	bool arec_isequal_expected ( int strobe_chan =0 ,  int trigger_chan=0,   unsigned short * AREC_expected=0, 
								  unsigned short * areced = 0,  unsigned long  numPoints = 0, arec_output_state reset_arec =NO_ACTION);
	
	bool  Failed_expectAsyncInProgress (char *AREC_NAME_REFERENCE);
	bool  Failed_expectAsyncNotInProgress (char *AREC_NAME_REFERENCE);
	bool  Failed_expect_adr_count (Dpc *dpc, UINT slot, int expect_adr_counter);
	bool  Show_error (arec_output_state  reset_state = NO_ACTION);
	
// AREC test
int DPCARECtest (int slot, int dlogNumber)
{
// local enums 

	enum functional_tests
	{
		test_dut_trigg_check_mult,
		test_pattern_trigger,
		test_cpu_trigger,
		last_functional = test_cpu_trigger
	}; // functional_tests

	enum Mux_tests
	{	
		clk_norm_trig_norm =0,
		clk_norm_trig_inv,
		clk_inv_trig_norm,
		clk_inv_trig_inv,
		last_mux_enum
	}; // Mux_tests

	const char s_mux_tests[4][128] =
	{ 
		{"   DPC AREC DUT-Trigger: Strobe sense normal, Trigger sense normal"},
		{"   DPC AREC DUT-Trigger: Strobe sense normal, Trigger sense inverted"},
		{"   DPC AREC DUT-Trigger: Strobe sense inverted, Trigger sense normal"},
		{"   DPC AREC DUT-Trigger: Strobe sense inverted, Trigger sense inverted"}
	}; // s_mux_tests


// local structs


/////// vars strings	

	bool					test_failed 	= false,
							sub_test_failed = false;
	char					test_name_buff[128],
							slot_num_buff[128];
	int 					modId=1;	

////// Checker orientated

	const int				PINS16 = 16;
	unsigned const int		SEND_STIM_DUT_POINTSMAX = 16,
							SEND_STIM_CPU_POINTSMAX = 16,
							SEND_STIM_PATT_POINTSMAX = MAX_AREC_ADD+1,
						
							ARECDATA_DUT_POINTSMAX = 16,
							ARECDATA_CPU_POINTSMAX = 16,
							ARECDATA_PATT_POINTSMAX = (MAX_AREC_ADD+1)-2;  // because CPU trigger pipeline problem

	int 					trigger_chan,
							strobe_chan,
							mult_trig_strobe,
							trigger_element,
							rot_times,
							pin_mux_trial,
							arec_count,
							bursttimer;

							
	unsigned long			i;

	// pattern label names for AREC test
	
	const char				AREC_DUTT [] = "AREC_DUTT",
							AREC_CPUT [] = "AREC_CPUT",
							AREC_PATT [] = "AREC_PATT",
							AREC_PATT_NOT [] = "AREC_PATT_NOT";

	// Pass Fail indication
	const char				AREC_SEND_STIM[] = "AREC_STIM1",
							S_PASS[] = "PASSED",
							S_FAIL[] = "FAILED";

	const char *			s_pass_fail = 0;

	const char *			AREC_NAME_REFERENCE  = "AREC_DATA1";
	
	char					s_strobe_chan[128];
	char					s_trigger_chan[128],
							buff[128];
		
	const double			M_CLK_FREQ = MCLK_FREQ; 

//////// use of structs
	arec_data				arec_tst_params;  

/////// START
	
	sprintf (buff,"DPC AREC Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_AREC_TEST)) {
		sprintf (buff,"...DPC Arec Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
	sprintf (test_name_buff, "DPC AREC Test");
	sprintf (slot_num_buff, "DPC in SLOT %d", slot);
	tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	unsigned short* areced_data = new unsigned short  [MAX_AREC_ADD +1];
	unsigned short* arec_read_data = new unsigned short [MAX_AREC_ADD +1];
	unsigned short* wave_data   = new unsigned short  [MAX_AREC_ADD +1];

	sprintf(buff, GetFilePath(AREC_PATTERN_NAME));
	ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent( buff);
	dd_init();	
	ddp->KeepAlive (ALLPINS, DDP_P);					// DPC will respond to halt or forceidle by leaving pins in the keep alive state
	ddp->ClockSelect (ALLPINS, DDP_T0); 				// therfore we set keep alive to source previous even though it is not enabled.
	ddp->SetPatternPinControl (ALLPINS, DDP_DRIVER_ON); 
	ddp->SetPatternPinControl (ALLPINS, DDP_DATA_LOW);


// Dut Trigger Test //////////////////////////////////////////////////////////////////////////////////
	sprintf (buff,"  DPC Dut Trigger Multiplexer Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// setup
		ddp->SendWaveformMap(modId, AREC_SEND_STIM, SEND_STIM_DUT_POINTSMAX, PINS16, DDP_PARALLEL);
		ddp->AsyncReceiveWaveformMap(modId, AREC_NAME_REFERENCE, ARECDATA_DUT_POINTSMAX);
	
		for (mult_trig_strobe = clk_norm_trig_norm; mult_trig_strobe < last_mux_enum; mult_trig_strobe++)	
		{
			switch (mult_trig_strobe)
			{
				case clk_norm_trig_norm: 
				// AREC Trigger Normal Sense 
				// AREC Strobe is set to Normal Sense ( high going strobe clocks data)
				// Strobed Channel's format is CLKC

				//				 Data 0	 Data 1		Data 2	Data N	
				//				|		|			|		|		
				// T _____/~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				// D __________/~~~~~~~\___________/~~~~~~~\________
				// S _____________/~~~~\____/~~~~\____/~~~~\____/~~~~\____	
					
						arec_tst_params.burst_here = AREC_DUTT;

						arec_tst_params.initial_pin_state_of_strobe  = DDP_DATA_LOW;	
						arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_LOW;	
						arec_tst_params.initial_pin_state_of_data	 = DDP_DATA_LOW;	

						arec_tst_params.trigger_goes = zero_trans_to_one;

						arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_DUT; 
						arec_tst_params.strobe_polarity 		= DDP_ASYNC_CLOCK_DEF; 

						arec_tst_params.format_strobe	= DDP_CLKC;
						arec_tst_params.format_trigger	= DDP_NRZ;	
						arec_tst_params.format_data 	= DDP_NRZ;

					break;

				case clk_norm_trig_inv: 
				// AREC Trigger Inverted Sense (Internally AREC dut trigger is seeing high going trigger)
				// AREC Strobe is set to Normal Sense ( high going strobe clocks data)
				// Strobed Channel's format is CLKC

				//				 Data 0	 Data 1		Data 2	Data N	
				//				|		|			|		|		
				// T ~~~~~~\_____________________________________________
				// D __________/~~~~~~~\___________/~~~~~~~\________
				// S _____________/~~~~\____/~~~~\____/~~~~\____/~~~~\____

					arec_tst_params.burst_here = AREC_DUTT;			
					
					arec_tst_params.initial_pin_state_of_strobe  = DDP_DATA_LOW;	
					arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_HIGH;	
					arec_tst_params.initial_pin_state_of_data	 = DDP_DATA_LOW;	

					arec_tst_params.trigger_goes = one_trans_to_zero;

					arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_DUT_INV;
					arec_tst_params.strobe_polarity 		=  DDP_ASYNC_CLOCK_DEF; 

					arec_tst_params.format_strobe	= DDP_CLKC;
					arec_tst_params.format_trigger	= DDP_NRZ;
					arec_tst_params.format_data 	= DDP_NRZ;

					break;

				case clk_inv_trig_norm:
				// AREC Trigger Normal Sense 
				// AREC Strobe Inverted Sense	(Negative going strobe clocks data)
				// Strobed Channel's format is CLK

				//				 Data 0	  Data 1		Data 2	Data N	
				//				|		 |			   |		|		
				// T _____/~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				// D __________/~~~~~~~~~\____________/~~~~~~~~\________
				// S _______/~~~~\____/~~~~\____/~~~~\____/~~~~\____

					arec_tst_params.burst_here = AREC_DUTT;
					
					arec_tst_params.initial_pin_state_of_strobe  = DDP_DATA_HIGH;	
					arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_LOW;	
					arec_tst_params. initial_pin_state_of_data	 = DDP_DATA_LOW;	

					arec_tst_params.trigger_goes = zero_trans_to_one;

					arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_DUT; 
					arec_tst_params.strobe_polarity 		= DDP_ASYNC_CLOCK_INV;

					arec_tst_params.format_strobe	= DDP_CLK;
					arec_tst_params.format_trigger	= DDP_NRZ;
					arec_tst_params.format_data 	= DDP_NRZ;

					break;

				case clk_inv_trig_inv:
				// AREC Trigger Inverted Sense (Internally AREC dut trigger is seeing high going trigger)
				// AREC Strobe Inverted Sense	(Negative going strobe shown clocks data)
				// Strobed Channel's format is CLK

				//				 Data 0	  Data 1		Data 2	Data N	
				//				|		 |			   |		|		
				// T ~~~~~~\____________________________________________
				// D __________/~~~~~~~~~\____________/~~~~~~~~\________
				// S _______/~~~~\____/~~~~\____/~~~~\____/~~~~\____

					arec_tst_params.burst_here = AREC_DUTT;
					
					arec_tst_params.initial_pin_state_of_strobe  = DDP_DATA_HIGH;	
					arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_HIGH;	
					arec_tst_params. initial_pin_state_of_data	 = DDP_DATA_LOW;	
					
					arec_tst_params.trigger_goes = one_trans_to_zero;

					arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_DUT_INV;
					arec_tst_params.strobe_polarity 		= DDP_ASYNC_CLOCK_INV;

					arec_tst_params.format_strobe	= DDP_CLK;
					arec_tst_params.format_trigger	= DDP_NRZ;
					arec_tst_params.format_data 	= DDP_NRZ;
			} // switch mult_trig_strobe

			arec_tst_params.C0_div =8;
			arec_tst_params.T0_div =1;

			arec_tst_params.trigger_incident_with_sample= 0;

			arec_tst_params.trigger_edges.dst = periods_mclk (0);
			arec_tst_params.trigger_edges.det = periods_mclk (7);
			arec_tst_params.trigger_edges.zst = periods_mclk (0);
			arec_tst_params.trigger_edges.zet = periods_mclk (7);

			arec_tst_params.data_edges.dst = periods_mclk (4); 
			arec_tst_params.data_edges.det = periods_mclk (7);
			arec_tst_params.data_edges.zst = periods_mclk (4);
			arec_tst_params.data_edges.zet = periods_mclk (7);

			arec_tst_params.strobe_edges.dst = periods_mclk (3); 
			arec_tst_params.strobe_edges.det = periods_mclk (5); 
			arec_tst_params.strobe_edges.zst = periods_mclk (3); 
			arec_tst_params.strobe_edges.zet = periods_mclk (5); 

			ddp->C0Clock (TSET1, arec_tst_params.C0_div );
			ddp->T0Clock (TSET1, arec_tst_params.T0_div );

	// Test //////////////////////////////////////////////////////////////////////////////////////////			
		sub_test_failed = false;
		for (i=0; i < ARECDATA_DUT_POINTSMAX; i++) 
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA; 

		form_walking_one_arec (SEND_STIM_DUT_POINTSMAX, trigger_chan=0, strobe_chan=1,
							   trigger_element= 0, wave_data, arec_tst_params);

		sprintf (buff,"    DPC AREC %s Test ..." , s_mux_tests[mult_trig_strobe]);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Load the asyn memory with known data and verify it before acquiring
			ddp->AsyncReceiveLoad(( char *) AREC_NAME_REFERENCE, areced_data, ALLPINS); 
			ddp->AsyncReceiveRead ((char *) AREC_NAME_REFERENCE, arec_read_data, ALLPINS); 
			if	(!arec_isequal_expected (strobe_chan, trigger_chan, areced_data, arec_read_data, ARECDATA_CPU_POINTSMAX)) 
				sub_test_failed = true;
			arec_isequal_expected (0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		for (pin_mux_trial= 0; pin_mux_trial <16; pin_mux_trial++) 
		{
			Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params); 

			ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
			ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);	// Arm the send 	
			

			
			
			sprintf(s_strobe_chan, "%i", strobe_chan+1);
			sprintf(s_trigger_chan, "%i", trigger_chan+1);

			ddp->AsyncReceiveStrobe (( char *) AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
			ddp->AsyncReceiveEnable (( char *) AREC_NAME_REFERENCE, s_trigger_chan, arec_tst_params.trigger_type_polarity);
			safe_burst ((char *) arec_tst_params.burst_here, PATTERN_BURST_TIME_OUT); 
			
			if (Failed_expectAsyncNotInProgress(( char *) AREC_NAME_REFERENCE)) sub_test_failed = true;
			if (Failed_expect_adr_count(dpc, slot, 0)) sub_test_failed = true;

			ddp->AsyncReceiveCount((char *) AREC_NAME_REFERENCE, &arec_count);
			if (arec_count != ARECDATA_DUT_POINTSMAX)
			{	sprintf (buff,"              After burst expected AREC Acquired Sample count to = %d, Acquired Samples reported = %d :FAILED", ARECDATA_DUT_POINTSMAX , arec_count);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				sub_test_failed = true;
			} // if arec_count

			ddp-> AsyncReceiveRead ( (char *) AREC_NAME_REFERENCE, areced_data, ALLPINS);
			if	(!arec_isequal_expected (strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_DUT_POINTSMAX )) 
				 sub_test_failed = true;

			// rotate the array and setup the trigger and clock channel formats delays ect
			rotate_array (arec_left, rot_times=1, SEND_STIM_DUT_POINTSMAX , wave_data);	
			trigger_chan++; if (trigger_chan>15) trigger_chan=0; // only going left wrap the multiplexed pins 
			strobe_chan++;	if (strobe_chan>15) strobe_chan=0;
		} // for pin_mux_trial

		if (sub_test_failed == true) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"    ...DPC AREC %s Test FAILED" , s_mux_tests[mult_trig_strobe]);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"    ...DPC AREC %s Test PASSED" , s_mux_tests[mult_trig_strobe]);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed
		tester->DLog(AUTONUM, s_mux_tests[mult_trig_strobe], slot_num_buff);
	} // for mult_trig_strobe

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);

// CPU Trigger Test //////////////////////////////////////////////////////////////////////////////////
	// setup
		sprintf (buff,"  DPC AREC-CPU Trigger Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		arec_isequal_expected (0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);
		ddp->SendWaveformMap(modId, AREC_SEND_STIM, SEND_STIM_CPU_POINTSMAX ,PINS16, DDP_PARALLEL);
		ddp->AsyncReceiveWaveformMap(modId, AREC_NAME_REFERENCE, ARECDATA_CPU_POINTSMAX );

		arec_tst_params.burst_here = AREC_CPUT;
		arec_tst_params.initial_pin_state_of_strobe  = DDP_DATA_LOW;
		arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_LOW;
		arec_tst_params.initial_pin_state_of_data	 = DDP_DATA_LOW;
		
		arec_tst_params.trigger_goes = zero_trans_to_one;
		arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_CPU;
		arec_tst_params.strobe_polarity			= DDP_ASYNC_CLOCK_DEF;
		
		arec_tst_params.format_strobe	= DDP_CLKC;
		arec_tst_params.format_trigger	= DDP_NRZ;
		arec_tst_params.format_data		= DDP_NRZ;
		
		arec_tst_params.C0_div = 8;
		arec_tst_params.T0_div = 1;
		
		arec_tst_params.trigger_edges.dst = periods_mclk (0);
		arec_tst_params.trigger_edges.det = periods_mclk (7);
		arec_tst_params.trigger_edges.zst = periods_mclk (0);
		arec_tst_params.trigger_edges.zet = periods_mclk (7);
		arec_tst_params.data_edges.dst = periods_mclk (0);
		arec_tst_params.data_edges.det = periods_mclk (7);
		arec_tst_params.data_edges.zst = periods_mclk (0);
		arec_tst_params.data_edges.zet = periods_mclk (7);
		arec_tst_params.strobe_edges.dst = periods_mclk (3);
		arec_tst_params.strobe_edges.det = periods_mclk (5);
		arec_tst_params.strobe_edges.zst = periods_mclk (3);
		arec_tst_params.strobe_edges.zet = periods_mclk (5);
		
		ddp->C0Clock (TSET1, arec_tst_params.C0_div );
		ddp->T0Clock (TSET1, arec_tst_params.T0_div );
	// Test //////////////////////////////////////////////////////////////////////////////////////////		
		sub_test_failed = false;
		for (i=0; i < ARECDATA_CPU_POINTSMAX; i++)
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA;

		strobe_chan = 0;
		trigger_chan = 1;

		sprintf(s_strobe_chan, "%i", strobe_chan+1);
		sprintf(s_trigger_chan, "%i", trigger_chan+1);
		sprintf (buff,"              Strobe Normal set to chan: %.2d", strobe_chan);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params);
		form_walking_one_arec (SEND_STIM_CPU_POINTSMAX, trigger_chan, strobe_chan, trigger_element= 0, wave_data, arec_tst_params);

		ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
		ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);

		// Load the asyn memory with known data and verify it before acquiring
			ddp->AsyncReceiveLoad(( char *) AREC_NAME_REFERENCE, areced_data, ALLPINS);
			ddp->AsyncReceiveRead ((char *) AREC_NAME_REFERENCE, arec_read_data, ALLPINS);
			if	(!arec_isequal_expected (strobe_chan, trigger_chan, areced_data, arec_read_data, ARECDATA_CPU_POINTSMAX))
				sub_test_failed = true;
			arec_isequal_expected (0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		ddp->AsyncReceiveStrobe	(( char *) AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
		
		// DO NOT REMOVE BELOW!
		// ddp->HRAMSetup(DDP_HRAM_LAST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
		// ddp->HRAMTrigger(DDP_HRAM_TRIGGER_CYCLE, 0);
		// sprintf(buff, GetFilePath(AREC_PATTERN_NAME));
		// ddp->PatternDump(buff, "dumb.txt", 3);

		ddp->AsyncReceiveEnable	(( char *) AREC_NAME_REFERENCE,	s_trigger_chan, DDP_ASYNC_TRIG_CPU);
		ddp->BurstEnableAt ((char *) arec_tst_params.burst_here);

		bursttimer = 0;
		do 
		{	tester->Wait(0.1);
			bursttimer++;
		} while ( ddp->BurstInProgress() && (bursttimer < 1)); // wait for max one seconds

		if ( ddp->BurstInProgress()) 
		{	sprintf (buff,"              During 16 acquisitions, BurstinProgress times out; burst period should have ended before 1 second: FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			sub_test_failed = true;
			ddp->ForceIdle();
		} // if ddp->BurstInProgress 
		

		if (Failed_expectAsyncNotInProgress(( char *) AREC_NAME_REFERENCE)) sub_test_failed = true;
		if (Failed_expect_adr_count(dpc, slot, 0)) sub_test_failed = true;

		// DO NOT REMOVE BELOW!
		// ddp->PrintRunTimeStatus();
		// ddp->PrintHRAMDump(ALLPINS, (32768-1000), 1000);

		ddp->AsyncReceiveCount((char *) AREC_NAME_REFERENCE, &arec_count);
		if (arec_count != ARECDATA_CPU_POINTSMAX)
		{	sprintf (buff,"              After burst expected AREC Acquired Sample count to = %d, Acquired Samples reported = %d :FAILED", ARECDATA_CPU_POINTSMAX , arec_count);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			sub_test_failed = true;
		} // if arec_count

		ddp-> AsyncReceiveRead ( (char *) AREC_NAME_REFERENCE, areced_data, ALLPINS);
		if	(!arec_isequal_expected (strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_CPU_POINTSMAX)) 
			sub_test_failed = true;

		if (sub_test_failed == true) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"    ...DPC AREC CPU-Trigger Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"    ...DPC AREC CPU-Trigger Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		tester->DLog(AUTONUM, "   DPC AREC CPU-Trigger Test", slot_num_buff);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);


// Pattern Trigger Test //////////////////////////////////////////////////////////////////////////////
	// setup
		sprintf (buff,"  DPC AREC Pattern-Trigger Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		arec_isequal_expected (0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);
		ddp->SendWaveformMap(modId, AREC_SEND_STIM, SEND_STIM_PATT_POINTSMAX, PINS16, DDP_PARALLEL);
		ddp->AsyncReceiveWaveformMap(modId, AREC_NAME_REFERENCE, ARECDATA_PATT_POINTSMAX);

		arec_tst_params.burst_here = AREC_PATT; 
		arec_tst_params.initial_pin_state_of_strobe	 = DDP_DATA_LOW; // DDP_DATA_LOW;
		arec_tst_params.initial_pin_state_of_trigger = DDP_DATA_LOW; // DDP_DATA_LOW;
		arec_tst_params.initial_pin_state_of_data	 = DDP_DATA_LOW; // DDP_DATA_LOW;
		arec_tst_params.trigger_goes = zero_trans_to_one;
		arec_tst_params.trigger_type_polarity	= DDP_ASYNC_TRIG_PATTERN;
		arec_tst_params.strobe_polarity			= DDP_ASYNC_CLOCK_DEF;
		
		arec_tst_params.format_strobe  = DDP_RZ;
		arec_tst_params.format_trigger = DDP_NRZ;
		arec_tst_params.format_data	   = DDP_NRZ;
		arec_tst_params.C0_div = 8;
		arec_tst_params.T0_div = 1;
		
		arec_tst_params.trigger_edges.dst = periods_mclk (0);
		arec_tst_params.trigger_edges.det = periods_mclk (7);
		arec_tst_params.trigger_edges.zst = periods_mclk (0);
		arec_tst_params.trigger_edges.zet = periods_mclk (7);
		
		arec_tst_params.data_edges.dst = periods_mclk (0);
		arec_tst_params.data_edges.det = periods_mclk (7);
		arec_tst_params.data_edges.zst = periods_mclk (0);
		arec_tst_params.data_edges.zet = periods_mclk (7);
		
		arec_tst_params.strobe_edges.dst = periods_mclk (3);
		arec_tst_params.strobe_edges.det = periods_mclk (5);
		arec_tst_params.strobe_edges.zst = periods_mclk (3);
		arec_tst_params.strobe_edges.zet = periods_mclk (5);
		
		ddp->C0Clock (TSET1, arec_tst_params.C0_div );
		ddp->T0Clock (TSET1, arec_tst_params.T0_div );

	// Test //////////////////////////////////////////////////////////////////////////////////////////////////////////////			
		sub_test_failed = false;
		for (i=0; i < ARECDATA_PATT_POINTSMAX; i++)
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA;

		strobe_chan =0;
		trigger_chan =1;

		sprintf(s_strobe_chan, "%i", (strobe_chan+1) );
		sprintf(s_trigger_chan, "%i", (trigger_chan+1) );
		sprintf (buff,"              Strobe Normal set to chan: %.2d", strobe_chan);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params);
		form_walking_one_arec (SEND_STIM_PATT_POINTSMAX, trigger_chan, strobe_chan, trigger_element= 0, wave_data, arec_tst_params);
		
		ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
		ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);

		// Load the asyn memory with known data and verify it before acquiring
			ddp->AsyncReceiveLoad(( char *) AREC_NAME_REFERENCE, areced_data, ALLPINS);
			ddp->AsyncReceiveRead ((char *) AREC_NAME_REFERENCE, arec_read_data, ALLPINS);
			if	(!arec_isequal_expected (strobe_chan, trigger_chan, areced_data, arec_read_data, ARECDATA_PATT_POINTSMAX)) 
				sub_test_failed = true;
			arec_isequal_expected (0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		ddp->AsyncReceiveStrobe	(( char *) AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
		
		// DO NOT REMOVE BELOW!
		// ddp->HRAMSetup(DDP_HRAM_LAST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
		// ddp->HRAMTrigger(DDP_HRAM_TRIGGER_CYCLE, 0);
		// sprintf(buff, GetFilePath(AREC_PATTERN_NAME));
		// ddp->PatternDump(buff, "dumb.txt", 3);

		ddp->AsyncReceiveEnable	(( char *) AREC_NAME_REFERENCE,	s_trigger_chan,	arec_tst_params.trigger_type_polarity);
		ddp->BurstEnableAt ((char *) arec_tst_params.burst_here);
		
		bursttimer = 0;
		do 
		{	tester->Wait(1);
			bursttimer++;
		} while ( ddp->BurstInProgress() && (bursttimer < 10)); // wait for max ten seconds

		if ( ddp->BurstInProgress()) 
		{	sprintf (buff,"              During 256K acquisition, BurstinProgress times out; burst period should have ended before 10 seconds: FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			sub_test_failed = true;
			ddp->ForceIdle();
		} // if ddp->BurstInProgress

		if (Failed_expectAsyncNotInProgress(( char *) AREC_NAME_REFERENCE)) sub_test_failed = true;
		if (Failed_expect_adr_count(dpc, slot, 0))  sub_test_failed = true;

		// DO NOT REMOVE BELOW!
		// ddp->PrintRunTimeStatus();
		// ddp->PrintHRAMDump(ALLPINS, (32768-1000), 1000);
	
		ddp->AsyncReceiveCount((char *) AREC_NAME_REFERENCE, &arec_count);
		if (arec_count != ARECDATA_PATT_POINTSMAX)
		{	sprintf (buff,"              After burst expected AREC Acquired Sample count to = %d, Acquired Samples reported = %d :FAILED", MAX_AREC_ADD +1 , arec_count);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			sub_test_failed = true;
		} // if arec_count

		ddp-> AsyncReceiveRead ((char *) AREC_NAME_REFERENCE, areced_data, ALLPINS);
		
		if	(!arec_isequal_expected (strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_PATT_POINTSMAX)) 
			sub_test_failed = true;

		if (sub_test_failed == true) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"    ...DPC AREC Pattern-Trigger Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"    ...DPC AREC Pattern-Trigger Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		tester->DLog(AUTONUM, "   DPC AREC Pattern-Trigger Test", slot_num_buff);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);
		sprintf(buff, GetFilePath(AREC_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

		delete (areced_data);
		delete (wave_data);

	if (test_failed) 
	{	tester->SetFailed();
		sprintf (buff,"...DPC AREC Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else 
	{	sprintf (buff,"...DPC AREC Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed
	tester->DLog(dlogNumber, "DPC AREC Test", buff);

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC AREC Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return (!test_failed);
} // AREC_test

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void form_walking_one_arec (int num_data_points,  int trigger_channel,  int strobe_channel,
			  int trigger_element, unsigned short wave_data[],  arec_data arec_tst_params)
{	// trigger channel either becomes a one or a zero at the transition element
	unsigned long i,q;
	unsigned short	strobe_mask, trigger_mask;
	strobe_mask = (0x1 << strobe_channel);
	trigger_mask = (0x1 << trigger_channel);
	for (i=0, q=8; i < num_data_points ; i++)
	{ 	wave_data[i] = i;
		if (q==0) wave_data[i] = 0x8001;
		if (q==1) wave_data[i] = 0x4002;
		if (q==2) wave_data[i] = 0x2004;
		if (q==3) wave_data[i] = 0x1008;
		if (q==4) wave_data[i] = 0x0810;
		if (q==5) wave_data[i] = 0x0420;
		if (q==6) wave_data[i] = 0x0240;
		if (q==7) wave_data[i] = 0x0180;
		if (q==8) { wave_data[i] = 0xFFFF; q=0;}
		q++;
	
		if (i < trigger_element)							 // before trigger then transition
		{	if (arec_tst_params.trigger_goes == zero_trans_to_one)
			wave_data[i] &= (~(trigger_mask));  // start at zero transition to a one 
		else
			wave_data[i] |= (trigger_mask);
		}
		else
		{	if (arec_tst_params.trigger_goes == one_trans_to_zero)
			wave_data[i] &= (~(trigger_mask));  // start at one transition to a zero
		else
			wave_data[i] |= (trigger_mask);
		}
		// Clock channel always is a one
		wave_data[i] |= strobe_mask;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void Set_strobe_trigger_data_delays_format ( int strobe_chan,  int trigger_chan,
											 arec_data arec_tst_params) 
{// Set format and delays for strobe chan, trig chan and data chan
	char chan_strg[5];
	int  loop_through_chan;

		for (loop_through_chan=0; loop_through_chan<16 ; loop_through_chan++)
		{	sprintf(chan_strg, "%d", loop_through_chan + 1);
			if (loop_through_chan==trigger_chan)	// TRIGGER chan 
			{	ddp->Delays (chan_strg, TSET1, DDP_DRIVE, arec_tst_params.trigger_edges.dst, arec_tst_params.trigger_edges.det, CAL_AC_FLAG);
				ddp->Delays (chan_strg, TSET1, DDP_HIZ,   arec_tst_params.trigger_edges.zst, arec_tst_params.trigger_edges.zet, CAL_AC_FLAG);
				ddp->Format (chan_strg, arec_tst_params.format_trigger);
				ddp->SetPatternPinControl (chan_strg,	arec_tst_params.initial_pin_state_of_trigger);
			}
			else if (loop_through_chan==strobe_chan) // STROBE chan 
			{	ddp->Delays (chan_strg, TSET1, DDP_DRIVE,  arec_tst_params.strobe_edges.dst, arec_tst_params.strobe_edges.det, CAL_AC_FLAG);
				ddp->Delays (chan_strg, TSET1, DDP_HIZ,    arec_tst_params.strobe_edges.dst, arec_tst_params.strobe_edges.det, CAL_AC_FLAG);
				ddp->Format (chan_strg, arec_tst_params.format_strobe);
				ddp->SetPatternPinControl (chan_strg, arec_tst_params.initial_pin_state_of_strobe);
			}
			else									//	 DATA chan
			{	ddp->Delays (chan_strg, TSET1, DDP_DRIVE,  arec_tst_params.data_edges.dst, arec_tst_params.data_edges.det, CAL_AC_FLAG);
				ddp->Delays (chan_strg, TSET1, DDP_HIZ,  arec_tst_params.data_edges.dst, arec_tst_params.data_edges.det, CAL_AC_FLAG);
				ddp->Format (chan_strg, arec_tst_params.format_data);
				ddp->SetPatternPinControl (chan_strg, arec_tst_params.initial_pin_state_of_data );
			}
		}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void rotate_array ( rot_dir direction,  int times,  int data_points , unsigned short array_to_rot[])
{	// this resembles a rotate command, carries or borrows are resinsterted into the word
	unsigned int modified;
	int k,t;
	for (k=0; k<data_points; k++)
	{	modified = array_to_rot[k] & 0xFFFF;
		for (t=0; t<times; t++)
		{	switch (direction)
			{	case arec_left:
						if (modified & 0x8000)
								modified = (modified << 1) | 0x1;
							else
								modified = (modified << 1);
						break;

				case arec_right:
						if (modified & 0x1)
								modified = (modified >> 1) | 0x8000;
							else
								modified = (modified >> 1);
						break;
			} 
			array_to_rot[k] = modified & 0xFFFF;
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool arec_isequal_expected ( int strobe_chan,  int trigger_chan,   unsigned short  AREC_expected[], 
							 unsigned short areced[],  unsigned long numPoints, arec_output_state reset_arec)
{	
	static unsigned long bads_ever =0;
	static unsigned long goods_ever = 0;
	
	long			num_of_errors =0;
	unsigned short	mask;
	char			s_areced[30], s_arec_exp[30], buff[128];
	unsigned long	max_run_of_goods = 9, max_run_of_bads = 9, goods=0, bads =0, index; // ?? was 9 now 20

	if (reset_arec == RESET_OUTPUT_SUPPRESSION)	// pass in true when going to next sub-test, pass null or nothing
	{	bads_ever = goods_ever = 0;
		Show_error (RESET_OUTPUT_SUPPRESSION);
		return 0;
	}

	mask = ~((0X1 << strobe_chan) | (0x1 << trigger_chan)); // mask out the trigger and strobe channel for comparison
	for (index = 0; index < numPoints; index ++) 
	{	strcpy (s_arec_exp, (const char *) int_to_asc_bin (AREC_expected[index],~mask ));
		strcpy (s_areced,	(const char *) int_to_asc_bin (areced[index], ~mask ));

		if ((mask & areced[index]) != (mask & AREC_expected[index])) 
		{
			if (bads_ever < max_run_of_bads)
			{	sprintf (buff, "              AREC Physical address 0x%.4X EXPECT  %s GOT   %s FAILED...", (MAX_AREC_ADD -index), s_arec_exp, s_areced); 
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			}
			bads++;
			bads_ever++;
			
			if (bads_ever == max_run_of_bads )
			{	sprintf (buff, "              !! Detialed failing output will be suppressed until next sub-test !!"); 
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				Show_error (SET_OUTPUT_SUPPRESSION);
			}
		}
		else
		{
			if (goods_ever < max_run_of_goods) 
			{	sprintf (buff, "              AREC Physical address 0x%.4X EXPECT  %s GOT   %s PASSED...", (MAX_AREC_ADD -index), s_arec_exp, s_areced); 
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			}
			goods++;
			goods_ever++;
			
			if (goods_ever == max_run_of_goods)
			{	sprintf (buff, "              !! Detailed passing output will be suppressed until next sub-test !!"); 
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
			}
		}
	}

	if (bads || (goods_ever < max_run_of_goods) )
	{	sprintf (buff, "              >>> Strobe Channel: %d Trigger Channel: %d Total Samples: %d  Data Errors: %d", strobe_chan, trigger_chan, numPoints, bads); 
		if (bads)	
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		else
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	}
	return (bads==0);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool  Failed_expectAsyncNotInProgress (char *AREC_NAME_REFERENCE)
{
	char buff[128];
	int progress;
	ddp -> AsyncReceiveInProgress((char *) AREC_NAME_REFERENCE, &progress);
			if (progress)
			{	if (Show_error())
				{
					sprintf (buff,"             Expected Acquisition flag to indicate DONE, Flag indicates Acquisition still in progress, FAILED");
					ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				}
				return true;
			}
return false;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool Failed_expectAsyncInProgress (char *AREC_NAME_REFERENCE)
{
	char buff[128];
	int progress;
	ddp -> AsyncReceiveInProgress((char *) AREC_NAME_REFERENCE, &progress);
			if (!progress)
			{	if (Show_error())
				{
					sprintf (buff,"              Expected Acquisition flag to indicate still in progress, Flag indicates Acquisition is done, FAILED");
					ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				}
				return true;
			}
return false;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool   Failed_expect_adr_count (Dpc *dpc, UINT slot, int expect_adr_counter)
{
	char buff[128];
	unsigned short counter_low, counter_high;
	int internal_vector_reg;

	counter_low = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_LO);
	counter_high = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_HI);
	internal_vector_reg = (counter_high << 16) | counter_low;

	if ((internal_vector_reg != expect_adr_counter))
	{	sprintf (buff,"              Expected AREC address counter to = %d, GOT = %d FAILED",
		expect_adr_counter, internal_vector_reg);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		return true;
	}
return false;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool Show_error (arec_output_state  reset_state)
{
	static bool showit = true;
	if (reset_state == NO_ACTION) return showit;
	if ((reset_state == RESET_OUTPUT_SUPPRESSION))
		showit = true;
	if ((reset_state == SET_OUTPUT_SUPPRESSION))
		showit = false;
	return showit;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////






