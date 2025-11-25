/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////
//
// Module: HMMCkIF.cpp
//
// Purpose: Checks the IF circuit's DSAs and noise bandwidth filters to the digitizer.
//
// History:
//   20140905 - Created
//
///////////////////////////////////////////////////////////////////////////////////

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace DCV;
using namespace UTL;
using namespace LTXC::Xseries;

// This method is where parameters are initialized.
void HMMCkIF::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

	AddCharParameter("SelectedHMMPort", "0=All RF Ports, Selectable HMM Ports 1 thru 8.", IntS(0));
	AddCharParameter("EnableFilterPlots",    "TRUE=Enable Filter Plotting.", BoolS(false));

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkIF::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

	// SelectedHMMPort
	SelectedHMMPort = 0;
	if( !GetCharParameter ("SelectedHMMPort", SelectedHMMPort)) cout<<"Internal Error: Characaterization Parameter SelectedHMMPort not found" << endl;
	if( UseOpToolOpVars ) 
	{
		OpVarName = "IF_SELECTED_HMM_PORT"; SelectedHMMPort = GetInt_OpVar( OpVarName ); 
	}
	if( SelectedHMMPort<1 || SelectedHMMPort>8 ) SelectedHMMPort = 0;
	if( DCVTrace || SelectedHMMPort != 0 )	cout << "SelectedHMMPort = " << SelectedHMMPort <<  endl;

	// EnableFilterPlots
	if( !GetCharParameter("EnableFilterPlots", EnableFilterPlots) ) cout << "Internal Error: Characaterization Parameter EnableFilterPlots not found, defaulting to " << EnableFilterPlots << endl;
	if( UseOpToolOpVars )
	{
		OpVarName = "IF_FILTER_ENABLE_PLOTS"; EnableFilterPlots = GetBoolOpVar(OpVarName);
	} 
	if( DCVTrace || EnableFilterPlots != false ) cout << "EnableFilterPlots = " << EnableFilterPlots <<  endl;

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkIF::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkIF" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

	// Perform the task here

	RF_BRICK HmmBrick;
	RF_MODULE HmmModule;
	RF_HMM_MONITOR IFdetector;  // RF_HMM_RF_VOUT_CH2 : RF_HMM_RF_VOUT_CH1;
	PinML	hmmPins("ALL_HMM"); // All pins from adapter board. 
	FloatS  expected = 0.0;        
	FloatS  loTol;         
	FloatS  hiTol;         
	FloatS  loLimit;         
	FloatS  hiLimit;         
	StringS commentString = "";
	int     numDigits = 3;
	int     testID;
	FloatS	srcLevel;
	FloatS	srcFreq;
	FloatS	LOOffset = 1.101e6;
	const std::string digType(getDigType());


	if( CalLbStatus!=RF_AUTOCAL_OK  && IS_TESTER)
		throw TaskIncompleteException( "HMMCkIF Cal Loadboard Not Open", __FILE__, __LINE__ );

	//--------------------------------------------------------------------------------------------------------
	// IF DSA Test.
	//--------------------------------------------------------------------------------------------------------
//	for (int pinIdx = hmmPins.GetNumPins() - 1; pinIdx >=0; --pinIdx )
	for (int pinIdx = 0; pinIdx < hmmPins.GetNumPins(); ++pinIdx )
	{
		PinM hmmPin = hmmPins[pinIdx];
		int hmmPortNum = hmmPin.GetResourceInstance()[SITE_1];
		int rfArrayOffset = RFDIAG.GetNumBricks() == 1 ? 4 : 8;
		int rfArrayIndex = rfArrayOffset + (RFDIAG.GetNumBricks() == 1 ? pinIdx : hmmPortNum - 1);
		utl_IPinML     tempPin =  UTL_GetInternalPinML(hmmPin);
        utl_IPinMLIter iter_ipins = tempPin.Begin();
		RF_PORT chNum = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
		StringS chStr =  chNum == RF_PORT_1 ? "Ch1" : "Ch2";
		GetBrickModuleMonitor(hmmPin, HmmBrick, HmmModule,  IFdetector);

		// allow for skipping non-selected rf ports
		if( SelectedHMMPort!=0 && SelectedHMMPort!=IntS(hmmPortNum)) continue;

		HMM_TRACE(" hmmPin",hmmPin)
		HMM_TRACE(" HmmBrick",HmmBrick)
		HMM_TRACE(" HmmModule",HmmModule)

		 //Set the External Source
		srcLevel = -15.0;
		srcFreq = 10e9;
		IF_TESTER RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq); 
		//TIME.Wait(ExtSourceDelay); // delay is in DigitizeAndMeasurePower()

		// Settings when using SetMeasureUser for Harmonic measurements
		UnsignedS measHarmNum = 2;
		FloatS fundFreq = srcFreq / measHarmNum;
		FloatS dsa (0.0);
		FloatS maxLevel (0.0); 
		FloatM diplexer (200.0e6);
		FloatM filter (200.0e6);

		// Define Setup the digitizer HMM measure ports
		IF_TESTER RF.DefineSetup("SetupHMM", hmmPin, RF_MEASURE_EXTENDED);
		IF_TESTER RF.SelectSetup("SetupHMM");
		IF_TESTER RF.ResolveSetup("SetupHMM");
		if( IS_TESTER && RFDIAG.GetSetupResolved()==false )
			throw TaskIncompleteException( "HMMCkIF SetupHMM is invalid" );

                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
		SetupDigitizer(hmmPin, LOOffset, digType);

		IF_TESTER RF.SetMeasureUser(hmmPin, //hmmPin,
						  RF_REFLECTED,
						  maxLevel,
						  fundFreq,
						  LOOffset,
						  RF_FILTER_LOW_PASS,
						  filter,
						  diplexer,
						  RF_PERFORMANCE_HIGH_LINEARITY,
						  RF_SYNC_MODE_SYNCHRONOUS,
						  measHarmNum
						  );

		FloatS dsaRef = dsa; // TBD needed for now because current SGU only goes down to -20dBm, we need SGU option that give us levels down to -120 dBm
		IF_TESTER RFDIAG.SetHmmIFDSA( HmmBrick, HmmModule, dsaRef, chNum);
		IF_TESTER RFDIAG.SetHmmIFFilter( HmmBrick, HmmModule, RF_HMM_IF_FILTER_50MHz);

		FloatS1D timeData;
		FloatM hmmRefPower = MeasurePower(hmmPin, LOOffset, timeData, digType);

		// Dlog
		testID = HmmBrick*10000;
		GetTaskLimits("HMMCkIF_DSA_ReferencePower", expected, loTol, hiTol, expected, loTol, hiTol);
		if (IS_SIM) hmmRefPower[SITE_1] = expected;
		loLimit = expected + loTol;         
		hiLimit = expected + hiTol;         
		IO.Print(commentString, "DSA %.2f dB Reference Power, HmmModule%i %s ", dsaRef, (UnsignedS)HmmModule, chStr );
		TaskPass &= pDatalogger->DLog( testID, hmmPin, hmmRefPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

		// Sweep the DSA using 4 dB steps taking measurements on every step
		for (dsa = dsaRef; dsa <= 32.0; dsa += 4.0) // TBD dsa = 31.75 needed for now because current SGU only goes down to -20dBm
		{
			if (dsa > 31.75) dsa = 31.75;
			IF_TESTER RFDIAG.SetHmmIFDSA( HmmBrick, HmmModule, dsa, chNum); 
			//TIME.Wait(DSADelay); // delay is in DigitizeAndMeasurePower()

			FloatM hmmPower = MeasurePower(hmmPin, LOOffset, timeData, digType);

			FloatS dsaAtten = hmmRefPower[SITE_1] - hmmPower[SITE_1]; 

			// Dlog
			testID = HmmBrick*20000 + int(dsa);
			GetTaskLimits("HMMCkIF_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
			expected = dsa - dsaRef;
			if (IS_SIM) dsaAtten = expected;
			loLimit = expected + loTol;         
			hiLimit = expected + hiTol;         
			IO.Print(commentString, "DSA %.2f dB, HmmModule%i %s ", dsa, (UnsignedS)HmmModule, chStr );
			TaskPass &= pDatalogger->DLog( testID, hmmPin, dsaAtten, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
		} // for (dsa

	  RF.DeleteSetup("SetupHMM");
	} // for (int pinIdx

	//--------------------------------------------------------------------------------------------------------
	// IF Filters Test.
	//--------------------------------------------------------------------------------------------------------
	struct filterTest
	{
		StringS			nameStr;
		RFHmmIFFilterS	filter;    
		double			LOOffsetArray[3];  // F1, F2, & F4 
		StringS			freqPosStr[3];  // F1, F2, & F4 
		FloatS			startStopStep[3];  // used for plotting frequency response 
	}
	filterTest [] =
	{
		{ "RF_HMM_IF_FILTER_50MHz",		RF_HMM_IF_FILTER_50MHz,		{  45.0e6,     55.0e6,      90.0e6 },   { "InBand",    "Corner",    "OutOfBand" },   {   50.0e6,    200.0e6,       5.0e6 } },
		{ "RF_HMM_IF_FILTER_200MHz",	RF_HMM_IF_FILTER_200MHz,	{ 190.0e6,    210.0e6,     390.0e6 },   { "InBand",    "Corner",    "OutOfBand" },   {  150.0e6,    500.0e6,      20.0e6 } },
		{ "RF_HMM_IF_FILTER_BYPASS",	RF_HMM_IF_FILTER_BYPASS,	{ 200.0e6,    300.0e6,    1000.0e6 },   { "InBand",    "Corner",    "OutOfBand" },   { 700.0e6,   1600.0e6,      50.0e6 } },
	};

	for (int filterIdx = 0; filterIdx < sizeof(filterTest)/sizeof(filterTest[0]); ++filterIdx)
	{
		double startFreq = filterTest[filterIdx].startStopStep[0];
		double stopFreq  = filterTest[filterIdx].startStopStep[1];
		double stepFreq  = filterTest[filterIdx].startStopStep[2];
		int numFreqs = (
						EnableFilterPlots
						? ((stopFreq - startFreq + stepFreq) / stepFreq)
						: (sizeof(filterTest[filterIdx].LOOffsetArray) / sizeof(filterTest[filterIdx].LOOffsetArray[0]))
						);
		FloatS1D LOOffsetS1D (numFreqs);
		if (EnableFilterPlots)
		{
			int stepIdx = 0;
			for (double freq = startFreq; freq < stopFreq; freq += stepFreq)
			{
				LOOffsetS1D[stepIdx++] = freq;
			}
		}
		else
		{
			LOOffsetS1D = filterTest[filterIdx].LOOffsetArray;
		}

		int plotArrayWidth = hmmPins.GetNumPins() + 3;	// 0=Xaxis, 1..4 or 1..8=Ports, 5 or 9=LoLimit, 6 or 11=HiLimits
		int plotArrayLength = numFreqs;
		double plotArrayEmptyVal = 0.0;
		FloatS2D plotArray (plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
		plotArray[0] = LOOffsetS1D;
		StringS1D seriesSuffixArray (hmmPins.GetNumPins() + 1); // index = 0 is not used

		for (int pinIdx = 0; pinIdx < hmmPins.GetNumPins(); ++pinIdx )
		{
			PinM hmmPin = hmmPins[pinIdx];
			int hmmPortNum = hmmPin.GetResourceInstance()[SITE_1];
			int rfArrayOffset = RFDIAG.GetNumBricks() == 1 ? 4 : 8;
			int rfArrayIndex = rfArrayOffset + (RFDIAG.GetNumBricks() == 1 ? pinIdx : hmmPortNum - 1);
			utl_IPinML     tempPin =  UTL_GetInternalPinML(hmmPin);
        	utl_IPinMLIter iter_ipins = tempPin.Begin();
			RF_PORT chNum = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
			StringS chStr =  chNum == RF_PORT_1 ? "Ch1" : "Ch2";
			GetBrickModuleMonitor(hmmPin, HmmBrick, HmmModule,  IFdetector);
			seriesSuffixArray[pinIdx+1] = hmmPin.GetName(); // index = 0 is not used

			// allow for skipping non-selected rf ports
			if( SelectedHMMPort!=0 && SelectedHMMPort!=IntS(hmmPortNum)) continue;

			//Set the External Source
			srcLevel = -15.0;
			srcFreq = 10e9;
			IF_TESTER RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq); 
			//TIME.Wait(ExtSourceDelay); // delay is in DigitizeAndMeasurePower()

			// Settings when using SetMeasureUser for Harmonic measurements
			UnsignedS measHarmNum = 2;
			FloatS fundFreq = srcFreq / measHarmNum;
			FloatS maxLevel (0.0); 
			FloatM diplexer (200.0e6);
			FloatM filter (200.0e6);

			// Define Setup the digitizer HMM measure ports
			IF_TESTER RF.DefineSetup("SetupHMM", hmmPin, RF_MEASURE_EXTENDED);
			IF_TESTER RF.SelectSetup("SetupHMM");
			IF_TESTER RF.ResolveSetup("SetupHMM");
			if( IS_TESTER && RFDIAG.GetSetupResolved()==false )
				throw TaskIncompleteException( "HMMCkIF SetupHMM is invalid" );

			FloatM refPower (0.0);
			for (int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
			{
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
				SetupDigitizer(hmmPin, LOOffsetS1D[freqIdx], digType);

				IF_TESTER RF.SetMeasureUser(hmmPin, //hmmPin,
								  RF_REFLECTED,
								  maxLevel,
								  fundFreq,
								  LOOffsetS1D[freqIdx], //filterTest[filterIdx].LOOffsetArray[freqIdx],
								  RF_FILTER_LOW_PASS,
								  filter,
								  diplexer,
								  RF_PERFORMANCE_HIGH_LINEARITY,
								  RF_SYNC_MODE_SYNCHRONOUS,
								  measHarmNum
								  );

				FloatS dsa = 0.0; // needed because current SGU only goes down to -20dBm, we need SGU option that give us levels down to -120 dBm
				IF_TESTER RFDIAG.SetHmmIFDSA( HmmBrick, HmmModule, dsa, chNum); 
				IF_TESTER RFDIAG.SetHmmIFFilter( HmmBrick, HmmModule, filterTest[filterIdx].filter);

				FloatS1D timeData;
				FloatM power = MeasurePower(hmmPin, LOOffsetS1D[freqIdx], timeData, digType);
				
				if(LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[0])
					refPower = power; // set reference power to power measured by in band frequency

				// Dlog
				testID = HmmBrick*30000 + (filterIdx+1)*1000 + (freqIdx+1)*100;
				if (EnableFilterPlots)
				{
					expected = srcLevel;
					loLimit = -100.0;         
					hiLimit = +100.0;         
					plotArray[pinIdx+1][freqIdx] = power[SITE_1];
					plotArray[plotArrayWidth-2][freqIdx] = loLimit;
					plotArray[plotArrayWidth-1][freqIdx] = hiLimit;
					IO.Print(commentString, "%s, F%i=%iMHz, HmmModule%i %s ", filterTest[filterIdx].nameStr, (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), (UnsignedS)HmmModule, chStr );
					TaskPass &= pDatalogger->DLog( testID, hmmPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );
				}
				else
				{
					GetTaskLimits("HMMCkIF_"+filterTest[filterIdx].nameStr+StringS("_")+filterTest[filterIdx].freqPosStr[freqIdx], expected, loTol, hiTol, expected, loTol, hiTol);
					loLimit = expected + loTol;         
					hiLimit = expected + hiTol;
					DLOG_UNIT_ENUM dlogUnit = freqIdx==0 ? DLOG_UNIT_DBM : DLOG_UNIT_DB; // corner and out of band frequencies measured in dB        
					if (freqIdx==0)
					{
						IO.Print(commentString, "Power PassBand F%i=%iMHz, %s, HmmModule%i %s ", (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), filterTest[filterIdx].nameStr, (UnsignedS)HmmModule, chStr );
					}
					else
					{
						power = refPower - power; // subtract power measured for corner and out of band frequencies from reference power measured in pass band
						IO.Print(commentString, "Attenuation F%i=%iMHz, %s, HmmModule%i %s ", (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), filterTest[filterIdx].nameStr, (UnsignedS)HmmModule, chStr );
					}
					if (IS_SIM) power[SITE_1] = expected;
					TaskPass &= pDatalogger->DLog( testID, hmmPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, dlogUnit, commentString, numDigits );
				}

			} // for (int freqIdx

			RF.DeleteSetup("SetupHMM");
		} // for (int pinIdx

		if (EnableFilterPlots)
		{
			PlotFloatS2DArray( plotArray, plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
							   StringS("HMMCkIF_FilterPlot_") + filterTest[filterIdx].nameStr,	// plotFileName,
							   filterTest[filterIdx].nameStr,									// plotTitle,
							   StringS("IF LOOffset Frequency (Hz)"),							// XLabel,
							   StringS("Level (dBm)"),											// YLabel,
							   TesterNameStr + StringS(" (dBm vs Hz)"),                    		// Series Description
							   StringS(""),                                                  	// SeriesPrefix,
							   true,                                                    		// ShowGrid, 
							   0,                                                    			// LinesPointsStyle 
							   seriesSuffixArray,                                               // SeriesSuffixArray,
							   true,                                                    		// enablePlot, 
							   false                                                    		// enableLabelNumbers,
							  ); 
		}

	} // for (int filterIdx

	HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkIF::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    // Undo your hardware here. 
    if( is_reset )
    {
    }
    else
    {
    }

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMCkIF::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}


FloatS HMMCkIF::MeasurePower(PinM pin, FloatS LOOffset, FloatS1D& timeData, const std::string &digType)
{
	FloatM1D 	timeDataM1D;
	FloatM1D 	freqDataM1D;
	FloatM1D 	simTimeData;
	FloatM1D 	simFreqData;
	double 		sampleRate(348e6);
	int		numSamples(4096);

	if (LOOffset > 1.11e6 )
	{
		if (digType.compare("DIGHB") == 0)
		{
			sampleRate = 384e6;
			numSamples = 46080;
		}
		else // WDSP
		{
			sampleRate = 2304e6;
			numSamples = 46080;
		}
	}
	else // LO offset <= 1.11e6
	{
		sampleRate =4.096e6;
		numSamples = 4096;
	}

	int sampleBin =  CalculateBin(numSamples, sampleRate, LOOffset);	           
    IF_TESTER RF.Prepare();
	IF_TESTER TIME.Wait(DigitizerDelay);

    IF_TESTER RF.StartMeasure(pin);

	simTimeData = MATH.SineFrequency((FloatS)sampleRate, numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
	IF_TESTER RF.ReadTimeDomain(pin, RF_DATA_RAW, timeDataM1D, simTimeData);
    IF_SIM timeDataM1D = simTimeData;

	simFreqData = MATH.PowerFFT(timeDataM1D);
	timeData = timeDataM1D[SITE_1];
	IF_TESTER RF.ReadFrequencyDomain(pin, RF_LOG_DBM, RF_DATA_RAW, freqDataM1D, simFreqData);
    IF_SIM freqDataM1D = simFreqData;

    return freqDataM1D[SITE_1][sampleBin]; 

}

void HMMCkIF::SetupDigitizer(PinM pin, FloatS LOOffset, const std::string &digType)
{
	double 		sampleRate(0);
	int 		numSamples(46080);
	int numAverages(0);

        if (LOOffset > 1.11e6 )
        {
            if (digType.compare("DIGHB") == 0)
            {
                sampleRate = 384e6;
                numSamples = 46080;
                numAverages = 100;
            }
            else // WDSP
            {
                sampleRate = 2304e6;
                numSamples = 46080;
                numAverages = 16;

            }
        }
	else // LO offset <= 1.11e6
	{
            sampleRate =4.096e6;
            numSamples = 4096;
            numAverages = 100;
	}

    IF_TESTER RF.SetDigitizer(pin, sampleRate, numSamples, 1e9, RF_HIGH_PRECISION, numAverages, RF_AVERAGE_UTP, 1, true);
}


UDSTASK_CLASS(HMMCkIF)
