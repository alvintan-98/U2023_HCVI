// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureRF.h
// Description: RF32 DCV source file
//


#ifndef RF32VerifySCALARMEASURERF_H
#define RF32VerifySCALARMEASURERF_H

#include "RF32Base.h"
#include "include/dev/UTLRFDiagSupport.h"



class RF32VerifyScalarMeasureRF : public RF32Base
{

    BoolS EnableScalarVerify;       // assigned to Characterization Parameter
    BoolS EnableIncidentVerify;     // assigned to  Characterization Parameter
    BoolS EnableDig;                // assigned to Characterization Parameter
    BoolS EnablePlotDig;            // assigned to Characterization Parameter
    BoolS EnableDet;                // assigned to Characterization Parameter
    BoolS EnablePlotDet;            // assigned to Characterization Parameter
    IntS SelectedPort;              // assigned to Characterization Parameter
    IntS SelectedLevel;             // assigned to  Characterization Parameter
    IntS SelectedDiscriminator;     // assigned to  Characterization Parameter
	BoolS Enable_HIGH_SNR;			// assigned to  Characterization Parameter
                                    //
    FloatS SelectedFreq;            // assigned to Characterization Parameter
    IntS NumDebugFreqs;             // assigned to Characterization Parameter
    BoolS UseDebugFreq;             // assigned to Characterization Parameter
    FloatS DebugFreq;               // assigned to Characterization Parameter

    RFCalPortFreqList* pCalList;      // assigned from cal object

    void GetDlogComment( UTL::StringS &dlogComment,          // returned with Description, discriminator, and frequency in the string
                         const UTL::StringS &description,    // Describe the test
                         RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
                         const UTL::FloatS &freq,            // frequency Hz
                         const UTL::IntS &levelNum,          // level number
                         const UTL::IntS &pathNum,           // path associated with the level number ( different for Scalar and Incident)
                         const UTL::FloatS &msrlevel
                       );

    void GetCharParameters();


    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();           // Used to execute a Task
    void VerifyCalibration();
    void VerifyScalar();
    void VerifyIncident();
    void Verify( RF_MEASURE_MODE rfmode );
    bool IsFFLevelIndexOnly( int levelIndex, IntS& plotIndex);
    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    int GetScaMsrFreqIndex(FloatS freqS);


};

#endif

