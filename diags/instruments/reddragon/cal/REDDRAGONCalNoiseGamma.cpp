// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 21, 2019
// File: REDDRAGONCalNoiseGamma.cpp
// Description: REDDRAGON DCV source file
//

#include <RunTimeData.hxx>

#include "REDDRAGONCalNoiseGamma.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/arrayManipulationSV.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONCalNoiseGamma::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(1));
    AddCharParameter("SelectedLevel", "Max Source Level.", FloatS(6.0));
    AddCharParameter("SelectedResBand", "Resolution Bandwidth (100 Hz, 300Hz, 1 KHz, ...).", FloatS(1e3));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(16));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(1));
    AddCharParameter("OverrideFreqList", "TRUE=Overide Freq List.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::InitParams", "EXIT")
}

void REDDRAGONCalNoiseGamma::TaskSetup()                // Hardware setup
{

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::TaskSetup", "EXIT");
        return;
    }

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    if(!IsTesterSimulated) TIME.EnableSystemDelays();

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::TaskSetup", "EXIT")
}

void REDDRAGONCalNoiseGamma::DCVTaskExecute()        // Used to execute a Task
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::DCVTaskExecute", "ENTER")

    // Basic task attributes

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCalNoiseGamma");

    //-----------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-----------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    // Check the AutoCalLoadBoard for use if it is not open throw exception
    if(AutoCalLbStatus != RF_AUTOCAL_OK && !IsTesterSimulated) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    REDDRAGON_TRACE("GetPortList", "")
    pCalList = pREDDRAGONCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("Cal Port List Has No Ports");
 
    //-----------------------------------------------------------------------------------------------------------------
    // loop through the ports
    //-----------------------------------------------------------------------------------------------------------------

    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML srcPins = calStruct.Ports;
        PinML msrPins = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;
        double myFreqs[] = {
            12e9
        }; 
        int srcPinNum = RFFunctions::getChanFromPinM(srcPins[0]);
        int msrPinNum = RFFunctions::getChanFromPinM(msrPins[0]);
        // allow for selecting an individual path (skip non-selected paths
        if( !REDDRAGONBase::isPortSelected(srcPinNum) ) {
            cout << "Port " << srcPinNum << " not selected, skipping." << endl;
            continue;
        }
        if( !REDDRAGONBase::isPortSelected(msrPinNum) ) {
            cout << "Port " << msrPinNum << " not selected, skipping." << endl;
            continue;
        }

        if(OverrideFreqList)
        {
            if (SelectedOverrideFreq == 0.0)
            MsrFreqs = myFreqs;
            else
                MsrFreqs.Resize(1, SelectedOverrideFreq);
        }
        else
        {
            MsrFreqs = freqList[SITE_1];
        }
        NumFreqs = MsrFreqs.GetSize();
        UnsignedS numPins = srcPins.GetNumPins();
        REDDRAGON_TRACE("NumFreqs",  NumFreqs)
        REDDRAGON_TRACE("numPins",  numPins)
        REDDRAGON_TRACE("srcPins",  srcPins) 
        REDDRAGON_TRACE("msrPins",  msrPins)
        
        for (unsigned short direction = 0; direction < 2; direction++)
        {
            int msrRange = 1;

            PinM pinToMsr = direction == 0 ? srcPins[0] : msrPins[0];
            PinM vnaPin = direction == 0 ? msrPins[0] : srcPins[0];

            IntS Brick = RFDIAG.GetBrick(pinToMsr);
            IntS Module = RFDIAG.GetPortModule(pinToMsr);
            IntS Port = RFDIAG.GetPortModuleOutPort(pinToMsr);
            //std::cout << "Brick " << Brick << ", Module " << Module << ", Port " << Port << std::endl;

            ResetMuxesAndPorts();

            RF.ConnectAutoCalLoadBoard(vnaPin, pinToMsr, RF_AUTOCAL_THRU);

            FloatS DUTDSA = direction == 0 ? 24.0 : 0.0;
            
            REDDRAGON_TRACE("VectorSetup", "")
            RF.DefineSetup("VectorSetup", vnaPin, RF_MEASURE_VECTOR);
            RF.ResolveSetup("VectorSetup");
            RF.SelectSetup("VectorSetup");

            FloatS1D MagArray (NumFreqs);
            FloatS1D PhaseArray (NumFreqs);
            IntS i = 0;
            IntS j = 0;

            FloatM2D My1PortData, My1PortSimData;
            FloatS2D VecData;

            FloatS2D RefDataComp(NumFreqs, 3);

            // frequecy loop
            for (i = 0; i < NumFreqs; i = i + 1)
            {
                RefDataComp[i][0] = MsrFreqs[i];

                RF.SetMeasure1PortVector(vnaPin, SelectedLevel, MsrFreqs[i], SelectedResBand, SelectedNumUTPs, SelectedRatioAvgs);
                RF.Prepare();

                if (direction == 0)
                {
                    RFDIAG.SetPortRcv(Brick, Module, Port, RF_PORT_RCV_MODE_REFLECTED_TERM, DUTDSA, false, false, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_BYPASS, 0.0);
                }
                else
                {
                    RFDIAG.SetPortRcv(Brick, Module, Port, RF_PORT_RCV_MODE_SCALAR, DUTDSA, true, true, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_LP_45MHZ, 0.0);
                }

                RF.StartMeasure(vnaPin);

                RF.Read1PortVector(vnaPin, RF_VECTOR_CARTESIAN, My1PortData, My1PortSimData);
                VecData = My1PortData[SITE_1];

                for (j = 0; j < 2; j = j + 1)
                {
                    RefDataComp[i][j + 1] = VecData[0][j];
                }

                //std::cout << MsrFreqs[i] << std::endl;
            } // for (i = 0; i < NumFreqs


            // finished extracting the useful S parameters and now perform deembedding
            StringS1D Header_Final(4);
            Header_Final[0] = "Frequency (Hz)";
            Header_Final[1] = "Real";
            Header_Final[2] = "Imaginary";
            Header_Final[3] = "Log (dB)";

            FloatS2D S11_Final(NumFreqs, 4);

            FloatS1D S11_FinalComp(2);
            FloatS1D S11_Measured(2);
            FloatS1D S11std(2);
            FloatS1D S12std(2);
            FloatS1D S21std(2);
            FloatS1D S22std(2);
            FloatS1D SDet(2);

            StringS limitString = direction == 0 ? "Gamma_SrcTerm_Mag" : "Gamma_Rcv_Mag";

            StringS plotFileNamePrefix = direction == 0 ? "Gamma_SrcTerm_" : "Gamma_Rcv_";
            StringS plotTitlePrefix = direction == 0 ? "Gamma SrcTerm " : "Gamma Rcv ";
            StringS seriesPrefix = direction == 0 ? "Gst " : "Gm ";
            StringS magTitleStr = "Mag (dB) vs Freq (MHz)";
            StringS phaseTitleStr = "Phase (Deg) vs Freq (MHz)";

            for (i = 0; i < NumFreqs; i = i + 1)
            {  
                FloatM testFreq = MsrFreqs[i];
                FloatM1D twoPortAutoCalSparams;
                S11_Final[i][0] = RefDataComp[i][0];

                //separate the the S parameters
                S11_Measured[0] = RefDataComp[i][1]; //real part of S11 measured
                S11_Measured[1] = RefDataComp[i][2]; //imag part of S11 measured

                RF.ReadAutoCalLoadBoardFactors(vnaPin, pinToMsr, RF_AUTOCAL_THRU, testFreq, twoPortAutoCalSparams, UTL_VOID);

                S11std[0] = twoPortAutoCalSparams[SITE_1][0];    // S11std re  
                S11std[1] = twoPortAutoCalSparams[SITE_1][1];    // S11std im  
                S21std[0] = twoPortAutoCalSparams[SITE_1][2];    // S21std re  
                S21std[1] = twoPortAutoCalSparams[SITE_1][3];    // S21std im  
                S12std[0] = twoPortAutoCalSparams[SITE_1][4];    // S12std re  
                S12std[1] = twoPortAutoCalSparams[SITE_1][5];    // S12std im  
                S22std[0] = twoPortAutoCalSparams[SITE_1][6];    // S22std re  
                S22std[1] = twoPortAutoCalSparams[SITE_1][7];    // S22std re  

                // deembed autocal
                SDet = MATH.ComplexMultiply(S11std, S22std) - MATH.ComplexMultiply(S21std, S12std);
                S11_FinalComp = MATH.ComplexDivide(S11_Measured - S11std, MATH.ComplexMultiply(S22std, S11_Measured) - SDet);

                S11_Final[i][1] = S11_FinalComp[0];    //assign the real part to the final array
                S11_Final[i][2] = S11_FinalComp[1];    //assign the imag part to the final array

                // calculate mag 
                S11_Final[i][3] = MATH.Sqrt(S11_FinalComp[0] * S11_FinalComp[0] + S11_FinalComp[1] * S11_FinalComp[1]);
                S11_Final[i][3] = 20 * MATH.Log(S11_Final[i][3]); 
                MagArray[i] = S11_Final[i][3];
                PhaseArray[i] = atan2(S11_FinalComp[1], S11_FinalComp[0]);

                //-----------------------------------------------------------------------------------------------------------------
                // Set calfactor
                //-----------------------------------------------------------------------------------------------------------------
                IntM channelM = pinToMsr.GetSlotChannel();
                int port = channelM[SITE_1];
                double calFreq = testFreq[SITE_1];
                double CalValue[2];
                CalValue[0] = S11_FinalComp[0];
                CalValue[1] = S11_FinalComp[1];
                RFFactorTypeS factorType = (RF_CALIBRATION_COEFFICIENT_TYPE) (direction == 0 ? REDDRAGON_NOISE_SOURCE_GAMMA : REDDRAGON_NOISE_MEASURE_GAMMA);
                pREDDRAGONCalObj->Set(factorType, port, 0, 0, 0, 0, 0, 0, 0, calFreq, CalValue); 

                //-----------------------------------------------------------------------------------------------------------------
                // datalog
                //-----------------------------------------------------------------------------------------------------------------
                unsigned int MHzNum = static_cast<unsigned int>(static_cast<int>(MsrFreqs[i] / 1.0e6));
                StringS dlogString;
                unsigned int dlogTestID = GetDlogTestID(0, 0, 0, direction, msrRange, 0, 0, 0, MHzNum);
                FloatS          expected;
                FloatS          loTol;
                FloatS          hiTol;
                GetTaskLimits(limitString, expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(dlogString, limitString + " %s, rng%i, %iMHz", " " + pinToMsr.GetName() + ", MsrPin " + vnaPin.GetName(), UnsignedS(msrRange), UnsignedS((unsigned int)MHzNum));
                TaskPass &= pDatalogger->DLog(dlogTestID, pinToMsr, MagArray[i], expected, expected + loTol, expected + hiTol, DLOG_SCALE_NONE, DLOG_UNIT_DB, dlogString, 6);

            }
            //    WriteSVArray(S11_Final, Header_Final, "/ColdNoiseCalLog_DUTDSA24_Deembedded.txt");

            PhaseUnwrap(NumFreqs, PhaseArray, PhaseArray);
            ArrayScalarMultiply(NumFreqs, PhaseArray, 180.0 / MLIB_PI, PhaseArray);

            // Plot mag
            PlotXYFloatS1D(
              plotFileNamePrefix + "Mag_" + pinToMsr.GetName() + "_MsrPin_" + vnaPin.GetName(),    // plotFileName,
              plotTitlePrefix + magTitleStr,        // plotTitle,
              MagArray,                             // mag array
              MsrFreqs,                             // freq array
              "dB",                                 // YLabel,
              "MHz"      ,                          // XLabel,
              magTitleStr,                          // Series 0 description
              seriesPrefix + pinToMsr.GetName(),      // SeriesPrefix,
              EnablePlot                            // plot to screen
              );

            // Plot phase
            PlotXYFloatS1D(
              plotFileNamePrefix + "Phase_" + pinToMsr.GetName() + "_MsrPin_" + vnaPin.GetName(),    // plotFileName,
              plotTitlePrefix + phaseTitleStr,      // plotTitle,
              PhaseArray,                             // mag array
              MsrFreqs,                             // freq array
              "Deg",                                // YLabel,
              "MHz",                                // XLabel,
              phaseTitleStr,                        // Series 0 description
              seriesPrefix + pinToMsr.GetName(),      // SeriesPrefix,
              EnablePlot                                  // plot to screen
              );

        }


        //-----------------------------------------------------------------------------------------------------------------
        // Save error term data for each port to arrays used for writing to file
        //-----------------------------------------------------------------------------------------------------------------

        REDDRAGON_TRACE("Next Ports ", "")
        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    } // for( RFCalPortFreqList

    // Save Cal Factors
    pREDDRAGONCalObj->Save();

    // mark task end time
    EndTaskTimeTrace();

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::DCVTaskExecute", "EXIT")

} // REDDRAGONCalNoiseGamma::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalNoiseGamma::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::TaskCleanup", "ENTER")

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    if(!IsTesterSimulated) TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::TaskCleanup", "EXIT")
}

void REDDRAGONCalNoiseGamma::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::UpdateCharParams", "ENTER")

    GetCharParameters();

    REDDRAGON_TRACE("REDDRAGONCalNoiseGamma::UpdateCharParams", "EXIT")
}

void REDDRAGONCalNoiseGamma::GetCharParameters()
{
    // SelectedMsrRange
    SelectedMsrRange = 0;
    GetCharParameter("SelectedMsrRange", SelectedMsrRange);
    if(SelectedMsrRange < 0 || SelectedMsrRange > 3) SelectedMsrRange = 0;
    REDDRAGON_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // SelectedLevel
    SelectedLevel = 0;
    GetCharParameter("SelectedLevel", SelectedLevel);
    if(SelectedLevel < -10.0 || SelectedLevel > 10.0) SelectedLevel = 0.0;
    REDDRAGON_TRACE("SelectedLevel = ",  SelectedLevel)

    // SelectedResBand
    SelectedResBand = 1e3;
    GetCharParameter("SelectedResBand", SelectedResBand);
    if(SelectedResBand != 0.0 && SelectedResBand != 100.0 && SelectedResBand != 300.0 && SelectedResBand != 1e3 &&
       SelectedResBand != 3e3 && SelectedResBand != 10e3 && SelectedResBand != 30e3 && SelectedResBand != 100e3) 
        SelectedResBand = 1e3;
    REDDRAGON_TRACE("SelectedResBand = ",  SelectedResBand)

    // SelectedNumUTPs
    SelectedNumUTPs = 16;
    GetCharParameter("SelectedNumUTPs", SelectedNumUTPs);
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 16;
    REDDRAGON_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // SelectedRatioAvgs
    SelectedRatioAvgs = 1;
    GetCharParameter("SelectedRatioAvgs", SelectedRatioAvgs);
    if(SelectedRatioAvgs < 1 || SelectedRatioAvgs > 512) SelectedRatioAvgs = 1;
    REDDRAGON_TRACE("SelectedRatioAvgs = ",  SelectedRatioAvgs)

    // OverrideFreqList
    OverrideFreqList = false;
    GetCharParameter("OverrideFreqList", OverrideFreqList);
    REDDRAGON_TRACE("OverrideFreqList = ",  OverrideFreqList)

    // SelectedOverrideFreq
    SelectedOverrideFreq = 0;
    GetCharParameter("SelectedOverrideFreq", SelectedOverrideFreq);
    if(SelectedOverrideFreq < 10.7e9 || SelectedOverrideFreq > 14.75e9) SelectedOverrideFreq = 0.0;
    REDDRAGON_TRACE("SelectedOverrideFreq = ",  SelectedOverrideFreq)

    // EnablePlot
    EnablePlot = false;
    GetCharParameter("EnablePlot", EnablePlot);
    REDDRAGON_TRACE("EnablePlot = ",  EnablePlot)

} // GetCharParameters()


void REDDRAGONCalNoiseGamma::PlotXYFloatS1D(
   const StringS& plotFileName,         // plotFileName,
   const StringS& title,                // plotTitle,
   FloatS1D& yArray,                    // the FloatS1D yArray
   FloatS1D& xArray,                    // the FloatS1D xArray
   const StringS& yLabel,               // YLabel,
   const StringS& xLabel,               // XLabel,
   const StringS& seriesDescription,    // Series 0 description
   const StringS& seriesPrefix,         // SeriesPrefix,
   const BoolS& EnablePlot,             // plot to display
   const BoolS& showGridBool,           // Show Grid
   const IntS& plotLinesPointsStyle     // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    IntS xyDataIdx = 0;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS xSize = xArray.GetSize();  // Number of frequencies

    // x-axis indices
    FloatS1D xData(xSize, 0.0);
    for( UnsignedS i = 0; i < xSize; ++i ) 
        xData[i] = xArray[i] / 1e6;

    FloatS2D    currentXYdata(ySize, xSize);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData, currentXYdata, 0);
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(yArray, currentXYdata, xyDataIdx);

    StringS TesterName = getenv("LTX_TESTER");

    if(EnablePlot)
    {
        GNUPlotSV  plotSV(plotFileName, title);
        plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode
        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        plotSV.DoPlot();
        plotSV.Close();
    }
    
    WriteSVArray(currentXYdata, XYheader, "/tmp/CalNoiseGamma_" + plotFileName + "_" + TesterName + ".txt");

} //  PlotXYFloatS1D()


UDSTASK_CLASS(REDDRAGONCalNoiseGamma)


