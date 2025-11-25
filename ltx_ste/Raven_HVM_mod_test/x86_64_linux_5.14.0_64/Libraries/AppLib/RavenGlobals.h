#ifndef HMMGLOBALS_H
#define HMMGLOBALS_H

#define EXCLUDE_DATACORE
#include <map>
#include <vector>
#include <Unison.h>
#include <UnisonDiag.h>
#include <UnisonIncludeDiag.h>
#include <UnisonBIFs.h>
#include <DiagCommonSupport.h>
#include <math.h>
#include "RF32.h"
#include "StepBusIo.h"

// Type of Module under test
enum RF_MODTEST_MODULETYPE
{
	RF_MODTEST_NO_MODULE,
	RF_MODTEST_SRC_MODULE,
  RF_MODTEST_PORT_MODULE,
	RF_MODTEST_MSB
};

typedef EnumS<RF_MODTEST_MODULETYPE> RFModTestModuleTypeS;

//UTL_RF_CAL_OBJECT* RF32CalObj; // need for getting calfactors

// This is the type of fixturing between the RF Tester and Module Under test
//  AKA AdapterBoard
enum RF_MODTEST_FIXTURETYPE
{
	RF_MODTEST_DIRECT_CABLES,
	RF_MODTEST_COAX_FIXTURE_1,
	RF_MODTEST_COAX_FIXTURE_2  // Not currently used
};

typedef EnumS<RF_MODTEST_FIXTURETYPE> RFModTestFixtureTypeS;

enum PORT_RCV_MODE
{
	ALL=0,
  SCALAR =1,
  REFLECTED_HP=2,
  INCIDENT=3,
  REFLECTED=4
};

typedef EnumS<PORT_RCV_MODE> RFPortRcvMode1S;
	
void SetGlobals(
		RFModTestModuleTypeS ModuleType,
		RFModTestFixtureTypeS FixtureType,
		UnsignedS Brick,
		UnsignedS ModuleNum,
		UnsignedS Cage,
		UnsignedS MSBOffset,
        StringS Path );
	// SetGlobals is a Convenience Function to set most common
	// global settings in one spot in the TestTool
	// Calls all other global settings functions


namespace Globals
{

	UnsignedS GetBrick();
	UnsignedS GetModule();
	UnsignedS GetCage();
	UnsignedS GetSlot();
	UnsignedS GetOffset();
	
	StringS GetSerialNum();
	StringS GetPartNum();
	StringS GetBoardVer();
	StringS GetBoardRev();

	TMResultS SetEepromId(StringS ModulePartNum, StringS ModuleVariantNum, StringS ModuleBoardRev, StringS ModuleSerialNum);
	//TMResultS GetEepromId(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum);
  //TMResultS GetEepromId(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum);
	TMResultS GetEepromId(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum);
  TMResultS GetEepromIdMux(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum);
  TMResultS GetEepromIdPort(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum);
	RFModTestModuleTypeS GetModuleType();
	/* Returns the of Module that is currently under Test */

  RF_PORT GetPort(StringS Port);
	RF_PORT GetPort(UnsignedS Port);

	RF_PORT GetTesterPort(StringS ModulePort);
	// Gets correct RF Tester Port# based on ModulePort & current
	// setting of moduletype

	//PinM GetPortPin(StringS Port);
	//PinM GetPortPin(UnsignedS Port);

	PinM GetTesterPortPin(StringS ModulePort);
	// Gets correct RF Tester Port# based on ModulePort & current

	PinML GetTesterPortPins(StringS Ports);
	// Gets correct RF Tester Port#'s based on Ports (string of comma-separated J#'s)

	UnsignedS GetGPIBAddr_6_to_8GHz_Generator(StringS ModulePort);
	// Gets the GPIB address of the generator that can be used to source to the Module Directly (for 6-8GHz measurements)

	FloatS Get_Modtest_SourceCalFactor(FloatS Freq, StringS TestModulePort);
	// Gets a Source Cal factor based on a Freq and ModuleUnderTest_PortConn (eg, J1, J2, etc)

	StringS2D GetCalibrationPortList();
	//  After fixture mode is set, gets port list from Globals
	//  returns list of port pairs in the form (TesterPort1, GPIB_Addr1, FixturePort1), (TesterPort1, GPIB_Addr1, FixturePort1), etc. 


	StringS GetSavePath();

	void SetDebugMode(UnsignedS DebugLevel = 1);

#if 0	
	void SaveSourceCalFactors(FloatS2D CalFactors, StringS CalFileName);
	// Saves 2-D array of Cal Factors to File
	//  Cal factor Names should be in the form TesterPort_FixturePort
#endif
	
//	void ReadSourceCalFactors(StringS CalFileName, StringS1D CalFactorNames);
	void ReadSourceCalFactors(StringS CalFileName);

	// Reads in Source Cal Factors to Memory
	
	std::map<StringS, RF_PORT> GetPorts();
	std::vector<RF_PORT> GetPorts(StringS Ports);
#if 1
	FloatS2D ReadSrcFile(StringS File, StringS NewUnits = "Hz");
#endif

	StringS1D SearchSrcFiles(StringS1D Headers, StringS Directory = "../Limits/");
	StringS SearchSrcFile(StringS FileName, StringS Directory = "../Limits/");
	
	void SetFixture(RFModTestFixtureTypeS FixtureType);
	
	void SetSavePath(StringS Path);
	
	void SetModuleType(RFModTestModuleTypeS ModuleType);
	/* Sets The Type of Module Under Test */
	
	void SetPorts(StringS J1ToJ4, StringS J5ToJ8 = "");
	void SetModule(UnsignedS Brick, UnsignedS ModuleNum, UnsignedS Cage, UnsignedS MSBOffset);
	
	//	void RefreshMembers(bool slot, bool offset);
	
	void PrintGlobals();
}

#endif
StringS DateTimeStamp();
IntS PromptUserForOk(std::string message);
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);

