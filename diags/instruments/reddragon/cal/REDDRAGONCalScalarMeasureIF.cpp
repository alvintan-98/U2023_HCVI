// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarMeasureIF.cpp
// Description: REDDRAGON DCV source file
//

#include <math.h>
#include "REDDRAGONCalScalarMeasureIF.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "reddragon_cal_object.h"
#include "DiagCommonSupport.h"               //WriteSVArray support


using namespace DCV;
using namespace REDDRAGON;  // REDDRAGON idriver Namespace

static int gDeltaPathPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaPathPlotLength = 1000;    // 5 filters x 128 dsas = 740 round up to 1000 needed for plot indexing
static double gPlotArrayEmptyVal = 0.0;
static FloatS2D gDeltaPathPlotArray(1, 1, gPlotArrayEmptyVal);

static int gDeltaDigPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaDigPlotLength = 80;      // (digOptions[1..8]-1)*10 + converterOption[0,1]*4 + hbFilterTypes[0,1,2] + 1
static FloatS2D gDeltaDigPlotArray(1, 1, gPlotArrayEmptyVal);

static int gDigVsDetPlotWidth = 6;       // 0=SrcLevel using path1, 1=digitizerLevel, 2=10*detectorVoltage 3=detectorLevel 4=LoLim 5=HiLim
static int gDigVsDetPlotLength = 200;    // 100 levels
static FloatS2D gDigVsDePlotArray(1, 1, gPlotArrayEmptyVal);


void REDDRAGONCalScalarMeasureIF::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::InitParams", "ENTER")

    AddCharParameter("SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter("SelectedDSA",         "0 = All DSAs, 1 = PORT IF DSA, 2 = MSB IF DSA.", IntS(0));
    AddCharParameter("SelectedDSACode",     "0 = All DSA settings, DSA Num 1 to 128 (for index 0-127).", IntS(0));
    AddCharParameter("MsrLevelBelowMax",   "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0)); //DSL
    AddCharParameter("NumAvgs", "Number of Measurement Averages", IntS(128));
    AddCharParameter("DoDDC", "True=DDC", BoolS(true));
    AddCharParameter("EnablePlot", "TRUE=Enable Delta IF Path Plotting.", BoolS(false));

    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::InitParams", "EXIT")
}

void REDDRAGONCalScalarMeasureIF::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::TaskSetup", "ENTER")
    
    // Get Characterization Parameters
    GET_CHAR_PARAM_INT( SelectedFilterCombo, 0, 0, 14)
    GET_CHAR_PARAM_INT( SelectedDSA, 0, 0, 2)
    GET_CHAR_PARAM_INT( SelectedDSACode, 0, 0, 128)
    GET_CHAR_PARAM_FLOAT( MsrLevelBelowMax, 0, -100, +100)
    GET_CHAR_PARAM_INT( NumAvgs, 0, 0, 1024)
    GET_CHAR_PARAM_BOOL( DoDDC, false)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    
    // Resize arrays to size needed
    REDDRAGON_TRACE("gDeltaPathPlotArray.Resize(gDeltaPathPlotWidth, gDeltaPathPlotLength);", "CALL")
    gDeltaPathPlotArray.Resize(gDeltaPathPlotWidth, gDeltaPathPlotLength);

    REDDRAGON_TRACE("gDeltaDigPlotArray.Resize(gDeltaDigPlotWidth, gDeltaDigPlotLength);", "CALL")
    gDeltaDigPlotArray.Resize(gDeltaDigPlotWidth, gDeltaDigPlotLength);

    REDDRAGON_TRACE("gDigVsDePlotArray.Resize(gDigVsDetPlotWidth, gDigVsDetPlotLength);", "CALL")
    gDigVsDePlotArray.Resize(gDigVsDetPlotWidth, gDigVsDetPlotLength);

    // Clear the arrays
    REDDRAGON_TRACE("Clear the gDeltaPathPlotArray", "CALL")
    for( int pathIndex=0; pathIndex<gDeltaPathPlotWidth; pathIndex++)
    {
        for( int lenIndex=0; lenIndex<gDeltaPathPlotLength; lenIndex++)
        {
            gDeltaPathPlotArray[pathIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }
    REDDRAGON_TRACE("Clear the gDeltaDigPlotArray", "CALL")
    for( int digIndex=0; digIndex<gDeltaDigPlotWidth; digIndex++)
    {
        for( int lenIndex=0; lenIndex<gDeltaDigPlotLength; lenIndex++)
        {
            gDeltaDigPlotArray[digIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }
    REDDRAGON_TRACE("Clear the gDigVsDePlotArray", "CALL")
    for( int detvsDigIndex=0; detvsDigIndex<gDigVsDetPlotWidth; detvsDigIndex++)
    {
       for( int lenIndex=0; lenIndex<gDigVsDetPlotLength; lenIndex++)
        {
           gDigVsDePlotArray[detvsDigIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }

    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::TaskSetup", "EXIT")
}

void REDDRAGONCalScalarMeasureIF::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // local variables
    double dlogValue = 0.0;

    StringS PlotFileName;
    StringS PlotTitle;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set All RF Hardware to a know default condition
    RF.Initialize();
    IF_TESTER TIME.Wait(InitializeDelay);

    // Set RF Hardware to a know default condition
    IF_TESTER ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Set the REDDRAGON drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    // Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
    // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
    //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

    // Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
    REDDRAGON_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);", "")
    pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets(one per portmodule) = ",  numPinSets)
    if(numPinSets < 1) {
        cout << "CalScaMsrIF Cal Port List Has No Ports\n";
        return;
    }
    // Open the AutoCalLoadBoard for use if it is not open
    REDDRAGON_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        REDDRAGON_TRACE("OpenAutoCalLoadBoard", "")
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(ReddragonTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && IS_TESTER ) 
        throw TaskIncompleteException("CalScaMsrIF Auto Cal Loadboard Not Open");

    bool isWdsp = REDDRAGONBase::GetDigSlots("WDSPDIG").any() || REDDRAGONBase::GetDigSlots("WDSP").any();

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;

    //////////////////////////////////////
    // Scalar Measure IF Delta Calibration
    //////////////////////////////////////

	pDatalogger->DLogTestTitle("REDDRAGONCalMeasure_IF_DeltaDSAGain"); 

	// DLog for DDC vs NON-DDC
	if (DoDDC == true) 
		pDatalogger->DLogTestMessage(1, "DDC");
	else 
		pDatalogger->DLogTestMessage(1, "Non-DDC");

    //----------
    // PORT LOOP
    //----------
    
    // Loop through list of ports (there is one per port module and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        REDDRAGON_TRACE("msrPorts=",  msrPorts)
        REDDRAGON_TRACE("srcPorts=",  srcPorts)

        UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        if(numMsrPorts != 1) throw TaskIncompleteException("CalScaMsrIF numMsrPorts must be 1");

		// Resting level for sourceFloatM1D 
		FloatM1D srcRestingLevelM1D(numMsrPorts, -120.0);

        // allow for selecting an individual Module (skip non-selected Modules)
        PinM msrMod = msrPorts[0];
        IntS moduleNum = IntS(GetChanFromPinM(msrMod));
        if(moduleNum > 8) moduleNum = 8; // protect against plotting out of array bounds
        REDDRAGON_TRACE("moduleNum = ",  moduleNum)
        if( !REDDRAGONBase::isPortSelected(moduleNum) )
        {
            cout << "Skipping Module " << msrMod << endl;
            continue;
        }

        // Setup source and measure
        UnsignedS digOption = 1;
        UnsignedS ampOption = 2;
        REDDRAGON_TRACE("digOption",  digOption)
        REDDRAGON_TRACE("ampOption",  ampOption)
        RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
        //RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
        RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
        RFDIAG.ResolveSetup("Setup");
        RF.SelectSetup("Setup");

        REDDRAGON_TRACE("if( IS_TESTER && !RFDIAG.GetSetupResolved() )",  "CALL")
        if( IS_TESTER && !RFDIAG.GetSetupResolved() )        //if valid digOption
        {
            throw TaskIncompleteException("CalScaMsrIF Delta Path Gain Invalid Digitizer");
        }

        REDDRAGON_TRACE("Resolved",  "")
        //PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        //REDDRAGON_TRACE("digPins=",  digPins)

        RF_RCV_PATH path = RF_RCV_PATH_1;  // same path as Verify
        if(ExpandedDatalog) cout << "RF Path=" << path << endl;

        RF_DSA dsaCode = RF_DSA_0_00_dB;
        FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);

        // Connect source to measure through the loadboard
        if(ReddragonTrace) cout << "RF.ConnectAutoCalLoadBoard( " << srcPorts << ", " << msrPorts << ", RF_AUTOCAL_THRU_10DB);" << endl;
        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        IF_TESTER TIME.Wait(ALBConnectDelay);

		// For WDSP, connect the MSB output to the digitizer and terminate the others using the analog monitor
		if (isWdsp) 
		{
			GetBrickAndModule(msrPorts[0], brick, module);
			for (unsigned int pm = 1; pm <= 4; pm++)
				RFDIAG.ConnectIFOutput(brick, pm,  (pm == module) ? RF_IF_TO_DIGITIZER : RF_IF_TO_ANALOG_MONITOR);
		}

        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9;


        // Determine Max Measure Input Level for the Path
        double maxMeasLevel = GetMsrPathNomLevelIn(path, freqS, RF_HIGH_PRECISION); // GetMeasureMaxLevel(path, freqS); //-45; //dBm TODO:get from driver vs Freq .......RFDIAG.GetMeasureMaxLevel(path, freqS);
        if(ExpandedDatalog) cout << "maxMeasLevel = " << maxMeasLevel << endl;
        double max10dBThru = 10.0;
        double maxSourceLevel = maxMeasLevel + max10dBThru;
        double maxMsrLevelFromSource = maxSourceLevel - max10dBThru;
        if(ExpandedDatalog)	cout << "maxMsrLevelFromSource = " << maxMsrLevelFromSource << endl;

        // Determine Point1 measure levels
        FloatM1D msrPointLevelsM1D(numMsrPorts);
        double msrPointLevel = double(maxMeasLevel - MsrLevelBelowMax);
        if(msrPointLevel > (maxMsrLevelFromSource)) // The source can only go up to 18dBm, 10 is the thru loss in the loadboard
            msrPointLevel = maxMsrLevelFromSource;
        msrPointLevelsM1D = msrPointLevel;
        if(ExpandedDatalog)	cout << "msrPointLevelsM1D = " << msrPointLevelsM1D << endl;
        
        // Determine Point1 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint1LevelsM1D = msrPointLevelsM1D - (-max10dBThru);
        if(ExpandedDatalog) cout << "srcPoint1LevelsM1D = " << srcPoint1LevelsM1D << endl;

        UnsignedS converterOption = 0; // TODO: obsolete concept ... digConverter is replacement ... refactor as required.

        //------------------
        // FILTER COMBO LOOP
        //------------------
        
        // Get the appropriate filter combo indexs for WDSP or DIGHB
        FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
        BoolS isFactory = REDDRAGONBase::FactoryMode;

        for(auto fCIndex : calibratedFilterCombos)
        {
            int fCNum = fCIndex + 1;
            IntS fCNumS = fCNum;
            REDDRAGON_TRACE_VAL(fCNum);
            
            // Skip FC1 unless in Factory Mode; skip FC7 if it's optional
            if(!isFactory && fCNum == 1){

                REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
                continue;
            }
                

            FCDigSettings fcDigSettings = GetFilterComboSetups(fCIndex);
                        
            if (fCNum == 7) 
              freqS = IFReferenceRFDiagnosticFrequencyFC7;
            else if (fCNum == 10) 
              freqS = IFReferenceRFDiagnosticFrequencyFC10;
            else if (fCNum == 13) 
              freqS = IFReferenceRFDiagnosticFrequencyFC13;
            else if (fCNum == 17) 
              freqS = IFReferenceRFDiagnosticFrequencyFC17;
            
            FloatM1D frequenciesM1D(1);
            frequenciesM1D = double(freqS);  // each port is at the same frequency
            
            if(ExpandedDatalog) cout << "frequenciesM1D = " << frequenciesM1D << endl;

            // Skip Non-selected Filter combos
            bool isSelectedFilterCombo = SelectedFilterCombo==fCNum;
            if( (SelectedFilterCombo!=0 && !isSelectedFilterCombo) )
            {
                REDDRAGON_TRACE_COUT << "Skipping FilterCombo Number " << IntS(fCNum) << endl;
                continue;
            }

            // Get combo filter settings
            IFFilterCombo filterCombo = REDDRAGON::filterCombos[fCIndex];
            REDDRAGON_TRACE("filterCombo",  filterCombo.description)
            
            int digConverterKey =  HB_CONVERTER_400MHZ; //only one currently supported in RD
            
            int digFilterKey;       
            if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 300e6)
            {
                digFilterKey = HB_FILTER_BP_300MHZ;
            }
            else if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 150e6)
            {
                digFilterKey = HB_FILTER_BP_150MHZ;
            }
            else
            {
                digFilterKey = HB_FILTER_BYPASS;
            }

            double loOffsetFreq = fcDigSettings.LOOffset; 
            REDDRAGON_TRACE("loOffsetFreq ",  loOffsetFreq)

            //---------
            // DSA LOOP
            //---------
            
            for (IntS ifDSANum = 1; ifDSANum <= 2 ; ++ifDSANum)
            {
                bool isSelectedDSA = (SelectedDSA == ifDSANum);
                REDDRAGON_TRACE("isSelectedDSA = ",  isSelectedDSA)
                if(SelectedDSA != 0  && !isSelectedDSA)
                {
                    cout << "Skipping DSA " << ifDSANum << endl;
                    continue;
                }

                /* Avoid setting source prior to Rx
                // Set up Point1 levels and frequency - sources
                if(ReddragonTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
                RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);
                IF_TESTER TIME.Wait(SourceDelay);
                */

                bool refReadingDone = false; // the first condition is for the reference reading.  must always do.

                REDDRAGON_TRACE("msrPointLevelsM1D[0]",  msrPointLevelsM1D[0])
                REDDRAGON_TRACE("freqS",  freqS)
                REDDRAGON_TRACE("loOffsetFreq",  loOffsetFreq)


                RF_FILTER_TYPE ifFilterType;
                double ifFilterFreq;
                double diplexerFreq;
                REDDRAGON_SUPPORT::GetIFParamsFromFC(fCIndex + 1, ifFilterFreq, ifFilterType, diplexerFreq);

                // Set Digitizer sampling parameters
                FloatS    sampleRate = fcDigSettings.ConverterRate; 
                UnsignedS numSamples = fcDigSettings.Samples;
                REDDRAGON_TRACE("sampleRate",  sampleRate)
                REDDRAGON_TRACE("numSamples",  numSamples)

                RF_FILTER_TYPE msbFilterType;
                FloatS msbFilterFreq;
  
                GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
                DSP_FILTER_TYPE hbFilterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombo.dspFilterType;
                FloatS hbFilterFreq = isWdsp ? msbFilterFreq : (FloatS)filterCombo.dspFilterFrequency;
                REDDRAGON_TRACE("hbFilterType",  hbFilterType)
                REDDRAGON_TRACE("numSamples",  numSamples)

                if( DoDDC)
                {
                    FloatM CarrierM = loOffsetFreq;
                    FloatM FrequencyM = loOffsetFreq;
                    UnsignedS decimationRatioS = fcDigSettings.DecimationRatio;
                    UnsignedS numDeciSamplesS = fcDigSettings.DeciSamples;
                    REDDRAGON_TRACE_COUT << msrPorts << ", " << sampleRate << ", " << decimationRatioS << ", " << numDeciSamplesS << ", " << hbFilterType << ", "
                                << hbFilterFreq << ", " << RF_HIGH_PRECISION << ", " << NumAvgs << ", " << RF_AVERAGE_UTP << ", " << 1 << ", " << CarrierM << ", "
                                << RF_LO_FREQUENCY << ", " << FrequencyM << ", " << false << ", " << false << ", " << endl;
                    RF.SetDigitizer(
                                msrPorts,
                                sampleRate,
                                decimationRatioS,
                                numDeciSamplesS,
                                hbFilterType,
                                hbFilterFreq, 
                                RF_HIGH_PRECISION,
                                NumAvgs,
                                RF_AVERAGE_UTP,
                                1,
                                CarrierM,
                                RF_LO_FREQUENCY,
                                FrequencyM,
                                false,
                                false
                                );
                }
                else // Non-DDC
                {
                    REDDRAGON_TRACE("RF.SetDigitizer( msrPorts, sampleRate, numSamples, hbFilterFreq, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);", "CALL")
                    RF.SetDigitizer( msrPorts, sampleRate, numSamples, hbFilterFreq, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);
                }
                REDDRAGON_TRACE(" RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPointLevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq, RF_IF_PATH_AUTO);",  "CALL")
                RFDIAG.SetMeasureUser( msrPorts, path, RF_SCALAR, msrPointLevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq, RF_IF_PATH_AUTO );

                RF.Prepare();
                IF_TESTER TIME.Wait(DigitizerDelay);
                
                // Set up Point1 levels and frequency - sources
                if(ReddragonTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
                RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);
                IF_TESTER TIME.Wait(SourceDelay);                

                // Loop through DSA settings: RF_DSA_0_00_dB to RF_DSA_31_75_dB
                FloatS1D IFDSAForFltr1(128);  // RF_DSA_31_75_dB is equivalent to 128
                double IFAtDSA0 = 0.0;

                double CalValues[128];

                //--------------
                // DSA CODE LOOP
                //--------------
                FloatM1D timeDPrior;
                FloatM1D timeDLast;
                
                int prevDsaCode = -1;  //DSA differential code tracker, for glitch detection
                for( dsaCode = RF_DSA_0_00_dB; dsaCode <= RF_DSA_31_75_dB; dsaCode = RF_DSA(dsaCode + 1) )
                {
                    REDDRAGON_TRACE("dsaCode",  dsaCode)

                    // Skip dsaCode setting if not selected
                    bool isSelectedDSACode = (SelectedDSACode == IntS((int)dsaCode) + 1);
                    if(refReadingDone == true && SelectedDSACode != 0 && !isSelectedDSACode)
                    {
                        cout << "Skipping DSACode " << IntS((int)dsaCode) + 1 << endl;
                        continue;
                    }

                    // Determine the dsa attenuation for the selected code
                    double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
                    FloatM1D dsaAttenM1D(numMsrPorts, dsaAtten);
                    REDDRAGON_TRACE("dsaAtten",  dsaAtten)
                    REDDRAGON_TRACE("dsaAttenM1D",  dsaAttenM1D)

                    //--------
                    // Set DSA
                    //--------

                    // DSA will be always set to 0dB
					GetBrickAndModule(msrPorts[0], brick, module);
                    REDDRAGON_TRACE("brick",  brick)
                    REDDRAGON_TRACE("module",  module)
                    REDDRAGON_TRACE("dsaAtten",  dsaAtten)
                    REDDRAGON_TRACE("ifFilterType",  ifFilterType)

                    if(ifDSANum == 1)
                    {
                        REDDRAGON_TRACE("RFDIAG.SetPortRcvIF(brick, module, filterCombo.diplexer, dsaAtten, filterCombo.portFilter;",  "CALL")
                        IF_TESTER RFDIAG.SetPortRcvIF(brick, module, filterCombo.diplexer, dsaAtten, filterCombo.portFilter);
                    }
                    else
                    {
                        REDDRAGON_TRACE("RFDIAG.SetIFDSA(brick, module, dsaAtten);",  "CALL")
                        IF_TESTER RFDIAG.SetIFDSA(brick, module, dsaAtten);
                    }

                    IF_TESTER TIME.Wait((dsaCode == RF_DSA_0_00_dB) ? SourceDelay : DSADelay);

                    // Add Read Delay specified in Setup task, zero otherwise
                    DoDebugReadDelay();

                    //--------------
                    // Start Measure
                    //--------------
                    
                    RF.StartMeasure(msrPorts);
                    
                    //-----------
                    // Read Power
                    //-----------

                    // Read Point1 IF digitizers
                    FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                    FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID;
                    simsM1D = msrPointLevelsM1D - dsaAttenM1D;
                    RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);
                    REDDRAGON_TRACE("digPoint1RdgsM1D",  digPoint1RdgsM1D)

                    //-------------------
                    // Check overrangeM1D
                    //-------------------
                    
                    BoolM1D overrangeM1D;
                    IF_TESTER RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
                    REDDRAGON_TRACE("overrangeM1D",  overrangeM1D)
                    if( IS_TESTER && overrangeM1D.AnyEqual(true))
                    {
                        int overRangeCount = 0;
                        for(int i=0; i < overrangeM1D.GetSize(); ++i)
                        {              
                            if (overrangeM1D[i] == true )
                                ++overRangeCount;
                        }
                        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
                    } 

                    // measure time domain for expanded datalog
                    if( ExpandedDatalog)
                    {
                        FloatM2D time_domain; 
                        IF_TESTER RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
                        cout << "                                      time_domain = " << time_domain << endl;
                    }
                    //Track time domain for glitch debug analysis
                    if (dsaCode > 0) 
                        timeDPrior = timeDLast;  //Only store it after code 0, size should be good
                    IF_TESTER RF.ReadTimeDomain (msrPorts[0], RF_DATA_RAW, timeDLast, UTL_VOID);
                    
                    // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path setting
                    StringS condStr = "";
                    converterOption = 0;
                    PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 16) dlogPortNum = 1;
                    GetDlogComment(condStr, "", dlogPortNum, ifDSANum, filterCombo.portFilter, dsaCode, converterOption, UnsignedS(ifFilterType), digOption, msrPointLevelsM1D[SITE_1][0]);
                    ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlot && isSelectedFilterCombo && isSelectedDSACode, msrPorts, condStr);

                    //---------------------------------
                    // Remember reference power reading
                    //---------------------------------
                    
                    if(dsaCode == RF_DSA_0_00_dB) // && ifFilterType == RF_PORT_FILTER_LP_45MHZ)
                    {
                        refPoint1RdgsM1D = digPoint1RdgsM1D;
                        if(ExpandedDatalog) cout << "                                      Found Reference Condition, reading = " << refPoint1RdgsM1D << endl;
                        refReadingDone = true;
                    }
                    REDDRAGON_TRACE("digPoint1RdgsM1D",  digPoint1RdgsM1D)
                    REDDRAGON_TRACE("refPoint1RdgsM1D",  refPoint1RdgsM1D)

                    //---------------------
                    // Calculate cal factor
                    //---------------------
                    
                    FloatM1D DSAGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;
                    REDDRAGON_TRACE("DSAGainCalValM1D",  DSAGainCalValM1D)

                    //--------------------------------------------
                    // CONDITIONAL DATALOG DIFFERENTIAL DSA CODES
                    //--------------------------------------------
                    float delta = DSAGainCalValM1D[SITE_1][0];
                    if( (int)dsaCode>0 && ((int)dsaCode-prevDsaCode == 1))
                    {
                        delta -= CalValues[(int)dsaCode-1]; //DLin code

                        FloatS dlogTargetS = -0.25;
                        FloatS dlogLoLimS  = dlogTargetS - 1.2;  //Call it a glitch if we exceed 1.2dB between codes (monotonicity forces such a large val)
                        FloatS dlogHiLimS  = dlogTargetS + 1.2;

                        if ( delta > dlogHiLimS || delta < dlogLoLimS )  // code pop, we want to fail this cal
                        {

                            //Debug hooks to dump the info for glitches
                            //Validate that the size of the TD arrays is correct before printing them
                            BoolS contDbg = true;
                            
                            if (timeDPrior.GetSize(1) == 0)
                                contDbg = false;
                            if (timeDLast.GetSize(1) == 0)
                                contDbg = false;                                    
                            
                            if (contDbg)
                            {
                                //Write TD and Spec arrays for debug analysis
                                IntS    codeInt  = dsaCode;
                                StringS codeStr = codeInt.GetText();
                                
                                //IntS    pwrInt  = p;
                                //StringS pAvgStr = pwrInt.GetText();

                                StringS myFname = "/tmp/msrIfDsaGlitch_code_" + codeStr; // + "_pAvg_" + pAvgStr;
                                
                                StringS  fNameTdPrior = myFname + "_tdPrior.txt";
                                FloatS1D tdPriors1d   = timeDPrior[SITE_1];
                                WriteSVArray(tdPriors1d, fNameTdPrior, false, 0, 4); //binary? debug? precision

                                StringS  fNameTdLast = myFname + "_tdLast.txt";
                                FloatS1D tdLasts1d   = timeDLast[SITE_1];
                                WriteSVArray(tdLasts1d, fNameTdLast, false, 0, 4); //binary? debug? precision

                                FloatS1D specPriors1d = MATH.ComplexPowerFFT(tdPriors1d);
                                FloatS1D specPriordBm = CONV.VoltsTodBm(MATH.Sqrt(specPriors1d/2.0), 50.0);

                                StringS  fNamespecPrior = myFname + "_specPrior.txt";
                                WriteSVArray(specPriordBm, fNamespecPrior, false, 0, 4); //binary? debug? precision

                                FloatS1D specLasts1d = MATH.ComplexPowerFFT(tdLasts1d);
                                FloatS1D specLastdBm = CONV.VoltsTodBm(MATH.Sqrt(specLasts1d/2.0), 50.0);

                                StringS  fNameSpecLast = myFname + "_specLast.txt";
                                WriteSVArray(specLastdBm, fNameSpecLast, false, 0, 4); //binary? debug? precision
                            }

                            //Now we have the data for analysis, but let's fail the test and don't waste time in verify
                            // DLog Test ID
                            unsigned int dlogTestID = GetDlogTestID(0, 0, 0, fCIndex, (unsigned int)ifFilterType, (int)ifDSANum, 0, 0, (unsigned int)dsaCode);
        
                            // DLog Comment
        
                            StringS dlogComment = "";
                            dlogComment  +=  
                                StringS("Cal Msr Scalar IF DSA Diffential Code Gain: ")
                                + StringS(" FC") + UnsignedS(fCNum).GetText()
                                + StringS(" IFFlt") + UnsignedS(ifFilterType).GetText()
                                + StringS(" DSA") + ifDSANum.GetText() + StringS("=") + ( ifDSANum== 1 ? StringS("PORTDSA") : StringS("MSBDSA") )
                                + StringS(" Code=") + IntS(dsaCode + 1).GetText()
                                + StringS(" ADC") + IntS(converterOption + 1).GetText()
                                + StringS(" DigFlt") + IntS(hbFilterType+1).GetText() 
                                //+ StringS(" DigOpt") + digOption.GetText()
                                + StringS(" ") + FloatS(msrPointLevelsM1D[SITE_1][0]).GetText() + StringS("dBm"); 
                            
                            // DLog   
                            bool thisPass = false;
                            TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                          dlogPort,
                                                          dlogValue,
                                                          dlogTargetS,
                                                          dlogLoLimS,
                                                          dlogHiLimS,
                                                          DLOG_SCALE_NONE,
                                                          DLOG_UNIT_DBM,
                                                          dlogComment,
                                                          3, // numDigits
                                                          STDF_RATIO_LINEAR);
                        } //Glitch
                    } //DLin code check
                        
                    //--------
                    // Datalog 
                    //--------
                    
                    //PinM dlogPort = msrPorts[0];
                    //IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 1;

                    // DLog Limits
                    FloatS dlogTarget = 0.0, dlogLoLim = -100.0, dlogHiLim = +100.0;
                    GetTaskLimits("CFDeltaPath_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                    dlogTarget -= dsaAtten;
                    dlogLoLim  -= dsaAtten;
                    dlogHiLim  -= dsaAtten;
                    dlogValue = (!using_sim) ? (double)DSAGainCalValM1D[SITE_1][0] : (double)dlogTarget;

                    // DLog Test ID
                    unsigned int dlogTestID = GetDlogTestID(0, 0, 0, fCIndex, (unsigned int)ifFilterType, (int)ifDSANum, 0, 0, (unsigned int)dsaCode);

                    // DLog Comment

                    StringS dlogComment = "";
                    dlogComment  +=  
                        StringS("Cal Msr Scalar IF DSA dGain: ")
                        + StringS(" FC") + UnsignedS(fCNum).GetText()
                        + StringS(" IFFlt") + UnsignedS(ifFilterType).GetText()
                        + StringS(" DSA") + ifDSANum.GetText() + StringS("=") + ( ifDSANum== 1 ? StringS("PORTDSA") : StringS("MSBDSA") )
                        + StringS(" Code=") + IntS(dsaCode + 1).GetText()
                        + StringS(" ADC") + IntS(converterOption + 1).GetText()
                        + StringS(" DigFlt") + IntS(hbFilterType+1).GetText() 
                        //+ StringS(" DigOpt") + digOption.GetText()
                        + StringS(" ") + FloatS(msrPointLevelsM1D[SITE_1][0]).GetText() + StringS("dBm"); 
                    
                    // DLog   
                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                  dlogPort,
                                                  dlogValue,
                                                  dlogTarget,
                                                  dlogLoLim,
                                                  dlogHiLim,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DBM,
                                                  dlogComment,
                                                  3, // numDigits
                                                  STDF_RATIO_LINEAR);

                    // Show additional info in Factory Mode
                    if(ExpandedDatalog==true || thisPass==false)
                    {
                        StringS dlogMessage =       StringS("                                      Ref Level  = ") + refPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Meas Level = ") + digPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    // collect the cal values
                    CalValues[(int)dsaCode] = dlogValue;

                    // Collect the plot data
                    PlotFileName = StringS("CalREDDRAGONIFGain_") + ( ifDSANum== 1 ? StringS("PORT_IF_DSA") : StringS("MSB_IF_DSA") );
                    PlotTitle = StringS("Cal REDDRAGON IF Gain") + ( ifDSANum== 1 ? StringS(" PORT IF DSA") : StringS(" MSB IF DSA") );

                    int xIndex =  (int)ifFilterType * 200 + (int)dsaCode; if(xIndex > gDeltaPathPlotLength) xIndex = 0;
                    REDDRAGON_TRACE("xIndex=",  xIndex)

                    gDeltaPathPlotArray[0][xIndex] = double(xIndex);         // x-axis xIndex
                    gDeltaPathPlotArray[moduleNum][xIndex] = dlogValue;              // y-axis Cal factor
                    gDeltaPathPlotArray[gDeltaPathPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                    gDeltaPathPlotArray[gDeltaPathPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                    prevDsaCode = (int)dsaCode;
                    
                    //--------------------------------------------
                    // CONDITIONAL DATALOG VALID SIGNAL
                    //--------------------------------------------
                    double ifSigThreshhold = VALID_IF_LEVEL - (float)dsaCode / 4.0;        
                    if (digPoint1RdgsM1D[SITE_1][0] < ifSigThreshhold)  //Is the signal above the threshhold expected?
                    {
                        StringS dlogComment = "";
                        dlogComment  +=  
                            StringS("Cal Msr Scalar IF DSA Absolute Power: ")
                            + StringS(" FC") + UnsignedS(fCNum).GetText()
                            + StringS(" IFFlt") + UnsignedS(ifFilterType).GetText()
                            + StringS(" DSA") + ifDSANum.GetText() + StringS("=") + ( ifDSANum== 1 ? StringS("PORTDSA") : StringS("MSBDSA") )
                            + StringS(" Code=") + IntS(dsaCode + 1).GetText()
                            + StringS(" ADC") + IntS(converterOption + 1).GetText()
                            + StringS(" DigFlt") + IntS(hbFilterType+1).GetText() 
                            //+ StringS(" DigOpt") + digOption.GetText()
                            + StringS(" ") + FloatS(msrPointLevelsM1D[SITE_1][0]).GetText() + StringS("dBm"); 

                        dlogTarget = 0.0;
                        dlogLoLim  = ifSigThreshhold;
                        dlogHiLim  = 30.0;  //never fail the high side
                        dlogValue = (!using_sim) ? (double)digPoint1RdgsM1D[SITE_1][0] : (double)dlogTarget;

                        thisPass = false;
                        TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                      dlogPort,
                                                      dlogValue,
                                                      dlogTarget,
                                                      dlogLoLim,
                                                      dlogHiLim,
                                                      DLOG_SCALE_NONE,
                                                      DLOG_UNIT_DBM,
                                                      dlogComment,
                                                      3, // numDigits
                                                      STDF_RATIO_LINEAR);
                    
                    }  //Valid Level fail

                } // for dsaCode

                // Save cal factors
                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE) REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN;
                    IntS moduleNum = IntS(GetChanFromPinM(msrPorts[0]));
                    REDDRAGON_TRACE_COUT << "pREDDRAGONCalObj->Set(" << factorTypeS << ", " << (int)moduleNum << ", " << (int)ifDSANum << ", 0, " << (int)(filterCombo.diplexer)+1 << ", " << (int)(filterCombo.portFilter)+1 << ", " << (int)(filterCombo.msbFilter)+1 << ", " << digFilterKey << ", " << digConverterKey << ", " << 0.0 << ", " << CalValues << ");" << endl;
                    pREDDRAGONCalObj->Set(factorTypeS, (int)moduleNum, (int)ifDSANum, 0, (int)(filterCombo.diplexer)+1, (int)(filterCombo.portFilter)+1, (int)(filterCombo.msbFilter)+1, digFilterKey, digConverterKey, 0.0, CalValues); // All keys are 1 based

                pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer

            } // for ( int ifDSANum

            /* Remove call to INITIALIZE mid-loop, possible cause of IF no signal conditions
            // Set RF Hardware to a know default condition 
            IF_TESTER  RF.Initialize(RF_INITIALIZE_PARTIAL); // TODO DSL REMOVE -- this shouldn't be needed
            IF_TESTER TIME.Wait(FilterDelay);
            */

            // Set the source for this port back to low level so it doesn't interfere with other ports
            if(ReddragonTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcRestingLevelM1D << ", " << frequenciesM1D << ");" << endl;
            RF.SetSource(srcPorts, srcRestingLevelM1D, frequenciesM1D);
            IF_TESTER TIME.Wait(SourceDelay);

        } // for (int fCIndex

		/*
		// Set the source for this port back to low level so it doesn't interfere with other ports
		if(ReddragonTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcRestingLevelM1D << ", " << frequenciesM1D << ");" << endl;
		RF.SetSource(srcPorts, srcRestingLevelM1D, frequenciesM1D);
		IF_TESTER TIME.Wait(SourceDelay);
		*/
		
		RF.Terminate(srcPorts);
        IF_TESTER TIME.Wait(1e-3);
		

    } // for ( RFCalPortFreqList::iterator calListIter...

    // Save a block of cal digitizerGainFactors
    pREDDRAGONCalObj->Save(false);

    // Plot Delta Path Gain
    PlotFloatS2DArray(gDeltaPathPlotArray, gDeltaPathPlotWidth, gDeltaPathPlotLength, gPlotArrayEmptyVal,
                      PlotFileName,                                         // plotFileName,
                      PlotTitle,                                            // plotTitle,
                      StringS("IF Paths: 3Filters/128DSAs ( X = filterx200 + dsa : zero based )"), // XLabel,
                      StringS("Cal Factor(dB)"),                                             // YLabel,
                      SystemIdentificationString,                                             // Series Description
                      StringS("Mod"),                                                        // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlot);                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    // Delete setup
    REDDRAGON_TRACE_COUT << "RF.DeleteSetup(Setup);" << endl;
    RF.DeleteSetup("Setup");

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::DCVTaskExecute", "EXIT")
}


void REDDRAGONCalScalarMeasureIF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::TaskCleanup", "ENTER")

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    REDDRAGON_TRACE_COUT <<  "pREDDRAGONCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // Resize arrays to small size
    gDeltaPathPlotArray.Resize(1, 1);
    gDeltaDigPlotArray.Resize(1, 1);
    gDigVsDePlotArray.Resize(1, 1);

	// For WDSP, reconnect the ports to the digitizers
    bool isWdsp = REDDRAGONBase::GetDigSlots("WDSPDIG").any() || REDDRAGONBase::GetDigSlots("WDSP").any();
	if (isWdsp) 
	{
		for (unsigned brick = 1; brick <= 2; brick++)
		{
			if (RFDIAG.GetBrickSlot((RF_BRICK)brick) == -1)
				continue;
			
			for (unsigned portModule = 1; portModule <= 4; portModule++)
				RFDIAG.ConnectIFOutput(brick, portModule, RF_IF_TO_DIGITIZER);
		}
	}

    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::TaskCleanup", "EXIT")
}

void REDDRAGONCalScalarMeasureIF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::UpdateCharParams", "ENTER")


    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::UpdateCharParams", "EXIT")
}

void REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDSAGain()
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDSAGain", "ENTER")
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDSAGain", "EXIT")
}


void REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain()
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain", "ENTER")
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain", "EXIT")
}


void REDDRAGONCalScalarMeasureIF::GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                                             const UTL::StringS& description,    // Describe the test
                                             const IntS dlogPortNum,
                                             const IntS ifDSANum,
                                             const RFPortFilterS& ifFilter,
                                             const RFDSAS& dsaCode,
                                             const UnsignedS& converterOption,
                                             const UnsignedS& hbFilterType,
                                             const UnsignedS& digOption,
                                             const UTL::FloatS& msrlevel         // msrlevel in dBm
                                             )
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::GetDlogComment", "ENTER")


    if(digOption>0)
    {
        dlogComment  =  description
        + ( ifDSANum== 1 ? StringS(" PORT IF DSA") : StringS(" MSB IF DSA") )
        + StringS(" flt") + (UnsignedS(ifFilter) ).GetText()
        + StringS(" dsa") + (UnsignedS(dsaCode) + 1).GetText()
        + StringS(" adc") + (UnsignedS(converterOption) + 1).GetText()
        + StringS(" digFlt") + (UnsignedS)(hbFilterType+1).GetText() 
        + StringS(" digOpt") + UnsignedS(digOption).GetText()
        + StringS(" ") + msrlevel.GetText() + StringS("dBm");    
    }
    else
    {
        dlogComment  =  description
        + StringS(" flt") + (UnsignedS(ifFilter) ).GetText()
        + StringS(" dsa") + (UnsignedS(dsaCode) + 1).GetText()
        + StringS(" det")
        + StringS(" ") + msrlevel.GetText() + StringS("dBm");    
    }


    REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIF::GetDlogComment", "EXIT")
} // GetDlogComment()


// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.Dump(2);
// RFDIAG.SetDebug( RF_DEBUG_OFF );



UDSTASK_CLASS(REDDRAGONCalScalarMeasureIF)


