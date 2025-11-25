#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include "curi_mocked.h"

/* ------------------
 *
 *
 */

class isgInterfaceEntryKey {
public:
	isgInterfaceEntryKey() {}
	virtual ~isgInterfaceEntryKey() {}
};


/* ------------------
 *
 *
 */

class commandSequence {
public:
	commandSequence() {}
	virtual ~commandSequence() {}
};

/* ------------------
 *
 *
 */

class CMOS_CURI_token {
public:
	CMOS_CURI_token() {}
	virtual ~CMOS_CURI_token() {}
};

#include <cmos_curi_interface.h>
#include <curi_userHooks.h>
/* ------------------
 *
 *
 */

bool isg_interface::m_haveBasicInit = false;

/* ------------------
 *
 *
 */

const i2iMap		g_emptyMap;
const std::string	g_emptyStr("");
const std::string	g_stubsStr("stubs");
const int2Str		g_emptyStrMap;
strArray		g_emptySarray;
strArrayMap		g_emptySarrayMap;
strArray		g_commandsSupported;
strArrayMap		g_commandsSupportedMap;
strArray                g_returnedSarray;

const siteInfoArray	g_siteInfoArray;
const mapInfoArray	g_mapInfoArray;

/* ------------------
 *
 *
 */

bool isg::platform_interface::registerHooksModifier(const std::string& ID, isg::platform_interface::CModifyHooks *hm)
{
	return false;
}

/* ------------------
 *
 *
 */


isg_interface::isg_interface()
{
	m_interfaceRegistered = false;
	interfaceKey = NULL;
	m_private = NULL;
	g_commandsSupported.push_back("runStatus");
}

/* ------------------
 *
 *
 */

isg_interface::~isg_interface()
{
}



/* ------------------
 *
 *
 */

bool isg_interface::processCommandStack(const std::string &funcName, const std::string &fileName, CURI_LONG lineNo)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, bool background)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, CURI_LONG site, bool background)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, const std::string &param, bool background)
{
        return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, const std::string &param, CURI_LONG site, bool background)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, const i2iMap & siteMap, bool background)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::invoke(const std::string &token, const std::string &param, const i2iMap & siteMap, bool background)
{
	return false;
}


/* ------------------
 *
 *
 */

const i2iMap& isg_interface::getSitesReady(void)
{
	return g_emptyMap;
}

/* ------------------
 *
 *
 */

const i2iMap& isg_interface::getSitesTesting(void)
{
	return g_emptyMap;
}


/* ------------------
 *
 *
 */

bool isg_interface::testingSites(const i2iMap &siteMap)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::testingSite(CURI_LONG site, CURI_LONG serialNumber)
{
	return false;
}


/* ------------------
 *
 *
 */

bool isg_interface::setEndTest(const binInfoArray &bins)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)
{
	return false;
}


/* ------------------
 *
 *
 */

const mapInfoArray& isg_interface::getMapCoOrdinates(const i2iMap &siteMap)
{
	return g_mapInfoArray;
}

/* ------------------
 *
 *
 */

const mapInfoArray& isg_interface::getTestingMapCoOrdinates(void)
{
	return g_mapInfoArray;
}

/* ------------------
 *
 *
 */

bool isg_interface::getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z)
{
	return false;
}


/* ------------------
 *
 *
 */

bool isg_interface::setTesterSiteInfo(const siteInfoArray &info)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setNumTesterSites(CURI_LONG numSites)
{
	return false;
}

/* ------------------
 *
 *
 */

const siteInfoArray& isg_interface::getTesterSiteInfo(const i2iMap &siteMap)
{
	return g_siteInfoArray;
}

/* ------------------
 *
 *
 */

const siteInfoArray& isg_interface::getSiteInfo(void)
{
	return g_siteInfoArray;
}

/* ------------------
 *
 *
 */

const siteInfoArray& isg_interface::getSiteInfo(const i2iMap &siteMap)
{
	return g_siteInfoArray;
}

/* ------------------
 *
 *
 */

CURI_LONG isg_interface::getEquipmentSitesSupported(void)
{
	return 0;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, CURI_LONG value)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, CURI_LONG value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, CURI_LONG value, const i2iMap & siteMap)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, const std::string &value)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, const std::string &value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, const std::string &value, const i2iMap & siteMap)
{
	return false;
}


/* ------------------
 *
 *
 */

const std::string& isg_interface::get(const std::string &token)
{
	if (token.compare("runStatus") == 0) return g_stubsStr;
	return g_emptyStr;
}

/* ------------------
 *
 *
 */

const std::string& isg_interface::get(const std::string &token, int site)
{
	if (token.compare("runStatus") == 0) return g_stubsStr;
	return g_emptyStr;
}

/* ------------------
 *
 *
 */

const int2Str& isg_interface::get(const std::string &token, const i2iMap & siteMap)
{
	return g_emptyStrMap;
}

/* ------------------
 *
 *
 */

const int2Str& isg_interface::get_allSites(const std::string &token)
{
	return g_emptyStrMap;
}


/* ------------------
 *
 *
 */

const strArray& isg_interface::getSarray(const std::string &token)
{
        auto mocked_data = curi_mocked::GetInstance();
        if (mocked_data->Mocking())
        {
            if (_STRNICMP_("EquipmentList", token.c_str()) == 0)
            {
                    g_returnedSarray = mocked_data->GetRobotNames();
                    return g_returnedSarray;
            }
        }
	if (_STRNICMP_("Parameters", token.c_str()) == 0) return g_commandsSupported;
	return g_emptySarray;
}

/* ------------------
 *
 *
 */

const strArray& isg_interface::getSarray(const std::string &token, CURI_LONG site)
{
        return getSarray(token);
}

/* ------------------
 *
 *
 */

const strArrayMap& isg_interface::getSarray(const std::string &token, const i2iMap & siteMap)
{
	if (_STRNICMP_("Parameters", token.c_str()) == 0) return g_commandsSupportedMap;
	return g_emptySarrayMap;
}

/* ------------------
 *
 *
 */

const strArrayMap& isg_interface::getSarray_allSites(const std::string &token)
{
	if (_STRNICMP_("Parameters", token.c_str()) == 0) return g_commandsSupportedMap;
	return g_emptySarrayMap;
}


/* ------------------
 *
 *
 */

bool isg_interface::isMappingEquipment(void)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, CURI_LONG& centerX, CURI_LONG& centerY, bool& upPositive, bool& rightPositive)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setSiteActiveState(bool isActive)
{
	return false;
}


/* ------------------
 *
 *
 */

bool isg_interface::indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setDeviceNumber(CURI_LONG value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::getDeviceNumber(CURI_LONG &value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setRetestFlag(bool value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::getRetestFlag(bool &value, CURI_LONG site)
{
	return false;
}

/* ------------------
 *
 *
 */

const binInfoArray& isg_interface::binsCollected(void)
{
    static const binInfoArray badArray;
    return badArray;
}

/* ------------------
 *
 *
 */

bool isg_interface::hookCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3)
{
	return false;
}

/* ------------------
 *
 *
 */


void isg_interface::prepForHooks(void)
{
}

/* ------------------
 *
 *
 */


bool isg_interface::userState(const std::string& stateStr, const std::string& stateInfo, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey)
{
    return false;
}

bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms)
{
    return false;
}

bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms) 
{
    return false;
}

bool isg_interface::userError(const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm)
{
	return false;
}

bool isg_interface::userErrorResponse(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString)
{
	return false;
}
