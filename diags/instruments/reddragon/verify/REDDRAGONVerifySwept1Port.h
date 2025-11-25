// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri
// Date: May 20, 2020
// File: REDDRAGONVerifySwept1Port.h
// Description: REDDRAGON DCV source file
// 


#pragma once

#include "REDDRAGONBase.h"

#include "UnisonDlog.h"

#include <sys/time.h>
#include <set>
#include <utility>


typedef std::string PortNameString;
typedef set< PortNameString > TestedPorts;
typedef set< PortNameString >::iterator TestedPortsIter;


// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define REDDRAGON_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 2;

class REDDRAGONVerifySwept1Port : public REDDRAGONBase
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    int PromptUser( PinML msrPorts );
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void TerminateOutputsOfAllMuxes();                                              // Terminate the source mux on all ports to avoid isolation problems

    void ReadAutoCalLoadBoardCalFactors(PinML msrPins, ArrayOfFloatS1D& GammaStdArrayS1D);            // Read AutoCalLoadBoard CalFactors for pin and frequencies

    void SaveS1p(
        PinML msrPins, 
        ArrayOfFloatS1D GammaStdArrayS1D, 
        Array2DOfFloatS1D GammaMeasArray2DS1D, 
        double startFreq, 
        double stopFreq, 
        bool EnableRawMeasure
        );
    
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

    // Datalog Error
    void DatalogError(
       PinML msrPins,
       ArrayOfFloatS1D MagStd75ohmArrayS1D,
       ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
       Array2DOfFloatS1D MagData75ohmArray2DS1D,
       Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
       Array2DOfFloatS1D MagError75ohmArray2DS1D,
       Array2DOfFloatS1D PhaseError75ohmArray2DS1D,
       ArrayOfFloatS2D pinDataRaw
       );

    void DatalogSNR(
        PinML msrPins,
        IntS msrRange,        
        FloatS2D pinDataRaw
        ); 

    BoolS PortIsTested( PinM msrPin);  // checks that the port is tested, returns true if tested, otherwise returns false and adds the port to the set of tested ports

    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);
    
    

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
    IntS                    SelectedMsrRange; 
    UnsignedS               SelectedNumUTPs;
    BoolS                   DumpFreqList;
    BoolS                   EnablePlot;
    BoolS                   EnableUnWrapPhase;
    BoolS                   EnableRawMeasure;
    BoolS                   EnableDumpRawDataOnDlogFail;
    BoolS                   EnableDumpRawDataOnDlog;
    BoolS                   EnableFFT;
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Structured Variables used in calculations
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS NumFreqs;
    FloatS1D MsrFreqs;
    
    FloatS                  SelectedStartFreq;
    FloatS                  SelectedStopFreq;  
    FloatS                  SelectedFreqStep;

};


