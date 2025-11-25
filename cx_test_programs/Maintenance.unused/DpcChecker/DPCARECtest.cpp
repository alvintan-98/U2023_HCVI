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
// |				Receive Memory. The test is performed in 3 steps:
// |					1) Trigger Multiplexer Test using Dut Trigger
// |					2) CPU Trigger Test
// |					3) Pattern Trigger Test
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 27-Dec-2001	DL.B  Debugged AREC CPU Trigger and verified arec load API
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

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

	BOOL arec_isequal_expected ( int testid, int slot, int strobe_chan =0 ,  int trigger_chan=0,   unsigned short * AREC_expected=0, 
								  unsigned short * areced = 0,  unsigned long  numPoints = 0, arec_output_state reset_arec =NO_ACTION);
	
	BOOL  Passed_expectAsyncInProgress    (int testid, char *AREC_NAME_REFERENCE, int slot, int strobe_channel);
	BOOL  Passed_expectAsyncNotInProgress (int testid, char *AREC_NAME_REFERENCE, int slot, int strobe_channel);
	BOOL  Passed_expect_adr_count         (int testid, Dpc *dpc, UINT slot, int strobe_channel, int expect_adr_counter);
	
// AREC test
CCV_STATE DPCARECtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: AREC");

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

	const char *s_mux_tests[4] =
	{ 
		"DPC AREC DUT-Trigger Test: Strobe sense normal, Trigger sense normal",
		"DPC AREC DUT-Trigger Test: Strobe sense normal, Trigger sense inverted",
		"DPC AREC DUT-Trigger Test: Strobe sense inverted, Trigger sense normal",
		"DPC AREC DUT-Trigger Test: Strobe sense inverted, Trigger sense inverted"
	}; // s_mux_tests


// local structs


/////// vars strings	

	int 					modId=1;	
	BOOL					testPassed 	= TRUE;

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
							bursttimer,
                            offset = 0,
                            testid1, 
                            testid2, 
                            testid3, 
                            testid4;

	unsigned long			i;

	// pattern label names for AREC test
	
	const char				AREC_DUTT [] = "AREC_DUTT",
							AREC_CPUT [] = "AREC_CPUT",
							AREC_PATT [] = "AREC_PATT";

	const char				AREC_SEND_STIM[] = "AREC_STIM1";

	const char *			AREC_NAME_REFERENCE  = "AREC_DATA1";
	
	char					s_strobe_chan[128];
	char					s_trigger_chan[128],
							buff[128];
		
//////// use of structs
	arec_data				arec_tst_params;  

/////// START
	
	unsigned short* areced_data = new unsigned short  [MAX_AREC_ADD +1];
	unsigned short* arec_read_data = new unsigned short [MAX_AREC_ADD +1];
	unsigned short* wave_data   = new unsigned short  [MAX_AREC_ADD +1];

	const char *patPath = tester->GetFilePath(AREC_PATTERN_NAME);
	ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(patPath);
	dd_init();	
	ddp->KeepAlive (ALLPINS, DDP_P);					// DPC will respond to halt or forceidle by leaving pins in the keep alive state
	ddp->ClockSelect (ALLPINS, DDP_T0); 				// therfore we set keep alive to source previous even though it is not enabled.
	ddp->SetPatternPinControl (ALLPINS, DDP_DRIVER_ON); 
	ddp->SetPatternPinControl (ALLPINS, DDP_DATA_LOW);


// Subtest 1: Dut Trigger Test //
/////////////////////////////////
/////////////////////////////////

	tester->DLogTestMessage(0,"DPC Dut Trigger Multiplexer Test");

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
		for (i=0; i < ARECDATA_DUT_POINTSMAX; i++) 
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA; 

		form_walking_one_arec (SEND_STIM_DUT_POINTSMAX, trigger_chan=0, strobe_chan=1,
							   trigger_element= 0, wave_data, arec_tst_params);

		tester->DLogTestMessage(0,s_mux_tests[mult_trig_strobe]);
		arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		// Load the asyn memory with known data and verify it before acquiring
			ddp->AsyncReceiveLoad( AREC_NAME_REFERENCE, areced_data, ALLPINS); 
			ddp->AsyncReceiveRead ( AREC_NAME_REFERENCE, arec_read_data, ALLPINS); 
			testPassed &= arec_isequal_expected (abs(DPCCK_AUTONUM) * ++offset, slot, 0, trigger_chan, areced_data, arec_read_data, ARECDATA_CPU_POINTSMAX);
			arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

        // Calculate testid outside for loop so that it remian same for the whole loop
        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
        testid4 = abs(DPCCK_AUTONUM) * ++offset;
		for (pin_mux_trial= 0; pin_mux_trial <16; pin_mux_trial++) 
		{
			Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params); 

			ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
			ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);	// Arm the send 	
			
			sprintf(s_strobe_chan, "%i", strobe_chan+1);
			sprintf(s_trigger_chan, "%i", trigger_chan+1);

			ddp->AsyncReceiveStrobe ( AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
			ddp->AsyncReceiveEnable (( char *) AREC_NAME_REFERENCE, s_trigger_chan, arec_tst_params.trigger_type_polarity);
			safe_burst ( arec_tst_params.burst_here, PATTERN_BURST_TIME_OUT); 

			testPassed &= Passed_expectAsyncNotInProgress(testid1, ( char *) AREC_NAME_REFERENCE, slot, strobe_chan);
			testPassed &= Passed_expect_adr_count(testid2, dpc, slot, strobe_chan, 0);

			ddp->AsyncReceiveCount( AREC_NAME_REFERENCE, &arec_count);
            testPassed &= tester->DLog(testid3, "AREC DUT-Trigger Test", arec_count, ARECDATA_DUT_POINTSMAX, ARECDATA_DUT_POINTSMAX, U_INT, "After burst AREC sample count", slot, strobe_chan+1);
            
			ddp-> AsyncReceiveRead ( AREC_NAME_REFERENCE, areced_data, ALLPINS);
			testPassed &= arec_isequal_expected (testid4, slot, strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_DUT_POINTSMAX);

			// rotate the array and setup the trigger and clock channel formats delays ect
			rotate_array (arec_left, rot_times=1, SEND_STIM_DUT_POINTSMAX , wave_data);	
			trigger_chan++; if (trigger_chan>15) trigger_chan=0; // only going left wrap the multiplexed pins 
			strobe_chan++;	if (strobe_chan>15) strobe_chan=0;
		} // for pin_mux_trial

	} // for mult_trig_strobe

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);


// Subtest 2: CPU Trigger Test //
/////////////////////////////////
/////////////////////////////////

		tester->DLogTestMessage(0,"DPC AREC CPU-Trigger Test");
		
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
		for (i=0; i < ARECDATA_CPU_POINTSMAX; i++)
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA;

		strobe_chan = 0;
		trigger_chan = 1;

		sprintf(s_strobe_chan, "%i", strobe_chan+1);
		sprintf(s_trigger_chan, "%i", trigger_chan+1);
		sprintf (buff,"Strobe Normal set to chan: %2d", strobe_chan);
		tester->DLogTestMessage(0,buff);
		arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params);
		form_walking_one_arec (SEND_STIM_CPU_POINTSMAX, trigger_chan, strobe_chan, trigger_element= 0, wave_data, arec_tst_params);

		ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
		ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);

		// Load the asyn memory with known data and verify it before acquiring
        ddp->AsyncReceiveLoad( AREC_NAME_REFERENCE, areced_data, ALLPINS);
        ddp->AsyncReceiveRead ( AREC_NAME_REFERENCE, arec_read_data, ALLPINS);
		testPassed &= arec_isequal_expected (abs(DPCCK_AUTONUM) * ++offset, slot, strobe_chan, trigger_chan, areced_data, arec_read_data, ARECDATA_CPU_POINTSMAX);
        arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		ddp->AsyncReceiveStrobe	( AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
		
		// DO NOT REMOVE BELOW!
		// ddp->HRAMSetup(DDP_HRAM_LAST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
		// ddp->HRAMTrigger(DDP_HRAM_TRIGGER_CYCLE, 0);
		// sprintf(buff, const char *patPath = tester->GetFilePath(AREC_PATTERN_NAME));
		// ddp->PatternDump(buff, "dumb.txt", 3);

		ddp->AsyncReceiveEnable	(( char *) AREC_NAME_REFERENCE,	s_trigger_chan, DDP_ASYNC_TRIG_CPU);
		ddp->BurstEnableAt ((char *) arec_tst_params.burst_here);

		bursttimer = 0;
		do 
		{	tester->Wait(0.1);
			bursttimer++;
		} while ( ddp->BurstInProgress() && (bursttimer < 10)); // wait for max one seconds

        int burstInProgressPass = 1;
        sprintf (buff,"Burst period completed successfully");
		if ( ddp->BurstInProgress()) 
		{	sprintf (buff,"During 16 acquisitions, BurstinProgress times out; burst period should have ended before 1 second: FAILED");
			ddp->ForceIdle();
            burstInProgressPass = 0;
		}
		testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ++offset, "DPC AREC CPU-Trigger Test", burstInProgressPass, 1, 1, U_INT, buff, slot, strobe_chan+1);

		testPassed &= Passed_expectAsyncNotInProgress(abs(DPCCK_AUTONUM) * ++offset, ( char *) AREC_NAME_REFERENCE, slot, strobe_chan);
		testPassed &= Passed_expect_adr_count(abs(DPCCK_AUTONUM) * ++offset, dpc, slot, strobe_chan, 0);

		// DO NOT REMOVE BELOW!
		// ddp->PrintRunTimeStatus();
		// ddp->PrintHRAMDump(ALLPINS, (32768-1000), 1000);

		ddp->AsyncReceiveCount( AREC_NAME_REFERENCE, &arec_count);
        testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ++offset, "DPC AREC CPU-Trigger Test", arec_count, ARECDATA_CPU_POINTSMAX, ARECDATA_CPU_POINTSMAX, U_INT, "After burst AREC sample count", slot, strobe_chan+1);

		ddp-> AsyncReceiveRead ( AREC_NAME_REFERENCE, areced_data, ALLPINS);
		testPassed &= arec_isequal_expected (abs(DPCCK_AUTONUM) * ++offset, slot, strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_CPU_POINTSMAX);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);


// Subtest 3: Pattern Trigger Test //
/////////////////////////////////
/////////////////////////////////

	// setup
		tester->DLogTestMessage(0,"DPC AREC Pattern-Trigger Test");
		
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
		for (i=0; i < ARECDATA_PATT_POINTSMAX; i++)
			areced_data[i] = ( i%2 ) ? 0x5555: 0xAAAA;

		strobe_chan =0;
		trigger_chan =1;

		sprintf(s_strobe_chan, "%i", (strobe_chan+1) );
		sprintf(s_trigger_chan, "%i", (trigger_chan+1) );
		sprintf (buff,"Strobe Normal set to chan: %.2d", strobe_chan);
		tester->DLogTestMessage(0, buff);
		arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		Set_strobe_trigger_data_delays_format (strobe_chan,trigger_chan, arec_tst_params);
		form_walking_one_arec (SEND_STIM_PATT_POINTSMAX, trigger_chan, strobe_chan, trigger_element= 0, wave_data, arec_tst_params);
		
		ddp->SendLoad (AREC_SEND_STIM, wave_data, ALLPINS);
		ddp->SendEnable (AREC_SEND_STIM, DDP_SEND_TRIGGER_START);

		// Load the asyn memory with known data and verify it before acquiring
			ddp->AsyncReceiveLoad( AREC_NAME_REFERENCE, areced_data, ALLPINS);
			ddp->AsyncReceiveRead ( AREC_NAME_REFERENCE, arec_read_data, ALLPINS);
		testPassed &= arec_isequal_expected (abs(DPCCK_AUTONUM) * ++offset, slot, strobe_chan, trigger_chan, areced_data, arec_read_data, ARECDATA_PATT_POINTSMAX);
        arec_isequal_expected (0, slot, 0,0,0,0,0,RESET_OUTPUT_SUPPRESSION);

		ddp->AsyncReceiveStrobe	( AREC_NAME_REFERENCE, s_strobe_chan,	arec_tst_params.strobe_polarity);
		
		// DO NOT REMOVE BELOW!
		// ddp->HRAMSetup(DDP_HRAM_LAST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
		// ddp->HRAMTrigger(DDP_HRAM_TRIGGER_CYCLE, 0);
		// sprintf(buff, const char *patPath = tester->GetFilePath(AREC_PATTERN_NAME));
		// ddp->PatternDump(buff, "dumb.txt", 3);

		ddp->AsyncReceiveEnable	(( char *) AREC_NAME_REFERENCE,	s_trigger_chan,	arec_tst_params.trigger_type_polarity);
		ddp->BurstEnableAt ((char *) arec_tst_params.burst_here);
		
		bursttimer = 0;
		do 
		{	tester->Wait(1);
			bursttimer++;
		} while ( ddp->BurstInProgress() && (bursttimer < 10)); // wait for max ten seconds

        burstInProgressPass = 1;
        sprintf (buff, "Burst period completed successfully");
		if ( ddp->BurstInProgress()) 
		{	sprintf (buff,"During 256K acquisition, BurstinProgress times out; burst period should have ended before 10 seconds: FAILED");
			ddp->ForceIdle();
            burstInProgressPass = 0;
		} // if ddp->BurstInProgress

		testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ++offset, "DPC AREC Pattern-Trigger Test", burstInProgressPass, 1, 1, U_INT, buff, slot, strobe_chan+1);

		testPassed &= Passed_expectAsyncNotInProgress(abs(DPCCK_AUTONUM) * ++offset, ( char *) AREC_NAME_REFERENCE, slot, strobe_chan);
		testPassed &= Passed_expect_adr_count(abs(DPCCK_AUTONUM) * ++offset, dpc, slot, strobe_chan, 0);

		// DO NOT REMOVE BELOW!
		// ddp->PrintRunTimeStatus();
		// ddp->PrintHRAMDump(ALLPINS, (32768-1000), 1000);
	
		ddp->AsyncReceiveCount( AREC_NAME_REFERENCE, &arec_count);
        testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ++offset, "DPC AREC Pattern-Trigger Test", arec_count, ARECDATA_PATT_POINTSMAX, ARECDATA_PATT_POINTSMAX, U_INT, "After burst AREC sample count", slot, strobe_chan+1);

		ddp-> AsyncReceiveRead ( AREC_NAME_REFERENCE, areced_data, ALLPINS);
		
		testPassed &= arec_isequal_expected (abs(DPCCK_AUTONUM) * ++offset, slot, strobe_chan, trigger_chan, wave_data, areced_data, ARECDATA_PATT_POINTSMAX);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp-> SendWaveformUnmap(AREC_SEND_STIM);
		ddp-> AsyncReceiveWaveformUnmap (AREC_NAME_REFERENCE);
		patPath = tester->GetFilePath(AREC_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

		delete (areced_data);
	    delete (arec_read_data);
		delete (wave_data);

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // AREC_test

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void form_walking_one_arec (int num_data_points,  int trigger_channel,  int strobe_channel,
			  int trigger_element, unsigned short wave_data[],  arec_data arec_tst_params)
{	// trigger channel either becomes a one or a zero at the transition element
	unsigned long q;
	int i;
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

BOOL arec_isequal_expected ( int testid, int slot, int strobe_chan,  int trigger_chan, unsigned short  AREC_expected[], 
							 unsigned short areced[],  unsigned long numPoints, arec_output_state reset_arec)
{	
	static unsigned long bads_ever =0;
	static unsigned long goods_ever = 0;
	
	unsigned short	mask;
	char			buff[128];
    unsigned short  measured, expected;
    unsigned long   bads = 0, goods = 0, max_run_of_bads = 9, max_run_of_goods = 9;

	if (reset_arec == RESET_OUTPUT_SUPPRESSION)	// pass in true when going to next sub-test, pass null or nothing
	{	bads_ever = goods_ever = 0;
		return FALSE;
	}

	mask = ~((0X1 << strobe_chan) | (0x1 << trigger_chan)); // mask out the trigger and strobe channel for comparison

	for (unsigned int index = 0; index < numPoints; index++) 
	{	
		measured = mask & areced[index];
        expected = mask & AREC_expected[index];
		
        if (measured != expected)
		{
			if (bads_ever < max_run_of_bads)
			{
                tester->DLog(testid, "DPC AREC Test", measured, expected, expected, U_HEX16, "AREC Physical address", slot, strobe_chan+1);
			}
			bads++;
			bads_ever++;
			
			if (bads_ever == max_run_of_bads )
			{	
				tester->DLogTestMessage(0, "Detailed failing output will be suppressed until next sub-test."); 
			}
		}
		else
		{
			if (goods_ever < max_run_of_goods) 
			{
                tester->DLog(testid, "DPC AREC Test", measured, expected, expected, U_HEX16, "AREC Physical address", slot, strobe_chan+1);
			}
			goods++;
			goods_ever++;
		}
	}

	if (bads || (goods_ever < max_run_of_goods) )
	{	
        snprintf(buff, sizeof(buff),
			"Strobe Channel: %d Trigger Channel: %d Total Samples: %ld  Data Errors: %ld",
			strobe_chan+1, trigger_chan+1, numPoints, bads); 
		tester->DLogTestMessage(0, buff);
	}

	return (bads==0);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL  Passed_expectAsyncNotInProgress (int testid, char *AREC_NAME_REFERENCE, int slot, int strobe_channel)
{
	char buff[128];
	int progress;
	ddp -> AsyncReceiveInProgress((char *) AREC_NAME_REFERENCE, &progress);
    sprintf (buff,"Acquisition Progress, pass means progress complete");
    return tester->DLog(testid, "DPC AREC Test", progress, 0, 0, U_INT, buff, slot, strobe_channel+1);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL Passed_expectAsyncInProgress (int testid, char *AREC_NAME_REFERENCE, int slot, int strobe_channel)
{
	char buff[128];
	int progress;
	ddp -> AsyncReceiveInProgress((char *) AREC_NAME_REFERENCE, &progress);
    sprintf (buff,"Acquisition Progress, pass means progress complete");
    return tester->DLog(testid, "DPC AREC Test", progress, 0, 0, U_INT, buff, slot, strobe_channel+1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL Passed_expect_adr_count (int testid, Dpc *dpc, UINT slot, int strobe_channel, int expect_adr_counter)
{
	char buff[128];
	unsigned short counter_low, counter_high;
	int internal_vector_reg;

	counter_low = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_LO);
	counter_high = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_HI);
	internal_vector_reg = (counter_high << 16) | counter_low;

	sprintf (buff,"AREC address counter");
    return tester->DLog(testid, "DPC AREC Test", internal_vector_reg, expect_adr_counter, expect_adr_counter, U_INT, buff, slot, strobe_channel+1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

