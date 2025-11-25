#ifndef _PRODUCTION_MANAGER_HEADER_INCLUDED_

#if defined(CMOS_PM_EXPORTS)
    #define CMOS_PM_API __declspec(dllexport)
#else
    #define CMOS_PM_API __declspec(dllimport)
#endif

#pragma warning (disable : 4786)  //disable warnings on 255 char debug symbols
#pragma warning (disable : 4290)  // Visual C++ ignores the throw() spec at function decls. this disables it's warning

#include <string>
#include <vector>
#include <stdexcept>

#include <cmos_PrecisionTimer.h>

// Lets get <vector> exporting cleanly across dll boundaries.

template class CMOS_PM_API std::allocator<std::string>;
template class CMOS_PM_API std::vector<std::string, std::allocator<std::string> >;

// Internal class used by the interface, should never be directly accessed by any 3rd party code.
class production_manager;
class curi_manager;

class CMOS_PM_API production_manager_interface {
public:
    class sitesReady {
    private:
        long m_site;
        long m_deviceNumber;
        mutable bool m_testDut;
        mutable bool m_binDut;
        mutable bool m_isRetest;
        long m_x;
        long m_y;
        long m_z;

    public:
        sitesReady(long site, long x, long y, long z) { m_site = site; m_x = x; m_y = y; m_z = z; m_testDut = true; m_binDut = true; m_isRetest = false; m_deviceNumber = -1; }
        long site(void) const { return m_site; }
        long deviceNumber(void) const { return m_deviceNumber; }
        long deviceNumber(long dn) { m_deviceNumber = dn; return m_deviceNumber; }
        long x(void) const { return m_x; }
        long y(void) const { return m_y; }
        long z(void) const { return m_z; }
        bool testDut(void) const { return m_testDut;}
        bool disableDut(void) const { m_testDut = false; m_binDut = false; return m_testDut;}
        bool binDut(void) const { m_binDut = true; return m_testDut;}
        bool isBinDut(void) const { return m_binDut;}
        bool isRetest(void) const { return m_isRetest;}
        bool markRetest(void) const { m_isRetest = true; return m_isRetest;}
    };

    class sampleData {
    private:
        unsigned long m_start;
        unsigned long m_stop;
        unsigned long m_interval;
    public:
        sampleData(void) { m_start = 0; m_stop = 0; m_interval = 0; }
        sampleData(unsigned long start, unsigned long stop, unsigned long interval) : m_start(start), m_stop(stop), m_interval(interval) {}

        inline unsigned long start(void)          const { return m_start;    }
        inline unsigned long stop(void)           const { return m_stop;     }
        inline unsigned long interval(void)       const { return m_interval; }

        inline unsigned long start(unsigned long ul)    { m_start = ul;    return m_start;    }
        inline unsigned long stop(unsigned long ul)     { m_stop = ul;     return m_stop;     }
        inline unsigned long interval(unsigned long ul) { m_interval = ul; return m_interval; }
    };

    enum ROBOT_SEQUENCE_CONDITION {
        NO_SPECIFIC_CONDITION = 0,
        INDEX_DEVICE_CONDITION,
        END_MAP_CONDITION,
        END_LOT_CONDITION
    };

private:
    production_manager *m_pm;
    curi_manager *m_cm;
    // Connection information

    std::string   m_status;
    long          m_statusCode;

    std::string   m_userName;
    std::string   m_domain;
    std::string   m_tester; // either FQN or IP address
    unsigned long m_port;
    // Password, which is used for logging into the Orion test program is never saved locally.
    bool m_loggedIn;

    std::string m_sapphireBasePath;
    bool m_orionStarted;

    // Test program information
    std::vector<std::string> m_programXmlPaths;
    std::vector<std::string> m_programClassPaths;
    std::vector<std::string> m_patternPaths;
    bool m_programLoaded;
    std::string m_programState;

    std::string m_recipeFile;
    std::string m_baseDatalogPath;

    std::string m_dutFlow;
    double m_dutTestTimeout;

    bool m_endAutoTest;
    HANDLE m_hAutoTestThread;
    unsigned m_AutoTestThreadID;

    std::string m_bufferStr;

public:
    production_manager_interface();
    // Distructor must be virtual to allow inheritance of class.
    virtual ~production_manager_interface();


    // This is public in case the user wishes to validate multiple paths without actually
    // setting paths for any programs.

    bool validatePath(const std::string& progPath, std::string& validatedPath = std::string(""));

    inline const std::string& programState(void)     const { return m_programState;   }
    inline const std::string& status(void)           const { return m_status;   }
    inline long               statusCode(void)       const { return m_statusCode;   }

    inline const std::string& userName(void)         const { return m_userName; }
    inline const std::string& domain(void)           const { return m_domain;   }
    inline const std::string& tester(void)           const { return m_tester;   }
    inline unsigned long      port(void)             const { return m_port;     }

    inline const std::string& sapphireBasePath(void) const { return m_sapphireBasePath; }

    // Only allow setting of login status if not logged in, or called from new login function.
    inline const std::string& userName(const std::string& s)         { if (!m_loggedIn) m_userName = s; return m_userName; }
    inline const std::string& domain(const std::string& s)           { if (!m_loggedIn) m_domain = s;   return m_domain;   }
    inline const std::string& tester(const std::string& s)           { if (!m_loggedIn) m_tester = s;   return m_tester;   }
    inline unsigned long      port(unsigned long l)                  { if (!m_loggedIn) m_port = l;     return m_port;     }
    inline const std::string& sapphireBasePath(const std::string& s) { if (!m_loggedIn && !m_orionStarted && validatePath(s, m_bufferStr)) m_sapphireBasePath = m_bufferStr; return m_sapphireBasePath; }

    const std::vector<std::string>& programPaths(void)       const { return m_programXmlPaths;   }
    const std::vector<std::string>& programClassPaths(void)  const { return m_programClassPaths;   }
    const std::vector<std::string>& patternPaths(void)       const { return m_patternPaths; }
    inline bool               programLoaded(void) const { return m_programLoaded; }

    // Only allow setting of program parameters if no program is loaded.
    inline const std::string& programPath(const std::string& s)    { if (!m_programLoaded&& validatePath(s, m_bufferStr)) { m_programXmlPaths.clear(); m_programXmlPaths.push_back(m_bufferStr);}     return m_bufferStr; }
    inline const std::string& addProgramPath(const std::string& s) { if (!m_programLoaded&& validatePath(s, m_bufferStr))   m_programXmlPaths.push_back(m_bufferStr);                                 return m_bufferStr; }
    inline const std::string& patternPath(const std::string& s)    { if (!m_programLoaded&& validatePath(s, m_bufferStr)) { m_patternPaths.clear(); m_patternPaths.push_back(m_bufferStr);}           return m_bufferStr; }
    inline const std::string& addPatternPath(const std::string& s) { if (!m_programLoaded&& validatePath(s, m_bufferStr))   m_patternPaths.push_back(m_bufferStr);                                    return m_bufferStr; }
    inline const std::string& classPath(const std::string& s)      { if (!m_programLoaded&& validatePath(s, m_bufferStr)) { m_programClassPaths.clear(); m_programClassPaths.push_back(m_bufferStr);} return m_bufferStr; }
    inline const std::string& addClassPath(const std::string& s)   { if (!m_programLoaded&& validatePath(s, m_bufferStr))   m_programClassPaths.push_back(m_bufferStr);                               return m_bufferStr; }

//  bool setProgramEnvironmentSwitch(const std::string& envToken, const std::string& envValue);

    inline const std::string& recipeFile(void)                const { return m_recipeFile; }
    inline const std::string& recipeFile(const std::string& s)      { if (validatePath(s, m_bufferStr)) m_recipeFile = m_bufferStr; return m_recipeFile; }
    inline const std::string& baseDatalogPath(void)           const { return m_baseDatalogPath; }
    inline const std::string& baseDatalogPath(const std::string& s) { if (validatePath(s, m_bufferStr)) m_baseDatalogPath = m_bufferStr; return m_baseDatalogPath; }

    inline const std::string& dutFlow(void) const { return m_dutFlow; }
    inline const std::string& dutFlow(const std::string& flowName)  { m_dutFlow = flowName; return m_dutFlow; }

    // NOTE : Watch for simple setup failures with this function!
    // If the path to orion is not set in the environment path variable or
    // sapphireBasePath() is not set and orion is not running,
    // then the startOrionIfNotRunning = true
    // can fail as it cannot find Orion.exe

    bool connect(bool startOrionIfNotRunning = false, char *passwd = NULL);
    bool loadProgram(void);
    bool loadProgram(const std::string& progPath);
    bool loadProgram(const std::string& progPath, const std::string& patPath);
    bool runToReadyState(void);
    bool unloadProgram(void);
    // This starts the auto test loop and all event callbacks, if background it true (not implemeneted yet)
    // then the function will return directly and the status will indicate if the thread started correctly.
    bool autoTest(bool background = false);
    // bool autoTest(const std::string& flowName, bool background = false);

    inline const bool endAutoTest(void) const { return m_endAutoTest; }
    bool endAutoTest(bool b);
    inline const double dutTestTimeout(void) const { return m_dutTestTimeout; }
    bool pause(void);
    bool resume(void);
    bool endLot(void);
    // inline bool endLot(void) { return endAutoTest(true);}

    bool currentCuriEquipment(std::string& currentEquipment);
    bool getCuriEquipmentList(std::vector<std::string>& equipmentList);
    bool setCuriEquipment(const std::string& equipment);

    void showRuntime(std::ostream& output, const _TIMEVAL_& runTime);
    void showTime(std::string& outputStr, const _TIMEVAL_& startTime, const std::string& dateFormat = "", const std::string& mSec = "", const std::string& uSec = "");
    void showTime(std::ostream& output, const _TIMEVAL_& startTime, const std::string& dateFormat = "", const std::string& mSec = "", const std::string& uSec = "");

    bool testProgram_IO_Window(void);
    bool testProgram_IO_Window(bool enable);
    // inline bool testProgram_IO_Window(bool b);

    // While these tokens could be set by the setTestBlockParam, they are wrapped
    // to insure that they do not get called at an illigal point (eg. trying to set
    // lot info while already testing a lot).

    bool setLotParam(const std::string& token, const std::string& value);
    bool getLotParam(const std::string& token, std::string& value);

    bool setWaferParam(const std::string& token, const std::string& value);
    bool getWaferParam(const std::string& token, std::string& value);

    // datalogID is the name of the "destination" in the Datalog tool (lower Tab table).
    // basename will have m_baseDatalogPath prepended and the extenstion from the "destination" added
    // if m_baseDatalogPath is not set, then the location is not fixed, it could be the program directory
    // or the location from where the app was started.
    // perSite is used for those "destination"s that support perSite datalogging.
    bool start_datalog(const std::string& datalogID, const std::string& baseName, bool perSite = false);
    bool stop_datalog(const std::string& datalogID);

    bool setDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, const std::string& switchValue, const std::string& testID = "");
    bool setSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, const std::string& switchValue, const std::string& testID = "");

    bool getDatalogDestinationList(std::vector<std::string>& destList);

    bool getDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, std::string& switchValue, const std::string& testID = "");
    bool getSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, std::string& switchValue, const std::string& testID = "");

    bool setDatalogSampling(const std::vector<sampleData>& dlogSampleData);
    bool getDatalogSampling(std::vector<sampleData>& dlogSampleData);
// Callback events
    virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
    virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
    virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
    virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
    virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
    virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
    virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
    virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);

    // The following functions allow retest and direct indexing.
    // The deviceNumber will be invalid in modifySitesReady. It will be valid in deviceStart & deviceEnd
    virtual bool modifySitesReady(const std::vector<sitesReady> &siteReadyList);

    // DeviceNumber, start/endTime & run time are invalid at the moment, will be corrected in next release.
    virtual bool deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
    // siteInfo.deviceNumber() of -1 indicates the site was not tested, but is being binned.
    virtual bool deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
    // The following functions are used to tell the CURI subsystem to perform special actions
    bool autoUnloadWafer(bool b = true);
    bool autoEndLot(bool b = true);
    bool autoIndexDUT(bool b = true);
     // if we specify site, x/y will be translated back to site 0 for correct operation with robots.
    bool indexTo(long x, long y, long site = 0);

    // This function is a safe location to direct a robot to perform an action.
    // NOTE: !!! The return status of this function affects how the robot will continue,
    // true : Do default action (i.e. index, unload wafer etc).
    // false : Do no action, assume callback did the required step.
    virtual bool onRobotCondition(ROBOT_SEQUENCE_CONDITION condition);

    bool setNextCondition(ROBOT_SEQUENCE_CONDITION condition);

    bool robotInvoke(const std::string &token);
    bool robotInvoke(const std::string &token, const std::string &param);
    const std::string &robotGet(const std::string &token);
    bool robotSet(const std::string& token, const std::string& param);
    bool getSiteInfo(long &testProgramSiteCount, long &robotSiteCount);

    bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive);

    bool startApplication(const std::string& theApp, long& processID);

    bool executeManualFlow(const std::string& whichFlow);

    bool getTestList(std::vector<std::string>& testList, const std::string& flowID = "");

private:
    bool startOrion(void);

    bool setTestBlockParam(const std::string& block, const std::string& token, const std::string& value);
    bool getTestBlockParam(const std::string& block, const std::string& token, std::string& value);
};


#define _PRODUCTION_MANAGER_HEADER_INCLUDED_
#endif // _PRODUCTION_MANAGER_HEADER_INCLUDED_
