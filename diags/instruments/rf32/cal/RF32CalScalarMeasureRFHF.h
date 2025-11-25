// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureRFHF.h
// Description: RF32 DCV source file
// 


#ifndef RF32CalScalarMeasureRFHF_H
#define RF32CalScalarMeasureRFHF_H

#include "RF32Base.h"


#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

// static fffMap MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin(fffMap origMap);
// static fffMap MapFFFRemoveBelow6GHzAbove8Ghz(fffMap origMap);
// static fffMap MapFFFRemoveBelow6GHz(fffMap origMap);
// static bool LessThanEqual6Ghz (const float& value) ;
// static bool GreaterThan8Ghz (const float& value) ;


static int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;    // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 24;






static FloatS2D DigGainPath1PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal); 
static ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(gNumPlotArrays);
 


class RF32CalScalarMeasureRFHF : public RF32Base
{
    

	BoolS calConfigStatus;			

	BoolS EnablePlotDig;            // assigned to EnablePlotDig Characterization Parameter
    IntS SelectedPort;				// assigned to SelectedPort Characterization Parameter
	IntS SelectedPath;				// assigned to SelectedPath Characterization Parameter
    IntS SelectedDiscriminator;     // assigned to SelectedDiscriminator Characterization Parameter
	IntS NumDebugFreqs;				// assigned to NumDebugFreqs Characterization Parameter
	BoolS UseDebugFreq;				// assigned to UseDebugFreq Characterization Parameter
    FloatS DebugFreq;				// assigned to DebugFreq Characterization Parameter
    FloatS MsrLevelBelowMax;		// assigned to MsrLevelBelowMax Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter
    BoolS bEnableDDC;
    BoolS TaskIsInCalMode;            // true=calibration, false=verification
 BoolS       IsSysCoax;

    RFCalPortFreqList* pCalList;      // assigned from cal object
    RFCalPortFreqList* pCompleteCalList;      // assigned from cal object


    FloatS MaxMsrLevel;               // 
    FloatS MsrFreq;                   // 
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

	FloatS Point1BelowMaxMeasLevel_dB;   	// Task Parameter 

    double array_Gen_Level_at_LabrickGenerator[8][2010];  //Number of Ports, Number of paths, Number of frequencies
    double array_Gen_Set_Level[8][2010];  //Number of Ports, Number of paths, Number of frequencies



	bool GetTaskLimitsDigitizer(                                         // will return true if found
									UTL::FloatS &Expected,              // Expected value
									UTL::FloatS &LoLimit,               // Low limit returned value
									UTL::FloatS &HiLimit,               // High limit returned value
									const UTL::FloatS &ExDef,           // Expect default value
									const UTL::FloatS &LoDef,           // Low default value
									const UTL::FloatS &HiDef,           // High default value
									RF_RCV_PATH path,                   // path enum
									RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
									const UTL::FloatS &freq                        // frequency Hz
									);

	void GetDlogComment( 			UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
									const UTL::StringS &description,    // Describe the test
																		RF_RCV_PATH path,                   // path enum
									RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
									const UTL::FloatS &freq,            // frequency Hz
                                    const UTL::FloatS &msrlevel         // msrlevel in dBm
                                    );



	void GetCharParameters();		// Encapsulates getting all of the Characterization Parameters used in this task



    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();           // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters 


    void Get_6GhzTo8GhzSourceFactors();                 // Get the 6 -8Ghz source levels at the Measure Port
    void Get_6GhzTo8GhzScalarMeasureCalFactors();       //Get Measure cal factors
    void PlotRFMeasureData(ArrayOfFloatS2D &ArrayOfPlots, BoolS EnablePlotDig ); //contains  all ports ,all paths, all discriminators. all frequencies  to be plotted
    void ResetAll();
    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);
};

#endif 



