// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyNoiseReceive.h
// Description: RF32 DCV source file
//


#ifndef RF32VerifyNOISERECEIVE_H
#define RF32VerifyNOISERECEIVE_H

#include "RF32Base.h"
#include "DiagCommonSupport.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]




    static UnsignedS numaverages =128;// 100;
    static FloatS SettleTime = 0.015;
    static  const unsigned int MaxParameters =192;
    static  const unsigned int MaxPoints =4000;

    static FloatS1D arrayInsertionLoss(9000);

    struct Struct_SaveDataVrfNoise
    {
         StringS name;                                   //Name of test
         StringS  path;                                  //Path to save filename
         StringS  fileName;                              //Filename to save
         StringS  X_DataLabel;                           //Lable for x-axis
         double  X_Data[MaxPoints];                      //Array for  x data typically used for frequency
         int     X_Data_Size;                            //number od points
         StringS  Y_DataLabels[MaxParameters];           //Data Lables
         double  Y_Data[MaxPoints][MaxParameters];       //2d array for pin
         int     Y_Data_Size;                            //Number of Lines to plot
         UnsignedS BaseTestId;                           //Base test Id of Parameter
     };


class RF32VerifyNoiseReceive : public RF32Base
{
public:
RFAutoCalConnectModeS autocalConnection;
RFAutoCalConnectModeM1D AutocalConnectionMode;

    FloatS extSourceLevel;
    //Receive Noise structures
    Struct_SaveDataVrfNoise struct_VerifyReceiveFsysdB;
    Struct_SaveDataVrfNoise struct_VerifyReceiveCalFsysdB;
    Struct_SaveDataVrfNoise struct_VerifyReceiveInsertionLoss;
    Struct_SaveDataVrfNoise struct_verifyReceiveNoiseCold;
    Struct_SaveDataVrfNoise struct_verifyReceiveNoiseHot;

    Struct_SaveDataVrfNoise struct_VerifySourceDutGaindB;
    Struct_SaveDataVrfNoise struct_verifySourceNoiseCold;
    Struct_SaveDataVrfNoise struct_verifySourceNoiseHot;

    Struct_SaveDataVrfNoise struct_VerifyNoiseHot;
    Struct_SaveDataVrfNoise struct_VerifyNoiseCold;
    Struct_SaveDataVrfNoise struct_VerifyFsysdB;
    Struct_SaveDataVrfNoise struct_VerifyPathLoss;
    Struct_SaveDataVrfNoise struct_VerifyInsertionLoss;


    RFCalPortFreqList PortFrequencyStructurelist;
    RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;

    IntS        selectedPort;
    FloatS      receiveDSAValueParam;

    BoolS       DlogBool;
    BoolS       bNOISE_VERIFY_PLOT;
    BoolS       IsSysCoax;

    void InitParams();                  // Used to initialize Task data

    void TaskSetup();                   // Hardware setup

    void DCVTaskExecute();              // Used to execute a Task

    void TaskCleanup(bool is_reset);    // Cleanup hardware setup

    void UpdateCharParams();            // Used to update Char parameters
    void PlotData (Struct_SaveDataVrfNoise *SaveData_ptr);
    void ResetAll();
    void RF32Verify_NoiseSourceReceive();
    UnsignedS Get_numaverages (double frequency);
    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);

};

#endif

