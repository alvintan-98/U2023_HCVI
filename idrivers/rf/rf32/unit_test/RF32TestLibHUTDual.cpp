//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32TestLibHUTDual.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2015-10-09 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <RunTimeData.hxx>
#include <unit_test/LtxUtso.h>
#include <UnisonDiag.h>


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32IsHB;
bool HUTDebug = false;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define TEST_TRIGGERED_MEASURE
#define TEST_TRIGGERED_SOURCE
#define TEST_TRIGGERED_SOURCE_MEASURE


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetupHUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
  // display test
  printf("##### Setup for HUT  ##############################################\n");
  SetUnitTestCheckAdvisory(true);

	// debug
	HUTDebug = getenv("RF32_HUT");
}

#ifdef TEST_TRIGGERED_MEASURE
//--------------------------------------------------------------------------------------------------
// Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasure)
{
	// title
	printf("##### Triggered Measure ###########################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin1 = "SYSOUT_1_2"; CHECK(tpin1.Valid());
	PinM tpin2 = "SYSOUT_1_1"; CHECK(tpin2.Valid());
	PinM spin1 = "RF32_1_5";	 CHECK(spin1.Valid());
	PinM spin2 = "RF32_9_13";  CHECK(spin2.Valid());
	PinM mpin1 = "RF32_3_7";	 CHECK(mpin1.Valid());
	PinM mpin2 = "RF32_11_15"; CHECK(mpin2.Valid());
	PinM  dpin = "P0"; 				 CHECK(dpin.Valid());

	// execute objects
	ev_RunTime.Zap(true);
	UnitTestSetupObjects objects("TestGroup1", "MaskAC", "MaskDC", "Levels1", "PatternSetup1", "SyncTable1");
	CHECK(objects.Valid());

	// trigger modes
	enum TRIG {CPU,SBA,PIN,PAT};

	// test definition
	struct TEST
	{
		string  setup_name;
		PinM    src_pin;
		PinM    msr_pin;
		TRIG    trg_src;
		PinM    trg_pin;
		string  sync_ref;
		string  pattern;
		string  label;
	}
	test[] = 
	{
	  //    name    src    msr  trg       pin   syncref         pattern  label
		{ "setup1", spin1, mpin1, CPU, UTL_VOID,       "",             "", "----- CPU TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_DIG",            "", "----- SYS TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_DIG", "PatternPin1", "----- PIN TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_DIG", "PatternPat1", "----- PAT TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_DIG",            "", "----- SYS TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_DIG", "PatternPin1", "----- PIN TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_DIG", "PatternPat1", "----- PAT TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup2", spin1, mpin1, SBA,    tpin1, "CPU_DIG",            "", "----- SYS TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PIN,     dpin, "PIN_DIG", "PatternPin1", "----- PIN TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PAT,     dpin, "PAT_DIG", "PatternPat1", "----- PAT TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup3", spin1, mpin1, SBA,    tpin1, "CPU_DIG",            "", "----- SYS TRIGGER SETUP 3 ---------------------------------------"},
		{ "setup4", spin1, mpin1, PIN,     dpin, "PIN_DIG", "PatternPin1", "----- PIN TRIGGER SETUP 4 ---------------------------------------"},
		{ "setup5", spin1, mpin1, PAT,     dpin, "PAT_DIG", "PatternPat1", "----- PAT TRIGGER SETUP 5 ---------------------------------------"},
		//{ "setup1", spin2, mpin2, SBA,    tpin2, "CPU_DIG",            "", "----- SYS TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PIN,     dpin, "PIN_DIG",  "PatternPin", "----- PIN TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PAT,     dpin, "PAT_DIG", "PatternPat2", "----- PAT TRIGGER SETUP 1 2nd PIN -------------------------------"},
	};

	// tests loop
	double level = -40.0;
	double level_offset = 4.0;
	double frequency = 1e9;
	double error = 1.0;
	short tests = sizeof(test) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// label
		cout << test[i].label << endl;

		// setup mode
		bool delete_setup[] = { false, false, false, true };
		bool define_setup[] = {  true,  true, false, true };
		for (int mode = 0 ; mode < 4 ; mode++)
		{
			// lopp sites
			for (int sites = 0 ; sites < 4 ; sites++)
			{
				// select sites
				RunTime.SetActiveSites(sites == 1 ? SITE_1 : (sites == 2 ? SITE_2 : SITE_1+SITE_2));

				// delete setup
				if (delete_setup[mode])
					RF.DeleteSetup(test[i].setup_name.c_str());

				// setup
				if (define_setup[mode])
				{
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].src_pin, RF_SOURCE_CW);
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].msr_pin, RF_MEASURE);
					RF.ResolveSetup(test[i].setup_name.c_str());
				}
				else
					RF.SelectSetup(test[i].setup_name.c_str());

				// source setup
				RF.SetSource(test[i].src_pin, level, frequency);

				// measure setup
				RF.SetMeasure(test[i].msr_pin, RF_SCALAR, level, frequency, 3e3);

				// loop test twice
				for (int trig = 0 ; trig < 2 ; trig++)
				{
					// destination trigger setup
					if (test[i].trg_src != CPU)
						RF.ConnectTrigger(test[i].msr_pin, DSP_TRIGGER_START, test[i].sync_ref.c_str());

					// prepare RF
					RF.Prepare();

					// source trigger setup
					if (test[i].trg_src == SBA)
						SYS.ConnectSyncRef(tpin1, test[i].sync_ref.c_str());
					else if (test[i].trg_src == PIN)
					{
						DIGITAL.ConnectSyncRefTrigger(test[i].sync_ref.c_str(), dpin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
						DIGITAL.SetDriveState(dpin, DIGITAL_DRV_STATE_LOW);
					}
					else if (test[i].trg_src == PAT)
						DIGITAL.ConnectSyncRefs(test[i].pattern.c_str());

					// loop capture twice
					RF.SetTimeout(10e-3);
					FloatM power[2];
					for (int exec = 0 ; exec < 2 ; exec++)
					{
						// debug
						if (HUTDebug) std::cout << "----- M:" << mode << " S:" << sites << " T:" << trig << " E:" << exec << std::endl;

						// arm measure
						RF.StartMeasure(test[i].msr_pin);
						TIME.Wait(1e-3);

						// check for timeout
						if (test[i].trg_src != CPU)
						{
							TIME.StartTimer();
							BoolM timeout = RF.Wait(test[i].msr_pin);
							CHECK(TIME.StopTimer()*1e3 > 1.0);
							CHECK_EQUAL(BoolM(true), timeout);
						}

						// trigger
						if (test[i].trg_src == SBA)
							SYS.GenerateTrigger(tpin1);
						else if (test[i].trg_src == PIN || test[i].trg_src == PAT)
							DIGITAL.StartPattern(test[i].pattern.c_str());

						// check timeout
						TIME.StartTimer();
						BoolM timeout = RF.Wait(test[i].msr_pin);
						CHECK_CLOSE(0.5, TIME.StopTimer()*1e3, 0.5);
						CHECK_EQUAL(BoolM(false), timeout);

						// read data
						if (!timeout.AnyEqual(true))
						{
							RF.ReadPower(test[i].msr_pin, power[exec], UTL_VOID);
							if (HUTDebug) std::cout << "POWER: " << power[exec] << std::endl;
							CHECK_CLOSE(FloatM(level), power[exec], error);
							if (exec == 1)
								CHECK(power[0] != power[1]);
						}
						else
							std::cout << "TIMEOUT" << std::endl;
					}

					// trigger clean up
					if (test[i].trg_src == CPU)
						SYS.DisconnectSyncRef(tpin1);
					else if (test[i].trg_src == PIN)
						DIGITAL.DisconnectSyncRef(test[i].sync_ref.c_str());
					else if (test[i].trg_src == PAT)
						DIGITAL.DisconnectSyncRefs();
					if (test[i].trg_src != CPU)
						RF.DisconnectTrigger(test[i].msr_pin, DSP_TRIGGER_START);
				}

				// increment level and frequency for next tests
				level_offset *= ((level < -39.0 && level_offset < 0.0) || (level > -1.0 && level_offset > 0.0) ? -1.0 : 1.0);
				level += level_offset;
				frequency += 10e6;
			}
		}
	}
}
#endif

#ifdef TEST_TRIGGERED_SOURCE
//--------------------------------------------------------------------------------------------------
// Triggered Source
//--------------------------------------------------------------------------------------------------
TEST(TriggeredSource)
{
	// title
	printf("##### Triggered Source #############################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin1 = "SYSOUT_1_2"; CHECK(tpin1.Valid());
	PinM tpin2 = "SYSOUT_1_1"; CHECK(tpin2.Valid());
	PinM spin1 = "RF32_1_5";	 CHECK(spin1.Valid());
	PinM spin2 = "RF32_9_13";  CHECK(spin2.Valid());
	PinM mpin1 = "RF32_3_7";	 CHECK(mpin1.Valid());
	PinM mpin2 = "RF32_11_15"; CHECK(mpin2.Valid());
	PinM  dpin = "P0"; 				 CHECK(dpin.Valid());

	// execute objects
	ev_RunTime.Zap(true);
	UnitTestSetupObjects objects("TestGroup1", "MaskAC", "MaskDC", "Levels1", "PatternSetup2", "SyncTable2");
	CHECK(objects.Valid());

	// trigger modes
	enum TRIG {CPU,SBA,PIN,PAT};

	// test definition
	struct TEST
	{
		string  setup_name;
		PinM    src_pin;
		PinM    msr_pin;
		TRIG    trg_src;
		PinM    trg_pin;
		string  sync_ref;
		string  pattern;
		string  label;
	}
	test[] = 
	{
		//    name    src    msr  trg       pin   syncref         pattern  label
		{ "setup1", spin1, mpin1, CPU, UTL_VOID,       "",             "", "----- CPU TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_SWG",            "", "----- SYS TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_SWG", "PatternPin2", "----- PIN TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_SWG", "PatternPat2", "----- PAT TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_SWG",            "", "----- SYS TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_SWG", "PatternPin2", "----- PIN TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_SWG", "PatternPat2", "----- PAT TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup2", spin1, mpin1, SBA,    tpin1, "CPU_SWG",            "", "----- SYS TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PIN,     dpin, "PIN_SWG", "PatternPin2", "----- PIN TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PAT,     dpin, "PAT_SWG", "PatternPat2", "----- PAT TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup3", spin1, mpin1, SBA,    tpin1, "CPU_SWG",            "", "----- SYS TRIGGER SETUP 3 ---------------------------------------"},
		{ "setup4", spin1, mpin1, PIN,     dpin, "PIN_SWG", "PatternPin2", "----- PIN TRIGGER SETUP 4 ---------------------------------------"},
		{ "setup5", spin1, mpin1, PAT,     dpin, "PAT_SWG", "PatternPat2", "----- PAT TRIGGER SETUP 5 ---------------------------------------"},
		//{ "setup1", spin2, mpin2, SBA,    tpin2, "CPU_SWG",            "", "----- SYS TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PIN,     dpin, "PIN_SWG", "PatternPin2", "----- PIN TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PAT,     dpin, "PAT_SWG", "PatternPat2", "----- PAT TRIGGER SETUP 1 2nd PIN -------------------------------"},
	};

	// tests loop
	double level = -40.0;
	double level_offset = 4.0;
	double frequency = 1e9;
	double error = 1.0;
	short tests = sizeof(test) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// label
		cout << test[i].label << endl;

		// setup mode
		bool delete_setup[] = { false, false, false, true };
		bool define_setup[] = {  true,  true, false, true };
		for (int mode = 0 ; mode < 4 ; mode++)
		{
			// lopp sites
			for (int sites = 0 ; sites < 4 ; sites++)
			{
				// select sites
				RunTime.SetActiveSites(sites == 1 ? SITE_1 : (sites == 2 ? SITE_2 : SITE_1+SITE_2));

				// delete setup
				if (delete_setup[mode])
					RF.DeleteSetup(test[i].setup_name.c_str());

				// setup
				if (define_setup[mode])
				{
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].src_pin, RF_SOURCE_MOD, RF_GEN_SPLIT);
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].msr_pin, RF_MEASURE);
					RF.ResolveSetup(test[i].setup_name.c_str());
				}
				else
					RF.SelectSetup(test[i].setup_name.c_str());

				// source setup
				RF.SetSource(test[i].src_pin, level, frequency);
				RF.DefineWaveform("sine", test[i].src_pin, 100e6, 0.0, RF_MODULATION_I_Q);
				FloatM1D wave(100);
				RF.LoadWaveform("sine", wave, wave, RF_TONE_1);
				FloatM2D mrk(1,1,1);
				RF.LoadAWGMarkers("sine", test[i].src_pin, mrk, true, RF_MODULATION_I);
				RF.EnableAWGMarker(test[i].src_pin, DSP_MARKER_1, RF_MODULATION_I);

				// loop test twice
				for (int trig = 0 ; trig < 2 ; trig++)
				{
					// select source waveform
					RF.SelectWaveform("sine", test[i].src_pin, RF_MODULATION_I_Q);

					// set and select measure waveform
					RF.SetMeasure(test[i].msr_pin, RF_SCALAR, level, frequency, 3e3);

					// marker trigger
					RF.ConnectTrigger(test[i].src_pin, DSP_TRIGGER_MARKER_1, "SWG_DIG", RF_MODULATION_I, RF_TONE_1);
					RF.ConnectTrigger(test[i].msr_pin, DSP_TRIGGER_START, "SWG_DIG");

					// destination trigger setup
					if (test[i].trg_src != CPU)
						RF.ConnectTrigger(test[i].src_pin, DSP_TRIGGER_START, test[i].sync_ref.c_str(), RF_MODULATION_I_Q, RF_TONE_1);

					// prepare RF
					RF.Prepare();

					// source trigger setup
					if (test[i].trg_src == SBA)
						SYS.ConnectSyncRef(tpin1, test[i].sync_ref.c_str());
					else if (test[i].trg_src == PIN)
					{
						DIGITAL.ConnectSyncRefTrigger(test[i].sync_ref.c_str(), dpin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
						DIGITAL.SetDriveState(dpin, DIGITAL_DRV_STATE_LOW);
					}
					else if (test[i].trg_src == PAT)
						DIGITAL.ConnectSyncRefs(test[i].pattern.c_str());

					// loop capture twice
					RF.SetTimeout(10e-3);
					FloatM power[2];
					for (int exec = 0 ; exec < 2 ; exec++)
					{
						// debug
						if (HUTDebug) std::cout << "----- M:" << mode << " S:" << sites << " T:" << trig << " E:" << exec << std::endl;

						// ***** FIX *****
						if (test[i].trg_src == CPU && exec == 1 )
							continue;
						if (test[i].trg_src == SBA && mode == 2 &&  sites == 2 )
							continue;
						// arm measure
						RF.StartMeasure(test[i].msr_pin);
						TIME.Wait(1e-3);

						// check for timeout
						TIME.StartTimer();
						BoolM timeout = RF.Wait(test[i].msr_pin);
						CHECK(TIME.StopTimer()*1e3 > 1.0);
						CHECK_EQUAL(BoolM(true), timeout);

						// arm measure
						RF.StartAWG(test[i].src_pin, RF_MODULATION_I_Q);
						TIME.Wait(1e-3);

						// check for timeout again
						if (test[i].trg_src != CPU)
						{
							TIME.StartTimer();
							BoolM timeout = RF.Wait(test[i].msr_pin);
							CHECK(TIME.StopTimer()*1e3 > 1.0);
							CHECK_EQUAL(BoolM(true), timeout);
						}

						// trigger
						if (test[i].trg_src == SBA)
							SYS.GenerateTrigger(tpin1);
						else if (test[i].trg_src == PIN || test[i].trg_src == PAT)
							DIGITAL.StartPattern(test[i].pattern.c_str());

						// check timeout
						TIME.StartTimer();
						timeout = RF.Wait(test[i].msr_pin);
						CHECK_CLOSE(0.5, TIME.StopTimer()*1e3, 0.5);
						CHECK_EQUAL(BoolM(false), timeout);

						// read data
						if (!timeout.AnyEqual(true))
						{
							RF.ReadPower(test[i].msr_pin, power[exec], UTL_VOID);
							if (HUTDebug) std::cout << "POWER: " << power[exec] << std::endl;
							CHECK_CLOSE(FloatM(level), power[exec], error);
							if (exec == 1)
								CHECK(power[0] != power[1]);
						}
						else
							std::cout << "TIMEOUT" << std::endl;

						// stop AWG
						RF.StopAWG(test[i].src_pin, RF_MODULATION_I_Q);
					}

					// trigger clean up
					RF.DisconnectTrigger(test[i].src_pin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I);
					RF.DisconnectTrigger(test[i].msr_pin, DSP_TRIGGER_START);
					if (test[i].trg_src != CPU)
						RF.DisconnectTrigger(test[i].src_pin, DSP_TRIGGER_START, RF_MODULATION_I);
					if (test[i].trg_src == CPU)
						SYS.DisconnectSyncRef(tpin1);
					else if (test[i].trg_src == PIN)
						DIGITAL.DisconnectSyncRef(test[i].sync_ref.c_str());
					else if (test[i].trg_src == PAT)
						DIGITAL.DisconnectSyncRefs();
				}

				// disbale markers
				RF.DisableAWGMarker(test[i].src_pin, DSP_MARKER_1, RF_MODULATION_I);

				// increment level and frequency for next tests
				level_offset *= ((level < -39.0 && level_offset < 0.0) || (level > -1.0 && level_offset > 0.0) ? -1.0 : 1.0);
				level += level_offset;
				frequency += 10e6;
			}
		}
	}
}
#endif

#ifdef TEST_TRIGGERED_SOURCE_MEASURE
//--------------------------------------------------------------------------------------------------
// Triggered Source and Measure
//--------------------------------------------------------------------------------------------------
TEST(TriggeredSourceMeasure)
{
	// title
	printf("##### Triggered Source and Measure #################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin1 = "SYSOUT_1_2"; CHECK(tpin1.Valid());
	PinM tpin2 = "SYSOUT_1_1"; CHECK(tpin2.Valid());
	PinM spin1 = "RF32_1_5";	 CHECK(spin1.Valid());
	PinM spin2 = "RF32_9_13";  CHECK(spin2.Valid());
	PinM mpin1 = "RF32_3_7";	 CHECK(mpin1.Valid());
	PinM mpin2 = "RF32_11_15"; CHECK(mpin2.Valid());
	PinM  dpin = "P0"; 				 CHECK(dpin.Valid());

	// execute objects
	ev_RunTime.Zap(true);
	UnitTestSetupObjects objects("TestGroup1", "MaskAC", "MaskDC", "Levels1", "PatternSetup3", "SyncTable3");
	CHECK(objects.Valid());

	// trigger modes
	enum TRIG {CPU,SBA,PIN,PAT};

	// test definition
	struct TEST
	{
		string  setup_name;
		PinM    src_pin;
		PinM    msr_pin;
		TRIG    trg_src;
		PinM    trg_pin;
		string  sync_ref;
		string  pattern;
		string  label;
	}
	test[] = 
	{
		//    name    src    msr  trg       pin        syncref        pattern  label
		{ "setup1", spin1, mpin1, CPU, UTL_VOID,            "",            "", "----- CPU TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_SWG_DIG",            "", "----- SYS TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_SWG_DIG", "PatternPin3", "----- PIN TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_SWG_DIG", "PatternPat3", "----- PAT TRIGGER SETUP 1 ---------------------------------------"},
		{ "setup1", spin1, mpin1, SBA,    tpin1, "CPU_SWG_DIG",            "", "----- SYS TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PIN,     dpin, "PIN_SWG_DIG", "PatternPin3", "----- PIN TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup1", spin1, mpin1, PAT,     dpin, "PAT_SWG_DIG", "PatternPat3", "----- PAT TRIGGER SETUP 1 (AGAIN) -------------------------------"},
		{ "setup2", spin1, mpin1, SBA,    tpin1, "CPU_SWG_DIG",            "", "----- SYS TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PIN,     dpin, "PIN_SWG_DIG", "PatternPin3", "----- PIN TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup2", spin1, mpin1, PAT,     dpin, "PAT_SWG_DIG", "PatternPat3", "----- PAT TRIGGER SETUP 2 ---------------------------------------"},
		{ "setup3", spin1, mpin1, SBA,    tpin1, "CPU_SWG_DIG",            "", "----- SYS TRIGGER SETUP 3 ---------------------------------------"},
		{ "setup4", spin1, mpin1, PIN,     dpin, "PIN_SWG_DIG", "PatternPin3", "----- PIN TRIGGER SETUP 4 ---------------------------------------"},
		{ "setup5", spin1, mpin1, PAT,     dpin, "PAT_SWG_DIG", "PatternPat3", "----- PAT TRIGGER SETUP 5 ---------------------------------------"},
		//{ "setup1", spin2, mpin2, SBA,    tpin2, "CPU_SWG_DIG",            "", "----- SYS TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PIN,     dpin, "PIN_SWG_DIG", "PatternPin3", "----- PIN TRIGGER SETUP 1 2nd PIN -------------------------------"},
		//{ "setup1", spin2, mpin2, PAT,     dpin, "PAT_SWG_DIG", "PatternPat3", "----- PAT TRIGGER SETUP 1 2nd PIN -------------------------------"},
	};

	// tests loop
	double level = -40.0;
	double level_offset = 4.0;
	double frequency = 1e9;
	double error = 1.0;
	short tests = sizeof(test) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// label
		cout << test[i].label << endl;

		// setup mode
		bool delete_setup[] = { false, false, false, true };
		bool define_setup[] = {  true,  true, false, true };
		for (int mode = 0 ; mode < 4 ; mode++)
		{
			// lopp sites
			for (int sites = 0 ; sites < 4 ; sites++)
			{
				// select sites
				RunTime.SetActiveSites(sites == 1 ? SITE_1 : (sites == 2 ? SITE_2 : SITE_1+SITE_2));

				// delete setup
				if (delete_setup[mode])
					RF.DeleteSetup(test[i].setup_name.c_str());

				// setup
				if (define_setup[mode])
				{
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].src_pin, RF_SOURCE_MOD, RF_GEN_SPLIT);
					RF.DefineSetup(test[i].setup_name.c_str(), test[i].msr_pin, RF_MEASURE);
					RF.ResolveSetup(test[i].setup_name.c_str());
				}
				else
					RF.SelectSetup(test[i].setup_name.c_str());

				// source setup
				RF.SetSource(test[i].src_pin, level, frequency);
				RF.DefineWaveform("sine", test[i].src_pin, 100e6, 0.0, RF_MODULATION_I_Q);
				FloatM1D wave(100);
				RF.LoadWaveform("sine", wave, wave, RF_TONE_1);
				RF.SelectWaveform("sine", test[i].src_pin, RF_MODULATION_I_Q);

				// measure setup
				RF.SetMeasure(test[i].msr_pin, RF_SCALAR, level, frequency, 3e3);

				// loop test twice
				for (int trig = 0 ; trig < 2 ; trig++)
				{
					// destination trigger setup
					if (test[i].trg_src != CPU)
					{
						RF.ConnectTrigger(test[i].src_pin, DSP_TRIGGER_START, test[i].sync_ref.c_str(), RF_MODULATION_I_Q, RF_TONE_1);
						RF.ConnectTrigger(test[i].msr_pin, DSP_TRIGGER_START, test[i].sync_ref.c_str());
					}

					// prepare RF
					RF.Prepare();

					// source trigger setup
					if (test[i].trg_src == SBA)
						SYS.ConnectSyncRef(tpin1, test[i].sync_ref.c_str());
					else if (test[i].trg_src == PIN)
					{
						DIGITAL.ConnectSyncRefTrigger(test[i].sync_ref.c_str(), dpin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
						DIGITAL.SetDriveState(dpin, DIGITAL_DRV_STATE_LOW);
					}
					else if (test[i].trg_src == PAT)
						DIGITAL.ConnectSyncRefs(test[i].pattern.c_str());

					// loop capture twice
					RF.SetTimeout(10e-3);
					FloatM power[2];
					for (int exec = 0 ; exec < 2 ; exec++)
					{
						// debug
						if (HUTDebug) std::cout << "----- M:" << mode << " S:" << sites << " T:" << trig << " E:" << exec << std::endl;

						// arm measure
						RF.StartAWG(test[i].src_pin, RF_MODULATION_I_Q);
						TIME.Wait(1e-3);

						// arm measure
						RF.StartMeasure(test[i].msr_pin);
						TIME.Wait(1e-3);

						// check for timeout
						if (test[i].trg_src != CPU)
						{
							TIME.StartTimer();
							BoolM timeout = RF.Wait(test[i].msr_pin);
							CHECK(TIME.StopTimer()*1e3 > 1.0);
							CHECK_EQUAL(BoolM(true), timeout);
						}

						// trigger
						if (test[i].trg_src == SBA)
							SYS.GenerateTrigger(tpin1);
						else if (test[i].trg_src == PIN || test[i].trg_src == PAT)
							DIGITAL.StartPattern(test[i].pattern.c_str());

						// check timeout
						TIME.StartTimer();
						BoolM timeout = RF.Wait(test[i].msr_pin);
						CHECK_CLOSE(0.5, TIME.StopTimer()*1e3, 0.5);
						CHECK_EQUAL(BoolM(false), timeout);

						// read data
						if (!timeout.AnyEqual(true))
						{
							RF.ReadPower(test[i].msr_pin, power[exec], UTL_VOID);
							if (HUTDebug) std::cout << "POWER: " << power[exec] << std::endl;
							CHECK_CLOSE(FloatM(level), power[exec], error);
							if (exec == 1)
								CHECK(power[0] != power[1]);
						}
						else
							std::cout << "TIMEOUT" << std::endl;

						// stop AWG
						RF.StopAWG(test[i].src_pin, RF_MODULATION_I_Q);
					}

					// trigger clean up
					if (test[i].trg_src != CPU)
					{
						RF.DisconnectTrigger(test[i].src_pin, DSP_TRIGGER_START, RF_MODULATION_I);
						RF.DisconnectTrigger(test[i].msr_pin, DSP_TRIGGER_START);
					}
					if (test[i].trg_src == CPU)
						SYS.DisconnectSyncRef(tpin1);
					else if (test[i].trg_src == PIN)
						DIGITAL.DisconnectSyncRef(test[i].sync_ref.c_str());
					else if (test[i].trg_src == PAT)
						DIGITAL.DisconnectSyncRefs();
				}

				// increment level and frequency for next tests
				level_offset *= ((level < -39.0 && level_offset < 0.0) || (level > -1.0 && level_offset > 0.0) ? -1.0 : 1.0);
				level += level_offset;
				frequency += 10e6;
			}
		}
	}
}
#endif

