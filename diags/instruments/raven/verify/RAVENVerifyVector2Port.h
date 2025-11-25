// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENVerifyVector2Port.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"


#include <sys/time.h>
#include <set>
#include <utility>


typedef pair< std::string, std::string > PortPair;
typedef set< PortPair > TestedPairs;
typedef set< PortPair >::iterator TestedPairsIter;


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define RAVEN_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 4;
//static const UnsignedS MAX_NUM_DIG_OPTIONS = 2;

// vector measurement direction
enum RF_MEAS_DIRECTION_MODE
{
    RF_MEAS_DIRECTION_FORWARD,
    RF_MEAS_DIRECTION_REVERSE,
    RF_MEAS_DIRECTION_MODE_NUM
};

typedef EnumS<RF_MEAS_DIRECTION_MODE> RFMeasDirModeS;

//inline RF_MEAS_DIRECTION_MODE &operator++(RF_MEAS_DIRECTION_MODE& c)  { return c = RF_MEAS_DIRECTION_MODE(c + 1); }


class RAVENVerifyVector2Port : public RAVENBase
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task


    void TerminateOutputsOfAllMuxes();                                              // Terminate the source mux on all ports to avoid isolation problems

    void Set_Brick_PortModule_PortPath_Variables(PinML mpins);   // Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module

    void ReadAutoCalLoadBoardCalFactors(PinML mpins, RFAutoCalConnectModeS connection);                // Read AutoCalLoadBoard CalFactors for thru standard and each frequency

    void ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS numFreqs, UnsignedS complexData, UnsignedS capturesPerFreq);    // Used to initialize and resize structured varables

    void ConvertToPolarForm( UnsignedS digOption, int msrRange, UnsignedS numFreqs); // Convert error terms from cartesian to polar form

    void PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs);          // Plot mag and phase frequency response

    void DatalogError(PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, FloatS1D msrFreqs);           // Datalog Error Terms

    void PlotXYCompare2DArrayOfFloatS1D(
                                       Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                       FloatS1D& compareToArray,           // FloatS1D compareArray
                                       const StringS& plotFileName,        // plotFileName,
                                       const StringS& title,               // plotTitle,
                                       const StringS& xLabel,              // XLabel,
                                       const StringS& yLabel,              // YLabel,
                                       const StringS& seriesDescription,   // Series 0 description
                                       const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                       const StringS& seriesPrefix,        // SeriesPrefix,
                                       const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                       const StringS& seriesDim3Prefix,    // SeriesPrefix,
                                       const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                       const BoolS1D& IsDim3Selected,      // Dimension Selection Bool,
                                       const BoolS& savePngBool,           // save a plot in png file format
                                       const BoolS& showGridBool,          // Show Grid
                                       const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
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
                                const StringS& seriesDim3Prefix,    // SeriesPrefix,
                                const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                const BoolS1D& IsDim3Selected,      // Dimension Selection Bool,
                                const BoolS& savePngBool=false,     // save a plot in png format
                                const BoolS& showGridBool=true,     // Show Grid
                                const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                );

    BoolS PortPairInSet( PinM msrPin, PinM msrPairedPin);        // checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs

    bool GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString);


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
    
    // Characterization Parameter varables
    IntS                    SelectedPort;
    IntS                    SelectedPairedPort;
    IntS                    SelectedMsrRange;
    FloatS                  MsrLevelBelowMax; 
    FloatS                  SelectedResBand;
    UnsignedS               SelectedNumUTPs;
    FloatS                  SelectedDUTGain;
    UnsignedS               SelectedRatioAvgs;
    BoolS                   OverrideFreqList;
    FloatS                  SelectedOverrideFreq;
    BoolS                   EnablePlot;
    BoolS                   EnableUnWrapPhase;
    BoolS                   EnablePlotSave;
    BoolS                   EnablePlotOppositeOrientation;
    BoolS                   EnablePlotFileCounter;
    BoolS                   EnableDumpRawDataOnDlogFail;
    BoolS                   EnableDumpRawDataOnDlog;
    BoolS                   EnableAutoCalThru;
    StringS                 PlotFileCountString;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Structured Variables used in calculations
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS1D IsDigOptionSelected;  // Set to true if it is an option and it is selected
    BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS numFreqs;
    FloatS1D msrFreqs;

    FloatS1D deltaSstd;
    FloatS1D S11std;
    FloatS1D S21std;
    FloatS1D S12std;
    FloatS1D S22std;

    FloatS1D S11meas;
    FloatS1D S21meas;
    FloatS1D S12meas;
    FloatS1D S22meas;

    FloatS1D S11act;
    FloatS1D S21act;
    FloatS1D S12act;
    FloatS1D S22act;

    FloatS1D S11error;
    FloatS1D S21error;
    FloatS1D S12error;
    FloatS1D S22error;

    FloatS1D magS11act;
    FloatS1D phaseS11act;
    FloatS1D magS21act;
    FloatS1D phaseS21act;
    FloatS1D magS12act;
    FloatS1D phaseS12act;
    FloatS1D magS22act;
    FloatS1D phaseS22act;

    FloatS1D magS11std;
    FloatS1D phaseS11std;
    FloatS1D magS21std;
    FloatS1D phaseS21std;
    FloatS1D magS12std;
    FloatS1D phaseS12std;
    FloatS1D magS22std;
    FloatS1D phaseS22std;

    Array2DOfFloatS1D MagS11DataArray2DS1D;
    Array2DOfFloatS1D PhaseS11DataArray2DS1D;
    Array2DOfFloatS1D MagS21DataArray2DS1D;
    Array2DOfFloatS1D PhaseS21DataArray2DS1D;
    Array2DOfFloatS1D MagS12DataArray2DS1D;
    Array2DOfFloatS1D PhaseS12DataArray2DS1D;
    Array2DOfFloatS1D MagS22DataArray2DS1D;
    Array2DOfFloatS1D PhaseS22DataArray2DS1D;

    Array2DOfFloatS1D MagS11ErrorArray2DS1D;
    Array2DOfFloatS1D MagS21ErrorArray2DS1D;
    Array2DOfFloatS1D MagS12ErrorArray2DS1D;
    Array2DOfFloatS1D MagS22ErrorArray2DS1D;

    //Array2DOfFloatS1D PhaseS11ErrorArray2DS1D;
    Array2DOfFloatS1D PhaseS21ErrorArray2DS1D;
    Array2DOfFloatS1D PhaseS12ErrorArray2DS1D;
    //Array2DOfFloatS1D PhaseS22ErrorArray2DS1D;

    FloatS1D xData;
    FloatS1D yData;

    FloatS2D    currentXYdata;  // XY plot series    
    StringS1D   XYheader;
    FloatS2D    compareXYdata;  // XY plot series per port 
    StringS1D   compareXYheader;

};


