#ifndef __CMOS_CURI_INTERFACE_HEADER_INCLUDED__

/*! \brief curi_cmd_incterface.h filesss
*/

// This is the helper class to the isg curi interface. This should be used where possable instead of
// directly accessing the isg_<> functions.
// This helper handles all the exceptions and sequencing reqired for correct operation of the interface.

#if __x86_64__
#include<stdint.h>
typedef int32_t CURI_LONG;
typedef uint32_t CURI_ULONG;
#else
typedef long CURI_LONG;
typedef unsigned long CURI_ULONG;
#endif

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_interface_events.h>

// Redirectors for later usage.
#ifndef CMOS_CURI_EXPORTS
class isgInterfaceEntryKey;
// class commandSequence;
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

	bool processCommandStack(const std::string &funcName, const std::string &fileName, CURI_LONG lineNo);
public:
	// Interface commands:

	bool invoke(const std::string &token, bool background = false);
	bool invoke(const std::string &token, CURI_LONG site, bool background = false);
	bool invoke(const std::string &token, const std::string &param, bool background = false);
	bool invoke(const std::string &token, const std::string &param, CURI_LONG site, bool background = false);
	bool invoke(const std::string &token, const i2iMap & siteMap, bool background = false);
	bool invoke(const std::string &token, const std::string &param, const i2iMap & siteMap, bool background = false);

	const i2iMap& getSitesReady(void);
	const i2iMap& getSitesTesting(void);

	bool testingSites(const i2iMap &siteMap);
	bool testingSite(CURI_LONG site, CURI_LONG serialNumber = -1);

	bool setEndTest(const binInfoArray &bins);
	bool setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest = false, const std::string &softBinID = "", const std::string &hardBinID = "");

	const mapInfoArray& getMapCoOrdinates(const i2iMap &siteMap);
	const mapInfoArray& getTestingMapCoOrdinates(void);
	bool getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z);

	bool setTesterSiteInfo(const siteInfoArray &info);
	bool setNumTesterSites(CURI_LONG numSites);
	const siteInfoArray& getTesterSiteInfo(const i2iMap &siteMap); // gets sites declared.

	const siteInfoArray& getSiteInfo(void); // gets tester site info
	const siteInfoArray& getSiteInfo(const i2iMap &siteMap); // gets tester site info

	CURI_LONG getEquipmentSitesSupported(void);

	bool set(const std::string &token, CURI_LONG value);
	bool set(const std::string &token, CURI_LONG value, CURI_LONG site);
	bool set(const std::string &token, CURI_LONG value, const i2iMap & siteMap);
	bool set(const std::string &token, const std::string &value);
	bool set(const std::string &token, const std::string &value, CURI_LONG site);
	bool set(const std::string &token, const std::string &value, const i2iMap & siteMap);

	const std::string& get(const std::string &token);	
	const std::string& get(const std::string &token, int site);
	const int2Str& get(const std::string &token, const i2iMap & siteMap);	
	const int2Str& get_allSites(const std::string &token);

	const strArray& getSarray(const std::string &token);
	const strArray& getSarray(const std::string &token, CURI_LONG site);
	const strArrayMap& getSarray(const std::string &token, const i2iMap & siteMap);
	const strArrayMap& getSarray_allSites(const std::string &token);

	inline bool basicInit(void) { return m_haveBasicInit; } // Allow the outside world see this, but not touch it.
	bool isMappingEquipment(void);
	bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, CURI_LONG& centerX, CURI_LONG& centerY, bool& upPositive, bool& rightPositive);

	// Used to mark a fail dut and remove the tester site from any onSite logic.
	// When deactivated, the site will never be passed to getSitesReady() or
	// modifySitesReady().
	bool setSiteActiveState(bool isActive);

	// Z is normally not used, so seperate out for simpler site overloading.
	inline bool indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG site = 0) { return indexToZ(X, Y, 0, site); }
	bool indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site = 0);

	bool setDeviceNumber(CURI_LONG value, CURI_LONG site);
	bool getDeviceNumber(CURI_LONG &value, CURI_LONG site);

	bool setRetestFlag(bool value, CURI_LONG site);
	bool getRetestFlag(bool &value, CURI_LONG site);

private:
	void prepForHooks(void);

public:
	const binInfoArray& binsCollected(void);
        bool hookCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3);
        bool userState(const std::string& stateStr, const std::string& stateInfo, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey);
	// The poll will use sleep to keep the system sane, however sleep is not very accurate,
        // so it is called approxTime, when the poll happens, it will have the accurate time since the last
        // poll in the runTime parameter.
        bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms = 20);
        bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms = 20);
        bool userError(const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm);
        bool userErrorResponse(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString);


};


#define __CMOS_CURI_INTERFACE_HEADER_INCLUDED__
#endif // __CMOS_CURI_INTERFACE_HEADER_INCLUDED__

