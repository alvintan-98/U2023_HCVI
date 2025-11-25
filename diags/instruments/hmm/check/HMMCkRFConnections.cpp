/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////
//
// Module: HMMCkRFConnections.cpp
//
// Purpose: Checks the RF connections to each of the HMM modules.
//
// History:
//   20140905 - Created
//
///////////////////////////////////////////////////////////////////////////////////

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]
#include "vector"
#include "iomanip"
#include "fstream"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace DCV;
using namespace LTXC::Xseries;

// This method is where parameters are initialized.
void HMMCkRFConnections::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

	AddCharParameter("SelectedRFPort", "0=All RF Ports, Selectable RF Ports 9 thru 16.", IntS(0));
	AddCharParameter("EnableFrequencyDomainPlots",    "TRUE=Enable Plotting.", BoolS(false));
	AddCharParameter("EnableFrequencyResponsePlots",    "TRUE=Enable Plotting.", BoolS(false));

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkRFConnections::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here
	// 
	// SelectedRFPort
	SelectedRFPort = 0;
	if( !GetCharParameter ("SelectedRFPort", SelectedRFPort)) cout<<"Internal Error: Characaterization Parameter SelectedRFPort not found" << endl;
	if( UseOpToolOpVars ) 
	{
		OpVarName = "RF_CONNECTIONS_SELECTED_RF_PORT"; SelectedRFPort = GetInt_OpVar( OpVarName ); 
	}
	if( SelectedRFPort<9 || SelectedRFPort>16 ) SelectedRFPort = 0;
	if( DCVTrace || SelectedRFPort != 0 )	cout << "SelectedRFPort = " << SelectedRFPort <<  endl;

	// Enable Frequency Domain Plots
	EnableFrequencyDomainPlots = false;
	if( !GetCharParameter("EnableFrequencyDomainPlots", EnableFrequencyDomainPlots) ) cout << "Internal Error: Characaterization Parameter EnableFrequencyDomainPlots not found, defaulting to " << EnableFrequencyDomainPlots << endl;
	if( UseOpToolOpVars )
	{
		OpVarName = "RF_CONNECTIONS_ENABLE_FREQ_DOMAIN_PLOTS"; EnableFrequencyDomainPlots = GetBoolOpVar(OpVarName);
	} 
	if( DCVTrace || EnableFrequencyDomainPlots != false ) cout << "EnableFrequencyDomainPlots = " << EnableFrequencyDomainPlots <<  endl;

	// Enable Frequency Response Plots
	EnableFrequencyResponsePlots = false;
	if( !GetCharParameter("EnableFrequencyResponsePlots", EnableFrequencyResponsePlots) ) cout << "Internal Error: Characaterization Parameter EnableFrequencyResponsePlots not found, defaulting to " << EnableFrequencyResponsePlots << endl;
	if( UseOpToolOpVars )
	{
		OpVarName = "RF_CONNECTIONS_ENABLE_FREQ_RESPONSE_PLOTS"; EnableFrequencyResponsePlots = GetBoolOpVar(OpVarName);
	} 
	if( DCVTrace || EnableFrequencyResponsePlots != false ) cout << "EnableFrequencyResponsePlots = " << EnableFrequencyResponsePlots <<  endl;

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkRFConnections::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkRFConnections" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here







	int HmmBrick;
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
	FloatS	resBand(1e3); // 1KHz
	FloatS	sampleRate(4.096e6);
	IntS 	numSamples(4096);
	IntS 	bin(1101);
	FloatS	LOOffset(1.101e6);
	FloatS1D timeData;
	FloatM1D timeDataM1D;
	FloatM1D simTimeData;


	if( CalLbStatus!=RF_AUTOCAL_OK && IS_TESTER)
		throw TaskIncompleteException( "HMMCkRFConnections Cal Loadboard Not Open", __FILE__, __LINE__ );

	HMM_TRACE("hmmPins", hmmPins)

	// Setup frequency response plot arrays
	FloatS startFreq = EnableFrequencyResponsePlots ? 8e9 : 11e9;//10e9;
	FloatS stopFreq = EnableFrequencyResponsePlots ? 18e9 : 11e9;//10e9;
	FloatS stepFreq = EnableFrequencyResponsePlots ? 100e6 : 2e9;
	IntS numFreqs = (int)((stopFreq - startFreq) / stepFreq) + 1;
	FloatS1D FrequenciesS1D (numFreqs, startFreq) ;
	int stepIdx = 0;
	for (FloatS freq = startFreq; freq <= stopFreq; freq += stepFreq)
	{
		FrequenciesS1D [stepIdx++] = freq;
	}

	int plotArrayWidth = hmmPins.GetNumPins() + 3;	// 0=Xaxis, 1..4 or 1..8=Ports, 5 or 9=LoLimit, 6 or 11=HiLimits
	int plotArrayLength = numFreqs;
	double plotArrayEmptyVal = 0.0;
	FloatS2D plotArray (plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
	plotArray[0] = FrequenciesS1D ;
	StringS1D seriesSuffixArray (hmmPins.GetNumPins() + 1); // index = 0 is not used

//	for (int pinIdx = hmmPins.GetNumPins() - 1; pinIdx >=0; --pinIdx )
	for (int pinIdx = 0; pinIdx < hmmPins.GetNumPins(); ++pinIdx )
	{
		RF_BRICK HmmBrick;
		RF_MODULE HmmModule;
		RF_HMM_MONITOR LOdetector; // RF_HMM_RF_VOUT_CH2 : RF_HMM_RF_VOUT_CH1;
		PinM hmmPin = hmmPins[pinIdx];
		int hmmPortNum = hmmPin.GetResourceInstance()[SITE_1];
		int rfArrayOffset = RFDIAG.GetNumBricks() == 1 ? 4 : 8;
		int rfArrayIndex = rfArrayOffset + (RFDIAG.GetNumBricks() == 1 ? pinIdx : hmmPortNum - 1);
		int rfPortNum = hmmPin.GetResourceInstance()[SITE_1];
		utl_IPinML     tempPin =  UTL_GetInternalPinML(hmmPin);
        utl_IPinMLIter iter_ipins = tempPin.Begin();
		RF_PORT chNum = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
		StringS chStr =  chNum == RF_PORT_1 ? "Ch1" : "Ch2";
		GetBrickModuleMonitor(hmmPin, HmmBrick, HmmModule,  LOdetector);
		seriesSuffixArray[pinIdx+1] = hmmPin.GetName(); // index = 0 is not used
		
		// allow for skipping non-selected rf ports
		if( SelectedRFPort!=0 && SelectedRFPort!=IntS(rfPortNum)) continue;

		// Set RF Hardware to a known default condition
		//HMM_TRACE_STR("RF.Initialize(RF_INITIALIZE_PARTIAL);")
		//RF.Initialize(RF_INITIALIZE_PARTIAL);
		//if(IS_TESTER) TIME.Wait(FilterDelay);

		//--------------------------------------------------------------------------------------------------------
		// Source an 8GHz signal and measure with DragonRF support port to validate connectivity.
		//--------------------------------------------------------------------------------------------------------
		srcLevel = 10.0;
		srcFreq = 8e9;
		HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq);")
		HMM_TRACE("  srcLevel", srcLevel)
		HMM_TRACE("  srcFreq", srcFreq)
		IF_TESTER RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq); 
		//TIME.Wait(ExtSourceDelay); // moved delay after prepare()

		// Settings when using SetMeasureHarmonic
		FloatS maxLevel (-20.0); 
		FloatS fundFreq (8e9);
		UnsignedS measHarmNum = 1;
		UnsignedS avgNum = 16;

		// Define Setup the digitizer RF measure ports
		IF_TESTER RF.DefineSetup("SetupRF", hmmPin, RF_MEASURE);
		IF_TESTER RF.SelectSetup("SetupRF");
		IF_TESTER RF.ResolveSetup("SetupRF");

		if( IS_TESTER && RFDIAG.GetSetupResolved()==false )
			throw TaskIncompleteException( "HMMCkRFConnections SetupRF is invalid" );

		HMM_TRACE_STR("RF.SetMeasure( hmmPin, RF_REFLECTED, maxLevel, fundFreq, resBand, avgNum);")
		HMM_TRACE_STR("  RF_REFLECTED")
		HMM_TRACE("  maxLevel", maxLevel)
		HMM_TRACE("  fundFreq", fundFreq)
		HMM_TRACE("  resBand", resBand)
		HMM_TRACE("  avgNum", avgNum)

		//RF.SetMeasureHarmonic( hmmPin, maxLevel, fundFreq, measHarmNum, resBand, avgNum);
		IF_TESTER RF.SetMeasure( hmmPin, RF_REFLECTED, maxLevel, fundFreq, resBand, avgNum);
		IF_TESTER RF.Prepare();
		IF_TESTER TIME.Wait(ExtSourceDelay);

		IF_TESTER RF.StartMeasure(hmmPin);

		FloatM rfPower;
		FloatM simData = maxLevel; 
		IF_TESTER RF.ReadPower( hmmPin, rfPower, simData);
        IF_SIM  rfPower = simData;

		simTimeData = MATH.SineFrequency(sampleRate, numSamples, 0.5, LOOffset, 0.0, false);
		IF_TESTER RF.ReadTimeDomain(hmmPin, RF_DATA_RAW, timeDataM1D, simTimeData);
        IF_SIM timeDataM1D = simTimeData;
		timeData = timeDataM1D[SITE_1];

		if( false )
			for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick )
				IF_TESTER RFDIAG.Dump(brick);

		// Dlog
		testID = HmmBrick*20000;
		GetTaskLimits("HMMCkRFConnections_RFPort", expected, loTol, hiTol, expected, loTol, hiTol);
		if (IS_SIM) rfPower[SITE_1] = expected;
		loLimit = expected + loTol;         
		hiLimit = expected + hiTol;
		if (rfPower[SITE_1] > (expected + 10*loTol))
		{
			IO.Print(commentString, "DragonRF Connection, Gen %.1fdBm %.2fGHz, Msr Fund %.2fGHz, HmmModule%i %s ", srcLevel, srcFreq/1e9, fundFreq/1e9, (UnsignedS)HmmModule, chStr );
		}
		else
		{
			IO.Print(commentString, "*** CHECK CABLE CONNECTION to DragonRF, Gen %.1fdBm %.2fGHz, Msr Fund %.2fGHz, HmmModule%i %s ", srcLevel, srcFreq/1e9, fundFreq/1e9, (UnsignedS)HmmModule, chStr );
		}
		TaskPass &= pDatalogger->DLog( testID, hmmPin, rfPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

		// Plot
		if (EnableFrequencyDomainPlots)
		{
			StringS plotTitle;
			IO.Print(plotTitle, "HMMCkRFConnections, %s, srcLevel=%.0fdBm, srcFreq=%.0fGHz, fundFreq=%.0fGHz", hmmPin.GetName(), srcLevel, srcFreq/1e9, fundFreq/1e9);
			//PlotTimeDomain(
			//   timeData,             		// the FloatS1D inArray
			//   "HMMCkRFConnections_RFPort_TimeDomain", // plotFileName,
			//   plotTitle,                   // plotTitle,
			//   sampleRate                   // sampleRate,
			//   );
			PlotFrequencyDomain(
			   timeData,             		// the FloatS1D inArray
			   "HMMCkRFConnections_RFPort_FrequencyDomain", // plotFileName,
			   plotTitle,                   // plotTitle,
			   sampleRate                   // sampleRate,
			   );
		}

		//--------------------------------------------------------------------------------------------------------
		// Source a 16GHz signal and measure with HMM to validate connectivity.
		//--------------------------------------------------------------------------------------------------------
		for (int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
		{
			srcLevel = -15.0;
			FloatS loLevel1 = -20.0;
			FloatS loLevel2 = +12.0;
			srcFreq = FrequenciesS1D[freqIdx]; //10e9;
			IF_TESTER RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq); 
			//TIME.Wait(ExtSourceDelay); // moved delay after prepare()

			// Define Setup the digitizer HMM measure ports
			IF_TESTER RF.DefineSetup("SetupHMM", hmmPin, RF_MEASURE_EXTENDED);
			IF_TESTER RF.SelectSetup("SetupHMM");
			IF_TESTER RF.ResolveSetup("SetupHMM");
			if( IS_TESTER && RFDIAG.GetSetupResolved()==false )
				throw TaskIncompleteException( "HMMCkRFConnections SetupHMM is invalid" );

			// Settings when using SetMeasureHarmonic
			maxLevel = 10;
			measHarmNum = 5;
			fundFreq = srcFreq / measHarmNum;

			HMM_TRACE_STR("RF.SetMeasureHarmonic( hmmPin, maxLevel, fundFreq, measHarmNum, resBand, avgNum);")
			HMM_TRACE("  maxLevel", maxLevel)
			HMM_TRACE("  fundFreq", fundFreq)
			HMM_TRACE("  measHarmNum", measHarmNum)
			HMM_TRACE("  resBand", resBand)
			HMM_TRACE("  avgNum", avgNum)

			IF_TESTER RF.SetMeasureHarmonic( hmmPin, maxLevel, fundFreq, measHarmNum, resBand, avgNum);
			FloatS dsa = 0.0; // needed because current SGU only goes down to -20dBm, we need SGU option that give us levels down to -120 dBm
			IF_TESTER RFDIAG.SetHmmIFDSA( HmmBrick, HmmModule, dsa); 
			IF_TESTER RFDIAG.SetHmmIFFilter( HmmBrick, HmmModule, RF_HMM_IF_FILTER_50MHz);
			//TIME.Wait(ExtSourceDelay); // moved delay after prepare()
			 
			//--------------------------------------------------------------------------------------------------------
			// Read the LO power detector to see that IF signal is within expected levels.
			//--------------------------------------------------------------------------------------------------------
			HMM_TRACE_STR("RFDIAG.ReadHmmMonitor( HmmBrick, HmmModule, LOdetector);")
			HMM_TRACE("  HmmBrick", HmmBrick)
			HMM_TRACE("  HmmModule", HmmModule)
			HMM_TRACE("  LOdetector", LOdetector)

			FloatS1D lfVals(2);
			lfVals[0] = fundFreq/2;
			lfVals[1] = loLevel1; // loLevel of -20
			IF_TESTER RF.Prepare();
			IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, lfVals);
			IF_TESTER TIME.Wait(ExtSourceDelay);
			IF_TESTER RF.StartMeasure(hmmPin);

			FloatS detV = RFDIAG.ReadHmmMonitor( HmmBrick, HmmModule, LOdetector);

			lfVals[1] = loLevel2; // loLevel of +12
			IF_TESTER RF.Prepare();
			IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, lfVals);
			IF_TESTER TIME.Wait(ExtSourceDelay);
			IF_TESTER RF.StartMeasure(hmmPin);

			FloatS detV2 = RFDIAG.ReadHmmMonitor( HmmBrick, HmmModule, LOdetector);

			IF_TESTER RF.SetMeasureHarmonic( hmmPin, maxLevel, fundFreq, measHarmNum, resBand, avgNum);

			// Dlog
			testID = HmmBrick*10000;
			std::string monitorTaskName("HMMCkRFConnections_LO_Detector");
			GetTaskLimits(monitorTaskName.c_str(), expected, loTol, hiTol, expected, loTol, hiTol);
			if (IS_SIM) detV = expected;
			// Need to open up tolerance because Lo detector voltage varies more when sweeping frequencies
			if (EnableFrequencyDomainPlots)
			{
				loTol *= 4.0;
				hiTol *= 4.0;
			}
			loLimit = expected + loTol;         
			hiLimit = expected + hiTol;
			if (detV < (expected + 4*hiTol))
			{
				IO.Print(commentString, "HMM LO Detector, HmmModule%i %s, LO Level %.0fdBm reference measurement ", (UnsignedS)HmmModule, chStr, loLevel1 );
			}
			else
			{
				IO.Print(commentString, "*** CHECK LO GENERATOR CABLE CONNECTION to HMM LO Detector, HmmModule%i %s ", (UnsignedS)HmmModule, chStr );
			}
			TaskPass &= pDatalogger->DLog( testID+10, hmmPin, detV, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

			std::string monitorDiffTaskName("HMMCkRFConnections_LO_Detector_Diff");
			GetTaskLimits(monitorDiffTaskName.c_str(), expected, loTol, hiTol, expected, loTol, hiTol);
			FloatS detVDiff = detV - detV2;
			loLimit = expected + loTol;         
			hiLimit = expected + hiTol;
			if (detVDiff < (expected + 4*hiTol))
			{
				IO.Print(commentString, "HMM LO Detector, HmmModule%i %s, LO Level %.0fdBm difference measurement ", (UnsignedS)HmmModule, chStr, loLevel2 ); // (Measurement at -20) - (measurement at +12)
			}
			else
			{
				IO.Print(commentString, "*** CHECK LO GENERATOR CABLE CONNECTION to HMM LO Detector, HmmModule%i %s ", (UnsignedS)HmmModule, chStr );
			}
			TaskPass &= pDatalogger->DLog( testID+20, hmmPin, detVDiff, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

			//--------------------------------------------------------------------------------------------------------
			// Measure IF signal with digitiizer
			//--------------------------------------------------------------------------------------------------------

			srcLevel = -15;
			IF_TESTER RF.SetAutoCalLoadBoardExternalSource (srcLevel, srcFreq); 
			IF_TESTER RF.Prepare();
			TIME.Wait(ExtSourceDelay);

			IF_TESTER RF.StartMeasure(hmmPin);
			FloatM hmmPower;

			IF_TESTER RF.ReadPower( hmmPin, hmmPower, simData); 

			IF_TESTER RF.ReadTimeDomain(hmmPin, RF_DATA_RAW, timeDataM1D, simTimeData);
			timeData = timeDataM1D[SITE_1];

			// Dlog
			testID = HmmBrick*30000;
			if (EnableFrequencyResponsePlots)
			{
				expected = srcLevel;
				loLimit = -60.0;         
				hiLimit = +10.0;         
				plotArray[pinIdx+1][freqIdx] = hmmPower[SITE_1];
				plotArray[plotArrayWidth-2][freqIdx] = loLimit;
				plotArray[plotArrayWidth-1][freqIdx] = hiLimit;
			}
			else
			{
				GetTaskLimits("HMMCkRFConnections_HMMPort", expected, loTol, hiTol, expected, loTol, hiTol);
				if (IS_SIM) hmmPower[SITE_1] = expected;
				loLimit = expected + loTol;         
				hiLimit = expected + hiTol;         
			}
			if (hmmPower[SITE_1] > -90.0)
			{
				IO.Print(commentString, "HMM Digitzer Connection, Gen %.1fdBm %.2fGHz, Msr %uth Harm of Fund %.2fGHz, HmmModule%i %s ", srcLevel, srcFreq/1e9, measHarmNum, fundFreq/1e9, (UnsignedS)HmmModule, chStr );
			}
			else
			{
				IO.Print(commentString, "*** CHECK HMM CABLE to Digitzer Connection, Gen %.1fdBm %.2fGHz, Msr %uth Harm of Fund %.2fGHz, HmmModule%i %s ", srcLevel, srcFreq/1e9, measHarmNum, fundFreq/1e9, (UnsignedS)HmmModule, chStr );
			}
			TaskPass &= pDatalogger->DLog( testID, hmmPin, hmmPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

			// Plot
			if (EnableFrequencyDomainPlots)
			{
				StringS plotTitle;
				IO.Print(plotTitle, "HMMCkRFConnections, %s, srcLevel=%.0fdBm, srcFreq=%.0fGHz, fundFreq=%.0fGHz, measHarmNum=%u", hmmPin.GetName(), srcLevel, srcFreq/1e9, fundFreq/1e9, measHarmNum);
				//PlotTimeDomain(
				//   timeData,             		// the FloatS1D inArray
				//   "HMMCkRFConnections_HMMPort_TimeDomain", // plotFileName,
				//   plotTitle,                   // plotTitle,
				//   sampleRate                   // sampleRate,
				//   );
				PlotFrequencyDomain(
				   timeData,             		// the FloatS1D inArray
				   "HMMCkRFConnections_HMMPort_FrequencyDomain", // plotFileName,
				   plotTitle,                   // plotTitle,
				   sampleRate                   // sampleRate,
				   );
			}
			RF.DeleteSetup("SetupHMM");
		} // for (int freqIdx

		RF.DeleteSetup("SetupRF");
	} // for (int pinIdx

	if (EnableFrequencyResponsePlots)
	{
		PlotFloatS2DArray( plotArray, plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
						   StringS("HMMCkRFConn_RFFreqResponse"),           // plotFileName,
						   StringS("RF Frequency Response"),                // plotTitle,
						   StringS("RF Frequency (Hz)"),                    // XLabel,
						   StringS("Level (dBm)"),                          // YLabel,
						   TesterNameStr + StringS(" (dBm vs Hz)"),          // Series Description
						   StringS(""),                                     // SeriesPrefix,
						   true,                                            // ShowGrid, 
						   0,                                               // LinesPointsStyle 
						   seriesSuffixArray,                               // SeriesSuffixArray,
						   true,                                            // enablePlot, 
						   false                                            // enableLabelNumbers,
						  ); 
	}

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkRFConnections::TaskCleanup(bool is_reset) 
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
void HMMCkRFConnections::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}


void HMMCkRFConnections::PlotFrequencyDomain(
                                            FloatS1D& inArray,                  // the FloatS1D inArray
                                            const StringS& plotFileName,        // plotFileName,
                                            const StringS& title,               // plotTitle,
											const FloatS& sampleRate            // sampleRate,
                                            )
{

	IntS mySeries = 0;
	GNUPlotSV  plotSV(plotFileName, title);
	plotSV.SetPersist(true);    
	plotSV.PlotdBm(mySeries, inArray, sampleRate, title);
	plotSV.Close();

}// PlotFrequencyDomain()


UDSTASK_CLASS(HMMCkRFConnections)

