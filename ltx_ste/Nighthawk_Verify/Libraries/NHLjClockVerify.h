#pragma once

#include <Unison.h>

TMResultM NHDLjClockVerify( PinML ljcPins, StringS ljcSpecFile, IntS specNum, BoolS EnablePlots , FloatS freqStart, FloatS freqStop, FloatS freqStep, FloatS levelStart, FloatS levelStop, FloatS levelStep);
BoolS  VerifyLJCLevel(PinM testPin, FloatS1D freqList,FloatS1D levelList,BoolS plotData);
BoolS  VerifyLJCSpectral(PinM testPin, FloatS1D freqList,FloatS1D levelList,BoolS plotData);

struct Struct_PlotData
    {   
         StringS 	 Name;                                  //Name of test
         StringS   X_DataLabel;                           //Label for x-axis
         FloatS1D  X_Data;                                //Array for  x data typically used for frequency         
         StringS1D Y_DataLabels;                          //Data Labels
         FloatS2D  Y_Data;                                //2d array for pin                   
    };

void PlotData(Struct_PlotData PlotDataStructure); 

BoolS lbOpen = false;
