#include <RunTimeData.hxx>
//#include "Chicklet.h"
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "PhxXAdapterUtils.h"
#include "SDU.h"

#include "support_lib/include/system/CbitCtrl.h"
#include "manager/TesterBusIf.h"

using namespace LTXC;

#define		VOLTAGE_STACKINg
#define		CURRENT_GANGING
#define		TRANSIENT_DETECT_VOLTAGE_STACKING
#define		TRANSIENT_DETECT_CURRENT_GANGING

#define		SEQ_TIMEOUT    30e-3  // 30ms
#define		RELAY_WAIT     10e-3  // 10ms
#define		SEQ_TIMEOUT_1 100e-3  // 100ms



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

	void resetOnSequencerError(PinML &master_ch_hf, PinML &master_ch_lf)
	{
		SEQ.Stop();

		VI.ForceI(master_ch_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);
		printf ("\nSequencer execution error\n");
		VI.ClearMeasurements(master_ch_hf);
		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
	}

	void resetOnSequencerErrorTD(PinML &master_ch_hf, PinML &master_ch_lf, PinML &pinCbit)
	{
		using namespace LTXC::SDU::SEG1::SDU;
        IntS imaMod(SYS.GetIMAModuleNumber());
        int SDUSlot((imaMod == 0) ? 0: 32);
		SEQ.Stop();

		VI.ForceI(master_ch_hf, 0.0);
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);
		printf ("\nSequencer execution error\n");
		VI.ClearMeasurements(master_ch_hf);
		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
		CBIT.Open(pinCbit);

		//disable 5V power
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE);
	}

	void resetOnSequencerErrorTD_V(PinML &master_ch_hf, PinML &master_ch_lf)
	{
		SEQ.Stop();

		VI.ForceV(master_ch_hf, 0.0);
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);
		printf ("\nSequencer execution error\n");
		VI.ClearMeasurements(master_ch_hf);
		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
	}
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) +  // Osprey
                                             UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
}

#ifdef	VOLTAGE_STACKINg
//Voltage stacking
TEST(Voltage_Stacking)
{
	printf ("\n--- Voltage Stacking Test ---\n\n");

	PinML master_ch_hf, master_ch_lf;
	PinML alone_ch_hf, alone_ch_lf;

	#define CASE1_TARGET 200.0 //volt
	#define CASE2_TARGET 150.0
	#define CASE3_TARGET 100.0
	#define CASE4_TARGET 30.0
	FloatM1D  v_master_chan, v_alone_chan;
	FloatM1D  i_master_chan, i_alone_chan;

// XSeries
	PinML CBIT_52, CBIT_53, CBIT_54;
	PinML CBIT_55, CBIT_56, CBIT_57;

	#define CASE1_TARGET_X 198.0 //volt
	#define CASE2_TARGET_X 149.0
	#define CASE3_TARGET_X 99.0
	#define CASE4_TARGET_X 50.0
	FloatM2D  v_chan1, v_chan3, v_chan4, v_chan13;
	FloatM2D  i_chan1, i_chan3, i_chan4, i_chan13;
//
	//CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial(the same for chan 5,6,7,8)
//	printf( "\t #### CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial(the same for chan 5,6,7,8)\n" );

	bool is_phx = isQFVIx();
	int num_channels  = 5;
	if (!is_phx)
	{
		printf( "\t #### CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial\n" );
		CBIT_52 = "mcbit52";
		CBIT_53 = "mcbit53";
		CBIT_54 = "mcbit54";
		CBIT_55 = "mcbit55";
		CBIT_56 = "mcbit56";
		CBIT_57 = "mcbit57";
		CloseCbitsAdapter (CBIT_53);
		CloseCbitsAdapter (CBIT_55);
		CloseCbitsAdapter (CBIT_56);
		CloseCbitsAdapter (CBIT_57);
		TIME.Wait(10e-3);
		num_channels = 4;
	} else
		printf( "\t #### CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial(the same for chan 5,6,7,8)\n" );

	for (int i = 1; i <= num_channels; i+=4)
	{
		if (is_phx)
		{
			std::ostringstream master_hf;
			master_hf << "voltage1_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "voltage1_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();
		} else {
			std::ostringstream master_hf;
			master_hf << "pin" << i ;
			master_ch_hf = master_hf.str().c_str();
		}
		
		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 240.0, 5.0);
		TIME.Wait(30e-3);

		if (is_phx)
			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(master_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetRailsV(master_ch_hf, 210.0, -1.0);
		//	TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);

		VI.SetBandwidth(master_ch_hf, 80e3);
		TIME.Wait(1e-3);

		if (!is_phx)
		{
			VI.Gate(master_ch_hf, VI_GATE_ON);
			////////////////////Measurement correction////////////////////////////////
			FloatM1D Meas;
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 5, 8e-6);
			VI.ReadMeasureAverage(master_ch_hf, Meas, 0.0);
			//////////////////////////////////////////////////////////////////////////

			SEQ.DeleteAll();
			//define sequencer "FV_198V_MV"
			SEQ.BeginRecording("FV_198V_MV");
				VI.ForceV(master_ch_hf, CASE1_TARGET_X);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 240.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//define sequencer "FV_198V_MI"
			SEQ.BeginRecording("FV_198V_MI");
				VI.ForceV(master_ch_hf, CASE1_TARGET_X);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_198V_MV");
			if (SEQ.Wait())
			{
				printf ("\nFV_198V_MV Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, v_chan1, 198.0);
			//IO.Print (IO.Stdout, "V chan1: %10.6fV \n", v_chan1);
			CHECK_CLOSE( 198.0,	v_chan1, 10.0 );
			VI.ClearMeasurements(master_ch_hf);

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_198V_MI");
			if (SEQ.Wait())
			{
				printf ("\nFV_198V_MI Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, i_chan1, 4.5);
			//IO.Print (IO.Stdout, "I chan1: %10.6fA \n", i_chan1);
			CHECK_CLOSE( 4.5,	i_chan1, 0.6 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);

			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			VI.Disconnect(master_ch_hf);
			TIME.Wait(2.0);
		} else {
			VI.ForceV(master_ch_hf, CASE1_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 240.0, 10, 5.1e-6);
			VI.Wait(master_ch_hf);

			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 200.0);
			//IO.Print (IO.Stdout, "V master chan: %10.6fV \n", v_master_chan);
			CHECK_CLOSE( 200.0,	v_master_chan, 10.0 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(30e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(master_ch_hf, CASE1_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 1.0, 10, 5.1e-6);
			VI.Wait(master_ch_hf);

			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 0.05);
			//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
			CHECK_CLOSE( 0.05,	i_master_chan, 0.005 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(30e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}

	//CASE 2 : Chan1 Master and Chan 2,3 Slaves in serial(the same for chan 5,6,7)
	if (!is_phx)
	{
		printf( "\t #### CASE 2 : Chan1 Master and Chan 2,3 Slaves in serial\n" );
		OpenCbitsAdapter  (CBIT_55);
		CloseCbitsAdapter (CBIT_54);
		TIME.Wait(10e-3);
	} else
		printf( "\t #### CASE 2 : Chan1 Master and Chan 2,3 Slaves in serial(the same for chan 5,6,7)\n" );

	for (int i = 1; i <= num_channels; i+=4)
	{
		if (is_phx)
		{
			std::ostringstream master_hf;
			master_hf << "voltage2_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "voltage2_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();
		} else {
			std::ostringstream master_hf;
			master_hf << "pin" << i ;
			master_ch_hf = master_hf.str().c_str();
		}

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 180.0, 5.0);
		if (is_phx)
			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(master_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
//		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetRailsV(master_ch_hf, 160.0, -1.0);
		//	TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);
		TIME.Wait(2e-3);
		VI.SetBandwidth(master_ch_hf, 80e3);

		if (!is_phx)
		{
			VI.Gate(master_ch_hf, VI_GATE_ON);

			//define sequencer "FV_149V_MV"
			SEQ.BeginRecording("FV_149V_MV");
				VI.ForceV(master_ch_hf, CASE2_TARGET_X);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 180.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//define sequencer "FV_149V_MI"
			SEQ.BeginRecording("FV_149V_MI");
				VI.ForceV(master_ch_hf, CASE2_TARGET_X);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_149V_MV");
			if (SEQ.Wait())
			{
				printf ("\nFV_149V_MV Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, v_chan1, 149.0);
			//IO.Print (IO.Stdout, "V chan1: %10.6fA \n", v_chan1);
			CHECK_CLOSE( 149.0,	v_chan1, 7.45 );
			VI.ClearMeasurements(master_ch_hf);

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_149V_MI");
			if (SEQ.Wait())
			{
				printf ("\nFV_149V_MI Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, i_chan1, 4.5);
			//IO.Print (IO.Stdout, "I chan1: %10.6fA \n", i_chan1);
			CHECK_CLOSE( 4.5,	i_chan1, 0.6 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);

			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			VI.Disconnect(master_ch_hf);
			TIME.Wait(2.0);

		} else {
			VI.ForceV(master_ch_hf, CASE2_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 180.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 150.0);
			//IO.Print (IO.Stdout, "V master chan: %10.6fA \n", v_master_chan);
			CHECK_CLOSE( 150.0,	v_master_chan, 7.5 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(master_ch_hf, CASE2_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 0.05);
			//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
			CHECK_CLOSE( 0.05,	i_master_chan, 0.005 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}

	//CASE 3 : Chan3 Master and Chan4 Slave in serial(the same for Chan5 and 6)
	if (is_phx)
	{
		printf( "\t #### CASE 3 : Chan3 Master and Chan4 Slave in serial(the same for Chan5 and 6)\n" );
		for (int i = 3; i < 6; i+=2)
		{
			std::ostringstream master_hf;
			master_hf << "voltage3_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "voltage3_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();

			VI.Initialize(master_ch_hf);
			TIME.Wait(50e-3);

			VI.SetConfigIndependent(master_ch_hf);
			VI.SetConfig(master_ch_hf, 120.0, 5.0);
			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
			TIME.Wait(RELAY_WAIT);

			VI.SetRailsV(master_ch_hf, 110.0, -1.0);
			//	TIME.Wait(30e-3);
			VI.SetClampsI(master_ch_hf, 5.0, -5.0);
			VI.Wait(master_ch_hf);
			TIME.Wait(2e-3);

			VI.SetBandwidth(master_ch_hf, 80e3);

			VI.ForceV(master_ch_hf, CASE3_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 120.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 100.0);
			//IO.Print (IO.Stdout, "V master chan: %10.6fA \n", v_master_chan);
			CHECK_CLOSE( 100.0, v_master_chan, 5.0 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(master_ch_hf, CASE3_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 0.05);
			//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
			CHECK_CLOSE( 0.05, i_master_chan, 0.005 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	} else { // XSeries
		printf( "\t #### CASE 3 : Chan1 Master, Chan2 Slaves AND Chan3 Master, Chan4 Slave\n" );
		OpenCbitsAdapter  (CBIT_53);
		OpenCbitsAdapter  (CBIT_54);
		CloseCbitsAdapter (CBIT_52);
		CloseCbitsAdapter (CBIT_55);
		TIME.Wait(10e-3);

		PinML master_ch_hf("pin1") ;
		PinML Qfvi_ch3("pin3") ;
		PinML master_ch_hf3("pin1+pin3") ;

		VI.Initialize(Qfvi_ch3);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf3, 120.0, 5.0);
		VI.SetRailsV(master_ch_hf3, 110.0, -1.0);
		VI.Wait(master_ch_hf3);
		VI.SetClampsI(master_ch_hf3, 5.0, -5.0);
		TIME.Wait(2e-3);

		VI.Connect(master_ch_hf3, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetBandwidth(master_ch_hf3, 80e3);
		VI.Gate(master_ch_hf3, VI_GATE_ON);

		//define sequencer "FV_99V_MV"
		SEQ.BeginRecording("FV_99V_MV");
			VI.ForceV(master_ch_hf3, CASE3_TARGET_X);
			VI.StartMeasure(master_ch_hf3, VI_MEASURE_V, VI_MEASURE_SAMPLES, 120.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceV(master_ch_hf3, 0.0);
		SEQ.EndRecording();

		//define sequencer "FV_99V_MI"
		SEQ.BeginRecording("FV_99V_MI");
			VI.ForceV(master_ch_hf3, CASE3_TARGET_X);
			VI.StartMeasure(master_ch_hf3, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceV(master_ch_hf3, 0.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(master_ch_hf3);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FV_99V_MV");
		if (SEQ.Wait())
		{
			printf ("\nFV_99V_MV Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(master_ch_hf3, v_chan13, 99.0);
		//IO.Print (IO.Stdout, "V chan1: %10.6fA \n", v_chan1);
		CHECK_CLOSE( 99.0, v_chan13, 5.0 );
		VI.ClearMeasurements(master_ch_hf3);

		//Execute sequence
		VI.WaitForCharge(master_ch_hf3);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FV_99V_MI");
		if (SEQ.Wait())
		{
			printf ("\nFV_99V_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(master_ch_hf3, i_chan13, 4.5);
		//IO.Print (IO.Stdout, "I chan1: %10.6fA \n", i_chan13);
		CHECK_CLOSE( 4.5, i_chan13, 0.6 );
		VI.ClearMeasurements(master_ch_hf3);
		TIME.Wait(2.5e-3);

		VI.Gate(master_ch_hf3, VI_GATE_OFF_HIZ);
		VI.Disconnect(master_ch_hf3);
		TIME.Wait(2.0);
		// added by Levon
		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfigIndependent(Qfvi_ch3);
	}

	//CASE 4 : Chan1 Master, Chan2,3 Slaves in series and Chan4 alone (same for chan5,6,7,8)
	if (!is_phx)
	{
		printf( "\t #### CASE 4 : Chan1 Master, Chan2,3 Slaves in series and Chan4 alone\n" );
		OpenCbitsAdapter  (CBIT_52);
		OpenCbitsAdapter  (CBIT_55);
		CloseCbitsAdapter (CBIT_53);
		CloseCbitsAdapter (CBIT_54);
		TIME.Wait(10e-3);
	} else
		printf( "\t #### CASE 4 : Chan1 Master, Chan2,3 Slaves in series and Chan4 alone (same for chan5,6,7,8)\n" );

	for (int i = 1; i <= num_channels; i+=4)
	{
		if (is_phx)
		{
			std::ostringstream master_hf;
			master_hf << "voltage2_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "voltage2_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();

			std::ostringstream alone_hf;
			alone_hf << "voltage2_pin" << i + 3 << "hf" ;
			alone_ch_hf = alone_hf.str().c_str();

			std::ostringstream alone_lf;
			alone_lf << "voltage2_pin" << i + 3 << "lf" ;
			alone_ch_lf = alone_lf.str().c_str();
		} else {
			std::ostringstream master_hf;
			master_hf << "pin" << i ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream alone_hf;
			alone_hf << "pin" << i + 3 ;
			alone_ch_hf = alone_hf.str().c_str();
		}


		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfigIndependent(alone_ch_hf);

		VI.SetConfig(master_ch_hf, 180.0, 5.0);
		if (is_phx)
		{
			VI.Connect(master_ch_hf+ master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Connect(alone_ch_hf + alone_ch_lf,  VI_TO_DUT, VI_MODE_REMOTE);
		} else {
			VI.Connect(master_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Connect(alone_ch_hf,  VI_TO_DUT, VI_MODE_REMOTE);
		}
		TIME.Wait(RELAY_WAIT);

		VI.SetRailsV(master_ch_hf, 160.0, -1.0);
		VI.SetRailsV(alone_ch_hf, 60.0, -1.0);
		//	TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.SetClampsI(alone_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);
		TIME.Wait(2e-3);

		VI.SetBandwidth(master_ch_hf, 80e3);
		VI.SetBandwidth(alone_ch_hf, 80e3);

		if (!is_phx)
		{
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.Gate(alone_ch_hf, VI_GATE_ON);

			//define sequencer "FV_50V_MV"
			SEQ.BeginRecording("FV_50V_MV");
				VI.ForceV(alone_ch_hf, CASE4_TARGET_X);
				VI.StartMeasure(alone_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(alone_ch_hf, 0.0);
			SEQ.EndRecording();

			//define sequencer "FV_50V_MI"
			SEQ.BeginRecording("FV_50V_MI");
				VI.ForceV(alone_ch_hf, CASE4_TARGET_X);
				VI.StartMeasure(alone_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceV(alone_ch_hf, 0.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_149V_MV");
			if (SEQ.Wait())
			{
				printf ("\nFV_149V_MV Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, v_chan1, 149.0);
			//IO.Print (IO.Stdout, "V chan1: %10.6fA \n", v_chan1);
			CHECK_CLOSE( 149.0,	v_chan1, 7.45 );
			VI.ClearMeasurements(master_ch_hf);

			//Execute sequence
			VI.WaitForCharge(alone_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_50V_MV");
			if (SEQ.Wait())
			{
				printf ("\nFV_50V_MV Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(alone_ch_hf, v_chan4, 50.0);
			//IO.Print (IO.Stdout, "V chan4: %10.6fA \n", v_chan4);
			CHECK_CLOSE( 50.0,	v_chan4, 2.5 );
			VI.ClearMeasurements(alone_ch_hf);

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_149V_MI");
			if (SEQ.Wait())
			{
				printf ("\nFV_149V_MI Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, i_chan1, 4.5);
			//IO.Print (IO.Stdout, "I chan1: %10.6fA \n", i_chan1);
			CHECK_CLOSE( 4.5,	i_chan1, 0.6 );
			VI.ClearMeasurements(master_ch_hf);

			//Execute sequence
			VI.WaitForCharge(alone_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FV_50V_MI");
			if (SEQ.Wait())
			{
				printf ("\nFV_50V_MI Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(alone_ch_hf, i_chan4, 4.5);
			//IO.Print (IO.Stdout, "I chan4: %10.6fA \n", i_chan4);
			CHECK_CLOSE( 4.5,	i_chan4, 0.6 );
			VI.ClearMeasurements(alone_ch_hf);
			TIME.Wait(2.5e-3);

			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			VI.Gate(alone_ch_hf, VI_GATE_OFF_HIZ);
			VI.Disconnect(master_ch_hf);
			VI.Disconnect(alone_ch_hf);

			OpenCbitsAdapter  (CBIT_53);
			OpenCbitsAdapter  (CBIT_54);
			OpenCbitsAdapter  (CBIT_56);
			OpenCbitsAdapter  (CBIT_57);
			TIME.Wait(2.0);

		} else {

			VI.ForceV(master_ch_hf, CASE2_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 180.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 150.0);
			//IO.Print (IO.Stdout, "V master chan: %10.6fA \n", v_master_chan);
			CHECK_CLOSE( 150.0,	v_master_chan, 7.5 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(master_ch_hf, CASE2_TARGET);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(master_ch_hf);
			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 0.05);
			//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
			CHECK_CLOSE( 0.05,	i_master_chan, 0.005 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(alone_ch_hf, CASE4_TARGET);
			VI.Gate(alone_ch_hf, VI_GATE_ON);
			VI.StartMeasure(alone_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(alone_ch_hf);
			VI.ReadMeasureAverage(alone_ch_hf, v_alone_chan, 30.0);
			//IO.Print (IO.Stdout, "V alone chan: %10.6fA \n", v_alone_chan);
			CHECK_CLOSE( 30.0,	v_alone_chan, 1.5 );
			VI.ClearMeasurements(alone_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(alone_ch_hf, 0.0);
			VI.Gate(alone_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(alone_ch_hf, CASE4_TARGET);
			VI.Gate(alone_ch_hf, VI_GATE_ON);
			VI.StartMeasure(alone_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			TIME.Wait(10 * 5.1e-6);

			VI.WaitForCharge(alone_ch_hf);
			VI.ReadMeasureAverage(alone_ch_hf, i_alone_chan, 0.5);
			//IO.Print (IO.Stdout, "I alone chan: %10.6fA \n", i_alone_chan);
			CHECK_CLOSE( 0.5,	i_alone_chan, 0.05 );
			VI.ClearMeasurements(alone_ch_hf);
			TIME.Wait(2.5e-3);
			VI.ForceV(alone_ch_hf, 0.0);
			VI.Gate(alone_ch_hf, VI_GATE_OFF_HIZ);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.Disconnect(alone_ch_hf+alone_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			VI.SetConfigIndependent(alone_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}
	printf ("\n");
}
#endif


#ifdef	CURRENT_GANGING
//Current ganging
TEST(Current_Ganging)
{
	printf ("\n--- Current Ganging Test ---\n\n");

	#define CASE1_TARGET_I 		 5.0   // Amp
	#define CASE2_TARGET_I 		10.0   // Amp
	#define CASE1_CONT_TARGET_I  3.3   // Amp
	#define CASE2_CONT_TARGET_I  6.6   // Amp

	PinML master_ch_hf, master_ch_lf;
	FloatM1D i_master_chan, v_master_chan;
	bool Sequencer_Execution_Error;

	// XSeries
	PinML Qfvi_ch5, Qfvi_ch6, Qfvi_ch7, Qfvi_ch8;
	PinML CBIT_68, CBIT_69, CBIT_70, CBIT_71;
	PinML CBIT_66, CBIT_67, CBIT_72;

	#define CASE3_TARGET_I     7.5   //Amp
	#define CASE4_TARGET_I     10.0
	#define CASE5_TARGET_I     2.5
	FloatM2D i_chan5, v_chan5, i_chan7, i_chan8;

	bool is_phx = isQFVIx();
	int num_channels  = 8;
	int bandwidth     = 80e3*2;
	if (!is_phx)
	{
		num_channels = 4;
		bandwidth    = 80e3;
		CBIT_68 = "mcbit68";
		CBIT_69 = "mcbit69";
		CBIT_70 = "mcbit70";
		CBIT_71 = "mcbit71";
		CBIT_66 = "mcbit66";
		CBIT_67 = "mcbit67";
		CBIT_72 = "mcbit72";
		CloseCbitsAdapter (CBIT_70);
		TIME.Wait(10e-3);
	}

	//CASE 1 : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)
	if (is_phx)
		printf( "\t #### CASE 1  : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)\n" );
	else
		printf( "\t #### CASE 1 : Chan5 Master; Chan 6 Slave in parallel OR Chan 7 Master; Chan 8 Slave in parallel\n" );

	for (int i = 1; i < num_channels; i+=2)
	{
		if (is_phx)
		{
			std::ostringstream master_hf;
			master_hf << "current_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "current_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();
		} else {
			std::ostringstream master_hf;
			master_hf << "pin" << i+4 ;
			master_ch_hf = master_hf.str().c_str();
		}

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 10.0);

		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.Wait(master_ch_hf);

		if (is_phx)
			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		else
			VI.Connect(master_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(master_ch_hf, 60.0, 0.0);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.SetBandwidth(master_ch_hf, bandwidth);
		VI.Wait(master_ch_hf);
		TIME.Wait(1e-3);

		if (!is_phx)
		{
			VI.Gate(master_ch_hf, VI_GATE_ON);
			TIME.Wait(1e-3);
			////////////////////Measurement correction////////////////////////////////
			FloatM1D Meas;
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 5, 8e-6);
			VI.ReadMeasureAverage(master_ch_hf, Meas, 0.0);
			//////////////////////////////////////////////////////////////////////////

			SEQ.DeleteAll();
			//define sequencer "FI_5A_MI_ch1"
			SEQ.BeginRecording("FI_5A_MI_ch1");
				VI.ForceI(master_ch_hf, CASE1_TARGET_I);
				SEQ.Wait(1.5e-3);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceI(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
		    SEQ.SetTimeout(SEQ_TIMEOUT_1);
		    SEQ.Start("FI_5A_MI_ch1");
		    if (SEQ.Wait())
		    {
		    	printf ("\nFI_5A_MI_ch1 Sequencer execution error\n");
		    	SEQ.Stop();
		    }

			VI.ReadMeasureSamples(master_ch_hf, i_chan5, 5.0);
			//IO.Print (IO.Stdout, "I chan: %10.6fA \n", i_chan5);
			CHECK_CLOSE( 5.0, i_chan5, 0.5 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(1e-3);

			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			VI.Disconnect(master_ch_hf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(2.0);
		} else {
			SEQ.DeleteAll();
			SEQ.SetTimeout(SEQ_TIMEOUT);
			//define sequencer "FI_5A_MI"
			SEQ.BeginRecording("FI_5A_MI");
				VI.ForceI(master_ch_hf, CASE1_TARGET_I);
				VI.Gate(master_ch_hf, VI_GATE_ON);
				SEQ.Wait(1.5e-3);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceI(master_ch_hf, 0.0);
				VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("FI_5A_MI");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(master_ch_hf, master_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 5.0);
#if 0
			IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
#endif
			CHECK_CLOSE( 5.0, i_master_chan, 0.5 );
			VI.ClearMeasurements(master_ch_hf);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			//define sequencer "FI_5A_MV"
			SEQ.BeginRecording("FI_5A_MV");
				VI.ForceI(master_ch_hf, CASE1_TARGET_I);
				VI.Gate(master_ch_hf, VI_GATE_ON);
				SEQ.Wait(1.6e-3);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceI(master_ch_hf, 0.0);
				VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("FI_5A_MV");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(master_ch_hf, master_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 50.0);
			//IO.Print (IO.Stdout, "V master chan: %10.6fV \n", v_master_chan);
			CHECK_CLOSE( 50.0,	v_master_chan, 5.0 ); //10ohm and 5A
			VI.ClearMeasurements(master_ch_hf);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			TIME.Wait(1e-3);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}

	}

#if 1
	if (is_phx)
	{
		//CASE 1a : Chan1 Master and Chan2 Slave in parallel (the same for other pairs: 3-4, 5-6, 7-8) - continuous
		printf( "\t #### CASE 1a : Chan1 Master and Chan2 Slave in parallel (the same for other pairs: 3-4, 5-6, 7-8) - continuous\n" );
		//	mode : VI_CONFIG_CONTINUOUS
		for (int i = 1; i < 8; i+=2)
		{
			std::ostringstream master_hf;
			master_hf << "cont_current_pin" << i << "hf" ;
			PinML master_ch_hf(master_hf.str().c_str());

			std::ostringstream master_lf;
			master_lf << "cont_current_pin" << i << "lf" ;
			PinML master_ch_lf(master_lf.str().c_str());

#if 0
			std::cout << "\t\t #########  master_ch_hf : " << master_ch_hf << std::endl;
			std::cout << "\t\t #########  master_ch_lf : " << master_ch_lf << std::endl;
#endif

			VI.Initialize(master_ch_hf);
			TIME.Wait(50e-3);

			VI.EnableAutomaticRails(master_ch_hf+master_ch_lf);
			VI.SetClampsV(master_ch_hf, 18.0, 0.0);
			VI.SetClampsI(master_ch_hf, 5.0, -5.0);
			VI.Wait(master_ch_hf+master_ch_lf);
			TIME.Wait(50e-3);

			VI.SetConfigIndependent(master_ch_hf);
			VI.SetConfig(master_ch_hf, 25.0, 5.0, VI_CONFIG_CONTINUOUS);	//	should allocate 2 channels
			VI.SetMeasureVRange( master_ch_lf, 25.0 );
			VI.SetMeasureIRange( master_ch_lf, 5.0 );
			VI.Wait(master_ch_hf+master_ch_lf);
			TIME.Wait(30e-3);

			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
			TIME.Wait(RELAY_WAIT);

			VI.SetBandwidth(master_ch_hf, 80e3 * 2);
			TIME.Wait(1e-3);

			VI.ForceV(master_ch_hf, 16.5, 25.0);	//	ForceI and SEQ not allowed in CONTINUOUS mode
			VI.Gate(master_ch_hf, VI_GATE_ON);
			TIME.Wait(500.0e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			VI.Wait(master_ch_hf);
#if 0
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
#endif

			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 3.3);
#if 0
			IO.Print (IO.Stdout, "\t\t ===>>> I master chan: %10.6fA \n", i_master_chan);
#endif
			CHECK_CLOSE( 3.3, i_master_chan, 0.5 );
			VI.ClearMeasurements(master_ch_hf);
#if 0
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ForceV(master_ch_hf, 16.5);			//	ForceI and SEQ not allowed in CONTINUOUS mode
			VI.Gate(master_ch_hf, VI_GATE_ON);
			TIME.Wait(500.0e-3);
#endif
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 25.0, 10, 5.1e-6);
			VI.Wait(master_ch_hf);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 16.5);
#if 0
			IO.Print (IO.Stdout, "\t\t ===>>> V master chan: %10.6fV \n", v_master_chan);
#endif
			CHECK_CLOSE( 16.5,	v_master_chan, 3.0 ); //10ohm and 5A
			VI.ClearMeasurements(master_ch_hf);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			TIME.Wait(1e-3);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}
#endif

#if 0
	PinML pinCbit("cbit9");

	//this case is not supported
	//CASE 2 : Chan1 Master and Chan5 Slave in parallel(the same for other pairs: 2-6, 3-7, 4-8)
	printf( "\t #### CASE 2  : Chan1 Master and Chan5 Slave in parallel(the same for other pairs: 2-6, 3-7, 4-8)\n" );
	//close relays: K9, K10, K11, K12
	CBIT.Close(pinCbit);
	for (int i = 1; i <= 4; ++i)
	{
		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 10.0);

		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.Wait(master_ch_hf);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);
		
		VI.SetClampsV(master_ch_hf, 60.0, 0.0);
		VI.SetBandwidth(master_ch_hf, 80e3 * 2);
		TIME.Wait(1e-3);

		SEQ.DeleteAll();
		//define sequencer "FI_5A_MI"
		SEQ.BeginRecording("FI_5A_MI");
			VI.ForceI(master_ch_hf, CASE1_TARGET_I);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("FI_5A_MI");
		if (SEQ.Wait())
		{
			printf ("\nFI_5A_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 5.0);
		//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_master_chan);
		CHECK_CLOSE( 5.0, i_master_chan, 0.5 );
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		//define sequencer "FI_5A_MV"
		SEQ.BeginRecording("FI_5A_MV");
			VI.ForceI(master_ch_hf, CASE1_TARGET_I);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.6e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("FI_5A_MV");
		if (SEQ.Wait())
		{
		  printf ("\nFI_5A_MV Sequencer execution error\n");
		  SEQ.Stop();
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 25.0);
		//IO.Print (IO.Stdout, "V master chan: %10.6fV \n", v_master_chan);
		CHECK_CLOSE( 25.0, v_master_chan, 2.5 ); //5ohm(two 10ohm in parallel) and 5A
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
	}
	//open relays: K9, K10, K11, K12
	CBIT.Open(pinCbit);
#endif

	if (!is_phx)
	{
		//CASE 2 : Ch 5 Master; Ch 6,7 Slaves in parallel
		printf( "\t #### CASE 2 : Chan5 Master and Chan 6,7 Slaves in parallel\n" );
		//Closing relays to make configuration possible

		OpenCbitsAdapter  (CBIT_70);
		CloseCbitsAdapter (CBIT_69);
		CloseCbitsAdapter (CBIT_68);
		CloseCbitsAdapter (CBIT_66);
		TIME.Wait(10e-3);

		Qfvi_ch5 = "pin5";
		VI.SetConfig(Qfvi_ch5, 60.0, 15.0);
		VI.SetRailsV(Qfvi_ch5, 60.0, -1.0);
		VI.SetClampsI(Qfvi_ch5, 15.0, 0.0);
		VI.SetClampsV(Qfvi_ch5, 60.0, 0.0);

		VI.Connect(Qfvi_ch5, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetBandwidth(Qfvi_ch5, 80e3);
		VI.Gate(Qfvi_ch5, VI_GATE_ON);

		//define sequencer "FI_7.5A_MI"
		SEQ.BeginRecording("FI_7.5A_MI");
			VI.ForceI(Qfvi_ch5, CASE3_TARGET_I);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(Qfvi_ch5, VI_MEASURE_I, VI_MEASURE_SAMPLES, 15.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch5, 0.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FI_7.5A_MI");
		if (SEQ.Wait())
		{
			printf ("\nFI_7.5A_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, i_chan5, 7.5);
		//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_chan5);
		CHECK_CLOSE( 7.5,	i_chan5, 0.75 );
		VI.ClearMeasurements(Qfvi_ch5);
		TIME.Wait(1e-3);

		VI.Gate(Qfvi_ch5, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch5);
		TIME.Wait(2.0);
	}

#if 1
	//CASE 3 : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel
	if (is_phx)
		printf( "\t #### CASE 3  : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel\n" );
	else
	{
		printf( "\t #### CASE 3 : Chan5 Master; Chan 6,7,8 Slaves in parallel\n" );
		OpenCbitsAdapter  (CBIT_68);
		OpenCbitsAdapter  (CBIT_69);
		CloseCbitsAdapter (CBIT_70);
	}
	for (int i = 1; i <= num_channels; i+=4)
	{
		if (is_phx)
		{
			std::ostringstream master_hf;
			master_hf << "current_pin" << i << "hf" ;
			master_ch_hf = master_hf.str().c_str();

			std::ostringstream master_lf;
			master_lf << "current_pin" << i << "lf" ;
			master_ch_lf = master_lf.str().c_str();
		} else {
			std::ostringstream master_hf;
			master_hf << "pin" << i+4 ;
			master_ch_hf = master_hf.str().c_str();
		}

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 20.0);
		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.SetClampsV(master_ch_hf, 60.0, 0.0);

		if (is_phx){
			VI.SetClampsI(master_ch_hf, 7.0, -7.0);
			VI.Wait(master_ch_hf);
			VI.ForceI(master_ch_hf, 0.0 );
			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		} else{
			VI.SetClampsI(master_ch_hf, 20.0, 0.0);
			VI.Connect(master_ch_hf, VI_TO_DUT, VI_MODE_REMOTE);
		}
		TIME.Wait(RELAY_WAIT);
		VI.SetBandwidth(master_ch_hf, bandwidth);
		TIME.Wait(1e-3);

		if (!is_phx)
		{
			VI.Gate(master_ch_hf, VI_GATE_ON);

			//define sequencer "FI_10A_MI"
			SEQ.BeginRecording("FI_10A_MI");
				VI.ForceI(master_ch_hf, CASE4_TARGET_I);
				SEQ.Wait(1.5e-3);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceI(master_ch_hf, 0.0);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT_1);
			SEQ.Start("FI_10A_MI");
			if (SEQ.Wait())
			{
				printf ("\nFI_10A_MI Sequencer execution error\n");
				SEQ.Stop();
			}

			VI.ReadMeasureSamples(master_ch_hf, i_chan5, 10.0);
			//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_chan5);
			CHECK_CLOSE( 10.0,	i_chan5, 1.0 );
			VI.ClearMeasurements(master_ch_hf);
			TIME.Wait(1e-3);

			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			VI.Disconnect(master_ch_hf);
			TIME.Wait(2.0);
		} else {

			//define sequencer "FI_10A_MI"
			SEQ.BeginRecording("FI_10A_MI");
				VI.ForceI(master_ch_hf, CASE2_TARGET_I );
				VI.Gate(master_ch_hf, VI_GATE_ON);
				SEQ.Wait(1.5e-3);
				VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20.0, 10, 5.1e-6);
				SEQ.Wait(10 * 5.1e-6);
				VI.ForceI(master_ch_hf, 0.0);
				VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			SEQ.EndRecording();

			//Execute sequence
			VI.WaitForCharge(master_ch_hf);
			SEQ.SetTimeout(SEQ_TIMEOUT);
			SEQ.Start("FI_10A_MI");
			if (!(Sequencer_Execution_Error = !SEQ.Wait()))
			{
				resetOnSequencerError(master_ch_hf, master_ch_lf);
				CHECK(Sequencer_Execution_Error);
				return;
			}

			//forcing 10A on 10 Ohm resistor.6A will be measured, because voltage clamp is 60V
			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 6.0);
#if 0
			IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
#endif
			CHECK_CLOSE( 6.0, i_master_chan, 0.6 );
			VI.ClearMeasurements(master_ch_hf);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			TIME.Wait(1e-3);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}
#endif

	if (is_phx)
	{
		//CASE 3a : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel - continuous
		printf( "\t #### CASE 3a : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel - continuous\n" );
		for (int i = 1; i <= 5; i+=4)
		{
			std::ostringstream master_hf;
			master_hf << "cont_current_pin" << i << "hf" ;
			PinML master_ch_hf(master_hf.str().c_str());

			std::ostringstream master_lf;
			master_lf << "cont_current_pin" << i << "lf" ;
			PinML master_ch_lf(master_lf.str().c_str());

			VI.Initialize(master_ch_hf);
			TIME.Wait(50e-3);

			VI.EnableAutomaticRails(master_ch_hf+master_ch_lf);
			VI.SetClampsV(master_ch_hf, 18.0, 0.0);
			VI.Wait(master_ch_hf+master_ch_lf);
			TIME.Wait(30e-3);

			VI.SetConfigIndependent(master_ch_hf);
			VI.SetConfig(master_ch_hf, 25.0, 8.0, VI_CONFIG_CONTINUOUS);		//	should allocate 4 channels
			VI.SetClampsI(master_ch_hf, 8.0, -8.0);
			VI.SetMeasureVRange( master_ch_lf, 25.0 );
			VI.SetMeasureIRange( master_ch_lf,  8.0 );
			VI.Wait(master_ch_hf+master_ch_lf);
			TIME.Wait(30e-3);

			VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
			TIME.Wait(RELAY_WAIT);

			VI.SetBandwidth(master_ch_hf, 80e3 * 2);
			TIME.Wait(1e-3);

			VI.ForceV(master_ch_hf, 16.5);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			TIME.Wait(500.0e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 8.0, 10, 5.1e-6);
			VI.Wait(master_ch_hf);
			VI.ForceV(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

			//forcing 16.5V into 2.5 Ohm resistor. 6.6A will be measured
			VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 6.6);
#if 0
			IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
#endif
			CHECK_CLOSE( 6.6, i_master_chan, 0.6 );
			VI.ClearMeasurements(master_ch_hf);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
			TIME.Wait(1e-3);

			VI.Disconnect(master_ch_hf+master_ch_lf);
			VI.SetConfigIndependent(master_ch_hf);
			TIME.Wait(RELAY_WAIT);
		}
	}

	// XSeries test
	if (!is_phx)
	{
		//CASE 4 : Ch 5 Master; Ch 6,7 Slaves in parallel - Ch 8 Alone
		printf( "\t #### CASE 4 : Chan5 Master; Chan 6,7 Slaves in parallel - Chan8 Alone\n" );
		//Closing relays to make configuration possible
		OpenCbitsAdapter  (CBIT_70);
		CloseCbitsAdapter (CBIT_68);
		CloseCbitsAdapter (CBIT_69);
		CloseCbitsAdapter (CBIT_71);
		TIME.Wait(10e-3);

		Qfvi_ch5 = "pin5";
		Qfvi_ch8 = "pin8";
		VI.SetConfigIndependent(Qfvi_ch5);
		VI.SetConfig(Qfvi_ch5, 60.0, 15.0);
		VI.SetRailsV(Qfvi_ch5, 60.0, -1.0);
		VI.SetClampsI(Qfvi_ch5, 15.0, 0.0);
		VI.SetClampsV(Qfvi_ch5, 60.0, 0.0);
		VI.SetRailsV(Qfvi_ch8, 60.0, -1.0);
		VI.SetClampsI(Qfvi_ch8, 5.0, 0.0);
		VI.SetClampsV(Qfvi_ch8, 60.0, 0.0);

		VI.Connect(Qfvi_ch5, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Connect(Qfvi_ch8, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetBandwidth(Qfvi_ch5, 80e3);
		VI.SetBandwidth(Qfvi_ch8, 80e3);
		VI.Gate(Qfvi_ch5, VI_GATE_ON);
		VI.Gate(Qfvi_ch8, VI_GATE_ON);

		//define sequencer "FI_2.5A_MI"
		SEQ.BeginRecording("FI_2.5A_MI");
			VI.ForceI(Qfvi_ch8, CASE5_TARGET_I);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(Qfvi_ch8, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch8, 0.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FI_7.5A_MI");
		if (SEQ.Wait())
		{
			printf ("\nFI_7.5A_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, i_chan5, 7.5);
		//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_chan5);
		CHECK_CLOSE( 7.5,	i_chan5, 0.75 );
		VI.ClearMeasurements(Qfvi_ch5);

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch8);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FI_2.5A_MI");
		if (SEQ.Wait())
		{
			printf ("\nFI_2.5A_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch8, i_chan8, 2.5);
		//IO.Print (IO.Stdout, "I chan8: %10.6fA \n", i_chan8);
		CHECK_CLOSE( 2.5,	i_chan8, 0.25 );
		VI.ClearMeasurements(Qfvi_ch8);
		TIME.Wait(1e-3);

		VI.Gate(Qfvi_ch5, VI_GATE_OFF_HIZ);
		VI.Gate(Qfvi_ch8, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch5);
		VI.Disconnect(Qfvi_ch8);
		TIME.Wait(2.0);

		//CASE 5 : Ch 5 Master; Ch 6 Slave in parallel IN SERIES WITH Ch 7 Master; Ch 8 Slave in parallel
		printf( "\t #### CASE 5 : Chan5 Master; Chan6 Slave in parallel IN SERIES WITH Chan7 Master; Chan8 Slave in parallel\n" );
		//Closing relays to make configuration possible
		OpenCbitsAdapter  (CBIT_68);
		OpenCbitsAdapter  (CBIT_71);
		OpenCbitsAdapter  (CBIT_66);
		CloseCbitsAdapter (CBIT_69);
		CloseCbitsAdapter (CBIT_70);
		CloseCbitsAdapter (CBIT_67);
		CloseCbitsAdapter (CBIT_72);
		TIME.Wait(10e-3);

		VI.SetConfigIndependent(Qfvi_ch5);
		VI.SetConfig(Qfvi_ch5, 120.0, 10.0);
		VI.SetRailsV(Qfvi_ch5, 120.0, -1.0);
		VI.SetClampsI(Qfvi_ch5, 10.0, -10.0);
		VI.SetClampsV(Qfvi_ch5, 120.0, -1.0);

		//Force Voltage MEASURE CURRENT & MEASURE VOLTAGE -----------------
		VI.Connect(Qfvi_ch5, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetBandwidth(Qfvi_ch5, 80e3);
		VI.Gate(Qfvi_ch5, VI_GATE_ON);

		//define sequencer "FV_120V_MI"
		SEQ.BeginRecording("FV_120V_MI");
			VI.ForceV(Qfvi_ch5, 120.0);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(Qfvi_ch5, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch5, 0.0);
		SEQ.EndRecording();

		//define sequencer "FV_120V_MV"
		SEQ.BeginRecording("FV_120V_MV");
			VI.ForceV(Qfvi_ch5, 120.0);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(Qfvi_ch5, VI_MEASURE_V, VI_MEASURE_SAMPLES, 120.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch5, 0.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FV_120V_MI");
		if (SEQ.Wait())
		{
			printf ("\nFV_120V_MI Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, i_chan5, 5.0);
		//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_chan5);
		CHECK_CLOSE( 5.0,	i_chan5, 0.5 );
		VI.ClearMeasurements(Qfvi_ch5);

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FV_120V_MV");
		if (SEQ.Wait())
		{
			printf ("\nFV_120V_MV Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, v_chan5, 120.0);
		//IO.Print (IO.Stdout, "V chan5: %10.6fV \n", v_chan5);
		CHECK_CLOSE( 120.0,	v_chan5, 12.0 );
		VI.ClearMeasurements(Qfvi_ch5);
		TIME.Wait(2.0);

		//Force Current MEASURE CURRENT & MEASURE VOLTAGE -----------------
		//define sequencer "FI_2.5A_MI_ch1"
		SEQ.BeginRecording("FI_2.5A_MI_ch1");
			VI.ForceI(Qfvi_ch5, 2.5);
			SEQ.Wait(1.6e-3);
			VI.StartMeasure(Qfvi_ch5, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch5, 0.0);
		SEQ.EndRecording();

		//define sequencer "FI_2.5A_MV"
		SEQ.BeginRecording("FI_2.5A_MV");
			VI.ForceI(Qfvi_ch5, 2.5);
			SEQ.Wait(1.6e-3);
			VI.StartMeasure(Qfvi_ch5, VI_MEASURE_V, VI_MEASURE_SAMPLES, 120.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(Qfvi_ch5, 0.0);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FI_2.5A_MI_ch1");
		if (SEQ.Wait())
		{
			printf ("\nFI_2.5A_MI_ch1 Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, i_chan5, 2.5);
		//IO.Print (IO.Stdout, "I chan5: %10.6fA \n", i_chan5);
		CHECK_CLOSE( 2.5,	i_chan5, 0.25 );
		VI.ClearMeasurements(Qfvi_ch5);

		//Execute sequence
		VI.WaitForCharge(Qfvi_ch5);
		SEQ.SetTimeout(SEQ_TIMEOUT_1);
		SEQ.Start("FI_2.5A_MV");
		if (SEQ.Wait())
		{
			printf ("\nFI_2.5A_MV Sequencer execution error\n");
			SEQ.Stop();
		}

		VI.ReadMeasureSamples(Qfvi_ch5, v_chan5, 60.0);
		//IO.Print (IO.Stdout, "V chan5: %10.6fV \n", v_chan5);
		CHECK_CLOSE( 60.0,	v_chan5, 6.0 );
		VI.ClearMeasurements(Qfvi_ch5);
		TIME.Wait(1e-3);

		VI.Gate(Qfvi_ch5, VI_GATE_OFF_HIZ);
		VI.Disconnect(Qfvi_ch5);
		TIME.Wait(2e-3);

		OpenCbitsAdapter  (CBIT_69);
		OpenCbitsAdapter  (CBIT_70);
		OpenCbitsAdapter  (CBIT_72);
		OpenCbitsAdapter  (CBIT_67);
		TIME.Wait(2.0);
	}


#if 0
	//this case is not supported
	//CASE 4 : Chan1 Master Chan 2,5,6 Slaves in parallel and Chan3 Master Chan 4,7,8 Slaves in parallel
	printf( "\t #### CASE 4  : Chan1 Master Chan 2,5,6 Slaves in parallel and Chan3 Master Chan 4,7,8 Slaves in parallel\n" );
	//close relays: K9, K10, K11, K12
	CBIT.Close(pinCbit);
	for (int i = 1; i <= 3; i+=2)
	{
		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 20.0);

		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.Wait(master_ch_hf);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);
		
		VI.SetClampsV(master_ch_hf, 60.0, 0.0);
		VI.SetBandwidth(master_ch_hf, 80e3 * 2);
		TIME.Wait(1e-3);

		//define sequencer "FI_10A_MI"
		SEQ.BeginRecording("FI_10A_MI");
			VI.ForceI(master_ch_hf, CASE2_TARGET_I);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("FI_10A_MI");
		if (SEQ.Wait())
		{
		  printf ("\nFI_10A_MI Sequencer execution error\n");
		  SEQ.Stop();
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 10.0);
		//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
		CHECK_CLOSE( 10.0, i_master_chan, 1.0 );
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		//define sequencer "FI_10A_MV"
		SEQ.BeginRecording("FI_10A_MV");
			VI.ForceI(master_ch_hf, CASE2_TARGET_I);
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.6e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceI(master_ch_hf, 0.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		//Execute sequence
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		SEQ.Start("FI_10A_MV");
		if (SEQ.Wait())
		{
		  printf ("\nFI_5A_MV Sequencer execution error\n");
		  SEQ.Stop();
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, v_master_chan, 50.0);
		//IO.Print (IO.Stdout, "V master chan: %10.6fV \n", v_master_chan);
		CHECK_CLOSE( 50.0, v_master_chan, 5.0 ); //5ohm(two 10ohm in parallel) and 10A
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
	}
	//open relays: K9, K10, K11, K12
	CBIT.Open(pinCbit);
#endif

#if 0			//	THIS CASE IS NOT POSSIBLE - SetConfig would need to be set to > 35 Amps!!

	//CASE 5 : Chan1 Master Chan 2,3,4,5,6,7,8 Slaves in parallel
	printf( "\t #### CASE 5  : Chan1 Master Chan 2,3,4,5,6,7,8 Slaves in parallel\n" );
	PinML master_channel_hf("current_pin1hf");
	PinML master_channel_lf("current_pin1lf");

	//close relays: K9, K10, K11, K12
	CBIT.Close(pinCbit);
	TIME.Wait(RELAY_WAIT);

	//enable 5V power
	using namespace LTXC::SDU::SEG1::SDU;
    IntS imaMod(SYS.GetIMAModuleNumber());
    int SDUSlot((imaMod == 0) ? 0: 32);
	PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1/*seg1*/, LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_5V_WE);
	PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE | LB_CSR_PS_EN);  // Master Pwr Enable

	VI.Initialize(master_channel_hf);
	TIME.Wait(50e-3);

	VI.SetConfigIndependent(master_channel_hf);
	VI.SetConfig(master_channel_hf, 60.0, 20.0);

	VI.SetRailsV(master_ch_hf, 60.0, -1.0);
	VI.Wait(master_ch_hf);

	VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
	TIME.Wait(RELAY_WAIT);
		
	VI.SetClampsV(master_channel_hf, 60.0, 0.0);
	VI.SetBandwidth(master_channel_hf, 80e3 * 2);
	TIME.Wait(1e-3);

	//define sequencer "FI_10A_MI"
	SEQ.BeginRecording("FI_10A_MI");
		VI.ForceI(master_channel_hf, CASE2_TARGET_I);
		VI.Gate(master_channel_hf, VI_GATE_ON);
		SEQ.Wait(1.5e-3);
		VI.StartMeasure(master_channel_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20.0, 10, 5.1e-6);
		SEQ.Wait(10 * 5.1e-6);
		VI.ForceI(master_channel_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
	SEQ.EndRecording();

	//Execute sequence
	VI.WaitForCharge(master_channel_hf);
	SEQ.SetTimeout(SEQ_TIMEOUT);
	SEQ.Start("FI_10A_MI");
	if (SEQ.Wait())
	{
	  printf ("\nFI_10A_MI Sequencer execution error\n");
	  SEQ.Stop();
	}

	VI.ReadMeasureAverage(master_channel_hf, i_master_chan, 10.0);
	//IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
	CHECK_CLOSE( 10.0,	i_master_chan, 1.0 );
	VI.ClearMeasurements(master_channel_hf);
	VI.Gate(master_channel_hf, VI_GATE_OFF_HIZ);
	TIME.Wait(1e-3);

	VI.Disconnect(master_channel_hf+master_channel_lf);
	VI.SetConfigIndependent(master_channel_hf);

	//open relays: K9, K10, K11, K12
	CBIT.Open(pinCbit);
	TIME.Wait(RELAY_WAIT);

	//disable 5V power
	PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_EN_5V_WE);
	PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE);
#endif

	printf ("\n");
}
#endif

#ifdef	TRANSIENT_DETECT_VOLTAGE_STACKING
TEST(Transient_Detect_Voltage_Stacking)
{
if (isQFVIx())
{
	#define CASE1_TARGET 200.0 //volt
	#define CASE2_TARGET 150.0
	#define CASE3_TARGET 100.0
	#define CASE4_TARGET 30.0

	const int ALARM_MASK (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT);
	printf ("\n--- Transient Detect In Voltage Stacking Mode ---\n\n");

	const double gapV = 10.0;
	FloatM1D  v_master_chan, v_alone_chan;
	FloatM1D  i_master_chan, i_alone_chan;

	//CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial(the same for chan 5,6,7,8)
	printf( "\t #### CASE 1 : Chan1 Master and Chan 2, 3, 4 Slaves in serial(the same for chan 5,6,7,8)\n" );
	for (int i = 1; i <= 5; i+=4)
	{
		double meanV = 190.0;
		std::ostringstream master_hf;
		master_hf << "voltage1_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "voltage1_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 240.0, 5.0);
		TIME.Wait(30e-3);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(10e-3);

		VI.SetRailsV(master_ch_hf, 230.0, -1.0);
		TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);

		VI.SetBandwidth(master_ch_hf, 80e3);
		TIME.Wait(1e-3);

		// Voltage No Alarms
		VI.ForceV(master_ch_hf, meanV);
		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		// Voltage High Limit
		VI.ForceV(master_ch_hf, meanV + 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);

		// Voltage No Alarms
		VI.ForceV(master_ch_hf, meanV);
		TIME.Wait(10 msec);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		// Voltage Low Limit
		VI.ForceV(master_ch_hf, meanV - 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 0.05, 10, 5.1e-6);
		TIME.Wait(10 * 5.1e-6);
		VI.DisableTransientDetect(master_ch_hf);

		double meanI = meanV / 4000;
		double gapI = gapV / 4000;

		// Current No Alarms
		VI.ForceV(master_ch_hf, meanV);
		VI.Gate(master_ch_hf, VI_GATE_ON);
		TIME.Wait(10 msec);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, meanI + gapI, meanI - gapI );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		// Current Low Limit
		VI.ForceV(master_ch_hf, meanV + 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(10 msec);

		// Current No Alarms
		VI.ForceV(master_ch_hf, meanV);
		TIME.Wait(10 msec);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, meanI + gapI, meanI - gapI );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		// Current Low Limit
		VI.ForceV(master_ch_hf, meanV - 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);

		TIME.Wait(30e-3);
		VI.ForceV(master_ch_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(10e-3);
	}

	//CASE 2 : Chan1 Master and Chan 2,3 Slaves in serial(the same for chan 5,6,7)
	printf( "\t #### CASE 2 : Chan1 Master and Chan 2,3 Slaves in serial(the same for chan 5,6,7)\n" );
	for (int i = 1; i <= 5; i+=4)
	{
		double meanV = 150.0;
		std::ostringstream master_hf;
		master_hf << "voltage2_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "voltage2_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 180.0, 5.0);
		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(10e-3);

		VI.SetRailsV(master_ch_hf, 170.0, -1.0);
		TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);
		TIME.Wait(2e-3);

		VI.SetBandwidth(master_ch_hf, 80e3);

		VI.ForceV(master_ch_hf, meanV);
		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.ForceV(master_ch_hf, meanV + 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);

		VI.ForceV(master_ch_hf, meanV);
		TIME.Wait(10 msec);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.ForceV(master_ch_hf, meanV - 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(2.5e-3);

		VI.ForceV(master_ch_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(10e-3);
	}

	//CASE 3 : Chan3 Master and Chan4 Slave in serial(the same for Chan5 and 6)
	printf( "\t #### CASE 3 : Chan3 Master and Chan4 Slave in serial(the same for Chan5 and 6)\n" );
	for (int i = 3; i < 6; i+=2)
	{
		double meanV = 90.0;
		std::ostringstream master_hf;
		master_hf << "voltage3_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "voltage3_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 120.0, 5.0);
		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(10e-3);

		VI.SetRailsV(master_ch_hf, 110.0, -1.0);
		TIME.Wait(30e-3);
		VI.SetClampsI(master_ch_hf, 5.0, -5.0);
		VI.Wait(master_ch_hf);
		TIME.Wait(2e-3);

		VI.SetBandwidth(master_ch_hf, 80e3);

		VI.ForceV(master_ch_hf, meanV);
		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.ForceV(master_ch_hf, meanV + 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);

		VI.ForceV(master_ch_hf, meanV);
		TIME.Wait(10 msec);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, meanV + gapV, meanV - gapV );
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.ForceV(master_ch_hf, meanV - 2 * gapV);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);

		VI.ForceV(master_ch_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(10e-3);
	}
}
}
#endif

#ifdef	TRANSIENT_DETECT_CURRENT_GANGING
//Current ganging
TEST(Transient_Detect_Current_Ganging)
{
if (isQFVIx())
{
	printf ("\n--- Transient Detect In Current Ganging Mode ---\n\n");

	const int ALARM_MASK (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT);
	FloatM1D i_master_chan, v_master_chan;
	FloatM2D Meas;
	bool Sequencer_Execution_Error;

	PinML pinCbit("cbit9");
    IntS imaMod(SYS.GetIMAModuleNumber());
    int SDUSlot((imaMod == 0) ? 0: 32);

	//CASE 1 : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)
	// Force 8A current pulse and check transient detect high and low limits for current and voltage transient detect modes
	printf( "\t #### CASE 1  : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)\n" );
	for (int i = 1; i < 8; i+=2)
	{
		double iForce = 8.0; // 8A
		double iGap = iForce * 0.1;
		double R = 5 Ohm; // load resistance
		double vExp = iForce * R;
		double vGap = iGap * R;

		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);
		CBIT.Close(pinCbit);

		using namespace LTXC::SDU::SEG1::SDU;

		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE | LB_CSR_PS_EN);  // Master Pwr Enable

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 10.0);
		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.Wait(master_ch_hf);
		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(master_ch_hf, 60.0, -1.0);
		VI.SetClampsI(master_ch_hf, 10.0, -0.1);
		VI.SetBandwidth(master_ch_hf, 80e3);
		VI.Wait(master_ch_hf);
		TIME.Wait(1e-3);
		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ForceI(master_ch_hf, 0.0, 10.0);
		VI.SetMeasureVRange( master_ch_lf,  60.0 );
		VI.SetMeasureIRange( master_ch_lf,  10.0 );

		SEQ.DeleteAll();
		SEQ.SetTimeout(SEQ_TIMEOUT);
		//define sequencer "FI_8A_MI"
		SEQ.BeginRecording("FI_8A_MI");
			VI.ForceI(master_ch_hf, iForce, 10.0);
			SEQ.Wait(1.5e-3);
			VI.ForceI(master_ch_hf, 0.0, 10.0);
			//	VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		VI.DisableTransientDetect(master_ch_hf);

		// Current High Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, iForce - iGap, -0.2 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Current Low Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, iForce + iGap, 0.2 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Current No Alarms
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, iForce + iGap, -0.2 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage High Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp - vGap, -2.0 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage Low Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp + vGap, 2.0 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage No Alarms
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp + vGap, -2.0 );
		SEQ.Start("FI_8A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
		CBIT.Open(pinCbit);

		//disable 5V power
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE);
	}

	//CASE 1a : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)
	printf( "\t #### CASE 1a : Chan1 Master and Chan2 Slave in parallel(the same for other pairs: 3-4, 5-6, 7-8)\n" );
	for (int i = 1; i < 8; i+=2)
	{
		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 10.0);
		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.Wait(master_ch_hf);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetClampsV(master_ch_hf, 60.0, 0.0);
		VI.SetClampsI(master_ch_hf, 10.0, -0.1);
		VI.Wait(master_ch_hf);

		VI.SetMeasureVRange( master_ch_lf,  60.0 );
		VI.SetMeasureIRange( master_ch_lf,  10.0 );
		VI.SetBandwidth(master_ch_hf, 80e3);
		VI.ClearMeasurements(master_ch_hf);
		TIME.Wait(20e-3);

		SEQ.DeleteAll();
		SEQ.SetTimeout(SEQ_TIMEOUT);
		//define sequencer "FV_40V_MI"
		SEQ.BeginRecording("FV_40V_MI");
			VI.ForceV(master_ch_hf, 40.0, 60.0);  // force 40V, 4A into 10 Ohm load
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_I, VI_MEASURE_SAMPLES, 10.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceV(master_ch_hf, 0.0, 60.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		VI.DisableTransientDetect(master_ch_hf);

		// Current High Limit Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 3.0, -3.0 );
		SEQ.Start("FV_40V_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 5.0);
//		IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
		CHECK_CLOSE( 4.0, i_master_chan, 0.5 );
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		// Current Low Limit Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 5.0, 0.5 );
		SEQ.Start("FV_40V_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		// Current No Alarms Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 5.0, -3.0 );
		SEQ.Start("FV_40V_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

		VI.Gate(master_ch_hf, VI_GATE_ON);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		SEQ.DeleteAll();
		SEQ.SetTimeout(SEQ_TIMEOUT);
		//define sequencer "FV_40V_MV"
		SEQ.BeginRecording("FV_40V_MV");
			VI.ForceV(master_ch_hf, 40.0, 60.0);  // force 40V, 4A into 10 Ohm load
			VI.Gate(master_ch_hf, VI_GATE_ON);
			SEQ.Wait(1.5e-3);
			VI.StartMeasure(master_ch_hf, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60.0, 10, 5.1e-6);
			SEQ.Wait(10 * 5.1e-6);
			VI.ForceV(master_ch_hf, 0.0, 60.0);
			VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		VI.DisableTransientDetect(master_ch_hf);

		// Voltage High Limit Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 30.0, -1.0 );
		SEQ.Start("FV_40V_MV");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

//		VI.Gate(master_ch_hf, VI_GATE_ON);
		VI.ReadMeasureAverage(master_ch_hf, i_master_chan, 5.0);
//		IO.Print (IO.Stdout, "I master chan: %10.6fA \n", i_master_chan);
		CHECK_CLOSE( 40.0, i_master_chan, 1.0 );
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		// Voltage Low Limit Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 50.0, 1.0 );
		SEQ.Start("FV_40V_MV");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

//		VI.Gate(master_ch_hf, VI_GATE_ON);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		// Voltage No Alarms Testing
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 50.0, -1.0 );
		SEQ.Start("FV_40V_MV");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD_V(master_ch_hf, master_ch_lf);
			CHECK(Sequencer_Execution_Error);
			return;
		}

//		VI.Gate(master_ch_hf, VI_GATE_ON);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ClearMeasurements(master_ch_hf);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(20e-3);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
	}

	//CASE 1b : Chan1 Master and Chan2 Slave in parallel (the same for other pairs: 3-4, 5-6, 7-8) - continuous
	printf( "\t #### CASE 1b : Chan1 Master and Chan2 Slave in parallel (the same for other pairs: 3-4, 5-6, 7-8) - continuous\n" );
	//	mode : VI_CONFIG_CONTINUOUS
	for (int i = 1; i < 8; i+=2)
	{
		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);

		CBIT.Close(pinCbit);

		using namespace LTXC::SDU::SEG1::SDU;
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE | LB_CSR_PS_EN);  // Master Pwr Enable

		VI.EnableAutomaticRails(master_ch_hf+master_ch_lf);
		VI.SetClampsV(master_ch_hf, 18.0, 0.0);
		VI.Wait(master_ch_hf+master_ch_lf);
		TIME.Wait(30e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 25.0, 5.0, VI_CONFIG_CONTINUOUS);	//	should allocate 2 channels
		VI.SetClampsI(master_ch_hf, 5.0, -0.1);
		VI.SetMeasureVRange( master_ch_lf, 25.0 );
		VI.SetMeasureIRange( master_ch_lf, 5.0 );
		VI.Wait(master_ch_hf+master_ch_lf);
		TIME.Wait(30e-3);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetBandwidth(master_ch_hf, 80e3 * 2);
		TIME.Wait(1e-3);

		VI.ForceV(master_ch_hf, 16.5, 25.0);	//	ForceI and SEQ not allowed in CONTINUOUS mode
		VI.Gate(master_ch_hf, VI_GATE_ON);
		TIME.Wait(5.0e-3);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 4.0, 2.0 );
		TIME.Wait(5.0e-3);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 2.8, 2.0 );
		TIME.Wait(5.0e-3);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 4.5, 3.8 );
		TIME.Wait(5.0e-3);
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		VI.ForceV(master_ch_hf, 0.0);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);

		CBIT.Open(pinCbit);

		//disable 5V power
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE);
	}

	//CASE 3 : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel
	printf( "\t #### CASE 3  : Chan1 Master Chan 2,3,4 Slaves in parallel and Chan5 Master Chan 6,7,8 Slaves in parallel\n" );
	for (int i = 1; i <= 5; i+=4)
	{
		double iForce = 11.0; // 8A
		double iGap = iForce * 0.09;
		double R = 5 Ohm; // load resistance
		double vExp = iForce * R;
		double vGap = iGap * R;

		std::ostringstream master_hf;
		master_hf << "current_pin" << i << "hf" ;
		PinML master_ch_hf(master_hf.str().c_str());

		std::ostringstream master_lf;
		master_lf << "current_pin" << i << "lf" ;
		PinML master_ch_lf(master_lf.str().c_str());

		VI.Initialize(master_ch_hf);
		TIME.Wait(50e-3);
		CBIT.Close(pinCbit);

		using namespace LTXC::SDU::SEG1::SDU;
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE | LB_CSR_PS_EN);  // Master Pwr Enable
		TIME.Wait(10e-3);

		VI.SetConfigIndependent(master_ch_hf);
		VI.SetConfig(master_ch_hf, 60.0, 20.0);
		VI.SetRailsV(master_ch_hf, 60.0, -1.0);
		VI.SetMeasureVRange( master_ch_lf,  60.0 );
		VI.SetMeasureIRange( master_ch_lf,  20.0 );
		VI.Wait(master_ch_hf);
		TIME.Wait(50e-3);

		VI.SetClampsV(master_ch_hf, 60.0, -1.0);
		VI.SetClampsI(master_ch_hf, 14.0, -0.1);
		VI.Wait(master_ch_hf);
		TIME.Wait(20e-3);

		VI.Connect(master_ch_hf+master_ch_lf, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait(RELAY_WAIT);

		VI.SetBandwidth(master_ch_hf, 80e3 * 2);
		VI.ForceI(master_ch_hf, 0.0, 20.0);
		VI.Gate(master_ch_hf, VI_GATE_ON);

		SEQ.DeleteAll();
		SEQ.SetTimeout(SEQ_TIMEOUT);
		//define sequencer "FI_10A_MI"
		SEQ.BeginRecording("FI_10A_MI");
			VI.ForceI(master_ch_hf, iForce, 20.0);
			SEQ.Wait(1.5e-3);
			VI.ForceI(master_ch_hf, 0.0, 20.0);
			//	VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		SEQ.EndRecording();

		VI.DisableTransientDetect(master_ch_hf);

		// Current High Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, iForce - iGap, -0.4 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
		  resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
		  CHECK(Sequencer_Execution_Error);
		  return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Current Low Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, iForce + iGap, 0.4 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
		  resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
		  CHECK(Sequencer_Execution_Error);
		  return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Current No Alarms
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, iForce + iGap, -0.4 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
		  resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
		  CHECK(Sequencer_Execution_Error);
		  return;
		}
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage High Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp - vGap, -2.0 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage Low Limit
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp + vGap, 2.0 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);

		// Voltage No Alarms
		VI.WaitForCharge(master_ch_hf);
		SEQ.SetTimeout(SEQ_TIMEOUT);
		VI.SetTransientLimits(master_ch_hf, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, vExp + vGap, -2.0 );
		SEQ.Start("FI_10A_MI");
		if (!(Sequencer_Execution_Error = !SEQ.Wait()))
		{
			resetOnSequencerErrorTD(master_ch_hf, master_ch_lf, pinCbit);
			CHECK(Sequencer_Execution_Error);
			return;
		}
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(master_ch_hf, 0)));
		VI.DisableTransientDetect(master_ch_hf);
		TIME.Wait(20e-3);
		VI.Gate(master_ch_hf, VI_GATE_OFF_HIZ);
		TIME.Wait(1e-3);

		VI.Disconnect(master_ch_hf+master_ch_lf);
		VI.SetConfigIndependent(master_ch_hf);
		TIME.Wait(RELAY_WAIT);
		CBIT.Open(pinCbit);

		//disable 5V power
		PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, SDUSlot, 1, LBPS_CSR_PWR_EN_5V_WE);
		PhxXAdapterUtils::PhxWriteReg(LB_CSR, SDUSlot, 1, LB_CSR_PS_EN_WE);
	}
	printf ("\n");
}
}
#endif
