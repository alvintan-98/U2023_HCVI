// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCalVector1Port.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"


#include <sys/time.h>


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
//#define RAVEN_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 4;
static const IntS MAX_NUM_MSR_POINTS = 2;
static const IntS MAX_NUM_CAL_STDS = 3;

class RAVENCalVector1Port : public RAVENBase
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		        // Encapsulates getting all of the Characterization Parameters used in this task

    void TerminateOutputsOfAllMuxes();  // Terminate the source mux on all ports to avoid isolation problems

    void SwitchToReflectedReceivePath(PinML msrPins, FloatS dsaIF, FloatS dsaVector);   // switch to reflected receive path measure range

    void ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D);  // Read AutoCalLoadBoard CalFactors for each standard and frequency

    // Read back data from digitizer memory
    void ReadDataFromDigitizer(
       PinML msrPins,
       RFAutoCalConnectModeS calStd, 
       IntS msrRange, 
       UnsignedS capturesPerFreq, 
       int digN, 
       ArrayOfFloatS1D& GammaMeasArrayS1D,
       ArrayOfFloatS1D& incidentArrayS1D, ArrayOfFloatS1D& reflectedArrayS1D
       );  

    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);

    // Calculate the error term matrix
    void CalculateErrorTerms(
       PinML msrPins,
       Array4DOfFloatS1D GammaDataArray4DS1D,
       Array2DOfFloatS1D GammaStdArray2DS1D,
       Array3DOfFloatS1D& E00Array3DS1D,
       Array3DOfFloatS1D& E11Array3DS1D,
       Array3DOfFloatS1D& E10E01Array3DS1D
       );

    // Convert error terms from cartesian to polar form
    void ConvertErrorTermsToPolarForm(
       PinML msrPins,
       Array3DOfFloatS1D E00Array3DS1D,
       Array3DOfFloatS1D E11Array3DS1D,
       Array3DOfFloatS1D E10E01Array3DS1D,
       Array3DOfFloatS1D& E00MagArray3DS1D,
       Array3DOfFloatS1D& E00PhaseArray3DS1D,
       Array3DOfFloatS1D& E11MagArray3DS1D,
       Array3DOfFloatS1D& E11PhaseArray3DS1D,
       Array3DOfFloatS1D& E10E01MagArray3DS1D,
       Array3DOfFloatS1D& E10E01PhaseArray3DS1D
       );


    void SetCalFactors(PinML msrPins, Array3DOfFloatS1D E00Array3DS1D, Array3DOfFloatS1D E11Array3DS1D, Array3DOfFloatS1D E10E01Array3DS1D);     // Set Vector Calibration factors

    // Plot mag and phase frequency response
    void PlotErrorTermsFrequencyResponse(
       PinML msrPins,
       Array3DOfFloatS1D E00MagArray3DS1D,
       Array3DOfFloatS1D E00PhaseArray3DS1D,
       Array3DOfFloatS1D E11MagArray3DS1D,
       Array3DOfFloatS1D E11PhaseArray3DS1D,
       Array3DOfFloatS1D E10E01MagArray3DS1D,
       Array3DOfFloatS1D E10E01PhaseArray3DS1D
       );


    // Datalog Error Terms
    void DatalogErrorTerms(
       PinML msrPins,
       Array3DOfFloatS1D E00MagArray3DS1D,
       Array3DOfFloatS1D E00PhaseArray3DS1D,
       Array3DOfFloatS1D E11MagArray3DS1D,
       Array3DOfFloatS1D E11PhaseArray3DS1D,
       Array3DOfFloatS1D E10E01MagArray3DS1D,
       Array3DOfFloatS1D E10E01PhaseArray3DS1D
       );


    void PlotXYArrayOfFloatS1D(
       ArrayOfFloatS1D& inArray,           //  ArrayOfFloatS1D
       const StringS& plotFileName,        // plotFileName,
       const StringS& title,               // plotTitle,
       const StringS& xLabel,              // XLabel,
       const StringS& yLabel,              // YLabel,
       const StringS& seriesDescription,   // Series 0 description
       const StringS& seriesPrefix,        // SeriesPrefix,
       const StringS& seriesDim1Prefix,    // SeriesPrefix,
       const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
       const BoolS& savePngBool = false,     // save a plot in png format
       const BoolS& showGridBool = true,     // Show Grid
       const IntS& plotLinesPointsStyle = 0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    void PlotXY2DArrayOfFloatS1D(
       Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       const StringS& plotFileName,        // plotFileName,
       const StringS& title,               // plotTitle,
       const StringS& xLabel,              // XLabel,
       const StringS& yLabel,              // YLabel,
       const StringS& seriesDescription,   // Series 0 description
       const StringS& seriesPrefix,        // SeriesPrefix,
       const StringS& seriesDim1Prefix,    // SeriesPrefix,
       const StringS& seriesDim2Prefix,    // SeriesPrefix,
       const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
       const BoolS1D& IsDim2Selected,      // Dimension Selection Bool,
       const BoolS& savePngBool = false,     // save a plot in png format
       const BoolS& showGridBool = true,     // Show Grid
       const IntS& plotLinesPointsStyle = 0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );
    void PlotXYCompareArrayOfFloatS1D(
       FloatS1D& inArray,                  // FloatS1D data
       FloatS1D& compareToArray,           // FloatS1D compareArray
       const StringS& plotFileName,        // plotFileName,
       const StringS& title,               // plotTitle,
       const StringS& xLabel,              // XLabel,
       const StringS& yLabel,              // YLabel,
       const StringS& seriesDescription,   // Series 0 description
       const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       const StringS& seriesPrefix,        // SeriesPrefix,
       const BoolS& savePngBool,           // save a plot in png file format
       const BoolS& showGridBool,          // Show Grid
       const IntS& plotLinesPointsStyle=0   // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       ); 

private:
    RFCalPortFreqList*      pCalList;               // assigned from cal object
    BoolS                   calConfigStatus;			
    UnsignedS               BrickNum; 
    UnsignedS               PortModuleNum; 
    UnsignedS               PortNum;
    UnsignedS               PinIndex;
    BoolS                   LOLowFreqBool;          // Set to true if (LOfreq < 3.4e9) 
    StringS                 calFileDir;             // using tmp directory
    StringS                 BrickSerialNum;
    StringS                 BrickRev;
    BoolS1D                 IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS               NumFreqs;
    FloatS1D                MsrFreqs;
    UnsignedS               numRatioAvgs;
    UnsignedS               capturesPerFreqLoop;

    // Characterization Parameter varables
    IntS                    SelectedPort;
    IntS                    SelectedMsrRange;
    FloatS                  MsrLevelBelowMax; 
    UnsignedS               SelectedNumUTPs;
    UnsignedS               SelectedRatioAvgs;
    BoolS                   OverrideFreqList;
    FloatS                  SelectedOverrideFreq;
    BoolS                   EnablePlotIncident;
    BoolS                   EnablePlot;
    BoolS                   EnableUnWrapPhase;
    BoolS                   EnablePlotSave;
    BoolS                   EnablePlotFileCounter;
    StringS                 PlotFileCountString;
    BoolS                   EnableTrapOnIncidentDataBelow20mV;
    BoolS                   EnableDumpRawData;
   
};




