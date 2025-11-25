Nighthawk RF HUT ReadMe

Test Name: TestRFNHHUT.ut

Purpose:    Test Nighthawk RF module with actual hardware

Owner:      Brian Joss

Created:    May 19, 2014

History: 
            May 19, 2014: Created

Supported Testers:
            Diamond with Nighthawk
            DiamondX with Nighthawk
            Nighthawk single brick standalone configuration

Required HW: 
            Nighthawk

Required Loadboard:
    Diamond:  Nighthawk Interconnect Loadboard 974-1553-00
    DiamondX: Nighthawk Interconnect Loadboard 974-1554-00
    
    Nighthawk Standalone (bench test):
    Nighthawk I/O connections must be made as follows:
        LCRF_CLK : DIGNH_1
        AWGNH_1  : DIGNH_2
        AWGNH_2  : DIGNH_4
        RFNH_1   : RFNH_2
        RFNH_3   : RFNH_4

APIs Tested:

    RF.SetMeasureUser( msrPin, mode, maxLevel, freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, syncMode);
    RF.SetMeasureUser( MsrPin, RF_SCALAR, test_level, test_freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_ASYNCHRONOUS);
    RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, RF_iffreq, RF_FILTER_LOW_PASS, 25.0e6, 50e6);

    RF.SetMeasure(mpins, RF_SCALAR, 0.0, 1.5e9, 30e3, 1, RF_AVERAGE_UTP);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1.5e9, 1e3);

    RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, averages, avgMode, 1, false);
    RF.SetDigitizer  ( MsrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, UTP_AVGS, RF_AVERAGE_UTP, 1, false);
    RF.SetDigitizer  (mpin, (RF_iffreq*4.0), samples, 22.0e6, RF_HIGH_PRECISION, utp_avg, RF_AVERAGE_UTP, 1, false); 

    RF.ReadCalFactorsRF(MsrPin , rf_msr_cf);

	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
    RF.DefineWaveform("wave", spins, 100e6, 50e6, RF_MODULATION_I_Q);

    RF.LoadWaveform("wave", waveSourceData, waveSourceData, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);

	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);

    RF.SelectWaveform("wave", spins, RF_MODULATION_I_Q);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);

	RF.SetWaveformSampleRate     ("sineWave", fs_src, RF_MODULATION_I_Q);
	RF.SetWaveformFilterFrequency("sineWave", 50.0e6, RF_MODULATION_I_Q);

    RF.ConnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);
	RF.ConnectAWG(spin, RF_MODULATION_I_Q);

    RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
    RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
    RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
    RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

    RF.ReadTimeDomain  (MsrPin , RF_DATA_RAW, rdData, simData );

    RF.DefineSetup("setup", spin,  RF_SOURCE_CW);
    RF.DefineSetup("setup", mpin,  RF_MEASURE);
    RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
    
    RF.ResolveSetup( "CW_LOOPBACK" );
    RF.SelectSetup ( "CW_LOOPBACK" );
    RF.Prepare(); 

    RF.SetTimeout( 100e-3 );
    RF.StartAWG     (spin,RF_MODULATION_I_Q);
    RF.StartMeasure(MsrPin);
    RF.Wait( MsrPin );

    RF.Initialize();

	RF.SetSource(p1, level, frequency);
	RF.SetSource(p1, level, frequency, RF_PERFORMANCE_HIGH_SNR);
	RF.SetSource(p1, level, frequency+10e6, RF_PERFORMANCE_HIGH_LINEARITY);
	RF.SetSource(p1, level, frequency);
	RF.SetSource(p13, level, frequency);
    RF.SetSource(spins, 0.0, 1.5e9);

	RF.SetSourceLevelOffset(p1, 1.0);

	RF.ConnectTrigger(mpin, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING); //Any ConnectTrigger Statement causes NH to connect to CPU trigger

    RF.ConnectDUTTrigger  (mpin,      DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR));
    RF.ConnectDUTTrigger  (mpin, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING);

    RF.ConnectDUTTrigger  (spin,      DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR),RF_MODULATION_I_Q,RF_TONE_1);

    RF.SetEnvelopeTriggerLevel(mpin, test[i].level-10, 50e9, DSPTriggerEventS(DSP_TRIGGER_RISING), true);
    RF.StartAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);
    RF.EnableModulation(spins);

    RF.DisableModulation(spins);
	RF.DeleteSetup("CW_LOOPBACK");
	RF.DeleteWaveform("dummy");
    RF.DisconnectTrigger  (mpin, DSP_TRIGGER_START);
    RF.DisconnectTrigger  (spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);

Instructions:
    Install specified loadboard, or connect Nighthawk I/O as decribed in Loadboard section.
    Excecute the test program. At the command line prompt enter: TestRFNHHUT.ut
    All tests should pass and no errors should be reported.


