
#include "NHVerifyLibrary.h"

TMResultM NHNoiseVerify( PinML msrPins, StringS noiseSpecFile, IntS specNum, BoolS EnablePlots,BoolS AllFreqs);
struct Struct_PlotData
    {   
         StringS 	Name;                                    //Name of test
         StringS   X_DataLabel;                           //Label for x-axis
         FloatS1D  X_Data;                                //Array for  x data typically used for frequency         
         StringS1D Y_DataLabels;                          //Data Labels
         FloatS2D  Y_Data;                                //2d array for pin                   
     };


void PlotNoiseData(Struct_PlotData PlotDataStructure); 
