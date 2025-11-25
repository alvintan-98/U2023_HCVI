// Copyright (C) Cohu Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 9, 2019
// File: RAVENCheckPortModuleIF.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"


class RAVENCheckPortModuleIF : public RAVENBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters
	void SetupDigitizer(PinM pin, FloatS LOOffset);

	// Digitizes and measures power on pin that has been setup with same LOOffset passed into SetMeasureUser
	// uses CalculateBin()
	// returns power and time data array for further processing
	FloatS MeasurePower(PinM pin, FloatS LOOffset, FloatS1D &timeData);

	//int CalculateBin(int    NumSamples, // (in)    number of samples
	//				 double Fs,         // (in)    sampling frequency
	//				 double Ftone);     // (in)    desired tone frequency

private:
	RFCalPortFreqList*      pCalList;               // assigned from cal object

    // Characterization Parameter varables
	IntS 		SelectedPort;
	BoolS 		EnableFilterPlots;

};


class RAVENCheckPortModuleIFCleanup : public RAVENBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

}; 

