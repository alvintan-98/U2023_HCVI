// test_pm.cpp : Defines the entry point for the console application.
//

#if (defined(WIN32) || defined(_WINDOWS))
#include <windows.h>
#endif

#include <production_manager.h>

#include <iostream>


// Inherit this class instead or directly accessing production_manager_interface
// as this is the class that will have the virtual functions for LotStart/End etc.
//
class program_control : public production_manager_interface {
	// This class contains local information for the user, it can be edited at will
private:
	// It is considered good practice to make members private and access them
	// through functions, this allows easy functionallity upgrades without
	// having to change the whole test program at every instance of the member variable.

	bool m_unloadProgramOnExit;
	unsigned long m_lotSize; // 0 disables function, > 0 sets lot size
	long m_directed_x;
	long m_directed_y;
	long m_directedCount;
public:
	program_control() { m_unloadProgramOnExit = false; m_lotSize = 0; 	m_directed_x = 1; m_directed_y = 1;}
	~program_control() {
		// We do not have to unload the program, we could just exit (No further control)
		// so another process can attach and run the program.
		if (unloadProgramOnExit()) unloadProgram();
	}

	inline const bool unloadProgramOnExit(void) const { return m_unloadProgramOnExit; }
	inline bool unloadProgramOnExit(bool b)  { m_unloadProgramOnExit = b; return m_unloadProgramOnExit; }
	inline unsigned long setLotSize(unsigned long lSize = 0) { m_lotSize = lSize; return m_lotSize; }

	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);

	virtual bool modifySitesReady(const std::vector<sitesReady> &siteReadyList);
	virtual bool deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);

	virtual bool onRobotCondition(ROBOT_SEQUENCE_CONDITION condition);


};

bool program_control::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (loadStatus && mappingEquipment) autoUnloadWafer(false); // so onRobotCondition() will be called for endMap.

	std::cout << "Equipment Change : " << equipmentID << " : " << (loadStatus ? "loaded" : "unloaded");
	std::cout << (mappingEquipment ? " : Mapping Equipment : " : " : ");
	std::cout << "Time : ";
	showTime(std::cout, startTime);
	// We are not looking at run time at the moment, it holds the time since the last equipment status change.
	std::cout << std::endl;
	return true;
}

bool program_control::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	std::cout << "Start Lot : " << lotID << " : ";
	showTime(std::cout, startTime);
	std::cout << std::endl;

	// Ok, so we showed some simple information above. If we wanted to change the lot ID, this is
	// the last place we can do so by modifying the parameter lotID

	// Lets start a datalog

	std::string binDlogFname("binSummary_");
	std::string timeStr;
	showTime(timeStr, startTime, "%Y%m%d_%H%M%S_", "ms_", "us");

	long testProgramSites = 0;
	long robotSites = 0;
	getSiteInfo(testProgramSites, robotSites);

	std::cout << "The test program reports " << testProgramSites << " site(s)" << std::endl;
	std::cout << "The Robot supports " << robotSites << " site(s)" << std::endl;

	// If we wanted to just add uSeconds at the end without any string, we would use the following
	// showTime(timeStr, startTime, "%Y%m%d_%H%M%S_", "", "%");

	binDlogFname += timeStr; // Add the time to the filename.

	// "Binning Lot Summary" destination uses the "Summary Switch Table"
	// The following calls show how you can access the switch table either
	// through the destination or directly to the switch table.
	//

	std::string param("");

	getDatalogSwitchEntry("Binning Lot Summary", "FlowResult", param);

	std::cout << "Before : " << param << std::endl;

	setDatalogSwitchEntry("Binning Lot Summary", "FlowResult", "DEVICE");

	getDatalogSwitchEntry("Binning Lot Summary", "FlowResult", param);

	std::cout << "After : " << param << std::endl;


	getSwitchTableEntry("Summary Switch Table", "FlowResult", param);
	std::cout << "Show through switch table : " << param << std::endl;

	setSwitchTableEntry("Summary Switch Table", "FlowResult", "OFF");
	getSwitchTableEntry("Summary Switch Table", "FlowResult", param);
	std::cout << "Show through switch table After: " << param << std::endl;

	start_datalog("Binning Lot Summary", binDlogFname);
	return true;
}

bool program_control::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	std::cout << "Start SubLot : " << subLotID << " : ";
	showTime(std::cout, startTime);
	std::cout << std::endl;
	return true;
}

bool program_control::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	std::cout << "Start Map : " << mapID << " (" << mapNumber << ") : ";
	showTime(std::cout, startTime);
	std::cout << std::endl;
	m_directedCount = 0;
	m_directed_x = 1;
	m_directed_y = 1;

	return true;
}

bool program_control::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	std::cout << "End Map : " << mapID << " (" << mapNumber << ") : ";
	showTime(std::cout, endTime); std::cout << std::endl;
	std::cout << "\tRan For : "; 
	showRuntime(std::cout, runTime); 
	std::cout << std::endl;

	return true;
}

bool program_control::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	std::cout << "End SubLot : " << subLotID << " : ";
	showTime(std::cout, endTime); std::cout << std::endl;
	std::cout << "\tRan For : "; 
	showRuntime(std::cout, runTime); 
	std::cout << std::endl;

	return true;
}

bool program_control::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	std::cout << "End Lot : " << lotID << " : ";
	showTime(std::cout, endTime); std::cout << std::endl;
	std::cout << "\tRan For : "; 
	showRuntime(std::cout, runTime); 
	std::cout << std::endl;

	stop_datalog("Binning Lot Summary");
	endAutoTest(true); // Lets tell it to stop testing on end lot, JUST AN EXAMPLE!

	return true;
}

bool program_control::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	return true;
}

bool program_control::modifySitesReady(const std::vector<sitesReady> &siteReadyList)
{
#if 0
	// The following for loop shows how to disable a site from being tested
	unsigned idx = 0;
	for (idx = 0; idx < siteReadyList.size(); idx++) {
		std::cout << "Site: " << siteReadyList[idx].site() << "   ";
		std::cout << "X: " << siteReadyList[idx].x() << "   ";
		std::cout << "Y: " << siteReadyList[idx].y() << "   ";
		std::cout << "Z: " << siteReadyList[idx].z() << "   ";
		// siteReadyList[idx].disableDut();
		std::cout << "Test: " << (siteReadyList[idx].testDut() ? "True" : "False");
		std::cout << std::endl;
	}
#endif

	return true;
}

bool program_control::deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{ // This function should return as fast as possible as it is in the critical path, 
  // copy values & thread out if longer response time is needed.
#if 0
	std::cout << "Site : " << site << "   | Device Number: " << deviceNumber;
	if (isMap) {
		std::cout << " | X: " << x;
		std::cout << " | Y: " << y;
		std::cout << " | Z: " << z;
	}

	std::cout << std::endl;
#endif

	return true;
}

bool program_control::deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{ // This function should return as fast as possible as it is in the critical path, 
  // copy values & thread out if longer response time is needed.
#if 0
	std::cout << "End Test Site: " << siteInfo.site() << "   | Device Number: " << siteInfo.deviceNumber();
	if (isMap) {
		std::cout << " | X: " << siteInfo.x();
		std::cout << " | Y: " << siteInfo.y();
		std::cout << " | Z: " << siteInfo.z();
	}
	std::cout << " | Test: " << (siteInfo.testDut() ? "True" : "False");
	std::cout << " | Retest: " << (siteInfo.isRetest() ? "True" : "False");
	std::cout << std::endl;

	std::cout << "    Soft Bin " << softBin << " (" << softBinID << ")" << std::endl;
	std::cout << "    Hard Bin " << hardBin << " (" << hardBinID << ")" << std::endl;
#endif
	return true;
}

bool program_control::onRobotCondition(ROBOT_SEQUENCE_CONDITION condition)
{
	static bool mapPass1 = true; // This is used to switch between end_map condition items in simulator.

	if (condition == END_MAP_CONDITION) {
		if (mapPass1) {
			// Tell the system that we want to take control of the indexing.
			autoIndexDUT(false); // This function will be called at the end of each parallel test now
			mapPass1 = false;

			// Very simple loopback communcations using the loopback driver.

// doing write/read
			robotInvoke("GPIB Link:Meter:write", std::string("Hello World"));
			robotInvoke("GPIB Link:Meter:Read");

			std::cout << "Read Meter: " << robotGet("GPIB Link:Meter:Read") << std::endl;

// doing query, look to the get() to see how the result is read back.
			robotInvoke("GPIB Link:Scope:Query", std::string("Hello World 2"));

			std::cout << "Read Scope: " << robotGet("GPIB Link:Scope:Query") << std::endl;


			return false; // Map is not unloaded.
		}
		else {
			mapPass1 = false;
			autoIndexDUT(true); // So next map tests normally until end of map. This function will not get called for end of dut anymore
			return true; // normal condition, or map is unloaded.
		}
	}
	else if (condition == INDEX_DEVICE_CONDITION) {
		indexTo(m_directed_x, m_directed_y /* , site */); // if we specify site, x/y will be translated back to site 0 for correct operation with robots.
		m_directed_x += m_directed_x;
		m_directed_y += m_directed_y;
		m_directedCount++;
		if (m_directedCount == 5) setNextCondition(END_MAP_CONDITION); // We can also set to END_LOT_CONDITION, however END_DEVICE_CONDITION is not supported yet.
		return false; // Tell it we have done the indexing, so do not do the normal index.
	}


	return true; // We did not handle whatever came our way, so let the system handle it.
}

int main(int argc, char* argv[])
{
	program_control pCtrl;
	unsigned int i;
	

	// Tell the system we want the IO window when available.

	pCtrl.testProgram_IO_Window(true);

	// Lets set the datalog directory to a common location.

	pCtrl.baseDatalogPath("c:\\DATA\\LogFiles");

//	pCtrl.classPath("S:\\builds\\XTOS_2.1.1\\java");
//	pCtrl.addClassPath("S:\\builds\\XTOS_2.1.1\\native-java");

	// Some setting we could use if the default (login info) was not what we wanted
	// pCtrl.userName("agilliga");
	// pCtrl.tester("localhost");  // Do not try connecting to a remote system, not supported yet

	// Lets look at what the class has already decided are values

	std::cout << "User Name     : " << pCtrl.userName() << std::endl;
	std::cout << "Tester        : " << pCtrl.tester() << std::endl;
	std::cout << "Domain        : " << pCtrl.domain() << std::endl;
	std::cout << "Port          : " << pCtrl.port() << std::endl;
	for (i = 0; i < pCtrl.programPaths().size(); i++) 
		std::cout << "Program Path[" << i << "] : " << pCtrl.programPaths()[i] << std::endl;
	for (i = 0; i < pCtrl.programClassPaths().size(); i++) 
		std::cout << "Class Path[" << i << "]   : " << pCtrl.programClassPaths()[i] << std::endl;
	for (i = 0; i < pCtrl.patternPaths().size(); i++) 
		std::cout << "PatternPath[" << i << "] : " << pCtrl.patternPaths()[i] << std::endl;
	std::cout << "XTOS Path     : " << pCtrl.sapphireBasePath() << std::endl;
	std::cout << "Program State : " << pCtrl.programState() << std::endl;
	std::cout << "Recipe        : " << pCtrl.recipeFile() << std::endl;
	std::cout << "Datalog to    : " << pCtrl.baseDatalogPath() << std::endl;

	// If orion is running in default mode, then we should be able to connect to
	// it already and it will fill in some of the extra info.

	// Lets set the base path, so if Orion is not loaded, we start it with the
	// connect() function.
	// We dont need to set the sapphire Base Path if it is already in the default
	// system path, which really should be the case.
//	pCtrl.sapphireBasePath("S:\\builds\\XTOS_2.1.1");

	if (pCtrl.connect(true)) {
		std::cout << "Orion: User Name : " << pCtrl.userName() << std::endl;
		std::cout << "Orion: Tester    : " << pCtrl.tester() << std::endl;
		std::cout << "Orion: Domain    : " << pCtrl.domain() << std::endl;
		std::cout << "Orion: Port      : " << pCtrl.port() << std::endl;
	    std::cout << "Program State    : " << pCtrl.programState() << std::endl;
		std::cout << "Orion: Status    : " << pCtrl.status() << std::endl;

	for (i = 0; i < pCtrl.programPaths().size(); i++) 
		std::cout << "Orion: Program Path[" << i << "] : " << pCtrl.programPaths()[i] << std::endl;
	for (i = 0; i < pCtrl.programClassPaths().size(); i++) 
		std::cout << "Orion: Class Path[" << i << "]   : " << pCtrl.programClassPaths()[i] << std::endl;
	for (i = 0; i < pCtrl.patternPaths().size(); i++) 
		std::cout << "Orion: PatternPath[" << i << "] : " << pCtrl.patternPaths()[i] << std::endl;
	}
	else {
		std::cout << "Could not connect to Orion, exiting" << std::endl;
		return 0;
	}


	// We have connected, lets see if there is a program loaded,
	// if not, we will load our example, otherwise just use the one we have attached to
	if (!pCtrl.programLoaded()) {
		// We are currently not scanning the recipe file to give a list of options,
		// this will be added later, however, we can load the program directly.
	    pCtrl.programPath("C:\\cred_apps\\Examples\\Sapphire\\curi\\2.1.1\\SimpleQuadSite");
#if 0
#if _DEBUG
		pCtrl.programPath("C:\\DATA\\tp_for_andrew");
#else
	    pCtrl.programPath("\\\\hiarch01\\apps_team\\tp_for_andrew");
#endif
		// pCtrl.classPath("\\\\hiarch01\\apps_team\\java");
		// pCtrl.addClassPath("D:\\Program Files\\Credence\\XTOS\\2.1.1\\java");
		// pCtrl.addClassPath("D:\\Program Files\\Credence\\XTOS\\2.1.1\\native-java");
		pCtrl.patternPath("\\\\hiarch01\\apps_team\\vec_dir_ADV_scan");
		pCtrl.addPatternPath("\\\\hiarch01\\apps_team\\vec_dir_cyclesweeping");
		pCtrl.addPatternPath("\\\\hiarch01\\apps_team\\vec_dir_efuse");
		pCtrl.addPatternPath("\\\\hiarch01\\apps_team\\vec_dir_main");
		pCtrl.addPatternPath("\\\\hiarch01\\apps_team\\vec_dir_pinsweeping");
//		pCtrl.setProgramEnvironmentSwitch("NPT_CONVERT_DEBUG_TIMEOUT", "2");
//		pCtrl.setProgramEnvironmentSwitch("XTOS_ENABLEPMMLARGERMEM", "1");
#endif
		// False: This will only load the xml's, we will still need to do the
		// install and init flows with the runToReadyState() function,
		pCtrl.loadProgram();

	}

	if (!pCtrl.programLoaded()) {
		std::cout << "Could not load test program, exiting" << std::endl;
		return 0;
	}


	// We have now attached to a loaded program hopefully, so lets get it to the
	// begin state.
	bool ok = pCtrl.runToReadyState();

	std::vector<production_manager_interface::sampleData> mySamples;
	
	mySamples.push_back(production_manager_interface::sampleData(5, 100, 5));
	mySamples.push_back(production_manager_interface::sampleData(3, 30, 2));
	mySamples.push_back(production_manager_interface::sampleData(110, 500, 10));

	pCtrl.setDatalogSampling(mySamples);
	pCtrl.getDatalogSampling(mySamples);

	unsigned int idx;
	for (idx = 0; idx < mySamples.size(); idx++) {
		std::cout << "Sample: " << idx;
		std::cout << " Start: " << mySamples[idx].start();
		std::cout << " Stop: " << mySamples[idx].stop();
		std::cout << " Interval: " << mySamples[idx].interval();
		std::cout << std::endl;
	}

	std::vector<std::string> myTestList;
	if (pCtrl.getTestList(myTestList)) {
		for (idx = 0; idx < myTestList.size(); idx++) {
			std::cout << "Test: " << idx << " : ";
			std::cout << myTestList[idx] << std::endl;
		}
	}
	std::vector<std::string> myDlogDestList;
	if (pCtrl.getDatalogDestinationList(myDlogDestList)) {
		for (idx = 0; idx < myDlogDestList.size(); idx++) {
			std::cout << "Datalog Destination: " << idx << " : ";
			std::cout << myDlogDestList[idx] << std::endl;
		}
	}

	// Before running, lets set up some variables, these could be done in the
	// callbacks aswell, just showing mulitple ways.
#if 1
    if (ok) ok = pCtrl.setLotParam("LotId", "AndrewLot1");
    if (ok) ok = pCtrl.setLotParam("JobName", "TheBigJob");
    if (ok) ok = pCtrl.setLotParam("Operator", "Gilligan");
    if (ok) ok = pCtrl.setWaferParam("WaferId", "WaferSetTo1");

	if (ok) {
		std::string tValue = "";
		if (pCtrl.getLotParam("LotId", tValue))       std::cout << "LotID       : " << tValue << std::endl;
		if (pCtrl.getLotParam("JobName", tValue))     std::cout << "JobName     : " << tValue << std::endl;
		if (pCtrl.getLotParam("Operator", tValue))    std::cout << "Operator    : " << tValue << std::endl;
		if (pCtrl.getWaferParam("WaferId", tValue))   std::cout << "WaferId     : " << tValue << std::endl;

		// We can get info from blocks we did not set also, as long as they are in
		// the test block in the program
		if (pCtrl.getLotParam("SublotId", tValue))    std::cout << "SubLotId    : " << tValue << std::endl;
		if (pCtrl.getLotParam("Supervisor", tValue))  std::cout << "Supervisor  : " << tValue << std::endl;

		if (pCtrl.getLotParam("HandlerType", tValue)) std::cout << "HandlerType : " << tValue << std::endl;
	}
#endif

	std::vector<std::string> equipmentList;
	
	if (pCtrl.getCuriEquipmentList(equipmentList)) {
		std::cout << "Have the following equipment to select from:" << std::endl;

		for(i = 0; i < equipmentList.size(); i++) {
			std::cout << "    " << equipmentList[i] << std::endl;
		}
	}

	std::string curEquip("");
	if (pCtrl.currentCuriEquipment(curEquip)) {
		std::cout << std::endl << "Current equipment set to: " << curEquip << std::endl;
	}

	long testProgramSites = 0;
	long robotSites = 0;
	pCtrl.getSiteInfo(testProgramSites, robotSites);

	std::cout << "The test program reports " << testProgramSites << " site(s)" << std::endl;
	std::cout << "The Robot supports " << robotSites << " site(s)" << std::endl;

	ok = pCtrl.autoTest();

	ok = pCtrl.unloadProgram();

#if 1

	if (ok) { // Switching equipment and program
		// we could set it here either directly or through a std::string
		pCtrl.setCuriEquipment("Simulator");
		// This time we load the program directly from the fuction, instead
		// of using the programPath() functions.
		ok = pCtrl.loadProgram("C:\\cred_apps\\Examples\\Sapphire\\curi\\2.1.1\\SimpleDualSite");
		if (ok) {
			pCtrl.setLotSize(100); // This is a local function in our instance of the class
								   // We use this to stop testing after 100 devices on Simulator
			// This time we let it background the test loop so we can pause and resume
			// from this flow. Later it will be shown how to pause and resume from the
			// callbacks
			ok = pCtrl.autoTest(true);
			Sleep(5 *1000); // 5 seconds
			ok = pCtrl.pause();
			Sleep(5 *1000); // 5 seconds
			ok = pCtrl.resume();
			Sleep(5 *1000); // 5 seconds
			ok = pCtrl.pause();

			pCtrl.endLot();
			
			pCtrl.unloadProgramOnExit(true);
		}
	}
#endif
	return 0;
}

