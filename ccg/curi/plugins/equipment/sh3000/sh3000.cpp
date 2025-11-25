// Copyright (c) 2008, Credence Systems Corporation, Integration Software Group
//
//  sh3000.cpp : H3000 with Rate Table Protocol for CURI interface


#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>

#define H3000_SITES_SUPPORTED 4
// These two are not really used yet, but added for future feature sets.
#define PART_TEST 1
#define PART_RETEST 2



class theHandler : public curi::plugins::equipment {
private:
	bool m_useHardBin;
	long m_waferCount;
	bool m_presenceCheck;

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev);

	bool InitEquipment(void);
	bool ShutdownEquipment(void);
	bool StartAutoTest(void);
	bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
	bool BinOut(const binInfoArray& binMap);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
	theHandler *handler = new theHandler(ctrl, "SH3000", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
	if (NULL == thisRobot) return false;
	delete (theHandler *) thisRobot;
	return true;
}



#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
theHandler::theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : equipment(ctrl)
{
	driverID(name);
	driverRevision(rev);
	m_useHardBin = true;
	m_waferCount = 0;
	m_presenceCheck = false;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
	long l_sites = H3000_SITES_SUPPORTED;

	// This reads the config file, it is better to query the Prober
	// More or less that 4 sites as specified in the define above can be supported by this driver.
	ctrl().getL("Sites Supported", l_sites); // l_sites will only be updated if set in the config file.

	ctrl().sitesSupported(l_sites);




	std::string strBuf("");
	if (ctrl().getS("BIN_TYPE", strBuf)) {
		if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_useHardBin = false;
	}

	ctrl().addVariable("PRESENCE", "FALSE");

	return true;
}

bool theHandler::ShutdownEquipment(void)
{
	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
	ctrl().setS("PRESENCE", "FALSE");

	// Do a set of queries to get the RTA table operational.
	std::string reply;
	for (int idx = 0; idx < 10; idx++) {
		if (!ctrl().curiQuery("QUERY", reply)) return false; // comms error.
		_SLEEP_MSEC_(100);
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

	std::string reply;
	bool ok = false;

	m_presenceCheck = false;

	std::string sendData("");

	if (ctrl().curiQuery("QUERY", reply)) {
		int test_or_retest = PART_TEST;
		if (_STRNICMP_("NO ACTION", reply.c_str()) == 0) return false;

		else if (_STRNICMP_("PRJID", reply.c_str()) == 0) {
			if (ctrl().getS("LotID", sendData))	ctrl().curiQuery(sendData, reply);
//	if (_STRNICMP_("ACK", reply.c_str()) == 0) // Not doing anything with the reply yet.
		}

		else if (_STRNICMP_("SN", reply.c_str()) == 0) {
			sendData = "SNOK"; // Really dont care at this point in time.
			if (ctrl().getS("LotID", sendData))	ctrl().curiQuery(sendData, reply);
//	if (_STRNICMP_("ACK", reply.c_str()) == 0) // Not doing anything with the reply yet.
		}

		else if (_STRNICMP_("PRJID", reply.c_str()) == 0) {
			if (ctrl().getS("LotID", reply)) ctrl().curiWrite(reply);
		}


		else if (_STRNICMP_("TEST", reply.c_str()) == 0) {
			ok = true;
		}
		else if (_STRNICMP_("RETEST", reply.c_str()) == 0) {
			ok = true; test_or_retest = PART_RETEST;
		}
		else if (_STRNICMP_("PRESENCE", reply.c_str()) == 0) {
			ok = true; m_presenceCheck = true;
		}

		ctrl().setS("PRESENCE", (m_presenceCheck ? "TRUE" : "FALSE"));

		if (ok) {
			std::istringstream l_is(reply);
			std::string tmp;
			l_is >> tmp; // Remove "TEST/RETEST"
			ok = false;	// Turn back on when we have a valid site.
			long nSite = 0;
			while (!l_is.eof()) {
				std::getline(l_is, tmp, ',');
				int val = 0;
				if (sscanf(tmp.c_str(), "%d", &val) == 1) {
					if (val) {
						evt = START_DEVICE;
						activeDuts[nSite] = test_or_retest;
						ok = true;
					}
				}
				nSite++;
			}
		}
	}
	if (m_presenceCheck) return ok;	// Do not send TEST RUN during presence check.

	if (ok)	ok = ctrl().curiQuery("TEST RUN", reply);

	if (_STRNICMP_("NACK", reply.c_str()) == 0)	ok = false;

	return ok;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
	std::ostringstream l_os;
	l_os.clear();
	l_os << "RESULT ";
	binInfoArray::const_iterator binIter;

        std::vector <long> l_theBins(ctrl().sitesSupported());


       size_t idx = 0;
       for (idx = 0; idx < l_theBins.size(); idx++) l_theBins[idx] = 0;

	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
            if (m_presenceCheck) l_theBins[binIter->second.siteNumber] = ((binIter->second.status == TEST_PASS) ? 0 : 1);
		else l_theBins[binIter->second.siteNumber] = (m_useHardBin ? binIter->second.hardBin : binIter->second.softBin);
	}

	for (idx = 0; idx < l_theBins.size(); idx++) {
            if (idx != 0) l_os << ",";
            l_os << l_theBins[idx];
        }

	std::string reply("");

	ctrl().curiQuery(l_os.str(), reply);
	if (_STRNICMP_("NACK", reply.c_str()) == 0)	return false;
	return true;
}
