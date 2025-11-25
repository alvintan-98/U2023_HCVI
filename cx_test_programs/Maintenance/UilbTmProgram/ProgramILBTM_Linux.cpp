// Programs Chicklet with part number, version, revisoin.
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include <sstream>
#include "StdAfx.h"
#include "TestExecApi.h"
#include "UilbTmProgram.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "Chicklet.h"
#include "tester_config.h"


// test ID definitions for DCV datalogger.
const int testID_prg_partnum  = 10000;
const int testID_prg_version  = 20000;
const int testID_prg_revision = 30000;
const int testID_vrf_partnum  = 40000;
const int testID_vrf_version  = 50000;
const int testID_vrf_revision = 60000;

const unsigned int MAX_SLOT = 117;		// last "legal" slot in cage 3

// Array to indicate if any chicklet, programmed or not, was found in a given
// load board slot.  "true" indicates a chicklet was found in that slot.
static bool chickletPresent[OEM_TOTAL_HSS_SLOTS];

struct ChickletInfo {
	string paramName;			// parameter name in the .var file
	string partNumber;			// Chicklet part number, in the form 956-XXXX

};

// If you add any new Chicklets here, be sure to update the "var" file too:
//	 /vobs/cx_test_programs/Maintenance/cx_data/UilbTmProgram.var
const ChickletInfo Chicklets[] = {
	//	Format: { "Param Name",	 "Part Num" }
	{"Chicklet_-_SSBI_&_SSBA_956-0290",        "956-0290"},
	{"Chicklet_-_OVI/VI16/HVVI/FCS_956-0284",  "956-0284"},
	{"Chicklet_-_PPVI_956-0289",               "956-0289"},
	{"Chicklet_-_DSP-HILO_956-0287",           "956-0287"},
	{"Chicklet_-_DSQ_956-0291",                "956-0291"},
	{"Chicklet_-_DPC-HVDP_956-0292",           "956-0292"},
	{"Chicklet_-_DPC-JUMP_956-1002",           "956-1002"},
	{"Chicklet_-_TMBDFX_956-1022",             "956-1022"},
	{"Chicklet_-_QTMU_956-1067",               "956-1067"},
	{"Chicklet_-_TMBDIIFX_956-1122",           "956-1122"},
	{"Chicklet_-_QFVI_956-1105",               "956-1105"},
	{"Chicklet_-_DCTM_956-1174",               "956-1174"},
	{"Chicklet_-_SIMULATION_956-0000",         "956-0000"}

};
const unsigned int NUM_CHICKLETS = sizeof(Chicklets) / sizeof(ChickletInfo);

// Convert part number string to an integer, for datalogging purposes.
static int MakePartNumber(const char *partString)
{
	int pn1, pn2;

	sscanf(partString, "%d %d", &pn1, &pn2);
	pn1 = abs(pn1) * 10000;
	pn2 = abs(pn2);
	return pn1 + pn2;
}

// A wrapper that converts to C-style string and calls the other flavor of
// MakePartNumber.
static int MakePartNumber(string partString)
{
	return (MakePartNumber(partString.c_str()));
}

// Convert version number string to an integer, for datalogging purposes.
static int MakeVersionNumber(const char *verString)
{
	int iVer;

	sscanf(verString, "%d", &iVer);
	iVer = abs(iVer);
	return iVer;
}

// A wrapper that converts to C-style string and calls the other flavor of
// MakeVersionNumber.
static int MakeVersionNumber(string verString)
{
	return (MakeVersionNumber(verString.c_str()));
}

// Convert revision string to an integer, for datalogging purposes.
// This is trickier than Version #, because Rev is often alpha-numeric.	 For
// example, "ZA" is a legal Revision string.
// Algorithm:  assume strlen(revString) <= 2, and convert each char to an int
// in the range 0 <= i <= 255.	Shift the first letter left 8 bits.
// The resulting integer won't datalog as "ZA", but at least there is a unique
// mapping between rev strings and integers, in both directions.
static int MakeRevisionNumber(const char *revString)
{
	unsigned int iRev = 0;
	unsigned int i = 0;

	if (strlen(revString) > 0) {
		iRev = static_cast < unsigned int >(revString[i]);
	}
	i++;
	if (strlen(revString) > 1) {
		iRev = (iRev << 8) | static_cast < unsigned int >(revString[i]);
	}

	return iRev;
}

// A wrapper that converts to C-style string and calls the other flavor of
// MakeRevisionNumber.
static int MakeRevisionNumber(string revString)
{
	return (MakeRevisionNumber(revString.c_str()));
}

// Get all required user input here, in one place.
static BOOL getParameters(unsigned int &first_slot,
						  unsigned int &last_slot,
						  string & part_number,
						  string & version, string & revision)
{
	const char *response;
	unsigned int i;

	// Search to find first and last loadboard slot that is occupied by a
	// chicklet.
	unsigned int first_slot_found = 999;
	unsigned int last_slot_found  = 0;
	for (unsigned int s=0; s <= MAX_SLOT; s++) {
		if (chickletPresent[s]) {
			if (first_slot_found > s) {
				first_slot_found = s;
			}
			if (last_slot_found  < s) {
				last_slot_found  = s;
			}
		}
	}

	do {
		std::ostringstream prompt;
		prompt <<
			"Please enter starting slot number (" << first_slot_found <<
			" <= N <= " << last_slot_found  << ") or 0 to abort:" << std::endl;
		response = tester->QuestionBox(prompt.str().c_str());
		first_slot = strtol(response, NULL, 10);		// base 10

		if (first_slot == 0) {
		   return(FALSE);
		}
	} while ((first_slot < first_slot_found) || (first_slot>last_slot_found) ||
			 (chickletPresent[first_slot] == false));

	last_slot = 0;
	do {
		std::ostringstream prompt;
		prompt <<
			"Please enter ending slot number (" << first_slot <<
			" <= N <= " << last_slot_found  << ") or 0 to abort:" << std::endl;
		response = tester->QuestionBox(prompt.str().c_str());
		last_slot = strtoul(response, NULL, 10); // base 10

		if (last_slot == 0) {
		   return(FALSE);
		}
	} while ((last_slot < first_slot) || (last_slot > last_slot_found) ||
			 (chickletPresent[last_slot] == false));

	do {
		string
			prompt
			("Please enter Chicklet Part Number in format 956-XXXX\n");
		response = tester->QuestionBox(prompt.c_str());

	} while ((strlen(response) != 8));
	part_number = string(response);

	do {
		string prompt("Please enter 2-digit numeric Part Version #: \n");
		response = tester->QuestionBox(prompt.c_str());

	} while ((strlen(response) != 2));
	version = string(response);

	do {
		string
			prompt
			("Please enter 2-digit alpha-numeric Revision Level #: \n");
		response = tester->QuestionBox(prompt.c_str());

	} while ((strlen(response) > 2));

	char RESPONSE[256];
	for (i = 0; i < strlen(response); i++) {
		RESPONSE[i] = toupper(response[i]);
	}
	RESPONSE[i] = '\0';
	revision = string(RESPONSE);

	printf
		("Programming all chicklets in slot %d to %d with P/N %s-%s rev %s\n",
		 first_slot, last_slot, part_number.c_str(), version.c_str(),
		 revision.c_str());

	WaitmSec(500);
	if (tester->PromptBox("OK to Start Programming the Chicklets ?\n",
				  PB_OKCANCEL) == PBR_OK) {
		return (TRUE);
	}

	return (FALSE);

}

// Determine if the slot # is "legal", i.e. could an instrument or chicklet be
// installed in this slot number.  The intent is to exclude slots in the range
// 22 - 32, 54 - 64, etc., as well as slots < 0 or > 128.
// slot # input arg is assumed to be one-based.
static bool isLegalSlot(unsigned int slot)
{
	// convert to zero-based slot #.
	//slot -= 1;

	// Skip Slots 22-32 in each crate.
	if ((slot % OEM_TESTHEAD_SLOTS) >= ACTUAL_TESTHEAD_SLOTS) {
		return false;
	}

	// Skip slot 0 in each crate.
	if ((slot % OEM_TESTHEAD_SLOTS) == 0) {
		return false;
	}

	// For slots beyond the first crate, make sure an SBA is present in slot 1
	// of that crate; otherwise the program cannot talk to those chicklets,
	// and driver errors will result.
	if (slot >= OEM_TESTHEAD_SLOTS) {
		unsigned int  sbaSlot = SbaSlotForCageSlot(slot);
        TESTHEAD_SLOT_TYPE slotType = GetBoardType(sbaSlot);
        if ((slotType != TH_SLOT_SBA) && (slotType != TH_SLOT_SSBA)) {
			return false;
		}
	}

	return true;
}


// Given a 7-digit part number as input (format 956-XXXX), return the
// user-friendly chicklet name, if available.
string getChickletName(const char *partNumber)
{
	string notFound("unknown");

	// Since the total number of chicklet types is small, we'll use a linear
	// search, and loop through all possible chicklet part numbers to see if
	// the input value matches one from the table.
	for (unsigned int c = 0; c < NUM_CHICKLETS; c++) {
		if ((string(partNumber) == Chicklets[c].partNumber)) {
			// Omit the "Chicklet_-_" prefix
			return(Chicklets[c].paramName.substr(11));
		}
	}		// for c

	return(notFound);
}

// Display Chicklet Info (if any) for each load board slot.
void inventoryChicklets(void)
{
	string part_number, version, revision;
	char omsg[256];
	StiFlashHeader headerILBTM;
	STISTATUS ILBTM_NoAck = STISTATUS_OK;

	for (unsigned int slot = 1; slot < OEM_TOTAL_HSS_SLOTS; slot++)
	{
		chickletPresent[slot] = false;
		if (isLegalSlot(slot) == false) {
		   // Skip over "phantom" slots that cannot contain instruments or
		   // have chicklets.
		   continue;
		}
		Chicklet Ilbtm(slot);
		ILBTM_NoAck = Ilbtm.ReadId(headerILBTM);
		if (ILBTM_NoAck) {		//prompt error message if slot is empty
			snprintf(omsg, sizeof(omsg), "Slot %3d:  No ILBTM found", slot);
			tester->DLogTestMessage(1, omsg);
		} else {
			chickletPresent[slot] = true;
			if (tester->IsEmulating()) {
				// If running in sim, let it be a OVI chicklet.
				headerILBTM.SetPartNumber("956-0000");
				headerILBTM.SetBoardVersion("00");
				headerILBTM.SetBoardRevision("ZZ");
			}
			snprintf(omsg, sizeof(omsg), "Slot %3d:  ILBTM %s-%s rev %s  %s",
					slot,
					headerILBTM.GetPartNumber(),
					headerILBTM.GetBoardVersion(),
					headerILBTM.GetBoardRevision(),
					getChickletName(headerILBTM.GetPartNumber()).c_str() );
			tester->DLogTestMessage(1, omsg);

		}				// else (chicklet present in slot)
	}					// for slot
}

BOOL Program_a_Chicklet(void)
{

	string part_number, version, revision;
	char Vpart_number[32], Vversion[32], Vrevision[32], omsg[256];

	BOOL passFlag = TRUE, programStatus = TRUE, verifyStatus = TRUE;
	unsigned int first_slot = 0;
	unsigned int last_slot  = 0;

	StiFlashHeader headerILBTM;
	STISTATUS ILBTM_NoAck = STISTATUS_OK;

	printf("Build date:	 %s	 %s \n", __DATE__, __TIME__);

	tester->DLogTestTitle("UILBTM Programmer");

	memset(chickletPresent, false, sizeof(chickletPresent));
	//enable verify chicklet feature?
	BOOL verify_flag = TRUE;

	tester->DLogTestMessage(1, "Pre-Programming Chicklet Inventory");

	// Inventory chicklets first, so we know which slots are populated before
	// asking the user for first and last slot inputs.
    inventoryChicklets();

#if 0
	// Check to see which chicklet type (if any) the user has selected in the
	// .var file.
	unsigned int numChicklets = 0;
	for (unsigned int c = 0; c < NUM_CHICKLETS; c++) {
		if (tester->GetGParmBool(Chicklets[c].paramName.c_str())) {
			char comment[256];
			numChicklets++;
			snprintf(part_number, sizeof(part_number),
					 "%s", Chicklets[c].partNumber.c_str());
			snprintf(comment, sizeof(comment),
					 "Chicklet Type:  %s", Chicklets[c].paramName.c_str());
			tester->DLogTestMessage(1, comment);
		}
	}							// for c
#endif

	if (getParameters(first_slot, last_slot,
					  part_number, version, revision) == FALSE) {
		return (FALSE);
	}
#if 0
	const char *buff1, *buff2;

	buff1 = tester->GetGParmString("Chicklet_Revision");
	snprintf(revision, sizeof(revision), "%s", buff1);
	buff2 = tester->GetGParmString("Chicklet_Version");
	snprintf(version, sizeof(version), "%s", buff2);
#endif

#if 0
	//makes sure user only select one type of chicklet, not multiple of them
	if (numChicklets != 1) {
		//we have a problem - print a message
		tester->DLogFailMessage(0,0,0, "Selection error",
				"Please choose ONLY one type of chicklet to be programmed");
		return FALSE;
	} else
#endif
	{
		BOOL program_flag = TRUE;
		if (program_flag) {
			for (unsigned int slot = first_slot; slot <= last_slot; slot++) {
				if (isLegalSlot(slot) == false) {
				   // Skip over "phantom" slots that cannot contain
				   // instruments or have chicklets.
				   continue;
				}
				Chicklet Ilbtm(slot);

				ILBTM_NoAck = Ilbtm.WriteId(headerILBTM);
				if (ILBTM_NoAck) {		//prompt error message if slot is empty
					snprintf(omsg, sizeof(omsg), "Slot %d", slot);
					tester->DLogFailMessage(slot,0, 0, omsg, "No ILBTM found");
					programStatus = FALSE;
				} else {
					// Chicklet present in this slot.
					//write part number, version and revision to eeprom
					headerILBTM.SetPartNumber(part_number.c_str());
					headerILBTM.SetBoardRevision(revision.c_str());
					headerILBTM.SetBoardVersion(version.c_str());
					ILBTM_NoAck = Ilbtm.WriteId(headerILBTM);

					// Do an immediate readback and compare programmed data
					// with actual readback data.
					ILBTM_NoAck = Ilbtm.ReadId(headerILBTM);
					snprintf(Vpart_number, sizeof(Vpart_number), "%s",
							headerILBTM.GetPartNumber());
					snprintf(Vversion, sizeof(Vversion), "%s", headerILBTM.GetBoardVersion());
					snprintf(Vrevision, sizeof(Vrevision), "%s",
							headerILBTM.GetBoardRevision());

					passFlag = tester->DLog(testID_prg_partnum,                 // testID
											"Program P/N",                      // descrip
											MakePartNumber(Vpart_number),       // Actual
											MakePartNumber(part_number),        // min
											MakePartNumber(part_number),        // max
											U_NULL,                             // units
											part_number.c_str(),                // comment
											slot, 0);                           // slot, chan
					passFlag &= tester->DLog(testID_prg_version,
											 "Program Version",
											 MakeVersionNumber(Vversion),
											 MakeVersionNumber(version),
											 MakeVersionNumber(version),
											 U_NULL,
											 version.c_str(),
											 slot, 0);
					passFlag &= tester->DLog(testID_prg_revision,
											 "Program Revision",
											 MakeRevisionNumber(Vrevision),
											 MakeRevisionNumber(revision),
											 MakeRevisionNumber(revision),
											 U_NULL,
											 revision.c_str(),
											 slot, 0);
					if (passFlag == FALSE) {
						programStatus = FALSE;
					} else {
						Ilbtm.WritePort(IO_BIT_0, OFF); // extra indication that ILBTM's have verified okay
					}
				}				// else (chicklet present in slot)
			}					// for slot
		}						// if (program_flag)
		else {
			programStatus = FALSE;
		}

		//enable or disable verify chicklet feature according to verify_flag variable
		if (verify_flag) {
			string prompt;
			switch (tester->GetSysType()) {
			case SYS_DX:
			case SYS_POKY:
				// There is no "DUT power" switch on a DX.  Don't ask to cycle
				// power, because cycling the entire testhead will require a
				// "restart_tester".
				prompt = string("Okay to verify EEPROM contents?\n");
				break;
			default:
				prompt = string("Cycle DIB Power and Verify Chicklet EEPROM !\n");
				break;
			}
			if (tester->PromptBox(prompt.c_str(), PB_OKCANCEL) == PBR_OK) {
				passFlag = TRUE;
				for (unsigned int slot = first_slot; slot <= last_slot;
					 slot++) {
					if (isLegalSlot(slot) == false) {
					   // Skip over "phantom" slots that cannot contain
					   // instruments or have chicklets.
					   continue;
					}
					Chicklet Ilbtm(slot);
					ILBTM_NoAck = Ilbtm.ReadId(headerILBTM);
					if (ILBTM_NoAck == STISTATUS_OK) {
						passFlag = tester->DLog(testID_vrf_partnum,             // testID
												"Verify P/N",                   // descrip
												MakePartNumber(Vpart_number),   // Actual
												MakePartNumber(part_number),    // min
												MakePartNumber(part_number),    // max
												U_NULL,                         // units
												part_number.c_str(),            // comment
												slot, 0);                       // slot, chan
						passFlag &= tester->DLog(testID_vrf_version,
												 "Verify Version",
												 MakeVersionNumber(Vversion),
												 MakeVersionNumber(version),
												 MakeVersionNumber(version),
												 U_NULL,
												 version.c_str(),
												 slot, 0);
						passFlag &= tester->DLog(testID_vrf_revision,
												 "Verify Revision",
												 MakeRevisionNumber(Vrevision),
												 MakeRevisionNumber(revision),
												 MakeRevisionNumber(revision),
												 U_NULL,
												 revision.c_str(),
												 slot, 0);
						if (passFlag == FALSE) {
							verifyStatus = FALSE;
						}
					} else {
						snprintf(omsg, sizeof(omsg), "Slot %d", slot);
						tester->DLogFailMessage(slot,0,0, omsg, "No ACK from Device");
						verifyStatus = FALSE;
					}
				}				// for slot
			}					// if PromptBox == OK
			else
			{
				tester->DLogFailMessage(0,0,0, "UILBTM Programmer", "Aborted");
				verifyStatus = FALSE;
			}

		}						// if verify_flag
	}

	tester->DLogTestMessage(1, "Post-Programming Chicklet Inventory");
    inventoryChicklets();

	return (programStatus & verifyStatus);
}


extern "C" TESTAPP_API CCV_STATE ProgramILBTM()
{								// Load EEPROM To ILB Test Module
//{ TestScape Parameters Auto Generated

//} TestScape Parameters

// Start writing your test function here.
	g_ccvStatus = CCV_NOT_RUN;

	if (TRUE == tester->GetGParmBool("FactoryTestMode")) {
		if (TRUE == Program_a_Chicklet()) {
			g_ccvStatus = CCV_PASSED;
		}
		else {
			g_ccvStatus = CCV_FAILED;
		}
	}

	return g_ccvStatus;
}
