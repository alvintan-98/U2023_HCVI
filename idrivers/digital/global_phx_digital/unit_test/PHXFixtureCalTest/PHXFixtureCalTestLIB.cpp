////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary TEllgren
// Module:      PHXFixtureCalTestLIB.cpp
//
// Description:
//      Hardware unit test for testing UTLCalibrateFixture API.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>
#include <corelib/caldata/CalFile.h>
#include "dev/UTL_ModelSupport.h" // for UTLCalibration
#include "UTL_ModelInterface.h" // for UTL_FixtureCalibration
#include "dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"	// registers
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"	// registers

using namespace LTXC;
using namespace LTXC::Core;

using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_MP1::SEG1::PAT;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
//----------------------------------------------------------------------------
class TestMsg 
{
public:
  TestMsg(std::string msg) : _msg(msg) {
        std::cout << "========================================" << std::endl;
        std::cout << "Entering TEST(" << _msg << ")" << std::endl;
    }

    ~TestMsg() {
        std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
    }
private:
  const std::string  _msg;
};


//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  TestMsg tm("ExtendedValidation");
  char const pinname[] = "AllPins";
  char const IUname[] = "";
  char const drivername[] = "digital";
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}


// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  // run on simulator only
  if (!IsSim())
    return;
    
  TestMsg tm("NegativeTests");
  BoolS LoadFromFile(true);
  PinML TestPins("AllPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile(""); // Loading an empty string.
  
  if (IsSim()) {
      setenv("CAL_DEBUG", "1", 1); // to force the fixture Cal to happen in sim
      setenv("ev_TcalNoPrompt", "1", 1); // don't ask to remove the part from the DUT
  }

  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status.AnyEqual(TM_FAIL));

} 


bool checkCalFileValues(StringS CalibrationFile, const UTL::PinML& pins, std::map<std::string, double> expectedValues)
{
    IMPORT_UT_CONTEXT();

    bool status = true;
    Core::CalData SavedLengths;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += CalibrationFile;
    FilePath += ".xml";
    SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
    SavedLengths.load();				// load in factors
    const Core::CalData::Element &root(SavedLengths.root());
    const Core::CalData::Element &lengths(root["DIBLengths"]);
    
    const utl_IPinML PI = UTL_GetInternalPinML(pins);
    utl_IPinMLIter p1;
    FloatM1D Offs(pins.GetNumPins(), -100.0);
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    string Buff;
    utl_IRWFloatM1DIter FD(Offs, p1);
    for (p1 = PI.Begin(); !p1.End(); ++p1) {
	const char *res_name = RM -> GetResourceName((*p1).GetResource());
	if (res_name != NULL) {
	    if (lengths.find(res_name) != NULL) {
		double fileValue  = lengths[res_name].getD();
		std::string rscName(res_name);
		std::map<std::string, double>::iterator eiter = expectedValues.find(rscName);
		if (eiter != expectedValues.end()) {
		    double expVal = eiter->second;
		    CHECK_CLOSE( expVal, fileValue, 1.0e-12);
		    if (fileValue < expVal - 1.0e-12 || fileValue > expVal +1.0e-12)
			status = false;
		}
	    }
        }
        else{
	    cout << "TestPHXFixtureCal_DoTDR: No factor length found for " << std::setw(16) << left << res_name << " in " << FilePath << endl;
	    CHECK( false ); // force a fail
	    status = false;
        }
    }
return status;
}

std::map<std::string, double> adapterboardValues = {
    {"Slot3.DP_0", 147.5e-12},
    {"Slot3.DP_1", 42.5e-12},
    {"Slot3.DP_2", 40.5e-12},
    {"Slot3.DP_3", 54.0e-12},
    {"Slot3.DP_32", 147.5e-12},
    {"Slot3.DP_33", 42.5e-12},
    {"Slot3.DP_34", 40.5e-12},
    {"Slot3.DP_35", 54.0e-12},
    {"Slot13.DP_0_D0", 75e-12},
    {"Slot13.DP_0_D1", 78e-12},
    {"Slot13.DP_0_D2", 83e-12},
    {"Slot13.DP_0_D3", 64e-12},
    {"Slot14.DP_0_D0", 75e-12},
    {"Slot14.DP_0_D1", 78e-12},
    {"Slot14.DP_0_D2", 83e-12},
    {"Slot14.DP_0_D3", 64e-12},
    {"Slot10.TX_1_P", 87.5e-12},
    {"Slot10.TX_2_P", 82.5e-12},
    {"Slot10.TX_3_P", 82.4e-12},
    {"Slot10.TX_4_P", 84.0e-12},
    {"Slot10.TX_5_P", 87.5e-12},
    {"Slot10.TX_6_P", 82.5e-12},
    {"Slot10.TX_7_P", 82.4e-12},
    {"Slot10.TX_8_P", 84.0e-12},
    {"Slot15.DP_0", 4.202e-9},
    {"Slot15.DP_1", 4.239e-9},
    {"Slot15.DP_2", 4.169e-9},
    {"Slot15.DP_3", 4.244e-9},
    {"Slot15.DP_32", 4.202e-9},
    {"Slot15.DP_33", 4.239e-9},
    {"Slot15.DP_34", 4.169e-9},
    {"Slot15.DP_35", 4.244e-9},
};

void clearSkewData(const PinML& gxTestPins, const PinML& mpTestPins)
{

    IMPORT_UT_CONTEXT();
    utl_IPinML gxIPins  = UTL_GetInternalPinML(gxTestPins);
    utl_IPinML mpIPins  = UTL_GetInternalPinML(mpTestPins);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = gxIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    
	    // write all pins to 0x3FF, invalid value
	    
	    reg.write(TGCAL_STB0A, 0x3FF);
	    reg.write(TGCAL_STB1A, 0x3FF);
	    reg.write(TGCAL_STB1B, 0x3FF);
	    reg.write(TGCAL_STB0B, 0x3FF);
	}
    }
    
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = mpIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    
	    // write all pins to 0x3FF, invalid value
	    
	    reg.write(TX_PORT2PORT_DESKEW, 0x7FF);
	    reg.write(RX_PORT2PORT_DESKEW, 0x7FF);
	}
    }

    
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = mpIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    
	    // read all pins to 0x3FF, invalid value
	    int32 val;
	    val = reg.read(TX_PORT2PORT_DESKEW);
	    CHECK_EQUAL(0x7FF, val);
	    val = reg.read(RX_PORT2PORT_DESKEW);
	    CHECK_EQUAL(0x7FF, val);
	}
    }

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = gxIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    
	    // read all pins to 0x3FF, invalid value
	    int32 val;
	    val = reg.read(TGCAL_STB0A);
	    CHECK_EQUAL(0x3FF, val);
	    val = reg.read(TGCAL_STB1A);
	    CHECK_EQUAL(0x3FF, val);
	    val = reg.read(TGCAL_STB1B);
	    CHECK_EQUAL(0x3FF, val);
	    val = reg.read(TGCAL_STB0B);
	    CHECK_EQUAL(0x3FF, val);
	}
    }
    
}

void checkSkewData(const PinML& gxTestPins, const PinML& mpTestPins,
		   std::map<int, std::vector<int>>& gxExpectedSkew,
		   std::map<int, std::vector<int>>& mpExpectedSkew)
{
    bool debug = false;

    std::cout << " read After FixtureCalibration" << std::endl;
    IMPORT_UT_CONTEXT();
    utl_IPinML gxIPins  = UTL_GetInternalPinML(gxTestPins);
    utl_IPinML mpIPins  = UTL_GetInternalPinML(mpTestPins);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = gxIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    int site = *siteItr;
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    // read all pins to 0x3FF, invalid value
	    int32 val;
	    val = reg.read(TGCAL_STB0A);
	    if (debug)
		std::cout <<  "pinIndex = " << pinIdx << " site = " << site <<  " TGCAL_STB0A = " << val << std::endl;
	    CHECK_EQUAL(gxExpectedSkew[site][pinIdx], val);
	    val = reg.read(TGCAL_STB1A);
	    if (debug)
		std::cout << "pinIndex = " << pinIdx << " site = " << site << " TGCAL_STB1A = " << val << std::endl;
	    CHECK_EQUAL(gxExpectedSkew[site][pinIdx], val);
	    val = reg.read(TGCAL_STB1B);
	    if (debug)
		std::cout << "pinIndex = " << pinIdx << " site = " << site << " TGCAL_STB1B = " << val << std::endl;
	    CHECK_EQUAL(gxExpectedSkew[site][pinIdx], val);
	    val = reg.read(TGCAL_STB0B);
	    if (debug)
		std::cout << "pinIndex = " << pinIdx << " site = " << site << " TGCAL_STB1A = " << val << std::endl;
	    CHECK_EQUAL(gxExpectedSkew[site][pinIdx], val);
	}
    }

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter piter = mpIPins.Begin(*siteItr); !piter.End(); piter++) {
	    int pinIdx =(*piter).GetPinIndex();
	    int site = *siteItr;
	    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
	    reg.setResource(rsrc);
	    int32 val;
	    val = reg.read(TX_PORT2PORT_DESKEW);
	    if (debug)
		std::cout <<  "pinIndex = " << pinIdx << " site = " << site << " TX_PORT2PORT_DESKEW = " << val << std::endl;
	    // The second index for mp is the register index, mp has the same values for the pins, different values for registers
	    CHECK_EQUAL(mpExpectedSkew[site][0], val);
	    val = reg.read(RX_PORT2PORT_DESKEW);
	    if (debug)
		std::cout <<  "pinIndex = " << pinIdx << ". site = " << site << " RX_PORT2PORT_DESKEW = " << val << std::endl;
	    CHECK_EQUAL(mpExpectedSkew[site][1], val);
	}
    }
}


TEST(TestPHXFixtureCal_GX_MP_D96_LoadCalFileTest_ValuesInCalFile)
{
  if (! IsSim() )
    return;

  TestMsg tm("TestPHXFixtureCal_GX_MP_D96_LoadCalFileTest1");
  BoolS LoadFromFile(true);
  PinML TestPins("AllDigitalPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCal_GX_MP_D96");
  PinML gxTestPins("GXTestPins");
  PinML mpTestPins("MPTestPins");
  TMResultM status;

  UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
  EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));


  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == true GX, MP, and D96, file exists, all pins defined in CalFile and Adapterboard" << std::endl;
  std::cout << "CalFile = " << CalibrationFile << ", Adapterboard = PHXAdapterboard" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  
  clearSkewData(gxTestPins, mpTestPins);
  std::map<int, std::vector<int>> gxExpectedSkew;
  std::vector<int> gsite1Data = {6, 4};
  std::vector<int> gsite2Data = {15, 8};
  gxExpectedSkew[1] = gsite1Data;
  gxExpectedSkew[2] = gsite2Data;
  
  std::map<int, std::vector<int>> mpExpectedSkew;
  std::vector<int> msite1Data = {1977, 1597};
  std::vector<int> msite2Data = {1980, 1595};
  mpExpectedSkew[1] = msite1Data;
  mpExpectedSkew[2] = msite2Data;
  
  // run fixture calibration with LoadFromFile = TRUE and calfile exsits, this will
  // load from the cal file and then update the values in the cal file
  status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status == TM_PASS);
  
  
  std::map<std::string, double> expectedValues = adapterboardValues;
  expectedValues["Slot3.DP_0"] = 61.1e-12;    // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_1"] = 4.87e-9;    // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_2"] = 40.5e-12;    // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_3"] = 54.0e-12;    // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_32"] =  47.5e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_33"] =  85.3e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_34"] =  40.5e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot3.DP_35"] =  54.0e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot13.DP_0_D0"] = 87e-12 ; // value from calFile not defined in adapterboard
  expectedValues["Slot13.DP_0_D1"] = 77e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot13.DP_0_D2"] = 82e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot13.DP_0_D3"] = 93e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot14.DP_0_D0"] = 87e-12 ; // value from calFile not defined in adapterboard
  expectedValues["Slot14.DP_0_D1"] = 77e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot14.DP_0_D2"] = 82e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot14.DP_0_D3"] = 93e-12;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_0"] = 4.131e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_1"] = 4.529e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_2"] =  5.112e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_3"] =  3.786e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_32"] = 4.131e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_33"] = 4.529e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_34"] = 5.112e-9;  // value from calFile not defined in adapterboard
  expectedValues["Slot15.DP_35"] = 3.786e-9;  // value from calFile not defined in adapterboard
  
  std::cout << "Verify CalFile updates (combined values of AdapterBoard and origintal CalFile" << std::endl;
  
  // verify the values in the calfile are correct.
  bool fileStatus = checkCalFileValues(CalibrationFile, TestPins, expectedValues);
  CHECK(true == fileStatus);
  
  // cause cal factors to be write to the skew registers
  pat_setup->LoadTiming();
  checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
  ev_RunTime.Zap();
}


TEST(TestPHXFixtureCal_GX_MP_D96_LoadFromFile_MissingValuesErr)
{
  if (! IsSim() )
    return;

  TestMsg tm("TestPHXFixtureCal_GX_MP_D96_LoadFromFile_MissingValuesErr");
  BoolS LoadFromFile(true);
  PinML TestPins("AllDigitalPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCal_GX_MP_D96");
  PinML gxTestPins("GXTestPins");
  PinML mpTestPins("MPTestPins");
  TMResultM status;

  UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
  EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));

  // run fixture calibration with LoadFromFile = TRUE and calfile exsits but has
  // missing values. this will load from the cal file and give errors for the missing
  // values, the calfile  will not be updated because of the load errors.
  StringS CalibrationFile2("FixtureCal_GX_MP_D96_MissingValues");
  
  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == true GX, MP and D96, file exists, missing definitions, causes error" << std::endl;
  std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboard" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  
  status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
  CHECK(status == TM_FAIL);
  
  ev_RunTime.Zap();
}



TEST(TestPHXFixtureCal_GX_MP_D96_LoadCalFile_ValuesInAdapterBoard)
{
    TestMsg tm("TestPHXFixtureCal_GX_MP_D96_LoadCalFile_ValuesInAdapterBoard");
    BoolS LoadFromFile(true);
    PinML TestPins("AllDigitalPins");
    PinML gxTestPins("GXTestPins");
    PinML mpTestPins("MPTestPins");
    TMResultM status;
	
    // load Adapterboard that has all the cal values defined
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboardAllCalValues", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboardAllCalValues") );
    }

    UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));

    std::cout << std::endl;
    StringS CalibrationFile2("FixtureCalLBValuesGX_MP_D96");
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << "Load from CalFile == true GX, MP,  and D96, CalFile does not exist, all values defined in Adapterboard" << std::endl;
    std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboardAllCalValues" << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    
    clearSkewData(gxTestPins, mpTestPins);
    std::map<int, std::vector<int>> gxExpectedSkew;
    std::vector<int> gsite1Data = {15, 4};
    std::vector<int> gsite2Data = {15, 4};
    gxExpectedSkew[1] = gsite1Data;
    gxExpectedSkew[2] = gsite2Data;
    
    std::map<int, std::vector<int>> mpExpectedSkew;
    std::vector<int> msite1Data = {1980, 1595};
    std::vector<int> msite2Data = {1980, 1595};
    mpExpectedSkew[1] = msite1Data;
    mpExpectedSkew[2] = msite2Data;
    
    
    
    // run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
    // The Adapterboard defines all the values. This will load the values from the
    // Adapterboard.
    status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
    CHECK(status == TM_PASS);

    std::cout << "Verify CalFile was not created, data was loaded from Adapterboard values" << std::endl;
    // verify cal file was not created
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += CalibrationFile2;
    FilePath += ".xml";
    struct stat stbuf;
    int fileStat = stat(FilePath, &stbuf);
    CHECK(fileStat == -1);

    
    pat_setup->LoadTiming();
    checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
    
    ev_RunTime.Zap();
}



TEST(TestPHXFixtureCal_GX_MP_D96_LoadCalFile_ExecuteTDR)
{
    TestMsg tm("TestPHXFixtureCal_GX_MP_D96_LoadCalFile_ExecuteTDR");
    BoolS LoadFromFile(true);
    PinML TestPins("AllDigitalPins");
    PinML gxTestPins("GXTestPins");
    PinML mpTestPins("MPTestPins");
    TMResultM status;

    // load Adapterboard that has some the cal values defined
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
    }


    UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));

    // run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
    // The Adapterboard does not defined all the values. This will cause TDR to be done
    // for the pins which do not have valuses defined.  The calfile will then be created
    // with the combinied Adapterboard, orig calfile and TDR values
    StringS CalibrationFile3("FixtureCalLBandTDRValuesGX_MP_D96");
    
    std::cout << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << "Load from CalFile == true GX, MP and D96, CalFile does not exist, missing values in Adapterboard, execute TDR" << std::endl;
    std::cout << "CalFile = " << CalibrationFile3 << ", Adapterboard = PHXAdapterboard" << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    
    clearSkewData(gxTestPins, mpTestPins);
    std::map<int, std::vector<int>> gxExpectedSkew;
    std::vector<int> gsite1Data = {307, 4};
    std::vector<int> gsite2Data = {15, 307};
    gxExpectedSkew[1] = gsite1Data;
    gxExpectedSkew[2] = gsite2Data;
    
    std::map<int, std::vector<int>> mpExpectedSkew;
    std::vector<int> msite1Data = {1980, 1594};
    std::vector<int> msite2Data = {1980, 1595};
    mpExpectedSkew[1] = msite1Data;
    mpExpectedSkew[2] = msite2Data;
    
    status = UTL_CalibrateFixture(TestPins, CalibrationFile3, LoadFromFile);
    CHECK(status == TM_PASS);
    
    std::map<std::string, double> expectedValues3 = adapterboardValues;
    expectedValues3["Slot3.DP_0"] = 3.0e-9;        // value from TDR not defined in adapterboard
    expectedValues3["Slot3.DP_33"] =  3.0e-9;      // value from TDR not defined in adapterboard
    expectedValues3["Slot13.DP_0_D0"] =  60e-12;   // value from TDR not defined in adapterboard
    expectedValues3["Slot13.DP_0_D1"] =  60e-12;   // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_2"] =  3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_3"] =  3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_34"] = 3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_35"] = 3.0e-9;       // value from TDR not defined in adapterboard
    
    std::cout << "Verify CalFile updates (values from AdapterBoard + TDR" << std::endl;
    
    // verify the values in the calfile are correct.
    bool fileStatus = checkCalFileValues(CalibrationFile3, TestPins, expectedValues3);
    CHECK(true == fileStatus);
    
    // cause the new cal values to be updatd in the skew registers
    pat_setup->LoadTiming();
    checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
    
    
  ev_RunTime.Zap();

}

TEST(TestPHXFixtureCal_GX_MP_D96_doNotLoadCalFile_ValuesInAdapterBoard)
{
    TestMsg tm("TestPHXFixtureCal_GX_MP_D96_doNotLoadCalFileTest1_ValuesInAdapterBoard");
    BoolS LoadFromFile(false);
    PinML TestPins("AllDigitalPins");
    PinML gxTestPins("GXTestPins");
    PinML mpTestPins("MPTestPins");
    TMResultM status;
    
    // load Adapterboard that has all the cal values defined
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboardAllCalValues", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboardAllCalValues") );
    }

    UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));

    StringS CalibrationFile4("FixtureCalLoadFalse");
    
    std::cout << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << "Load from CalFile == false GX, MP and D96, all values defined in Adapterboard" << std::endl;
    std::cout << "CalFile = " << CalibrationFile4 << ", Adapterboard = PHXAdapterboardAllCalValues" << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    
    clearSkewData(gxTestPins, mpTestPins);
    std::map<int, std::vector<int>> gxExpectedSkew;
    std::vector<int> gsite1Data = {15, 4};
    std::vector<int> gsite2Data = {15, 4};
    gxExpectedSkew[1] = gsite1Data;
    gxExpectedSkew[2] = gsite2Data;
    
    std::map<int, std::vector<int>> mpExpectedSkew;
    std::vector<int> msite1Data = {1980, 1595};
    std::vector<int> msite2Data = {1980, 1595};
    mpExpectedSkew[1] = msite1Data;
    mpExpectedSkew[2] = msite2Data;
    
    // run fixture calibration with LoadFromFile = false. The Adapterboard defines
    // all the values. This will load the values from the Adapterboard. No calfile
    // is created, just load and return true
    status = UTL_CalibrateFixture(TestPins, CalibrationFile4, LoadFromFile);
    CHECK(status == TM_PASS);


    std::cout << "Verify CalFile was not created, data was loaded from Adapterboard values" << std::endl;
    // verify cal file was not created
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += CalibrationFile4;
    FilePath += ".xml";
    struct stat stbuf;
    int fileStat = stat(FilePath, &stbuf);
    CHECK(fileStat == -1);
    
    // cause the new cal values to be updatd in the skew registers
    pat_setup->LoadTiming();
    checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
    
    ev_RunTime.Zap();
   
}




TEST(TestPHXFixtureCal_GX_MP_D96_doNolLoadCalFile_ExecuteTDR)
{
    TestMsg tm("TestPHXFixtureCal_GX_MP_D96_doNolLoadCalFile_ExecuteTDR");
    BoolS LoadFromFile(false);
    PinML TestPins("AllDigitalPins");
    PinML gxTestPins("GXTestPins");
    PinML mpTestPins("MPTestPins");
    TMResultM status;
    StringS CalibrationFile4("FixtureCalLoadFalse1");
    Loadboard* lb;


    // load Adapterboard that has some the cal values defined
    lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
    }

    UnitTestSetupObjects setupObjects ("funcTest_0", "MixPatSetup_GX_MP_D96", "mask", "pwt_levels1");
    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96", EV_PAT_SETUP));
   
    std::cout << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << "Load from CalFile == false GX, MP and D96, missing values in Adapterboard, execute TDR for these" << std::endl;
    std::cout << "CalFile = " << CalibrationFile4 << ", Adapterboard = PHFixtureCalLoadFalse" << std::endl;
    std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
    
    clearSkewData(gxTestPins, mpTestPins);
    std::map<int, std::vector<int>> gxExpectedSkew;
    std::vector<int> gsite1Data = {307, 4};
    std::vector<int> gsite2Data = {15, 307};
    gxExpectedSkew[1] = gsite1Data;
    gxExpectedSkew[2] = gsite2Data;
    
    std::map<int, std::vector<int>> mpExpectedSkew;
    std::vector<int> msite1Data = {1980, 1594};
    std::vector<int> msite2Data = {1980, 1595};
    mpExpectedSkew[1] = msite1Data;
    mpExpectedSkew[2] = msite2Data;
    
    // run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
    // The Adapterboard does not defined all the values. This will cause TDR to be done
    // for the pins which do not have valuses defined.  The calfile will then be created
    // with the combinied Adapterboard, orig calfile and TDR values
    status = UTL_CalibrateFixture(TestPins, CalibrationFile4, LoadFromFile);
    CHECK(status == TM_PASS);

    std::map<std::string, double> expectedValues3 = adapterboardValues;
    expectedValues3["Slot3.DP_0"] = 3.0e-9;        // value from TDR not defined in adapterboard
    expectedValues3["Slot3.DP_33"] =  3.0e-9;      // value from TDR not defined in adapterboard
    expectedValues3["Slot13.DP_0_D0"] =  60e-12;   // value from TDR not defined in adapterboard
    expectedValues3["Slot13.DP_0_D1"] =  60e-12;   // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_2"] =  3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_3"] =  3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_34"] = 3.0e-9;       // value from TDR not defined in adapterboard
    expectedValues3["Slot15.DP_35"] = 3.0e-9;       // value from TDR not defined in adapterboard
    
    std::cout << "Verify CalFile updates (values from AdapterBoard + TDR" << std::endl;
    // verify the values in the calfile are correct.
    bool fileStatus = checkCalFileValues(CalibrationFile4, TestPins, expectedValues3);
    CHECK(true == fileStatus);
    
    // cause the new cal values to be updatd in the skew registers
    pat_setup->LoadTiming();
    checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
    
    ev_RunTime.Zap();
}



TEST(TestPHXFixtureCal_HSI_LoadFromFile_ValuesDefinedAdapterboard)
{
  if (! IsSim() )
    return;


  TestMsg tm("TestPHXFixtureCal_HSI_LoadFromFile_ValuesDefinedAdapterboard");
  BoolS LoadFromFile(true);
  PinML TestPins("AllHSIPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCalHSI");

  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == true, HSI pins,  all values defined, in CalFile/Adapterboard" << std::endl;
  std::cout << "CalFile = " << CalibrationFile << ", Adapterboard = PHXAdapterboard" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
      
  // run fixture calibration with LoadFromFile = TRUE and calfile exsits, this will
  // load from the cal file and then update the values in the cal file
  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status == TM_PASS);

  std::map<std::string, double> expectedValues = adapterboardValues;
  expectedValues["Slot10.TX_6_P"] = 8.35e-11;    // value from calFile not defined in adapterboard
  expectedValues["Slot10.TX_7_P"] = 8.10e-11;    // value from calFile not defined in adapterboard

  std::cout << "Verify CalFile updates (values from AdapterBoard" << std::endl;

  // verify the values in the calfile are correct.
  bool fileStatus = checkCalFileValues(CalibrationFile, TestPins, expectedValues);
  CHECK(true == fileStatus);
      
  ev_RunTime.Zap();
  
}

TEST(TestPHXFixtureCal_HSI_LoadFromFile_MissingValuesErr)
{

  TestMsg tm("TestPHXFixtureCal_HSI_LoadFromFile_MissingValuesErr");
  BoolS LoadFromFile(true);
  PinML TestPins("AllHSIPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCalLBValuesHSI");
    
    
  // load Adapterboard that has some the cal values defined
  Loadboard *lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
      EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
      CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
  }

  // run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
  // The Adapterboard does not defined all the values. This will cause TDR to be done
  // for the pins which do not have valuses defined which will fail for HSI, TDR is
  // not supported.
  StringS CalibrationFile2("FixtureCalLBandTDRValuesHSIMissingFile");

  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == true, HSI pins, CalFile does not exist, HSI pins,  missing values in Adapterboard" << std::endl;
  std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboard" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  
  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
  CHECK((status == TM_PASS) == false);

  std::map<std::string, double> expectedValues = adapterboardValues;
  std::cout << "Verify CalFile updates (values from AdapterBoard" << std::endl;

  // verify the values in the calfile are correct.
  bool fileStatus = checkCalFileValues(CalibrationFile2, TestPins, expectedValues);
  CHECK(true == fileStatus);

  ev_RunTime.Zap();
}




TEST(TestPHXFixtureCal_HSI_doNolLoadCalFile_ValuesDefinedAdapterboard)
{

  TestMsg tm("TestPHXFixtureCal_HSI_doNolLoadCalFile_ValuesDefinedAdapterboard");
  BoolS LoadFromFile(false);
  PinML TestPins("AllHSIPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCalLBValuesHSI");
    
  // load Adapterboard that has all the cal values defined
  Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboardAllCalValues", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
      EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
      CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboardAllCalValues") );
  }


  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == false, HSI pins, CalFile does not exist, HSI pins,  all values defined, in Adapterboard" << std::endl;
  std::cout << "CalFile = " << CalibrationFile << ", Adapterboard = PHXAdapterboardAllCalValues" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;

  
  // run fixture calibration with LoadFromFile = false, calfile does not exist.
  // The Adapterboard defines all the values. This will load the values from the
  // Adapterboard 
  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status == TM_PASS);


  std::cout << "Verify CalFile was not created, data was loaded from Adapterboard values" << std::endl;
  // verify cal file was not created
  StringS FilePath = UTLCalibration::GetCalFilePath();
  FilePath += CalibrationFile;
  FilePath += ".xml";
  struct stat stbuf;
  int fileStat = stat(FilePath, &stbuf);
  CHECK(fileStat == -1);


  ev_RunTime.Zap();
}



TEST(TestPHXFixtureCal_HSI_doNolLoadCalFile_MissingValuesErr)
{

  TestMsg tm("TestPHXFixtureCal_HSI_doNolLoadCalFile_MissingValuesErr");
  BoolS LoadFromFile(false);
  PinML TestPins("AllHSIPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCalLBValuesHSI");
    
    
  // load Adapterboard that has some the cal values defined
  Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
      EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
      CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
  }

  // run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
  // The Adapterboard does not defined all the values. This will cause TDR to be done
  // for the pins which do not have valuses defined which will fail for HSI, TDR is
  // not supported.
  StringS CalibrationFile2("FixtureCalLBandTDRValuesHSI");

  std::cout << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  std::cout << "Load from CalFile == false, HSI pins, CalFile does not exist, HSI pins,  missing values in Adapterboard" << std::endl;
  std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboard" << std::endl;
  std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
  
  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
  CHECK((status == TM_PASS) == false);

  ev_RunTime.Zap();
}

//----------------------------------------------------------------------------
TEST(TestPHXFixtureCal_LoadFromFileAll)
{
  if (! IsSim() )
    return;

  UnitTestSetupObjects setupObjects ("FuncTest_All_0", "MixPatSetup_GX_MP_D96_HSI", "mask", "pwt_levels1");
  EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96_HSI", EV_PAT_SETUP));
  
  TestMsg tm("TestPHXFixtureCal LoadFromFileAll");
  BoolS LoadFromFile(true);
  PinML TestPins("AllPins");
  PinML gxTestPins("GXTestPins");
  PinML mpTestPins("MPTestPins");

  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("FixtureCalAll");

  {
      std::cout << std::endl;
      std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
      std::cout << "Load from CalFile == true GX, MP and HSI, file exists, all pins defined" << std::endl;
      std::cout << "CalFile = " << CalibrationFile << ", Adapterboard = PHXAdapterboard" << std::endl;
      std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;

      clearSkewData(gxTestPins, mpTestPins);
      std::map<int, std::vector<int>> gxExpectedSkew;
      std::vector<int> gsite1Data = {4, 4};
      std::vector<int> gsite2Data = {15, 4};
      gxExpectedSkew[1] = gsite1Data;
      gxExpectedSkew[2] = gsite2Data;

      std::map<int, std::vector<int>> mpExpectedSkew;
      std::vector<int> msite1Data = {1977, 1597};
      std::vector<int> msite2Data = {1980, 1595};
      mpExpectedSkew[1] = msite1Data;
      mpExpectedSkew[2] = msite2Data;

      
      // run fixture calibration with LoadFromFile = TRUE and calfile exsits, this will
      // load from the cal file and then update the values in the cal file
      TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
      CHECK(status == TM_PASS);

  
      std::map<std::string, double> expectedValues = adapterboardValues;

      expectedValues["Slot3.DP_0"] = 41.1e-12;    // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_1"] = 3.0e-9;    // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_2"] = 40.5e-12;    // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_3"] = 54.0e-12;    // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_32"] =  47.5e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_33"] =  45.3e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_34"] =  40.5e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot3.DP_35"] =  54.0e-12;  // value from calFile not defined in adapterboard

      expectedValues["Slot10.TX_1_P"] = 87.5e-12 ; // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_2_P"] = 82.5e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_3_P"] = 82.4e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_4_P"] = 83.8e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_5_P"] = 87.5e-12 ; // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_6_P"] = 83.5e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_7_P"] = 81e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot10.TX_8_P"] = 83e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot13.DP_0_D0"] = 87e-12 ; // value from calFile not defined in adapterboard
      expectedValues["Slot13.DP_0_D1"] = 77e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot13.DP_0_D2"] = 82e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot13.DP_0_D3"] = 93e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot14.DP_0_D0"] = 87e-12 ; // value from calFile not defined in adapterboard
      expectedValues["Slot14.DP_0_D1"] = 77e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot14.DP_0_D2"] = 82e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot14.DP_0_D3"] = 93e-12;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_0"] = 4.131e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_1"] = 4.529e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_2"] =  5.112e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_3"] =  3.786e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_32"] = 4.131e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_33"] = 4.529e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_34"] = 5.112e-9;  // value from calFile not defined in adapterboard
      expectedValues["Slot15.DP_35"] = 3.786e-9;  // value from calFile not defined in adapterboard
      
      
      std::cout << "Verify CalFile updates (combined values of AdapterBoard and origintal CalFile" << std::endl;
      
      // verify the values in the calfile are correct.
      bool fileStatus = checkCalFileValues(CalibrationFile, TestPins, expectedValues);
      CHECK(true == fileStatus);

      // cause cal factors to be write to the skew registers
      pat_setup->LoadTiming();
      checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);

  }
  
  {

      // run fixture calibration with LoadFromFile = TRUE and calfile exsits but has
      // missing values. this will load from the cal file and give errors for the missing
      // values, the calfile  will not be updated because of the load errors.
      StringS CalibrationFile2("FixtureCalAllMissingValues");
      
      std::cout << std::endl;
      std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
      std::cout << "Load from CalFile == true GX, MP and HSI, file exists, missing definitions" << std::endl;
      std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboard" << std::endl;
      std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
      
      TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
      CHECK((status == TM_PASS) == false);

  }
  
  ev_RunTime.Zap();
}

TEST(TestPHXFixtureCal_doNotLoadCalFileAll)
{
    TestMsg tm("TestPHXFixtureCal_doNotLoadCalFileAll");
    BoolS LoadFromFile(true);
    PinML TestPins("AllPins");
    PinML gxTestPins("GXTestPins");
    PinML mpTestPins("MPTestPins");
    TMResultM status;
    bool fileStatus;
    
    // load Adapterboard that has all the cal values defined
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PHXAdapterboardAllCalValues", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboardAllCalValues") );
    }

    UnitTestSetupObjects setupObjects ("FuncTest_All_0", "MixPatSetup_GX_MP_D96_HSI", "mask", "pwt_levels1");
    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixPatSetup_GX_MP_D96_HSI", EV_PAT_SETUP));


    {
	StringS CalibrationFile2("FixtureCalLBValuesAll");
	
	std::cout << std::endl;
	std::cout << "Load from CalFile == true GX, MP, and HSI, CalFile does not exist, all values defined in Adapterboard" << std::endl;
	std::cout << "CalFile = " << CalibrationFile2 << ", Adapterboard = PHXAdapterboardAllCalValues" << std::endl;
	
	clearSkewData(gxTestPins, mpTestPins);
	std::map<int, std::vector<int>> gxExpectedSkew;
	std::vector<int> gsite1Data = {15, 4};
	std::vector<int> gsite2Data = {15, 4};
	gxExpectedSkew[1] = gsite1Data;
	gxExpectedSkew[2] = gsite2Data;
	
	std::map<int, std::vector<int>> mpExpectedSkew;
	std::vector<int> msite1Data = {1980, 1595};
	std::vector<int> msite2Data = {1980, 1595};
	mpExpectedSkew[1] = msite1Data;
	mpExpectedSkew[2] = msite2Data;
	
	
	// run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
	// The Adapterboard defines all the values. This will load the values from the
	// Adapterboard and then create the calfiles with this values.
	status = UTL_CalibrateFixture(TestPins, CalibrationFile2, LoadFromFile);
	CHECK(status == TM_PASS);

	std::cout << "Verify CalFile was not created, data was loaded from Adapterboard values" << std::endl;
	// verify cal file was not created
	StringS FilePath = UTLCalibration::GetCalFilePath();
	FilePath += CalibrationFile2;
	FilePath += ".xml";
	struct stat stbuf;
	int fileStat = stat(FilePath, &stbuf);
	CHECK(fileStat == -1);
	
	// cause cal factors to be write to the skew registers
	pat_setup->LoadTiming();
	checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);

    }
    
    // load Adapterboard that has some the cal values defined
    lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
    }

    {
	// run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
	// The Adapterboard does not defined all the values. This will cause TDR to be done
	// for the pins which do not have valuses defined, HSI will fail TDR,   The calfile will then be created
	// with the combinied Adapterboard, orig calfile and TDR values
	StringS CalibrationFile3("FixtureCalLBandTDRValuesAll");
	
	std::cout << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Load from CalFile == true GX, MP, and HSI, CalFile does not exist, missing values in Adapterboard, execute TDR, fail HSI" << std::endl;
	std::cout << "CalFile = " << CalibrationFile3 << ", Adapterboard = PHXAdapterboard" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
	
	status = UTL_CalibrateFixture(TestPins, CalibrationFile3, LoadFromFile);
	CHECK((status == TM_PASS) == false);


	std::map<std::string, double> expectedValues3 = adapterboardValues;
	expectedValues3["Slot3.DP_0"] = 3.0e-9;        // value from TDR not defined in adapterboard
	expectedValues3["Slot3.DP_33"] =  3.0e-9;      // value from TDR not defined in adapterboard
	expectedValues3["Slot13.DP_0_D0"] =  60e-12;   // value from TDR not defined in adapterboard
	expectedValues3["Slot13.DP_0_D1"] =  60e-12;   // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_2"] =  3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_3"] =  3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_34"] = 3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_35"] = 3.0e-9;       // value from TDR not defined in adapterboard
	
	std::cout << "Verify CalFile updates (values from AdapterBoard + TDR" << std::endl;
	
	// verify the values in the calfile are correct.
	fileStatus = checkCalFileValues(CalibrationFile3, TestPins, expectedValues3);
	CHECK(true == fileStatus);
    }


    // load Adapterboard that has all the cal values defined
    lb = (Loadboard *)TR_FindSymbol("PHXAdapterboardAllCalValues", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboardAllCalValues") );
    }

    {
	LoadFromFile = false;
	StringS CalibrationFile4("FixtureCalLoadFalse2");
	
	std::cout << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Load from CalFile == false GX, MP and HSI, all values defined in Adapterboard" << std::endl;
	std::cout << "CalFile = " << CalibrationFile4 << ", Adapterboard = PHXAdapterboardAllCalValues" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;

	clearSkewData(gxTestPins, mpTestPins);
	std::map<int, std::vector<int>> gxExpectedSkew;
	std::vector<int> gsite1Data = {15, 4};
	std::vector<int> gsite2Data = {15, 4};
	gxExpectedSkew[1] = gsite1Data;
	gxExpectedSkew[2] = gsite2Data;
	
	std::map<int, std::vector<int>> mpExpectedSkew;
	std::vector<int> msite1Data = {1980, 1595};
	std::vector<int> msite2Data = {1980, 1595};
	mpExpectedSkew[1] = msite1Data;
	mpExpectedSkew[2] = msite2Data;
	

	// run fixture calibration with LoadFromFile = false. The Adapterboard defines
	// all the values. This will load the values from the Adapterboard.
	status = UTL_CalibrateFixture(TestPins, CalibrationFile4, LoadFromFile);
	CHECK(status == TM_PASS);


	std::cout << "Verify CalFile was not created, data was loaded from Adapterboard values" << std::endl;
	// verify cal file was not created
	StringS FilePath = UTLCalibration::GetCalFilePath();
	FilePath += CalibrationFile4;
	FilePath += ".xml";
	struct stat stbuf;
	int fileStat = stat(FilePath, &stbuf);
	CHECK(fileStat == -1);
	
	// cause cal factors to be write to the skew registers
	pat_setup->LoadTiming();
	checkSkewData(gxTestPins, mpTestPins, gxExpectedSkew, mpExpectedSkew);
	
    }
    
    // load Adapterboard that has some the cal values defined
    lb = (Loadboard *)TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
	EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
	CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("PHXAdapterboard") );
    }

    {

	StringS CalibrationFile4("FixtureCalLoadFalse3");

	std::cout << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Load from CalFile == false GX, MP and HSI, missing values in Adapterboard, execute TDR for these" << std::endl;
	std::cout << "CalFile = " << CalibrationFile4 << ", Adapterboard = PHXAdapterboard" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------" << std::endl;
	
	// run fixture calibration with LoadFromFile = TRUE but calfile does not exist.
	// The Adapterboard does not defined all the values. This will cause TDR to be done
	// for the pins which do not have valuses defined.  The calfile will then be created
	// with the combinied Adapterboard, orig calfile and TDR values
	status = UTL_CalibrateFixture(TestPins, CalibrationFile4, LoadFromFile);
	CHECK((status == TM_PASS) == false);

	std::map<std::string, double> expectedValues3 = adapterboardValues;
	expectedValues3["Slot3.DP_0"] = 3.0e-9;        // value from TDR not defined in adapterboard
	expectedValues3["Slot3.DP_33"] =  3.0e-9;      // value from TDR not defined in adapterboard
	expectedValues3["Slot13.DP_0_D0"] =  60e-12;   // value from TDR not defined in adapterboard
	expectedValues3["Slot13.DP_0_D1"] =  60e-12;   // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_2"] =  3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_3"] =  3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_34"] = 3.0e-9;       // value from TDR not defined in adapterboard
	expectedValues3["Slot15.DP_35"] = 3.0e-9;       // value from TDR not defined in adapterboard

	std::cout << "Verify CalFile updates (values from AdapterBoard" << std::endl;

	// verify the values in the calfile are correct.
	bool fileStatus = checkCalFileValues(CalibrationFile4, TestPins, expectedValues3);
	CHECK(true == fileStatus);

    }

    ev_RunTime.Zap();
}


    

TEST(cleanup)

{
    system("rm -f FixtureCal_GX_MP_D96.xml*");
    system("rm -f FixtureCalHSI.xml*");
    system("rm -f FixtureCalAll.xml*");
    system("rm -f FixtureCalLBValuesGX_MP_D96.xml*");
    system("rm -f FixtureCalLBValuesHSI.xml*");
    system("rm -f FixtureCalLBValuesAll.xml*");
    system("rm -f FixtureCalLBandTDRValuesGX_MP_D96.xml*");
    system("rm -f FixtureCalLBandTDRValuesHSI.xml*");
    system("rm -f FixtureCalLBandTDRValuesHSI.xml*");
    system("rm -f FixtureCalLBandTDRValuesAll.xml*");
    system("rm -f FixtureCal_GX_MP_D96_MissingValues.xml*");
    system("rm -f FixtureCalAllMissingValues.xml*");
    system("rm -f FixtureCalLoadFalse.xml*");
    system("rm -f FixtureCalLoadFalse1.xml*");
    system("rm -f FixtureCalLoadFalse2.xml*");
    system("rm -f FixtureCalLoadFalse3.xml*");
    system("rm -f FixtureCalLBandTDRValuesHSIMissingFile.xml*");
}
