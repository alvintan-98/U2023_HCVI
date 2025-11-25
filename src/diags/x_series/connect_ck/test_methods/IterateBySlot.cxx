// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 
// See design documents:
//   
//
// Notes:
// 1) This file is compiled twice, once for FX and once for DNT,
//    in the following directories, respectively:
//      /vobs/testscape/Maintenance/Fx1DutSiteChecker
//      /vobs/testscape/Maintenance/UilbDutSiteChecker
//    Use "ifdef FX1" for FX1-specific code.
//
// Aug 15 2008 - lmullen
//   Redesigned per UILB II Concept.
// Jun 27 2008 - lmullen
//   Combined cut-and-paste copies of thie file from
//   FX1DutSiteChecker and UilbDutSiteChecker
//   into one copy with #ifdef's for FX1

#include "StdAfx.h"
#include "IDriver.h"

// The <set> and <map> include statements must be prior to "TestExecApi.h",
// because TestExecApi.h does a #define of "A" (Amps),
// which conflicts (under Solaris) with macro parameters in <functional>,
// i.e. /vobs/compilers/6.2/SUNWspro/WS6U2/include/CC/Cstd/functional, line 411
// Error: a is not defined.

#include <set>
#include <map>

using std::set;
using std::map;

#include "TestExecApi.h"
#include "Chicklet.h"
#include "LbSupport.h"          // for instrumentSlotToLbSlot()

//////////////////////////////////////////////////

#include "UilbDutSiteChecker.h"
#include "QfviDutIOTest.h"

// The global disables (g_disable_<Instrument>) are in connect_ck_methods.cxx
extern bool g_disable_AWG;
extern bool g_disable_AWGHR;
extern bool g_disable_AWGHS;
extern bool g_disable_AWGHSB;
extern bool g_disable_CENTAURTB;
extern bool g_disable_DCTM;
extern bool g_disable_DIG;
extern bool g_disable_DIGHR;
extern bool g_disable_DIGHS;
extern bool g_disable_DIGHSB;
extern bool g_disable_DPC;
extern bool g_disable_DSQ;
extern bool g_disable_DVMCHCD;
extern bool g_disable_FCS;
extern bool g_disable_HCOVI;
extern bool g_disable_HVDP;
extern bool g_disable_HVVI;
extern bool g_disable_OVI;
extern bool g_disable_PECFX;
extern bool g_disable_PECHD;
extern bool g_disable_PECHS;
extern bool g_disable_PECHV;
extern bool g_disable_PPVI;
extern bool g_disable_QFVI;
extern bool g_disable_QTMU;
extern bool g_disable_SBA;
extern bool g_disable_SSBA;
extern bool g_disable_TMBDFX;
extern bool g_disable_VI16;
extern bool g_disable_VI16B;
extern bool g_disable_HSIO;

//////////////////////////////////////////////////
static int  g_dutIoSlot = 0;

//////////////////////////////////////////////////////////////////////
// Instrument to DutIO test lookup table
//
// The table lists instruments which are supported in connect_ck
// Each entry is the name of the function which tests that instrument
// (the compiler will resolve the symbol name)

//////////////////////////////////////////////////////////////////////
// class InstrumentToDutIOTest
// This is the Instrument to DutIO test lookup table.

class InstrumentToDutIOTest {
	map<TESTHEAD_SLOT_TYPE, UilbDutIoTest *> SupportedInstruments;
	map<TESTHEAD_SLOT_TYPE, bool>            DisabledInstruments;
	UilbDutIoTest  *GetDutIoTest(TESTHEAD_SLOT_TYPE slotType);
public:
	InstrumentToDutIOTest();
	void  AddDutIoTest(TESTHEAD_SLOT_TYPE slotType, UilbDutIoTest *testPtr, bool disabled);

	// Supported means "connect_ck knows how to test it"
	bool  isSupported(TESTHEAD_SLOT_TYPE);

	// Disabled  means "Instrument is disabled in testTool"
	bool  isDisabled(TESTHEAD_SLOT_TYPE);      // Supported but disabled

	trumped_result RunDutIoTest(int InstSlot);
};

//////////////////////////////////////////////////////////////////////
// 
InstrumentToDutIOTest::InstrumentToDutIOTest()
{
	// Add all supported instruments to the lookup table:
	// These are in alphabetical order for readability only

	AddDutIoTest( TH_SLOT_AWGHR,   UilbAwgHrTest,      g_disable_AWGHR  );
	AddDutIoTest( TH_SLOT_AWGHSB,  UilbAwghsbTest,     g_disable_AWGHSB );
	AddDutIoTest( TH_SLOT_AWGHS,   UilbAwghsTest,      g_disable_AWGHS  );
	AddDutIoTest( TH_SLOT_AWG,     UilbAwgTest,        g_disable_AWG    );
#ifndef   WIN32
	// Dctm is not supported in Testscape/Window, 
	AddDutIoTest( TH_SLOT_DCTM,    Dctm_connect_ck,    g_disable_DCTM   );
    // Dvm_CHCD is not supported in Testscape/Window, 
    AddDutIoTest( TH_SLOT_DVM_CHCD, DvmChcd_connect_ck,    g_disable_DVMCHCD   );
#endif /* WIN32 */
	AddDutIoTest( TH_SLOT_DIGHR,   UilbDigHrTest,      g_disable_DIGHR  );
	AddDutIoTest( TH_SLOT_DIGHSB,  UilbDighsbTest,     g_disable_DIGHSB );
	AddDutIoTest( TH_SLOT_DIGHS,   UilbDighsTest,      g_disable_DIGHS  );
	AddDutIoTest( TH_SLOT_DIG,     UilbDigTest,        g_disable_DIG    );
	AddDutIoTest( TH_SLOT_FCS,     Fcs_connect_ck,     g_disable_FCS    );
	AddDutIoTest( TH_SLOT_HCOVI,   UilbHcoviTest,      g_disable_HCOVI  );
	AddDutIoTest( TH_SLOT_HVDP,    UilbHvdpOrDpcTest,  g_disable_HVDP   );
	AddDutIoTest( TH_SLOT_HVVI,    UilbHvviTest,       g_disable_HVVI   );
	AddDutIoTest( TH_SLOT_OVI,     UilbOviTest,        g_disable_OVI    );
	AddDutIoTest( TH_SLOT_PPVI,    UilbPpviTest,       g_disable_PPVI   );
	AddDutIoTest( TH_SLOT_QFVI,    Qfvi_connect_ck,    g_disable_QFVI   );
	AddDutIoTest( TH_SLOT_QTMU,    Qtmu_connect_ck,    g_disable_QTMU   );
	AddDutIoTest( TH_SLOT_SBA,     UilbSbaSsbaTest,    g_disable_SBA    );
	AddDutIoTest( TH_SLOT_SSBA,    UilbSbaSsbaTest,    g_disable_SSBA   );
	AddDutIoTest( TH_SLOT_VI16B,   UilbVi16BTest,      g_disable_VI16B  );
	AddDutIoTest( TH_SLOT_VI16,    UilbVi16Test,       g_disable_VI16   );

#ifndef   FX1

	AddDutIoTest( TH_SLOT_DPC2,    UilbHvdpOrDpcTest,  g_disable_DPC    );
	AddDutIoTest( TH_SLOT_DPC,     UilbHvdpOrDpcTest,  g_disable_DPC    );
	AddDutIoTest( TH_SLOT_DSQ,     UilbDsqTest,        g_disable_DSQ    );

#else  /* FX1 */

	AddDutIoTest( TH_SLOT_PECFX,   UilbPecFxTest,      g_disable_PECFX  );
	AddDutIoTest( TH_SLOT_PECHD,   UilbPecFxTest,      g_disable_PECHD  );
	AddDutIoTest( TH_SLOT_PECHV,   UilbPecFxTest,      g_disable_PECHV  );
	AddDutIoTest( TH_SLOT_PECHS,   UilbPecFxTest,      g_disable_PECHS  );
	AddDutIoTest( TH_SLOT_TMBDFX,  UilbTmbdFxTest,     g_disable_TMBDFX );
    AddDutIoTest( TH_SLOT_HSIO,    UilbHsioTest,       g_disable_HSIO   );

#endif /* FX1 */

};

//////////////////////////////////////////////////////////////////////
void InstrumentToDutIOTest::AddDutIoTest(
	TESTHEAD_SLOT_TYPE  slotType,
	UilbDutIoTest      *testPtr,
	bool                disabled)
{
	if (testPtr)
	{
		SupportedInstruments[slotType] = testPtr;
	}
	if (disabled)
	{
		DisabledInstruments[slotType] = true;
	}
}

//////////////////////////////////////////////////////////////////////
UilbDutIoTest *InstrumentToDutIOTest::GetDutIoTest(TESTHEAD_SLOT_TYPE slotType)
{
	static map<TESTHEAD_SLOT_TYPE, UilbDutIoTest *>::iterator it;
	it = SupportedInstruments.find(slotType);
	if (it != SupportedInstruments.end())
	{
		return (*it).second;
	}
	return (UilbDutIoTest*) 0;
};

//////////////////////////////////////////////////////////////////////
bool InstrumentToDutIOTest::isSupported(TESTHEAD_SLOT_TYPE slotType)
{
	UilbDutIoTest *testPtr = GetDutIoTest(slotType);
	if (testPtr)
		return true;
	return false;
};

//////////////////////////////////////////////////////////////////////
bool InstrumentToDutIOTest::isDisabled(TESTHEAD_SLOT_TYPE slotType)
{
	map<TESTHEAD_SLOT_TYPE, bool>::iterator it;
	it = DisabledInstruments.find(slotType);
	if (it != DisabledInstruments.end())
	{
		return (*it).second;
	}
	return false;
};

//////////////////////////////////////////////////////////////////////
// Called directly from CheckerLoop() in SystemInit.cpp
// Passes-in the slot from optool, or if that's zero, from the var file
extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
    g_dutIoSlot = slot;
}

//////////////////////////////////////////////////////////////////////
// Run the DutIO test for the specified slot
// (get the function pointer from the lookup table)
// Always returns one of the valid trumped_results enum values.

trumped_result InstrumentToDutIOTest::RunDutIoTest(int InstSlot)
{
	TESTHEAD_SLOT_TYPE instType = GetBoardType(InstSlot);
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	const char *typeStr = testerConfig->GetBoardTypeString(instType);
	UilbDutIoTest *testPtr = GetDutIoTest(instType);
	if (!testPtr)
	{
		// Unimplemented (should never get here)
		return Skipped_result;
	}

	trumped_result slotResult = (*testPtr)(InstSlot);

	// Defend against Individual instrument tests
	// which do not properly set the return value.
	// (default case assumes all "other" values = fail)

	switch (slotResult)
	{
		case       Untested_result:
			return Untested_result;

		case       Pass_result:
			return Pass_result;

		case       Skipped_result:
			return Skipped_result;

		case       Fail_result:
			return Fail_result;

		default:
			// Set breakpoint here to debug false fails
			// caused by improper return values
			printf("%s DUT IO Test on slot %d returned illegal value(%d), legal values are: %d,%d,%d,%d\n",
				typeStr, InstSlot, slotResult, Untested_result, Pass_result, Skipped_result, Fail_result);
			return Fail_result;
	}
} // end InstrumentToDutIOTest::RunDutIoTest()


//////////////////////////////////////////////////////////////////////
// Prints the instrument type names, space-separated
// e.g. "Ovi Awg HcOvi DigHs Qfvi\n"
// corresponding to the TH_SLOT_OVI, TH_SLOT_AWG, etc stored in theSet
void printSet( set<TESTHEAD_SLOT_TYPE> &theSet)
{
	if (theSet.empty())
	{
		printf("(none)\n");
		return;
	}
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	set<TESTHEAD_SLOT_TYPE>::iterator it;
	bool first = true;
	for (it  = theSet.begin();
	     it != theSet.end();
		 it++)
	{
		TESTHEAD_SLOT_TYPE instType = (*it);
		const char *typeStr = testerConfig->GetBoardTypeString(instType);
		if (first)
			printf("%s", typeStr);
		else
			printf(" %s", typeStr);
		first = false;
	}
	printf("\n");
}

//////////////////////////////////////////////////////////////////////
// Prints a set of slot numbers, or any other set of integers,
// comma-separated.  Prints sparse values separately "1,3,5,7,9\n"
// Prints consecutive values as ranges "1-5,7-9\n" (not 1,2,3,4,5,7,8,9)
void printSet( set<int> &theSet)
{
	if (theSet.empty())
	{
		printf("(none)\n");
		return;
	}
	set<int>::iterator it;
	set<int>::iterator prev = theSet.end();
	int numSequential = 0;
	for (it  = theSet.begin();
	     it != theSet.end();
		 prev = it++)
	{
		int member = (*it);
		if (numSequential == 0)
		{
			printf("%d", member);
			numSequential = 1;
		}
		else if (member == (*prev + 1))
		{
			numSequential++;
		}
		else
		{
			if (numSequential > 1)
				printf("-%d", *prev);
			printf(",%d", member);
			numSequential = 1;
		}
	}
	if (numSequential > 1)
	{
		printf("-%d", *prev);
	}
	printf("\n");
}

//////////////////////////////////////////////////////////////////////
void printSlotMap( map<TESTHEAD_SLOT_TYPE,set<int> > slotMap )
{
	if (slotMap.empty())
	{
		printf(" (none)\n");
		return;
	}
	map<TESTHEAD_SLOT_TYPE,set<int> >::iterator it;
	for (it = slotMap.begin();
	     it != slotMap.end();
		 it++)
	{
		TESTHEAD_SLOT_TYPE instType = (*it).first;
		StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
		const char *typeStr = testerConfig->GetBoardTypeString(instType);
		printf("  %-12s: ", typeStr);
		printSet((*it).second);
	}
}


//////////////////////////////////////////////////////////////////////
trumped_result PerformInterconnects(void)
{
	int allSlotResult = Untested_result;
	SYS_TYPE sysType = GetSysType();
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	int numCages = testerConfig->GetSysCageCount(sysType);
	int numSlots = testerConfig->GetSysSlotCount(sysType);

	//////////////////////////////////////////////
	// Collect the hardware configuration
	//////////////////////////////////////////////

	set<TESTHEAD_SLOT_TYPE> InstrumentsDetected;
	set<int> SlotsDetected;
	map<TESTHEAD_SLOT_TYPE,set<int> > SlotsByInstrument;
	for (int cage = 0; cage <= numCages; cage++)
	{   
		int sbaSlot = SbaSlotForCageSlot(cage * OEM_TESTHEAD_SLOTS);
		if (tester->GetBoardType(sbaSlot) == TH_SLOT_EMPTY) 
			continue; // Can't talk to the chicklet without an SBA

		for (int slotInCage = 1; slotInCage <= numSlots; slotInCage++)
		{  
			int InstSlot = (cage * OEM_TESTHEAD_SLOTS) + slotInCage;
			TESTHEAD_SLOT_TYPE instType = testerConfig->GetTHSlotType(InstSlot);
			if (instType != TH_SLOT_EMPTY) 
			{
				InstrumentsDetected.insert(instType);
				//////////////////////////////////////////////
				// Global slot override (.var file or operator variable)
				if ((g_dutIoSlot == 0) || (InstSlot == g_dutIoSlot))
				{
					SlotsByInstrument[instType].insert(InstSlot);
					SlotsDetected.insert(InstSlot);
				}
			}
		}
	}

	//////////////////////////////////////////////
	// Initialize SlotResults to "Untested"
	// Initialize SlotNotes to "Skipped", for the summary
	//////////////////////////////////////////////

	map<int,trumped_result>  SlotResults;
	map<int,string>          SlotNotes;

	// slot 0 == Centaur Adapter
	SlotResults[0] = Untested_result;
	SlotNotes[0]   = "Skipped";

	for (set<int>::iterator it = SlotsDetected.begin();
	     it != SlotsDetected.end();) 
	{
		int slot = (*it++);
		SlotResults[slot] = Untested_result;
		SlotNotes[slot]   = "Skipped";
	}

	//////////////////////////////////////////////////////////////////
	// Generate the Instrument "to do" list (InstrumentsToBeTested)
	//////////////////////////////////////////////////////////////////

	// Start with all detected instruments:

	set<TESTHEAD_SLOT_TYPE> InstrumentsToBeTested = InstrumentsDetected;
	set<int>                SlotsToBeTested       = SlotsDetected;

	//////////////////////////////////////////////////////////////////
	// Make a list of detected instruments which are not implemented in Connect_ck.
	// This might occur if running old software on new hardware.

	InstrumentToDutIOTest DutIoTestList;

	set<TESTHEAD_SLOT_TYPE> UnimplementedInstruments;
	for (set<TESTHEAD_SLOT_TYPE>::iterator it = InstrumentsToBeTested.begin();
		 it != InstrumentsToBeTested.end();)
	{
		// Iterate here, instead if in the "for()", to avoid
		// erase()ing the instrument at the current iterator position.
		// (which might be legal, but why push it)
		TESTHEAD_SLOT_TYPE instType = (*it++);

		bool supported = DutIoTestList.isSupported(instType);
		if (!supported)
		{
			UnimplementedInstruments.insert(instType);
			InstrumentsToBeTested.erase(instType);
		}
	}

	//////////////////////////////////////////////////////////////////
	// Make a list of supported instruments which are disabled in TestTool
	//
	// SPR 131242 - skipped slots do not cause Halted status

	set<TESTHEAD_SLOT_TYPE> DisabledInstruments;
	for (set<TESTHEAD_SLOT_TYPE>::iterator it = InstrumentsToBeTested.begin();
	     it != InstrumentsToBeTested.end();)
	{
		// This avoids erase()ing the instrument at the current iterator position.
		TESTHEAD_SLOT_TYPE instType = (*it++);

		bool disabled = DutIoTestList.isDisabled(instType);
		if (disabled)
		{
			DisabledInstruments.insert(instType);
			InstrumentsToBeTested.erase(instType);
		}
	}


	//////////////////////////////////////////////////////////////////
	// Move Disabled instruments from SlotsToBeTested to SkippedSlots

	set<int> SkippedSlots;
	if ( !DisabledInstruments.empty())
	{
		for (set<int>::iterator slot_iter = SlotsToBeTested.begin();
			 slot_iter != SlotsToBeTested.end();
			 )
		{
			int slot = (*slot_iter++);
			TESTHEAD_SLOT_TYPE slotType = tester->GetBoardType(slot);
			bool disabled = (DisabledInstruments.count(slotType) != 0);
			if (disabled)
			{
				const char *instTypeStr = testerConfig->GetBoardTypeString(slotType);
				// allSlotResult  |= Skipped_result;
				SlotResults[slot] |= Skipped_result;
				SlotNotes[slot]    = "TestTool: Disable_";
				SlotNotes[slot]   += instTypeStr;
				SkippedSlots.insert(slot);
				SlotsToBeTested.erase(slot);
			}
		} // end if (disabled)
	} // end DisabledInstruments


	//////////////////////////////////////////////////////////////////
	// Move Unimplemented instruments from SlotsToBeTested to SkippedSlots

	if ( !UnimplementedInstruments.empty())
	{
		for (set<int>::iterator slot_iter = SlotsToBeTested.begin();
			 slot_iter != SlotsToBeTested.end();
			 )
		{
			int slot = (*slot_iter++);
			TESTHEAD_SLOT_TYPE slotType = tester->GetBoardType(slot);
			bool unimplemented = (UnimplementedInstruments.count(slotType) != 0);
			if (unimplemented)
			{
				const char *instTypeStr = testerConfig->GetBoardTypeString(slotType);
				// allSlotResult  |= Skipped_result;
				SlotResults[slot] |= Skipped_result;
				SlotNotes[slot]    = "Not implemented: ";
				SlotNotes[slot]   += instTypeStr;
				SkippedSlots.insert(slot);
				SlotsToBeTested.erase(slot);
			}
		} // end if (disabled)
	} // end UnimplementedInstruments

	//////////////////////////////////////////////
	// Debug: Print the hardware configuration
	//////////////////////////////////////////////

	bool debug = (g_dutIoSlot != 0) ||
		         (!DisabledInstruments.empty()) ||
		         (!UnimplementedInstruments.empty());

	if (debug)
	{
		printf("Connect_ck: Slots detected:\n  ");
		printSet(SlotsDetected);
		printf( "\n");

		printf("\nConnect_ck: Instruments detected:\n  ");
		printSet(InstrumentsDetected);
		printf( "\n");

		if ( !DisabledInstruments.empty()) {
			printf( "Connect_ck: Disabled Instruments: ");
			printSet(DisabledInstruments);
			printf( "\n");
		}

		if ( !UnimplementedInstruments.empty()) {
			printf( "Connect_ck: Instruments which are not implemented: ");
			printSet(UnimplementedInstruments);
			printf( "\n");
		}

		if ( !DisabledInstruments.empty() ||
		     !UnimplementedInstruments.empty())
		{
			printf( "Connect_ck: Instruments to be Tested:\n  ");
			printSet(InstrumentsToBeTested);
			printf( "\n");
		}

		if (g_dutIoSlot) {
			printf("Connect_ck: Slot override: selecting slot: %d\n", g_dutIoSlot);
		}

		printf( "Connect_ck: Slots by Instrument type:\n");
		printSlotMap(SlotsByInstrument);
		printf( "\n");

		printf( "Connect_ck: Slots to be Tested:\n  ");
		printSet(SlotsToBeTested);
		printf( "\n");

	}

	//////////////////////////////////////////////////////////////////
	// Start with the master list of all available DutIo loadboards
	// which are compatible with this system type (and Centaur, if any).
	// The loadboards-needed list is generated from this, below.

	DcvLoadboardList *LoadboardsAvailable =
		DcvLoadboardInterface::getSystemDutIoLoadboards();

	//////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////
	// Special cases for Centaur loadboards 974-1015 and 974-1016
	bool usingCentaurTB = DcvLoadboardInterface::IsCentaur();
	if (usingCentaurTB)
	{
		bool enabled = !g_disable_CENTAURTB;
		if (enabled)
		{
			SlotResults[0] = UilbUserCbitsTest(0);
			allSlotResult |= SlotResults[0];
		}
		else {
			tester->DLogTestTitle("Centaur Transition Board DUT IO Test");
			tester->DLogTestMessage(1, "  Skipping Centaur Transition Board DUT IO Test");
			// record a Untested into this line of the summary.
			const char *why = "Disable_CENTAURTB";
			tester->DLog(abs(AUTONUM), "TestTool",
				TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, why, 0, 0);
		}
	}

	int lbCount = 0;
	bool usedInRecommendedOrder = true;

	// TBD: Can this code see the Reset button?
	// Infinite loadboard-request loop (until "break;")
	while (true)
	{
		int LoadboardResult = Untested_result;

		printf( "\n");
		if (SlotsToBeTested.empty())
		{
			const char *exceptions = "";
			if ( !DisabledInstruments.empty() ) {
				exceptions = "enabled ";
				if ( !UnimplementedInstruments.empty()) {
					exceptions = "implemented and enabled ";
				}
			}
			else if ( !UnimplementedInstruments.empty()) {
				exceptions = "implemented ";
			}
			printf( "Connect_ck: All %sslots have been tested\n", exceptions);

			if ( !DisabledInstruments.empty()) {
				printf( "  Disabled Instruments: ");
				printSet(DisabledInstruments);
			}

			if ( !UnimplementedInstruments.empty()) {
				printf( "  Not implemented: ");
				printSet(UnimplementedInstruments);
			}

			printf( "\n");
			break; // Break out of the Infinite loadboard-request loop
		}

		////////////////////////////////////////////////////
		// Generate a set of (remaining) loadboards needed

		set<LB_TYPE> SetOfLoadboardsNeeded;

		////////////////////////////////////////////////////
		// Check Instrument to slot compatibility for each loadboard 
		//
		// Cannot check the installed chicklet types,
		// since the loadboard(s) have not been installed yet

		for (set<int>::iterator slot_iter = SlotsToBeTested.begin();
			 slot_iter != SlotsToBeTested.end();
			 )
		{
			int InstSlot = (*slot_iter++);
			TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(InstSlot);

			int lbAvail = 0;
			DcvLoadboardList::iterator lb_iter = LoadboardsAvailable->begin();
			while (lb_iter != LoadboardsAvailable->end())
			{
				LB_TYPE lbType = (*lb_iter++);
				if (DcvLoadboardFeatures::IsInstrumentSlotCompatible(lbType, instType, InstSlot))
				{
					SetOfLoadboardsNeeded.insert(lbType);
					lbAvail++;
				}
			}

			if (lbAvail == 0)
			{
				allSlotResult         |= Skipped_result;
				SlotResults[InstSlot] |= Skipped_result;
				SlotNotes[InstSlot]    = "No loadboard available";
				SkippedSlots.insert(InstSlot);
				SlotsToBeTested.erase(InstSlot);
			}

		}

		////////////////////////////////////////////////////
		// Rearrange the (unordered) set into an (ordered) list
		// containing the loadboards needed
		// to test the remaining instruments.
		//
		// The order comes from LoadboardsAvailable

		DcvLoadboardList RequestedLoadboards;
		
		DcvLoadboardList::iterator ordered_iter = LoadboardsAvailable->begin();
		while (ordered_iter != LoadboardsAvailable->end())
		{
			LB_TYPE lbType = (*ordered_iter++);
			if (SetOfLoadboardsNeeded.count(lbType) != 0)
			{
				RequestedLoadboards.AddLoadboard(lbType);
			}
		}

		////////////////////////////////////////////////////
		// Ask for loadboard(s)
		
		bool isFirst = true;
		bool lbIsInstalled =
			DcvLoadboardInterface::AskForLoadboard(RequestedLoadboards, true, isFirst);
		usedInRecommendedOrder &= isFirst;

		if ( !lbIsInstalled) {
			// SPR 131242 - cancelled request is a normal exit.
			tester->DLogTestMessage(1, "<Loadboard request cancelled>");
			break; // Break out of the Infinite loadboard-request loop
		}

		////////////////////////////////////////////////////
		// Make a sublist of the remaining slots
		// which are compatible with the installed loadboard
		// (including chicklets)

		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
//		tester->DLogTestMessage(1, "Loadboard compatibility check:");

		set<int> SlotsToBeTestedWithThisLoadboard;
		for (set<int>::iterator slot_iter = SlotsToBeTested.begin();
			 slot_iter != SlotsToBeTested.end();
			 )
		{
			int InstSlot = (*slot_iter++);
			TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(InstSlot);
			bool lbCompatible = DcvLoadboardFeatures::IsInstrumentSlotCompatible(lbType, InstType, InstSlot);
			if (lbCompatible)
			{
				SlotsToBeTestedWithThisLoadboard.insert(InstSlot);
			}
		} // end for(slot_iter)

		////////////////////////////////////////////////////
		// Loop numLoops times over the SlotsToBeTestedWithThisLoadboard set,
		// before changing the loadboard

		// TBD: Needs a ".var" or optool variable to set "numLoops"
		int numLoops = 1;
		if (numLoops < 1)
			numLoops = 1;

		int sameLoadboardLoop = 0;
		while((sameLoadboardLoop++ < numLoops) && !SlotsToBeTestedWithThisLoadboard.empty())
		{
			if (numLoops != 1)
			{
				printf("Connect_ck: Repeating loadboard (loop %d of %d)\n\n", sameLoadboardLoop, numLoops);
			}

			for (set<int>::iterator slot_iter = SlotsToBeTestedWithThisLoadboard.begin();
				 slot_iter != SlotsToBeTestedWithThisLoadboard.end();
				 )
			{
				int InstSlot = (*slot_iter++);
				TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(InstSlot);
				const char *typeStr = testerConfig->GetBoardTypeString(instType);

				trumped_result slotResult = DutIoTestList.RunDutIoTest(InstSlot);

				// Upgrade the slot summary for this slot from "not run" to "untested",
				// for the title which has already been issued by RunDutIoTest().
				// This marks the tests as instrument-type specific,
				// preventing a "u" from being printed for all instrument types.
				char skipSlot[50];
				switch (slotResult)
				{

				case Fail_result:
				case Pass_result:
					break;

				case Skipped_result:
				case Untested_result:
					snprintf(skipSlot, sizeof(skipSlot),
						"Skipping %s DUT IO Test: slot %d", typeStr, InstSlot);
					tester->DLog(abs(AUTONUM), skipSlot,
						TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, "", InstSlot, 0);
					break;

				}

				switch (slotResult)
				{
				  case Fail_result:
					if (SlotResults[InstSlot] == Pass_result) {
						SlotNotes[InstSlot] = "Intermittent";
					} else {
						SlotNotes[InstSlot] = "Fail";
					}
					break;

				  case Pass_result:
					if (SlotResults[InstSlot] == Fail_result) {
						SlotNotes[InstSlot] = "Intermittent";
					} else {
						SlotNotes[InstSlot] = "Pass";
					}
					break;

				  case Skipped_result:
					SlotNotes[InstSlot] = "Skipped";
					break;

				  case Untested_result:
					SlotNotes[InstSlot] = "Untested";
					break;

				} // end switch (slotResult)

				SlotResults[InstSlot] |= slotResult;
				allSlotResult         |= slotResult;
				LoadboardResult       |= slotResult;

				// If (aborted)
				//	break;

			} // end for(slot_iter)

			// If (aborted)
			//	break;

		} // end for (sameLoadboardLoop)

		////////////////////////////////////////////////////
		// Remove slots from SlotsToBeTested,
		// if they were tested at least once using this loadboard

		for (set<int>::iterator slot_iter = SlotsToBeTestedWithThisLoadboard.begin();
			 slot_iter != SlotsToBeTestedWithThisLoadboard.end();
			 )
		{
			int InstSlot = (*slot_iter++);
			int slotResult = SlotResults[InstSlot];
			if (slotResult != Untested_result)
			{
				SlotsToBeTested.erase(InstSlot);
			}
		} // end (Remove tested slots from SlotsToBeTested)

		////////////////////////////////////////////////////
		// Update the list of loadboards-used

		StiFlashHeader *eeprom = DcvLoadboardInterface::GetLoadboardEEprom();
		if (lbCount == 0) {
			tester->DLogInfo("");
			tester->DLogInfo("Loadboard(s) used:");
			tester->DLogInfo("---------------------------------------------------------------------------");
			tester->DLogInfo("| Run# |  Result  | Part Number |Rev |   S/N    | Description");
			tester->DLogInfo("---------------------------------------------------------------------------");
			// Example:      "|12345 |   PASS   | 974-1016-01 | DA | 12345678 | Centaur cage 1 UILB Loadboard
			//               "|12346 | (0x0001) | 974-0286-01 | AA | 98765432 | Another Loadboard
		}
		char lbResultCode[32];
		snprintf(lbResultCode, sizeof(lbResultCode), "(0x%04x)", LoadboardResult);
		const char *lbResultPtr = lbResultCode;
		switch (LoadboardResult) {
			case Pass_result    : lbResultPtr = "  PASS  "  ; break;
			case Fail_result    : lbResultPtr = "  FAIL  "  ; break;
			case Skipped_result : lbResultPtr = " -skip- "  ; break;
			case Untested_result: lbResultPtr = "UNTESTED"  ; break;
			default:              break;
		}
		string lbDescrip = DcvLoadboardFeatures::getDescription(lbType);
		char lbResultLine[128];
		snprintf(lbResultLine, sizeof(lbResultLine),
			"|%5d | %-8s | %8s-%2s | %2s | %8s | %s", ++lbCount,
			lbResultPtr,
			eeprom->GetPartNumber(), eeprom->GetBoardVersion(),
			eeprom->GetBoardRevision(), eeprom->GetSerialNumber(),
			lbDescrip.c_str());
		tester->DLogInfo(lbResultLine);

	} // end while (true) Infinite loadboard-request loop

	if (lbCount != 0) {
		tester->DLogInfo("---------------------------------------------------------------------------");
		if ((lbCount > 1) && (!usedInRecommendedOrder)) {
			tester->DLogInfo("| Note: Loadboards were not installed in the recommended order");
			tester->DLogInfo("---------------------------------------------------------------------------");
		}
	}

	//////////////////////////////////////////////////////////////////
	// Add the remaining "To Be Tested" list to the Skipped list
	// and set the SlotResults[] and overall AllSlotResult to Skipped.
	// This can only happen if loadboard installation was cancelled.

	SkippedSlots.insert(SlotsToBeTested.begin(), SlotsToBeTested.end());

	for (set<int>::iterator slot_iter = SlotsToBeTested.begin();
		 slot_iter != SlotsToBeTested.end();
		 )
	{
		int InstSlot = (*slot_iter++);
		allSlotResult         |= Skipped_result;
		SlotResults[InstSlot] |= Skipped_result;
		SlotNotes[InstSlot]    = "Cancelled";
	} // end for(slot_iter)

	//////////////////////////////////////////////////////////////////
	// This section ensures there is a summary column for every slot,
	// specifically Disabled, Unimplemented, and Skipped slots (all "u").
	// Passing (".") and failing ("F") slots have already been covered.
	//
	// If no slots were tested of a particular type, this section 
	// prints the title, and logs an "untested" against all untested slots.
	// The DLog's in this section cause the title to be printed
	// in the summary, even if no slots were tested of that type.

	// No need to do this at all if no slots were skipped
	if ( !SkippedSlots.empty())
	{
		tester->DLogTestMessage(0, "Checking for untested slots");
	}
	// Looping on SkippedSlots creates a diagonal of "u"'s in the summary
	while ( !SkippedSlots.empty())
	{
		set<int>::iterator skippedSlot_iter = SkippedSlots.begin();
		int skippedSlot = (*skippedSlot_iter);
		TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(skippedSlot);
		const char *typeStr = testerConfig->GetBoardTypeString(instType);

		// Print the title
		char titleStr[32];
		snprintf(titleStr, sizeof(titleStr), "%s DUT IO Test", typeStr);
		tester->DLogTestTitle(titleStr);

		// record a "u" in the summary.
		set<int> &slotsOfThisType = SlotsByInstrument[instType];
		for (set<int>::iterator slot_iter = slotsOfThisType.begin();
			 slot_iter != slotsOfThisType.end();
			 )
		{
			int slot = (*slot_iter++);
			trumped_result slotResult = SlotResults[slot];
			if ((slotResult == Untested_result) || (slotResult == Skipped_result))
			{
				// These specific value, min, max, and channel parameters
				// record a DiagUntested into this line of the summary.
				const char *why = SlotNotes[slot].c_str();
				tester->DLog(abs(AUTONUM), why,
					TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, "", slot, 0);
			}
			SkippedSlots.erase(slot);
		}

	} // end while ( !SkippedSlots.empty())

	delete LoadboardsAvailable;

	return static_cast<trumped_result>(allSlotResult);

} // end PerformInterconnects(void)

