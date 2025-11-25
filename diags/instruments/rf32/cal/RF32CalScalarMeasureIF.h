// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureIF.h
// Description: RF32 DCV source file
//

#ifndef RF32CALSCALARMEASUREIF_H
#define RF32CALSCALARMEASUREIF_H


#include "RF32Base.h"


class RF32CalScalarMeasureIF : public RF32Base
{
    BoolS EnableDeltaPath;       // characterization parameter
    BoolS EnableDeltaDig;        // characterization parameter
    BoolS EnableDeltaDet;        // characterization parameter
    BoolS EnablePlotDeltaPath;   // characterization parameter
    BoolS EnablePlotDeltaDig;    // characterization parameter
    BoolS EnablePlotDeltaDet;    // characterization parameter
    IntS SelectedModule;         // characterization parameter
    IntS SelectedDiplexer;       // characterization parameter
	IntS SelectedFilter;         // characterization parameter
	IntS SelectedDSA;            // characterization parameter
    FloatS MsrLevel1BelowMax;    // characterization parameter
    FloatS MsrLevel2BelowMax;    // characterization parameter
    IntS OverrideCalMode;        // characterization parameter
	void GetCharParameters();    // Encapsulates getting all of the Characterization Parameters used in this task

    BoolS TaskIsInCalMode;            // true=calibration, false=verification
	void GetTaskParameters();    // Encapsulates getting all of the Task Parameters used in this task

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method
//	RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup

	FloatS MaxMsrLevel;               //
	FloatS MsrFreq;                   //
	FloatS MsrLOOffset;
	FloatS MsrOccupiedBW;

	PinML TrigOutPins;				  // for triggering
	PinML DigitizerPins;			  // for triggering

    void InitParams();                // Used to initialize Task data

    void TaskSetup();                 // Hardware setup

    void DCVTaskExecute();            // Used to execute a Task

    void TaskCleanup(bool is_reset);  // Cleanup hardware setup

    void UpdateCharParams();          // Used to update Char parameters

    void ScalarMeasureIFDeltaPathGain();
    void ScalarMeasureIFDeltaDigitizerGain();
	void SetDeltaPathGainCalFactors( const PinML& msrPort, const RFPortDiplexerS& diplexer, const RFDSAS& dsa, const RFPortFilterS& filter, const FloatS& gainCalValue );
	void SetDeltaDigGainCalFactor( const PinML& msrPort, const PinML digPin, const int ampOption, const double sampleFreq, const FloatS& gainCalValue ); 
	void SetDeltaDetGainOffsetCalFactors( const PinML& msrPort, const FloatS& gainCalValue, const FloatS& offsetCalValue );

	void GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
													const UTL::StringS &description,    // Describe the test
                                                    const RFPortDiplexerS& diplexer,
													const RFPortFilterS& filter,
													const RFDSAS& dsa,
                                                    const UnsignedS& converterOption,
													const UnsignedS& ampOption,
													const UnsignedS& digOption,
                                                    const UTL::FloatS &msrlevel         // msrlevel in dBm
													);
    void PlotDetecterVsDigitizer(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts);

};

#endif


