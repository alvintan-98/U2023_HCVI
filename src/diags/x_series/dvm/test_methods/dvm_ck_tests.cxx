//******************************************************************************
//
//  Module : dvm_ck_tests.cxx
//  Purpose: Source file for dvm_ck_tests
//
// 20090224 - All datalogs are reported as slot 0, channel 0
//******************************************************************************


// IMPORT LIBRARIES ************************************************************

/*
#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>
*/
#include "dmm/diag/DMMDiag.h"
//#include <IDrivers.h>
//#include "EV_String.hxx"
#include "InitTester.h"               // For GetIDriverPointer()

//#include "breakInTest.hxx"
#include "breakOnFail.hxx"
#include "diagCriteria.hxx"
#include "TestExecApi.h"
#include "DcvDlogControl.h"


#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"

#include <stdio.h>
#include <sstream>
#include <unistd.h>

using namespace UTL;
using namespace LTXC;

//----------------------------------------------------------
// DEFINES
//----------------------------------------------------------
#define DVM_ALL   1
#define DVM_DCV   2
#define DVM_AC    3
#define DVM_OHMS  4

#define DVM_HW_ERR    0x0001
#define DVM_MCAL_REQ  0x0200
#define DVM_ACAL_REQ  0x0400

//----------------------------------------------------------
// Global parameters
//----------------------------------------------------------
const double DVM_TIMEOUT      = 5.0;   // 5 second timeout

// Local file functions ********************************************************
static const char* calHostName();           // returns current tester name

// Local file variables ********************************************************
static const size_t calStringSize = 75;

enum EnumProgramMode
{
	CK_MODE = 0,
	CAL_MODE
}; // enum EnumProgramMode

// variables moved from dvm_ck_test.hxx
static int Error = -1;
static int AuxError = -1;

static int ProgramMode = 0;
PinM Dmm_Pin;


void loadDvmTestParameters()
{
	if (tester->GParmExists("ProgramMode"))
	{
		ProgramMode = tester->GetGParmInt("ProgramMode");
	}
}

//------------------------------------------------------------------------------
// Method: 		PresetDvm
// Description:		Send three commands to the DVM during initialization
// Preconditions:	Presence of a DVM already detected
// Inputs:		None
// Return:		Always true
// Notes:
//------------------------------------------------------------------------------
bool PresetDvm()
{
    DMMDIAG.WriteString(Dmm_Pin, "PRESET\n");
    DMMDIAG.WriteString(Dmm_Pin, "END ALWAYS\n");
    DMMDIAG.WriteString(Dmm_Pin, "TERM REAR\n");
	return true;
} // PresetDvm() */

//------------------------------------------------------------------------------
// Method: 		GetDvmErrors
// Description:		Reads any DVM errors into strings
// Preconditions:	Presence of a DVM already detected
//			DVM auto cal or functional check already run
// Inputs:		None
// Return:		Always true
// Notes:
//------------------------------------------------------------------------------
bool GetDvmErrors()
{
    Error = -1;
    AuxError = -1;

	std::string ErrorString, AuxErrorString;

    DMMDIAG.WriteString(Dmm_Pin, "ERR?\n");
    ErrorString = DMMDIAG.ReadString(Dmm_Pin, "");

    DMMDIAG.WriteString(Dmm_Pin, "AUXERR?\n");
    AuxErrorString = DMMDIAG.ReadString(Dmm_Pin, "");

    // Move results into class variables for comparison later
	Error = atoi(ErrorString.c_str());
	AuxError = atoi(AuxErrorString.c_str());

	return true;
} // GetDvmErrors() */

void meterWaitTime(int timeWaitSec, int timeStepSec = 1) {

    int timeStepMicroSec = timeStepSec * 1000000;
    int timeMaxSteps = timeWaitSec / timeStepSec;
    bool resetOn = false;
    for (int timeIdx = 1; timeIdx <= timeMaxSteps; timeIdx++) {
        Cosmos::MicroSecDelay::wait(timeStepMicroSec);
        if (tr_sp->reset_flag!= EVs_RUN_MODE && resetOn == false) {
            std::stringstream resetMsg;
            int remainingTime = (timeMaxSteps - timeIdx) * timeStepSec;
            resetMsg << "\nReset pressed...program ends in approximately " << remainingTime << " seconds ";
            DCV::GenericDlog::DLogTestMessage (1, resetMsg.str().c_str());
            resetOn = true;
        }
        if (timeIdx%100==0) {
            std::cout << "." << std::endl;
        } else {
            std::cout << ".";
        }
    }
}

//------------------------------------------------------------------------------
// Method: 		DvmFunctionalCheck
// Description:		Performs the functional test as part of the
//			DVM checker program
// Preconditions:	DVM present and initialized
//			Rear terminals connected (no check needed for it
//			here, as was the case in the old checker, since this
//			is checked before this call)
// Inputs:		None
// Return:		true if all tests pass, false if one test fails
// Notes:
//------------------------------------------------------------------------------
bool DvmFunctionalCheck(int slot)
{
	DCV::DiagCriteriaInt dlogI;
    bool passFlag = true;

	// Wait times are in seconds
	int HP3458AWait = 90;

	// Auxiliary error conditions
	unsigned int DVM_uP_ERR  = 0x0004;
	unsigned int DVM_BUS_ERR = 0x0008;
	unsigned int DVM_A2D_ERR = 0x0010;
	unsigned int DVM_ROM_ERR = 0x0c00;
	unsigned int DVM_RAM_ERR = 0x7000;
	unsigned int DVM_ANA_ERR = 0x0200;
	unsigned int DVM_DIG_ERR = 0x01c2;
	unsigned int DVM_CAL_ERR = 0x0020;

    dlogI.displaySubTitle("DVM Functional Check");
    dlogI.setTestIDIncrement(10000);

    DMMDIAG.WriteString(Dmm_Pin, "TEST\n");


    meterWaitTime(HP3458AWait, 1);

	// Check for errors
	GetDvmErrors();

    // Standard errors
    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_MCAL_REQ), "  Manual Calibration");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_ACAL_REQ), "  Auto Calibration");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_HW_ERR), "  Hardware Error Detection");

    // Auxiliary errors - check for detection of a variety of errors
    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_uP_ERR), "  Microprocessor Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_BUS_ERR), "  Bus Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_A2D_ERR), "  A/D Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_ROM_ERR), "  ROM Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_RAM_ERR), "  RAM Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_ANA_ERR), "  Analog Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_DIG_ERR), "  Digital Error Detection");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(AuxError & DVM_CAL_ERR), "  Cal Factor Error Detection");

	// Put the meter in a usable state after check.
    DMMDIAG.WriteString(Dmm_Pin, "PRESET NORM\n");

	return passFlag;
} // DvmFunctionalCheck() */

//------------------------------------------------------------------------------
// Method: 		StoreCalibrationString
// Description:		Stores a calibration string inside the
//                  HP3458A DVM that includes the time and
//                  tester of calibration.  The format is
//                  01:23:4567 12:34:56; hydra2, where
//                      01:23:4567 is the date (MM:DD:YYYY)
//                      12:34:56 is the time (military)
//                      hydra2 is the tester name
// Preconditions:	Successful DVM calibration
// Inputs:
// Return:		True if it successfully stores the string
//              False if there are errors in storing the
//              string
// Notes:
//------------------------------------------------------------------------------
bool StoreCalibrationString()
{
	bool result = true;
    const char* testerString = calHostName();
    std::stringstream calString;

    // Get date and time portion
    struct tm t;
    time_t timeVal = time(0);
    struct tm *curr = localtime_r(&timeVal, &t);
    char timeBuff[100];
    sprintf(timeBuff, "CALSTR \'%02d:%02d:%04d %02d:%02d:%02d; ",(1 + curr->tm_mon), curr->tm_mday, (1900 + curr->tm_year), curr->tm_hour, curr->tm_min, curr->tm_sec);
    calString << timeBuff;

    // Add tester name
    calString << testerString << "\',3458" << "\n";

    // Store the resulting string
    DMMDIAG.WriteString(Dmm_Pin, calString.str());

    return result;
} // StoreCalibrationString() */

//------------------------------------------------------------------------------
// Method: 		DvmCalibration
// Description:		A series of tests done via the DVM's self-calibration
//			capability
// Preconditions:	DVM present and initialized
// Inputs:		None
// Return:		true if all tests pass, false if one test fails
// Notes:
//------------------------------------------------------------------------------
bool DvmCalibration(int mode, int slot)
{
    DCV::DiagCriteriaInt dlogI;
	bool passFlag = true;

    unsigned int DVM_CAL_ERR = 0x0002;

    // Wait times are all in seconds
	int HP3458AWaitAll = 1044;
	int HP3458AWaitOhms = 684;
	int HP3458AWaitAc = 180;
	int HP3458AWaitDcv = 180;

    dlogI.displaySubTitle("DVM Auto Calibration");
    dlogI.setTestIDIncrement(10000);

    // Command will vary by DVM and type of cal being done
    if(mode == DVM_ALL)
    {
        DMMDIAG.WriteString(Dmm_Pin, "ACAL ALL,3458\n");
        meterWaitTime(HP3458AWaitAll, 5);
    }
    else if(mode == DVM_OHMS)
    {
        DMMDIAG.WriteString(Dmm_Pin, "ACAL OHMS,3458\n");
        meterWaitTime(HP3458AWaitOhms, 5);
    }
    else if(mode == DVM_AC)
    {
        DMMDIAG.WriteString(Dmm_Pin, "ACAL AC,3458\n");
        meterWaitTime(HP3458AWaitAc, 5);
    }
    else if(mode == DVM_DCV)
    {
        DMMDIAG.WriteString(Dmm_Pin, "ACAL DCV,3458\n");
        meterWaitTime(HP3458AWaitDcv, 5);
    }
    else
    {
        dlogI.printf("Invalid auto cal mode; valid auto cal modes = {DVM_ALL,DVM_OHMS,DVM_AC,DVM_DCV}");
        passFlag = false;
    }

	// Check for errors
	GetDvmErrors();

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_MCAL_REQ), "  Manual Calibration");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_ACAL_REQ), "  Auto Calibration");

    dlogI.setTarget(0);
    dlogI.equal(DCV::SlotChannel{slot,0},(Error & DVM_CAL_ERR), "  Calibration Error Detection");


    if(passFlag)
        StoreCalibrationString();

	// Put the meter in a usable state after cal.
    DMMDIAG.WriteString(Dmm_Pin, "PRESET NORM\n");

	return passFlag;
} // DvmCalibration(int mode) */

//------------------------------------------------------------------------------
// Method: 		DvmTemperatureCheck
// Description:		Checks to make sure the DVM is operating at a
//			suitable temperature
// Preconditions:	DVM present and initialized
// Inputs:		None
// Return:		1 if temperature is within specified operating
//			range, 0 if it is not
// Notes:
//------------------------------------------------------------------------------
bool DvmTemperatureCheck(int slot)
{
	DCV::DiagCriteriaFlt dlogF;
	double DvmTemp = 0.0;
	bool passFlag = true;
    std::string tempStr;

    dlogF.displaySubTitle("DVM Temperature Check");
    dlogF.setUnit('C');
    dlogF.set(FloatFormat);

    DMMDIAG.WriteString(Dmm_Pin, "TEMP?\n");
    Cosmos::MicroSecDelay::wait(10000);

    tempStr = DMMDIAG.ReadString(Dmm_Pin, "");
    sscanf(tempStr.c_str(), "%lf", &DvmTemp);

	dlogF.setLower(20.0);
	dlogF.setUpper(65.0);		// Changed per SPR162460
	dlogF.setTarget(35.0);
	// Do not log temperature to the STDF file:  since typical operating temp is
	// near the upper limit, Cpk would be poor.
	DCV::DcvDlogControl::SetStdfEnable(false);
	dlogF.between(DCV::SlotChannel{slot,0},DvmTemp,"DVM Internal Temperature");
	DCV::DcvDlogControl::SetStdfEnable(true);

    return passFlag;
} // DvmTemperatureCheck() */

//------------------------------------------------------------------------------
// Method: 		calHostName
// Description:		Gets the tester name for the DVM
//                  calibration string.
// Preconditions:	Successful DVM calibration
// Inputs:
// Return:		Current tester name
// Notes:
//------------------------------------------------------------------------------
static const char* calHostName()
{
   static char hostname[64];

   if (gethostname(hostname, sizeof(hostname)))
      return ("Unknown");

   return hostname;
}

//------------------------------------------------------------------------------
// Method: 			Execute
// Description:		Performs the complete test
// Preconditions:	OpVars and TestToolVars
// 						MaxNumberDlogParameters
// 						MaxNumberDlogFailures
// 						BreakOnFail
// 						BreakInTest
// 						SlotNums
// 						ChannelNums
// 						EnableAllTests
// 						SingleStepMode
// 						BreakInTestNum
// 						FactoryTestMode
// 						output_all_results
// 						output_fail_results
// 						ignore_power_faults
// 						scm_chans_only
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------
CCV_STATE DvmCheck(int slot)
{
    DCV::DiagCriteriaFlt dlogF;           // datalogger class
    bool rtnBool = false;          // bool for Execute return value
    //int selectedProgramMode = ProgramMode;   // used to save currently selected program mode

	loadDvmTestParameters();

    if(ProgramMode == CK_MODE)
        dlogF.displayTestTitle("DVM 3458A Chk");
    else
        dlogF.displayTestTitle("DVM 3458A Cal");

    DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");

    // Set up datalog
    dlogF.setChansPerSlot(0);

    Dmm_Pin = PinML("ALL_DMM3458A")[0];

    if(Dmm_Pin.Valid()) {
        DMM.Initialize(Dmm_Pin);
        PresetDvm();
    }
    else {
        DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "Could not find DMM.", "");
        return CCV_FAILED;
    }

    if (!DMMDIAG.UsingRearTerminals(Dmm_Pin, false)) {
        DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "DVM front terminals connected.  Please connect to rear terminals.", "");
        return CCV_FAILED;
    }

    // Are we running the checker or cal?
    if(ProgramMode == CK_MODE)
        rtnBool = DvmFunctionalCheck(slot);
    else
        rtnBool = DvmCalibration(DVM_ALL, slot);

    rtnBool &= DvmTemperatureCheck(slot);

    return(rtnBool ? CCV_PASSED : CCV_FAILED);
} // DvmCheck */
