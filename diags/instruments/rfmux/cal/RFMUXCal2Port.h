// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Andrew Alberski, Jeff Muri, Dennis Lia, David Goddard
// Date: Oct 23, 2020
// File: REDDRAGONCal2Port.h
// Description: REDDRAGON DCV source file
// 

#pragma once

#include "RFMUXBase.h"
#include "UnisonDlog.h"
//#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

#include <sys/time.h>
#include <set>
#include <utility>


typedef pair< std::string, std::string > PortPair;
typedef set< PortPair > TestedPairs;
typedef set< PortPair >::iterator TestedPairsIter;

static const int EDF    = 0;  //E00     -- forward directivity
static const int ERF    = 1;  //E10E01  -- forward reflection transmission
static const int ESF    = 2;  //E11     -- coupler match
static const int E30_l  = 3;  //E30     -- forward isolation
static const int ELF    = 4;  //E22     -- forward load match 
static const int ETF    = 5;  //E10E32  -- forward transmission
static const int EDR    = 6;  //E33_    -- reverse directivity
static const int ERR_   = 7;  //E23_E32 -- reverse reflection transmission
static const int ESR    = 8;  //E22_    -- reverse match
static const int E03_l  = 9;  //E03_    -- reverse isolation
static const int ELR    = 10; //E11_    -- reverse load match 
static const int ETR    = 11; //E23_E01_-- reverse transmission

// first port module's port # (1-8) based on brick # (1-2) and port module # (1-4)
#define REDDRAGON_FIRST_PORT_NUM(brick, port)  ((brick + (port - 1) * 2))

static const IntS MAX_NUM_MSR_RANGES = 4;

// vector measurement direction
enum RF_MEAS_DIRECTION_MODE
{
    RF_MEAS_DIRECTION_FORWARD,
    RF_MEAS_DIRECTION_REVERSE,
    RF_MEAS_DIRECTION_MODE_NUM
};

typedef EnumS<RF_MEAS_DIRECTION_MODE> RFMeasDirModeS;


////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Two_Port_Common - Contains members that can be used by both Swept2Port and Vector2Port Tasks
//
////////////////////////////////////////////////////////////////////////////////////////////////////////
class Two_Port_Common : public RFMUXBase
{
    protected:
        
        void calc_multiS_nonDirectPaths(bool EnableMultiportSPars, IntS numPorts, const bool isSwept);
        
        
        //////////
        // Functions Sepcific to Vector
        void SetCalFactors_Vector(PinM msrPin, PinM msrPairedPin, RFRcvPathS msrPath1, RFRcvPathS msrPath2); 
        
        //////////
        // Functions Specific to Swept
        void SetCalFactors_Swept(PinM msrPin, PinM msrPairedPin, RFRcvPathS msrPath1, RFRcvPathS msrPath2, REDDRAGON::SweptMeasureReadDataStruct centerData);
        void DatalogErrorTerms(PinM msrPin, PinM msrPairedPin, int msrRange, bool isSwept, bool directCalPair, StringS derivInfo = "");
        
        
        bool GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString);
        
        void TerminateOutputsOfAllMuxes();  
        
        void Set_Brick_PortModule_PortPath_Variables(PinML mpins);
        
        void ResizeAndInitializeStructuredVarables(UnsignedS numPorts, const bool isSwept);
        
        int PromptUser( PinML msrPort, PinML msrPairedPort, int calStd );
        
        void GetTwoPortTaskLimits(); 
        
        void ConvertToPolarForm(int msrRange, const bool isSwept); //DONE
        
        BoolS PortPairInSet( PinM msrPin, PinM msrPairedPin); 
        
        //Multiport S-Parameters Support
        void Build_12_error_terms (double* Twelve_terms_2_port_c, double* e_terms_1_port_src, double* e_terms_1_port_msr, double* e_2_terms); //DONE
        void Reverse_2_port_terms_c_d (double* e_terms_in, double* rev_terms_2_port_c);  //DONE
        void CalcPredictedPairs_error_terms (int src_port_1, int msr_port_1, double* e_terms_1c, int src_port_2, int msr_port_2, double* e_terms_2c, double* e_terms_outc); //DONE
    
        void PlotXYCompare2DArraysOfFloatS1D(
                                       ArrayOfFloatS1D& inArray,                // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                       ArrayOfFloatS1D& compareArray,         // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                       const StringS& plotFileName,               // plotFileName,
                                       const StringS& title,                      // plotTitle,
                                       const StringS& xLabel,                     // XLabel,
                                       const StringS& yLabel,                     // YLabel,
                                       const StringS& seriesDescription,          // Series 0 description
                                       const StringS& seriesInArrayPrefix,        // SeriesPrefix description of inArray data,
                                       const StringS& seriesCompareArrayPrefix,   // SeriesPrefix description of compareArray data,
                                       const StringS& seriesDim2Prefix,           // SeriesPrefix2,
                                       const BoolS1D& IsDim2Selected,             // Dimension2 Selection BoolS1D,
                                       const BoolS& savePngBool,                  // save png file
                                       const BoolS& showGridBool,                 // Show Grid
                                       const IntS& plotLinesPointsStyle,
                                       const bool isSwept 
                                       );

        void PlotXY2DArrayOfFloatS1D(
                                    ArrayOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                    const StringS& plotFileName,        // plotFileName,
                                    const StringS& title,               // plotTitle,
                                    const StringS& xLabel,              // XLabel,
                                    const StringS& yLabel,              // YLabel,
                                    const StringS& seriesDescription,   // Series 0 description
                                    const StringS& seriesPrefix,        // SeriesPrefix,
                                    const StringS& seriesDim3Prefix,    // SeriesPrefix,
                                    const BoolS1D& IsDim3Selected,
                                    const bool isSwept,      // Dimension Selection Bool,
                                    const BoolS& savePngBool=false,     // save a plot in png format
                                    const BoolS& showGridBool=true,     // Show Grid
                                    const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                    );

        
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
        IntS                    SelectedMsrRange;
        FloatS                  SelectedMaxSrcLevel; 
        FloatS                  SelectedResBand;
        UnsignedS               SelectedNumUTPs;
        UnsignedS               SelectedRatioAvgs;
        BoolS                   UseProtoPorts_33_35_ONLY;
        BoolS                   DumpFreqList;
        BoolS                   OverrideFreqList;
        FloatS                  SelectedOverrideFreq;
        BoolS                   EnablePlot;
        BoolS                   EnablePlotS2p;
        BoolS                   EnableUnWrapPhase;
        BoolS                   EnablePlotSave;
        BoolS                   EnablePlotFileCounter;
        BoolS                   EnableDumpRawDataOnDlogFail;
        BoolS                   EnableDumpRawDataOnDlog;
        StringS                 PlotFileCountString;
        BoolS                   UseSameGenerator;
        BoolS                   EnableMultiportSPars;
        
        FloatS                  SelectedStartFreq;
        FloatS                  SelectedStopFreq;  
        FloatS                  SelectedFreqStep;
    
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Structured Variables used in calculations
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        BoolS1D IsDigOptionSelected;  // Set to true if it is an option and it is selected
        BoolS1D IsMsrRangeSelected;   // Set to true if it is an option and it is selected
        UnsignedS numFreqs;
        FloatS1D msrFreqs;
    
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
        FloatS1D magE30;
        FloatS1D phaseE30;
        FloatS1D magE03;
        FloatS1D phaseE03;
    
        ArrayOfFloatS1D MagS11DataArrayS1D;
        ArrayOfFloatS1D PhaseS11DataArrayS1D;
        ArrayOfFloatS1D MagS21DataArrayS1D;
        ArrayOfFloatS1D PhaseS21DataArrayS1D;
        ArrayOfFloatS1D MagS12DataArrayS1D;
        ArrayOfFloatS1D PhaseS12DataArrayS1D;
        ArrayOfFloatS1D MagS22DataArrayS1D;
        ArrayOfFloatS1D PhaseS22DataArrayS1D;
    
        ArrayOfFloatS1D MagE22DataArrayS1D;
        ArrayOfFloatS1D PhaseE22DataArrayS1D;
        ArrayOfFloatS1D MagE10E32DataArrayS1D;
        ArrayOfFloatS1D PhaseE10E32DataArrayS1D;
        ArrayOfFloatS1D MagE11rDataArrayS1D;
        ArrayOfFloatS1D PhaseE11rDataArrayS1D;
        ArrayOfFloatS1D MagE23E01DataArrayS1D;
        ArrayOfFloatS1D PhaseE23E01DataArrayS1D;
        ArrayOfFloatS1D MagE30DataArrayS1D;
        ArrayOfFloatS1D PhaseE30DataArrayS1D;
        ArrayOfFloatS1D MagE03DataArrayS1D;
        ArrayOfFloatS1D PhaseE03DataArrayS1D;
        
        //variables for limits
        FloatS          E22_Magnitude_expected, E22_Magnitude_loTol, E22_Magnitude_hiTol;
        FloatS          E22_Phase_expected, E22_Phase_loTol, E22_Phase_hiTol;
        FloatS          E10E32_Magnitude_expected, E10E32_Magnitude_loTol, E10E32_Magnitude_hiTol;
        FloatS          E10E32_Phase_expected, E10E32_Phase_loTol, E10E32_Phase_hiTol;
        FloatS          E11r_Magnitude_expected, E11r_Magnitude_loTol, E11r_Magnitude_hiTol;
        FloatS          E11r_Phase_expected, E11r_Phase_loTol, E11r_Phase_hiTol;
        FloatS          E23E01_Magnitude_expected, E23E01_Magnitude_loTol, E23E01_Magnitude_hiTol;
        FloatS          E23E01_Phase_expected, E23E01_Phase_loTol, E23E01_Phase_hiTol;
    
        FloatS1D xData;
        FloatS1D yData;
    
        FloatS2D    currentXYdata;  // XY plot series    
        StringS1D   XYheader;
        FloatS2D    compareXYdata;  // XY plot series per port 
        StringS1D   compareXYheader;

};
 
/* FUTURE DEV

////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Vector2Port Task - All Two_Port_Common members are inherited as private
//
////////////////////////////////////////////////////////////////////////////////////////////////////////
class REDDRAGONCalVector2Port : private Two_Port_Common
{
    
    isSwept = false;
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void calc_multiS_nonDirectPaths(bool EnableMultiportSPars, IntS numPorts); //Multiport S-Parameters: Calculate the non-Direct Pairs
    
    void forEachMsrRange(PinML mpins, PinM msrPin, PinM msrPairedPin);
    
    //void Build

}; //REDDRAGONCalVector2Port


////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Swept2Port Task - All Two_Port_Common members are inherited as private 
//
////////////////////////////////////////////////////////////////////////////////////////////////////////
class REDDRAGONCalSwept2Port : private Two_Port_Common
{
    
    isSwept = true;
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void SaveS2p(PinML msrPin, PinML msrPairedPin, int msrRange, int standard);


}; //REDDRAGONCalSwept2Port 
*/
