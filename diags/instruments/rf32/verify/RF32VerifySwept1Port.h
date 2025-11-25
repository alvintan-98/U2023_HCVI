// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: David Goddard
// Date: Apr 20, 2016
// File: RF32VerifySwept1Port.h
// Description: RF32 DCV source file
// 


#ifndef RF32VERIFYSWEPT1PORT_H
#define RF32VERIFYSWEPT1PORT_H

#include "RF32Base.h"



#include <sys/time.h>
#include <set>
#include <utility>


typedef std::string PortNameString;
typedef set< PortNameString > TestedPorts;
typedef set< PortNameString >::iterator TestedPortsIter;


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define RF32_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 3;


class RF32VerifySwept1Port : public RF32Base
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void TerminateOutputsOfAllMuxes();                                              // Terminate the source mux on all ports to avoid isolation problems

    void ReadAutoCalLoadBoardCalFactors(PinML msrPins, ArrayOfFloatS1D& GammaStdArrayS1D);            // Read AutoCalLoadBoard CalFactors for pin and frequencies

    // Convert S11 data from cartesian to polar form
    void ConvertDataToPolarForm( 
                                PinML msrPins, 
                                ArrayOfFloatS1D GammaStdArrayS1D,
                                Array2DOfFloatS1D GammaMeasArray2DS1D,
                                ArrayOfFloatS1D& MagStd75ohmArrayS1D,
                                ArrayOfFloatS1D& PhaseStd75ohmArrayS1D,
                                Array2DOfFloatS1D& MagData75ohmArray2DS1D,
                                Array2DOfFloatS1D& PhaseData75ohmArray2DS1D,
                                Array2DOfFloatS1D& MagError75ohmArray2DS1D,
                                Array2DOfFloatS1D& MagError75ohmRawArray2DS1D,
                                Array2DOfFloatS1D& PhaseError75ohmArray2DS1D
                                );   

    // Plot mag and phase frequency response
    void PlotFrequencyResponse(
                              PinML msrPins,
                              ArrayOfFloatS1D MagStd75ohmArrayS1D,
                              ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
                              Array2DOfFloatS1D MagData75ohmArray2DS1D,
                              Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
                              Array2DOfFloatS1D MagError75ohmArray2DS1D,
                              Array2DOfFloatS1D PhaseError75ohmArray2DS1D
                              );                    

    // Datalog Error
    void DatalogError(
                     PinML msrPins,
                     ArrayOfFloatS1D MagStd75ohmArrayS1D,
                     ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
                     Array2DOfFloatS1D MagData75ohmArray2DS1D,
                     Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
                     Array2DOfFloatS1D MagError75ohmArray2DS1D,
                     Array2DOfFloatS1D PhaseError75ohmArray2DS1D
                     ); 

    void PlotXYCompareArrayOfFloatS1D(
                                      ArrayOfFloatS1D& inArray,         // the  ArrayOfFloatS1D
                                      FloatS1D& compareToArray,           // FloatS1D compareArray
                                      const StringS& plotFileName,        // plotFileName,
                                      const StringS& title,               // plotTitle,
                                      const StringS& xLabel,              // XLabel,
                                      const StringS& yLabel,              // YLabel,
                                      const StringS& seriesDescription,   // Series 0 description
                                      const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                      const StringS& seriesPrefix,        // SeriesPrefix,
                                      const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                      const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                      const BoolS& savePngBool,           // save a plot in png file format
                                      const BoolS& showGridBool,          // Show Grid
                                      const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

    void PlotXYArrayOfFloatS1D(
                                ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
                                const StringS& plotFileName,        // plotFileName,
                                const StringS& title,               // plotTitle,
                                const StringS& xLabel,              // XLabel,
                                const StringS& yLabel,              // YLabel,
                                const StringS& seriesDescription,   // Series 0 description
                                const StringS& seriesPrefix,        // SeriesPrefix,
                                const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                const BoolS& savePngBool,           // save a plot in png file format
                                const BoolS& showGridBool,          // Show Grid
                                const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                );

    BoolS PortIsTested( PinM msrPin);  // checks that the port is tested, returns true if tested, otherwise returns false and adds the port to the set of tested ports

    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);

	void PlotRaw(PinM msrPin, SITE site, int freqIndex, int samples);

private:
    RFCalPortFreqList*      pCalList;               // assigned from cal object
    BoolS                   calConfigStatus;			
    UnsignedS               PortInstance;
    UnsignedS               BrickNum; 
    UnsignedS               PortModuleNum; 
    UnsignedS               PortNum;
    BoolS                   LOLowFreqBool;          // Set to true if (LOfreq < 3.4e9) 
    FloatS                  HighSideCF;             // allows for correction of cartesian values for high side vs low side LO
    StringS                 calFileDir;             // using tmp directory
    StringS                 BrickSerialNum;
    StringS                 BrickRev;
    TestedPorts             TestedPortSet;

    // Characterization Parameter varables
    IntS                    SelectedPort;
    IntS                    SelectedMsrRange;
    UnsignedS               SelectedNumUTPs;
    BoolS                   EnablePlotIncident;
    BoolS                   EnablePlot;
    BoolS                   EnableUnWrapPhase;
    BoolS                   EnablePlotSave;
    BoolS                   EnablePlotFileCounter;
    BoolS                   EnableRawMeasure;
    StringS                 PlotFileCountString;
    UnsignedS               SelectedStepSizeNum;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Structured Variables used in calculations
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS               NumFreqs;             // Number of frequencies in each band including center frequency
    FloatS1D                MsrFreqs;             // Array of actual measured frequencies in band including center frequency

};

#endif

