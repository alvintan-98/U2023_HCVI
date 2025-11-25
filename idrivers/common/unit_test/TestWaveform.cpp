///////////////////////////////////////////////////////////////////////////////
//
//	TestWaveformManager - Unit testing for UTLWaveformManager class
//
//  Created by Gerard Walschlager - Feb 24, 2009
//
///////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include "UnisonDriver.h"
#include <utl_PinML.h>

#include <vector>
#include <string>
#include "cosmlib/silo/Silo.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace std;


#define	MAX_TEST_WAVEFORMS	6

UTL_WAVEFORM_MANAGER*	g_testWM = NULL;
PinML					g_testPins;
SITE					g_testSites[MAX_SUPPORTED_SITES];
UTL_WAVEFORM*			g_testWaveforms[MAX_TEST_WAVEFORMS]={0};
const int				MAX_PNAME = 1025;
static const char*		INDENT = "    ";
char 					sim_tester_name[MAX_PNAME];
static const char*		HWName1 = "DIGHSB11";
static const char*		HWName2 = "DIGHSB12";
static const char*		HWName3 = "DIGHSB13";
static const char*		HWName4 = "DIGHSB14";
static const char*		HWName5 = "DIGHSB15";
static const char*		HWName6 = "DIGHSB16";

class Cleaner
{
public:
	~Cleaner()
	{
		UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
		UTL_WAVEFORM* waveform = g_testWM->GetFirstWaveform(iter);
		while (waveform)
		{
			// setting some UTL_WAVEFORM pointers of g_testWaveforms array to NULL 
			// which already exist in g_testWM object and will be deleted 
			// in its destructor
			for (int i = 0; i < MAX_TEST_WAVEFORMS; i++)
			{
				if (waveform == g_testWaveforms[i])
				{
					g_testWaveforms[i] = NULL;
					break;
				}
			}
			waveform = g_testWM->GetNextWaveform(iter);
		}
		delete g_testWM;

		for (int i = 0; i < MAX_TEST_WAVEFORMS; i++)
			delete g_testWaveforms[i];
	}
} 
static cleaner;


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Helper method to create six test waveforms (waveform0 through waveform5)
//----------------------------------------------------------------------------------------------------------------------------------------------------
void CreateWaveformsForTesting()
{
	// Create scoped arbitrary waveforms for further testing
	// (name format is "waveformX" where X is a value from 0..MAX_TEST_WAVEFORMS-1)
	cout << "Creating six new waveforms for testing (indexes 0 through 5)" << endl;
	for (int i=0; i<MAX_TEST_WAVEFORMS; i++)
	{
		if (!g_testWaveforms[i])
		{
			char	name[64];
			sprintf(name, "waveform%d", i);
			g_testWaveforms[i] = new UTL_WAVEFORM(name, g_testPins, UTL_WAVEFORM_TYPE_ARBITRARY);
		}
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Setup helper method
//----------------------------------------------------------------------------------------------------------------------------------------------------
int GenerateResources(const char *res_name, int num_res, const char *hw_name)
{
    if ((res_name != NULL) && (hw_name != NULL) && (num_res > 0))
	{
		char buff[128];
		//	sprintf(buff, "Resource Name = %s_IU", res_name);
		//	sprintf(buff, "Hardware Name = %s_IU", hw_name);

		sprintf(buff, "%s", res_name);
    	UTL_RESOURCE_DESCRIPTOR *desc = new UTL_RESOURCE_DESCRIPTOR(res_name, 16, 1, 0 );
		int hw_type = UTL_RESOURCE_MANAGER::instance() -> RegisterHardwareType(hw_name);

		desc->SetPrefix ( "DP" );

		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType 	= hw_type;
		boardInfo.BoardName 	= hw_name;
		boardInfo.PartNumber 	= "999-1234";
		boardInfo.Revision   	= "AB";
		boardInfo.MinVariation  = 0;
		boardInfo.MaxVariation  = 999;
		desc->AddHardwareType( hw_type, boardInfo );

    	UTL_RESOURCE_MANAGER::instance() -> RegisterDescriptor(desc);
    	int res_type = UTL_RESOURCE_MANAGER::instance() -> GetResourceType(res_name);
		int first_res = UTL_RESOURCE_MANAGER::instance() -> GetFirstResource(res_type);

		return first_res;
    }
    return -1;
}

void parseConfigFile(std::string configFilename, Core::TesterBusIf::InstrumentIDMap &instrIDs) 
{
	// parse option -t <string>
	if (configFilename.empty()) {
		configFilename = "./unison_config";
		if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
			std::cout << "No unison_config file parsed." << std::endl;
			return;
		}
	}
	else if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
		// not a filename: try to read from simulator
		std::string const homeDir(getpwuid(getuid())->pw_dir);
		configFilename = homeDir + "/synchro_sim/" + configFilename + "/pwrup/unison_config";
	}
	if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
		std::cout << "Error: cannot access file " << configFilename << std::endl;
		exit(-1);
	}

	std::ifstream configFile(configFilename.c_str());
	if (!configFile) {
		std::cout << "Error opening file: " << configFilename << std::endl;
		exit(-1);
	}
	//std::cout << "opened file: " << configFilename << std::endl;

	char buff[4096];
	int slotOffset(-2); // -2 is skip mode.
	enum { ANY, UNISON, USER } state(ANY); 
	std::string rackStr("RackInventory");
	std::string tsthStr("TestHeadInventory");
	std::string crateStr("CRATE");
	while (configFile.getline(buff, sizeof(buff))) {
		char c, *linePtr(buff);
		while (((c = *linePtr++) != 0) && isspace(c));
		if (c == 0) continue;
		char nc = *linePtr;
		if (nc == 0) continue;
		if ((c == ';') || ((c == '-') && (nc == '-')))
			continue; // Skip complete comment lines, either format.

		if (c == '[') {
			if (state == USER) {
				std::cout << "ERROR - in userConfigFile: "<< configFilename << std::endl;
				std::cout << "   Mixed unison / user config syntax detected." << std::endl;
				exit(-1);
			}	
			state = UNISON;
			std::string line(linePtr);
			if      (line.find(rackStr) != std::string::npos) slotOffset = 191;
			else if (line.find(tsthStr) != std::string::npos) slotOffset = 0;
			else slotOffset = -2; // Restore back to skipMode.
			continue;
		}
		else if ((c == 'C') && (nc == 'R')) {
			if (state == UNISON) {
				std::cout << "ERROR - in unisonConfigFile: "<< configFilename << std::endl;
				std::cout << "   Mixed unison / user config syntax detected." << std::endl;
				exit(-1);
			}	
			state = USER;
			std::string line(linePtr-1);
			if (line.find(crateStr) != 0) continue;
			// found a crate declaration line
			// format: CRATE <crate> : <crateName>
			linePtr += crateStr.size()-1;
			int crate(atoi(linePtr));
			switch( crate ) {
			case 68 :
				slotOffset = 238; 			//	UTL Crate68 Slot17 => last tb slot 255, offset = (32 * 8 - 1) - 17								(NON_EE_PSEUDO_CRATE)
				break;
			case 100 : 						//	UTL Crate100 => tb slot 192+, offset = (32 * 6 - 1)		- usable for both X series and DiamondX (CX CRATE)
			case 104 : 						//	UTL Crate104 => tb slot 192+, offset = (32 * 6 - 1)		- usable for DiamondX only				(GENERIC CRATE)
				slotOffset = 191;
				break;
			default :
				slotOffset = -1;   // P slots need -1 adjustment.
				break;
			}
			//	std::cout << "crate" << crate << " -> slotOffset=" << slotOffset << std::endl;
			continue;
		}

		if ((slotOffset >= -1) && ((c == 'P') || (c == 'S'))) {
			// found a slot declaration line
			// userconfig   format: P<slot> : xxxxx
			// unisonconfig format: S<slot> = xxxxx

			// Board syntax xxxxx supports 2 formats:
			// LTXC style: <boardName> <partNumber>-<revision>-<serialNumber> <options>
			//        with <partNumber> = ppp-nnnn-vv
			//
			// 3rd party vendor / customer partnumbers
			//  Generic style: <boardName> <partNumber> <variation>.<revision> <serialNumber>

			// get slot
			int slot(atoi(linePtr) + slotOffset);

			// get board name
			nc = (c == 'P') ? ':' : '=';
			while (((c = *linePtr++) != 0) && (c != nc));
			if (c == nc) c = *linePtr++;
			while ((c != 0) && isspace(c)) c = *linePtr++;
			if (c == 0) continue;

			char *startPtr(linePtr-1);
			while (((c = *linePtr++) != 0) && !isspace(c));
			std::string boardName(startPtr, linePtr - startPtr -1);

			while((c != 0) && (isspace(c)!=0)) c = *linePtr++;
			startPtr = linePtr-1;
			int dcnt(0); // get part number / variation / revision / serialNumber
			char *varPtr(0);
			char *revPtr(0); 
			char *snPtr(0);

			if (c != 0) 
				while ((c = *linePtr++) != 0)
					if (isspace(c)) break;
					else if (c == '-') {
						++dcnt;
						if      (dcnt == 2) varPtr = linePtr;
						else if (dcnt == 3) revPtr = linePtr;
						else if (dcnt == 4) snPtr  = linePtr;
					}
			std::string vendor("LTXC");
			std::string partNumber(startPtr, linePtr - startPtr -1);
			std::string variation;
			std::string serialNumber;
			std::string revId;
			if (dcnt >= 2) { // LTX style:  xxx-yyyy-vv-rr[-sernumzzzz]
				// vv = variation.
				// rr = revId.
				if (!varPtr) varPtr = linePtr;
				if (!revPtr) revPtr = linePtr;
				if (varPtr != linePtr) 
					variation = std::string(varPtr, revPtr - varPtr -1);
				if (!snPtr)  snPtr = linePtr;
				if (revPtr != linePtr) 
					revId     = std::string(revPtr, snPtr - revPtr -1);
				if (revId == "?") revId.clear();
				if (revId == "*") revId.clear();
				if (snPtr != linePtr) 
					serialNumber = std::string(snPtr, linePtr - snPtr -1);
				if (serialNumber == "?") serialNumber.clear();
				if (serialNumber == "*") serialNumber.clear();
				partNumber.resize(varPtr-startPtr-1);
			}
			else { // Free-form style: Vendor_BoardName partnum&aBcD var123.revABC sernumzzzz
				size_t venP(boardName.find('_'));
				if ((venP != std::string::npos) && (venP < boardName.size())) {
					vendor = boardName.substr(0,venP);
					boardName.erase(0,venP+1);
				}

				if (c != 0) // Get variation.
					while (((c = *linePtr++) != 0) && isspace(c));
				if (c != 0) { // Get variation.
					varPtr = linePtr-1;
					int dcnt(0);
					while (((c = *linePtr++) != 0) && !isspace(c))
						if (c == '.') {
							dcnt++;
							revPtr = linePtr;
						}
					if (dcnt != 1) 
						variation = std::string(varPtr, linePtr - varPtr -1);
					else {
						variation = std::string(varPtr, revPtr  - varPtr -1);
						revId     = std::string(revPtr, linePtr - revPtr -1);
					}
				}
				if (c != 0) 
					while (((c = *linePtr++) != 0) && isspace(c));
				if (c != 0) { // Get serialnumber.
					snPtr = linePtr-1;
					while (((c = *linePtr++) != 0) && !isspace(c));
					serialNumber = std::string(snPtr, linePtr - snPtr -1);
				}
			}
			//std::cout << line << " -> s'" << slot << "' b'" << boardName << "' p'" << partNumber 
			//          << "' v'" << variation << "' s'" << serialNumber << "'" << std::endl;
			instrIDs[slot] = Core::InstrumentId(vendor, boardName, variation, partNumber, serialNumber, revId);
		}
	}
	configFile.close();
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PreSetup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PreSetup(void)
{
    // unison managers
    Cosmos::Silo::Manager::loadAllPlugins("config/required", false, true);

    std::cout<<" Step1: BusDetect"<<std::endl;
    Core::TesterBusIf testerBusIf;
    testerBusIf.busDetect();
	
    // If restarting clear out prior info.
    Core::ResourceManager::Reference().clear();
    Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

    Core::InstrumentConfig::ConfigMode cfgMode = 
      Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading

    Core::TesterBusIf::InstrumentIDMap simInstrIDs;
    if (testerBusIf.isSimMode()) // fill in simulated instruments from config
		parseConfigFile("unison_config", simInstrIDs);

	std::cout<<" Step2: Instantiate instruments"<<std::endl;
	testerBusIf.probeBus(simInstrIDs); // infrastucture loading in sim mode.

	std::cout<<" Step3: InstrumentTable config"<<std::endl;
	testerBusIf.configBus(cfgMode, simInstrIDs);
	testerBusIf.initBus();

	Core::HWContext hwc; 
	std::cout<<" Step4: Probe instruments"<<std::endl;
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		std::cout<<"   Probing: "<<*instr<<std::endl;
		instr->probeConfig(hwc);
	}
	std::cout<<" Step5: Configure ResourceManager"<<std::endl;
	Core::ResourceManager::Reference().initialize();

	std::cout<<" Step6: Configure instruments"<<std::endl;
	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
			std::cout<<"   Config:  "<<itemIter.getInstrument()<<std::endl;
		}
		instr.hwConfig(hwc, cfgMode);
	}

    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

bool SetupSitesAndPins(void)
{
	// Setup valid sites to test against
	cout << "\n=== Creating four SITEs to test against ===\n\n";
    g_testSites[0] = SITE_1;
    g_testSites[1] = SITE_2;
    g_testSites[2] = SITE_3;
    g_testSites[3] = SITE_4;

	// Set the loaded and active sites
    utl_Sites::SetLoadedSites(g_testSites, 4);
    utl_Sites::SetActiveSites(g_testSites, 4);

	cout << "\n=== Creating dummy Pins to test against ===\n\n";
    int localPgid = EV_GROUP_END+1;
    UTL_ResetDUTPins();
	LTXC::Core::ResourceManager &rsrcMgr(LTXC::Core::ResourceManager::Reference());
    rsrcMgr.initResourceAssignment();
    UTL_UnitTestAddBus("Addr", localPgid++, 16, 0, GenerateResources("XRes1", 64, HWName1), 4);
    UTL_UnitTestAddBus("Data", localPgid++, 16, 16, GenerateResources("XRes2", 64, HWName2), 4);
    UTL_CreateChannelBasedPins();

	// Setup pin list to test against
	g_testPins += "Data1";
	g_testPins += "Data2";
	g_testPins += "Addr1";
	g_testPins += "Addr2";
	g_testPins += "Addr3";
	g_testPins += "Addr4";

    return true;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CREATE_WAVEFORM_MANAGER_TEST)
{
	cout << "\n=== Begin CREATE_WAVEFORM_MANAGER test ===\n\n";

	// Test to ensure that the DSP instance is created first time
	cout << "Calling GetDSPInstance to ensure new waveform manager is created" << endl;
	g_testWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
	CHECK(g_testWM != NULL);

	// Ensure that the same instance is referenced on further accesses
	cout << "Calling GetDSPInstance to ensure previous waveform manager is returned" << endl;
	UTL_WAVEFORM_MANAGER*	tempWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
	CHECK(tempWM == g_testWM);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation, deletion and prepared state for waveforms
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(WAVEFORMS_TEST)
{
	cout << "\n=== Begin WAVEFORMS test ===\n\n";

	// Create each different type of waveform and verify the state of them
	cout << "Creating and verifying waveforms" << endl;
	UTL_WAVEFORM	myArbitraryWaveform("myArbitraryWaveform", g_testPins, UTL_WAVEFORM_TYPE_ARBITRARY);
	UTL_WAVEFORM	myRampWaveform("myRampWaveform", g_testPins, UTL_WAVEFORM_TYPE_RAMP);
	UTL_WAVEFORM	myTriangleWaveform("myTriangleWaveform", g_testPins, UTL_WAVEFORM_TYPE_TRIANGLE);
	UTL_WAVEFORM	mySineWaveform("mySineWaveform", g_testPins, UTL_WAVEFORM_TYPE_SINE);
	CHECK(strcmp(myArbitraryWaveform.GetName(), "myArbitraryWaveform") == 0);
	CHECK(myArbitraryWaveform.GetPins() == g_testPins);
	CHECK(myArbitraryWaveform.GetType() == UTL_WAVEFORM_TYPE_ARBITRARY);
	CHECK(strcmp(myRampWaveform.GetName(), "myRampWaveform") == 0);
	CHECK(myRampWaveform.GetPins() == g_testPins);
	CHECK(myRampWaveform.GetType() == UTL_WAVEFORM_TYPE_RAMP);
	CHECK(strcmp(myTriangleWaveform.GetName(), "myTriangleWaveform") == 0);
	CHECK(myTriangleWaveform.GetPins() == g_testPins);
	CHECK(myTriangleWaveform.GetType() == UTL_WAVEFORM_TYPE_TRIANGLE);
	CHECK(strcmp(mySineWaveform.GetName(), "mySineWaveform") == 0);
	CHECK(mySineWaveform.GetType() == UTL_WAVEFORM_TYPE_SINE);
	CHECK(myArbitraryWaveform.GetPins() == g_testPins);

	// Test SetStatus & GetStatus statements (with valid pin/site combinations)
	cout << "Testing prepared state management for waveforms" << endl;
	myArbitraryWaveform.SetStatus(0, SITE_2, UTL_WAVEFORM_STATUS_PREPARED);
	myArbitraryWaveform.SetStatus(1, SITE_1, UTL_WAVEFORM_STATUS_PREPARED);
	myArbitraryWaveform.SetStatus(1, SITE_4, UTL_WAVEFORM_STATUS_PREPARED);
	CHECK(myArbitraryWaveform.GetStatus(0, SITE_2) == UTL_WAVEFORM_STATUS_PREPARED && myArbitraryWaveform.GetStatus(1, SITE_4) == UTL_WAVEFORM_STATUS_PREPARED);

	// Test ClearPrepared statement (with valid pin/site combinations)
	myArbitraryWaveform.SetStatus(0, SITE_2, UTL_WAVEFORM_STATUS_DEFINED);
	CHECK(myArbitraryWaveform.GetStatus(0, SITE_2) == UTL_WAVEFORM_STATUS_DEFINED);

	// Test ClearPrepared statement (for all pin/site combinations)
	//myArbitraryWaveform.ClearPrepared();
	//CHECK(!myArbitraryWaveform.GetPrepared(1, SITE_4) && !myArbitraryWaveform.GetPrepared(1, SITE_1));

	// Create scoped arbitrary waveforms for further testing
	CreateWaveformsForTesting();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the addition of waveforms to the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ADD_WAVEFORMS_TEST)
{
	cout << "\n=== Begin ADD_WAVEFORMS test ===\n\n";

	// Test the count before any waveforms are added to ensure it's zero
	CHECK_EQUAL(0, g_testWM->GetWaveformCount());

	// Add waveforms 1, 2, 3 and 5 to WaveformManager
	cout << "Adding four waveforms (waveform 1, 2, 3 and 5) to waveform manager" << endl;
	g_testWM->Add(g_testWaveforms[1]);
	g_testWM->Add(g_testWaveforms[2]);
	g_testWM->Add(g_testWaveforms[3]);
	g_testWM->Add(g_testWaveforms[5]);

	// Make sure manager has a count of 4 waveforms
	cout << "Verifying waveform count to be 4 after these additions" << endl;
	CHECK_EQUAL(4, g_testWM->GetWaveformCount());

	// Make sure we can determine if the list contains each waveform
	cout << "Verifying that waveform manager contains each of the four waveforms added" << endl;
	CHECK(g_testWM->Contains(g_testWaveforms[1]) && g_testWM->Contains(g_testWaveforms[2]) &&
			g_testWM->Contains(g_testWaveforms[3]) && g_testWM->Contains(g_testWaveforms[5]));

	// Make sure we can find each waveform added to list by name
	cout << "Verifying that we can find each of the four waveforms added to waveform manager" << endl;
	CHECK(g_testWM->FindWaveform("waveform1") == g_testWaveforms[1] &&
			g_testWM->FindWaveform("waveform2") == g_testWaveforms[2] &&
			g_testWM->FindWaveform("waveform3") == g_testWaveforms[3] &&
			g_testWM->FindWaveform("waveform5") == g_testWaveforms[5]);

	// Make sure we don't find waveforms not added to list
	CHECK(g_testWM->FindWaveform("waveform0") == NULL && g_testWM->FindWaveform("waveform4") == NULL);

	// Make sure list doesn't contain unexpected waveforms
	CHECK(g_testWM->Contains(g_testWaveforms[0]) == false && g_testWM->Contains(g_testWaveforms[4]) == false);

	// Make sure we can iterate through each waveform added to list
	cout << "Iterating through waveforms to verify each and print waveform name" << endl;
	UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
	UTL_WAVEFORM* waveform = g_testWM->GetFirstWaveform(iter);
	while (waveform)
	{
		CHECK((waveform == g_testWaveforms[1]) || (waveform == g_testWaveforms[2]) || (waveform == g_testWaveforms[3]) || (waveform == g_testWaveforms[5]));
		cout << INDENT << waveform->GetName() << endl;
		waveform = g_testWM->GetNextWaveform(iter);
	}

	// Add remaining waveforms 0 and 4
	cout << "Adding two remaining waveforms (waveform 0 and 4) to waveform manager" << endl;
	g_testWM->Add(g_testWaveforms[0]);
	g_testWM->Add(g_testWaveforms[4]);

	// Make sure we can iterate through each waveform added to list
	cout << "Iterating through all added waveforms to verify each and print waveform name" << endl;
	waveform = g_testWM->GetFirstWaveform(iter);
	while (waveform)
	{
		cout << INDENT << waveform->GetName() << endl;
		waveform = g_testWM->GetNextWaveform(iter);
	}

	CHECK( g_testWM->FindWaveform("waveformx") != g_testWaveforms[1] );
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the removal of waveforms from the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(REMOVE_WAVEFORMS_TEST)
{
	cout << "\n=== Begin REMOVE_WAVEFORMS test ===\n\n";

	// Remove waveforms 1 & 3
	cout << "Removing waveforms 1 and 3" << endl;
	g_testWM->Remove(g_testWaveforms[1]);
	g_testWM->Remove(g_testWaveforms[3]);

	// Test the count again
	cout << "Verifying waveform count to be 4 after removals" << endl;
	CHECK_EQUAL(4, g_testWM->GetWaveformCount());

	// Make sure we can find each remaining waveform
	cout << "Verifying that we can find each of the remaining waveforms (0, 2, 4 and 5)" << endl;
	CHECK(g_testWM->FindWaveform("waveform0") == g_testWaveforms[0] &&
			g_testWM->FindWaveform("waveform2") == g_testWaveforms[2] &&
			g_testWM->FindWaveform("waveform4") == g_testWaveforms[4] &&
			g_testWM->FindWaveform("waveform5") == g_testWaveforms[5]);

	// Make sure we can't find each removed waveform
	cout << "Verifying that we can no longer find each of the two removed waveforms (1 and 3)" << endl;
	CHECK(g_testWM->FindWaveform("waveform1") == NULL && g_testWM->FindWaveform("waveform3") == NULL);

	// Make sure list doesn't contain removed waveforms
	CHECK(g_testWM->Contains(g_testWaveforms[1]) == false && g_testWM->Contains(g_testWaveforms[3]) == false);

	// Make sure when we iterate that we only encounter the expected waveforms remaining
	cout << "Iterating through remaining waveforms to verify each and print waveform name" << endl;
	UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
	UTL_WAVEFORM* waveform = g_testWM->GetFirstWaveform(iter);
	while (waveform)
	{
		CHECK(waveform == g_testWaveforms[0] || waveform == g_testWaveforms[2] ||
		      waveform == g_testWaveforms[4] || waveform == g_testWaveforms[5]);
		cout << INDENT << waveform->GetName() << endl;
		waveform = g_testWM->GetNextWaveform(iter);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the deletion of waveforms from the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DELETE_WAVEFORMS_TEST)
{
	cout << "\n=== Begin DELETE_WAVEFORMS test ===\n\n";

	// Delete waveforms 0 & 2
	cout << "Deleting waveforms 0 and 2" << endl;
	g_testWM->Delete(g_testWaveforms[0]);
	g_testWaveforms[0] = NULL;
	g_testWM->Delete(g_testWaveforms[2]);
	g_testWaveforms[2] = NULL;

	// Test the count again
	cout << "Verifying waveform count to be 2 after deletions" << endl;
	CHECK_EQUAL(2, g_testWM->GetWaveformCount());

	// Make sure we can find each remaining waveform
	cout << "Verifying that we can find each of the two remaining waveforms (4 and 5)" << endl;
	CHECK(g_testWM->FindWaveform("waveform4") == g_testWaveforms[4] && g_testWM->FindWaveform("waveform5") == g_testWaveforms[5]);

	// Make sure we can't find each deleted waveform
	cout << "Verifying that we can no longer find each of the two deleted waveforms (0 and 2)" << endl;
	CHECK(g_testWM->FindWaveform("waveform0") == NULL && g_testWM->FindWaveform("waveform2") == NULL);

	// Make sure list doesn't contain deleted waveforms
    // This test is bad - the waveform memory was deleted up above, and this code then tries to access that
    // already free'd memory, which no longer belongs to the waveforms and may have been reused.
	// CHECK(g_testWM->Contains(g_testWaveforms[0]) == false && g_testWM->Contains(g_testWaveforms[2]) == false);

	// Make sure when we iterate that we only encounter the expected waveforms remaining
	cout << "Iterating through remaining waveforms to verify each and print waveform name" << endl;
	UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
	UTL_WAVEFORM* waveform = g_testWM->GetFirstWaveform(iter);
	while (waveform)
	{
		CHECK(waveform == g_testWaveforms[4] || waveform == g_testWaveforms[5]);
		cout << INDENT << waveform->GetName() << endl;
		if (waveform == g_testWaveforms[4])
			g_testWaveforms[4] = NULL;
		else if (waveform == g_testWaveforms[5])
			g_testWaveforms[5] = NULL;
		waveform = g_testWM->GetNextWaveform(iter);
	}

	// Delete all waveforms
	cout << "Deleting all waveforms" << endl;
	g_testWM->DeleteAllWaveforms();

	// Make sure count is zero
	cout << "Verifying waveform count to be zero" << endl;
	CHECK_EQUAL(0, g_testWM->GetWaveformCount());

	// Make sure we can find each remaining waveform
	cout << "Verifying that we can no longer find the waveforms just deleted (4 and 5)" << endl;
	CHECK(g_testWM->FindWaveform("waveform4") == NULL &&  g_testWM->FindWaveform("waveform5") == NULL);

	// Make sure first waveform with iterator is null
	cout << "Verifying empty waveform container iterator" << endl;
	waveform = g_testWM->GetFirstWaveform(iter);
	CHECK(waveform == NULL);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the selection (and subsequent clearing) of waveforms in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SELECT_WAVEFORMS_TEST)
{
	cout << "\n=== Begin SELECT_WAVEFORMS test ===\n\n";

	// Test the selected count
	cout << "Verifying selected waveform count to be initially zero" << endl;
	CHECK_EQUAL(0, g_testWM->GetSelectedWaveformCount());

	// Create waveforms 1, 3 and 4 since all were deleted in previous test
	CreateWaveformsForTesting();

	// Add back waveforms 1 and 3 and add waveform 4
	cout << "Adding waveforms 1, 3 and 4" << endl;
	g_testWM->Add(g_testWaveforms[1]);
	g_testWM->Add(g_testWaveforms[3]);
	g_testWM->Add(g_testWaveforms[4]);

	// Select waveforms 3 & 4
	cout << "Selecting waveforms 3 and 4" << endl;
	g_testWM->Select(g_testWaveforms[3], g_testPins);
	g_testWM->Select(g_testWaveforms[4], g_testPins);

	// Test the selected count again
	cout << "Verifying selected waveform count to be 2 after selecting two waveforms" << endl;
	CHECK_EQUAL(2, g_testWM->GetSelectedWaveformCount());

	// Make sure each waveform is selected
	cout << "Verifying selected status of two selected waveforms" << endl;
	CHECK(g_testWM->IsSelected(g_testWaveforms[3]) && g_testWM->IsSelected(g_testWaveforms[4]));

	// Make sure when we iterate that we only encounter the expected waveforms remaining
	cout << "Iterating through selected waveforms to verify each and print waveform name" << endl;
	UTL_CONST_WAVEFORM_ITERATOR iter;
	UTL_WAVEFORM* waveform = g_testWM->GetFirstSelectedWaveform(iter);
	while (waveform)
	{
		CHECK(waveform == g_testWaveforms[3] || waveform == g_testWaveforms[4]);
		cout << INDENT << waveform->GetName() << endl;
		waveform = g_testWM->GetNextSelectedWaveform(iter);
	}

	// Test clearing of selected waveforms and sequences
	cout << "Verifying unselection of all previously selected waveforms" << endl;
	g_testWM->UnselectAll();
	CHECK_EQUAL(0, g_testWM->GetSelectedWaveformCount());

	// Make sure each waveform is now unselected
	cout << "Verifying that after clear operation each of the waveforms have status of \"not selected\"" << endl;
	CHECK(!g_testWM->IsSelected(g_testWaveforms[3]) && !g_testWM->IsSelected(g_testWaveforms[4]));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of sequences in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SEQUENCES_TEST)
{
	cout << "\n=== Begin SEQUENCES test ===\n\n";

	cout << "Verifying initial conditions" << endl;
	CHECK_EQUAL(0, g_testWM->GetSequenceCount());
	CHECK_EQUAL(0, g_testWM->GetSelectedSequenceCount());

	// Create a sequence waveform and verify
	cout << "Creating three new sequences (sequence0 through sequence2)" << endl;
	UTL_SEQUENCE*	sequence0 = new UTL_SEQUENCE("sequence0", g_testPins);
	UTL_SEQUENCE*	sequence1 = new UTL_SEQUENCE("sequence1", g_testPins);
	UTL_SEQUENCE*	sequence2 = new UTL_SEQUENCE("sequence2", g_testPins);

	cout << "Verifying creation of sequences" << endl;
	CHECK((strcmp(sequence0->GetName(), "sequence0") == 0) &&
		  (strcmp(sequence1->GetName(), "sequence1") == 0) &&
		  (strcmp(sequence2->GetName(), "sequence2") == 0));

	// Add sequences to waveform manager
	cout << "Verifying addition of all three sequences to waveform manager" << endl;
	g_testWM->Add(sequence0);
	g_testWM->Add(sequence1);
	g_testWM->Add(sequence2);
	CHECK_EQUAL(3, g_testWM->GetSequenceCount());
	CHECK(g_testWM->Contains(sequence0) && g_testWM->Contains(sequence1) && g_testWM->Contains(sequence2));

	// Create an arbitrary waveform, ramp waveform and sine wavelets
	UTL_WAVEFORM	myArbitraryWaveform ("myArbitraryWavelet", g_testPins, UTL_WAVEFORM_TYPE_ARBITRARY);
	UTL_WAVEFORM	myRampWaveform ("myRampWavelet", g_testPins, UTL_WAVEFORM_TYPE_RAMP);
	UTL_WAVEFORM	mySineWaveform ("mySineWavelet", g_testPins, UTL_WAVEFORM_TYPE_SINE);

	// Create wavelets from all three waveforms
	cout << "Creating three wavelets (myArbitraryWavelet, myRampWavelet, mySineWavelet)" << endl;
	UTL_WAVELET*	myArbitraryWavelet = new UTL_WAVELET(&myArbitraryWaveform);
	UTL_WAVELET*	myRampWavelet = new UTL_WAVELET(&myRampWaveform);
	UTL_WAVELET*	mySineWavelet = new UTL_WAVELET(&mySineWaveform);

	// Add all three wavelets to sequence
	cout << "Adding all three wavelets to sequence0" << endl;
	sequence0->Add(myArbitraryWavelet);
	sequence0->Add(myRampWavelet);
	sequence0->Add(mySineWavelet);

	cout << "Verifying addition of three wavelets to sequence0" << endl;
	CHECK_EQUAL(3, sequence0->GetWaveletCount());

	// Verifying indexed accessors to wavelets
	cout << "Verifying indexed accessors to wavelets added to sequence0" << endl;
	CHECK(sequence0->GetWavelet(0) == myArbitraryWavelet &&
			sequence0->GetWavelet(1) == myRampWavelet &&
			sequence0->GetWavelet(2) == mySineWavelet);

	// Verify the retrieval of wavelet by index
	cout << "Printing names of all wavelets added to sequence0" << endl;
	for (int i=0; i<3; i++)
	{
		CHECK(sequence0->GetWavelet(1) == myRampWavelet);
		cout << INDENT << sequence0->GetWavelet(i)->GetWaveform()->GetName() << endl;
	}

	// Select two of the three sequences in waveform manager
	cout << "Verifying selection of only sequences 1 and 2" << endl;
	g_testWM->Select(sequence1, g_testPins);
	g_testWM->Select(sequence2, g_testPins);
	CHECK_EQUAL(2, g_testWM->GetSelectedSequenceCount());
	CHECK(!g_testWM->IsSelected(sequence0) && g_testWM->IsSelected(sequence1) && g_testWM->IsSelected(sequence2));

	// Make sure when we iterate that we only encounter the expected sequences remaining
	cout << "Iterating through selected sequences to verify each and print sequence name" << endl;
	UTL_CONST_SEQUENCE_ITERATOR viter;
	UTL_SEQUENCE* sequence = g_testWM->GetFirstSelectedSequence(viter);
	while (sequence)
	{
		CHECK(sequence == sequence1 || sequence == sequence2);
		cout << INDENT << sequence->GetName() << endl;
		sequence = g_testWM->GetNextSelectedSequence(viter);
	}

	// Test clearing of selected sequences
	cout << "Verifying unselection of all previously selected sequences" << endl;
	g_testWM->UnselectAll();
	CHECK_EQUAL(0, g_testWM->GetSelectedSequenceCount());

	// Make sure each sequence is now unselected
	cout << "Verifying that after clear operation each of the sequences have status of \"not selected\"" << endl;
	CHECK(!g_testWM->IsSelected(sequence1) && !g_testWM->IsSelected(sequence2));

	// Delete sequence 1
	cout << "Deleting sequence1" << endl;
	g_testWM->Delete(sequence1);

	// Make sure count is two
	cout << "Verifying sequence count to be two (sequence0 and sequence2)" << endl;
	CHECK_EQUAL(2, g_testWM->GetSequenceCount());

	// Make sure when we iterate that we only encounter the expected sequences remaining
	cout << "Iterating through sequences to verify each and print sequence name" << endl;

	UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
	sequence = g_testWM->GetFirstSequence(iter);
	while (sequence)
	{
		CHECK(sequence == sequence0 || sequence == sequence2);
		cout << INDENT << sequence->GetName() << endl;
		sequence = g_testWM->GetNextSequence(iter);
	}

	// Delete all sequences
	cout << "Deleting all sequences" << endl;
	g_testWM->DeleteAllSequences();

	// Make sure count is zero
	cout << "Verifying sequence count to be zero" << endl;
	CHECK_EQUAL(0, g_testWM->GetSequenceCount());
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of serdes waveform in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST (SERDES_WAVEFORM_TEST)
{
    cout << "\n=== Begin SERDES_WAVEFORM_TEST ===\n\n";
    bool lPrintSerdesWaveform = true;

    // Get SERDES waveform manager instance (must not be NULL)
    UTL_WAVEFORM_MANAGER* serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    CHECK (serdesWMPtr != NULL);

    cout << "Creating serdes send waveform for testing" << endl;
    // Create serdes waveform
    UTL_SERDES_WAVEFORM* mySerdesSendWaveform = new UTL_SERDES_WAVEFORM ("myTxWave1", g_testPins, UTL_WAVEFORM_TYPE_SERDES_SEND, 1024);
    CHECK (mySerdesSendWaveform != NULL);
    CHECK (mySerdesSendWaveform -> GetNumSymbols () == 1024);
    cout << "Checking Add, Remove method of WaveformManager" << endl;
    CHECK (serdesWMPtr -> Contains (mySerdesSendWaveform) == false);
    serdesWMPtr -> Add (mySerdesSendWaveform);
    CHECK (serdesWMPtr -> Contains (mySerdesSendWaveform) == true);
    CHECK (serdesWMPtr -> FindWaveform ("myTxWave1") == mySerdesSendWaveform);
    CHECK (serdesWMPtr -> GetWaveformCount () == 1);
    serdesWMPtr -> Remove (mySerdesSendWaveform);
    CHECK (serdesWMPtr -> Contains (mySerdesSendWaveform) == false);
    if (lPrintSerdesWaveform == true) {
	cout << mySerdesSendWaveform -> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)

    cout << "Creating serdes capture waveform for testing" << endl;
    // Create another serdes waveform
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform = new UTL_SERDES_WAVEFORM ("myRxWave1", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 512);
    CHECK (mySerdesCaptureWaveform != NULL);
    if (lPrintSerdesWaveform == true) {
	cout << mySerdesCaptureWaveform -> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesCaptureWaveform -> GetNumSymbols () == 512);

    cout << "Deleting serdes send waveform" << endl;
    // Remove one of the waveform
    delete mySerdesSendWaveform;

    cout << "Creating another serdes send waveform with different parameters" << endl;
    // Create another serdes waveform
    mySerdesSendWaveform = new UTL_SERDES_WAVEFORM ("myTxWave2", g_testPins, UTL_WAVEFORM_TYPE_SERDES_SEND, 16);
    CHECK (mySerdesSendWaveform != NULL);
    if (lPrintSerdesWaveform == true) {
	cout << mySerdesSendWaveform -> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesSendWaveform -> GetNumSymbols () == 16);

    cout << "Creating another serdes capture waveform with different parameters" << endl;
    // Create another serdes waveform
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform2Ptr = new UTL_SERDES_WAVEFORM ("myRxWave2", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 4096);
    CHECK (mySerdesCaptureWaveform2Ptr != NULL);
    if (lPrintSerdesWaveform == true) {
	cout << mySerdesCaptureWaveform2Ptr -> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesCaptureWaveform2Ptr -> GetNumSymbols () == 4096);

    // Remove the waveforms and check GetUtlSerdesWaveformFromId does not find it
    delete mySerdesCaptureWaveform2Ptr;
    delete mySerdesCaptureWaveform;
    delete mySerdesSendWaveform;

    cout << "\n=== End of SERDES_WAVEFORM_TEST ===\n\n";
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of serdes waveform in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST (SERDES_SEQUENCE_TEST)
{
    cout << "\n=== Begin SERDES_SEQUENCE_TEST ===\n\n";
    bool lPrintSerdesSequence = true;

    UTL_WAVEFORM_MANAGER* serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    CHECK (serdesWMPtr != NULL);

    cout << "Creating number of serdes send / capture waveform for testing" << endl;
    // Create serdes send waveform 1
    UTL_SERDES_WAVEFORM* mySerdesSendWaveform1Ptr = new UTL_SERDES_WAVEFORM ("myTxWave1", g_testPins, UTL_WAVEFORM_TYPE_SERDES_SEND, 1024);
    CHECK (mySerdesSendWaveform1Ptr != NULL);
    // Create serdes send waveform 2
    UTL_SERDES_WAVEFORM* mySerdesSendWaveform2Ptr = new UTL_SERDES_WAVEFORM ("myTxWave2", g_testPins, UTL_WAVEFORM_TYPE_SERDES_SEND, 2048);
    CHECK (mySerdesSendWaveform2Ptr != NULL);
    // Create serdes send waveform 3
    UTL_SERDES_WAVEFORM* mySerdesSendWaveform3Ptr = new UTL_SERDES_WAVEFORM ("myTxWave3", g_testPins, UTL_WAVEFORM_TYPE_SERDES_SEND, 4096);
    CHECK (mySerdesSendWaveform3Ptr != NULL);
    // Create serdes capture waveform 1
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform1Ptr = new UTL_SERDES_WAVEFORM ("myRxWave1_Toggle", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 8 * 1024);
    CHECK (mySerdesCaptureWaveform1Ptr != NULL);
    // Create serdes capture waveform 2
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform2Ptr = new UTL_SERDES_WAVEFORM ("myRxWave2_Sync", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 256);
    CHECK (mySerdesCaptureWaveform2Ptr != NULL);
    // Create serdes capture waveform 3
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform3Ptr = new UTL_SERDES_WAVEFORM ("myRxWave3_Match", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 512);
    CHECK (mySerdesCaptureWaveform3Ptr != NULL);
    // Create serdes capture waveform 4
    UTL_SERDES_WAVEFORM* mySerdesCaptureWaveform4Ptr = new UTL_SERDES_WAVEFORM ("myRxWave4_Acquire", g_testPins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, 1024 * 1024);
    CHECK (mySerdesCaptureWaveform4Ptr != NULL);

    cout << "Creating serdes send sequence for testing" << endl;
    // Create serdes send sequence: mySerdesSendSequence1Ptr
    UTL_SERDES_SEQUENCE* mySerdesSendSequence1Ptr = new UTL_SERDES_SEQUENCE ("myTxSeq1", g_testPins, SERDES_DISPARITY_NONE, 10);
    CHECK (mySerdesSendSequence1Ptr != NULL);
    if (lPrintSerdesSequence == true) {
	// Print before adding wavelets to the sequence
	cout << mySerdesSendSequence1Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)
    CHECK (mySerdesSendSequence1Ptr -> GetDisparity () == SERDES_DISPARITY_NONE);
    CHECK (mySerdesSendSequence1Ptr -> GetSymbolLength () == 10);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == false);
    cout << "Adding sequence to the waveform manager for testing" << endl;
    // Add the sequence to the WaveformManager
    serdesWMPtr -> Add (mySerdesSendSequence1Ptr);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == true);
    // Create wavelets for mySerdesSendSequence1Ptr
    UTL_SERDES_WAVELET*	Seq1Wavelet1Ptr = new UTL_SERDES_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendWaveform1Ptr, "RPT 52");
    CHECK (Seq1Wavelet1Ptr != NULL);
    bool Seq1Wavelet1ValidInstr = Seq1Wavelet1Ptr -> ValidateInstruction ();
    CHECK (Seq1Wavelet1ValidInstr == true);
    UTL_SERDES_WAVELET*	Seq1Wavelet2Ptr = new UTL_SERDES_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendWaveform2Ptr, "");
    CHECK (Seq1Wavelet2Ptr != NULL);
    bool Seq1Wavelet2ValidInstr = Seq1Wavelet2Ptr -> ValidateInstruction ();
    CHECK (Seq1Wavelet2ValidInstr == true);
    UTL_SERDES_WAVELET*	Seq1Wavelet3Ptr = new UTL_SERDES_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendWaveform1Ptr, "RPT 10");
    CHECK (Seq1Wavelet3Ptr != NULL);
    bool Seq1Wavelet3ValidInstr = Seq1Wavelet3Ptr -> ValidateInstruction ();
    CHECK (Seq1Wavelet3ValidInstr == true);
    // Add wavelets to mySerdesSendSequence1Ptr
    CHECK (mySerdesSendSequence1Ptr -> Contains (Seq1Wavelet1Ptr) == false);
    CHECK (serdesWMPtr -> IsWavelet (mySerdesSendWaveform1Ptr) == false);
    cout << "Adding serdes wavelet to the serdes sequence for testing" << endl;
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet1Ptr);
    CHECK (mySerdesSendSequence1Ptr -> Contains (Seq1Wavelet1Ptr) == true);
    CHECK (serdesWMPtr -> IsWavelet (mySerdesSendWaveform1Ptr) == true);
    cout << "Removing sequence to the waveform manager" << endl;
    // Remove the sequence from the WaveformManager
    serdesWMPtr -> Remove (mySerdesSendSequence1Ptr);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == false);

    cout << "Adding more serdes wavelet to the serdes sequence for testing" << endl;
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet2Ptr);
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet3Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWaveletCount () == 3);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (0) == Seq1Wavelet1Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (1) == Seq1Wavelet2Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (2) == Seq1Wavelet3Ptr);
    CHECK (mySerdesSendSequence1Ptr -> Find (mySerdesSendWaveform1Ptr) == Seq1Wavelet1Ptr); // returns the first wavelet with the waveform
    if (lPrintSerdesSequence == true) {
	// Print after adding wavelets to the sequence
	cout << mySerdesSendSequence1Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

    cout << "Creating another serdes send sequence for testing" << endl;
    // Create serdes send sequence: mySerdesSendSequence2Ptr
    UTL_SERDES_SEQUENCE* mySerdesSendSequence2Ptr = new UTL_SERDES_SEQUENCE ("myTxSeq2", g_testPins, SERDES_DISPARITY_8B10B, 10);
    CHECK (mySerdesSendSequence2Ptr != NULL);
    CHECK (mySerdesSendSequence2Ptr -> GetDisparity () == SERDES_DISPARITY_8B10B);
    CHECK (mySerdesSendSequence2Ptr -> GetSymbolLength () == 10);
    // Create wavelets for mySerdesSendSequence2Ptr
    UTL_SERDES_WAVELET*	Seq2Wavelet1Ptr = new UTL_SERDES_WAVELET (mySerdesSendSequence2Ptr, mySerdesSendWaveform3Ptr, "RPT INF");
    cout << "Adding serdes wavelet to the serdes sequence for testing" << endl;
    // Add wavelets to mySerdesSendSequence2Ptr
    CHECK (mySerdesSendSequence2Ptr -> GetWaveletCount () == 0);
    mySerdesSendSequence2Ptr -> Add (Seq2Wavelet1Ptr);
    CHECK (mySerdesSendSequence2Ptr -> GetWaveletCount () == 1);
    CHECK (mySerdesSendSequence2Ptr -> Find (mySerdesSendWaveform3Ptr) == Seq2Wavelet1Ptr);
    if (lPrintSerdesSequence == true) {
	// Print after adding wavelets to the sequence
	cout << mySerdesSendSequence2Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

    cout << "Creating serdes capture sequence for testing" << endl;
    // Create serdes capture sequence: mySerdesCaptureSequence3Ptr
    UTL_SERDES_SEQUENCE* mySerdesCaptureSequence3Ptr = new UTL_SERDES_SEQUENCE ("myRxSeq3", g_testPins, SERDES_DISPARITY_NONE, 10);
    CHECK (mySerdesCaptureSequence3Ptr != NULL);
    CHECK (mySerdesCaptureSequence3Ptr -> GetDisparity () == SERDES_DISPARITY_NONE);
    CHECK (mySerdesCaptureSequence3Ptr -> GetSymbolLength () == 10);
    // Create wavelets for mySerdesCaptureSequence3Ptr
    UTL_SERDES_WAVELET*	Seq3Wavelet1Ptr = new UTL_SERDES_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureWaveform1Ptr, "TRACK ON, RPT INF");
    CHECK (Seq3Wavelet1Ptr != NULL);
    UTL_SERDES_WAVELET*	Seq3Wavelet2Ptr = new UTL_SERDES_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureWaveform2Ptr, "TRACK ON, SYNC ON");
    CHECK (Seq3Wavelet2Ptr != NULL);
    UTL_SERDES_WAVELET*	Seq3Wavelet3Ptr = new UTL_SERDES_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureWaveform3Ptr, "TRACK ON");
    CHECK (Seq3Wavelet3Ptr != NULL);
    UTL_SERDES_WAVELET*	Seq3Wavelet4Ptr = new UTL_SERDES_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureWaveform4Ptr, "TRACK ON, CMODE ACQ");
    CHECK (Seq3Wavelet4Ptr != NULL);
    cout << "Adding serdes wavelet to the serdes sequence for testing" << endl;
    // Add wavelets to mySerdesCaptureSequence3Ptr
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet1Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet2Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet3Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet4Ptr);
    CHECK (mySerdesCaptureSequence3Ptr -> GetWaveletCount () == 4);
    if (lPrintSerdesSequence == true) {
	// Print after adding wavelets to the sequence
	cout << mySerdesCaptureSequence3Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

#if 0
    cout << "Deleting serdes wavelet" << endl;
    delete Seq3Wavelet4Ptr;
    delete Seq3Wavelet3Ptr;
    delete Seq3Wavelet2Ptr;
    delete Seq3Wavelet1Ptr;
    delete Seq2Wavelet1Ptr;
    delete Seq1Wavelet3Ptr;
    delete Seq1Wavelet2Ptr;
    delete Seq1Wavelet1Ptr;
#endif

    cout << "Deleting serdes sequences" << endl;
    delete mySerdesCaptureSequence3Ptr;
    delete mySerdesSendSequence2Ptr;
    delete mySerdesSendSequence1Ptr;

    cout << "Deleting serdes waveforms" << endl;
    delete mySerdesCaptureWaveform4Ptr;
    delete mySerdesCaptureWaveform3Ptr;
    delete mySerdesCaptureWaveform2Ptr;
    delete mySerdesCaptureWaveform1Ptr;

    delete mySerdesSendWaveform3Ptr;
    delete mySerdesSendWaveform2Ptr;
    delete mySerdesSendWaveform1Ptr;

    cout << "\n=== End of SERDES_SEQUENCE_TEST ===\n\n";
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of serdes dataset in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST (SERDES_DATASET_TEST)
{
    cout << "\n=== Begin SERDES_DATASET_TEST ===\n\n";
    bool lPrintSerdesDataset = true;

    // Get SERDES waveform manager instance (must not be NULL)
    UTL_WAVEFORM_MANAGER* serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    CHECK (serdesWMPtr != NULL);

    cout << "Creating a DatasetStruct" << endl;
    // Create DatasetStruct
    DatasetStruct datasetConfigDefault;
    DatasetStruct datasetConfigCOMPARE ("Compare");
    DatasetStruct datasetConfigDRAM    ("Acquire", "DRAM");
    DatasetStruct datasetConfigPRBS    ("Drive", "DRAM", "PRBS23");
    DatasetStruct datasetConfigINSTR   ("Mask", "SRAM", "TOGGLE", "RPT 16, COUNT 1024");

    cout << "Creating serdes dataset for testing" << endl;
    // Create serdes dataset
    UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
    UnsignedM2D SymbolDataM2D (g_testPins.GetNumPins(), Toggle_10_1k.GetSize());        // 1K deep
    StringS1D SymbolInstructionS1D (g_testPins.GetNumPins(), "");  // Empty
    UTL_SERDES_DATASET_M2D* mySerdesDataset = new UTL_SERDES_DATASET_M2D ("myDataset1", g_testPins, datasetConfigDefault, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesDataset != NULL);
//    CHECK (mySerdesSendWaveform -> GetNumSymbols () == 1024);
//    cout << "Checking Add, Remove method of WaveformManager" << endl;
    CHECK (serdesWMPtr -> Contains (mySerdesDataset) == false);
    serdesWMPtr -> Add (mySerdesDataset);
    CHECK (serdesWMPtr -> Contains (mySerdesDataset) == true);
    CHECK (serdesWMPtr -> FindWaveform ("myDataset1") == mySerdesDataset);
    CHECK (serdesWMPtr -> GetWaveformCount () == 1);
    serdesWMPtr -> Remove (mySerdesDataset);
    CHECK (serdesWMPtr -> Contains (mySerdesDataset) == false);
    if (lPrintSerdesDataset == true) {
        cout << mySerdesDataset -> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesDataset -> ValidateDatasetStructSettings () == true);

    UTL_SERDES_DATASET_M2D* mySerdesDataset2= new UTL_SERDES_DATASET_M2D ("myDataset2", g_testPins, datasetConfigCOMPARE, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesDataset2 != NULL);
    if (lPrintSerdesDataset == true) {
        cout << mySerdesDataset2-> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesDataset2 -> ValidateDatasetStructSettings () == true);

    UTL_SERDES_DATASET_M2D* mySerdesDataset3= new UTL_SERDES_DATASET_M2D ("myDataset3", g_testPins, datasetConfigDRAM, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesDataset3 != NULL);
    if (lPrintSerdesDataset == true) {
        cout << mySerdesDataset3-> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesDataset3 -> ValidateDatasetStructSettings () == true);

    UTL_SERDES_DATASET_M2D* mySerdesDataset4= new UTL_SERDES_DATASET_M2D ("myDataset4", g_testPins, datasetConfigPRBS, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesDataset4 != NULL);
    if (lPrintSerdesDataset == true) {
        cout << mySerdesDataset4-> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesDataset4 -> ValidateDatasetStructSettings () == true);

    UTL_SERDES_DATASET_M2D* mySerdesDataset5= new UTL_SERDES_DATASET_M2D ("myDataset5", g_testPins, datasetConfigINSTR, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesDataset5 != NULL);
    if (lPrintSerdesDataset == true) {
        cout << mySerdesDataset5-> GetText () << endl;
    } // if (lPrintSerdesWaveform == true)
    CHECK (mySerdesDataset5 -> ValidateDatasetStructSettings () == true);

    delete mySerdesDataset;
    delete mySerdesDataset2;
    delete mySerdesDataset3;
    delete mySerdesDataset4;
    delete mySerdesDataset5;

    cout << "\n=== End of SERDES_DATASET_TEST ===\n\n";
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the creation of serdes waveform in the waveform manager
//----------------------------------------------------------------------------------------------------------------------------------------------------
TEST (SERDES_SEQUENCE_DATASET_TEST)
{
    cout << "\n=== Begin SERDES_SEQUENCE_DATASET_TEST ===\n\n";
    bool lPrintSerdesSequence = true;

    UTL_WAVEFORM_MANAGER* serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    CHECK (serdesWMPtr != NULL);

    cout << "Creating a DatasetStruct" << endl;
    // Create DatasetStruct
    DatasetStruct datasetConfigSend1 ("Drive", "DRAM", "", "RPT 52");
    DatasetStruct datasetConfigSend2 ("Drive", "", "PRBS15", "INIT 0x0010");
    DatasetStruct datasetConfigSend3 ("Drive", "DRAM", "", "RPT 10");
    DatasetStruct datasetConfigSend4 ("Drive", "DRAM", "", "RPT INF");
    DatasetStruct datasetConfigCapture1    ("Acquire", "DRAM", "", "TRACK ON, RPT INF");
    DatasetStruct datasetConfigCapture2    ("Acquire", "DRAM", "", "TRACK ON, SYNC ON");
    DatasetStruct datasetConfigCapture3    ("Acquire", "DRAM", "", "TRACK ON");
    DatasetStruct datasetConfigCapture4    ("Acquire", "DRAM", "", "TRACK ON, CMODE ACQ");

    UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
    UnsignedM2D SymbolDataM2D (g_testPins.GetNumPins(), Toggle_10_1k.GetSize());        // 1K deep
    StringS1D SymbolInstructionS1D (g_testPins.GetNumPins(), "");  // Empty

    cout << "Creating number of serdes send / capture datasets for testing" << endl;
    // Create serdes send dataset 1
    UTL_SERDES_DATASET_M2D* mySerdesSendDataset1 = new UTL_SERDES_DATASET_M2D ("myTxWave1", g_testPins, datasetConfigSend1, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesSendDataset1 != NULL);
    // Create serdes send dataset 2
    UTL_SERDES_DATASET_M2D* mySerdesSendDataset2 = new UTL_SERDES_DATASET_M2D ("myTxWave2", g_testPins, datasetConfigSend2, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesSendDataset2 != NULL);
    // Create serdes send dataset 3
    UTL_SERDES_DATASET_M2D* mySerdesSendDataset3 = new UTL_SERDES_DATASET_M2D ("myTxWave3", g_testPins, datasetConfigSend3, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesSendDataset3 != NULL);
    // Create serdes send dataset 4
    UTL_SERDES_DATASET_M2D* mySerdesSendDataset4 = new UTL_SERDES_DATASET_M2D ("myTxWave4", g_testPins, datasetConfigSend4, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesSendDataset4 != NULL);
    // Create serdes capture dataset 1
    UTL_SERDES_DATASET_M2D* mySerdesCaptureDataset1 = new UTL_SERDES_DATASET_M2D ("myRxWave1_Toggle", g_testPins, datasetConfigCapture1, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesCaptureDataset1 != NULL);
    // Create serdes capture dataset 2
    UTL_SERDES_DATASET_M2D* mySerdesCaptureDataset2 = new UTL_SERDES_DATASET_M2D ("myRxWave2_Sync", g_testPins, datasetConfigCapture2, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesCaptureDataset2 != NULL);
    // Create serdes capture dataset 3
    UTL_SERDES_DATASET_M2D* mySerdesCaptureDataset3 = new UTL_SERDES_DATASET_M2D ("myRxWave3_Match", g_testPins, datasetConfigCapture3, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesCaptureDataset3 != NULL);
    // Create serdes capture dataset 4
    UTL_SERDES_DATASET_M2D* mySerdesCaptureDataset4 = new UTL_SERDES_DATASET_M2D ("myRxWave4_Acquire", g_testPins, datasetConfigCapture4, SymbolDataM2D, SymbolInstructionS1D);
    CHECK (mySerdesCaptureDataset4 != NULL);

    cout << "Creating serdes send sequence for testing" << endl;
    // Create serdes send sequence: mySerdesSendSequence1Ptr
    UTL_SERDES_SEQUENCE* mySerdesSendSequence1Ptr = new UTL_SERDES_SEQUENCE ("myTxSeq1", g_testPins, SERDES_DISPARITY_NONE, 10);
    CHECK (mySerdesSendSequence1Ptr != NULL);
    if (lPrintSerdesSequence == true) {
        // Print before adding wavelets to the sequence
       cout << mySerdesSendSequence1Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)
    CHECK (mySerdesSendSequence1Ptr -> GetDisparity () == SERDES_DISPARITY_NONE);
    CHECK (mySerdesSendSequence1Ptr -> GetSymbolLength () == 10);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == false);
    cout << "Adding sequence to the waveform manager for testing" << endl;
    // Add the sequence to the WaveformManager
    serdesWMPtr -> Add (mySerdesSendSequence1Ptr);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == true);

    cout << "Creating serdes send dataset wavelets for testing" << endl;
    // Create dataset wavelets for mySerdesSendSequence1Ptr
    UTL_SERDES_DATASET_WAVELET* Seq1Wavelet1Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendDataset1);
    CHECK (Seq1Wavelet1Ptr != NULL);
    bool Seq1Wavelet1ValidInstr = Seq1Wavelet1Ptr -> ValidateAndProcessWavelet ();
    CHECK (Seq1Wavelet1ValidInstr == true);
    UTL_SERDES_DATASET_WAVELET* Seq1Wavelet2Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendDataset2);
    CHECK (Seq1Wavelet2Ptr != NULL);
    bool Seq1Wavelet2ValidInstr = Seq1Wavelet2Ptr -> ValidateAndProcessWavelet ();
    CHECK (Seq1Wavelet2ValidInstr == true);
    UTL_SERDES_DATASET_WAVELET* Seq1Wavelet3Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendDataset3);
    CHECK (Seq1Wavelet3Ptr != NULL);
    bool Seq1Wavelet3ValidInstr = Seq1Wavelet3Ptr -> ValidateAndProcessWavelet ();
    CHECK (Seq1Wavelet3ValidInstr == true);
    // Add wavelets to mySerdesSendSequence1Ptr
    CHECK (mySerdesSendSequence1Ptr -> Contains (Seq1Wavelet1Ptr) == false);
    CHECK (serdesWMPtr -> IsWavelet (mySerdesSendDataset1) == false);
    cout << "Adding serdes wavelet to the serdes sequence for testing" << endl;
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet1Ptr);
    CHECK (mySerdesSendSequence1Ptr -> Contains (Seq1Wavelet1Ptr) == true);
    CHECK (serdesWMPtr -> IsWavelet (mySerdesSendDataset1) == true);
    cout << "Removing sequence from the waveform manager" << endl;
    // Remove the sequence from the WaveformManager
    serdesWMPtr -> Remove (mySerdesSendSequence1Ptr);
    CHECK (serdesWMPtr -> Contains (mySerdesSendSequence1Ptr) == false);

    cout << "Adding more serdes dataset wavelets to the serdes sequence for testing" << endl;
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet2Ptr);
    mySerdesSendSequence1Ptr -> Add (Seq1Wavelet3Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWaveletCount () == 3);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (0) == Seq1Wavelet1Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (1) == Seq1Wavelet2Ptr);
    CHECK (mySerdesSendSequence1Ptr -> GetWavelet (2) == Seq1Wavelet3Ptr);
    CHECK (mySerdesSendSequence1Ptr -> Find (mySerdesSendDataset1) == Seq1Wavelet1Ptr); // returns the first wavelet with the dataset
    if (lPrintSerdesSequence == true) {
        // Print after adding wavelets to the sequence
        cout << mySerdesSendSequence1Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

    cout << "Creating another serdes send sequence for testing" << endl;
    // Create serdes send sequence: mySerdesSendSequence2Ptr
    UTL_SERDES_SEQUENCE* mySerdesSendSequence2Ptr = new UTL_SERDES_SEQUENCE ("myTxSeq2", g_testPins, SERDES_DISPARITY_8B10B, 10);
    CHECK (mySerdesSendSequence2Ptr != NULL);
    CHECK (mySerdesSendSequence2Ptr -> GetDisparity () == SERDES_DISPARITY_8B10B);
    CHECK (mySerdesSendSequence2Ptr -> GetSymbolLength () == 10);
    // Create wavelets for mySerdesSendSequence2Ptr
    UTL_SERDES_DATASET_WAVELET* Seq2Wavelet1Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesSendSequence1Ptr, mySerdesSendDataset4);
    CHECK (Seq2Wavelet1Ptr != NULL);
    bool Seq2Wavelet1ValidInstr = Seq2Wavelet1Ptr -> ValidateAndProcessWavelet ();
    CHECK (Seq2Wavelet1ValidInstr == true);
    cout << "Adding serdes dataset wavelet to the serdes sequence for testing" << endl;
    // Add wavelets to mySerdesSendSequence2Ptr
    CHECK (mySerdesSendSequence2Ptr -> GetWaveletCount () == 0);
    mySerdesSendSequence2Ptr -> Add (Seq2Wavelet1Ptr);
    CHECK (mySerdesSendSequence2Ptr -> GetWaveletCount () == 1);
    CHECK (mySerdesSendSequence2Ptr -> Find (mySerdesSendDataset4) == Seq2Wavelet1Ptr);
    if (lPrintSerdesSequence == true) {
        // Print after adding wavelets to the sequence
        cout << mySerdesSendSequence2Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

    cout << "Creating serdes capture sequence for testing" << endl;
    // Create serdes capture sequence: mySerdesCaptureSequence3Ptr
    UTL_SERDES_SEQUENCE* mySerdesCaptureSequence3Ptr = new UTL_SERDES_SEQUENCE ("myRxSeq3", g_testPins, SERDES_DISPARITY_NONE, 10);
    CHECK (mySerdesCaptureSequence3Ptr != NULL);
    CHECK (mySerdesCaptureSequence3Ptr -> GetDisparity () == SERDES_DISPARITY_NONE);
    CHECK (mySerdesCaptureSequence3Ptr -> GetSymbolLength () == 10);
    // Create wavelets for mySerdesCaptureSequence3Ptr
    UTL_SERDES_DATASET_WAVELET* Seq3Wavelet1Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureDataset1);
    CHECK (Seq3Wavelet1Ptr != NULL);
    UTL_SERDES_DATASET_WAVELET* Seq3Wavelet2Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureDataset2);
    CHECK (Seq3Wavelet2Ptr != NULL);
    UTL_SERDES_DATASET_WAVELET* Seq3Wavelet3Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureDataset3);
    CHECK (Seq3Wavelet3Ptr != NULL);
    UTL_SERDES_DATASET_WAVELET* Seq3Wavelet4Ptr = new UTL_SERDES_DATASET_WAVELET (mySerdesCaptureSequence3Ptr, mySerdesCaptureDataset4);
    CHECK (Seq3Wavelet4Ptr != NULL);
    cout << "Adding serdes dataset wavelet to the serdes sequence for testing" << endl;
    // Add wavelets to mySerdesCaptureSequence3Ptr
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet1Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet2Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet3Ptr);
    mySerdesCaptureSequence3Ptr -> Add (Seq3Wavelet4Ptr);
    CHECK (mySerdesCaptureSequence3Ptr -> GetWaveletCount () == 4);
    if (lPrintSerdesSequence == true) {
        // Print after adding wavelets to the sequence
        cout << mySerdesCaptureSequence3Ptr -> GetText () << endl;
    } // if (lPrintSerdesSequence == true)

    cout << "Deleting serdes sequences" << endl;
    // Deleting the sequence deletes all the wavelets
    delete mySerdesCaptureSequence3Ptr;
    delete mySerdesSendSequence2Ptr;
    delete mySerdesSendSequence1Ptr;

    cout << "Deleting serdes datasets" << endl;
    delete mySerdesCaptureDataset4;
    delete mySerdesCaptureDataset3;
    delete mySerdesCaptureDataset2;
    delete mySerdesCaptureDataset1;
    delete mySerdesSendDataset4;
    delete mySerdesSendDataset3;
    delete mySerdesSendDataset2;
    delete mySerdesSendDataset1;

    cout << "\n=== End of SERDES_SEQUENCE_DATASET_TEST ===\n\n";
}


//----------------------------------------------------------------------------------------------------------------------------------------------------
// MACRO that defines the "main" entry point for unit test
//----------------------------------------------------------------------------------------------------------------------------------------------------
//	SIMPLE_RUN_ALL_WITH_SETUP(PreSetup);
SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSitesAndPins);
