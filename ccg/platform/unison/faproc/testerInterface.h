#ifndef _FAPROC_TESTER_API_HEADER_INCLUDED_

#include <isg_platform_plugins.h>
#include <curi_util_signalMonitor.h>
/*!
 * \ingroup engDoc
 *
 * \brief Main interface class to the tester
 *
 * All tester interfaces pass through this class,
 * being used as a learning class for the moment.
 *
*/


// Create a reference for the other classes that CfaTester uses

class TesterConnection;
class CfaTestHead;
class TestheadConnection;
class SOCK_IPC;
class IPC_MSG;

// The thread is where curi will run, it will be able to call back into this
// main class to make updates.
// Note, currently the callbacks for CURI sequentially pass the data down to all the heads,
// however a better method would be to take advantage of the threading already in place.
// This will be updated in the future to do this.
class CfaTester : 
	public isg::platform_interface::plugins::CPluginError,
	public CtesterAccess, 
	public curi::utilities::CThreadCallback, 
	public isg::platform_interface::plugins::CPluginDebugOut,
	public curi::utilities::CSignalMonitorInterface {
private:

	std::string m_testerName; //!< Name of the tester being operated on
	TesterConnection *m_theTester;	//!< Reference to the physical tester interface.

	curi::utilities::CStack<unsigned long> m_shutdownHead;
	std::map<unsigned long, CfaTestHead *> m_heads;	//!< Array of heads available
	std::map<unsigned long, TestheadConnection *> m_directHeads;	//!< Array of heads available
	double m_timeout;

	enum CfaTesterThreadType {
		UNKNOWN=0,
		CURI_THREAD = 1,
		FAPROC_BIND_THREAD,
		FAPROC_ACCEPTED_SOCKETS_THREAD,
		LAST_CFATESTER_THREAD=FAPROC_ACCEPTED_SOCKETS_THREAD
	};


	curi::utilities::CThread m_faprocBindThread;
	curi::utilities::CThread m_faprocListenerThread;

	semaphoreCtrl m_ShuttingDownServer;
	semaphoreCtrl m_haveListeners;

	bool m_startFaprocThread; // Sometimes we are a client to get status, so don't always auto start.
	curi::utilities::CThread m_curiThread;
	bool m_startCuriThread; // Sometimes we are a client to get status, so don't always auto start.

	CcuriRobotIF *m_curi;
	semaphoreCtrl m_createCuriInterface;

	SOCK_IPC *m_faProcBindSocket;
	std::map<int, SOCK_IPC *> m_faListeners;
	semaphoreCtrl m_listenerMapAccess;

	CuserApi m_defaults;

private:


/*!
 * \internal
 *
 * \brief Called by all constructors
 *
 * commonInit is called by all constructors of CfaTester. It's purpose is to have a common
 * location for all class member initializations so they are not copied into each
 * constructor function and thus create a potential for missing initilaizations.
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(), CfaTester(const std::string& tester)
 * \n engDoc
 * \n CfaTester
 *
 */

	void commonInit(bool debug);
	bool doMonitorFaprocBinds(void);
	bool doMonitorFaprocListeners(void);

public:

/*!
 *
 * \brief Default constructor
 *
 * The default constructor, will try to determine the tester name based on rules of environment and user name
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(const std::string& tester), commonInit()
 * \n engDoc
 * \n CfaTester
 *
 */
	CfaTester();
	CfaTester(bool debug);

/*!
 *
 * \brief Constructor specifying tester name.
 *
 * The constructor, The tester name is passed to the constructor.
 *
 * \param[in] tester
 *  Pass by reference tester name.
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(), commonInit()
 * \n engDoc
 * \n CfaTester
 *
 */
	CfaTester(const std::string& tester);
	CfaTester(const std::string& tester, bool debug);
	CfaTester(const std::string& tester, unsigned long testHead);
	CfaTester(const std::string& tester, unsigned long testHead, bool debug);

	virtual ~CfaTester();

	double timeout(double d) { m_timeout = d; return m_timeout;}

	const std::string& testerName(void) { return m_testerName;}

/*!
 * \internal
 *
 * \brief Connect to a tester.
 *
 * connectToTester full description
 *
 * \note
 * No Notes at this time
 *
 * \returns
 * \onTrue Connection to tester is successful
 * \onFalse Connection to tester failed.
 *
 * \see
 * CfaTester(), CfaTester(const std::string& tester)
 * \n engDoc
 * \n CfaTester
 *
 */
	bool listenerProcess(bool b, bool startCuri=true);

	bool startCuriInterface(bool forFutureUse = false);

	bool selectCuriEquipment(const std::string& whichEquipment, bool forFutureUse = false);

	bool connectToTester(void);

	bool connectToHead(long whichHead = -1);

	CuserApi& onHead(long whichHead = -1);

	bool isConnected(unsigned long msTimeout = 0);

	bool getProgramName(std::string& programName, long whichHead = -1);

	bool getName(std::string& testerName);


	bool getUserName(std::string& userName, long whichHead = -1);

	bool getTesterType(std::string& testerType, long whichHead = -1);

	bool getTesterRevision(std::string& testerRev, long whichHead = -1);

	bool getEnvisionRevision(std::string& rev, bool revisionDir = true, long whichHead = -1);
    
	bool getTcStatus(std::string& tcStatus, long whichHead = -1);

	bool getStatusBuffer(std::string& statusBuffer, long whichHead = -1);

	bool isTesterReady(long whichHead = -1);

	bool isHeadPowered(long whichHead = -1);

	bool isProgramLoaded(long whichHead = -1);

	bool isCadenceLoaded(long whichHead = -1);

	bool isEnvisionLoaded(long whichHead = -1);

	bool isProgramRunning(long whichHead = -1);

	inline long exitStatus(void) { return 0; }

	inline long getHead(void) { return (long) head(-1); }

	bool load(const std::string& pathAndProg, bool display, std::string& progLoaded, long whichHead = -1);

	bool getProgramPath(std::string& pathAndProg, long whichHead = -1);
	bool getStartTime(std::string& startTime, long whichHead = -1);
	bool getDisplay(std::string& display, long whichHead = -1);
	bool getNicLtxHome(std::string& nic, long whichHead = -1);

	// The following functions provide the loop back interface needed to
	// correctly access all test heads when setting/retrieving such info.

protected:

	// We protect anything that curi can access as the last thing wanted
	// is some other process using this interface to control the tester.
	// Instead,they should use the userApi callback interface.
	// 
	friend class CcuriRobotIF;

    void showRuntime( const _TIMEVAL_& runTime)
    {
        int hrs = runTime.tv_sec / 3600;
        int mins = ((runTime.tv_sec % 3600) / 60);
        int secs = runTime.tv_sec %60;

        int msec = runTime.tv_usec / 1000;

        int usec = runTime.tv_usec % 1000;

        debugOut("\t\tRan For : ");
        if (hrs) debugOut() << hrs << " hours ";
        if (mins) debugOut() << mins << " minutes ";
        if (secs) debugOut() << secs << " seconds ";
        if (msec) debugOut() << msec << " ms ";
        if (usec) debugOut() << usec << " us ";
        debugOut() << std::endl;
    }


	bool clearAlarm(const std::string &alarmReference);
	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);
	bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string &alarmStr, long alarmID, std::string &alarmReply, const _TIMEVAL_ &alarmTime);
	bool onRobotCondition(const std::string &condition);
	bool startActiveSites(std::vector<START_ACTION> &startAction, const std::vector<int> &xCoOrd, const std::vector<int> &yCoOrd, const std::vector<int> &zCoOrd, std::vector<long> &deviceNumber, const i2iMap& sa);
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

	friend class CfaTestHead;

	inline bool notifyShutdownTestHead(unsigned long whichTestHead) {
		return m_shutdownHead.push(whichTestHead);
	}

private:

	long head(long headSeed);

	CtesterAccess& getTesterAccess(void);
	bool run(long userID, void *pUserData);
	void stopRequestedEvent(long userID, void *pUserData);

	void programRunDone(long headID, const int array_size, int site[], int serial[], int sw_bin[],
		int hw_bin[], int pass[], unsigned long dsp_status);

	bool processFaProcCommand(SOCK_IPC *socketId);
	bool shutdownFaProcListener(void);

	bool isFaServer(void);

	void onExitSignal(const siginfo_t& sigInfo);

	void shutdownServer(void);
};




#define _FAPROC_TESTER_API_HEADER_INCLUDED_
#endif // _FAPROC_TESTER_API_HEADER_INCLUDED_

