#include <RunTimeData.hxx>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "support_lib/include/system/CbitCtrl.h"
#include "manager/TesterBusIf.h"
//#include "../../../../support_lib/include/system/CbitCtrl.h"

using namespace LTXC;

#define RELAY_WAIT       10e-3 // 10ms
#define SEQ_TIMEOUT      15e-3 // 15ms

namespace {
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	// return true is on simulator
	bool isSim() {
		static bool isSim = dvrMgr->isSimulator();
		return isSim;
	}

	// return true if QFVIx (PHX tester instrument)
	bool isQFVIx()
	{
		static bool isQFVIx = (!(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
		return isQFVIx;
	}

	void CloseCbitsAdapter(PinML pins)
	{
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		if (testerType.empty())
			return; // no tester type found (when no user_config)

		if (!testerType.compare("Xseries") && !isSim()) { // legacy tester
			CloseCbits (pins, ECBIT);
		}
		else if (!testerType.compare("PHX")) {
		}
	}
	void OpenCbitsAdapter(PinML pins)
	{
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		if (testerType.empty())
			return; // no tester type found (when no user_config)
		if (!testerType.compare("Xseries") && !isSim()) { // legacy tester
			OpenCbits (pins, ECBIT);
		}
		else if (!testerType.compare("PHX")) {
		}
	}

	void resetOnSequencerError(PinML &Qfvi_ch_hf, PinML &Qfvi_ch_lf)
	{
		SEQ.Stop();
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		printf ("\nSequencer execution error\n");
		VI.ClearMeasurements(Qfvi_ch_hf);
		TIME.Wait(20e-3);
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Disconnect(Qfvi_ch_hf+Qfvi_ch_lf);
		TIME.Wait(40e-3);
	}
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) +  // Osprey
                                             UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
}

//Pulse test - 5A balanced mode
#if 0
TEST(PULSE_5A_BAL)
{
	printf ("\n--- Pulse test - 5A balanced mode ---\n\n");

	#define ACC_5 		 	  5 * 0.1 // 10%

	FloatM2D Meas;

	SEQ.DeleteAll();
	for(int i = 1; i <= 8; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());

		std::ostringstream smux_lf;
		smux_lf << "pin" << i << "lf" ;
		PinML Qfvi_ch_lf(smux_lf.str().c_str());

		VI.Initialize(Qfvi_ch_hf);
		VI.Initialize(Qfvi_ch_lf);
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		TIME.Wait(30e-3);

		VI.WaitForCharge(Qfvi_ch_hf);
		VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		//25 V - 5 ohm
		SEQ.DeleteAll();
		//define sequencer "Pulse_positive_5a"
		SEQ.BeginRecording("Pulse_Positive_5A");
			VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
			SEQ.Wait(0.0);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		//define sequencer "Pulse_negative_5a"
		SEQ.BeginRecording("Pulse_Negative_5A");
			VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
			SEQ.Wait(0.0);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("Pulse_Positive_5A");
		if (SEQ.Wait())
		{
			printf ("\nSequencer execution error\n");
			SEQ.Stop();
		}

		FloatM2D Meas_curr_pos;
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 5.0);
		//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
		CHECK_CLOSE( 5.0,	Meas_curr_pos, ACC_5 );

		VI.ClearMeasurements(Qfvi_ch_hf);

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("Pulse_Negative_5A");
		if (SEQ.Wait())
		{
			printf ("\nSequencer execution error\n");
			SEQ.Stop();
		}

		FloatM2D Meas_curr_neg;
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -5.0);
		//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
		CHECK_CLOSE( -5.0,	Meas_curr_neg, ACC_5 );

		VI.ClearMeasurements(Qfvi_ch_hf);
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf+Qfvi_ch_lf);
		TIME.Wait(40e-3);
	}
}
#endif


//Pulse test - 5A balanced mode
TEST(PULSE_5A_BAL)
{
	if ( isQFVIx() ) {
//		printf ("\n--- Osprey SA_SQA LoadBoard does not support 5A balanced mode!!! ---\n");
		return;
	}

	printf ("\n--- Pulse test - 5A balanced mode ---\n\n");

	#define RELAY_WAIT        10e-3   // 10ms
	#define HARD_WAIT_0P2MS   200e-6  // 200us
	#define HARD_WAIT_0P3MS   300e-6  // 300us
	#define HARD_WAIT_0P4MS   400e-6  // 400us
	#define SEQ_TIMEOUT_1     100e-3  // 100ms
	#define ACC_5             5 * 0.1 // 10%

	PinML Qfvi_ch_hf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_76, Cbit_77, Cbit_78, Cbit_81;

	Cbit_58 = "ssba_cbit58";
	Cbit_59 = "ssba_cbit59";
	Cbit_60 = "ssba_cbit60";
	Cbit_61 = "ssba_cbit61";
	Cbit_76 = "ssba_cbit76";
	Cbit_77 = "ssba_cbit77";
	Cbit_78 = "ssba_cbit78";
	Cbit_81 = "ssba_cbit81";

	FloatM2D Meas;
	int num_channels  = 4;

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		Qfvi_ch_hf = (smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		switch (i) {
		case 1:
			CloseCbitsAdapter (Cbit_58);
			break;
		case 2:
			CloseCbitsAdapter (Cbit_59);
			break;
		case 3:
			CloseCbitsAdapter (Cbit_60);
			break;
		case 4:
			CloseCbitsAdapter (Cbit_61);
			break;
		}
		TIME.Wait(RELAY_WAIT);

		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.WaitForCharge(Qfvi_ch_hf);
		VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		CloseCbitsAdapter (Cbit_81);
		for (int seq_num = 2; seq_num <= 4; ++seq_num)
		{
			switch (seq_num)
			{
			case 1:
				CloseCbitsAdapter (Cbit_76); //25 V - 5 ohm
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_5a"
				SEQ.BeginRecording("Pulse_Positive_5A");
					VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
					SEQ.Wait(0.0);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_5a"
				SEQ.BeginRecording("Pulse_Negative_5A");
					VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
					SEQ.Wait(0.0);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 2:
				CloseCbitsAdapter (Cbit_77); //15 V - 3 ohm
				CloseCbitsAdapter (Cbit_78);
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_5a"
				SEQ.BeginRecording("Pulse_Positive_5A");
					VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P2MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 6e-6);
					SEQ.Wait(10 * 6e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_5a"
				SEQ.BeginRecording("Pulse_Negative_5A");
					VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
					SEQ.Wait(0.0);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 6e-6);
					SEQ.Wait(10 * 6e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 3:
				CloseCbitsAdapter (Cbit_77); //10 V - 2 ohm
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_5a"
				SEQ.BeginRecording("Pulse_Positive_5A");
					VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P2MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_5a"
				SEQ.BeginRecording("Pulse_Negative_5A");
					VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
					SEQ.Wait(0.0);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 4:
				CloseCbitsAdapter (Cbit_78); //5 V - 1 ohm
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_5a"
				SEQ.BeginRecording("Pulse_Positive_5A");
					VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P2MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_5a"
				SEQ.BeginRecording("Pulse_Negative_5A");
					VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
					SEQ.Wait(0.0);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			}
			TIME.Wait(RELAY_WAIT);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("Pulse_Positive_5A");
			if (SEQ.Wait())
			{
				printf ("\nSequencer execution error\n");
				SEQ.Stop();
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 5.0);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 5.0,	Meas_curr_pos, ACC_5 );

			VI.ClearMeasurements(Qfvi_ch_hf);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("Pulse_Negative_5A");
			if (SEQ.Wait())
			{
				printf ("\nSequencer execution error\n");
				SEQ.Stop();
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -5.0);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -5.0,	Meas_curr_neg, ACC_5 );

			VI.ClearMeasurements(Qfvi_ch_hf);

			OpenCbitsAdapter (Cbit_76);
			OpenCbitsAdapter (Cbit_77);
			OpenCbitsAdapter (Cbit_78);
			TIME.Wait(RELAY_WAIT);
		}

		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);

		TIME.Wait(40e-3);

		OpenCbitsAdapter (Cbit_58);
		OpenCbitsAdapter (Cbit_59);
		OpenCbitsAdapter (Cbit_60);
		OpenCbitsAdapter (Cbit_61);
		OpenCbitsAdapter (Cbit_81);
		TIME.Wait(RELAY_WAIT);
	}
}

//Pulse test - 5A unipolar positive mode
TEST(PULSE_5A_POS)
{
	printf ("\n--- Pulse test - 5A unipolar positive mode ---\n\n");

	#define RELAY_WAIT        10e-3   // 10ms
	#define HARD_WAIT_0P2MS   200e-6  // 200us
	#define HARD_WAIT_0P4MS   400e-6  // 400us
	#define SEQ_TIMEOUT_1     100e-3  // 100ms
	#define ACC_5             5 * 0.1 // 10%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_76, Cbit_77, Cbit_78, Cbit_81;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_81 = "ssba_cbit81";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	double time_wait  = HARD_WAIT_0P2MS;
	int num_channels  = 4;
	if (is_phx) {
		num_channels = 8;
		time_wait = HARD_WAIT_0P4MS;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		Qfvi_ch_hf = (smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
		TIME.Wait(30e-3);
		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);

//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 60.0, -1.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		SEQ.DeleteAll();
		//define sequencer "Pulse_positive_5a"
		//50 V - 10 ohm for PHX
		SEQ.BeginRecording("Pulse_Positive_5A");
			VI.ForceI(Qfvi_ch_hf, 5.0, 5.0);
			SEQ.Wait(time_wait);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						CloseCbitsAdapter (Cbit_76); //40 V - 8 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						railMin = 30;
						railMax = 50;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_76); //25 V - 5 ohm
						railMin = 20;
						railMax = 40;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_77); //10 V - 2 ohm
						railMin = 5;
						railMax = 40;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_78); //5 V - 1 ohm
						railMin = 0;
						railMax = 20;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_5A");
				if (SEQ.Wait())
				{
				   	printf ("\nSequencer execution error\n");
				   	SEQ.Stop();
				}

				FloatM2D Meas_curr_pos;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 5.0);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 5.0,	Meas_curr_pos, ACC_5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 5.0);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 5.0,	Meas_curr_pos, ACC_5 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 5A unipolar negative mode
TEST(PULSE_5A_NEG)
{
	printf ("\n--- Pulse test - 5A unipolar negative mode ---\n\n");

	#define RELAY_WAIT        10e-3   // 10ms
	#define HARD_WAIT_0P2MS   200e-6  // 200us
	#define HARD_WAIT_0P4MS   400e-6  // 400us
	#define SEQ_TIMEOUT_1     100e-3  // 100ms
	#define ACC_5             5 * 0.1 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_76, Cbit_77, Cbit_78, Cbit_81;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_81 = "ssba_cbit81";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	double time_wait = HARD_WAIT_0P2MS;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
		time_wait = HARD_WAIT_0P4MS;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 1.0, -60.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);

//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 1.0, -60.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		SEQ.DeleteAll();
		//define sequencer "Pulse_negative_5a"
		//50 V - 10 ohm for PHX
		SEQ.BeginRecording("Pulse_Negative_5A");
			VI.ForceI(Qfvi_ch_hf, -5.0, 5.0);
			SEQ.Wait(time_wait);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						CloseCbitsAdapter (Cbit_76); //40 V - 8 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						railMin = -50;
						railMax = -30;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_76); //25 V - 5 ohm
						railMin = -40;
						railMax = -20;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_77); //10 V - 2 ohm
						railMin = -40;
						railMax = -5;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_78); //5 V - 1 ohm
						railMin = -20;
						railMax = 0;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Negative_5A");
				if (SEQ.Wait())
				{
				   	printf ("\nSequencer execution error\n");
				   	SEQ.Stop();
				}

				FloatM2D Meas_curr_neg;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -5.0);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -5.0,	Meas_curr_neg, ACC_5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -5.0);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -5.0,	Meas_curr_neg, ACC_5 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 3A balanced mode
#if 0
TEST(PULSE_3A_BAL)
{
	printf ("\n--- Pulse test - 3A balanced mode ---\n\n");

	#define HARD_WAIT_3MS    3e-3   // 3ms
	#define ACC_3 		 	 3 * 0.1 // 10%

	FloatM2D Meas;

	SEQ.DeleteAll();
	for(int i = 1; i <= 8; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());

		std::ostringstream smux_lf;
		smux_lf << "pin" << i << "lf" ;
		PinML Qfvi_ch_lf(smux_lf.str().c_str());

		VI.Initialize(Qfvi_ch_hf);
		VI.Initialize(Qfvi_ch_lf);
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		//30 V - 10 ohm
		SEQ.DeleteAll();
		//define sequencer "Pulse_positive_3a"
		SEQ.BeginRecording("Pulse_Positive_3A");
			VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
			SEQ.Wait(HARD_WAIT_3MS);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		//define sequencer "Pulse_negative_3a"
		SEQ.BeginRecording("Pulse_Negative_3A");
			VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
			SEQ.Wait(HARD_WAIT_3MS);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("Pulse_Positive_3A");
		if (SEQ.Wait())
		{
			printf ("\nSequencer execution error\n");
			SEQ.Stop();
		}

		FloatM2D Meas_curr_pos;
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 3.0);
		//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
		CHECK_CLOSE( 3.0,	Meas_curr_pos, ACC_3 );

		VI.ClearMeasurements(Qfvi_ch_hf);

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("Pulse_Negative_3A");
		if (SEQ.Wait())
		{
			printf ("\nSequencer execution error\n");
			SEQ.Stop();
		}

		FloatM2D Meas_curr_neg;
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -3.0);
		//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
		CHECK_CLOSE( -3.0,	Meas_curr_neg, ACC_3 );

		VI.ClearMeasurements(Qfvi_ch_hf);
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf+Qfvi_ch_lf);
		TIME.Wait(40e-3);
	}
}
#endif


//Pulse test - 3A balanced mode
TEST(PULSE_3A_BAL)
{
	if ( isQFVIx() ) {
//		printf ("\n--- Osprey SA_SQA LoadBoard does not support 3A balanced mode!!! ---\n");
		return;
	}

	printf ("\n--- Pulse test - 3A balanced mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P36MS 360e-6  // 360us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_3            3 * 0.1 // 10%

	PinML Qfvi_ch_hf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_76, Cbit_77, Cbit_78, Cbit_79, Cbit_80, Cbit_81;

	Cbit_58 = "ssba_cbit58";
	Cbit_59 = "ssba_cbit59";
	Cbit_60 = "ssba_cbit60";
	Cbit_61 = "ssba_cbit61";
	Cbit_76 = "ssba_cbit76";
	Cbit_77 = "ssba_cbit77";
	Cbit_78 = "ssba_cbit78";
	Cbit_79 = "ssba_cbit79";
	Cbit_80 = "ssba_cbit80";
	Cbit_81 = "ssba_cbit81";

	FloatM2D Meas;
	int num_channels  = 4;

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		Qfvi_ch_hf = (smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		switch (i) {
		case 1:
			CloseCbitsAdapter (Cbit_58);
			break;
		case 2:
			CloseCbitsAdapter (Cbit_59);
			break;
		case 3:
			CloseCbitsAdapter (Cbit_60);
			break;
		case 4:
			CloseCbitsAdapter (Cbit_61);
			break;
		}
		TIME.Wait(RELAY_WAIT);

		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Wait(Qfvi_ch_hf);
		VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		CloseCbitsAdapter (Cbit_81);
		for (int seq_num = 2; seq_num <= 4; ++seq_num)
		{
			switch (seq_num)
			{
			case 1:
				CloseCbitsAdapter (Cbit_76); //20 V - 6.66 ohm
				CloseCbitsAdapter (Cbit_78);
				CloseCbitsAdapter (Cbit_79);
				CloseCbitsAdapter (Cbit_80);
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_3a"
				SEQ.BeginRecording("Pulse_Positive_3A");
					VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
					SEQ.Wait(HARD_WAIT_3MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_3a"
				SEQ.BeginRecording("Pulse_Negative_3A");
					VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
					SEQ.Wait(HARD_WAIT_3MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 2:
				CloseCbitsAdapter (Cbit_76); //15 V - 5 ohm
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_3a"
				SEQ.BeginRecording("Pulse_Positive_3A");
					VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_3a"
				SEQ.BeginRecording("Pulse_Negative_3A");
					VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 3:
				CloseCbitsAdapter (Cbit_77); //10 V - 3.33 ohm
				CloseCbitsAdapter (Cbit_78);
				CloseCbitsAdapter (Cbit_79);
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_3a"
				SEQ.BeginRecording("Pulse_Positive_3A");
					VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_3a"
				SEQ.BeginRecording("Pulse_Negative_3A");
					VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			case 4:
				CloseCbitsAdapter (Cbit_78); //5 V - 1.66 ohm
				CloseCbitsAdapter (Cbit_79);
				CloseCbitsAdapter (Cbit_80);
				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_3a"
				SEQ.BeginRecording("Pulse_Positive_3A");
					VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_3a"
				SEQ.BeginRecording("Pulse_Negative_3A");
					VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
					SEQ.Wait(HARD_WAIT_0P36MS);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();
				break;
			}
			TIME.Wait(RELAY_WAIT);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_3A");
			if (SEQ.Wait())
			{
				printf ("\nSequencer execution error\n");
				SEQ.Stop();
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 3.0);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 3.0,	Meas_curr_pos, ACC_3 );

			VI.ClearMeasurements(Qfvi_ch_hf);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_3A");
			if (SEQ.Wait())
			{
				printf ("\nSequencer execution error\n");
				SEQ.Stop();
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -3.0);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -3.0,	Meas_curr_neg, ACC_3 );

			VI.ClearMeasurements(Qfvi_ch_hf);

			OpenCbitsAdapter (Cbit_76);
			OpenCbitsAdapter (Cbit_77);
			OpenCbitsAdapter (Cbit_78);
			OpenCbitsAdapter (Cbit_79);
			OpenCbitsAdapter (Cbit_80);
			TIME.Wait(RELAY_WAIT);
		}

		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);

		TIME.Wait(40e-3);

		OpenCbitsAdapter (Cbit_58);
		OpenCbitsAdapter (Cbit_59);
		OpenCbitsAdapter (Cbit_60);
		OpenCbitsAdapter (Cbit_61);
		OpenCbitsAdapter (Cbit_81);
		TIME.Wait(RELAY_WAIT);
	}
}

//Pulse test - 3A unipolar positive mode
TEST(PULSE_3A_POS)
{
	printf ("\n--- Pulse test - 3A unipolar positive mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P36MS 360e-6  // 360us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_3            3 * 0.1 // 10%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 60.0, -1.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_0P36MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_75); //55 V - 18.33 ohm
						CloseCbitsAdapter (Cbit_76);
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						railMin = 40;
						railMax = 60;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_76); //25 V - 8.33 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = 20;
						railMax = 40;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_77); //10 V - 3.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = 5;
						railMax = 25;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_78); //5 V - 1.66 ohm
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = 0;
						railMax = 20;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_3a"
				SEQ.BeginRecording("Pulse_Positive_3A");
					VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_3A");
				if (SEQ.Wait())
				{
				   	printf ("\nSequencer execution error\n");
				   	SEQ.Stop();
				}

				FloatM2D Meas_curr_pos;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 3.0);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 3.0,	Meas_curr_pos, ACC_3 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			SEQ.DeleteAll();
			//define sequencer "Pulse_positive_3a"
			//30 V - 10 ohm for PHX
			SEQ.BeginRecording("Pulse_Positive_3A");
				VI.ForceI(Qfvi_ch_hf, 3.0, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_3A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 3.0);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 3.0,	Meas_curr_pos, ACC_3 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 3A unipolar negative mode
TEST(PULSE_3A_NEG)
{
	printf ("\n--- Pulse test - 3A unipolar negative mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P36MS 360e-6  // 360us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_3            3 * 0.1 // 10%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 1.0, -60.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 1.0, -60.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////


		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_0P36MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_75); //55 V - 18.33 ohm
						CloseCbitsAdapter (Cbit_76);
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = -60;
						railMax = -40;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_76); //25 V - 8.33 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = -30;
						railMax = -20;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_77); //10 V - 3.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = -25;
						railMax = -5;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_78); //5 V - 1.66 ohm
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = -20;
						railMax = 0;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_negative_3a"
				SEQ.BeginRecording("Pulse_Negative_3A");
					VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Negative_3A");
				if (SEQ.Wait())
				{
				   	printf ("\nSequencer execution error\n");
				   	SEQ.Stop();
				}

				FloatM2D Meas_curr_neg;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -3.0);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -3.0,	Meas_curr_neg, ACC_3 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//30 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_negative_3a"
			SEQ.BeginRecording("Pulse_Negative_3A");
				VI.ForceI(Qfvi_ch_hf, -3.0, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_3A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -3.0);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -3.0,	Meas_curr_neg, ACC_3 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 1.5A balanced mode
TEST(PULSE_1P5A_BAL)
{
	printf ("\n--- Pulse test - 1.5A balanced mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P6MS  600e-6  // 600us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_1p5          1.5 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_85;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_85 = "ssba_cbit85";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		//need to change the rails ??
		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
		TIME.Wait(30e-3);
		//only after switching the rails are set ??
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_3MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						CloseCbitsAdapter (Cbit_75); //20 V - 13.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						break;
					case 2:
						CloseCbitsAdapter (Cbit_76); //15 V - 10 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_85);
						break;
					case 3:
						CloseCbitsAdapter (Cbit_76); //10 V - 6.66 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						break;
					case 4:
						time_wait = HARD_WAIT_0P6MS;
						CloseCbitsAdapter (Cbit_77); //5 V - 3.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_1p5a"
				SEQ.BeginRecording("Pulse_Positive_1p5A");
					VI.ForceI(Qfvi_ch_hf, 1.5, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_1p5a"
				SEQ.BeginRecording("Pulse_Negative_1p5A");
					VI.ForceI(Qfvi_ch_hf, -1.5, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.WaitForCharge(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_1p5A");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				FloatM2D Meas_curr_pos;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 1.5);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 1.5,	Meas_curr_pos, ACC_1p5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				//Execute sequence
				VI.WaitForCharge(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Negative_1p5A");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				FloatM2D Meas_curr_neg;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -1.5);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -1.5,	Meas_curr_neg, ACC_1p5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_85);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//15 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_positive_1p5a"
			SEQ.BeginRecording("Pulse_Positive_1p5A");
				VI.ForceI(Qfvi_ch_hf, 1.5, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//define sequencer "Pulse_negative_1p5a"
			SEQ.BeginRecording("Pulse_Negative_1p5A");
				VI.ForceI(Qfvi_ch_hf, -1.5, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_1p5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 1.5);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 1.5,	Meas_curr_pos, ACC_1p5 );

			VI.ClearMeasurements(Qfvi_ch_hf);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_1p5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -1.5);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -1.5,	Meas_curr_neg, ACC_1p5 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 1.5A unipolar positive mode
TEST(PULSE_1P5A_POS)
{
	printf ("\n--- Pulse test - 1.5A unipolar positive mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P6MS  600e-6  // 600us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_1p5          1.5 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_82, Cbit_85;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_82 = "ssba_cbit82";
		Cbit_85 = "ssba_cbit85";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 60.0, -1.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_0P6MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_82); //60 V - 40 ohm
						railMin = 40;
						railMax = 60;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_75); //25 V - 16.66 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						CloseCbitsAdapter (Cbit_85);
						railMin = 20;
						railMax = 35;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_76); //10 V - 6.66 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = 5;
						railMax = 20;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_77); //5 V - 3.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = 0;
						railMax = 15;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_1p5a"
				SEQ.BeginRecording("Pulse_Positive_1p5A");
					VI.ForceI(Qfvi_ch_hf, 1.5, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_1p5A");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				FloatM2D Meas_curr_pos;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 1.5);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 1.5,	Meas_curr_pos, ACC_1p5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_81);
				OpenCbitsAdapter (Cbit_82);
				OpenCbitsAdapter (Cbit_85);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//15 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_positive_1p5a"
			SEQ.BeginRecording("Pulse_Positive_1p5A");
				VI.ForceI(Qfvi_ch_hf, 1.5, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_1p5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_pos;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 1.5);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 1.5,	Meas_curr_pos, ACC_1p5 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 1.5A unipolar negative mode
TEST(PULSE_1P5A_NEG)
{
	printf ("\n--- Pulse test - 1.5A unipolar negative mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_0P6MS  600e-6  // 600us
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACC_1p5          1.5 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_82, Cbit_85;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_82 = "ssba_cbit82";
		Cbit_85 = "ssba_cbit85";
	}

	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 1.0, -60.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 1.0, -60.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_0P6MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_82); //60 V - 40 ohm
						railMin = -60;
						railMax = -40;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_75); //25 V - 16.66 ohm
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						CloseCbitsAdapter (Cbit_85);
						railMin = -35;
						railMax = -20;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_76); //10 V - 6.66 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = -20;
						railMax = -5;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_77); //5 V - 3.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = -15;
						railMax = 0;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_1p5a"
				SEQ.BeginRecording("Pulse_Negative_1p5A");
					VI.ForceI(Qfvi_ch_hf, -1.5, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Negative_1p5A");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				FloatM2D Meas_curr_neg;
				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -1.5);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -1.5,	Meas_curr_neg, ACC_1p5 );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_81);
				OpenCbitsAdapter (Cbit_82);
				OpenCbitsAdapter (Cbit_85);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//15 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_negative_1p5a"
			SEQ.BeginRecording("Pulse_Negative_1p5A");
				VI.ForceI(Qfvi_ch_hf, -1.5, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_1p5A");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			FloatM2D Meas_curr_neg;
			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -1.5);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -1.5,	Meas_curr_neg, ACC_1p5 );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 750mA balanced mode
TEST(PULSE_750mA_BAL)
{
	printf ("\n--- Pulse test - 750mA balanced mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_2MS    2e-3    // 2ms
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACCURACY         0.75 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_74, Cbit_75, Cbit_76, Cbit_77, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_82, Cbit_83;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit74";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_77 = "ssba_cbit77";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_82 = "ssba_cbit82";
		Cbit_83 = "ssba_cbit83";
	}

	FloatM2D Meas_curr_pos;
	FloatM2D Meas_curr_neg;
	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		//need to change the rails ??
		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
		TIME.Wait(30e-3);
		//only after switching the rails are set ??
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 25.0, -25.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);

		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			CloseCbitsAdapter (Cbit_81);
			for (int seq_num = 2; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_3MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_0P6MS;
						CloseCbitsAdapter (Cbit_74); //25 V - 33.33 ohm
						CloseCbitsAdapter (Cbit_75);
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						break;
					case 2:
						CloseCbitsAdapter (Cbit_75); //15 V - 20 ohm
						CloseCbitsAdapter (Cbit_76);
						CloseCbitsAdapter (Cbit_77);
						CloseCbitsAdapter (Cbit_78);
						break;
					case 3:
						CloseCbitsAdapter (Cbit_75); //10 V - 13.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						break;
					case 4:
						time_wait = HARD_WAIT_2MS;
						CloseCbitsAdapter (Cbit_76); //5 V - 6.67 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_750ma"
				SEQ.BeginRecording("Pulse_Positive_750mA");
					VI.ForceI(Qfvi_ch_hf, 0.75, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//define sequencer "Pulse_negative_750ma"
				SEQ.BeginRecording("Pulse_Negative_750mA");
					VI.ForceI(Qfvi_ch_hf, -0.75, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.WaitForCharge(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_750mA");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 0.75);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 0.75,	Meas_curr_pos, ACCURACY );

				//Execute sequence
				VI.WaitForCharge(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Negative_750mA");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -0.75);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -0.75,	Meas_curr_neg, ACCURACY );

				VI.ClearMeasurements(Qfvi_ch_hf);

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_77);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_82);
				OpenCbitsAdapter (Cbit_83);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//7.5 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_positive_750ma"
			SEQ.BeginRecording("Pulse_Positive_750mA");
				VI.ForceI(Qfvi_ch_hf, 0.75, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//define sequencer "Pulse_negative_750ma"
			SEQ.BeginRecording("Pulse_Negative_750mA");
				VI.ForceI(Qfvi_ch_hf, -0.75, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_750mA");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 0.75);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 0.75,	Meas_curr_pos, ACCURACY );

			VI.ClearMeasurements(Qfvi_ch_hf);

			//Execute sequence
			VI.WaitForCharge(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_750mA");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -0.75);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -0.75,	Meas_curr_neg, ACCURACY );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			OpenCbitsAdapter (Cbit_81);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 750mA unipolar positive mode
TEST(PULSE_750mA_POS)
{
	printf ("\n--- Pulse test - 750mA unipolar positive mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_2MS    2e-3    // 2ms
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACCURACY         0.75 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_74, Cbit_75, Cbit_76, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_82, Cbit_83;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_82 = "ssba_cbit82";
		Cbit_83 = "ssba_cbit83";
	}

	FloatM2D Meas_curr_pos;
	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 60.0, -1.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf);
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 60.0, -1.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_2MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_82); //60 V - 80 ohm
						CloseCbitsAdapter (Cbit_83);
						railMin = 40;
						railMax = 60;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_82); //30V - 40 ohm
						railMin = 20;
						railMax = 40;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_75); //10 V - 13.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = 0;
						railMax = 20;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_76); //5 V - 6.67 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = 0;
						railMax = 15;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_positive_750ma"
				SEQ.BeginRecording("Pulse_Positive_750mA");
					VI.ForceI(Qfvi_ch_hf, 0.75, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT_1);
				SEQ.Start("Pulse_Positive_750mA");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 0.75);
				//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
				CHECK_CLOSE( 0.75,	Meas_curr_pos, ACCURACY );

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_81);
				OpenCbitsAdapter (Cbit_82);
				OpenCbitsAdapter (Cbit_83);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//7.5 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_positive_750ma"
			SEQ.BeginRecording("Pulse_Positive_750mA");
				VI.ForceI(Qfvi_ch_hf, 0.75, 5.0);
				SEQ.Wait(HARD_WAIT_3MS);
				VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
				SEQ.Wait(10 * 8e-6);
				VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Positive_750mA");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_pos, 0.75);
			//IO.Print (IO.Stdout, "I Meas_Pos: %10.6fA \n", Meas_curr_pos);
			CHECK_CLOSE( 0.75,	Meas_curr_pos, ACCURACY );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			TIME.Wait(RELAY_WAIT);
		}
	}
}

//Pulse test - 750mA unipolar negative mode
TEST(PULSE_750mA_NEG)
{
	printf ("\n--- Pulse test - 750mA unipolar negative mode ---\n\n");

	#define RELAY_WAIT       10e-3   // 10ms
	#define HARD_WAIT_2MS    2e-3    // 2ms
	#define HARD_WAIT_3MS    3e-3    // 3ms
	#define SEQ_TIMEOUT_1    100e-3  // 100ms
	#define ACCURACY         0.75 * 0.05 // 5%

	PinML Qfvi_ch_hf;
	PinML Qfvi_ch_lf;
	PinML Cbit_58, Cbit_59, Cbit_60, Cbit_61;
	PinML Cbit_74, Cbit_75, Cbit_76, Cbit_78;
	PinML Cbit_79, Cbit_80, Cbit_81, Cbit_82, Cbit_83;

	bool is_phx = isQFVIx();
	if (!is_phx)
	{
		Cbit_58 = "ssba_cbit58";
		Cbit_59 = "ssba_cbit59";
		Cbit_60 = "ssba_cbit60";
		Cbit_61 = "ssba_cbit61";
		Cbit_75 = "ssba_cbit75";
		Cbit_76 = "ssba_cbit76";
		Cbit_78 = "ssba_cbit78";
		Cbit_79 = "ssba_cbit79";
		Cbit_80 = "ssba_cbit80";
		Cbit_81 = "ssba_cbit81";
		Cbit_82 = "ssba_cbit82";
		Cbit_83 = "ssba_cbit83";
	}

	FloatM2D Meas_curr_neg;
	FloatM2D Meas;
	bool Sequencer_Execution_Error;
	int num_channels = 4;
	if (is_phx) {
		num_channels = 8;
	}

	SEQ.DeleteAll();
	for(int i = 1; i <= num_channels; ++i)
	{
		std::ostringstream smux_hf;
		smux_hf << "pin" << i << "hf" ;
		PinML Qfvi_ch_hf(smux_hf.str().c_str());
		VI.Initialize(Qfvi_ch_hf);

		if (is_phx) {
			std::ostringstream smux_lf;
			smux_lf << "pin" << i << "lf" ;
			Qfvi_ch_lf = (smux_lf.str().c_str());
			VI.Initialize(Qfvi_ch_lf);
		}

		if (!is_phx) {
			switch (i) {
				case 1:
					CloseCbitsAdapter (Cbit_58);
					break;
				case 2:
					CloseCbitsAdapter (Cbit_59);
					break;
				case 3:
					CloseCbitsAdapter (Cbit_60);
					break;
				case 4:
					CloseCbitsAdapter (Cbit_61);
					break;
			}
			TIME.Wait(RELAY_WAIT);
		}
		TIME.Wait(50e-3);

		VI.SetRailsV(Qfvi_ch_hf, 1.0, -60.0);
//??		TIME.Wait(30e-3);

		VI.Wait(Qfvi_ch_hf); //wait for qfvi Qfvi_ch_hf rails ready
		if (is_phx)
			VI.Connect(Qfvi_ch_hf+Qfvi_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(Qfvi_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(Qfvi_ch_hf, 1.0, -60.0);

		VI.SetBandwidth(Qfvi_ch_hf, 80e3);
		VI.Gate(Qfvi_ch_hf, VI_GATE_ON);
		VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
		////////////////////Measurement correction////////////////////////////////
		VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
		VI.ReadMeasureSamples(Qfvi_ch_hf, Meas, 0.0);
		//////////////////////////////////////////////////////////////////////////

		if (!is_phx) {
			for (int seq_num = 1; seq_num <= 4; ++seq_num)
			{
				double time_wait = HARD_WAIT_2MS;
				double railMin, railMax;
				switch (seq_num)
				{
					case 1:
						time_wait = HARD_WAIT_3MS;
						CloseCbitsAdapter (Cbit_82); //60 V - 80 ohm
						CloseCbitsAdapter (Cbit_83);
						railMin = -60;
						railMax = -40;
						break;
					case 2:
						CloseCbitsAdapter (Cbit_82); //30V - 40 ohm
						railMin = -40;
						railMax = -20;
						break;
					case 3:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_75); //10 V - 13.33 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						railMin = -20;
						railMax = 0;
						break;
					case 4:
						CloseCbitsAdapter (Cbit_81);
						CloseCbitsAdapter (Cbit_76); //5 V - 6.67 ohm
						CloseCbitsAdapter (Cbit_78);
						CloseCbitsAdapter (Cbit_79);
						CloseCbitsAdapter (Cbit_80);
						railMin = -15;
						railMax = 0;
						break;
				}
				TIME.Wait(RELAY_WAIT);

				SEQ.DeleteAll();
				//define sequencer "Pulse_negative_750ma"
				SEQ.BeginRecording("Pulse_Negative_750mA");
					VI.ForceI(Qfvi_ch_hf, -0.75, 5.0);
					SEQ.Wait(time_wait);
					VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
					SEQ.Wait(10 * 8e-6);
					VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
				SEQ.EndRecording();

				//Execute sequence
				VI.SetRailsV( Qfvi_ch_hf, railMax, railMin );
				VI.Wait(Qfvi_ch_hf);
				SEQ.SetTimeout(SEQ_TIMEOUT);
				SEQ.Start("Pulse_Negative_750mA");
				if (SEQ.Wait())
				{
					printf ("\nSequencer execution error\n");
					SEQ.Stop();
				}

				VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -0.75);
				//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
				CHECK_CLOSE( -0.75,	Meas_curr_neg, ACCURACY );

				OpenCbitsAdapter (Cbit_75);
				OpenCbitsAdapter (Cbit_76);
				OpenCbitsAdapter (Cbit_78);
				OpenCbitsAdapter (Cbit_79);
				OpenCbitsAdapter (Cbit_80);
				OpenCbitsAdapter (Cbit_81);
				OpenCbitsAdapter (Cbit_82);
				OpenCbitsAdapter (Cbit_83);
				TIME.Wait(RELAY_WAIT);
			}
		} else {

			//7.5 V - 10 ohm
			SEQ.DeleteAll();
			//define sequencer "Pulse_negative_750ma"
			SEQ.BeginRecording("Pulse_Negative_750mA");
			VI.ForceI(Qfvi_ch_hf, -0.75, 5.0);
			SEQ.Wait(HARD_WAIT_3MS);
			VI.StartMeasure(Qfvi_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 8e-6);
			SEQ.Wait(10 * 8e-6);
			VI.ForceI(Qfvi_ch_hf, 0.0, 5.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.Wait(Qfvi_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("Pulse_Negative_750mA");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(Qfvi_ch_hf, Qfvi_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureSamples(Qfvi_ch_hf, Meas_curr_neg, -0.75);
			//IO.Print (IO.Stdout, "I Meas_Neg: %10.6fA \n", Meas_curr_neg);
			CHECK_CLOSE( -0.75,	Meas_curr_neg, ACCURACY );

			VI.ClearMeasurements(Qfvi_ch_hf);
		}
		TIME.Wait(20e-3);

		//TURNING OFF QFVI
		VI.SetRailsV(Qfvi_ch_hf, 25.0, -25.0);
		VI.Gate(Qfvi_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch_hf);
		if (is_phx)
			VI.Disconnect(Qfvi_ch_lf);
		TIME.Wait(40e-3);
		if (!is_phx) {
			OpenCbitsAdapter (Cbit_58);
			OpenCbitsAdapter (Cbit_59);
			OpenCbitsAdapter (Cbit_60);
			OpenCbitsAdapter (Cbit_61);
			TIME.Wait(RELAY_WAIT);
		}
	}
}
