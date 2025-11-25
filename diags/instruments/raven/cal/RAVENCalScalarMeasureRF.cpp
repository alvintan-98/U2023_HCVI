// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RAVENCalScalarMeasureRF.cpp
// Description: RAVEN DCV source file
//

#include <math.h>
#include "RAVENCalScalarMeasureRF.h"

using namespace DCV;  // DCV Namespace
using namespace RAVEN;  // RAVEN idriver Namespace

extern  gFilterCombo gIFFilterArray[NUM_FILTER_COMBOS];

static int gPlotArrayWidth = 19;       // 0=Xaxis, 1..16=Ports, 17=LoLimit, 18=HiLimits
static int gPlotArrayLength = 4501;    // 915.0-10.5GHZ)/1MHZ - 4500,  (14.750-10.700)GHz/1MHz = 4050, 0=010.700GHz, 1=10.701GHz, etc, 4050=14.750GHz
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 3; // 3 Paths (Direct, Incident, Reflected

static FloatS2D DigGainPathPlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);



void RAVENCalScalarMeasureRF::InitParams()              // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreqNum", "0 = All Freqs, Num = FreqNum.", IntS(0));

    AddCharParameter("EnableScalarLowestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarLowLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarMidLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarHighLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarHighestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableIncidentLowLevelCal", "TRUE = Enable Incident Calibration.", BoolS(true));
    AddCharParameter("EnableIncidentMidLevelCal", "TRUE = Enable Incident Calibration.", BoolS(true));
    AddCharParameter("EnableIncidentHighLevelCal", "TRUE = Enable Incident Calibration.", BoolS(true));
    AddCharParameter("EnableReflectedCal", "TRUE = Enable Reflected Calibration.", BoolS(true));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Num=N Frequencies between 10.5GHz to 15.0GHz, -1= 5 diag freqs, -2= 22 freqs.", IntS(0));
    AddCharParameter("EnablePlots", "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnableSelectedPortFreqDSPPlot", "TRUE=Enable Digitizer Plotting for the SelectedPort at SelectedFreqNum.", BoolS(false));
    AddCharParameter("MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(3.0)); //DSL
    AddCharParameter("HighPrecision", "true=High, false=Low", BoolS(true));
    AddCharParameter("NumAvgs", "Number of Measurement Averages", IntS(16));

    AddCharParameter("OverrideCalMode", "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode, 3=CalMode+ZeroIF&IFF", IntS(0));
    AddCharParameter("Vrf_Selected_FilterComboNum", "default=1, 2..5", IntS(1));
    AddCharParameter("Vrf_Selected_ConverterNum", "0=All(default), 1=LS@204.8MHz, 2=HS@393.216MHz", IntS(1));
    AddCharParameter("Vrf_LOfreq", "0.0=FilterComboRefLO, N=LO(Hz)", FloatS(0.0));
    AddCharParameter("Vrf_SweepLO", "false=UseLOfreq, true=Sweep", BoolS(false));
    AddCharParameter("Vrf_SweepLO_Incr", "N=Frequency Index Increment, default=8", IntS(8));

    RAVEN_TRACE("RAVENCalScalarMeasureRF::InitParams", "EXIT")
}


void RAVENCalScalarMeasureRF::TaskSetup()               // Hardware setup
{
    // Hardware setup should be done here.
    RAVEN_TRACE("RAVENCalScalarMeasureRF::TaskSetup",  "ENTER")

    DigGainPathPlotArray.Resize( gPlotArrayWidth, gPlotArrayLength);

    RAVEN_TRACE("RAVENCalScalarMeasureRF::TaskSetup",  "EXIT")
}


void RAVENCalScalarMeasureRF::DCVTaskExecute()       // Used to execute a Task
{
    // trace Internal Task Name
    RAVEN_TRACE("RAVENCalScalarMeasureRF::DCVTaskExecute",  "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    //if(TaskSetupPassed == false) return;

    // Note: Global Options are set by RAVENCalSetup task
    // Note: RavenTrace and DoSerialMeasure are set by RAVENCalSetup task
    // Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_START
    // Note: UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in RAVENCalSetup task.
    // Note: CalObject is configured by RAVENCalSetup task
    // Note: RAVEN AutoCalLoadBoard is opened by the RAVENCalSetup task

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Get Characterization Parameters
    GetCharParameters();

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "CALL")
        if(!using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        RAVEN_TRACE("AutoCalLbStatus", AutoCalLbStatus)
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("CalScaMeasRF Auto Cal Loadboard Not Open");

    /////////////////////////////////////
    // Measure RF Gain Calibration
    /////////////////////////////////////

    RAVEN_TRACE("TaskPass",  TaskPass) 
    RAVEN_TRACE("TaskNoError",  TaskNoError)
    RAVEN_TRACE("TaskIncomplete",  TaskIncomplete)

    if( (EnableScalarHighestLevelCal==true) || (EnableScalarHighLevelCal==true) || (EnableScalarMidLevelCal==true) || (EnableScalarLowLevelCal==true) || (EnableScalarLowestLevelCal==true) )
    {
        if(TaskIsInCalMode)
        {
            pDatalogger->DLogTestTitle("RAVENCalMeasure_RF_Scalar");
        }
        else
        {
            StringS testTitle = "RAVENVrfMeasure";
            if( Vrf_SweepLO==false)
                testTitle += "_RF";
            else
                testTitle += "_IFF";
            testTitle += "_Scalar";
            testTitle += "_Combo" + Vrf_Selected_FilterComboNum.GetText();
            pDatalogger->DLogTestTitle(testTitle);              
        }

        if(EnableScalarLowestLevelCal==true)
            Calibrate(RF_MEAS_SCALAR_PATH1_LOWEST_LVL);

        if(EnableScalarLowLevelCal==true)
            Calibrate(RF_MEAS_SCALAR_PATH2_LOW_LVL);

        if(EnableScalarMidLevelCal==true)
            Calibrate(RF_MEAS_SCALAR_PATH3_MID_LVL);

        if(EnableScalarHighLevelCal==true)
            Calibrate(RF_MEAS_SCALAR_PATH4_HIGH_LVL);

        if(EnableScalarHighestLevelCal==true)
            Calibrate(RF_MEAS_SCALAR_PATH5_HIGHEST_LVL);
    }

    if( (EnableIncidentHighLevelCal==true) || (EnableIncidentMidLevelCal==true) || (EnableIncidentLowLevelCal==true)  )
    {
        if(TaskIsInCalMode)
        {
            pDatalogger->DLogTestTitle("RAVENCalMeasure_RF_Incident");
        }
        else
        {
           StringS testTitle = "RAVENVrfMeasure";
           if( Vrf_SweepLO==false)
               testTitle += "_RF";
           else
               testTitle += "_IFF";
           testTitle += "_Incident";
           testTitle += "_Combo" + Vrf_Selected_FilterComboNum.GetText();
           pDatalogger->DLogTestTitle(testTitle);              
        }

        if(EnableIncidentLowLevelCal==true)
            Calibrate(RF_MEAS_INCIDENT_PATH1_LOW_LVL);

        if(EnableIncidentMidLevelCal==true)
             Calibrate(RF_MEAS_INCIDENT_PATH2_MID_LVL);

        if(EnableIncidentHighLevelCal==true)
             Calibrate(RF_MEAS_INCIDENT_PATH3_HIGH_LVL);
    }

    if(EnableReflectedCal == true)
    {
        if(TaskIsInCalMode)
        {
            pDatalogger->DLogTestTitle("RAVENCalMeasure_RF_Reflected");
        }
        else
        {
            if(TaskIsInCalMode)
            {
                pDatalogger->DLogTestTitle("RAVENCalMeasure_RF_Incident");
            }
            else
            {
               StringS testTitle = "RAVENVrfMeasure";
               if( Vrf_SweepLO==false)
                   testTitle += "_RF";
               else
                   testTitle += "_IFF";
               testTitle += "_Reflected";
               testTitle += "_Combo" + Vrf_Selected_FilterComboNum.GetText();
               pDatalogger->DLogTestTitle(testTitle); 
            }
        }
        Calibrate(RF_MEAS_REFLECTED_PATH1_HIGH_LVL);
    }

    RAVEN_TRACE("RAVENCalScalarMeasureRF::DCVTaskExecute",  "EXIT")

} // end DCVTaskExecute

void RAVENCalScalarMeasureRF::Calibrate(RF_MEAS_MODE rfMeasMode)    // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::Calibrate",  "ENTER")
    RAVEN_TRACE("rfMeasMode",  rfMeasMode)

    // local variables
    double nomLOOffsetFreq = 1.101e6;
    RAVEN_TRACE("nomLOOffsetFreq",  nomLOOffsetFreq)

    double loOffsetFreq = nomLOOffsetFreq;
    RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)

    RFPrecisionS precision = ( HighPrecision ? RF_HIGH_PRECISION : RF_LOW_PRECISION );
    RAVEN_TRACE("precision",  precision)

    bool useDebugFreq = (DebugFreq >= RAVENBase::minFrequency && DebugFreq <= RAVENBase::maxFrequency);
    RAVEN_TRACE("useDebugFreq",  useDebugFreq)

    // compensate for the noise floor being amplified getting to the digitizer and causing over-ranging
    if(rfMeasMode==RF_MEAS_SCALAR_PATH1_LOWEST_LVL || rfMeasMode == RF_MEAS_INCIDENT_PATH1_LOW_LVL) 
    {
        MsrLevelBelowMax += 6.0;
    }    

    RFBelowMaxMeasLevel_dB = MsrLevelBelowMax;   // dB
    RAVEN_TRACE("RFBelowMaxMeasLevel_dB",  RFBelowMaxMeasLevel_dB)

    RFFilterTypeS ifFilterTypeS = RF_FILTER_LOW_PASS;
    double ifFilterFreq = 45.0e6;
    DSPFilterTypeS digFilterTypeS = DSP_FILTER_BYPASS;
    FloatS digFilterFreqS = 800.0e6;
    double sampleRate = 4.096e6; 
    int numSamples = 4096; 
    double sampleRates[2] = { 204.8e6, 393.216e6 };
    int numSampless[2]    = { 204800,  393216 };
    int comboIndex = Vrf_Selected_FilterComboNum-1;

    // Clear the plot arrays when plotting
    for( int plotWidthIndex = 0; plotWidthIndex < gPlotArrayWidth; plotWidthIndex++ )
    {
        //RAVEN_TRACE("plotWidthIndex",  plotWidthIndex)
        for( int plotLenIndex = 0; plotLenIndex < gPlotArrayLength; plotLenIndex++ )
        {
            //RAVEN_TRACE("plotLenIndex",  plotLenIndex)
            DigGainPathPlotArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
            //RAVEN_TRACE("DigGainPathPlotArray[plotWidthIndex][plotLenIndex]", DigGainPathPlotArray[plotWidthIndex][plotLenIndex])
        }
    }

    // Set All RF Hardware to a know default condition
    RAVEN_TRACE("RF.Initialize();",  "CALL")
    if(!using_sim) RF.Initialize();
    TIME.Wait(InitializeDelay);

    // SPR175917 RAVEN_TRACE("ResetMuxesAndPorts();",  "CALL")
    // SPR175917 if( !using_sim) ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Set Serial/Parallel measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    RAVEN_TRACE("pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);",  "CALL")
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

    // Set the RAVEN drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    RAVEN_TRACE("TaskIsInCalMode",  TaskIsInCalMode)
    if(TaskIsInCalMode == true)
    {
        RAVEN_TRACE("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);",  "CALL")
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    }


    /////////////////////////////////////
    // Scalar Source RF Ref Measurements
    /////////////////////////////////////

    double lockFreq = RAVENBase::minFrequency;
    RAVEN_TRACE("lockFreq",  lockFreq)
    double lockLevel = 0.0;
    RAVEN_TRACE("lockLevel",  lockLevel)

    if(TaskIsInCalMode)
    {
        // Cal Mode - only one RF Frequency if SelectedFreqNum!=0
        RAVEN_TRACE("CAL MODE",  "")
        RAVEN_TRACE("MeasureSrcRefLevels(rfMeasMode, MsrLevelBelowMax, lockLevel, lockFreq, true, int(SelectedPort), false);",  "CALL")
        MeasureSrcRefLevels(rfMeasMode, MsrLevelBelowMax, /*vrfmode*/false, /*useDigCorrection*/true, int(SelectedPort), int(SelectedFreqNum), /*doIFRefRFDiagFreqOnly*/false);
    }
    else
    {
        // Verify Mode - only one RF Frequency if SelectedFreqNum!=0
        int rfFreqNum = 0;
        if(SelectedFreqNum>0)
        {
            rfFreqNum = SelectedFreqNum;
        }
        else if(Vrf_SweepLO==true)
        { 
            rfFreqNum = 1;
        }
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
        RAVEN_TRACE("VERFIY MODE",  "")
        RAVEN_TRACE("MeasureSrcRefLevels(rfMeasMode, MsrLevelBelowMax, lockLevel, lockFreq, true, int(SelectedPort), false);",  "CALL")
        MeasureSrcRefLevels(rfMeasMode, MsrLevelBelowMax, /*vrfmode*/true, /*useDigCorrection*/true, int(SelectedPort), int(rfFreqNum), /*doIFRefRFDiagFreqOnly*/false);
        RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); // turn off the use of nominal cal factors
    }

    /////////////////////////////////////
    // Scalar Measure RF Gain Calibration
    /////////////////////////////////////


    // Determine the CalList of ports and freqM1D from the CalObject (LoadboardMode and Restrictions don't apply)
    RAVEN_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);", "CALL")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);

    // Assure the pinlist isn't empty
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets",  numPinSets)
    if(numPinSets < 1)
    {
        throw TaskIncompleteException("CalScaMeasRFDDC Cal Port List Has No Ports");
    }

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if(!using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace)	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if(!using_sim && AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        throw TaskIncompleteException("CalScaMeasRFDDC Auto Cal Loadboard Not Open");
    }

    // Set RF Hardware to a know default condition
    // SPR175917 if( !using_sim) ResetMuxesAndPorts();

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Loop through list of ports
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------

    RAVEN_TRACE("-------------------------------Loop Through the CalList----------------------- ", "")
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);

        // frequency list
        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        int numFreqs = msrFreqsM1D.GetSize();
        RAVEN_TRACE("numFreqs",  numFreqs)
        RAVEN_TRACE("msrFreqsM1D",  msrFreqsM1D)

        //IF_DIG_CONV digconverter = IF_DIG_CONV_1;

        const int numIfFreqs = 128;  // this has to agree with the IFF gPlotLength; 
        double ifFreqs[numIfFreqs + 1]; 
        RFPortFilterS comboIFFilter = RF_PORT_FILTER_LP_45MHZ; // RF_PORT_FILTER_HP_180MHZ=1 RF_PORT_FILTER_BYPASS=2  RF_PORT_FILTER_LP_45MHZ=3
        IF_DIG_FILTER comboDigFilter = IF_DIG_BYPASS; //  IF_DIG_BYPASS=0 IF_DIG_FLT_1=1 IF_DIG_FLT_2=2
        double nomLOOffsetFreqs[5] = {1.101e6, 1.101e6, 299.993e6, 149.993e6, 299.993e6}; // this has to agree with the IFF nomLOOffsetFreqs
        if(TaskIsInCalMode==false)
        {
            // Determine the frequencies for the FilterCombo 
            double minFreq = gIFFilterArray[comboIndex].minFreq;
            double cutoffFreq = gIFFilterArray[comboIndex].cutoffFreq;
            double incFreq = gIFFilterArray[comboIndex].incFreq;
            comboIFFilter = gIFFilterArray[comboIndex].filter;
            comboDigFilter = gIFFilterArray[comboIndex].digfilter;
           // digconverter = gIFFilterArray[comboIndex].digconverter;

            double DebugIFFreq = 0.0; // used to signal that the ifFreqs array is to be filled
            RAVEN_TRACE("comboIFFilter ", comboIFFilter)
            RAVEN_TRACE("comboIFFilter ",  comboIFFilter)
            RAVEN_TRACE("cutoffFreq    ", cutoffFreq)
            RAVEN_TRACE("minFreq       ",  minFreq)
            RAVEN_TRACE("incFreq       ", incFreq)
            RAVEN_TRACE("numIfFreqs    ", numIfFreqs)
            RAVEN_TRACE("DebugIFFreq   ", DebugIFFreq)
            RAVEN_TRACE("nomLOOffsetFreqs[comboIndex]", nomLOOffsetFreqs[comboIndex])

            FillCalIFFreqArray(ifFreqs, numIfFreqs, nomLOOffsetFreqs[comboIndex], incFreq, comboIndex, DebugIFFreq, cutoffFreq, minFreq);
            RAVEN_TRACE("numIfFreqs", numIfFreqs)
        }

        // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
        RAVEN_TRACE("NumDebugFreqs",  NumDebugFreqs)
        if(NumDebugFreqs>2) // 10.5 to 15.0GHz in NumDebugFreqs per step
        {
            numFreqs = NumDebugFreqs;
            msrFreqsM1D.Resize(NumDebugFreqs);
            double freqStep = (RAVENBase::maxFrequency - RAVENBase::minFrequency) / (NumDebugFreqs - 1);
            RAVEN_TRACE("freqStep",  freqStep)

            for( int fIndex = 0; fIndex < NumDebugFreqs; fIndex++ ) // create NumDebugFreqs frequencies between 10.5 and 15.00GHz
            {
                RAVEN_TRACE("fIndex   ",  fIndex)
                double debugFreq = RAVENBase::minFrequency + freqStep * (double)fIndex;
                if(useDebugFreq)
                {
                    debugFreq = DebugFreq; // over-ride using the DebugFreq CharParam
                }
                RAVEN_TRACE("debugFreq",  debugFreq)

                msrFreqsM1D.SetValue(fIndex, MATH.Round((debugFreq) / 16.0e3) * 16.0e3);
                RAVEN_TRACE("msrFreqsM1D[SITE_1][fIndex]",  msrFreqsM1D[SITE_1][fIndex])

            }
        }
        else if(NumDebugFreqs == -1)
        {
            numFreqs = 6;
            calStruct.FrequencyList.Resize(6);
            msrFreqsM1D.SetValue(0, 10.50e9);
            msrFreqsM1D.SetValue(1, 11.50e9);
            msrFreqsM1D.SetValue(2, 12.50e9);
            msrFreqsM1D.SetValue(3, 13.50e9);
            msrFreqsM1D.SetValue(4, 14.50e9);
            msrFreqsM1D.SetValue(5, 15.00e9);
        }
        else if(NumDebugFreqs == -2)
        {
            numFreqs = 20;
            calStruct.FrequencyList.Resize(20);
            msrFreqsM1D.SetValue(0, 10.8e9);
            msrFreqsM1D.SetValue(1, 11.0e9);
            msrFreqsM1D.SetValue(2, 11.2e9);
            msrFreqsM1D.SetValue(3, 11.4e9);
            msrFreqsM1D.SetValue(4, 11.60e9);
            msrFreqsM1D.SetValue(5, 11.8e9);
            msrFreqsM1D.SetValue(6, 12.0e9);
            msrFreqsM1D.SetValue(7, 12.2e9);
            msrFreqsM1D.SetValue(8, 12.4e9);
            msrFreqsM1D.SetValue(9, 12.6e9);
            msrFreqsM1D.SetValue(10, 12.8e9);
            msrFreqsM1D.SetValue(11, 13.0e9);
            msrFreqsM1D.SetValue(12, 13.2e9);
            msrFreqsM1D.SetValue(13, 13.4e9);
            msrFreqsM1D.SetValue(14, 13.6e9);
            msrFreqsM1D.SetValue(15, 13.8e9);
            msrFreqsM1D.SetValue(16, 14.0e9);
            msrFreqsM1D.SetValue(17, 14.2e9);
            msrFreqsM1D.SetValue(18, 14.6e9);
            msrFreqsM1D.SetValue(19, 14.7e9);
        }
        else if(TaskIsInCalMode==false && Vrf_SweepLO==true) // IFF VerifyMode
        {
            // Verify Mode - 
            // select the RF frequency to use --- index=1 by default
            int rfFreqIndex = 0;
            if(SelectedFreqNum>0)
            {
                rfFreqIndex = SelectedFreqNum-1;
            }
            double RfFreq = msrFreqsM1D[SITE_1][rfFreqIndex]; // over-ride RF Frequencies using the SelectedFreqNum CharParam
            RAVEN_TRACE("RfFreq",  RfFreq)

            // Resize the RF frequency array to the number of IF frequencis
            msrFreqsM1D.Resize(numIfFreqs);
            double freqStep = 4.5e9 / (numIfFreqs - 1);
            RAVEN_TRACE("freqStep",  freqStep)

            // Same RF frequency for all IF frequencies
            for( int fIndex = 0; fIndex < numIfFreqs; fIndex++ ) 
            {
                RAVEN_TRACE("fIndex   ",  fIndex)
                msrFreqsM1D.SetValue(fIndex, MATH.Round((RfFreq) / 16.0e3) * 16.0e3);
                RAVEN_TRACE("msrFreqsM1D[SITE_1][fIndex]",  msrFreqsM1D[SITE_1][fIndex])

            }
            numFreqs = numIfFreqs;
        } 
        RAVEN_TRACE("numFreqs",  numFreqs)
        RAVEN_TRACE("msrFreqsM1D",  msrFreqsM1D)

        // measure ports
        PinML msrPorts = calStruct.Ports;
        UnsignedS numMsrPorts = msrPorts.GetNumPins();
        RAVEN_TRACE("msrPorts",  msrPorts)
        RAVEN_TRACE("numMsrPorts",  numMsrPorts)

        // source ports - Incident uses that same port to source and measure on
        PinML srcPorts;
        if(rfMeasMode==RF_MEAS_SCALAR_PATH1_LOWEST_LVL || rfMeasMode==RF_MEAS_SCALAR_PATH2_LOW_LVL || rfMeasMode==RF_MEAS_SCALAR_PATH3_MID_LVL || rfMeasMode==RF_MEAS_SCALAR_PATH4_HIGH_LVL || rfMeasMode==RF_MEAS_SCALAR_PATH5_HIGHEST_LVL || rfMeasMode == RF_MEAS_REFLECTED_PATH1_HIGH_LVL)  
            srcPorts = calStruct.PairedPort;
        else 
            srcPorts = calStruct.Ports;
        UnsignedS numSrcPorts = srcPorts.GetNumPins();
        RAVEN_TRACE("srcPorts",  srcPorts)
        RAVEN_TRACE("numSrcPorts",  numSrcPorts)

        // allow for selecting an individual port (skip non-selected port)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if(numMsrPorts > 1) msrPort2 = msrPorts[1];
        IntS Port1NumI = IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI = IntS(GetChanFromPinM(msrPort2));
        bool isSelectedPort = (SelectedPort == IntS(GetChanFromPinM(msrPort1)) || SelectedPort == IntS(GetChanFromPinM(msrPort2)));
        RAVEN_TRACE("isSelectedPort",  isSelectedPort)
        if(SelectedPort != 0  && !isSelectedPort)
        {
            cout << "Skipping Ports " << msrPorts << endl;
            continue;
        }

        // debug
        if(RFDumpTrace)
        {
            int numBricks = RFDIAG.GetNumBricks();
            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ msrPorts=" << msrPorts << " @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
            for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
        }



        RAVEN_TRACE("", "")
        RAVEN_TRACE("---------------------------msrPorts",  msrPorts)
        RAVEN_TRACE("---------------------------srcPorts",  srcPorts)

        if(TaskIsInCalMode==false && SelectedDig==0) 
        {
            // verify detector
            RAVEN_TRACE("ScaMeasRFSetup", "DET")
            if(!using_sim) RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
            if(!using_sim) RF.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
        }
        else 
        {
            // cal/verify digitizer
            RAVEN_TRACE("ScaMeasRFSetup", "DIG")
            if(!using_sim) RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
            if(!using_sim) RFDIAG.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, SelectedDig);
        }
        // Throw and exception for unresolved setups unless it is for the SelectedDig=2 (because port 2 has no second digitizer and will not resolve)
        if( !using_sim) RF.ResolveSetup("ScaMeasRFSetup");
        if( !using_sim && RFDIAG.GetSetupResolved()==false ) //TODO fix        && SelectedDig!=2)      //if valid digitizer
        {
                if(ExpandedDatalog) cout << "                                      SelectedDig " << SelectedDig << " Not Required" << endl;
                 continue;
        }

        //--------------------------------------
        // Make the AutoCalLoadBoard connections
        //--------------------------------------

        double nom10dBThru = -10.0;
        if( (rfMeasMode == RF_MEAS_SCALAR_PATH1_LOWEST_LVL) || (rfMeasMode == RF_MEAS_SCALAR_PATH2_LOW_LVL) || (rfMeasMode == RF_MEAS_SCALAR_PATH3_MID_LVL) 
            || (rfMeasMode == RF_MEAS_SCALAR_PATH4_HIGH_LVL) || (rfMeasMode == RF_MEAS_SCALAR_PATH5_HIGHEST_LVL) || (rfMeasMode == RF_MEAS_REFLECTED_PATH1_HIGH_LVL) )
        {
            nom10dBThru = -10.0;
            RAVEN_TRACE("RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);",  "CALL")
            if(!using_sim) RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);

        }
        else if( (rfMeasMode == RF_MEAS_INCIDENT_PATH1_LOW_LVL) || (rfMeasMode == RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode == RF_MEAS_INCIDENT_PATH3_HIGH_LVL) )
        {
            nom10dBThru = 0.0;
            RAVEN_TRACE("RF.ConnectAutoCalLoadBoard( msrPorts, RF_AUTOCAL_POWER_SENSOR);",  "CALL")
            if(!using_sim) RF.ConnectAutoCalLoadBoard( msrPorts, RF_AUTOCAL_POWER_SENSOR); // power sensor is 50 Ohm termination equivalent to RF_AUTOCAL_50OHM);

        }

        TIME.Wait(ALBConnectDelay);
        RAVEN_TRACE("nom10dBThru",  nom10dBThru)

        // Measure path based on measure mode
        RF_RCV_PATH path = RavenRcvPaths[rfMeasMode];
        RAVEN_TRACE("path", path)

        // arrays to hold measurement data until they are processed
        ArrayOfFloatM1D digRFRdgsArrayM1D(numFreqs);
        ArrayOfFloatM1D simsArrayM1D(numFreqs);
        ArrayOfFloatM1D maxRFLevelsArrayM1D(numFreqs);
        ArrayOfFloatM1D msrRFLevelsArrayM1D(numFreqs);
        ArrayOfFloatM1D srcRFLevelsArrayM1D(numFreqs);
        ArrayOfFloatM1D frequencyArrayM1D(numFreqs);
        ArrayOfFloatM1D detVArrayM1D(numFreqs);

        double maxSourceLevel = MaxSourceLevel; // MaxSourceLevel is a Static variable set in RavenBase.cpp
        RAVEN_TRACE("maxSourceLevel",  maxSourceLevel)

        FloatM1D digRFRdgsM1D(numMsrPorts);
        RAVEN_TRACE("digRFRdgsM1D",  digRFRdgsM1D)

        //--------------------------
        // Loop Digitizer Converters
        //--------------------------

        // Cal Mode uses Converter1 only, Verify Mode could test Converters 1&2
        int numConvs = 2;
        if( TaskIsInCalMode)
        {
            numConvs = 1;
        }
        else
        {
            numConvs = 2;
        }

        for( int convIndex=0; convIndex<numConvs; convIndex++)
        {
            // Skip non-selected Converter in Verify Mode
            bool isSelectedConv = (Vrf_Selected_ConverterNum == convIndex+1);
            if( !TaskIsInCalMode && (Vrf_Selected_ConverterNum!=0) && !isSelectedConv)
            {
                continue;
            }

            // determine the sampling plan for the Converter
            sampleRate=sampleRates[convIndex]; 
            numSamples=numSampless[convIndex]; 

            // ------------------------------------------------------------------------------------
            // loop through FrequencyList to make the measurements (process the measurements later)
            // ------------------------------------------------------------------------------------
            unsigned int fIncr = 1;
            unsigned int fStart = 0;
            if( (TaskIsInCalMode==false) && (Vrf_SweepLO==true) )
            {
                fIncr = Vrf_SweepLO_Incr; // for Verify IF Frequency response don't do all IF frequencies
                fStart =  fIncr;
            }
            RAVEN_TRACE("numFreqs",  numFreqs)
            RAVEN_TRACE("fStart",  fStart)
            RAVEN_TRACE("fIncr",  fIncr)
            for( unsigned int fIndex = fStart; fIndex < numFreqs; fIndex += fIncr )
            {
                // allow for selecting an individual frequency (skip non-selected frequency numbers)
                bool isSelectedFreq = SelectedFreqNum == IntS((int)fIndex + 1);
                RAVEN_TRACE("isSelectedFreq",  isSelectedFreq)
                if(SelectedFreqNum != 0  && !isSelectedFreq)
                {
                    cout << "Skipping Freq " << IntS((int)fIndex + 1) << endl;
                    continue;
                }

                RAVEN_TRACE("--------------------------------------------------------Frequency(meas with Dig) fIndex",  fIndex)
                // determine the frequencies
                FloatS freqS = msrFreqsM1D[SITE_1][fIndex];
                double freq = freqS;

                FloatM1D freqM1D(numMsrPorts);
                freqM1D = double(freqS);  // each port is at the same frequency
                frequencyArrayM1D[fIndex] = freqM1D;
                RAVEN_TRACE("freqS",  freqS)

                //-----------------------------------------------
                // Determine Max Measure Input Level for the Path
                //-----------------------------------------------
                //FloatS maxMsrLevelS = maxMsrLevelS = RFDIAG.GetMeasureMaxLevel( msrpath, freqS, false, TaskIsInCalMode==false); // TODO: fix driver to get the correct level
                FloatS maxMsrLevelS = GetMeasureMaxLevel(path, freqS, false, !TaskIsInCalMode);          // TODO: fix driver to get the correct level
                RAVEN_TRACE("maxMsrLevelS",  maxMsrLevelS)

                if(using_sim)
                {
                    maxMsrLevelS = -45.0;
                }
                RAVEN_TRACE("maxMsrLevelS",  maxMsrLevelS)

                FloatM1D msrRFLevelsM1D(numMsrPorts);
                FloatM1D maxRFLevelsM1D(numMsrPorts);
                FloatM1D srcRFLevelsM1D(numMsrPorts);
                maxRFLevelsM1D = double(maxMsrLevelS);
                maxRFLevelsArrayM1D[fIndex] = maxRFLevelsM1D;

                //-----------------------------------------------
                // Determine Source Levels
                //-----------------------------------------------

                double msrRFLevel = double(maxMsrLevelS - RFBelowMaxMeasLevel_dB);
                RAVEN_TRACE("msrRFLevel",  msrRFLevel)

                double srcRFLevel = msrRFLevel - nom10dBThru; // nom10dBThru = 0.0 for incident
                RAVEN_TRACE("srcRFLevel",  srcRFLevel)

                if(srcRFLevel > maxSourceLevel) srcRFLevel = maxSourceLevel;
                srcRFLevelsM1D = srcRFLevel;
                RAVEN_TRACE("srcRFLevel",  srcRFLevel)
                RAVEN_TRACE("srcRFLevelsM1D",  srcRFLevelsM1D)

                //-----------------------------------------------
                // Get autocal loadboard thru magnitude factors
                //-----------------------------------------------

                FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
                if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) ) 
                {
                   // lv_s12MagsMiD is zero
                }
                else // Scalar or Reflected
                {
                   lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D);
                }
                RAVEN_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

                //-----------------------------------------------
                // Determine Measure Levels
                //-----------------------------------------------

                msrRFLevelsM1D = srcRFLevelsM1D + lb_s12MagsM1D;
                RAVEN_TRACE("msrRFLevelsM1D",  msrRFLevelsM1D)

                srcRFLevelsArrayM1D[fIndex] = srcRFLevelsM1D;
                msrRFLevelsArrayM1D[fIndex] = msrRFLevelsM1D;
                RAVEN_TRACE("srcRFLevelsM1D",  srcRFLevelsM1D)
                RAVEN_TRACE("msrRFLevelsArrayM1D[fIndex]",  msrRFLevelsArrayM1D[fIndex])
                RAVEN_TRACE("srcPorts",  srcPorts)
                RAVEN_TRACE("srcRFLevelsM1D",  srcRFLevelsM1D)
                RAVEN_TRACE("freqM1D",  freqM1D)

                // ----------
                // SetSource
                // ----------

                RAVEN_TRACE("RF.SetSource(srcPorts, srcRFLevelsM1D, freqM1D);",  "CALL")
                if(!using_sim) RF.SetSource(srcPorts, srcRFLevelsM1D, freqM1D);

                // ----------
                // SetMeasure
                // ----------

                RAVEN_TRACE("msrPorts",  msrPorts)
                RAVEN_TRACE("path",  path)
                RAVEN_TRACE("msrRFLevelsM1D[0]",  msrRFLevelsM1D[0])
                RAVEN_TRACE("freqS",  freqS)
                RAVEN_TRACE("nomLOOffsetFreq",  nomLOOffsetFreq)
                RFMeasureModeS rfSetMeasMode = RF_SCALAR;

                if( (rfMeasMode==RF_MEAS_SCALAR_PATH1_LOWEST_LVL) || (rfMeasMode==RF_MEAS_SCALAR_PATH2_LOW_LVL) || (rfMeasMode==RF_MEAS_SCALAR_PATH3_MID_LVL) 
                    || (rfMeasMode==RF_MEAS_SCALAR_PATH4_HIGH_LVL) || (rfMeasMode==RF_MEAS_SCALAR_PATH5_HIGHEST_LVL) )
                {
                    rfSetMeasMode =  RF_SCALAR;
                }
                else if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) )
                {
                    rfSetMeasMode =  RF_INCIDENT;
                }
                else if(rfMeasMode == RF_MEAS_REFLECTED_PATH1_HIGH_LVL)
                {
                    rfSetMeasMode =  RF_REFLECTED;
                }
                else
                {
                    rfSetMeasMode =  RF_SCALAR;
                }
                RAVEN_TRACE("rfSetMeasMode",  rfSetMeasMode)

                // Cal Mode measure conditions
                loOffsetFreq = nomLOOffsetFreq; 
                ifFilterTypeS = RF_FILTER_LOW_PASS; // RFFilterTypeS
                ifFilterFreq = 45.0e6;
                digFilterTypeS = DSP_FILTER_BYPASS; //DSPFilterTypeS
                digFilterFreqS = 800.0e6;

                // Verify Mode measure conditions
                if(TaskIsInCalMode==false)
                {
                    RAVEN_TRACE("comboIFFilter",  comboIFFilter)
                    RAVEN_TRACE("comboDigFilter",  comboDigFilter)
                    if(comboIFFilter==RF_PORT_FILTER_HP_180MHZ) // 180MHzHPF
                    {
                        ifFilterTypeS = RF_FILTER_HIGH_PASS;
                        ifFilterFreq = 180.0e6;
                    }
                    else if(comboIFFilter==RF_PORT_FILTER_BYPASS) // BYPASS
                    {
                        ifFilterTypeS = RF_FILTER_NONE;
                        ifFilterFreq = 800.0e6;
                    }
                    else if(comboIFFilter==RF_PORT_FILTER_LP_45MHZ) // 45MHzLPF
                    {
                        ifFilterTypeS = RF_FILTER_LOW_PASS;
                        ifFilterFreq = 45.0e6;
                    }

                    if(comboDigFilter==IF_DIG_BYPASS)
                    {
                        digFilterTypeS = DSP_FILTER_BYPASS;
                        digFilterFreqS = 800.0e6;
                    }
                    else if(comboDigFilter==IF_DIG_FLT_1)
                    {
                        digFilterTypeS = DSP_FILTER_BANDPASS;
                        digFilterFreqS = 150.0e6;
                    }
                    else if(comboDigFilter==IF_DIG_FLT_2)
                    {
                        digFilterTypeS = DSP_FILTER_BANDPASS;
                        digFilterFreqS = 300.0e6;
                    }

                    if( Vrf_SweepLO==true) // ie.. doing IF Frequency response
                    {
                        loOffsetFreq = ifFreqs[fIndex];
                        RAVEN_TRACE("Sweep loOffsetFreq",  loOffsetFreq)
                        double minFreq = gIFFilterArray[comboIndex].minFreq;
                        double cutoffFreq = gIFFilterArray[comboIndex].cutoffFreq;
                        if( loOffsetFreq<minFreq || loOffsetFreq>cutoffFreq )
                        {
                            RAVEN_TRACE("Skipping LO Freq outside of Verify Band",  "Continue")
                            continue;
                        }
                    }
                    else // RF Frequency sweeps with LO set to the value selected here for the FilterComboNum or CharParam input frequency
                    {
                        if(Vrf_LOfreq<0.001)
                        {
                            loOffsetFreq = nomLOOffsetFreqs[Vrf_Selected_FilterComboNum-1];
                            RAVEN_TRACE("Reference loOffsetFreq",  loOffsetFreq)
                        }
                        else
                        {
                            loOffsetFreq = Vrf_LOfreq;
                            RAVEN_TRACE("CharParam loOffsetFreq",  loOffsetFreq)
                        }
                    }

                }  // if VerifyMode
                
 
                // ------------
                // SetDigitizer
                // ------------

                if( TaskIsInCalMode==true || (TaskIsInCalMode==false && SelectedDig>0) )
                {
                    if(ExpandedDatalog) cout << "                                      SetDigitizer " << sampleRate << " " <<  numSamples << " " <<  digFilterTypeS << " " <<  digFilterFreqS << endl;
                    RAVEN_TRACE("convIndex",  convIndex)
                    RAVEN_TRACE("sampleRate",  sampleRate)
                    RAVEN_TRACE("numSamples",  numSamples)
                    RAVEN_TRACE("digFilterTypeS",  digFilterTypeS)
                    RAVEN_TRACE("digFilterFreqS",  digFilterFreqS)
                    RAVEN_TRACE("precision",  precision)
                    RAVEN_TRACE("NumAvgs",  NumAvgs)
                    RAVEN_TRACE("RF.SetDigitizer(msrPorts, sampleRate, numSamples, digFilterTypeS, digFilterFreqS, precision, NumAvgs, RF_AVERAGE_UTP, 1, false);",  "CALL")
                    if(!using_sim) RF.SetDigitizer(msrPorts, sampleRate, numSamples, digFilterTypeS, digFilterFreqS, precision, NumAvgs, RF_AVERAGE_UTP, 1, false);
                }
                               
                // --------------
                // SetMeasureUser
                // --------------

                if(ExpandedDatalog)
                {
                    cout << "                                      SetMeasureUser " << path << " " << rfSetMeasMode << " " <<  msrRFLevelsM1D << " " << freqS << " " << loOffsetFreq << " " << ifFilterTypeS << " " << ifFilterFreq << endl;
                }
                RAVEN_TRACE("msrRFLevelsM1D[0]",  msrRFLevelsM1D[0])
                RAVEN_TRACE("freqS",  freqS)
                RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)
                RAVEN_TRACE("ifFilterTypeS",  ifFilterTypeS)
                RAVEN_TRACE("ifFilterFreq",  ifFilterFreq)
                //if(TaskIsInCalMode)
                //{
                    RAVEN_TRACE("RFDIAG.SetMeasureUser(msrPorts, path, rfSetMeasMode, msrRFLevelsM1D[0], freqS, loOffsetFreq, ifFilterTypeS, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN );",  "CALL")
                    if(!using_sim) RFDIAG.SetMeasureUser(msrPorts, path, rfSetMeasMode, msrRFLevelsM1D[0], freqS, loOffsetFreq, ifFilterTypeS, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN );
                //}
                //else
                //{
                //    RAVEN_TRACE("RF.SetMeasureUser(msrPorts, rfSetMeasMode, msrRFLevelsM1D[0], freqS, loOffsetFreq, ifFilterTypeS, ifFilterFreq, UTL_VOID );",  "CALL")
                //    if(!using_sim) RF.SetMeasureUser(msrPorts, rfSetMeasMode, msrRFLevelsM1D[0], freqS, loOffsetFreq, ifFilterTypeS, ifFilterFreq, UTL_VOID );
                //}

                


                // ----------
                // Prepare
                // ----------

                RAVEN_TRACE("RF.Prepare();",  "CALL")
                if(!using_sim) RF.Prepare();
                TIME.Wait((fIndex == 0) ? SourceDelay : FrequencyDelay);

                if(RFDumpTrace)
                {
                    int numBricks = RFDIAG.GetNumBricks();
                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ msrPorts=" << msrPorts << " @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                    for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
                }

                // Add Read Delay specified in Setup task, zero otherwise
                DoDebugReadDelay();

                // ------------
                // StartMeasure
                // ------------

                RAVEN_TRACE("RF.StartMeasure(msrPorts);",  "CALL")
                if(!using_sim) RF.StartMeasure(msrPorts);

                // ----------
                // ReadPower
                // ----------

                RAVEN_TRACE("RF.ReadPower(msrPorts, digRFRdgsM1D, msrRFLevelsM1D);", "CALL")
                if(!using_sim) 
                {
                    RF.ReadPower(msrPorts, digRFRdgsM1D, msrRFLevelsM1D);
                }
                else
                {
                    digRFRdgsM1D = msrRFLevelsM1D;
                }
                RAVEN_TRACE("digRFRdgsM1D",  digRFRdgsM1D)

                digRFRdgsArrayM1D[fIndex] = digRFRdgsM1D;
                RAVEN_TRACE("fIndex",  fIndex)
                RAVEN_TRACE("digRFRdgsArrayM1D[fIndex] ",  digRFRdgsArrayM1D[fIndex])

                // check overrangeM1D
                BoolM1D overrangeM1D;
                if(!using_sim && SelectedDig!=0) RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID); // SelectedDig == 0 is detector
                if( overrangeM1D.AnyEqual(true) && !using_sim && SelectedDig!=0 ) 
                {
                    int overRangeCount = 0;
                    for( int i = 0; i < overrangeM1D.GetSize(); ++i )
                    {
                        if(overrangeM1D[i] == true) ++overRangeCount;
                    }
                    //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                    cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
                }

                // measure time domain for expanded datalog
                if( ExpandedDatalog)
                {
                    FloatM2D time_domain; 
                    if( !using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
                    cout << "                                      time_domain = " << time_domain << endl;
                }

                // ----------
                // ReadDetector
                // ----------

                // determine the brick and module
                RF_BRICK brick = RF_BRICK_NONE;
                RF_MODULE module = RF_MODULE_NONE;
                GetBrickAndModule(msrPorts, brick, module);

                FloatS detVS = 0.0;
                FloatS loopDelayS = DetectorDelay;
                int detAvgNum = 16;
                for( int a = 0; a < detAvgNum; a++ )
                {
                    if(a > 0) loopDelayS = 0.0e-3;
                    FloatS detV = 0.0;  // in sim the detV will be zero
                    if( !using_sim) 
                        detV = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, loopDelayS);
                    if(RavenTrace) cout << "detV[" << a << "]=" << detV << endl;
                    detVS += detV;
                }
                detVS /= (double)detAvgNum;
                RAVEN_TRACE("detVS",  detVS)

                FloatM1D detVRdgsM1D(numMsrPorts, (double)detVS);
                RAVEN_TRACE("detVRdgsM1D",  detVRdgsM1D)

                detVArrayM1D[fIndex] = detVRdgsM1D;
                RAVEN_TRACE("detVArrayM1D",  detVArrayM1D)

                // ----------------
                // Read Time Domain
                // ----------------

                if(SelectedDig>0) // trap in debugger and look at data
                {
                    int numSamples = 4096; //igN*capturesPerFreq*NumFreqs
                    FloatM2D dataM2D; // (numMsrPorts,numSamples, 0.0);
                                      //FloatM2D simM2D;(numMsrPorts, numSamples, 0.0);
                    if(!using_sim) RF.ReadTimeDomain(msrPorts, RF_DATA_RAW, dataM2D, UTL_VOID);
                    RAVEN_TRACE("Time Domain: dataM2D",  dataM2D)

                    // Read and Plot Time Domain and Frequency Domain when a single port and frequency are specified
                    StringS condStr = "RF SelectedPort" + SelectedPort.GetText() + " SelectedFreqNum" + SelectedFreqNum.GetText();
                    UnsignedS converterOption = 0;
                    if(!using_sim) ReadTimeAndFreqDomainAndPlot(SelectedPort!=0 && SelectedFreqNum!=0 && EnableSelectedPortFreqDSPPlot && isSelectedPort && isSelectedFreq, msrPorts, condStr);
                }

                //----------
                // Calculate
                //----------

                // Determine Corrected RF Source Levels
                FloatM1D correctedSrcRFLevelsM1D(numMsrPorts);
                unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>((freqS - RAVENBase::minFrequency) / 1.0e6));
                if(mHzNum > RAVENBase::numFreqSteps)	mHzNum = RAVENBase::numFreqSteps;
                RAVEN_TRACE("mHzNum",  mHzNum)

                for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // Get the Corrected Source level for each Port
                    PinM srcPort = srcPorts[pinIndex];
                    unsigned int srcPortNum = GetChanFromPinM(srcPort); if(srcPortNum < 1 || srcPortNum > 16) srcPortNum = 1;
                    int srcLevelNum = (int)(srcRFLevelsM1D[SITE_1][pinIndex]);

                    if(RavenTrace)	cout << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << srcLevelNum << ");" << endl;

                    FloatM correctedSrcLevel = GetScaSrcRefTable(srcPortNum, mHzNum, srcLevelNum);
                    RAVEN_TRACE("correctedSrcLevel",  correctedSrcLevel)

                    correctedSrcRFLevelsM1D.SetValue(pinIndex, correctedSrcLevel);
                }

                // Get autocal loadboard thru magnitude factors
                if(  !( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) )  ) 
                    lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D);
                RAVEN_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

                // Calculate the Corrected Measure Input Level
                FloatM1D correctedMsrRFLevelsM1D(numMsrPorts);
                if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) )
                {
                   correctedMsrRFLevelsM1D = correctedSrcRFLevelsM1D;
                }
                else
                {
                   correctedMsrRFLevelsM1D = correctedSrcRFLevelsM1D + lb_s12MagsM1D;
                }
                RAVEN_TRACE("correctedSrcRFLevelsM1D",  correctedSrcRFLevelsM1D)
                RAVEN_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)
                RAVEN_TRACE("correctedMsrRFLevelsM1D = correctedSrcRFLevelsM1D + lb_s12MagsM1D",  correctedMsrRFLevelsM1D)

                // calculate Digitizer Gain Cal Factors
                FloatM1D digGainFactorsM1D(numMsrPorts);
                digGainFactorsM1D = digRFRdgsM1D - correctedMsrRFLevelsM1D; // dBm
                RAVEN_TRACE("digRFRdgsM1D",  digRFRdgsM1D)
                RAVEN_TRACE("digGainFactorsM1D = digRFRdgsM1D - correctedMsrRFLevelsM1D",  digGainFactorsM1D)

                //-------
                // Limits
                //-------
                
                //Get the Digitzer Gain cal factor limits at this frequency
                FloatS dlogTarget = 0.0;
                FloatS dlogLoLim = -100.0;
                FloatS dlogHiLim = +100.0;
                RAVEN_TRACE("GetTaskLimitsDigitizer(dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim, path, freqS);",  "CALL")
                GetTaskLimitsDigitizer(rfMeasMode, dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim, path, freqS);

                // Handle Simulation
                if(using_sim)
                {
                    digGainFactorsM1D = ((double)(dlogTarget));
                    RAVEN_TRACE("SIM digGainFactorsM1D",  digGainFactorsM1D)
                }

                //--------
                // Datalog
                //--------

                // Loop through the Ports and Datalog Cal Factors
                StringS dlogComment = "";
                for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // datalog each port
                    PinM dlogPort = msrPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 16) dlogPortNum = 0;
                    unsigned int dlogTestID = 0;
                    if( Vrf_SweepLO==true)
                        dlogTestID = GetDlogTestID(0, convIndex, comboIndex, (unsigned int)path, SelectedDig, 0, 0, 0, fIndex); // IFF
                    else
                        dlogTestID = GetDlogTestID(0, convIndex, comboIndex, (unsigned int)path, SelectedDig, 0, 0, 0, mHzNum); // RF
                    RAVEN_TRACE("dlogTestID",  dlogTestID)

                    double dlogValue = digGainFactorsM1D[SITE_1][pinIndex];
                    FloatS maxMsrLevelS = maxRFLevelsM1D[SITE_1][pinIndex];
                    FloatS srclevelS = srcRFLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedSrcS = correctedSrcRFLevelsM1D[SITE_1][pinIndex];

                    FloatS lb_s12MagS = lb_s12MagsM1D[SITE_1][pinIndex];
                    FloatS msrlevelS = msrRFLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedMsrS = correctedMsrRFLevelsM1D[SITE_1][pinIndex];
                    FloatS digRdgS = digRFRdgsM1D[SITE_1][pinIndex];
                    FloatS detVS = detVRdgsM1D[SITE_1][pinIndex];
                    FloatS detNomPwrS = (detVS - 0.6) / (-0.025);

                    FloatS loOffsetFreqS = loOffsetFreq; //1.101e6;
                    FloatS ifFilterFreqS = ifFilterFreq; //45e6; 
                    StringS descriptionS = (SelectedDig>0) ? "GainDigCalFactor" : "GainDetCalFactor";
                    if( TaskIsInCalMode==false)
                    {
                        descriptionS += " FC" + Vrf_Selected_FilterComboNum.GetText();
                    }
                    GetDlogComment(rfMeasMode, dlogComment, descriptionS, path, fIndex+1, freqS, loOffsetFreqS, UnsignedS(ifFilterTypeS), ifFilterFreqS, sampleRate, numSamples, UnsignedS(digFilterTypeS), digFilterFreqS, msrRFLevelsM1D[SITE_1][0], SelectedDig);

                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                  dlogPort,
                                                  dlogValue,
                                                  dlogTarget,
                                                  dlogLoLim,
                                                  dlogHiLim,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DB,
                                                  dlogComment,
                                                  3,
                                                  STDF_RATIO_LINEAR);

                    // show additional info in Factory Mode
                    if(ExpandedDatalog==true || thisPass==false)
                    {
                        StringS dlogMessage =
                             StringS("                                      Max Path Level     = ") + maxMsrLevelS.GetText() + StringS(" dBm\n")
                           + StringS("                                      Sourced Level      = ") + srclevelS.GetText() + StringS(" dBm\n")
                           + StringS("                                      Source Corrected   = ") + correctedSrcS.GetText() + StringS(" dBm\n")
                           + StringS("                                      ALB 10dB Thru      = ") + lb_s12MagS.GetText() + StringS(" dBm\n")
                           + StringS("                                      Input Level        = ") + correctedMsrS.GetText() + StringS(" dBm\n")
                           + StringS("                                      Detector Voltage   = ") + detVS.GetText() + StringS(" V\n")
                           + StringS("                                      Detector Nom Power = ") + detNomPwrS.GetText() + StringS(" dBm\n")
                           + StringS("                                      Digitizer Reading  = ") + digRdgS.GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    // Collect the digitizer plot data
                    IntS pathIndex = (IntS)path - 1;
                    RAVEN_TRACE("pathIndex", pathIndex)

                     if( (useDebugFreq) || ((!TaskIsInCalMode && Vrf_SweepLO)) )
                     {
                         // For debug, all of the measurements were made at the same frequency (DebugFreq)
                         if(useDebugFreq)
                         {
                             DigGainPathPlotArray[0][fIndex] = double(fIndex + 1);       // x-axis RF frequency number
                         }
                         else
                         {
                             DigGainPathPlotArray[0][fIndex] = ifFreqs[fIndex];       // x-axis IF frequency 
                         }
                         DigGainPathPlotArray[dlogPortNum][fIndex] = dlogValue;         // y-axis dig digRdgS factor
                         DigGainPathPlotArray[gPlotArrayWidth - 2][fIndex] = double(dlogLoLim);  // x-axis frequency
                         DigGainPathPlotArray[gPlotArrayWidth - 1][fIndex] = double(dlogHiLim);  // x-axis frequency
                     }
                    else
                    {
                        // The array has 4500 possible mHzindexes so there will be a place for each possible frequency
                        int freqLegend0 = 0;
                        DigGainPathPlotArray[freqLegend0][mHzNum] = double(freqS);  // x-axis frequency
                        DigGainPathPlotArray[dlogPortNum][mHzNum] = dlogValue;        // y-axis dig digRdgS factor
                        DigGainPathPlotArray[gPlotArrayWidth - 2][mHzNum] = double(dlogLoLim);  // x-axis frequency
                        DigGainPathPlotArray[gPlotArrayWidth - 1][mHzNum] = double(dlogHiLim);  // x-axis frequency
                    }

                    // save cal digGainFactorsM1D
                    RAVEN_TRACE("TaskIsInCalMode", TaskIsInCalMode)
                    if(TaskIsInCalMode == true)
                    {
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_RF_PATH_GAIN;
                        RAVEN_TRACE("factorTypeS", factorTypeS)
                        RAVEN_TRACE("dlogPortNum", dlogPortNum)
                        RAVEN_TRACE("dlogValue", dlogValue)
                        RAVEN_TRACE("pRAVENCalObj->Set( factorTypeS, dlogPortNum, rfReceivePathKey,0,0,0,0,0,0,freq, &dlogValue);", "CALL")
                        //cout<< "pRAVENCalObj->Set( "<< dlogPortNum  << ", " << path << " ,0,0,0,0,0,0, " << freq << ", " << dlogValue << "); "<<endl;
                        pRAVENCalObj->Set(factorTypeS, dlogPortNum, path, 0, 0, 0, 0, 0, 0, freq, &dlogValue);
                    }

                    // Zero out all IF and IFF calfactors in order to switch to  Verify Mode with out running IF and IFF Cal.
                    if(OverrideCalMode == 3)
                    {
                        // Zero IF Path
                        RF_PORT_FILTER filter = RF_PORT_FILTER_BP_1MHZ;
                        RF_DSA dsaCode = RF_DSA_0_00_dB;
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN;
                        double zero = 0.0;
                        RAVEN_TRACE("pRAVENCalObj->Set(RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, dlogPortNum, filter, dsaCode, 0, 0, 0, 0, 0, 0.0, &zero);", "CALL")
                        pRAVENCalObj->Set(factorTypeS, dlogPortNum, filter, dsaCode, 0, 0, 0, 0, 0, 0.0, &zero);

                        // Zero IF Dig
                        UnsignedS digOption = 1;
                        UnsignedS convIndex = 0;
                        UnsignedS digIndex = RFDIAG.DigOptionToDigIndex( (RFPortS)dlogPortNum, digOption);
                        factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN;
                        RAVEN_TRACE("pRAVENCalObj->Set(RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, dlogPortNum, digIndex, convIndex + 1, 0, 0, 0, 0, 0, 0.0, &zero);", "CALL")
                        pRAVENCalObj->Set(factorTypeS, dlogPortNum, digIndex, convIndex + 1, 0, 0, 0, 0, 0, 0.0, &zero);

                        // Zero IFF
                        factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN;
                        IF_DIG_FILTER digfilter = IF_DIG_BYPASS;
                        double incFreq = 16.0e3;
                        double ifFreq = (double)((int)((nomLOOffsetFreq) / incFreq)) * incFreq;
                        RAVEN_TRACE("pRAVENCalObj->Set(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, dlogPortNum, filter, digIndex, digfilter + 1, convIndex + 1, 0, 0, 0, ifFreq, &zero);", "CALL")
                        pRAVENCalObj->Set(factorTypeS, dlogPortNum, filter, digIndex, digfilter + 1, convIndex + 1, 0, 0, 0, ifFreq, &zero);
                    }

                } // for( unsigned int pinIndex=0

                // Check for reset until generic datalogger or system throws an exception
                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();

                RAVEN_TRACE("Next Frequency ", "")

            } // for( fIndex  process digitizer gain

            pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of frequencies

        } // for( int convIndex=0

        RAVEN_TRACE("Next Path", "")

        // Save a block of cal digGainFactorsM1D
        if(TaskIsInCalMode == true)
        {
            RAVEN_TRACE("pRAVENCalObj->Save(false);", "CALL")
            pRAVENCalObj->Save(false);
        }

        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer

        RAVEN_TRACE("Next Ports ", "")

        // Set RF Hardware to a know default condition
        // SPR175917 if( !using_sim) ResetMuxesAndPorts();

    } // for( RFCalPortFreqList

    //--------------------------------------
    // Save a block of cal digGainFactorsM1D
    //--------------------------------------

    if(TaskIsInCalMode == true)
    {
        cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        pRAVENCalObj->Save(false);
        cout << "Done: Saving Calfactors to Temp Calfile " << endl << endl;
    }

    // Leave the AutoCalLoadBoard open for the next task.  It will be closed in RAVENCalCleanup
    //if( RAVENBase::GroupLbStatus==false) LbStatus = RF.CloseAutoCalLoadBoard();

    // pRAVENCalObj->DumpCalfactorMaps(); // enabled by environment variable RAVEN_DEBUG_CALOBJECT

    //-----
    // Plot
    //-----

    StringS plotFileNameS = "CalRAVEN_RF_DigGainDefault";
    StringS plotTitleS = " Cal RAVEN RF DigGain Default";
    StringS RF_IFF_Str = (Vrf_SweepLO==false) ? "RF" : "IFF";

    if( TaskIsInCalMode ) // Cal Mode
    {
        switch( rfMeasMode )
        {
        case RF_MEAS_SCALAR_PATH1_LOWEST_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainScalarPath1LowestLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain ScalarPath1 Lowest Level";
            break;
        case RF_MEAS_SCALAR_PATH2_LOW_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainScalarPath2LowLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain ScalarPath2 Low Level";
            break;
        case RF_MEAS_SCALAR_PATH3_MID_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainScalarPath3MidLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain ScalarPath3 Mid Level";
            break;
        case RF_MEAS_SCALAR_PATH4_HIGH_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainScalarPath4HighLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain ScalarPath4 High Level";
            break;
        case RF_MEAS_SCALAR_PATH5_HIGHEST_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainScalarPath5HighestLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain ScalarPath5 Highest Level";
            break;
        case RF_MEAS_INCIDENT_PATH3_HIGH_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath3HighLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain IncidentPath3 High Level";
            break;
        case RF_MEAS_INCIDENT_PATH2_MID_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath2MidLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain IncidentPath2 Mid Level";
            break;
        case RF_MEAS_INCIDENT_PATH1_LOW_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath1LowLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain IncidentPath1 Low Level";
            break;
        case RF_MEAS_REFLECTED_PATH1_HIGH_LVL:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainReflectedHighLevel";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain Reflected High Level";
            break;
        default:
            plotFileNameS = "CalRAVEN_"+RF_IFF_Str+"_DigGainDefault";
            plotTitleS = " Cal RAVEN "+RF_IFF_Str+" DigGain Default";
            break;
        }
    }
    else // Verify Mode
    {
        switch( rfMeasMode )
        {
        case RF_MEAS_SCALAR_PATH1_LOWEST_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainScalarPath1_LowestLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain ScalarPath1 LowestLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_SCALAR_PATH2_LOW_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainScalarPath2_LowLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain ScalarPath2 LowLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_SCALAR_PATH3_MID_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainScalarPath3_MidLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain ScalarPath3 MidLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_SCALAR_PATH4_HIGH_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainScalarPath4_HighLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain ScalarPath4 HighLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_SCALAR_PATH5_HIGHEST_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainScalarPath5_HighestLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain ScalarPath5 HighestLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_INCIDENT_PATH3_HIGH_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath3_HighLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain IncidentPath3 HighLevel Filter Combo"  + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_INCIDENT_PATH2_MID_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath2_MidLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain IncidentPath2 MidLevel Filter Combo"  + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_INCIDENT_PATH1_LOW_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainIncidentPath1_LowLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain IncidentPath1 LowLevel Filter Combo"  + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        case RF_MEAS_REFLECTED_PATH1_HIGH_LVL:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainReflected HighLevel_Combo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain Reflected HighLevel Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        default:
            plotFileNameS = "VrfRAVEN_"+RF_IFF_Str+"_DigGainDefaultCombo" + Vrf_Selected_FilterComboNum.GetText() + "_Dig" + SelectedDig.GetText();
            plotTitleS = " Verify RAVEN "+RF_IFF_Str+" DigGain Default Filter Combo" + Vrf_Selected_FilterComboNum.GetText() + " Dig" + SelectedDig.GetText();
            break;
        }
    }

    // Plot Digitizer Gain CalFactors
    PlotFloatS2DArray(DigGainPathPlotArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                      plotFileNameS.GetText(),                       // plotFileName,
                      plotTitleS.GetText(),                          // plotTitle,
                      StringS("Frequency(Hz)"),                      // XLabel,
                      (TaskIsInCalMode) ? StringS("Factor(dB)") : StringS("Error(dB)"),  // YLabel,
                      SystemIdentificationString,                    // Series Description
                      StringS("RAVEN_"),                             // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlots);               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlots
                                                                     // Statistic
    if(useDebugFreq == true && EnablePlots == true)
    {
        StatisticsOfFloatS2DArray(DigGainPathPlotArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
    }

    RAVEN_TRACE("RAVENCalScalarMeasureRF::Calibrate",  "EXIT")
}

void RAVENCalScalarMeasureRF::TaskCleanup(bool is_reset)    // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::TaskCleanup",  "ENTER")
    RAVEN_TRACE("is_reset",  is_reset)

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    RAVEN_TRACE("PreviousCalMode",  PreviousCalMode)

    RAVEN_TRACE("pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);",  "CALL")
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // Minimize Memory Usage
    DigGainPathPlotArray.Resize( 1, 1);

    DSP.DeleteAllWaveforms();

    RAVEN_TRACE("RAVENCalScalarMeasureRF::TaskCleanup",  "EXIT")

}

void RAVENCalScalarMeasureRF::UpdateCharParams()            // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalSetup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RAVEN_TRACE("RAVENCalSetup::UpdateCharParams", "EXIT")
}


bool RAVENCalScalarMeasureRF::GetTaskLimitsDigitizer(                       // will return true if found
   RF_MEAS_MODE rfmode,
   UTL::FloatS& Expected,              // Expected value
   UTL::FloatS& LoLimit,               // Low limit returned value
   UTL::FloatS& HiLimit,               // High limit returned value
   const UTL::FloatS& ExDef,           // Expect default value
   const UTL::FloatS& LoDef,           // Low default value
   const UTL::FloatS& HiDef,           // High default value
   RF_RCV_PATH path,                   // path enum
   const UTL::FloatS& freq             // frequency Hz
   )
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetTaskLimitsDigitizer",  "ENTER")
       bool rtnBool = false;

    if(TaskIsInCalMode)
    {
        switch( rfmode )
        {
        case RF_MEAS_SCALAR_PATH1_LOWEST_LVL:
            rtnBool = GetPWLTaskLimits("CFDigScalarLowestLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH2_LOW_LVL:
            rtnBool = GetPWLTaskLimits("CFDigScalarLowLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH3_MID_LVL:
            rtnBool = GetPWLTaskLimits("CFDigScalarMidLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH4_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("CFDigScalarHighLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH5_HIGHEST_LVL:
            rtnBool = GetPWLTaskLimits("CFDigScalarHighestLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH3_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("CFDigIncidentHighLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH2_MID_LVL:
            rtnBool = GetPWLTaskLimits("CFDigIncidentMidLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH1_LOW_LVL:
            rtnBool = GetPWLTaskLimits("CFDigIncidentLowLevel_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_REFLECTED_PATH1_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("CFDigReflected_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        default:
            rtnBool = false; // shouldn't get here
            break;
        }    
    }
    else // Verify Mode
    {
        switch( rfmode )
        {
        case RF_MEAS_SCALAR_PATH1_LOWEST_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH2_LOW_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH3_MID_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH4_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_SCALAR_PATH5_HIGHEST_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH3_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigIncident_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH2_MID_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigIncident_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_INCIDENT_PATH1_LOW_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigIncident_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case RF_MEAS_REFLECTED_PATH1_HIGH_LVL:
            rtnBool = GetPWLTaskLimits("ErrDigReflected_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        default:
            rtnBool = GetPWLTaskLimits("ErrDigScalar_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        }        
    }

    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetTaskLimitsDigitizer",  "EXIT")

    return( rtnBool );
} // GetTaskLimitsDigitizer()




void RAVENCalScalarMeasureRF::GetDlogComment(RF_MEAS_MODE rfmode,
                                             UTL::StringS& dlogComment,          // returned with Description, path, and frequency in the string
                                             const UTL::StringS& description,    // Describe the test
                                             RF_RCV_PATH path,                   // path enum
                                             const UnsignedS freqNum,            // frequency number (1 based)
                                             const UTL::FloatS& freq,            // frequency Hz
                                             const UTL::FloatS &loOffsetFreq, 
                                             const UTL::UnsignedS &ifFilterTypeS, 
                                             const UTL::FloatS &ifFilterFreq, 
                                             const UTL::FloatS &sampleRate, 
                                             const UTL::UnsignedS &numSamples, 
                                             const UTL::UnsignedS &digFilterTypeS, 
                                             const UTL::FloatS &digFilterFreqS, 
                                             const UTL::FloatS& msrlevelS,       // msrlevelS in dBm
                                             const UTL::IntS& selectedDigS        
                                             )

{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetDlogComment",  "ENTER")
    RAVEN_TRACE( "description", description)
    RAVEN_TRACE( "path", path)
    RAVEN_TRACE( "freq", freq)
    RAVEN_TRACE( "msrlevelS", msrlevelS)

    StringS calMode = "";
    if(TaskIsInCalMode==false)
    {
        calMode = "Vrf Msr RF Error ";
    }
    else
    {
        calMode = "Cal Msr RF Factor ";
    }

    StringS convStrS = "";
    if( sampleRate<250.0e6)
    {
        convStrS = " ADC1 ";
    }
    else
    {
        convStrS = " ADC2 ";
    }

    StringS rfModeStrS = " ScalarHiLevel";
    if(rfmode==RF_MEAS_SCALAR_PATH1_LOWEST_LVL)
    {
        rfModeStrS = " ScalarPath1LowestLevel";
    }
    else if(rfmode==RF_MEAS_SCALAR_PATH2_LOW_LVL)
    {
        rfModeStrS = " ScalarPath2LowLevel";
    }
    else if(rfmode==RF_MEAS_SCALAR_PATH3_MID_LVL)
    {
        rfModeStrS = " ScalarPath3MidLevel";
    }
    else if(rfmode==RF_MEAS_SCALAR_PATH4_HIGH_LVL)
    {
        rfModeStrS = " ScalarPath4HighLevel";
    }
    else if(rfmode==RF_MEAS_SCALAR_PATH5_HIGHEST_LVL)
    {
        rfModeStrS = " ScalarPath5HighestLevel";
    }
    else if(rfmode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL)
    {
        rfModeStrS = " IncidentPath3HiLevel";
    }
    else if(rfmode==RF_MEAS_INCIDENT_PATH2_MID_LVL)
    {
        rfModeStrS = " IncidentPath2MidLevel";
    }
    else if(rfmode==RF_MEAS_INCIDENT_PATH1_LOW_LVL)
    {
        rfModeStrS = " IncidentPath1LoLevel";
    }
    else if(rfmode==RF_MEAS_REFLECTED_PATH1_HIGH_LVL)
    {
        rfModeStrS = " ReflectPath";
    }

    StringS digStrS = "";
    if( selectedDigS==0)
    {
        digStrS = " Det";
    }
    else if(selectedDigS>0)
    {    
        digStrS = " Dig" + selectedDigS.GetText() + convStrS + StringS(" DigFlt") + digFilterTypeS.GetText() + StringS("(") + digFilterFreqS.GetText() + StringS(")")
                     + StringS(" Dig(") + sampleRate/1.0e6 + StringS("MHz") + StringS(",") + numSamples + StringS(")");
    }
    FloatS freqMhz = (freq ) / 1.0e6;
    dlogComment  = 	calMode 
       + description
       + rfModeStrS
       + StringS("(path") + UnsignedS(path).GetText() + StringS(")") 
       + StringS(" IFFlt") + ifFilterTypeS.GetText() + StringS("(") + (ifFilterFreq/1.0e6).GetText() + StringS("MHz)") 
       + StringS(" LO=") + (loOffsetFreq/1.0e6).GetText() + StringS("MHz")
       + digStrS
       + StringS(" Lvl=") + msrlevelS.GetText() + StringS("dBm")
       + StringS(" F") + freqNum.GetText() + StringS("=") + (freqMhz/1.0e3).GetText() + StringS("GHz");

    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetDlogComment",  "EXIT")
} // GetDlogComment()


void RAVENCalScalarMeasureRF::GetTaskParameters()
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetTaskParameters",  "ENTER")

    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetTaskParameters",  "EXIT")
} // GetTaskParameters


void RAVENCalScalarMeasureRF::GetCharParameters()
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetCharParameters",  "ENTER")

    GetCharParameter("EnablePlots", EnablePlots);
    GetTaskParameter("EnablePlots", EnablePlots, EnablePlots);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnablePlots = " << EnablePlots << endl; 
    RAVEN_TRACE("EnablePlots = ",  EnablePlots)

    GetCharParameter("EnableSelectedPortFreqDSPPlot", EnableSelectedPortFreqDSPPlot);
    GetTaskParameter("EnableSelectedPortFreqDSPPlot", EnableSelectedPortFreqDSPPlot, EnableSelectedPortFreqDSPPlot);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableSelectedPortFreqDSPPlot = " << EnableSelectedPortFreqDSPPlot << endl;
    RAVEN_TRACE("EnableSelectedPortFreqDSPPlot = ",  EnableSelectedPortFreqDSPPlot)

    GetCharParameter("SelectedPort", SelectedPort);
    GetTaskParameter("SelectedPort", SelectedPort, SelectedPort);  // override if in xml file
    if(SelectedPort < 1 || SelectedPort > 16) SelectedPort = 0;
    if(ExpandedDatalog ) cout << "SelectedPort = " << SelectedPort << endl;
    RAVEN_TRACE("SelectedPort",  SelectedPort)

    GetCharParameter("SelectedFreqNum", SelectedFreqNum);
    GetTaskParameter("SelectedFreqNum", SelectedFreqNum, SelectedFreqNum);  // override if in xml file
    if(SelectedFreqNum < 0 ) SelectedFreqNum = 0;
    if(ExpandedDatalog ) cout << "SelectedFreqNum = " << SelectedFreqNum << endl;
    RAVEN_TRACE("SelectedFreqNum",  SelectedFreqNum)

    SelectedDig = 1;
    GetCharParameter("SelectedDig", SelectedDig);
    GetTaskParameter("SelectedDig", SelectedDig, SelectedDig);  // override if in xml file
    if(SelectedDig < 0 || SelectedDig > 8) SelectedDig = 1;
    if(ExpandedDatalog ) cout << "SelectedDig = " << SelectedDig << endl;
    RAVEN_TRACE("SelectedDig",  SelectedDig)

    GetCharParameter("EnableScalarHighestLevelCal", EnableScalarHighestLevelCal);
    GetTaskParameter("EnableScalarHighestLevelCal", EnableScalarHighestLevelCal, EnableScalarHighestLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableScalarHighestLevelCal = " << EnableScalarHighestLevelCal << endl; 
    RAVEN_TRACE("EnableScalarHighestLevelCal",  EnableScalarHighestLevelCal)

    GetCharParameter("EnableScalarHighLevelCal", EnableScalarHighLevelCal);
    GetTaskParameter("EnableScalarHighLevelCal", EnableScalarHighLevelCal, EnableScalarHighLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableScalarHighLevelCal = " << EnableScalarHighLevelCal << endl; 
    RAVEN_TRACE("EnableScalarHighLevelCal",  EnableScalarHighLevelCal)

    GetCharParameter("EnableScalarMidLevelCal", EnableScalarMidLevelCal);
    GetTaskParameter("EnableScalarMidLevelCal", EnableScalarMidLevelCal, EnableScalarMidLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableScalarMidLevelCal = " << EnableScalarMidLevelCal << endl; 
    RAVEN_TRACE("EnableScalarMidLevelCal",  EnableScalarMidLevelCal)


    GetCharParameter("EnableScalarLowLevelCal", EnableScalarLowLevelCal);
    GetTaskParameter("EnableScalarLowLevelCal", EnableScalarLowLevelCal, EnableScalarLowLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableScalarLowLevelCal = " << EnableScalarLowLevelCal << endl; 
    RAVEN_TRACE("EnableScalarLowLevelCal",  EnableScalarLowLevelCal)

    GetCharParameter("EnableScalarLowestLevelCal", EnableScalarLowestLevelCal);
    GetTaskParameter("EnableScalarLowestLevelCal", EnableScalarLowestLevelCal, EnableScalarLowestLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableScalarLowestLevelCal = " << EnableScalarLowestLevelCal << endl; 
    RAVEN_TRACE("EnableScalarLowestLevelCal",  EnableScalarLowestLevelCal)

    GetCharParameter("EnableIncidentHighLevelCal", EnableIncidentHighLevelCal);
    GetTaskParameter("EnableIncidentHighLevelCal", EnableIncidentHighLevelCal, EnableIncidentHighLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableIncidentHighLevelCal = " << EnableIncidentHighLevelCal << endl; 
    RAVEN_TRACE("EnableIncidentHighLevelCal",  EnableIncidentHighLevelCal)

    GetCharParameter("EnableIncidentMidLevelCal", EnableIncidentMidLevelCal);
    GetTaskParameter("EnableIncidentMidLevelCal", EnableIncidentMidLevelCal, EnableIncidentMidLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableIncidentMidLevelCal = " << EnableIncidentMidLevelCal << endl; 
    RAVEN_TRACE("EnableIncidentMidLevelCal",  EnableIncidentMidLevelCal)

    GetCharParameter("EnableIncidentLowLevelCal", EnableIncidentLowLevelCal);
    GetTaskParameter("EnableIncidentLowLevelCal", EnableIncidentLowLevelCal, EnableIncidentLowLevelCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableIncidentLowLevelCal = " << EnableIncidentLowLevelCal << endl; 
    RAVEN_TRACE("EnableIncidentLowLevelCal",  EnableIncidentLowLevelCal)

    GetCharParameter("EnableReflectedCal", EnableReflectedCal);
    GetTaskParameter("EnableReflectedCal", EnableReflectedCal, EnableReflectedCal);  // override if in xml file
    if(ExpandedDatalog ) cout << "EnableReflectedCal = " << EnableReflectedCal << endl; 
    RAVEN_TRACE("EnableReflectedCal",  EnableReflectedCal)

    GetCharParameter("HighPrecision", HighPrecision);
    GetTaskParameter("HighPrecision", HighPrecision, HighPrecision);  // override if in xml file
    if(ExpandedDatalog ) cout << "HighPrecision = " << HighPrecision << endl; 
    RAVEN_TRACE("HighPrecision",  HighPrecision)

    GetCharParameter("NumAvgs", NumAvgs);
    GetTaskParameter("NumAvgs", NumAvgs, NumAvgs);  // override if in xml file
    if(ExpandedDatalog ) cout << "NumAvgs = " << NumAvgs << endl; 
    RAVEN_TRACE("NumAvgs",  NumAvgs)

    GetCharParameter("DebugFreq", DebugFreq);
    GetTaskParameter("DebugFreq", DebugFreq, DebugFreq);  // override if in xml file
    if( ExpandedDatalog) cout << "DebugFreq = " << DebugFreq <<  endl;
    RAVEN_TRACE("DebugFreq",  DebugFreq)

    GetCharParameter("NumDebugFreqs", NumDebugFreqs);
    GetTaskParameter("NumDebugFreqs", NumDebugFreqs, NumDebugFreqs);  // override if in xml file
    if( ExpandedDatalog) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;
    RAVEN_TRACE("NumDebugFreqs",  NumDebugFreqs)

    GetCharParameter("MsrLevelBelowMax", MsrLevelBelowMax);
    GetTaskParameter("MsrLevelBelowMax", MsrLevelBelowMax, MsrLevelBelowMax);  // override if in xml file
    if( ExpandedDatalog) cout << "MsrLevelBelowMax = " << MsrLevelBelowMax <<  endl;
    RAVEN_TRACE("MsrLevelBelowMax",  MsrLevelBelowMax)

    GetCharParameter("OverrideCalMode", OverrideCalMode);
    GetTaskParameter("OverrideCalMode", OverrideCalMode, OverrideCalMode);  // override if in xml file
    if(OverrideCalMode < 0 || OverrideCalMode > 2) OverrideCalMode = 0;
    if(ExpandedDatalog ) cout << "OverrideCalMode = " << OverrideCalMode << endl;
    RAVEN_TRACE("OverrideCalMode",  OverrideCalMode)

    // Override TaskIsInCalMode
    TaskIsInCalMode = true;
    if( (OverrideCalMode == 0) || (OverrideCalMode == 1) || (OverrideCalMode == 3) )
    {
        TaskIsInCalMode = true;
    }
    else if(OverrideCalMode == 2)
    {
        TaskIsInCalMode = false;
    }
    RAVEN_TRACE("TaskIsInCalMode",  TaskIsInCalMode)
    RAVEN_TRACE("TaskPass",  TaskPass)

    GetCharParameter("Vrf_LOfreq", Vrf_LOfreq);
    GetTaskParameter("Vrf_LOfreq", Vrf_LOfreq, Vrf_LOfreq);  // override if in xml file
    if(Vrf_LOfreq<0.0 ) Vrf_LOfreq=0.0;
    if(ExpandedDatalog ) cout << "Vrf_LOfreq = " << Vrf_LOfreq << endl;
    RAVEN_TRACE("Vrf_LOfreq",  Vrf_LOfreq)

    GetCharParameter("Vrf_SweepLO", Vrf_SweepLO);
    GetTaskParameter("Vrf_SweepLO", Vrf_SweepLO, Vrf_SweepLO);  // override if in xml file
    if(ExpandedDatalog ) cout << "Vrf_SweepLO = " << Vrf_SweepLO << endl;
    RAVEN_TRACE("Vrf_SweepLO",  Vrf_SweepLO)

    GetCharParameter("Vrf_Selected_FilterComboNum", Vrf_Selected_FilterComboNum);
    GetTaskParameter("Vrf_Selected_FilterComboNum", Vrf_Selected_FilterComboNum, Vrf_Selected_FilterComboNum);  // override if in xml file
    if( Vrf_Selected_FilterComboNum<1 || Vrf_Selected_FilterComboNum>5) Vrf_Selected_FilterComboNum=1;
    if(ExpandedDatalog ) cout << "Vrf_Selected_FilterComboNum = " << Vrf_Selected_FilterComboNum << endl;
    RAVEN_TRACE("Vrf_Selected_FilterComboNum",  Vrf_Selected_FilterComboNum)

    GetCharParameter("Vrf_Selected_ConverterNum", Vrf_Selected_ConverterNum);
    GetTaskParameter("Vrf_Selected_ConverterNum", Vrf_Selected_ConverterNum, Vrf_Selected_ConverterNum);  // override if in xml file
    if( Vrf_Selected_ConverterNum<0 || Vrf_Selected_ConverterNum>2) Vrf_Selected_ConverterNum=1;
    if(ExpandedDatalog ) cout << "Vrf_Selected_ConverterNum = " << Vrf_Selected_ConverterNum << endl;
    RAVEN_TRACE("Vrf_Selected_ConverterNum",  Vrf_Selected_ConverterNum)

    GetCharParameter("Vrf_SweepLO_Incr", Vrf_SweepLO_Incr);
    GetTaskParameter("Vrf_SweepLO_Incr", Vrf_SweepLO_Incr, Vrf_SweepLO_Incr);  // override if in xml file
    if( Vrf_SweepLO_Incr<1 || Vrf_SweepLO_Incr>64) Vrf_SweepLO_Incr=1;
    if(ExpandedDatalog ) cout << "Vrf_SweepLO_Incr = " << Vrf_SweepLO_Incr << endl;
    RAVEN_TRACE("Vrf_SweepLO_Incr",  Vrf_SweepLO_Incr) 


    RAVEN_TRACE("RAVENCalScalarMeasureRF::GetCharParameters",  "EXIT")
} // GetCharParameters()



//RFDIAG.SetDebug( RF_DEBUG_INFO );
//RFDIAG.SetDebug( RF_DEBUG_OFF);

UDSTASK_CLASS(RAVENCalScalarMeasureRF)



// Used for Verify when all RF Paths need to be tested
void RAVENCalScalarMeasureRF_VrfMode::InitParams()              // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF_VrfMode::InitParams", "ENTER")

    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreqNum", "0 = All Freqs, Num = FreqNum.", IntS(0));
   // AddCharParameter("SelectedDig", "Default 1 = Dig1, 2 = Dig2, 0 = Det.", IntS(1)); // Selected in the Task in the XML file instead of here
    AddCharParameter("EnableScalarHighestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarHighLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarMidLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarLowLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarLowestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableIncidentHighLevelCal", "TRUE = Enable Incident Calibration.", BoolS(true));
    AddCharParameter("EnableIncidentMidLevelCal", "TRUE = Enable Incident Calibration.", BoolS(false)); // change back to true when SPR175902 is fixed
    AddCharParameter("EnableIncidentLowLevelCal", "TRUE = Enable Incident Calibration.", BoolS(false)); // change back to true when SPR175902 is fixed
    AddCharParameter("EnableReflectedCal", "TRUE = Enable Reflected Calibration.", BoolS(true));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Num=N Frequencies between 10.5GHz to 15.0GHz, -1= 5 diag freqs, -2= 20 freqs.", IntS(0));
    AddCharParameter("EnablePlots", "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnableSelectedPortFreqDSPPlot", "TRUE=Enable Digitizer Plotting for the SelectedPort at SelectedFreqNum.", BoolS(false));
    AddCharParameter("MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter("HighPrecision", "true=High, false=Low", BoolS(true));
    AddCharParameter("Vrf_Selected_FilterComboNum", "default=1, 2..5", IntS(1));
    AddCharParameter("Vrf_Selected_ConverterNum", "0=All(default), 1=LS@204.8MHz, 2=HS@393.216MHz", IntS(1));
    AddCharParameter("Vrf_SweepLO_Incr", "N=Frequency Index Increment, default=8", IntS(8));
    AddCharParameter("NumAvgs", "Number of Measurement Averages", IntS(16));

    RAVEN_TRACE("RAVENCalScalarMeasureRF_VrfMode::InitParams", "EXIT")
}

 

UDSTASK_CLASS(RAVENCalScalarMeasureRF_VrfMode)

// Used for Verifying when Scalar Mid RF Path is needed to test IF Frequency response Accuracy for Combos 2 to 7
void RAVENCalScalarMeasureRF_OneScaOnly_VrfMode::InitParams()              // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarMeasureRF_OneScaOnly_VrfMode::InitParams", "ENTER")

    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreqNum", "0 = All Freqs, Num = FreqNum.", IntS(0));
   // AddCharParameter("SelectedDig", "Default 1 = Dig1, 2 = Dig2, 0 = Det.", IntS(1)); // Selected in the Task in the XML file instead of here
    AddCharParameter("EnableScalarHighestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(false));
    AddCharParameter("EnableScalarHighLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(false));
    AddCharParameter("EnableScalarMidLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(true));
    AddCharParameter("EnableScalarLowLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(false));
    AddCharParameter("EnableScalarLowestLevelCal",  "TRUE = Enable Scalar Calibration.", BoolS(false));
    AddCharParameter("EnableIncidentHighLevelCal", "TRUE = Enable Incident Calibration.", BoolS(false));
    AddCharParameter("EnableIncidentMidLevelCal", "TRUE = Enable Incident Calibration.", BoolS(false));
    AddCharParameter("EnableIncidentLowLevelCal", "TRUE = Enable Incident Calibration.", BoolS(false));
    AddCharParameter("EnableReflectedCal", "TRUE = Enable Reflected Calibration.", BoolS(false));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Num=N Frequencies between 10.5GHz to 15.0GHz, -1= 5 diag freqs, -2= 22 freqs.", IntS(0));
    AddCharParameter("EnablePlots", "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnableSelectedPortFreqDSPPlot", "TRUE=Enable Digitizer Plotting for the SelectedPort at SelectedFreqNum.", BoolS(false));
    AddCharParameter("MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter("HighPrecision", "true=High, false=Low", BoolS(true));
    AddCharParameter("Vrf_Selected_FilterComboNum", "default=1, 2..5", IntS(1));
    AddCharParameter("Vrf_Selected_ConverterNum", "0=All(default), 1=LS@204.8MHz, 2=HS@393.216MHz", IntS(1));
    AddCharParameter("Vrf_SweepLO_Incr", "N=Frequency Index Increment, default=8", IntS(8));
    AddCharParameter("NumAvgs", "Number of Measurement Averages", IntS(16));

    RAVEN_TRACE("RAVENCalScalarMeasureRF_OneScaOnly_VrfMode::InitParams", "EXIT")
}

 

UDSTASK_CLASS(RAVENCalScalarMeasureRF_OneScaOnly_VrfMode)


