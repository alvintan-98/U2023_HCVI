#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>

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
const int2Str		g_emptyStrMap;
const strArray		g_emptyStrArray;
const strArrayMap	g_emptyStrArrayMap;
const siteInfoArray	g_siteInfoArray;
const mapInfoArray	g_mapInfoArray;


/* ------------------
 *
 *
 */


isg_interface::isg_interface()
{
	m_interfaceRegistered = false;
	interfaceKey = NULL;
	m_private = NULL;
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


/* ------------------
 *
 *
 */

bool isg_interface::processCommandStack(const std::string &funcName, const std::string &fileName, long lineNo)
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

bool isg_interface::invoke(const std::string &token, long site, bool background)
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

bool isg_interface::invoke(const std::string &token, const std::string &param, long site, bool background)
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

bool isg_interface::testingSite(long site, long serialNumber)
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

bool isg_interface::setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)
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

bool isg_interface::getMapCoOrdinates(long site, long &X, long &Y, long &Z)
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

bool isg_interface::setNumTesterSites(long numSites)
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

long isg_interface::getEquipmentSitesSupported(void)
{
	return 0;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, long value)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, long value, long site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::set(const std::string &token, long value, const i2iMap & siteMap)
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

bool isg_interface::set(const std::string &token, const std::string &value, long site)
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
	return g_emptyStr;
}

/* ------------------
 *
 *
 */

const std::string& isg_interface::get(const std::string &token, int site)
{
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
	return g_emptyStrArray;
}

/* ------------------
 *
 *
 */

const strArray& isg_interface::getSarray(const std::string &token, long site)
{
	return g_emptyStrArray;
}

/* ------------------
 *
 *
 */

const strArrayMap& isg_interface::getSarray(const std::string &token, const i2iMap & siteMap)
{
	return g_emptyStrArrayMap;
}

/* ------------------
 *
 *
 */

const strArrayMap& isg_interface::getSarray_allSites(const std::string &token)
{
	return g_emptyStrArrayMap;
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

bool isg_interface::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)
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

bool isg_interface::indexToZ(long X, long Y, long Z, long site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setDeviceNumber(long value, long site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::getDeviceNumber(long &value, long site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::setRetestFlag(bool value, long site)
{
	return false;
}

/* ------------------
 *
 *
 */

bool isg_interface::getRetestFlag(bool &value, long site)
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
