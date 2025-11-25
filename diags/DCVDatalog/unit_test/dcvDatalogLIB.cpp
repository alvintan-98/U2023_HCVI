//-----------------------------------------------------------------------------
// dcvDatalogLIB.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include "cosmos/cosmlib/bitmask/BitMask.h"

#include "genericDlog.h"
#include "DcvDlogControl.h"
#include <unistd.h>                     // for getcwd()
#include <string.h>                     // for strncat()

using namespace LTXC;
using Cosmos::BitMask;
using namespace DCV;

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------
{ "SPR 141417 Mixed pass/fail",                            0, 1000000 },
{ "19 ch title + slash",                             1000000, 2000000 },
{ "Intentionally mis-spelled",                       2000000, 3000000 },
{ "MaxLines and MaxFails",                           3000000, 4000000 },

//////////////////////////////////////////////////////////////////////////
  { "", 0, 0 } // array terminator
};

DCV::DlogLevel GetDlogLevel_DataviewerAll() { return DCV::DLOG_ON; }
DCV::DlogLevel GetDlogLevel_FailsOnly()     { return DCV::DLOG_ON_FAIL; }

TEST(DCVDatalog)
{
	std::cout << "DCVDatalog: Testing long stdf test names...\n\n";
	CHECK(1);
	CHECK_EQUAL(0,0);
	DcvDlogControl::SetTesterName("simulate");
	DcvDlogControl::StartOfTest("flow1");
	char cwd[1024];
	getcwd(cwd, sizeof(cwd));
	strncat(cwd,"/",sizeof(cwd));
	DcvDlogControl::SetDirectoryName(cwd);
	DcvDlogControl::SetStdfName("stdf_file");
	DcvDlogControl::SetTaskName("dcvDatalogEUTTask");
	GenericDlog::useRegistry(localRegistry);

	DcvDlogControl::SetCallback_GetDlogLevel(GetDlogLevel_FailsOnly);

	////////////////////////////////////////////////////////
	GenericDlog::DLogTestTitle("Intensionally mis-spelled");
	GenericDlog::DLogTestTitle("Must not have / slashes");
	GenericDlog::DLogTestTitle("SPR 141417 Mixed pass fail");
	////////////////////////////////////////////////////////
	BitMask failPins_Slot2("1-3,6-9,12-14,18-19,24-25,29-30");
	BitMask failPins_Slot4("1,2,4,9,12,15,18,20-24,29");

	for (int chan = 1; chan <= 30; chan++)
	{
		int ival2 = failPins_Slot2[chan] ? 9 : 1;
		int ival4 = failPins_Slot4[chan] ? 9 : 1;
		//                    ID,    comment1, value, min, max, unit,  comment2, slot, chan);
		GenericDlog::DLog(141417, "Mixed P/F", ival2, 1.0, 1.0, U_INT,       "",    2, chan);
		GenericDlog::DLog(141417, "Mixed P/F", ival4, 1.0, 1.0, U_INT,       "",    4, chan);
	}

	////////////////////////////////////////////////////////
	GenericDlog::DLogTestTitle("19 char title+slash");
	////////////////////////////////////////////////////////

	bool passed = true;

	// This will be 250 characters when the title is prepended
	std::string chars250(".       30.       40.       50.       60.       70.       80.       90.      100.      110.      120.      130.      140.      150.      160.      170.      180.      190.      200.      210.      220.      230.      240.      250");
	std::string chars254(chars250);
	std::string chars255(chars250);
	std::string chars256(chars250);
	std::string chars257(chars250);
	chars254 += " 254";
	chars255 += "  255";
	chars256 += "   256";
	chars257 += "    257";

	//                           ID, comment1, value, min, max, unit,   comment2,     slot, chan);
	passed &= GenericDlog::DLog( 10, NULL,     0.0,   1.0, 9.9, U_NULL, "comment10c", 10,   1);
	passed &= GenericDlog::DLog(254, "",       0.0,   1.0, 9.9, U_NULL, chars254,     10,   1); // max-1
	passed &= GenericDlog::DLog(255, "",       0.0,   1.0, 9.9, U_NULL, chars255,     10,   1); // max
	passed &= GenericDlog::DLog(256, "",       0.0,   1.0, 9.9, U_NULL, chars256,     10,   1); // max+1
	passed &= GenericDlog::DLog(257, "",       0.0,   1.0, 9.9, U_NULL, chars257,     10,   1); // max+2

	////////////////////////////////////////////////////////

	DcvDlogControl::SetCallback_GetDlogLevel(GetDlogLevel_DataviewerAll);

	GenericDlog::DLogTestTitle("MaxLines and MaxFails");
	DcvDlogControl::SetMaxLinesPerTitle(3);
	DcvDlogControl::SetMaxFailsPerTitle(2);

	passed &= GenericDlog::DLog( 0, "",       1.0,   0.0, 2.0, U_V, "pass"             ,   11,   1);
	passed &= GenericDlog::DLog( 1, "",       9.9,   0.0, 2.0, U_V, "fail"             ,   11,   1);
	passed &= GenericDlog::DLog( 2, "",       1.0,   0.0, 2.0, U_V, "pass"             ,   11,   1);
	passed &= GenericDlog::DLog( 3, "",       1.0,   0.0, 2.0, U_V, "pass - suppressed",   11,   1);
	passed &= GenericDlog::DLog( 4, "",       9.9,   0.0, 2.0, U_V, "fail"             ,   11,   1);
	passed &= GenericDlog::DLog( 5, "",       9.9,   0.0, 2.0, U_V, "fail - suppressed",   11,   1);

	GenericDlog::DLogTestTitle(NULL);
	passed &= GenericDlog::DLog(10, "",       1.0,   0.0, 2.0, U_V, "pass - suppressed",   11,   1);
	passed &= GenericDlog::DLog(11, "",       9.9,   0.0, 2.0, U_V, "fail"             ,   11,   1);
	passed &= GenericDlog::DLog(12, "",       1.0,   0.0, 2.0, U_V, "pass - suppressed",   11,   1);
	passed &= GenericDlog::DLog(13, "",       1.0,   0.0, 2.0, U_V, "pass - suppressed",   11,   1);
	passed &= GenericDlog::DLog(14, "",       9.9,   0.0, 2.0, U_V, "fail"             ,   11,   1);
	passed &= GenericDlog::DLog(15, "",       9.9,   0.0, 2.0, U_V, "fail - suppressed",   11,   1);

	////////////////////////////////////////////////////////

	DcvDlogControl::EndOfTest();                     // Summary
	DcvDlogControl::ExecEnd();                       // Rename .std_open to .std
}

