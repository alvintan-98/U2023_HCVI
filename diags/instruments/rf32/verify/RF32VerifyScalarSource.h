// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarSource.h
// Description: RF32 DCV source file
//


#ifndef RF32VERIFYSCALARSOURCE_H
#define RF32VERIFYSCALARSOURCE_H

#include "RF32Base.h"

enum RF_SCALAR_SOURCE_VERIFY_TESTED_QUANTITY
{
	RF_SCALAR_SOURCE_VERIFY_TEST_POWER,
	RF_CAL_TESTED_QUANTITY_LAST,
};


class RF32VerifyScalarSource : public RF32Base
{
public:

	// properties
	FloatS1D ScalarSourceVerifyLevels;
	FloatM m_Level;
	unsigned int m_RFSetupModeTestIDIndex;
	unsigned int m_GeneratorOptionTestIDIndex;
	unsigned int m_AdjacentPortModuleStateTestIDIndex;
	unsigned int m_LevelTestIDIndex;
	unsigned int m_GeneratorTestIDIndex;
	unsigned int m_BrickTestIDIndex;
	int m_PathTestIDIndex;
	StringS m_setupModeString;
	UnsignedS m_GeneratorOption;
	StringS m_AdjacentPortModuleStateText;
	FloatM m_FrequencyFloatM;
	unsigned int m_FrequencyTestIDIndex;
	float m_DelayBetweenSetSourceAndMeasurePowerMeter;
	float m_AutoLoadBoardRelayDelay;
	unsigned int m_TestedQuantityTestIDIndex;
	StringS m_PlotFileNameString;
	StringS m_PlotTitleString;
	StringS m_PlotTitleSetupModeString;
	StringS m_PlotTitleAdjacentPortModuleStateString;
	IntS m_PlotTitleGeneratorUnderCalNumber;
	IntS m_PlotTitleTone1GeneratorNumber;
	IntS m_PlotTitleTone2GeneratorNumber;
    IntS ScaSrcVerSelectedPort;
    FloatS SelectedFreq;
	IntS NumDebugFreqs;
    FloatS DebugFreq;
    BoolS UseDebugFreq;
	BoolS LimitLevelsAtNonDiagnosticFrequencies;

	// constructor
	RF32VerifyScalarSource();

	// methods
	void ScaSrcSetMuxOutputDSAsTo0(IntS numPorts);

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

	void ScalarSourceVerifyCore(RFPortListRestrictionS  FreqRestriction);

	unsigned int GetTestID();

	BoolS ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line);


};

#endif

