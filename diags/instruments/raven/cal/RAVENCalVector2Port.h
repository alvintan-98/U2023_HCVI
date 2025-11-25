// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCalVector2Port.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"


#include <sys/time.h>
#include <set>
#include <utility>



typedef std::pair< std::string, std::string > PortPair;
typedef std::set< PortPair > TestedPairs;
typedef std::set< PortPair >::iterator TestedPairsIter;


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define RAVEN_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 4;
static const IntS MAX_NUM_MSR_POINTS = 2;
static const UnsignedS MAX_NUM_GEN_OPTIONS = 1; //2;
//static const UnsignedS MAX_NUM_DIG_OPTIONS = 2;

// vector measurement direction
enum RF_MEAS_DIRECTION_MODE
{
    RF_MEAS_DIRECTION_FORWARD,
    RF_MEAS_DIRECTION_REVERSE,
    RF_MEAS_DIRECTION_MODE_NUM
};

typedef EnumS<RF_MEAS_DIRECTION_MODE> RFMeasDirModeS;


class RAVENCalVector2Port : public RAVENBase
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task


    void TerminateOutputsOfAllMuxes();                                              // Terminate the source mux on all ports to avoid isolation problems

    void Set_Brick_PortModule_PortPath_Variables(PinML mpins);                      // Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module

    void ReadAutoCalLoadBoardCalFactors(PinML mpins);                               // Read AutoCalLoadBoard CalFactors for thru standard and each frequency

    void ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS complexData);    // Used to initialize and resize structured varables

    void SwitchToIncidentReceivePath(RFMeasDirModeS msrDirection, FloatS dsaIF, FloatS dsaVector);              // Setup measure to incident, path 7, 1 MHz bandpass and 1 MHz diplexer filters

    void SwitchToReflectedReceivePath(RFMeasDirModeS msrDirection, FloatS dsaIF, FloatS dsaVector);    // Setup port and paired-port measure range, mearure direction (forward/reverse), reflected output DSA set to 4 dB

    void ReadDataFromDigitizer(PinML msrPins, IntS msrRange, UnsignedS capturesPerFreq, UnsignedS complexData, int digN, IntS stdIndex, RFMeasDirModeS msrDirection);  // Read back data from digitizer memory

    void CalculateErrorTerms( PinML mpins, UnsignedS digOption, RFRcvPathS rfMeasurePath, int msrPoint);    // Calculate the error term matrix

    void ConvertErrorTermsToPolarForm( UnsignedS digOption, int msrRange, int msrPoint); // Convert error terms from cartesian to polar form

    void PlotErrorTermsFrequencyResponse(PinM msrPin, PinM msrPairedPin);          // Plot mag and phase frequency response

    void DatalogErrorTerms(PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, int msrPoint);           // Datalog Error Terms

    bool GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString);

    void PlotXY3DArrayOfFloatS1D(
                                Array3DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array3DOfFloatS1D
                                const StringS& plotFileName,        // plotFileName,
                                const StringS& title,               // plotTitle,
                                const StringS& xLabel,              // XLabel,
                                const StringS& yLabel,              // YLabel,
                                const StringS& seriesDescription,   // Series 0 description
                                const StringS& seriesPrefix,        // SeriesPrefix,
                                const StringS& seriesDim1Prefix,    // SeriesPrefix1,
                                const StringS& seriesDim2Prefix,    // SeriesPrefix2,
                                const StringS& seriesDim3Prefix,    // SeriesPrefix3,
                                const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                const BoolS1D& IsDim2Selected,      // Dimension Selection Bool,
                                const BoolS& savePngBool=false,     // save a plot in png format
                                const BoolS& showGridBool=true,     // Show Grid
                                const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                );
    BoolS PortPairInSet( PinM msrPin, PinM msrPairedPin);        // checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs

private:
    RFCalPortFreqList*      pCalList;               // assigned from cal object
    BoolS                   calConfigStatus;			
    UnsignedS               BrickNum; 
    UnsignedS               PortModuleNum; 
    UnsignedS               PortModulePortNum; 
    UnsignedS               PortNum;
    UnsignedS               PinIndex;
    UnsignedS               PairedBrickNum; 
    UnsignedS               PairedPortModuleNum; 
    UnsignedS               PairedPortModulePortNum; 
    UnsignedS               PairedPortNum;
    BoolS                   LOLowFreqBool;          // Set to true if (LOfreq < 3.4e9) 
    StringS                 calFileDir;             // using tmp directory
    StringS                 BrickSerialNum;
    StringS                 BrickRev;
    StringS                 PairedBrickSerialNum;
    StringS                 PairedBrickRev;
    TestedPairs             TestedPortPairSet;
    UnsignedS               NumFreqs;
    FloatS1D                MsrFreqs;
    UnsignedS               numRatioAvgs;
    UnsignedS               capturesPerFreqLoop;

    // Characterization Parameter varables
    IntS                    SelectedPort;
    IntS                    SelectedPairedPort;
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
    BoolS                   EnableDumpRawData;
    StringS                 PlotFileCountString;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Structured Variables used in calculations
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS1D IsDigOptionSelected;  // Set to true if it is an option and it is selected
    BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    BoolS DigitizerDataIsValid;   // Set to true if the digitizer returns valid data

    FloatS1D e00;
    FloatS1D e11;
    FloatS1D e10e01;
    FloatS1D e10e32;
    FloatS1D e30;
    FloatS1D e22;

    FloatS1D e33;
    FloatS1D e11r;
    FloatS1D e22r;
    FloatS1D e23e32;
    FloatS1D e23e01;
    FloatS1D e03;

    FloatS1D deltaSstd;
    FloatS1D S11std;
    FloatS1D S21std;
    FloatS1D S12std;
    FloatS1D S22std;

    FloatS1D S11meas;
    FloatS1D S21meas;
    FloatS1D S12meas;
    FloatS1D S22meas;

    FloatS1D magS11meas;
    FloatS1D phaseS11meas;
    FloatS1D magS21meas;
    FloatS1D phaseS21meas;
    FloatS1D magS12meas;
    FloatS1D phaseS12meas;
    FloatS1D magS22meas;
    FloatS1D phaseS22meas;

    FloatS1D magS11std;
    FloatS1D phaseS11std;
    FloatS1D magS21std;
    FloatS1D phaseS21std;
    FloatS1D magS12std;
    FloatS1D phaseS12std;
    FloatS1D magS22std;
    FloatS1D phaseS22std;

    FloatS1D magE22;
    FloatS1D phaseE22;
    FloatS1D magE10E32;
    FloatS1D phaseE10E32;
    FloatS1D magE11r;
    FloatS1D phaseE11r;
    FloatS1D magE23E01;
    FloatS1D phaseE23E01;

    Array3DOfFloatS1D MagS11DataArray3DS1D;
    Array3DOfFloatS1D PhaseS11DataArray3DS1D;
    Array3DOfFloatS1D MagS21DataArray3DS1D;
    Array3DOfFloatS1D PhaseS21DataArray3DS1D;
    Array3DOfFloatS1D MagS12DataArray3DS1D;
    Array3DOfFloatS1D PhaseS12DataArray3DS1D;
    Array3DOfFloatS1D MagS22DataArray3DS1D;
    Array3DOfFloatS1D PhaseS22DataArray3DS1D;

    Array3DOfFloatS1D MagE22DataArray3DS1D;
    Array3DOfFloatS1D PhaseE22DataArray3DS1D;
    Array3DOfFloatS1D MagE10E32DataArray3DS1D;
    Array3DOfFloatS1D PhaseE10E32DataArray3DS1D;
    Array3DOfFloatS1D MagE11rDataArray3DS1D;
    Array3DOfFloatS1D PhaseE11rDataArray3DS1D;
    Array3DOfFloatS1D MagE23E01DataArray3DS1D;
    Array3DOfFloatS1D PhaseE23E01DataArray3DS1D;

    FloatS1D xData;
    FloatS1D yData;

    FloatS2D    currentXYdata;  // XY plot series    
    StringS1D   XYheader;
    StringS1D   dataFileXYheader;
    FloatS2D    compareXYdata;  // XY plot series per port 
    StringS1D   compareXYheader;

};




