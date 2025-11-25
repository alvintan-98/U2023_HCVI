// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckAutoLoadBoard.h
// Description: REDDRAGON DCV source file
//

#pragma once


#include "REDDRAGONBase.h"

typedef struct
{
    unsigned m_sourcePort;
    unsigned m_measurePort;
    unsigned m_atten;
    bool     m_pass;
} PortsAndAttenStruct;


// ----------------------------------------------------------------------------
class REDDRAGONCheckAutoLoadBoard : public REDDRAGONBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void InitVector(void)
    {
        digSampleRate = 3.2e6;
        sampleFreq = digSampleRate;
        IFfreq = 1.101e6;
        captureSize = 16;
        complexData = 2;
        capturesPerFreq = 2;
        numUtps = 100;
        utpTime     = captureSize / sampleFreq;
        captureTime = utpTime * numUtps;
        digM = (int)(captureSize * IFfreq / digSampleRate);
        digN = captureSize * complexData;
        decimationFactor = 512 / 32;  // = 16
        delayCount = (unsigned)(digN) * decimationFactor;
    }

    void TestPortSwitches(void);

    void MeasureMiddleSwitches(PortsAndAttenStruct ports[]);

    void TestMemoryStick(void);

    void TestExternalSource(void);

#ifdef UNUSED_CODE
    void TestCharacterizationFactors(void);

    void CheckVectorStandards(void);	
#endif //UNUSED_CODE
    void TestNoise(void);

#ifdef UNUSED_CODE
    void TerminateOutputsOfAllMuxes(void);

    void Set_Brick_PortModule_PortPath_Variables(PinM msrPin);

    void SetupForMeasure(PinM msrPin, FloatS testFreq);

    void SetupReceivePath(int msrRange, RFPortRcvModeS rcvMode, FloatS IF_atten);
#endif //UNUSED_CODE

    UnsignedS               BrickNum;
    UnsignedS               PortModuleNum;
    UnsignedS               PortNum;
    BoolS                   LOLowFreqBool;          // Set to true if (LOfreq < 3.4e9)
    FloatS                  HighSideCF;             // allows for correction of
                                                    // cartesian values for high side
                                                    // vs low side LO
    StringS                 BrickSerialNum;
    StringS                 BrickRev;

    unsigned digN; // dave dbm
    unsigned digM;
    float digSampleRate;
    float sampleFreq;
    float IFfreq;
    unsigned captureSize;
    unsigned complexData;
    unsigned capturesPerFreq;
    unsigned numUtps;
    float captureTime;
    float utpTime;
    unsigned long decimationFactor;
    unsigned long delayCount;

    unsigned m_testId;

}; 




