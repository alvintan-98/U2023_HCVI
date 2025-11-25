// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalNoiseSource.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"



static BoolS       DlogBool;
//UnsignedS MaxDigitizers = 1; //TODO reset to 6
    static  const unsigned int MaxParameters =52*2*6;     //= LB thru calfactors * bidirectional * max digitizers 
    static  const unsigned int MaxPoints =6000;
    //Structure for saving and plotting data
    struct Struct_SaveDataCalNoiseSource
    {   
        StringS name;                                   //Pame of test
        StringS path;                                   //Path to save filename
        StringS fileName;                               //Filename to save 
        StringS X_DataLabel;                            //Lable for x-axis
        double  X_Data[MaxPoints];                      //Array for  x data typically used for frequency
        int     X_Data_Size;                            //number od points
        StringS Y_DataLabels[MaxParameters];            //Data Lables
        double  Y_Data[MaxPoints][MaxParameters];       //2d array for pin                      
        int     Y_Data_Size;                            //Number of Lines to plot
        UnsignedS BaseTestId;                           //Base test Id of Parameter
    };




class RAVENCalNoiseSource : public RAVENBase
{
public: 
    BoolS DLogsPassed;

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    void RAVENCal_NoiseSource();   

     void test(); 

};



