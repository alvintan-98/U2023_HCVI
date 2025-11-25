// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: David Goddard
// Date: Feb 22, 2016
// File: RF32CalSwept1Port.h
// Description: RF32 DCV source file
// 
#pragma once

#include "RF32Base.h"
#include "dsp/diag/DSPDiag.h"



#include <sys/time.h>


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define RF32_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 3;
static const IntS MAX_NUM_CAL_STDS = 3;

//static const UnsignedS MAX_NUM_GEN_OPTIONS = 1; //2;
//static const UnsignedS MAX_NUM_DIG_OPTIONS = 1; //6;  

//typedef std::vector< ArrayOfFloatS1D > Array2DOfFloatS1D;
//typedef std::vector< std::vector< ArrayOfFloatS1D > > Array3DOfFloatS1D;

class RF32CalSwept1Port : public RF32Base
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		        // Encapsulates getting all of the Characterization Parameters used in this task

    void TerminateOutputsOfAllMuxes();  // Terminate the source mux on all ports to avoid isolation problems

    void SwitchReceivePathCoupler(PinML msrPins, const RFPortRcvModeS& mode);   // switch incident/reflected receive path

    void ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D);  // Read AutoCalLoadBoard CalFactors for each standard and frequency

    void ReadDataFromDigitizer(PinML msrPins, RFAutoCalConnectModeS calStd, IntS msrRange, UnsignedS capturesPerFreq, int digN, ArrayOfFloatS1D& incidentArrayS1D, ArrayOfFloatS1D& reflectedArrayS1D);  // Read back data from digitizer memory

    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);

    // Calculate reflection coefficient gamma for standard
    void CalculateReflectionCoefficient(
                                         const RFAutoCalConnectModeS& calStd, 
                                         const PinML& msrPins,
                                         IntS msrRange, 
                                         const ArrayOfFloatS1D& incidentArrayS1D, 
                                         const ArrayOfFloatS1D& reflectedArrayS1D, 
                                         ArrayOfFloatS1D& GammaMeasArrayS1D
                                         );


    // Calculate the error term matrix
    void CalculateErrorTerms( 
                              PinML msrPins, 
                              Array3DOfFloatS1D GammaDataArray3DS1D, 
                              Array2DOfFloatS1D GammaStdArray2DS1D, 
                              Array2DOfFloatS1D& E00Array2DS1D, 
                              Array2DOfFloatS1D& E11Array2DS1D, 
                              Array2DOfFloatS1D& E10E01Array2DS1D
                              );

    // Convert error terms from cartesian to polar form
    void ConvertErrorTermsToPolarForm( 
                                       PinML msrPins, 
                                       Array2DOfFloatS1D E00Array2DS1D, 
                                       Array2DOfFloatS1D E11Array2DS1D, 
                                       Array2DOfFloatS1D E10E01Array2DS1D, 
                                       Array2DOfFloatS1D& E00MagArray2DS1D, 
                                       Array2DOfFloatS1D& E00PhaseArray2DS1D, 
                                       Array2DOfFloatS1D& E11MagArray2DS1D, 
                                       Array2DOfFloatS1D& E11PhaseArray2DS1D, 
                                       Array2DOfFloatS1D& E10E01MagArray2DS1D, 
                                       Array2DOfFloatS1D& E10E01PhaseArray2DS1D
                                       );


    void SetCalFactors( PinML msrPins, Array2DOfFloatS1D E00Array2DS1D, Array2DOfFloatS1D E11Array2DS1D, Array2DOfFloatS1D E10E01Array2DS1D);     // Set Swept Calibration factors

    // Plot mag and phase frequency response
    void PlotErrorTermsFrequencyResponse(
                                          PinML msrPins,
                                          Array2DOfFloatS1D E00MagArray2DS1D, 
                                          Array2DOfFloatS1D E00PhaseArray2DS1D, 
                                          Array2DOfFloatS1D E11MagArray2DS1D, 
                                          Array2DOfFloatS1D E11PhaseArray2DS1D, 
                                          Array2DOfFloatS1D E10E01MagArray2DS1D, 
                                          Array2DOfFloatS1D E10E01PhaseArray2DS1D
                                        );


    // Datalog Error Terms
    void DatalogErrorTerms(
                            PinML msrPins,
                            Array2DOfFloatS1D E00MagArray2DS1D, 
                            Array2DOfFloatS1D E00PhaseArray2DS1D, 
                            Array2DOfFloatS1D E11MagArray2DS1D, 
                            Array2DOfFloatS1D E11PhaseArray2DS1D, 
                            Array2DOfFloatS1D E10E01MagArray2DS1D, 
                            Array2DOfFloatS1D E10E01PhaseArray2DS1D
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
                                const BoolS& savePngBool=false,     // save a plot in png format
                                const BoolS& showGridBool=true,     // Show Grid
                                const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                );

    void PlotXYArrayFloatS1D(
                            FloatS1D& inArray,                  // the FloatS1D inArray
                            const StringS& plotFileName,        // plotFileName,
                            const StringS& title,               // plotTitle,
                            const StringS& xLabel,              // XLabel,
                            const StringS& yLabel,              // YLabel,
                            const StringS& seriesDescription,   // Series 0 description
                            const StringS& seriesPrefix,        // SeriesPrefix,
                            const BoolS& isXindexInt=false,     // Xindex tic int
                            const BoolS& showGridBool=true,     // Show Grid
                            const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                            );

    void PlotRaw(PinM msrPin, SITE site, int freqIndex, int samples, StringS infoStr);

private:
    RFCalPortFreqList*      pCalList;               // assigned from cal object
    BoolS                   calConfigStatus;			
    UnsignedS               BrickNum; 
    UnsignedS               PortModuleNum; 
    UnsignedS               PortNum;
    UnsignedS               PinIndex;
    BoolS                   LOLowFreqBool;          // Set to true if (LOfreq < 3.4e9) 
    FloatS                  HighSideCF;             // allows for correction of cartesian values for high side vs low side LO
    StringS                 calFileDir;             // using tmp directory
    StringS                 BrickSerialNum;
    StringS                 BrickRev;
    BoolS1D                 IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS               NumCenterFreqs;       // Number of center frequencies returned from GetPortList
    UnsignedS               NumFreqSteps;         // Number of frequency steps involved in programming SWG
    UnsignedS               NumFreqs;             // Number of frequencies in each band including center frequency
    FloatS1D                MsrFreqs;             // Array of actual measured frequencies in band including center frequency

    // Characterization Parameter varables
    IntS                    SelectedPort;
    IntS                    SelectedMsrRange;
    UnsignedS               SelectedNumUTPs;
    BoolS                   EnablePlotIncident;
    BoolS                   EnablePlot;
    BoolS                   EnableUnWrapPhase;
    BoolS                   EnablePlotSave;
    BoolS                   EnablePlotFileCounter;
    StringS                 PlotFileCountString;
};



