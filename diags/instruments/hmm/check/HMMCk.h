#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////
//
// Module: HMMCk.h
//
// Purpose: Class declarations for HMM (Harmonic Measurement Module) checker tasks.
//
// History:
//   20140905 - Created
//
///////////////////////////////////////////////////////////////////////////////////

#include "HMMBase.h"


class HMMCkSetup : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

};


class HMMCkFirmwareRevision : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

};


class HMMCkModuleController : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

};


class HMMCkPowerMonitors : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

};


class HMMCkTemperature : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

};


class HMMCkRFConnections : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters
	void PlotFrequencyDomain(
	   FloatS1D& inArray,                  // the FloatS1D inArray
	   const StringS& plotFileName,        // plotFileName,
	   const StringS& title,               // plotTitle,
	   const FloatS& sampleRate            // sampleRate,
	   );

private:

    // Characterization Parameter varables
	IntS 		SelectedRFPort;
	BoolS 		EnableFrequencyDomainPlots;
	BoolS 		EnableFrequencyResponsePlots;

}; 


class HMMCkIF : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

	// Digitizes and measures power on pin that has been setup with same LOOffset passed into SetMeasureUser
	// uses CalculateBin()
	// returns power and time data array for further processing
	
	void SetupDigitizer(PinM pin, FloatS LOOffset, const std::string &digType);
	FloatS MeasurePower(PinM pin, FloatS LOOffset, FloatS1D &timeData, const std::string &digType);

	//int CalculateBin(int    NumSamples, // (in)    number of samples
	//				 double Fs,         // (in)    sampling frequency
	//				 double Ftone);     // (in)    desired tone frequency

private:

    // Characterization Parameter varables
	IntS 		SelectedHMMPort;
	BoolS 		EnableFilterPlots;

};


class HMMCkCleanup : public HMMBase
{
	void InitParams();                  // Used to initialize Task data
	void TaskSetup();                   // Hardware setup
	void DCVTaskExecute();              // Used to execute a Task
	void TaskCleanup(bool is_reset);    // Cleanup hardware setup
	void UpdateCharParams();            // Used to update Char parameters

}; 

