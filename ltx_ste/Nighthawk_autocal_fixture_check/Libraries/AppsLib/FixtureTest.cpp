#include <Unison.h>
#include <UnisonDiag.h>
#include <UnisonIncludeDiag.h>
#include <DiagCommonSupport.h>
#include <stdio.h>
#include "relayBoard.h"
#include "rssgs.h"
#include "rf_generator.h"
#include "RFDiag.h"

using namespace std;
using namespace UTL;
#define RELAY_DELAY 0.5

static bool genInitialized = false;
static bool lbOpen = false;
int SgsSerialNum = 0;
int GeneratorPadValue = 10;

RFS::GENERATOR* sgs6GGen = NULL;

/************************************************************** Helper Functions *****************************/

//--------------------------------------------------------------------------------------------------------------------------
// Helper method enumerate pin names
//--------------------------------------------------------------------------------------------------------------------------
StringS EnumerateNamesOfPins(const PinML& Pins)
{
	char		pinNames[8192];
	
	pinNames[0] = 0;
	
	for (PinMLIter iter = Pins.Begin(); !iter.End(); ++iter) 
	{
		if (pinNames[0] != 0) strcat(pinNames, ":");
		strcat(pinNames, (*iter).GetName());
	}
	
	return StringS(pinNames);
}

bool InitializeGen()
{
	if (!genInitialized)
	{
		FILE * snfile = fopen("/opt/ltx_nic/pwrup/nh_autocal_config", "r");
		if (snfile)
		{
			char SgsSerialNumStr[16];
			rewind(snfile);
			fgets(SgsSerialNumStr, 16, snfile);
			SgsSerialNum = atoi(SgsSerialNumStr);
			fclose(snfile);
		}
		else
		{
			char dlogString[256];
			sprintf(dlogString, "Failed to open /opt/ltx_nic/pwrup/nh_autocal_config. Check File location and contents");
			DLOG.Text(dlogString);
			return false;
		}

		char dlogString[256];
		sprintf(dlogString, "SGS Serial number parsed as %d", SgsSerialNum);
		DLOG.Text(dlogString);

		printf("Looking for SGS GEN \n");

		char name[100];
		sprintf(name, "PCIE::0x162F::0x132E::%d::INSTR", SgsSerialNum );

		// probe generator (status = 0 is good)
		//
		ViSession handle = 0;
		ViStatus status = rssgs_init(name, 1, 0, &handle);

		if ( 0 == status )
		{
			sprintf(dlogString, "SGT_6G_ATN Generator Found; serial %d\n", SgsSerialNum);
			DLOG.Text(dlogString);
			if (NULL == sgs6GGen)
			{
				sgs6GGen = new RFS::SGS100A_6G_ATN_MOD(handle, SgsSerialNum);
			}
		}

		if (NULL != sgs6GGen)
		{
			sprintf(dlogString, "SGS_6G_ATN Calibration Generator connected\n");
			DLOG.Text(dlogString);
		}
		else
		{
			sprintf(dlogString, "---- ERROR --- Cannot find SGS_6G_ATN Generator\n");
			DLOG.Text(dlogString);
			return false;
		}

		//Setup generator
		sgs6GGen->Initialize();

		genInitialized = true;
	}

	return true;
}


void NHSetMeasure(  PinM            msrPin, 
                    RFMeasureModeS  mode, 
                    FloatM          maxLevel, 
                    FloatM          freq, 
                    FloatM          resBand, 
                    UnsignedS       averages, 
                    RFAverageModeS  avgMode, 
                    RFSyncModeS     syncMode,
                    BoolS           lowP)
{

	IntS ARY_SZ = (1024*32);
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;

    RF.SetMeasureUser( msrPin, mode, maxLevel, freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, syncMode);

    if(lowP)
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_LOW_PRECISION, averages, avgMode, 1, false);
    else
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, averages, avgMode, 1, false);
}

FloatM NHReadPower(PinM MsrPin)
{

	IntS ARY_SZ = (1024*32);
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM power;

    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
	//printf("   loOffset: %.2f\n", loOffset.GetScalarValue());
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
	//printf("   if_bin: %d\n", if_bin.GetScalarValue());
    FloatM1D spectrum(rdData.GetSize()/2+1);

    RF.ReadTimeDomain  (MsrPin , RF_DATA_RAW, rdData, simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 );

	//for (int i=if_bin-10; i<if_bin+10; i++)
	//{
	//	printf("bin %d: ",i); spectrum[i][SITE_1].Print();
	//}

    power = spectrum [if_bin];
	//printf("Power in bin: "); power[SITE_1].Print();
    return power;
}



FloatM MeasurePower(PinM MsrPin, FloatS test_level, FloatS test_freq)
{
    IntS ARY_SZ = (1024*32);
    IntS UTP_AVGS = 128;
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM1D spectrum(rdData.GetSize()/2+1);
    BoolM rf_wait;
    FloatM power;

    RF.DefineSetup ( "Measure" , MsrPin, RF_MEASURE);
    RF.ResolveSetup( "Measure" );

    RF.SelectSetup ( "Measure" );

	//printf("MeasurePower: LoOffset: %f\n", loOffset.GetScalarValue());
    RF.SetMeasureUser( MsrPin, RF_SCALAR, test_level, test_freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_ASYNCHRONOUS);

    RF.SetDigitizer  ( MsrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, UTP_AVGS, RF_AVERAGE_UTP, 1, false);

    RF.Prepare(); 

    RF.SetTimeout( 500e-3 );
    RF.StartMeasure(MsrPin);
    BoolM rf_tmout = RF.Wait( MsrPin );
    if(false != rf_tmout) printf("************ Timeout Error in MeasurePower ************\n");
    

    RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 );

    power = spectrum [if_bin];

	RF.DeleteSetup("Measure");

    return power;
}

FloatM MeasurePowerLF(PinM MsrPin, FloatS test_level, FloatS test_freq)
{
    IntS ARY_SZ = (1024*32);
    IntS UTP_AVGS = 128;
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(1e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM1D spectrum(rdData.GetSize()/2+1);
    BoolM rf_wait;
    FloatM power;

    RF.DefineSetup ( "Measure" , MsrPin, RF_MEASURE);
    RF.ResolveSetup( "Measure" );

    RF.SelectSetup ( "Measure" );

	printf("MeasurePower: LoOffset: %f\n", loOffset.GetScalarValue());
    RF.SetMeasureUser( MsrPin, RF_SCALAR, test_level, test_freq*100, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_ASYNCHRONOUS);

    RF.SetDigitizer  ( MsrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, UTP_AVGS, RF_AVERAGE_UTP, 1, false);

    RF.Prepare(); 

    RF.SetTimeout( 500e-3 );
    RF.StartMeasure(MsrPin);
    BoolM rf_tmout = RF.Wait( MsrPin );
    if(false != rf_tmout) printf("************ Timeout Error in MeasurePower ************\n");
    

    RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 );

    power = spectrum [10*if_bin];

	RF.DeleteSetup("Measure");

    return power;
}


//--------------------------------------------------------------------------------------------------------------------------
// Uses the AWGNH instrument to generate pure sinusoidal waves to test the digitizing capability of DIGNH.  
//
//--------------------------------------------------------------------------------------------------------------------------
void AWGStart(const char* TestName, const PinML& OutputPins, const FloatM& TestFrequencies)
{
    FloatM          peakAmplitude = 1.0;                    	
	FloatM			sampleRate = 100e6;
	UnsignedS    	numPoints = 10000;
    FloatM          offset = 0.0;
	
	// Generate sinusoids on one or more pins

    //Create Multi-Site Sinewave
    FloatM1D awgData = MATH.SineFrequency(sampleRate, numPoints, peakAmplitude, TestFrequencies);
    
    DSP.DefineWaveform     ("Sine", OutputPins);
    DSP.SetLoopCount       ("Sine", 0);
    DSP.SetFilter          ("Sine", DSP_FILTER_BYPASS, 0.0);
    DSP.LoadWaveform       ("Sine", OutputPins, awgData);

	DSP.SetSampleRate      ("Sine", sampleRate);
    DSP.SetRange           ("Sine", 0.33);

	DSP.SetOffsetMode       (OutputPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (OutputPins, offset);

    DSP.Connect  (OutputPins, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (OutputPins, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (OutputPins, 1.0, DSP_ANALOG_GAIN);

    DSP.Select   ("Sine", OutputPins);
    DSP.Prepare  ();
    DSP.Start    (OutputPins);

    // wait for delay to start
	TIME.Wait(1e-3);

}

//--------------------------------------------------------------------------------------------------------------------------
// Stops the AWGNH
//--------------------------------------------------------------------------------------------------------------------------
void AWGStop(const PinML& OutputPins)
{
	// Stop and disconnect each AWGNH channel
   	DSP.Stop(OutputPins);
}

//--------------------------------------------------------------------------------------------------------------------------
// Uses the DIGNH to start digitizing signals on the input pins.
//--------------------------------------------------------------------------------------------------------------------------
FloatM2D DigitizerStart(const char* TestName, const PinML& InputPins, const FloatM& TestFrequencies, const StringS& WaveformName, 
			const UnsignedS& NumSamples, const FloatS& SampleRate, const FloatS& Range, const FloatS& Offset, 
			bool useDownconversion, double carrierFrequency) 
{
	//printf("\n===================================================\n\n");
	//printf("Digitize(InputPins=%s, WaveformName=%s, NumSamples=%u, SampleRate=%f MHz, Range=%1.2f, Offset=%1.2f)\n", 
	//   (const char*)EnumerateNamesOfPins(InputPins), (const char*)WaveformName, (unsigned)NumSamples, 
	//   (float)SampleRate/1e6, (float)Range, (float)Offset);
	
	// Resolve the number of samples...it's 2x if we are using downconversion
	int numSamples = (useDownconversion ? (unsigned)NumSamples * 2 : (unsigned)NumSamples);
	
    // Establish DIGNH connections to input pins
    DSP.Connect(InputPins, DSP_TO_DUT, DSP_MODE_SE);
	
	// Define a waveform to contain the digitized input signal
    if (useDownconversion)
    {
	    DSP.DefineComplexWaveform (WaveformName, InputPins ); 
	    DSP.EnableDownconversionMode(InputPins, carrierFrequency, 0.0); 
    }
    else
    {
        DSP.DefineWaveform (WaveformName, InputPins ); 
	    DSP.DisableDownconversionMode(InputPins);
    }
    
    DSP.SetSampleRate  (WaveformName, SampleRate); 
    DSP.SetRange       (WaveformName, Range     );					 
    DSP.SetPoints      (WaveformName, NumSamples); 
    DSP.SetFilter      (WaveformName, DSP_FILTER_BYPASS, 50e6);  //50e6 forces dig filter to bypass?
    
    DSP.DisableLowSamplingMode(InputPins);               


    DSP.SetOffsetMode      (InputPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(InputPins, 0.0);              

    // Select and prepare waveform
    DSP.Select(WaveformName, InputPins);
    DSP.Prepare();
	
    // Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)numSamples/(float)SampleRate) * 1.05);
    DSP.Start(InputPins);
    DSP.Wait(InputPins);

    FloatM2D simData(InputPins.GetNumPins(), numSamples);

    // Read back data using sized SV array
    FloatM2D waveData(InputPins.GetNumPins(), numSamples);
    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);

    return waveData;
}

//--------------------------------------------------------------------------------------------------------------------------
// Stops the DIGNH and disconnects.
//--------------------------------------------------------------------------------------------------------------------------
void DigitizerStop(const PinML& InputPins)
{
	// Disconnect each DIGNH channel
    DSP.Disconnect(InputPins, DSP_TO_DUT);
}


/************************************************************** Tests *****************************/
TMResultM  RelayTest()
{
    printf("\n-------------------------------\nRelay Board Test\n-------------------------------\n\n");
	USB_RELAY_BOARD relayBoard;
    unsigned version = relayBoard.RelayVersion();
    if(0==version)
        return TM_FAIL;
	unsigned boardID = relayBoard.RelayGetId();
    printf("Read Version %d from relay board %d \n", version, boardID);  

	printf("RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	unsigned char relayStates = relayBoard.RelayReadAll();
	printf("Relay State 0x%x : %s\n", relayStates, relayStates==0?"Pass":"Fail");
	if (0 != relayStates)
		return TM_FAIL;

	for (int relayNumber = 0; relayNumber <8; relayNumber++)
	{
		bool relayOn = relayBoard.RelayOn(relayNumber);
		printf("Relay Number %d On : %s\n", relayNumber, relayOn?"Pass":"Fail");
		if (!relayOn)
			return TM_FAIL;
		TIME.Wait(RELAY_DELAY);

		bool relayOff = relayBoard.RelayOff(relayNumber);
		printf("Relay Number %d Off : %s\n", relayNumber, relayOff?"Pass":"Fail");
		TIME.Wait(RELAY_DELAY);
		if (!relayOff)
			return TM_FAIL;
	}

	printf("\n");

	std::vector<unsigned char> mask = {0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x55,0xaa};
	for (std::vector<unsigned char>::iterator it = mask.begin(); it != mask.end(); it++)
	{
		printf("RelayWriteAll(0x%x): ", *it);
		relayBoard.RelayWriteAll(*it);
		TIME.Wait(RELAY_DELAY);

		relayStates = relayBoard.RelayReadAll();
		printf("Relay State 0x%x : %s\n", relayStates, relayStates==*it?"Pass":"Fail");
		if (*it != relayStates)
			return TM_FAIL;
	}

	printf("RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	relayStates = relayBoard.RelayReadAll();
	printf("Relay State 0x%x : %s\n", relayStates, relayStates==0?"Pass":"Fail");
	if (0 != relayStates)
		return TM_FAIL;

	printf("\nTest Complete. All tests pass\n");
    return TM_PASS;
}


TMResultM GeneratorToPowerSensorTest()
{
    TMResultM testResult = TM_PASS;

	FloatM meterReading;
    double level = -20.0;
    double tolerance = 1.0;
    double freq = 1e9;
    double measure_power = 0.0;
	int result =0;

    printf("\n-------------------------------\nGenerator to Power Sensor Test\n-------------------------------\n\n");

    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");

        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }

    if (!genInitialized)
    {
             printf("Initializing Generator\n");
        if(!InitializeGen())
        {
           printf("Generator Initialization FAILED\n");
           return TM_FAIL;
        }
    }

    // Connect Generator to Power Sensor
    RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //NH pin is needed so request goes to NH driver


    // Turn On Generator
    sgs6GGen->SetFrequencyAndLevel(freq, level);

    TIME.Wait(1e-3);

    RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freq, meterReading, UTL_VOID);
    measure_power = meterReading[SITE_1];
    double expected = level - GeneratorPadValue;

    printf("Power level expected: %f dBm, Power Level Read: %f dBm, tolerance: +/- %f dBm \n", expected, measure_power, tolerance);

    if (measure_power < expected - tolerance || measure_power > expected + tolerance )
    {
        result++;
    }

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM GeneratorToRFPortTest()
{

	double level = -20.0;
    FloatM power;
    double tolerance = 25.0;
    double measure_power = 0.0;
    double frequency = 1e9;
	int result = 0;

    printf("\n-------------------------------\nGenerator to RF Port Test\n-------------------------------\n\n");

    PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }

    if (!genInitialized)
    {
    	printf("Initializing Generator\n");
        if(!InitializeGen())
        {
    	   printf("Generator Initialization FAILED\n");
           return TM_FAIL;
        }
    }


    // Turn On Generator
    sgs6GGen->SetFrequencyAndLevel(frequency, level);
    TIME.Wait(1e-3);

    for(unsigned port = 1; port <= 4; port++)
    {
        // Connect Generator to RF Port
        RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE);	
        TIME.Wait(1e-3);

        power = MeasurePower(rfpin[port-1], level, frequency);
        measure_power = power[SITE_1];
        double expected = level - GeneratorPadValue;

		printf("Port %d: Power level expected: %f dBm, Power Level Read: %f dBm, tolerance: +/- %f dBm \n", port, expected, measure_power, tolerance);

		if (measure_power < expected - tolerance || measure_power > expected + tolerance )
        {
            printf("Test FAIL\n");
            result++;
        }
    }

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM RFPortToPowerSensorTest()
{
    double level = -20.0;
    FloatM power;
    FloatM meterReading;
    double tolerance = 3.0;
    double measure_power = 0.0;
    double frequency = 1.5e9;
	int result = 0;

//	RF.DriverCommand("LOG_ON");
	RFDIAG.SetNighthawkTestHeadTypeDMDx();

    printf("\n-------------------------------\nRF Port Test to Power Sensor Test\n-------------------------------\n\n");
    PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }

    for(unsigned port = 1; port <= 4; port++)
    {
        // Connect Port to Power Sensor
        RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_POWER_SENSOR);	

        // Turn On Source
        RF.DefineSetup("setup", rfpin[port-1], RF_SOURCE_CW);
        RF.ResolveSetup("setup");
        RF.SetSource(rfpin[port-1], level, frequency);

        TIME.Wait(1e-3);

        RF.MeasureAutoCalLoadBoardPower(rfpin[port-1], level, frequency, meterReading, UTL_VOID);
        measure_power = meterReading[SITE_1];
        double expected = level;

		printf("Port %d: Power level expected: %f dBm, Power Level Read: %f dBm, tolerance: +/- %f dBm \n", port, expected, measure_power, tolerance);

		if (measure_power < expected - tolerance || measure_power > expected + tolerance )
        {
            printf("Test FAIL\n");
            result++;
        }
    }

//	RF.DriverCommand("LOG_OFF");
	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM RFClockToPowerSensorTest()
{
	printf("\n-------------------------------\nRF Clock to Power Sensor Test\n-------------------------------\n\n");

	FloatM power;
    FloatM meterReading;
    double tolerance = 1.0;
    double measure_power = 0.0;
	int result = 0;


    enum {CLK_MODE_TYPES = 6};

    double     freq_vals[CLK_MODE_TYPES] = {10e6, 50e6, 150e6, 10e6, 50e6, 150e6}; // LJC clock freq range is 10MHz to 200MHz
    double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, 0.5, -1.5, -1.0, -0.5}; // LJC level range is -15 to 9 dBm

    PinM nhclkPin = "Slot216_CLK_1";
    PinM rfpin    = "Slot216_RF_1";

    FloatM setfreq =  4.2e6;
    FloatM setlevel = 0.0;
    ClockModeM setmode = CLOCK_MODE_SQUARE;

    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }

	// Connect LJC to Power Sensor
	RF.ConnectAutoCalLoadBoard(rfpin, RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);	

	// Turn On Clock
	printf("Connecting clock: ");
	CLOCK.Connect(nhclkPin);

    for (int i = 0; i < CLK_MODE_TYPES; i++)
    {
        // Set level and freq from table
        setlevel = level_vals[i];
        setfreq  = freq_vals[i];
        printf("Set - Freq:%f, Level: %f \n", freq_vals[i], level_vals[i]);
        CLOCK.Set (nhclkPin, setfreq, setmode, setlevel);

        TIME.Wait(1e-3);

		FloatM getfreq;
		FloatM getlevel;
		// clock frequency
        getfreq = CLOCK.GetFrequency(nhclkPin);
        printf("Readback Clock Frequency: "); getfreq[SITE_1].Print();
        
        // clock level
        getlevel = CLOCK.GetLevel(nhclkPin);
		printf("Readback Clock Level: "); getlevel[SITE_1].Print();


		RF.MeasureAutoCalLoadBoardPower(rfpin, level_vals[i], freq_vals[i], meterReading, UTL_VOID);
		measure_power = meterReading[SITE_1];

		printf("LJC: Power level expected: %f dBm, Power Level Read: %f dBm, tolerance: +/- %f dBm \n", level_vals[i], measure_power, tolerance);

		if (measure_power < level_vals[i] - tolerance || measure_power > level_vals[i] + tolerance )
		{
			printf("Test FAIL\n");
			result++;
		}
    }

	CLOCK.Disconnect(nhclkPin);

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}

TMResultM RFClockToPortTest()
{

//	RF.DriverCommand("LOG_ON");
//	RF.DriverCommand("SYN_LOG_ON");
	printf("\n-------------------------------\nRF Clock to RF Port Test\n-------------------------------\n\n");
    FloatM power;
    FloatM meterReading;
    double tolerance = 25.0;
    double measure_power = 0.0;
	int result = 0;

    PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    PinM nhclkPin = "Slot216_CLK_1";

    enum {CLK_MODE_TYPES = 6};
    double     freq_vals[CLK_MODE_TYPES] =  {10e6, 10e6, 10e6, 10e6, 10e6, 10e6};
    double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, 0.5, 0.0, -0.5, -1.0};

    FloatM setfreq =  1.0e9;
    FloatM setlevel = 0.0;
    ClockModeM setmode = CLOCK_MODE_SQUARE;

    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }


    for(unsigned port = 0; port < 4; port++)
    {
		// Turn On Clock
		printf("Connecting clock: ");
		CLOCK.Connect(nhclkPin);


        // Connect Clock to RF Port
//        RF.ConnectAutoCalLoadBoard(rfpin[port], RF_AUTOCAL_PORT_TO_CLOCK);	
        RFDIAG.ConnectNighthawkLJCToPort(port+1);	
        TIME.Wait(1e-3);


		for (int i = 0; i < CLK_MODE_TYPES; i++)
		{
			// Set level and freq from table
			setlevel = level_vals[i];
			setfreq  = freq_vals[i];
			printf("Set - Freq:%f, Level: %f \n", freq_vals[i], level_vals[i]);
			CLOCK.Set (nhclkPin, setfreq, setmode, setlevel);

			TIME.Wait(1e-3);

			power = MeasurePowerLF(rfpin[port], level_vals[i], freq_vals[i]);
			measure_power = power[SITE_1];

			printf("Port %d: Power level expected: %f dBm, Power Level Read: %f dBm, tolerance: +/- %f dBm \n", port+1, level_vals[i], measure_power, tolerance);

			if (measure_power < level_vals[i] - tolerance || measure_power > level_vals[i] + tolerance )
			{
				printf("Test FAIL\n");
				result++;
			}

		}

		CLOCK.Disconnect(nhclkPin);
    }
//	RF.DriverCommand("SYN_LOG_OFF");
//	RF.DriverCommand("LOG_OFF");
	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}

TMResultM GeneratorToDigTest()
{
	printf("\n-------------------------------\nGenerator to Digitizer Test\n-------------------------------\n\n");

	double level = 0.0;
    FloatM power;
    double tolerance = 25.0;
    double measure_power = 0.0;
    double frequency = 10e6;


    if (!lbOpen)
    {
        // open loadboard
        printf("Opening RF32 Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open RF32 Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }

    if (!genInitialized)
    {
    	printf("Initializing Generator\n");
        if(!InitializeGen())
        {
    	   printf("Generator Initialization FAILED\n");
           return TM_FAIL;
        }
    }

	USB_RELAY_BOARD relayBoard;
	unsigned version = relayBoard.RelayVersion();
	if(0==version)
		return TM_FAIL;
	unsigned boardID = relayBoard.RelayGetId();
	printf("Read Version %d from relay board %d \n", version, boardID);  

	printf("RelayReset: ");
	relayBoard.RelayReset();

    // Turn On Generator
    sgs6GGen->SetFrequencyAndLevel(frequency, level);
    TIME.Wait(1e-3);

	// Connect Generator to RF Output Port on Loadboard (RF32 Port 10)
	// This port is connected to the relay board relay #6
	RFDIAG.ConnectNighthawkAutoCalLoadBoardPortToResource(10, 0);	

	// Select the external source at the relay board via relay #6
	relayBoard.RelayOn(6);
	TIME.Wait(RELAY_DELAY);

	PinML digpins = "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4";
	PinML          	inputPins; 

	int result = 0;

    for(unsigned port = 0; port < 4; port++)
    {
		// Connect a dig port to the RF Source through the relay board
		relayBoard.RelayOn(port + 2);
		TIME.Wait(RELAY_DELAY);

		// Now make a measurement with the DIG
		const char*         waveformName = "Signal";
		const unsigned int  numSamples = 8192;
		const double        sampleRate = 81.92e6;
		const double		binWidth = sampleRate/numSamples;		// Fourier frequency
		const double        range = 0.6;
		const double        offset = 0.0;

		inputPins  = digpins[port];

		FloatM		testFrequencies(inputPins.GetNumPins());
		
		testFrequencies[SITE_1] = frequency;
		
		// Digitize the signals on all input pins. 
		FloatM2D    digitizedData = DigitizerStart("EXT_SOURCE_TO_DIG", inputPins, testFrequencies, waveformName, numSamples, sampleRate, range, offset, false, 0.0); 

		// read slice
		FloatM2D slice;
		DSP.ReadWaveform(waveformName, inputPins, FloatM1D(inputPins.GetNumPins(), numSamples / 2), FloatM1D(inputPins.GetNumPins(), numSamples / 4), slice, FloatM1D(UTL_VOID));

		printf("\n===================================================\n\n"); 
			
		SITE   siteIndex = (SITE)(SITE_1);
		const FloatS1D&	data = digitizedData[siteIndex][0];

		// Perform a FFT with magnitudes returned
		FloatS1D		magFFT = UTL_MATH::MagFFT(data);
		unsigned		fftSize = magFFT.GetSize();

		printf("Analyzing frequency spectrum for dig port %d, site %d (FFT is %u points with each bin containing %3.2f KHz)\n", 
						port+1, siteIndex, fftSize, binWidth/1e3);
		
		// Determine the bin that contains the desired frequency
		int			bin = (unsigned)floor(testFrequencies[siteIndex] / binWidth);
		float		magnitudeAtTestPoint = (float)magFFT[bin];


		printf("Test frequency %3.3f MHz lies in FFT bin# %d (one based) and has a magnitude of %1.4f volts\n", 
					(float)testFrequencies[siteIndex]/1e6, bin + 1, magnitudeAtTestPoint);

		// Find the total magnitude of the signal and then determine the average magnitude of the signal.
		float 		totalMagnitude = 0.0, maxMagnitude = 0.0;
		int			maxMagIndex = -1;

		//Start in bin 1 so we don't look at DC
		for (int i=1; i<fftSize; i++) 
		{
			float	mag = magFFT[i];
			totalMagnitude += mag;
			if (mag > maxMagnitude)
			{
				maxMagnitude = mag;
				maxMagIndex = i;
			}
		}
		float averageMagnitude = totalMagnitude / numSamples;

		printf("Average magnitude of all FFT bins is %1.4f\n", averageMagnitude);
		printf("Max magnitude of all FFT bins is %1.4f and occurs in bin %d (one based)\n", maxMagnitude, maxMagIndex + 1);

		// Make sure that the DFT magnitude at this point is at least 1000x the average magnitude of any FFT bin. Use average magnitude
		// and don't compare to total magnitude because over the whole spectrum, low noise levels may actually contribute a
		// surprisingly large amount of total power.
		double	signalToAvgMagRatio = magnitudeAtTestPoint / averageMagnitude;
		bool 	signalDetected = (signalToAvgMagRatio >= 1000.0);
		if (!signalDetected)
		{
			printf("Test Fail\n");
			result++;
		}
	
		printf("signalDetected = %s (mag of signal bin was %3.2lf times stronger than average bin mag)\n", 
					signalDetected ? "true" : "false", signalToAvgMagRatio);

		// Disconnect Dig pin
		relayBoard.RelayOff(port + 2);
		
		// Stop DIGNH device. 
		DigitizerStop(inputPins);
	}

	relayBoard.RelayReset();

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM AwgToDigDirectTest()
{
	printf("\n-------------------------------\nAWG to Digitizer Test\n-------------------------------\n\n");

	int result = 0;
	USB_RELAY_BOARD relayBoard;
	unsigned version = relayBoard.RelayVersion();
	if(0==version)
		return TM_FAIL;
	unsigned boardID = relayBoard.RelayGetId();
	printf("Read Version %d from relay board %d \n", version, boardID);  

	// When the relay board is in the reset state, AWG1 is connected to DIG1, and AWG2 is connnected to DIG2
	printf("RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	PinML		    	outputPins = "Slot216_AWG_1+Slot216_AWG_2"; 
	PinML          		inputPins = "Slot216_DIG_1+Slot216_DIG_2"; 
	const char*         waveformName = "Signal";
	const unsigned int  numSamples = 8192;
	const double        sampleRate = 81.92e6;
	const double		binWidth = sampleRate/numSamples;		// Also known as Fourier frequency
	const double        range = 0.6;
	const double        offset = 0.0;
	const char*			testName = "AwgToDigTest";

	printf("Num Input Pins: %d. Sites: %d \n",inputPins.GetNumPins(), ActiveSites.GetNumSites());
	FloatM		testFrequencies(ActiveSites.GetNumSites());
	
	testFrequencies[SITE_1] = 10.0e6;

	// Generate sinusoidal signals on all output pins looping indefinitely. 
	AWGStart(testName, outputPins, testFrequencies); 
	
	// Digitize the signals on all input pins. 
	FloatM2D    digitizedData = DigitizerStart(testName, inputPins, testFrequencies, waveformName, numSamples, sampleRate, range, offset, false, 0.0); 

	// read slice
	FloatM2D slice;
	DSP.ReadWaveform(waveformName, inputPins, FloatM1D(inputPins.GetNumPins(), numSamples / 2), FloatM1D(inputPins.GetNumPins(), numSamples / 4), slice, FloatM1D(UTL_VOID));

	// Analyze each pin/site's frequency domain to detect the presence of a signal at the appropriate frequency bin
	for (int pinIndex=0; pinIndex<inputPins.GetNumPins(); pinIndex++)
	{
		for (int site = 0; site < ActiveSites.GetNumSites(); site++)
		{
			printf("\n===================================================\n\n"); 
			SITE   siteIndex = (SITE)(site+1);
			const FloatS1D&	data = digitizedData[siteIndex][pinIndex];

			// Perform a FFT with magnitudes returned
			FloatS1D		magFFT = UTL_MATH::MagFFT(data);
			unsigned		fftSize = magFFT.GetSize();
			printf("Analyzing frequency spectrum for pin %d, site %d (FFT is %u points with each bin containing %3.2f KHz)\n", 
							pinIndex, siteIndex, fftSize, binWidth/1e3);
			
			// Determine the bin that contains the desired frequency
			int			bin = (unsigned)floor(testFrequencies[siteIndex] / binWidth);
			float		magnitudeAtTestPoint = (float)magFFT[bin];

			printf("Test frequency %3.3f MHz lies in FFT bin# %d (one based) and has a magnitude of %1.4f volts\n", 
						(float)testFrequencies[siteIndex]/1e6, bin + 1, magnitudeAtTestPoint);

			// Find the total magnitude of the signal and then determine the average magnitude of the signal.
			float 		totalMagnitude = 0.0, maxMagnitude = 0.0;
			int			maxMagIndex = -1;

			//Start in bin 1 so we don't look at DC
			for (int i=1; i<fftSize; i++) 
			{
				float	mag = magFFT[i];
				totalMagnitude += mag;
				if (mag > maxMagnitude)
				{
					maxMagnitude = mag;
					maxMagIndex = i;
				}
			}
			float averageMagnitude = totalMagnitude / numSamples;
	
			printf("Average magnitude of all FFT bins is %1.4f\n", averageMagnitude);
			printf("Max magnitude of all FFT bins is %1.4f and occurs in bin %d (one based)\n", maxMagnitude, maxMagIndex + 1);
   
			// Make sure that the DFT magnitude at this point is at least 1000x the average magnitude of any FFT bin. Use average magnitude
			// and don't compare to total magnitude because over the whole spectrum, low noise levels may actually contribute a
			// surprisingly large amount of total power.
			double	signalToAvgMagRatio = magnitudeAtTestPoint / averageMagnitude;
			bool 	signalDetected = (signalToAvgMagRatio >= 1000.0);
			if (!signalDetected)
			{
				result++;
			}
			printf("signalDetected = %s (mag of signal bin was %3.2lf times stronger than average bin mag)\n", 
						signalDetected ? "true" : "false", signalToAvgMagRatio);
		} 
	} 
    
	
	// Stop all AWGNH and DIGNH devices. 
	DigitizerStop(inputPins);
	AWGStop(outputPins);

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM AwgToDigTest()
{
	printf("\n-------------------------------\nAWG to Digitizer Test\n-------------------------------\n\n");

	int result = 0;
	USB_RELAY_BOARD relayBoard;
	unsigned version = relayBoard.RelayVersion();
	if(0==version)
	{
		printf("*********** Test Fail -- cannot communicate with relay board ************\n");
		return TM_FAIL;
	}
	unsigned boardID = relayBoard.RelayGetId();
	//printf("Read Version %d from relay board %d \n", version, boardID);  

	// When the relay board is in the reset state, AWG1 is connected to DIG1, and AWG2 is connnected to DIG2
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	PinML		    	awgPins = "Slot216_AWG_1+Slot216_AWG_2"; 
	PinML          		inputPins = "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4"; 
	const char*         waveformName = "Signal";
	const unsigned int  numSamples = 10500;
	const double        sampleRate = 105e6;
	const double		binWidth = sampleRate/numSamples;		// Also known as Fourier frequency
	const double        range = 0.6;
	const double        offset = 0.0;
	const char*			testName = "AwgToDigTest";

	double testFreqList[3] = {15e6, 20e6, 25e6};

	for (int awgIndex =0; awgIndex<2; awgIndex++)
	{

		PinML outputPins = awgPins[awgIndex]; 

		printf("\n===================Testing AWG %d ================================\n\n", awgIndex +1); 

		for (int freqIter = 0; freqIter < 3; freqIter ++)
		{
			FloatM		testFrequencies(ActiveSites.GetNumSites());
			testFrequencies[SITE_1] = testFreqList[freqIter];
			printf("----- Testing with Frequency: %0.1f MHz -----------", testFreqList[freqIter]/1e6);

			// Generate sinusoidal signals on all output pins looping indefinitely. 
			AWGStart(testName, outputPins, testFrequencies); 

			for (int port =0; port < 4; port++)
			{
				// Set the relay board to connect AWG1 to the selected dig port
				relayBoard.RelayOn(awgIndex); //AWG
				relayBoard.RelayOn(port + 2); //DIG Port
				TIME.Wait(RELAY_DELAY);

				// Digitize the signals on all ports. 
				FloatM2D    digitizedData = DigitizerStart(testName, inputPins, testFrequencies, waveformName, numSamples, sampleRate, range, offset, false, 0.0); 

				// read slice
				FloatM2D slice;
				DSP.ReadWaveform(waveformName, inputPins[port], FloatM1D(inputPins.GetNumPins(), numSamples / 2), FloatM1D(inputPins.GetNumPins(), numSamples / 4), slice, FloatM1D(UTL_VOID));

				// Analyze port's frequency domain to detect the presence of a signal at the appropriate frequency bin
				printf("\n Testing DIG Port %d \n", port+1); 
				SITE   siteIndex = (SITE)(SITE_1);
				const FloatS1D&	data = digitizedData[siteIndex][port];

				// Perform a FFT with magnitudes returned
				FloatS1D		magFFT = UTL_MATH::MagFFT(data);
				unsigned		fftSize = magFFT.GetSize();
				//printf("Analyzing frequency spectrum for port %d, site %d (FFT is %u points with each bin containing %3.2f KHz)\n", 
				//				port+1, siteIndex, fftSize, binWidth/1e3);
				
				// Determine the bin that contains the desired frequency
				int			bin = (unsigned)floor(testFrequencies[siteIndex] / binWidth);
				float		magnitudeAtTestPoint = (float)magFFT[bin];

				printf("  Test frequency %3.3f MHz lies in FFT bin# %d (one based) and has a magnitude of %1.4f volts\n", 
							(float)testFrequencies[siteIndex]/1e6, bin + 1, magnitudeAtTestPoint);

				// Find the total magnitude of the signal and then determine the average magnitude of the signal.
				float 		totalMagnitude = 0.0, maxMagnitude = 0.0;
				int			maxMagIndex = -1;

				//Start in bin 1 so we don't look at DC
				for (int i=1; i<fftSize; i++) 
				{
					float	mag = magFFT[i];
					totalMagnitude += mag;
					if (mag > maxMagnitude)
					{
						maxMagnitude = mag;
						maxMagIndex = i;
					}
				}
				float averageMagnitude = totalMagnitude / numSamples;

				//printf("Average magnitude of all FFT bins is %1.4f\n", averageMagnitude);
				//printf("Max magnitude of all FFT bins is %1.4f and occurs in bin %d (one based)\n", maxMagnitude, maxMagIndex + 1);

				// Make sure that the DFT magnitude at this point is at least 1000x the average magnitude of any FFT bin. Use average magnitude
				// and don't compare to total magnitude because over the whole spectrum, low noise levels may actually contribute a
				// surprisingly large amount of total power.
				double	signalToAvgMagRatio = magnitudeAtTestPoint / averageMagnitude;
				bool 	signalDetected = (signalToAvgMagRatio >= 1000.0);
				if (!signalDetected)
				{
					result++;
					printf("  ************* Test FAIL ********************\n");
				}
				printf("  Signal Detected = %s (mag of signal bin was %3.2lf times stronger than average bin mag)\n", 
							signalDetected ? "true" : "false", signalToAvgMagRatio);

				// reset the relay board
				relayBoard.RelayReset();

				// Stop the DIGNH device. 
				DigitizerStop(inputPins);
				TIME.Wait(RELAY_DELAY);

			} // end for all dig ports
			
			printf("\n------------------------------\n\n"); 
			
			// Stop AWGNH device. 
			AWGStop(outputPins);
		}
	}


	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


TMResultM AwgToDMMTest()
{
	printf("\n-------------------------------\nAWG to DMM DC Test\n-------------------------------\n\n");

	int result = 0;
	USB_RELAY_BOARD relayBoard;

	PinM dmmPinM = PinML("ALL_DMM34401A")[0];
	// Configure DMM 
	DMM.Initialize(dmmPinM);
	DMM.SetMeasureMode    (dmmPinM, DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples (dmmPinM, 10);

	//Validate Relay board version
	unsigned version = relayBoard.RelayVersion();
	if(0==version)
		return TM_FAIL;
	unsigned boardID = relayBoard.RelayGetId();
	printf("Read Version %d from relay board %d \n", version, boardID);  

	// When the relay board is in the reset state, DMM is connnected
	printf("RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	PinML		    	awgPins = "Slot216_AWG_1+Slot216_AWG_2"; 
	const char*			testName = "AwgToDMMTest";

	//Initialize AWG
	DSP.Initialize(awgPins);
	FloatM Zout = 50.0;
	DSP.SetDUTImpedance(awgPins,Zout);
	DSP.SetOffsetMode      (awgPins, DSP_OFFSET_INTERNAL);
	DSP.SetCommonModeOffset(awgPins, 0.0);
	DSP.SetStaticDCOutput  (awgPins, 0.3);
	FloatM resultM;
	FloatM simValM(0.1234567);

	for (int awgIndex =0; awgIndex<2; awgIndex++)
	{

		PinML outputPins = awgPins[awgIndex]; 

		printf("\n===================Testing AWG %d ================================\n\n", awgIndex +1); 

		// Set the relay board to connect selected AWG to the DMM
		// The relay board resets to connect relay #6 to the DMM
		PinM awgPin = awgPins[awgIndex];
		DSP.Connect(awgPin, DSP_TO_DUT, DSP_MODE_SE);
		relayBoard.RelayOn(awgIndex); //AWG
		TIME.Wait(RELAY_DELAY);
		
		// read DMM
		// Measure with range 5.0V
		DMM.Measure (dmmPinM, FloatS(5.0), FloatS(0.0001), resultM, simValM);

		if (resultM[SITE_1] > 0.35 || resultM[SITE_1] < 0.25)
		{
			printf("AWG %d failed DMM test. Expected 0.3V reading, got %fV\n", awgIndex+1, (double)resultM[SITE_1]);
			result = 1;
		}
   else
   {
 			printf("AWG %d passed DMM test. Expected 0.3V reading, got %fV\n", awgIndex+1, (double)resultM[SITE_1]);
   }

	}

	// Disconnect meter
	DMM.SetMeasureMode(dmmPinM, DMM_DISCONNECTED);

	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	// Stop all AWGNH devices. 
	AWGStop(awgPins);

	if (0 == result)
	{
		printf("\n=============Test PASS============================\n\n"); 
		return TM_PASS;
	}
	else
	{
		printf("\n=============Test FAIL============================\n\n"); 
		return TM_FAIL;
	}
}


