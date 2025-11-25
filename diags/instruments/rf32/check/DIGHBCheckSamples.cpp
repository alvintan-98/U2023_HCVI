/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckSamples.cpp
//
// Purpose: Checks the ADCs sample rates on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column

using namespace DCV;



void DIGHBCheckSamples::InitParams() // Used to initialize Task data
{
	if (!RFDIAG.IsHummingbird())
		return;

	// characterization parameters added here.
	if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

	// characterization parameters added here.
	AddCharParameter( "SelectedDigOption", "0=All DigOptions, Num = DigOption 1-6.", IntS(0));
	AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
}

void DIGHBCheckSamples::TaskSetup() // Hardware setup
{
	if (!RFDIAG.IsHummingbird())
		return;

	// Hardware setup should be done here.
	if (DCVTrace)
		cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void DIGHBCheckSamples::DCVTaskExecute() // Used to execute a Task
{
	// Basic task attributes
	if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle("DIGHBCheckSamples");

	if (!RFDIAG.IsHummingbird())
		return;


	double          power;
	double          refPower;
	FloatS          expected;
	FloatS          loTol;
	FloatS          hiTol;
	int             testID;
	StringS         digInfoString;
	FloatS          frequency = 1e9;    // source frequency
	FloatS          level = -10.0;      // source level in dBm MSB mux input
	StringS         commentString = "";
	int             numDigits = 3;
	PinM            rfPin;
	PinML           rfPinML;
	RFGeneratorM1D  GeneratorID;

	double LOOffset = 1.11e6; //1.101e6;
	double sampleRates[] = { 
		125e6,
		250e6,
		251e6,
		399e6,
		400e6
	}; // TBD add 400e6 for ADCHS in step 3

	// Get Characterization Parameters
	GetCharParameters();

	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
	TestedDigChanSet.clear();

	for (int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
	{
		if (brickNum == 1)
			rfPinML = GetGabPin(1) + GetGabPin(3) + GetGabPin(5) + GetGabPin(7);
		else // brickNum == 2
			rfPinML = GetGabPin(2) + GetGabPin(4) + GetGabPin(6) + GetGabPin(8);

		// Check validity pin group
		if (rfPinML.ValidGroup() == false)
			throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

		// Loop through the digitizer options
		for (IntS digitizerOption = 1; digitizerOption <= 6; ++digitizerOption)
		{
			// allow for skipping non-selected digitizer option
			if( SelectedDigOption!=0 && (SelectedDigOption!=digitizerOption)) continue;

			if (TaskTrace) cout << "digitizerOption = " << digitizerOption << endl;
			IntS numPins = rfPinML.GetNumPins();
			if (TaskTrace) cout << "rfPinML = " << rfPinML << ", Number of Pins = " << numPins << endl;

			for (int portModuleNum = 1; portModuleNum <= 4; ++portModuleNum)
			{
				testID = brickNum * 10000 + portModuleNum * 1000 + digitizerOption * 100;

				rfPin = rfPinML[portModuleNum - 1];
				StringS rfPinS = rfPin.GetName();
				//cout << "\t\trfPinML name = " << rfPinS << endl;

				if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
				RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW, RF_DEFAULT_MODE);
				RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digitizerOption);
				RFDIAG.ResolveSetup("MySetup");
				if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

				if (RFDIAG.GetSetupResolved())
				{
					GeneratorID = RFDIAG.GetGeneratorID(rfPin);
					if (TaskTrace) cout << "GeneratorID = " << GeneratorID << endl;

					if (GetDigitizerInfoString(rfPin, digInfoString))
					{
						//if (!IsDigChanTested(digInfoString))
						{
							PinML digpins = RFDIAG.GetDIGPins(rfPin);
							if (TaskTrace) cout << "\tdigpins = " << digpins << endl;

							DSP.Initialize(RFDIAG.GetDIGPins(rfPin));
							TIME.Wait(DigitizerDelay);

							// setup the RF source and measure
							if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
							RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, level, frequency);
							RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_INC_6DB_THRU_THRU, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
							if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
							if (!using_sim) TIME.Wait(SourceDelay);

							// digitize and measure with range of sample rates
							for (int sampleRateIndex = 0; sampleRateIndex < sizeof(sampleRates)/sizeof(double); ++sampleRateIndex )
							{
								FloatS1D timeData;
								DigitizeAndMeasurePower(rfPin, digitizerOption, sampleRates[sampleRateIndex], LOOffset, refPower, timeData);

								if (RFDumpTrace) RFDIAG.Dump(brickNum);

								// Plot
								if (EnablePlot)
								{
									StringS plotTitle;
									IO.Print(plotTitle, " %s, Sample rate = %.0f MHz", digInfoString, (FloatS)sampleRates[sampleRateIndex]/1e6);
									PlotFrequencyDomain(
													   timeData,                   	// the FloatS1D inArray
													   "SampleRateMag",       		// plotFileName,
													   plotTitle,    				// plotTitle,
													   sampleRates[sampleRateIndex]	// sampleRate,
													   );
								}

								// Datalog
								GetTaskLimits("PortPower", expected, loTol, hiTol, expected, loTol, hiTol);
								IO.Print(commentString, "sampleRate = %.0f MHz, %s, digOption%i, Brick%i, Gen%u, %.1f dBm, %.1f GHz", (FloatS)sampleRates[sampleRateIndex]/1e6, digInfoString, digitizerOption, (UnsignedS)brickNum, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
								TaskPass &= pDatalogger->DLog(testID++, rfPin, refPower, expected, expected + loTol, expected + hiTol, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
							}

							// Set source to a low level
							RF.SetSource(rfPin, -100.0, frequency);
							if (!using_sim) TIME.Wait(SourceDelay);
						} // if (!IsDigChanTested
					}
					else
					{
						IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
						pDatalogger->DLogFailMessage((int)slotNum, 0, 0, digInfoString, "");
						pDatalogger->DLogTestMessage(0, "\t\t\t*** Please check configuration file.\n");
					} // if( GetDigitizerInfoString(rfPin, digInfoString)
				} // if RFDIAG.GetSetupResolved()

				// sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
				RFDIAG.ResetPort(brickNum, portModuleNum);
				if (!using_sim) TIME.Wait(DigitizerDelay);
			} // for PortModule
		} // for digitizerOption

		if (!using_sim) RF.Initialize(RF_INITIALIZE_PARTIAL);
		if (!using_sim) TIME.Wait(3e-3);
	} // for brickNum

}


void DIGHBCheckSamples::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
	if (!RFDIAG.IsHummingbird())
		return;

	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

	RF.Initialize(RF_INITIALIZE_PARTIAL);
	if (!using_sim) TIME.Wait(3e-3);

}

void DIGHBCheckSamples::UpdateCharParams() // Used to update Char parameters
{
	if (!RFDIAG.IsHummingbird())
		return;

	// This function is called when the characterization parameters are modified and
	// should be used to validate the input values for the characterization parameters.
	if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

	// Get Characterization Parameters
	GetCharParameters();
}

void DIGHBCheckSamples::DigitizeAndMeasurePower(PinM rfPin, UnsignedS digitizerOption, double sampleRate, double LOOffset, double& power, FloatS1D& timeData)
{
	if (TaskTrace) cout << "---------------------------DigitizeAndMeasurePower( " << rfPin << ", digitizerOption " <<  digitizerOption << ", sampleRate " <<  sampleRate << ", LOOffset " <<  LOOffset << ", power " <<  power << ")----------------------- " << endl;
	FloatM1D    logdbm;
	int         bin = 111; //1101;
	int         numSamples = sampleRate / 10000; //1000;
	double      filterFreq = 50e6;
	FloatM1D 	TimeDataM1D;
	FloatM1D 	FreqDataM1D;
	FloatM1D 	simTimeData;
	FloatM1D 	simFreqData;


	RF.SetDigitizer(rfPin, sampleRate, numSamples, filterFreq, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	//RFDIAG.SetDebug(RF_DEBUG_OFF);
	RF.Prepare();
	if (!using_sim) TIME.Wait(SourceDelay);
	RF.StartMeasure(rfPin);
	if (!using_sim) TIME.Wait(SourceDelay);
	simTimeData = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
	RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, simTimeData);
	simFreqData = MATH.PowerFFT(TimeDataM1D);
	RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, simFreqData);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
	timeData = TimeDataM1D[SITE_1];
	power = (double)FreqDataM1D[SITE_1][bin];
	UnsignedS rate = UnsignedS(sampleRate / 1e6);
	if( RFDumpTrace ) WriteSVArray(FreqDataM1D[SITE_1], StringS("/tmp/DIGHBCheckSamples_rate_")+rate.GetText()+"MHz"+".txt");
	if (TaskTrace)
	{
		cout << "FreqDataM1D[" << bin - 1 << "] = " << FreqDataM1D[SITE_1][bin - 1] << endl;
		cout << "FreqDataM1D[" << bin << "] = " << FreqDataM1D[SITE_1][bin] << endl;
		cout << "FreqDataM1D[" << bin + 1 << "] = " << FreqDataM1D[SITE_1][bin + 1] << endl;
	}

	bool is_nan = (power != power);
	if (TaskTrace) cout << "is_nan " << is_nan << endl;
	if (is_nan)
	{
		power = -999999.0;
	}

}

bool DIGHBCheckSamples::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
	bool rtnBool = true;

	PinML digPin = RFDIAG.GetDIGPins(rfPin);
	utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
	utl_IPinMLIter ipinsIter = internal_pin.Begin();
	if (!ipinsIter.End())
	{
		StringS digpin = (*ipinsIter).GetPinName();
		if (TaskTrace) cout << "\tdigpin = " << digpin << endl;

		UnsignedS slot = (*ipinsIter).GetBoardSlot();
		UnsignedS channel = (*ipinsIter).GetBoardChannel();
		BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
		StringS coaxS = IsSysCoax ? "A" : "B";
		if (slot > 128 || channel > 4)
		{
			IO.Print(digInfoString, "*** CONFIGURATION ERROR - Invalid Digitizer Slot %u Channel %u", slot, channel);
			rtnBool = false;
		}
		else
		{
			IO.Print(digInfoString, "DigSlot%uCh%u%s", slot, channel, coaxS);
			rtnBool = true;
		}
	}
	else
	{
		rtnBool = false;
	} //if( !ipinsIter.End())

	return (rtnBool);
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsDigChanTested - checks that the tested dig channels is in set, returns true if in set, otherwise adds the pair to the set of tested dig channels and returns false  
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void DIGHBCheckSamples::PlotFrequencyDomain(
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

void DIGHBCheckSamples::GetCharParameters()
{
	// SelectedDigOption
	SelectedDigOption = 0;
	if( !GetCharParameter ("SelectedDigOption", SelectedDigOption))
		cout<<"Internal Error: Characaterization Parameter SelectedDigOption not found" << endl;
	if( UseOpToolOpVars ) {OpVarName = "DIGHB_SAMPLES_SELECTED_DIG_OPTION"; SelectedDigOption = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( SelectedDigOption<0 || SelectedDigOption>6 ) SelectedDigOption = 0;
	if( TaskTrace )	cout << "SelectedDigOption = " << SelectedDigOption <<  endl;

    // EnablePlot
    EnablePlot = false;
    if( !GetCharParameter ("EnablePlot", EnablePlot))
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "DIGHB_SAMPLES_ENABLE_PLOT"; EnablePlot = GetBoolOpVar( OpVarName ); } 
    if( TaskTrace ) cout << "EnablePlot = " << EnablePlot << endl;

}

UDSTASK_CLASS(DIGHBCheckSamples)

