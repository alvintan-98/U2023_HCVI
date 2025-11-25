#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:

	bool m_responsesEnabled;
	bool m_endOfWafer;
	bool m_endMapIsEndLot;
	bool m_binSoftBin;
	long m_lotCount;
	long m_wafCount;
	long m_x;
	long m_y;
	long m_z;
	long m_softBinVal;
	bool m_haveSoftParam;
	long m_hardBinVal;
	bool m_haveHardParam;
public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

	bool checkForError(const std::string& str);
	bool responsesEnabled(bool b);

	bool summitQuery(const std::string& cmd, std::string& reply);
	bool summitWrite(const std::string& cmd);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

	bool onLotStart(std::string& lotID, long &lotNumber);
	bool onMapStart(std::string& mapID, long &mapNumber);

	bool onLotEnd(const std::string& ID, long num) { return true; }
	bool onMapEnd(const std::string& ID, long num) { return true; }
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "cascade_summit 11000/12000 protocol", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
	m_responsesEnabled = false;
	m_endOfWafer = false;
	m_endMapIsEndLot = false;
	m_binSoftBin = true;
	m_lotCount = 1;
	m_wafCount = 1;
	m_x = 0;
	m_y = 0;
	m_softBinVal = 0;
	m_haveSoftParam = false;
	m_hardBinVal = 0;
	m_haveHardParam = false;
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set the "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
#if 0
    long l_nSites = 1;

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
    ctrl().sitesSupported(l_nSites);
#else

	std::string reply("");
	if (ctrl().getS("BIN_TYPE", reply)) {
		if (_STRNICMP_("HARD", reply.c_str()) == 0) m_binSoftBin = false;
	}
	bool b = false;
        long val = 0;
	if (ctrl().getL("Soft Bin Parameter", val)) {
		m_softBinVal = val;
		m_haveSoftParam = true;
	}
	if (ctrl().getL("Hard Bin Parameter", val)) {
		m_hardBinVal = val;
		m_haveHardParam = true;
	}
    if (ctrl().getB("End Map Is End Lot", b)) m_endMapIsEndLot = b;

    ctrl().sitesSupported(1); // Hard coding for the moment, the prober has the idea of :SUBS:, however I am not sure if these are sites or micro-steps.
#endif
    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
//

bool theHandler::checkForError(const std::string& str)
{
	if (!m_responsesEnabled) return false; // We dont know how to check
	if ('@' == str[0]) { // We have an error code.
		ctrl().setError(-1, str); // We do not have a list of error codes, so just pass it on
		return true;
	}
	return false;
}

bool theHandler::responsesEnabled(bool b)
{
	std::string cmd("$:set:resp ");
	if (b) cmd += "on";
	else cmd += "off";

	if (!ctrl().curiWrite(cmd)) return false;

	m_responsesEnabled = b;

	ctrl().clearAllComms(); // Remove any responses and other data on the bus.

	return true;
}

bool theHandler::summitQuery(const std::string& cmd, std::string& reply)
{
	if (!ctrl().curiQuery(cmd, reply)) return false;
	return !checkForError(reply);
}

bool theHandler::summitWrite(const std::string& cmd)
{
	if (!m_responsesEnabled) return ctrl().curiWrite(cmd);

	std::string reply("");
	if (!ctrl().curiQuery(cmd, reply)) return false;
	return !checkForError(reply);
}


bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

	if (!responsesEnabled(true)) return false;
	if (!ctrl().curiWrite("$:set:mode summit")) return false;

	std::string reply("");
	ctrl().curiRead(reply);
	if (!ctrl().curiQuery("*idn?", reply)) return false; // Not sure if 488.2 commands use the responses also.

	ctrl().setS("Equipment Model", reply);

	if (!summitQuery(":set:station?", reply)) return false;
	if (checkForError(reply)) return false;
	ctrl().setS("Machine Number", reply);

	if (!summitWrite(":set:unit 2 metric")) return false;

	double xVal = 0.0, yVal = 0.0;
	if (!summitQuery(":prob:die:xsiz?", reply)) return false;
	if (1 != sscanf(reply.c_str(), "%lf", &xVal)) return false;

	if (!summitQuery(":prob:die:ysiz?", reply)) return false;
	if (1 != sscanf(reply.c_str(), "%lf", &yVal)) return false;

	ctrl().mapDieSize(xVal, yVal);

	if (!summitQuery(":prob:waf:ori?", reply)) return false;
	long l_val = 0;
	if (1 != sscanf(reply.c_str(), "%ld", &l_val)) return false;
	ctrl().mapOriginPosition((double) l_val);
	// Should the above be:
	// ctrl().mapFlatPosition((double) l_val);


	if (!summitQuery(":prob:waf?", reply)) return false;
	if (1 != sscanf(reply.c_str(), "%ld", &l_val)) return false;
	ctrl().setMapSize_uM(1000.0 * l_val); // responce is in mm.

	if (!summitQuery(":prob:xy:ori?", reply)) return false;

	std::istringstream l_dir(reply);
	std::string xDir, yDir;
	l_dir >> xDir;
	l_dir >> yDir;
	long  xlDir = 1, ylDir = 1;

	if (_STRNICMP_("LEFT", xDir.c_str()) == 0) xlDir = -1;
	if (_STRNICMP_("DOWN", xDir.c_str()) == 0) ylDir = -1;

	ctrl().mapSiteOffsetTranslation(xlDir, ylDir, 1);

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

	if (m_endOfWafer) {
		m_endOfWafer = false;
		evt = END_MAP;
		if (m_endMapIsEndLot) evt = END_LOT;
		return false;
	}


	if (!m_responsesEnabled) {
		long l_spoll = 0;

		if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

		if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
	}


	std::string reply("");
	if (!summitQuery(":mov:sep? 2", reply)) return false;
	if (_STRNICMP_("TRUE", reply.c_str()) == 0) return false; // Device not ready as chuck is down.


	if (!summitQuery(":mov:prob:abs:die? 2", reply)) return false;


	if (2 != sscanf(reply.c_str(), "%ld %ld", &m_x, &m_y)) return false;

	evt = START_DEVICE;
	activeDuts[0] = 1;

	
	ctrl().mapSiteCoOrds(m_x, m_y, m_z);

	// Need to implement
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{


	// single site only, subsites are handled by xy co-ords, so just use the zero reference.

    std::string binOut(":prob:mark:xyd:val ");
	char buffer[256];
	memset(buffer, 0, sizeof(buffer));

	long x = 0, y = 0, z = 0;
	ctrl().getMapSiteCoOrds(0, x, y, z);
	binInfoArray::const_iterator bIter = binMap.begin();

	sprintf(buffer, "%ld %ld ", m_x, m_y);
	binOut += buffer;

	if (m_haveHardParam) {
		std::string l_binHardToParam(binOut);
		sprintf(buffer, "%ld %lf", m_hardBinVal, (double)bIter->second.hardBin);
		l_binHardToParam += buffer;
		if (!summitWrite(l_binHardToParam)) return false;
	}

	if (m_haveSoftParam) {
		std::string l_binSoftToParam(binOut);
		sprintf(buffer, "%ld %lf", m_softBinVal, (double)bIter->second.softBin);
		l_binSoftToParam += buffer;
		if (!summitWrite(l_binSoftToParam)) return false;
	}

	if (!m_haveHardParam && !m_haveSoftParam) {
		sprintf(buffer, "%ld %lf", bIter->second.hardBin, (double)bIter->second.softBin);
		binOut += buffer;
		if (!summitWrite(binOut)) return false;
	}

	std::string reply("");
	if (!summitQuery(":mov:sep 2", reply)) return false;
	if (!summitQuery(":mov:sep? 2", reply)) return false;

	if (_STRNICMP_("TRUE", reply.c_str()) == 0) {
	    if (!summitWrite(":mov:prob:next:site 2")) {
		   m_endOfWafer = true;
	    }
		else {
			if (!summitQuery(":mov:sep? 2", reply)) return false;
			if (_STRNICMP_("TRUE", reply.c_str()) == 0) {
				if (!summitQuery(":mov:cont 2", reply)) return false;
				return true;
			}
		}
	}

    return false;
}

bool theHandler::onLotStart(std::string& lotID, long &lotNumber)
{
	summitQuery(":prob:load? 2", lotID);
	lotNumber = m_lotCount;
	m_lotCount++;
	return true;
}

bool theHandler::onMapStart(std::string& mapID, long &mapNumber)
{
	m_endOfWafer = false;
	mapNumber = m_wafCount;
	m_wafCount++;
	return true;
}

