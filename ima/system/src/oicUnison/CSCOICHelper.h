#ifndef  _CSC_OIC_HELPER_H_

#include <vector>
#include <map>
#include "evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "IMASysConfig.h"


//#define LOG_EVXA 1

class wxDialog;
class BasicEvxioStreamClient;
namespace CSC {
namespace OIC {

namespace Helper {

typedef enum {
	RunStarted = 0, ///< Test program execution started.
	RunCompleted,   ///< Test program execution successfully completed.
	RunStopped, ///< Test program execution stopped.
	RunPaused,  	///< Test program execution paused.
	RunContinued,   ///< Test program execution continued.
	RunError,   	///< Test program execution terminated with error.
} RunStatus;

typedef enum {
	WaferStart = 0, ///< OICU recived program wafer start notification.
	WaferEnd        ///< OICU recived program wafer end notification.
} WaferStatus;

typedef enum {
	Unloaded = 0,
	Disabled,
	Selected,
} SiteState;

typedef enum {
	FromExternal = 0,
	FromStop,
	ForFocusCal
} ResetInitiated;

	EVXAStatus connect_1(const char* testerName,std::string& error);
	bool createThread_for_Connect(const char* testerName);
	void* asyncConnect(void* arg);

	EVXAStatus connect(const char* testerName, std::string& error);
	EVXAStatus reconnect(const char* testerName, std::string& error);
	bool createProcessThread();
	void* asyncHandlerEVXA(void* arg);
	void disconnect();
	void serverLoop();
	bool main_serverLoop();
	EVXAStatus start(std::string& error);
	EVXAStatus pauseRun(std::string& error);
	EVXAStatus resumeRun(bool stop, std::string& error);
	EVXAStatus requestStop(std::string& error);

	void handleEndOfStop();
	void handleRunPaused();
	void handleRunResumed();

	EVXAStatus Unload();

	bool RestartLauncherIfNeeded(); // 151889 MEM 2014-04-01 
	bool ForceClosing(); // 151889 MEM 2014-04-01
	bool isTesterReadyHandled();
	bool isTesterRestarted();
	void Init();

	unsigned int getTestheadCount();
	EVXAStatus connectToImaServ();
	void disconnectFromImaServ();
	bool isIma();
	// both funcs below return empty str if !isIma()
	std::string getModuleTesterPath(const int id);
	std::string getHostTesterPath();
	unsigned int getNumberOfModules();
    std::vector<std::string> getModuleTesterNames();

	void SetNumofSites();
	unsigned int GetNumSitesPerTH();
	unsigned int GetThFromSite(unsigned int site);


	EVXAStatus getEnabledDisabledSites(std::vector<unsigned int>& sitesEnabled,
									   std::vector<unsigned int>& sitesDisabled,
									   std::vector<unsigned int>& sitesUnloaded);


	EVXAStatus enableSites(const std::vector<unsigned int>& siteNumbers,std::string& error);
	EVXAStatus disableSites(const std::vector<unsigned int>& siteNumbers,std::string& error);

	EVXAStatus GetEnbDisSites(
					   std::vector< std::map<unsigned int,SiteState> >& siteStatusByTh,
					   std::map<unsigned int,SiteState>& siteStatusMix, bool bNeedMix = false);


	EVXAStatus getLoadedProgram(std::string& prog_name);

	void SetAllStreams();

	bool HandleCwdStatus(EVXAStatus status);
	void HandleErrorStatus(EVXAStatus status, std::string error);

	void HandleDialogErrorStatus(wxDialog* pDlg, EVXAStatus status, std::string error);

	int verify_commandline_for_envif( char* args[], int* args_index,
										 int max_args, char** envif_args,
										 int envif_args_index );
	bool parse_command_line(int argc, char* argv[], std::string& loadPath);
	void GetTesterName(std::string& hostName);
	void CleaUnknownArgs();

	bool printHelp();

	int parse_progress_message(const char *msg, char **parsed_msg);
	void UpdateProgressBar(const char *msg1, const char *msg2);

	std::string getDefaultFileSpec(const std::string& jobName,
										   const std::string& lotId);


	bool IsTesterAttached();
	void SetTesterAttached(bool bAttached);

	bool IsConnectToImaServer();

	TestExecType GetTypeFromExt(const char* pExt);
	void SetDatalogFilter(EVX_Filter filter);

    bool createErrorProcessingThread(BasicEvxioStreamClient* pBasicEvxioStreamClient);
    void* ErrorProcessingThread(void* arg);

    bool createWaitForNotificationDuringUnloadThread();
    void* WaitForNotificationDuringUnloadThread(void* arg);
    void DeleteWaitForNotificationDuringUnloadThread();

	extern unsigned int testheadCount;
	extern int numOfSites;
	extern TestExecType type;
	extern int MissingInt;
	extern bool bTesterReady;

	extern int num_unknown_args;
	extern char** unknown_args;

	extern std::string launcher_commands;// 151889 MEM 2014-04-01 
    extern std::string tpra_file;
	extern bool bForceClosing; // 151889 
	extern int isIMA;
	extern std::string connectError;
	extern bool m_bFrameClosing;
	extern int m_RobStartCount;
	extern CSC::OIC::Helper::RunStatus m_runStatus;
	extern bool m_bShowUnloaded;
	extern int m_iSiteResColCount;
	extern ResetInitiated m_eResetType;
	extern bool m_TesterExist;
	extern CSC::OIC::Helper::WaferStatus m_waferStatus;
	extern IMASysConfig sysConfig;
}

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_HELPER_H_
#endif //_CSC_OIC_HELPER_H_
