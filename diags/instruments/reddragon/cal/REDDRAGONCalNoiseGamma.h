// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 21, 2019
// File: REDDRAGONCalNoiseGamma.cpp
// Description: REDDRAGON DCV source file
//


#pragma once

#include "REDDRAGONBase.h"

#include "UnisonDlog.h"

#include <sys/time.h>
#include <set>
#include <utility>


class REDDRAGONCalNoiseGamma : public REDDRAGONBase
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void PlotXYFloatS1D(
       const StringS& plotFileName,         // plotFileName,
       const StringS& title,                // plotTitle,
       FloatS1D& yArray,                    // the FloatS1D yArray
       FloatS1D& xArray,                    // the FloatS1D xArray
       const StringS& yLabel,               // YLabel,
       const StringS& xLabel,               // XLabel,
       const StringS& seriesDescription,    // Series 0 description
       const StringS& seriesPrefix,         // SeriesPrefix,
       const BoolS& savePngBool = false,    // save png file
       const BoolS& showGridBool = true,    // Show Grid
       const IntS& plotLinesPointsStyle = 0 // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       ); 


private:
    RFCalPortFreqList*      pCalList;               // assigned from cal object

    // Characterization Parameter varables
    IntS                    SelectedMsrRange;
    FloatS                  SelectedLevel; 
    FloatS                  SelectedResBand;
    UnsignedS               SelectedNumUTPs;
    UnsignedS               SelectedRatioAvgs;
    BoolS                   OverrideFreqList;
    FloatS                  SelectedOverrideFreq;
    BoolS                   EnablePlot;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Structured Variables used in calculations
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
    UnsignedS NumFreqs;
    FloatS1D MsrFreqs;

};


