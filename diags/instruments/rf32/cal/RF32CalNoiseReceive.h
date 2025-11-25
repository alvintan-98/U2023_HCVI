// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalNoiseReceive.h
// Description: RF32 DCV source file
// 


#ifndef RF32CALNOISERECEIVE_H
#define RF32CALNOISERECEIVE_H

#include "RF32Base.h"
#include "common/support/DiagCommonSupport.h"


    static  const unsigned int MaxParameters =274;
    static  const unsigned int MaxPoints =8000;

    static FloatM1D dataArray(4096);
    static FloatM1D dataArray1(4096);
    static FloatM1D dataArray2(4096*128);
    static RFAutoCalConnectModeM1D AutocalConnectionMode;
    

    static double NFSys_db_array[128][1000];
    static double Rx_Noise_Cold_Power_array[128][1000];
   
    static const FloatS FreqStepSize = 100e6;
    static const FloatS SettleTime = 0.005;

    struct Struct_SaveDataCalNoiseReceive
    {   
         StringS name;                                   //Name of test
         StringS  path;                                  //Path to save filename
         StringS  fileName;                              //Filename to save 
         StringS  X_DataLabel;                           //Label for x-axis
         double  X_Data[MaxPoints];                      //Array for  x data typically used for frequency
         int     X_Data_Size;                            //number od points
         StringS  Y_DataLabels[MaxParameters];           //Data Labels
         double  Y_Data[MaxPoints][MaxParameters];       //2d array for pin                      
         int     Y_Data_Size;                            //Number of Lines to plot
         UnsignedS BaseTestId;                           //Base test Id of Parameter
     };


static    Struct_SaveDataCalNoiseReceive struct_Rx_Noise_Cold_Power;
static    Struct_SaveDataCalNoiseReceive struct_Rx_Noise_Hot_Power;
static    Struct_SaveDataCalNoiseReceive struct_Rx_Ycal;
static    Struct_SaveDataCalNoiseReceive struct_NFSys;
static    Struct_SaveDataCalNoiseReceive struct_Receiver_GBW;
static    Struct_SaveDataCalNoiseReceive Struct_SOURCE_NOISE_ENRrx_TCT0;
static    Struct_SaveDataCalNoiseReceive Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB;
static    Struct_SaveDataCalNoiseReceive Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA;
static    Struct_SaveDataCalNoiseReceive Struct_Noise_Hot_Power;
static    Struct_SaveDataCalNoiseReceive Struct_Noise_Cold_Power;
static    Struct_SaveDataCalNoiseReceive Struct_YRX;




class RF32CalNoiseReceive : public RF32Base
{
public:


RFCalPortFreqList PortFrequencyStructurelist;
RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;

    BoolS       DlogBool;
    BoolS       bPlotHotCold;
    BoolS       bDumpPlotData;
    BoolS       bPlotData;
    BoolS       bRunReceiveCal;
    BoolS       bRunSourceCal;
    BoolS       IsSysCoax;
    IntS        selectedPort;
  
    void PlotData(Struct_SaveDataCalNoiseReceive *SaveData_ptr,StringS xLable = "Hz",StringS yLable = "dB");
    void Get_Brick_Mod_Port_From_Pin(int srcPortNum,UnsignedS &sBrick,UnsignedS &sModule,UnsignedS &sPort);

    void InitParams();                // Used to initialize Task data
    void TaskSetup();                 // Hardware setup
    void DCVTaskExecute();            // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void RF32Cal_NoiseRecieve();     
    void RF32Cal_NoiseSource();
    void ResetAll();
    UnsignedS Get_numaverages(double frequency);
    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);
    void Plot_NoisePower(FloatS1D TimeDomainData, FloatS Sample_Freq, StringS PlotTitle, BoolS Plot_FreqDomain = false, BoolS Plot_TimeDomain = false, BoolS DisplayOnScreen = false, BoolS SaveImages = false);
     
};
 
#endif


