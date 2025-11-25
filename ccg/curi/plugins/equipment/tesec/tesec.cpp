/*!
 * \file tesec.cpp
 *
 * \copyright 2007, Credence Systems Corporation, Integration Software Group
 *
 * A typical setup in the configuration file would be as follows:
 *
    <Equipment EquipmentName="Tesec" Library="tesec" MappingEquipment="TRUE"/>
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7 </ErrorHardBin>
            <ErrorSoftBin> 9999 </ErrorSoftBin>
            <stringSetting token="Sites Supported" value="4"/>
        </Settings>
    </Equipment>
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <algorithm>
#include <vector>

#define CHUCK_DOWN 0
#define CHUCK_UP   1

#define SRQ_VALID	  0x40
#define SRQ_L		  0x4C


#define MAX_SITES_PER_TEXT_BLOCK 32

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	strArray m_siteVector;
	strArray m_tVector;
	bool m_usingD;
	unsigned long m_sitesToBin;
	bool m_echoNG;
	bool m_useT;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Tesec", "1.0");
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
	m_usingD = false;
	m_sitesToBin = 0;
	m_echoNG = false;
	m_useT = false;
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    std::string l_nSites("16");

	try {
		m_siteVector.clear();
	} catch (...) {}
    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getS("Sites Supported", l_nSites)) l_nSites = "16";

	if (!ctrl().getB("Use T handshake", m_useT)) m_useT = false;

    long ls = 16;
    sscanf(l_nSites.c_str(), "%ld", &ls);

    ctrl().sitesSupported(ls);


    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
// As per the sqb protocol, on a start condtion we can issue the "STA!"
// Command.
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    if (!ctrl().clearAllComms()) return false;
	m_echoNG = false;
	m_sitesToBin = 0;

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	long l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	if (m_echoNG) {
		ctrl().curiWrite("A");
		m_echoNG = false;
	}
	m_sitesToBin = 0;

	std::string l_reply("");
	if (!ctrl().curiQuery("D", l_reply)) return false;

	std::string::iterator sIter;
	for (sIter = l_reply.begin(); sIter != l_reply.end(); sIter++) if (*sIter == ',') *sIter = ' ';

	std::istringstream l_is(l_reply);
	std::string l_eachVal;
	try { m_siteVector.clear(); } catch (...) {} // clearing vectors can throw empty vec exceptions...
	try { if (m_useT) m_tVector.clear(); } catch (...) {} // clearing vectors can throw empty vec exceptions...

	m_usingD = false;

	l_is >> l_eachVal;
	if (l_eachVal.compare("S") != 0) {
		// We may be a D@@@@ format, check this first.

		if (l_eachVal[0] == 'D') {
			m_siteVector.push_back(l_eachVal.substr(1, std::string::npos));
			m_usingD = true;
		}
		else return false; // Must start with "S" or "D"
	}


	if (!m_usingD) {
		while (!l_is.eof()) {
			l_is >> l_eachVal;
			m_siteVector.push_back(l_eachVal);
		}

		l_eachVal = m_siteVector.back();

		if (l_eachVal.compare("Q") != 0) return false;
		m_siteVector.pop_back(); // Get rid of Q
	}


	// The above logic will place a string such as:
	// S,<sites A>,<sites B>,...,<sites N>,Q
	// to:
	// m_siteVector[0] = <sites A>
	// m_siteVector[1] = <sites B>
	// m_siteVector[<n>] = <sites N>
	//
	// Each <sites> entry can contain upto 16 sites of data, with the most significant sites in the high order location.
	// ie: site n, site n -1,... site 0, where n/sites per group is the number of vectors.

	if (m_siteVector.size() < 1) {
		ctrl().curiWrite("A"); // Send out Echo NG if we recieved no data from a D command... This will stop the handler
		return false;
	}


	long l_groups = 0;
	unsigned long l_site = 0;
	for (l_groups = (m_siteVector.size() -1), l_site = 0; l_groups > -1; l_groups--) {
		m_sitesToBin += (m_siteVector[l_groups].length() * 4);
		for (long charScan = (m_siteVector[l_groups].length() -1); charScan > -1; charScan--) {
			unsigned long n = 0, mask = 1;
			for (n = 0, mask = 0x01; n < 4; n++, l_site++, mask <<= 1) {
				if ((mask & m_siteVector[l_groups][charScan]) == mask) {
					activeDuts[l_site] = 1;
					evt = START_DEVICE;
				}
			}
		}
	}

	if (m_useT) {
		if (ctrl().curiQuery("T", l_reply)) { // Simple T for the moment
			if ((l_reply[0] == 'T') && (l_reply[l_reply.length()-1] == 'Q')) {
				m_tVector.push_back(l_reply.substr(0, l_reply.length()-1));
			}

		}
	}

	return (START_DEVICE == evt);
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
//

bool theHandler::BinOut(const binInfoArray& binMap)
{

	std::string l_binBuf;

	l_binBuf.assign(m_sitesToBin, '@');

    binInfoArray::const_iterator binIter;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		unsigned l_siteLoc = (m_sitesToBin - binIter->second.siteNumber -1);
		l_binBuf[l_siteLoc] += (unsigned char)binIter->second.hardBin;
	}

	unsigned long l_tPos = 0;

	std::string l_sBin("S");

	if (m_usingD) {
		// need to make sure that the site count is supportable
		if (m_sitesToBin <= MAX_SITES_PER_TEXT_BLOCK ) {
			l_sBin += (unsigned char )('@' + m_sitesToBin);
			l_sBin += l_binBuf;
			if (m_useT) l_sBin += m_tVector[l_tPos];
		}
		else { // Split into by MAX_SITES_PER_TEXT_BLOCK slots...?
			size_t l_curPos = 0;
			unsigned long l_nSteps = (unsigned long) (m_sitesToBin / MAX_SITES_PER_TEXT_BLOCK);
			for (unsigned long idx = 0; idx < l_nSteps; idx++, l_curPos += MAX_SITES_PER_TEXT_BLOCK) {
				l_sBin += ',';
				l_sBin += (unsigned char )('@' + MAX_SITES_PER_TEXT_BLOCK);
				l_sBin += l_binBuf.substr(l_curPos, MAX_SITES_PER_TEXT_BLOCK);
			}
			// Check if we have any remainders.
			if (l_curPos < m_sitesToBin) {
				l_sBin += ',';
				l_sBin += (unsigned char )('@' + (m_sitesToBin - l_curPos));
				l_sBin += l_binBuf.substr(l_curPos, std::string::npos);
			}
			if (m_useT) l_sBin += m_tVector[l_tPos];
		}
	}
	else { // Comma seperate the sites as per input vector
		// for each of the vectors we read, output the count and binning.

		size_t l_curPos = 0;
		size_t l_sitesPerComma = 0;
		for (unsigned long idx = 0; idx < m_siteVector.size(); idx++) {
			l_sBin += ',';
			l_sitesPerComma = m_siteVector[idx].length() * 4;
			l_sBin += (unsigned char )('@' + l_sitesPerComma); // Sites per comma seperated entry
			l_sBin += l_binBuf.substr(l_curPos, l_sitesPerComma);
			l_curPos += l_sitesPerComma;
			if (m_useT) {
				l_sBin += m_tVector[l_tPos];
				if (l_tPos < (m_tVector.size() - 1)) l_tPos++;
			}
		}
	}

	l_sBin += "Q";

	bool ok = true;

	if (m_useT) {
		std::string reply("");
		ok = ctrl().curiQuery(l_sBin, reply);
		if (l_sBin.compare(reply) != 0) m_echoNG = true;
	}
	else ok = ctrl().curiWrite(l_sBin);

	return ok;
}

