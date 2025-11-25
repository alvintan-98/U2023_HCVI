#include "unit_test/LtxUtso.h"

#include "Chrptr1dArray.hxx"
#include "diagCriteria.hxx"

#include "UnisonDiag.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/file/FileUtil.h"

#include "DcvDlogControl.h"
#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "UnisonDlog.h"

#include <iostream>                 // for std::endl
#include <sstream>                  // for std::ostringstream
#include <math.h>                   // for INFINITY

using namespace LTXC;
using namespace DCVAPI;
using namespace UDS;

//----------------------------------------------------------
// Datalog level
DCV::DlogLevel unitTest_DlogLevel(DCV::DLOG_OFF);

// A callback function to use with SetCallback_GetDlogLevel()
DCV::DlogLevel getDlogLevel()
{
	return unitTest_DlogLevel;
}

void setDlogLevel(DCV::DlogLevel lvl)
{
	unitTest_DlogLevel = lvl;
}

//----------------------------------------------------------
// Task name (for PDB)
const std::string getFakeTaskName()
{
	std::string taskName1("TaskName1");
	return taskName1;
}

//----------------------------------------------------------
// Output files:
std::string outDir;
std::string outFileBase("DcvApiGenericDlogEUT.dlog-out");

TEST(DcvApiGenericDlog)
{	
	
	outDir = LTXC::Cosmos::FileUtil::getWorkingPath();
	outDir += "/test_logs/diags/3pdi/unit_test/";

	DCV::DcvDlogControl::SetAsciiEnable(true);
	DCV::DcvDlogControl::SetDirectoryName(outDir);
	DCV::DcvDlogControl::SetStdfName(outFileBase);
	DCV::DcvDlogControl::SetCallback_GetDlogLevel(getDlogLevel);
	DCV::DcvDlogControl::SetCallback_GetTaskName(getFakeTaskName);

	DCV::DcvDlogControl::StartOfTest("");

	DLOG::DLogTestMessage(1, "\nDlog Level - DLOG_ON : Full datalogging.");
	setDlogLevel(DCV::DLOG_ON);

	DLOG::DLogTestTitle("Testing DLogTestTitle()", 0, 1000000);
	DLOG::DLogTestMessage(0, "Testing DLogTestMessage(0)"); // should be printed
	DLOG::DLogTestMessage(1, "Testing DLogTestMessage(1)");

	bool expectPass(true);  // true = all expected-to-pass tests passed, false = at least one failed
	bool expectFail(true);  // true = all expected-to-fail tests failed, false = at least one passed

	expectFail &= !DLOG::DLogFailMessage(10, 1, 13, "Testing DLogFailMessage() Msg1", "Msg2");
	expectFail &= !DLOG::DLogFailMessage(10, 1, 14, "", "Testing DLogFailMessage() Msg2");
	expectFail &= !DLOG::DLogFailMessage(10, 1, 15, "Testing DLogFailMessage() Msg1", "");
	expectPass &=  DLOG::DLogPassMessage(10, 1, 16, "Testing DLogPassMessage() Msg1", "Msg2");
	expectPass &=  DLOG::DLogPassMessage(10, 1, 17, "", "Testing DLogPassMessage() Msg2");
	expectPass &=  DLOG::DLogPassMessage(10, 1, 18, "Testing DLogPassMessage() Msg1", "");

	// Tests 50 and 51 should not appear in either output (Dataviewer or STDF). Their only purpose is to set the pass (or fail) result
	expectPass &=  DLOG::DLogPassMessage(50, 1,500, "", "");
	expectFail &= !DLOG::DLogFailMessage(51, 1,501, "", "");

	int pSlot = 1; // passing slot
	int fSlot = 2; // failing slot
	expectFail &= !DLOG::DLog(11,fSlot,1, 0.0, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Testing DLog() (Failing)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(12,pSlot, 1, 2.0, 2.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing DLog() (Passing)", 0, DLOG::STDF_RATIO_LINEAR);

	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 13, "Testing DLogFailMessage() Msg1", "Msg2");
	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 14, "", "Testing DLogFailMessage() Msg2");
	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 15, "Testing DLogFailMessage() Msg1", "");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 16, "Testing DLogPassMessage() Msg1", "Msg2");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 17, "", "Testing DLogPassMessage() Msg2");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 18, "Testing DLogPassMessage() Msg1", "");

	// Tests 500 and 501 should not appear in either output (Dataviewer or STDF). Their only purpose is to set the pass (or fail) result
	expectPass &=  DLOG::DLogPassMessage(pSlot,1,500, "", "");
	expectFail &= !DLOG::DLogFailMessage(fSlot,1,501, "", "");
	// Test INFINITY and NaN
	double inf = INFINITY;

	expectFail &= !DLOG::DLog(100,fSlot, 1,+inf, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: +Infinity (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(101,fSlot, 1,-inf, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: -Infinity (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(102,pSlot, 1,-2.0,-3.0,+inf,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: +Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(103,pSlot, 1,-2.0,-3.0,-inf,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: -Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(104,pSlot, 1, 2.0, 3.0, 1.0,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: +Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(105,pSlot, 1, 2.0, 3.0, 1.0,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: -Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(106,pSlot, 1,-2.0,-3.0,-inf,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Hi/Lo:-+Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(107,pSlot, 1,-2.0,-3.0,+inf,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Hi/Lo:+-Infinity (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(108,fSlot, 1,+inf,-3.0,+inf,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "All:   +Infinity (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(109,fSlot, 1,-inf,-3.0,-inf,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "All:   -Infinity (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(140,pSlot, 1, 2.0, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: +val  (Pass)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(141,pSlot, 1,-2.0,-3.0,-9.0,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: -val  (Pass)", 0, DLOG::STDF_RATIO_LINEAR);

	expectFail &= !DLOG::DLog(200,fSlot, 1,+inf, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: +Infinity (Fail) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectFail &= !DLOG::DLog(201,fSlot, 1,-inf, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: -Infinity (Fail) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(202,pSlot, 1,-2.0,-3.0,+inf,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: +Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(203,pSlot, 1,-2.0,-3.0,-inf,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: -Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(204,pSlot, 1, 2.0, 3.0, 1.0,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: +Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(205,pSlot, 1, 2.0, 3.0, 1.0,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: -Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(206,pSlot, 1,-9.0,-3.0,-inf,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Hi/Lo:-+Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(207,pSlot, 1,-9.0,-3.0,+inf,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Hi/Lo:+-Infinity (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectFail &= !DLOG::DLog(208,fSlot, 1,+inf,-3.0,+inf,+inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "All:   +Infinity (Fail) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectFail &= !DLOG::DLog(209,fSlot, 1,-inf,-3.0,-inf,-inf, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "All:   -Infinity (Fail) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(240,pSlot, 1, 2.0, 3.0, 1.0, 9.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: +val  (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);
	expectPass &=  DLOG::DLog(241,pSlot, 1,-2.0,-3.0,-9.0,-1.0, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: -val  (Pass) 10LOG", 0, DLOG::STDF_RATIO_10LOG);

	// nan is always a fail
	pSlot = 4;
	fSlot = 3;
	expectFail &= !DLOG::DLog(300,fSlot, 1,nan("2.0"),    3.0,      1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: nan (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(302,fSlot, 1,     2.0,      3.0, nan("1.0"),    9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: nan (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(304,fSlot, 1,     2.0,      3.0,      1.0, nan("9.0"), DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: nan (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectFail &= !DLOG::DLog(310,fSlot, 1,     2.0, nan("3.0"),    1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "tgt:   nan (Fail)", 0, DLOG::STDF_RATIO_LINEAR);
	expectPass &=  DLOG::DLog(340,pSlot, 1,     2.0,      3.0,      1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: (Pass)", 0, DLOG::STDF_RATIO_LINEAR);

	expectFail &= !DLOG::DLog(400,fSlot, 1,nan("2.0"),    3.0,      1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "value: nan (Fail) 20LOG", 0, DLOG::STDF_RATIO_20LOG);
	expectFail &= !DLOG::DLog(402,fSlot, 1,     2.0,      3.0, nan("1.0"),    9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "loLim: nan (Fail) 20LOG", 0, DLOG::STDF_RATIO_20LOG);
	expectFail &= !DLOG::DLog(404,fSlot, 1,     2.0,      3.0,      1.0, nan("9.0"), DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "hiLim: nan (Fail) 20LOG", 0, DLOG::STDF_RATIO_20LOG);
	expectFail &= !DLOG::DLog(410,fSlot, 1,     2.0, nan("3.0"),    1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "tgt:   nan (Fail) 20LOG", 0, DLOG::STDF_RATIO_20LOG);
	expectPass &=  DLOG::DLog(440,pSlot, 1,     2.0,      3.0,      1.0,      9.0,   DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_AMP, "Reference: (Pass) 20LOG", 0, DLOG::STDF_RATIO_20LOG);

	DLOG::DLogTestMessage(1, "\nDlog Level - DLOG_ON_FAIL: Only datalog failing tests.");
	setDlogLevel(DCV::DLOG_ON_FAIL);

	DLOG::DLogTestTitle("Testing DLogTestTitle()", 0, 1000000);
	DLOG::DLogTestMessage(0, "Testing DLogTestMessage(0)"); // should not be printed
	DLOG::DLogTestMessage(1, "Testing DLogTestMessage(1)");
	
	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 21, "Testing DLogFailMessage() Msg1", "Msg2");
	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 22, "", "Testing DLogFailMessage() Msg2");
	expectFail &= !DLOG::DLogFailMessage(fSlot, 1, 23, "Testing DLogFailMessage() Msg1", "");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 24, "Testing DLogPassMessage() Msg1", "Testing DLogPassMessage() Msg2 - This log should not be printed out.");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 25, "", "Testing DLogPassMessage() Msg2 - This log should not be printed out.");
	expectPass &=  DLOG::DLogPassMessage(pSlot, 1, 26, "Testing DLogPassMessage() Msg1 - This log should not be printed out.", "");

	// This DLog has 'failed' result
	expectFail &= !DLOG::DLog(19,fSlot, 1, 1, 3, 2, 9, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_INT, "Testing DLog() (Failing)", 0, DLOG::STDF_RATIO_LINEAR);

	// This DLog has 'passed' result and should not appear in the ouptut
	expectPass &=  DLOG::DLog(20,pSlot, 1, 2, 2, 1, 9, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_INT, "Testing DLog() (Passing) - This log should not be printed out!", 0, DLOG::STDF_RATIO_LINEAR);

#if 0
	// Parameters:
	static bool DLog(
		int                   testINumber,
		int                   slot,
		int                   channel,
		double                value,
		double                expected,
		double                loLimit,
		double                hiLimit,
		DCV::DLOG_SCALE_ENUM  displayScaling,
		DCV::DLOG_UNIT_ENUM   baseUnit,
		const char           *comment,
		int                   numDigits = DCV::DlogDefaultPrecision,
		DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
	);
#endif

	//--------------------------------------------------------------------------
	setDlogLevel(DCV::DLOG_ON);
	DLOG::DLogTestTitle("Testing MaxLines=3 MaxFails=2", 1000000, 2000000);
	DCV::DcvDlogControl::SetMaxLinesPerTitle(3);
	DCV::DcvDlogControl::SetMaxFailsPerTitle(2);
	pSlot = 5;
	fSlot = 6;
	expectPass &=  DLOG::DLog(20,pSlot, 20, 1, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - pass", 1);
	expectFail &= !DLOG::DLog(21,fSlot, 21, 9, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - fail", 1);
	expectPass &=  DLOG::DLog(22,pSlot, 22, 1, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - pass", 1);
	expectPass &=  DLOG::DLog(23,pSlot, 23, 1, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - pass", 1);
	expectPass &=  DLOG::DLog(24,pSlot, 24, 1, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - pass - suppressed", 1);
	expectPass &=  DLOG::DLog(25,pSlot, 25, 1, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - pass - suppressed", 1);
	expectFail &= !DLOG::DLog(26,fSlot, 26, 9, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - fail", 1);
	expectFail &= !DLOG::DLog(27,fSlot, 27, 9, 1, 0, 2, DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_VOLT, "Testing MaxLines - fail - suppressed", 1);

	//--------------------------------------------------------------------------
	// Test the HEX16, HEX32, and INT units
	{
		double tryValues[] = {
			static_cast<double>(       0x100000000ll),
			static_cast<double>(       0x0ffffffffll),
			static_cast<double>(       0x080000000ll),
			static_cast<double>(        0x7fffffffll),
			static_cast<double>(           0x10000ll),
			static_cast<double>(           0x0ffffll),
			1.0,
			0.0,
			-1.0,
			-static_cast<double>(           0x10000ll),
			-static_cast<double>(           0x10001ll),
			-static_cast<double>(        0x7fffffffll),
			-static_cast<double>(       0x080000000ll),
			-static_cast<double>(       0x0ffffffffll),
			-static_cast<double>(       0x100000000ll)
		};
		size_t numValues = sizeof(tryValues)/sizeof(tryValues[0]);

		DLOG::DLOG_UNIT_ENUM tryUnits[] = {
			DLOG::DLOG_UNIT_INT,
			DLOG::DLOG_UNIT_HEX16,
			DLOG::DLOG_UNIT_HEX32
		};
		size_t numUnits = sizeof(tryUnits)/sizeof(tryUnits[0]);

		const char *unitNames[] = {
			"UNIT_INT",
			"UNIT_HEX16",
			"UNIT_HEX32"
		};

		char title[128];
		char msg[128];
		int id = 0;
		for (int val_idx = 0; val_idx < numValues; ++val_idx)
		{
			double val = tryValues[val_idx];
			snprintf(title, sizeof(title), "Value=%.15g (0x%08llx)", val, (unsigned long long) val);
			DLOG::DLogTestTitle(title, 2000000 + val_idx*10000, 3000000);

			DCV::GenericDlog::DLogSubtitle("Target Only");
			for (int lim_idx = 0; lim_idx < numValues; ++lim_idx)
			{
				double tgt = tryValues[lim_idx];
				for (int u = 0; u < numUnits; ++u, ++id)
				{
					DLOG::DLOG_UNIT_ENUM unit = tryUnits[u];
					snprintf(msg, sizeof(msg), "tgt=%.15g (0x%08llx) %s", tgt, (unsigned long long) tgt, unitNames[u]);
					DLOG::DLog(id, 10, 1, val, tgt, TR_NO_FLOAT, TR_NO_FLOAT, DLOG::DLOG_SCALE_NONE, unit, msg);
				}
			}

			DCV::GenericDlog::DLogSubtitle("Low Limit Only");
			for (int lim_idx = 0; lim_idx < numValues; ++lim_idx)
			{
				double loLimit = tryValues[lim_idx];
				for (int u = 0; u < numUnits; ++u, ++id)
				{
					DLOG::DLOG_UNIT_ENUM unit = tryUnits[u];
					snprintf(msg, sizeof(msg), "Lower=%.15g (0x%08llx) %s", loLimit, (unsigned long long) loLimit, unitNames[u]);
					DLOG::DLog(id, 10, 1, val, TR_NO_FLOAT, loLimit, TR_NO_FLOAT, DLOG::DLOG_SCALE_NONE, unit, msg);
				}
			}

			DCV::GenericDlog::DLogSubtitle("High Limit Only");
			for (int lim_idx = 0; lim_idx < numValues; ++lim_idx)
			{
				double hiLimit = tryValues[lim_idx];
				for (int u = 0; u < numUnits; ++u, ++id)
				{
					DLOG::DLOG_UNIT_ENUM unit = tryUnits[u];
					snprintf(msg, sizeof(msg), "Upper=%.15g (0x%08llx) %s", hiLimit, (unsigned long long) hiLimit, unitNames[u]);
					DLOG::DLog(id, 10, 1, val, TR_NO_FLOAT, TR_NO_FLOAT, hiLimit, DLOG::DLOG_SCALE_NONE, unit, msg);
				}
			}

		} // end for (val_idx)

	}

	//--------------------------------------------------------------------------

	{
		// Add a test to datalog using DiagCriteria.  This is deliberately
		// intermixed with the generic DLog calls:  we specifically allow any
		// combination of genericDlog and DiagCriteria calls.
		DCV::DiagCriteriaFlt Logger;
		// The following title does not appear in the registry (because there is
		// no registry).  The unit test does this deliberately, to make sure the
		// datalogger flags this as a warning.
		Logger.displayTestTitle("Unit Test for DiagCriteriaFlt");
		Logger.setTestID(30);
		Logger.setLower(-1.0);
		Logger.setUpper( 1.0);
		double value(0.125);
		Logger.between(DCV::SlotChannel{pSlot, 29}, value, "Dlog using DiagCriteriaFloat"); 
	}

	{
		// Test datalogging with Unison structured variable array values (FloatS1D)
		// This code is "nested" here within the original Dlog test function, in
		// order that we can use the same golden file for post-test comparison.  It
		// makes the function body rather lengthy, but it makes everything else
		// simpler.
		DLOG::DLogTestTitle("Testing Datalogging with Unison Structured Vars()", 2000000, 3000000);


		// This DLog has 'passed' result
		PinML pins("pinGroup1");
		utl_IPinML ipins=UTL_GetInternalPinML(pins);

		const int SIZE = 9;
		FloatS1D S1DValues(SIZE);
		for (unsigned i=0; i<SIZE; i++) {
			S1DValues[i] = i;  // implicit cast to float
		}

		expectPass &=  DCV::UnisonDlog::DLog(600, ipins, S1DValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "UnisonDLog with FloatS1D (Passing)", 0, DCV::STDF_RATIO_LINEAR);

		// Same as above test, expect the limits and test ID are different.  Here, a
		// fail is expected.
		// Also dlog with a negative test ID.  This normally is used to specify
		// auto-increment, but since multiple pins are being datalogged for the
		// same test conditions, it should increment only once.
		expectFail &= !DCV::UnisonDlog::DLog( -1, ipins, S1DValues, 0.0, 99.0, 101.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "UnisonDLog with FloatS1D (Failing)", 0, DCV::STDF_RATIO_LINEAR);


		// Test INFINITY and nan briefly.  Thorough testing has already been done with
		// scalar Datalogging.
		double inf = INFINITY;
		S1DValues[0] = +inf;
		S1DValues[1] = +inf;
		expectFail &= !DCV::UnisonDlog::DLog(612, ipins, S1DValues, 0.0, -99.0, +inf, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with +Infinity (FFPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);
		expectFail &= !DCV::UnisonDlog::DLog(613, ipins, S1DValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with +Infinity (FFPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);
		S1DValues[0] = -inf;
		S1DValues[1] = -inf;
		expectFail &= !DCV::UnisonDlog::DLog(614, ipins, S1DValues, 0.0, -inf,  99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with -Infinity (FFPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);
		expectFail &= !DCV::UnisonDlog::DLog(615, ipins, S1DValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with -Infinity (FFPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);

		S1DValues[0] =  0.0;
		S1DValues[1] =  nan("1.0");
		expectFail &= !DCV::UnisonDlog::DLog(616, ipins, S1DValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with NaN (PFPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);

		// Test for data array too short.  This should generate a Dlog error
		// message in a debug build.
		const int SIZE3 = 3;
		FloatS1D tooFewValues(SIZE3);
		for (unsigned i=0; i<SIZE3; i++) {
			tooFewValues[i] = i;  // implicit cast to float
		}
		expectFail &= !DCV::UnisonDlog::DLog(620, ipins, tooFewValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with too few values (PPPFFFFFF)", 0, DCV::STDF_RATIO_LINEAR);

		// Test for data array too long; also an error condition.
		const int SIZE11 = 11;
		FloatS1D tooManyValues(SIZE11);
		for (unsigned i=0; i<SIZE11; i++) {
			tooManyValues[i] = i;  // implicit cast to float
		}
		expectPass &=  DCV::UnisonDlog::DLog(621, ipins, tooManyValues, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with too many values (PPPPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);

		// Test for proper handling of UTL_VOID
		FloatS1D voidS1D(SIZE) ;
		for (unsigned i=0; i<SIZE; i++) {
			voidS1D[i] = i;  // implicit cast to float
		}
		voidS1D[2] = UTL_VOID_VALUE;  // implicit cast to float
		expectFail &= !DCV::UnisonDlog::DLog(630, ipins, voidS1D, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with a void value in one element (PPFPPPPPP)", 0, DCV::STDF_RATIO_LINEAR);
		voidS1D = UTL_VOID;  // void the entire container
		expectFail &= !DCV::UnisonDlog::DLog(631, ipins, voidS1D, 0.0, -99.0, 99.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, "FloatS1D with entire container void (FFFFFFFFF)", 0, DCV::STDF_RATIO_LINEAR);

		{
			////////////////////////////////////////////////////////
			DCV::DiagCriteriaFlt Logger;
			double none = TR_NO_FLOAT;

			DLOG::DLogTestMessage(1, "\nDlog Level - DLOG_ON: Do not suppress subtitles");
			setDlogLevel(DCV::DLOG_ON);
			DLOG::DLogTestTitle("Unsuppressed SubTitles", 3000000, 3000100);
			int pSlot = 11;
			int fSlot = 12;
			Logger.displaySubTitle("Unsuppressed");
			expectPass &=  DCV::GenericDlog::DLog( 0, "",     1, 1, 1, U_INT, "Should show Actual,Lower,Upper", pSlot,   1);
			expectPass &=  DCV::GenericDlog::DLog(10, "",     1, 1, 1, U_INT, "Should show Actual,Lower,Upper", pSlot,   1);
			expectPass &=  DCV::GenericDlog::DLog(20, "",     1, 1, 1, U_INT, "Should show Actual,Lower,Upper", pSlot,   1);

			DLOG::DLogTestMessage(1, "\nDlog Level - DLOG_OFF: Suppress subtitles");
			setDlogLevel(DCV::DLOG_OFF);
			DLOG::DLogTestTitle("Suppressed and Deferred SubTitles", 3000100, 3000200);
			Logger.displaySubTitle("Suppressed");
			expectPass &=  DCV::GenericDlog::DLog( 0, "",     1, 1, 1, U_INT, "Should show Actual,Lower,Upper", pSlot,   1);
			Logger.displaySubTitle("Deferred");
			expectFail &= !DCV::GenericDlog::DLog(10, "",     0, 1, 1, U_INT, "Should show Actual,Lower,Upper", fSlot,   1);
			expectFail &= !DCV::GenericDlog::DLog(20, "",     0, 1, 1, U_INT, "Should show Actual,Lower,Upper", fSlot,   1);
		}

	}

	DCV::DcvDlogControl::EndOfTest(); // Generate a summary

	// Test the accumulated results
	CHECK_EQUAL(/*expected*/ 1, /*actual*/ expectPass);
	CHECK_EQUAL(/*expected*/ 1, /*actual*/ expectFail);

	DCV::DcvDlogControl::SetDirectoryName("");
}


// Compare the output of the DcvApiGenericDlog test (after filtering date/time
// with parse.pl) with the DcvApiGenericDlogEUT.golden file
TEST(DIFF)
{
#ifdef DEBUG
	std::string goldenTxt("/vobs/diags/3pdi/unit_test/DcvApiGenericDlogEUT.dlog-out.debug_build.golden.txt");
#else
	std::string goldenTxt("/vobs/diags/3pdi/unit_test/DcvApiGenericDlogEUT.dlog-out.optimized_build.golden.txt");
#endif

	std::string outFilePathTxt(outDir + outFileBase + std::string(".txt"));
	std::string tmpFilePathTxt(outDir + outFileBase + std::string("_noDatetime.txt"));

	std::string cmd("/vobs/diags/3pdi/unit_test/parse.pl");
	cmd += " < ";
	cmd += outFilePathTxt;
	cmd += " > ";
	cmd +=  tmpFilePathTxt;

	std::cout << std::endl
		<< "-------- "
		<< "Removing date/time from the Ascii file"
		<< " --------"
		<< std::endl << "Running " << cmd << std::endl;
	int result = system(cmd.c_str());
	std::cout << std::endl << "parse.pl done" << std::endl;

	cmd = "/usr/bin/diff -s ";
	cmd += goldenTxt;
	cmd += " ";
	cmd += tmpFilePathTxt;
	
	std::cout << std::endl
		<< "-------- "
		<< "Comparing the golden file vs. the new Ascii file"
		<< " --------"
		<< std::endl << "Running " << cmd << std::endl;
	result = system(cmd.c_str());
	CHECK_EQUAL(/*expected*/ 0, /*actual*/ result);
	std::cout << "diff done" << std::endl;
	
	//----------------------------------------------------------
	std::string outStdfPathStd(outDir + outFileBase + std::string(".std"));
	std::string outStdfPathTxt(outStdfPathStd + ".stlist");
	std::string goldenStdfTxt = "/vobs/diags/3pdi/unit_test/" + outFileBase + "_golden.std.stlist";

	cmd =  Cosmos::EnvAccess::getStr("ARCH_DEST");
	cmd += "/com/stlist";
	cmd += " ";
	cmd += outStdfPathStd;
	cmd += " | /vobs/diags/3pdi/unit_test/parse.pl";
	cmd += " > ";
	cmd += outStdfPathTxt;

	std::cout << std::endl
		<< "-------- "
		<< "Converting the STDF file to stlist format, and removing date/time"
		<< " --------"
		<< std::endl << "Running " << cmd << std::endl;
	result = system(cmd.c_str());
	std::cout << "stlist done" << std::endl;

	//----------------------------------------------------------
	cmd = "/usr/bin/diff -s ";
	cmd += goldenStdfTxt;
	cmd += " ";
	cmd += outStdfPathTxt; 
	
	std::cout << std::endl
		<< "-------- "
		<< "Comparing the golden stlist file vs. the new stlist file"
		<< " --------"
		<< std::endl << "Running " << cmd << std::endl;
	result = system(cmd.c_str());
	CHECK_EQUAL(/*expected*/ 0, /*actual*/ result);
	std::cout << std::endl << "diff done" << std::endl;

	// Preserve the generated files as evidence of a successful run.
}
