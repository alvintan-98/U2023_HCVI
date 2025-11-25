#ifndef RFNHGLOBALS_H
#define RFNHGLOBALS_H

#include <map>
#include <vector>
#include <UnisonDiag.h>


// Type of Module under test
enum RF_MODTEST_MODULETYPE
{
	RF_MODTEST_NO_MODULE,
	RF_MODTEST_QPMODULE,
	RF_MODTEST_MUXMODULE,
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

	StringS GetSavePath();

	void SetDebugMode(UnsignedS DebugLevel = 1);
	
	void SaveSourceCalFactors(FloatS2D CalFactors, StringS CalFileName);
	// Saves 2-D array of Cal Factors to File
	//  Cal factor Names should be in the form TesterPort_FixturePort
	
//	void ReadSourceCalFactors(StringS CalFileName, StringS1D CalFactorNames);
	void ReadSourceCalFactors(StringS CalFileName);

	// Reads in Source Cal Factors to Memory
	
//	std::map<StringS, RF_PORT> GetPorts();
//	std::vector<RF_PORT> GetPorts(StringS Ports);
	
	FloatS2D ReadSrcFile(StringS File, StringS NewUnits = "Hz");
	StringS1D SearchSrcFiles(StringS1D Headers, StringS Directory = "../Limits/");
	StringS SearchSrcFile(StringS FileName, StringS Directory = "../Limits/");
	
	void SetFixture(RFModTestFixtureTypeS FixtureType);
	
	void SetSavePath(StringS Path);
	
	void SetModuleType(RFModTestModuleTypeS ModuleType);
	/* Sets The Type of Module Under Test */
	
	//void SetPorts(StringS J1ToJ4, StringS J5ToJ8 = "");
//	void SetModule(UnsignedS Brick, UnsignedS ModuleNum, UnsignedS Cage, UnsignedS MSBOffset);
	
	//	void RefreshMembers(bool slot, bool offset);
	
	//void PrintGlobals();
}

#endif
