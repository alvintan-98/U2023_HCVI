// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarSourceUsingDownConverter.h
// Description: RF32 DCV source file
//

#ifndef RF32CALSCALARSOURCE_H
#define RF32CALSCALARSOURCE_H

#include "RF32Base.h"
#include "system/diag/SYSTEMDiag.h"


enum RF_CALIBRATION_STAGE
{
	RF_CALIBRATION_STAGE_1,
	RF_CALIBRATION_STAGE_2,
	RF_CALIBRATION_STAGE_3,
	RF_CALIBRATION_STAGE_4,
	RF_CALIBRATION_STAGE_5,
	RF_CALIBRATION_STAGE_6,
	RF_CALIBRATION_STAGE_LAST,
};

enum RF_SCA_SRC_CAL_BRICK
{
	RF_SCA_SRC_CAL_BRICK_EVEN,
	RF_SCA_SRC_CAL_BRICK_ODD,
	RF_SCA_SRC_CAL_BRICK_BOTH,
	RF_SCA_SRC_CAL_BRICK_LAST
};

enum RF_CAL_TESTED_QUANTITY
{
	RF_CAL_TEST_POWER,
	RF_CAL_TEST_POWER_2,
	RF_CAL_TEST_GAIN,
	RF_CAL_TEST_POWER_M4DB,
	RF_CAL_TEST_POWER_M8DB,
	RF_CAL_TEST_POWER_M12DB,
	RF_CAL_TEST_GAIN_M4DB,
	RF_CAL_TEST_GAIN_M8DB,
	RF_CAL_TEST_GAIN_M12DB,
	RF_CAL_TESTED_QUANTITY_LAST,
};



typedef EnumS1D<RF_SRC_PATH> RFSrcPathS1D;


class RF32CalScalarSourceUsingDownConverter : public RF32Base
{
public:
	RF32CalScalarSourceUsingDownConverter();

private:
// Characterization Parameter Variable Declarations
	BoolS EnableSingleStagePlot;
	BoolS PrintDevelopmentEngineeringData;
	BoolS PrintExecutionTimeData;
	BoolS Is2ndGenBrick;
	IntS PlotFileNameSuffix;
	IntS StageToRun;
	BoolS PlotRFSetup2Tone;
	BoolS PlotGeneratorOption2;
	BoolS PlotAdjacentPortModuleEnabled;
	BoolS LimitFocusedFrequenciesTo6GHz;
	IntS PlotOutputDSACode;
	IntS PlotPADigipotCode;
	IntS PlotPath;
    IntS SelectedSourcePort;
	IntS NumDebugFreqs;
    FloatS DebugFreq;
    BoolS UseDebugFreq;

	// Task Parameter Variable Declarations
	FloatS ScalarSourcePath1GainTolerance; // dB, Stage 1
	FloatS ScalarSourcePath1PowerTolerance; // dB, Stages 0, 1, 5
	FloatS ScalarSourceMaximumDigitizerMeasuredPower; // dB, Stages 2, 3, 4, 6
	FloatS ScalarSourceMeasuredPathPowerTolerance; // dB, Stages 2, 3, 4, 6
	FloatS ScalarSourcePathPowerRelativeToPath1Tolerance; // dB, Stage 2
	FloatS ScalarSourceOutputDSAGainTolerance; // dB, Stage 3
	FloatS ScalarSourceIncidentPathGainTolerance; // dB Stage 6
	FloatS ScalarSourceChildPathPowerRelativeToRefTolerance; // dB, Stages 2, 4
	FloatS ScalarSourceInternalDsa4LSBRelativeGainTolerance; // dB, Stage 0
	FloatS ScalarSourcePAHighPowerLimit;
	FloatS ScalarSourcePALowPowerLimit;
	FloatS ScalarSourcePARelativeGainTolerance; // dB, Stage 5
	FloatS ScalarSourceAutoLoadBoardDelay; // Seconds
	FloatS ScalarSourceDelayBetweenPrepareAndStartMeasure; // Seconds
	FloatS ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter; // Seconds

    FloatS ScalarSourceFirstTimeMeasureDelay; // Seconds
    FloatS ScalarSourceAdjacentPortChangeDelay; // Seconds
    FloatS ScalarSourceDDCTriggerPathChangeDelay; // Seconds
    FloatS ScalarSourceDDCTriggerTweakChangeDelay; // Seconds

	BoolS FactoryMode;              // assigned to the FactoryMode OpVar
	BoolS ResumeCal;                // assigned to the ResumeCal OpVar
	BoolS ForceFullCal;             // assigned to the ForceFullCal OpVar
	StringS UserCalModeString;      // assigned based on forceFullCal OpVar, FULL or SMART
	RFCalibrationScopeS UserCalMode; // assigned based on forceFullCal OpVar
	BoolS SeqentialBool;            // assigned to Sequential Characterization Parameter
	StringS EngineeringCalModeString;                   // assigned based on Sequential Characterization Parameter, SERIAL or PARALLEL
	RFEngineeringCalibrationModeS EngineeringCalMode;   // assigned based on Sequential Characterization Parameter
	RFSrcPathS1D SecondaryReferencePathsScalarSourceCal;
	BoolS DLogsPassed;
	BoolS CoefficientPassed;
	StringS AutoLoadBoardModeText;
	StringS m_AdjacentPortModuleStateText;
	float ChildPathNominalGainRelativeToParentPath[20];
	float m_RefSrcPathNominalGain;
	float m_RefSrcPathNominalOutputPower;
	float m_AutoLoadBoardOrCouplerGain;
	float m_ReceivePathNominalGain;
	float m_RefPathNominalMeasuredPower;
	float m_SecondarySrcPathNominalGain;
	float m_SecondarySrcPathNominalOutputPower;
	float m_SecondaryPathNominalMeasuredPower;
	float m_SecondaryPowerNominalRelativeToRefPower;
	float m_GeneratorLevel;
	RFRcvPathS m_ReceivePath;
	RFSrcPathS m_SourcePath;
	PinML m_Digitizers;
	StringS m_setupModeString;
	StringS m_PlotFileNameString;
	StringS m_PlotTitleString;
	StringS m_PlotTitleSetupModeString;
	StringS m_PlotTitleAdjacentPortModuleStateString;
	IntS m_GeneratorUnderCalNumbers;
	IntS m_GeneratorConnectedButOffNumbers;
	RFMeasureModeS m_RFMeasureMode;
	FloatS m_FrequencyFloatS;
	FloatM m_FrequencyFloatM;
	UnsignedS m_GeneratorOption;
	float m_DelayAfterPrepare;
	float m_DelayBetweenSetSourceAndMeasurePowerMeter;
	float m_AutoLoadBoardRelayDelay;
	bool m_FirstMeasure;
	unsigned int m_FrequencyTestIDIndex;
	unsigned int m_RFSetupModeTestIDIndex;
	unsigned int m_GeneratorOptionTestIDIndex;
	unsigned int m_GeneratorTestIDIndex;
	unsigned int m_AdjacentPortModuleStateTestIDIndex;
	unsigned int m_ReferencePathTestIDIndex;
	unsigned int m_ChildPathTestIDIndex;
	unsigned int m_TestedQuantityTestIDIndex;
	unsigned int m_OutputDSACodeTestIDIndex;
	unsigned int m_PAGainCodeTestIDIndex;
	unsigned int m_IncidentPathTestIDIndex;
	unsigned int m_BrickTestIDIndex;
	double m_Stage0SaveExecutionTime;
	double m_Stage1SaveExecutionTime;
	double m_Stage2SaveExecutionTime;
	double m_Stage3SaveExecutionTime;
	double m_Stage4SaveExecutionTime;
	double m_Stage5SaveExecutionTime;
	double m_Stage6SaveExecutionTime;
    bool StdfEnableRefMeas;

	typedef std::map<unsigned short, float> PAGainMap;
	PAGainMap m_PAGainModel;
	PAGainMap::iterator m_PAGainModelIterator;


	void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

	void Stage0ScalarSourceCalCore();
	void Stage1ScalarSourceCalCore();
	void Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE Stage);
	void Stage5ScalarSourceCalCore();
	FloatM1D Stage4ScalarSourceMeasureReferencePathPower(RFSetupModeS RFSetup, PinML& sourcePorts, PinML& activeSourcePorts, PinML& measurePorts, RFSrcPathS ReferencePath,
														 UnsignedS& GeneratorIndex, int AdjacentPortModuleState,
														 RF_CAL_FREQUENCY_RESTRICTION frequencyRestriction, bool IsDDC, int& rdgIndex, int DDCMode, ArrayOfFloatM1D& PowersArray);
	void Stage4ScalarSourceCharacterizeChildPath(RFSetupModeS RFSetup, PinML& sourcePorts, PinML& activeSourcePorts, PinML& measurePorts,
												 RFSrcPathS ChildPath, RFSrcPathS ReferencePath, UnsignedS& GeneratorIndex,
												 FloatM1D& MeasuredReferencePathPower, int AdjacentPortModuleState, bool IsDDC, int& rdgIndex, int DDCMode, ArrayOfFloatM1D& PowersArray);
	float GetGenLevelForPowerMeterAndSrcPath1(RFSetupModeS RFSetup);
	float GetGenLevelForDigitizer(RFSrcPathS Path, RF_CALIBRATION_STAGE Stage);

    FloatM1D GetStg5GenLevel(PinML& srcPorts, FloatS& level, FloatS& freq );  // Uses Stage 1 ref measurement per portmodule to determine the generator level to program

 	float GetSourcePathNominalGain(RFSrcPathS Path, RFSetupModeS RFSetup);
	float GetMeasurePathNominalGain(RFRcvPathS Path);
	float GetIncidentCouplerNominalGain();
	unsigned int GetPathTestIDIndex(RFSrcPathS SourcePath);
	unsigned int GetStage0TestID();
	unsigned int GetStage1TestID();
	unsigned int GetStage2TestID();
	unsigned int GetStage3TestID();
	unsigned int GetStage5TestID(int levelIdx);
	unsigned int GetStage6TestID();
	BoolS ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line);
    bool PortsHandleFrequency( PinML& ports, double freq);
    FloatM1D GetGenLevelByPortModType( PinML &ports, float &genLevel);
    float m_GenLevelAdder[2];
    void SetupGenLevelAddersByBrick();

};

#endif


