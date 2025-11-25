#ifndef __CMOS_CURI_INTERFACE_HEADER_INCLUDED__

/*! \brief curi_cmd_incterface.h filesss
*/

// This is the helper class to the isg curi interface. This should be used where possable instead of
// directly accessing the isg_<> functions.
// This helper handles all the exceptions and sequencing reqired for correct operation of the interface.

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_interface_events.h>

// Redirectors for later usage.
#ifndef CMOS_CURI_EXPORTS
class isgInterfaceEntryKey;
class commandSequence;
class CMOS_CURI_token;

#endif

/*! \file cmos_curi_interface.h
 *	\brief isg_interface here is the CURI interface class (isg_interface)
 * \class isg_interface
*/
class CMOS_CURI_API isg_interface :	public isg::platform_interface::events {
public:
	isg_interface();
	virtual ~isg_interface();

private:
	static bool m_haveBasicInit;
	bool m_interfaceRegistered;

	// to be used later when multiple robots are allowed.
	// Currently place holders are in all functions to reference this key.
	isgInterfaceEntryKey* interfaceKey;
	void *m_private;

	bool processCommandStack(const std::string &funcName, const std::string &fileName, long lineNo);
public:
	// Interface commands:

	bool invoke(const std::string &token, bool background = false);
	bool invoke(const std::string &token, long site, bool background = false);
	bool invoke(const std::string &token, const std::string &param, bool background = false);
	bool invoke(const std::string &token, const std::string &param, long site, bool background = false);
	bool invoke(const std::string &token, const i2iMap & siteMap, bool background = false);
	bool invoke(const std::string &token, const std::string &param, const i2iMap & siteMap, bool background = false);

	const i2iMap& getSitesReady(void);
	const i2iMap& getSitesTesting(void);

	bool testingSites(const i2iMap &siteMap);
	bool testingSite(long site, long serialNumber = -1);

	bool setEndTest(const binInfoArray &bins);
	bool setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest = false, const std::string &softBinID = "", const std::string &hardBinID = "");

	const mapInfoArray& getMapCoOrdinates(const i2iMap &siteMap);
	const mapInfoArray& getTestingMapCoOrdinates(void);
	bool getMapCoOrdinates(long site, long &X, long &Y, long &Z);

	bool setTesterSiteInfo(const siteInfoArray &info);
	bool setNumTesterSites(long numSites);
	const siteInfoArray& getTesterSiteInfo(const i2iMap &siteMap); // gets sites declared.

	const siteInfoArray& getSiteInfo(void); // gets matched sites
	const siteInfoArray& getSiteInfo(const i2iMap &siteMap); // gets matched sites

	long getEquipmentSitesSupported(void);

	bool set(const std::string &token, long value);
	bool set(const std::string &token, long value, long site);
	bool set(const std::string &token, long value, const i2iMap & siteMap);
	bool set(const std::string &token, const std::string &value);
	bool set(const std::string &token, const std::string &value, long site);
	bool set(const std::string &token, const std::string &value, const i2iMap & siteMap);

	const std::string& get(const std::string &token);	
	const std::string& get(const std::string &token, int site);
	const int2Str& get(const std::string &token, const i2iMap & siteMap);	
	const int2Str& get_allSites(const std::string &token);

	const strArray& getSarray(const std::string &token);
	const strArray& getSarray(const std::string &token, long site);
	const strArrayMap& getSarray(const std::string &token, const i2iMap & siteMap);
	const strArrayMap& getSarray_allSites(const std::string &token);

	inline bool basicInit(void) { return m_haveBasicInit; } // Allow the outside world see this, but not touch it.
	bool isMappingEquipment(void);
	bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive);

	// Used to mark a fail dut and remove the tester site from any onSite logic.
	// When deactivated, the site will never be passed to getSitesReady() or
	// modifySitesReady().
	bool setSiteActiveState(bool isActive);

	// Z is normally not used, so seperate out for simpler site overloading.
	inline bool indexTo(long X, long Y, long site = 0) { return indexToZ(X, Y, 0, site); }
	bool indexToZ(long X, long Y, long Z, long site = 0);

	bool setDeviceNumber(long value, long site);
	bool getDeviceNumber(long &value, long site);

	bool setRetestFlag(bool value, long site);
	bool getRetestFlag(bool &value, long site);


private:
	void prepForHooks(void);
};


#define __CMOS_CURI_INTERFACE_HEADER_INCLUDED__
#endif // __CMOS_CURI_INTERFACE_HEADER_INCLUDED__

