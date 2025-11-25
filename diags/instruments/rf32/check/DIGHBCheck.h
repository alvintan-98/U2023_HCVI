#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheck.h
//
// Purpose: Class declaration for HB (Humming Bird) checker tests.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////


#include "RF32Base.h"
#include "system/diag/SYSTEMDiag.h"
//#include "DcvReg.h"
#include "dev/DcvReg.h"
#include "XDB/Phoenix/derived/registers/HBDIG.h"

// NAMESPACES
using namespace LTXC::HBDIG::SEG1::HBDIG;
using namespace LTXC::HBDIG::SEG1::CPIN;

// CONSTANTS
const unsigned short HB_CHANNELS	= 4;
const unsigned short HB_COAXS		= 2;

enum  HB_RLY
{
	HB_IFAB_RLY,
	HB_IFAB_COM_RLY,
	HB_FLT_BYP_RLY,
	HB_FLT_IN_RLY,
	HB_FLT_OUT_RLY,
	HB_ADCLS_IN_RLY,
	HB_ADCLS_OUTP_RLY,
	HB_ADCLS_OUTN_RLY,
	HB_ADCHS_IN_RLY,
	HB_ADCHS_OUTP_RLY,
	HB_ADCHS_OUTN_RLY,
	HB_RLY_NUM
};

// INCREMENT OPERATORS for ENUMS
inline HB_RLY&	operator++(HB_RLY& c)   { return c = HB_RLY(c + 1); }



class DIGHBCheckFpgaRev : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
     
};

class DIGHBCheckPowerMonitors : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
     
};

class DIGHBCheckTemperature : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
     
};

// derived class from dcvReg
class DIGHBdcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};

struct phxRegInfo;
class DIGHBCheckRegisters : public RF32Base
{
	static LTXC::DCVAPI::DiagStatus DIGHBRegisterTest(
		const utl_IPinML& iPins,
		int   max_channels_per_section,
		const struct phxRegInfo *phxInfo);
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
	static int m_verbose;
};

class DIGHBCheckRelayCount : public RF32Base
{
    LTXC::DCVAPI::DiagStatus DIGHBResetRelayTest(PinM digPin, IntS digSlotNum);
    LTXC::DCVAPI::DiagStatus DIGHBReportRelayCountTest(PinM digPin, IntS digSlotNum);
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();
private:
	BoolS   		RelayCycleCountReset;      // Characterization Parameter
    BoolS     RemoveDataFiles;      // Characterization Parameter

};

class DIGHBCheckMemory : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
     
};

class DIGHBCheckAdc : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
	UnsignedM1D DigitizePattern(const PinM& InputPin, const UnsignedS& NumSamples, const FloatS& SampleRate, const unsigned short& pattern);
	BoolS IsPatternValid(const unsigned short& pattern);
	BoolS IsPatternRepeatable(const UnsignedM1D patternData);
};

class DIGHBCheckSamples : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
	void GetCharParameters();         
	void DigitizeAndMeasurePower(PinM rfPin, UnsignedS digitizerOption, double sampleRate, double LOOffset, double& power, FloatS1D& freqArray);
	bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);
	void PlotFrequencyDomain(
							FloatS1D& inArray,                  // the FloatS1D inArray
							const StringS& plotFileName,        // plotFileName,
							const StringS& title,               // plotTitle,
							const FloatS& sampleRate            // sampleRate,
							);


private:
	std::set< StringS > TestedDigChanSet;
	IntS   		SelectedDigOption;      // Characterization Parameter
	BoolS       EnablePlot;             // Characterization Parameter
};

class DIGHBCheckFilters : public RF32Base
{
	void InitParams();
	void TaskSetup();
	void DCVTaskExecute();
	void TaskCleanup(bool is_reset);
	void UpdateCharParams();
	void GetCharParameters();         
	FloatS MeasurePower(PinM rfPin, FloatS LOOffset, FloatS sampleRate, DSPFilterTypeS filterType, FloatS filterFreq);
	bool GetDigitizerInfo(PinM rfPin, StringS& digInfoString, UnsignedS& channel, UnsignedS& coaxIndex);
	BoolS IsDigChanTested(const StringS& digInfoString);

private:
	std::set< StringS > TestedDigChanSet;
	IntS   		SelectedFilter;      // Characterization Parameter
	IntS   		SelectedDigOption;      // Characterization Parameter
	BoolS       EnableFilterPlots;      // Characterization Parameter

}; 

class DIGHBCheckSyncBus : public RF32Base
{
	void InitParams();               
	void TaskSetup();                
	void DCVTaskExecute();           
	void TaskCleanup(bool is_reset); 
	void UpdateCharParams();         
	void DigitizeAndMeasurePower(PinM rfPin, int sync_line, double sampleRate, double LOOffset, double& power);
	bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);
	BoolS IsDigChanTested(const StringS& digInfoString);

private:
	std::set< StringS > TestedDigChanSet;
};



