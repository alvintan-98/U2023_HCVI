//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ConnectionImpl.hxx  --  This class holds all of the private member
//                         data and methods for a tester connection class
//                         implementation.  The TesterConnection class
//                         accesses these members through it's data
//                         member, d_cxn.
//
// Revision History:
//
// 02-04-25  ming       ALIGNMENT project: Removed MODEV related stuff.
// 01-10-10  ming       LTXun17586: Added getTcType()
// 98-03-05  Shah Alam  Added method to fix data alignment problems
//
//////////////////////////////////////////////////////////////////////
#ifndef CONNECTIONIMPL_HXX
#define CONNECTIONIMPL_HXX

#include <signal.h>
#include <vector>
#include "EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "classlib/hstring.hxx"
#include "mtplib/nicif_client.hxx"
#include "mtplib/eal_client.hxx"
#include "EVXA_Structs.hxx"
#include "tcStatus.hxx"


class e_TesterConnection;	// forward declaration
class e_TestheadConnection;	// forward declaration


class SOCK_IPC;
class EVXAInternalStatus;
class EVXIO_CLIENT;
class TesterConnectionSingle;
class TestheadConnectionSingle;

class ConnectionImpl
{
private:
    ConnectionImpl();
    ConnectionImpl& operator= (const ConnectionImpl&);

    void init();

public:
	// Constructors used for Unison (UTL) testers
    ConnectionImpl(const char *testerName, int timeout, int head = NO_HEAD);
    ConnectionImpl(const ConnectionImpl& cxn, int timeout, int head = NO_HEAD);
    ConnectionImpl(const ConnectionImpl& cxn);

	// Constructor used for Diamond (DMD) testers
	ConnectionImpl(const char *hostName, bool bStartExe = false, bool bConnectParser = false);

    ~ConnectionImpl();

    // Methods for connections.
    EVXAStatus doConnect();
    EVXAStatus reconnect(int numTrys = 1, int interval = 0);

    // Methods to check tester.
    int isTesterReady();
    int isHeadPowered(int head);
    int does_scm_support_iu(int head, char *iu_name);
    int isProgramLoaded();

    int isEnvisionLoaded();
    int isTesterLoaded();
    int isProgramRunning();
    int isLedRunning();
    int isGemRunning();

 
    // Methods for tester info.
    const char *getTesterRevision(int = 0);
    int         getTesterVersion(); // get tester version as an int
    int         getTesterBuildNumberCached(); // get the cached tester build number as an int
    const char *getTesterBuildNumber();
    const long  get_TesterHostId();
    const char *getNicLtxhome();

    const char *getTcStatus(int head);
    TC_STATUS *getTcStatusStruct(int head);

    // Methods for digital subsystem info
    int getDigitalHdwBaseline();
    
    // Methods for user info.
    const char *getUserInfo();
    const char *getProgramName();
    const char *getProgramPath();
    EVXAStatus    setProgramPath(const char *path);
    const char *getUserName();
    const char *getUserId();
    const char *getStartTime();
    const char *getDisplay();

    // Methods for restartTester.
    EVXAStatus restartTester(const char *options, const char *logFile = 0);

    EVXAStatus lockFile(int fd, const char *filename);
    // Misc methods.
    int holdNotificationSocket(SOCK_IPC *notificationSocket);
    void dropNotificationSocket(int index);
    int holdCmdNotificationSocket(SOCK_IPC *notificationSocket);
    void dropCmdNotificationSocket(int index);
    EVXAStatus setOperationMode(EVX_OPERATION_MODE mode);
    EVXAStatus executeCmd(unsigned short dest, unsigned short cmd);
    EVXAStatus sendCmd(unsigned short dest, unsigned short cmd, 
                       unsigned int cmdsts, void *data,
                       int datalen, int verbose);

    // Methods for status.
    int ok();
    EVXAStatus getStatus();
    const char *getStatusBuffer();
    EVXAStatus clearStatus();
    void connectionStatus();
 
    // Misc Cadence methods (implemented in ConnectionImplMisc.cxx)
    void printer(char *printer);
    BOOL printer_legal(char *name);
    VOID get_default_printer (TEXT *buf, INT bufsize);
    void statusCmdf(CMDF_STATUS *status);
    void statusDebug(DEBUG_STATUS *status);
    void statusPrinter(PRINTER_STATUS *status);
    void dbgEnd();
    void setTimeout(int time);
    void ta_printer(char *printer);
    void ta_status_cmdf(CMDF_STATUS *cmdf_status);
    void ta_status_debug(DEBUG_STATUS *debug_status);
    void ta_status_printer(PRINTER_STATUS *printer_status);
    void ta_set_timeout(int time);
    
    // Ima support methods
    EVXAStatus createTesterConnectionSingleObjs(const char *testerName, int timeout = 20);
    EVXAStatus createTestheadConnectionSingleObjs(const char *testerName, int head = 1, int timeout = 20);
//	EVXAStatus createTestheadConnectionSingleObjs(const char *hostName, bool bStartExe = false, bool bConnectParser = false);
//    void deleteTesterConnectionSingle();
//    void deleteTestheadConnectionSingle();
//    TestheadConnectionSingle* getTestheadConnectionSingle(unsigned int indexSingle);

    // Inline methods to get often used data.
    SOCK_IPC *socket() { return (s_socket[d_head]); }
    NICIF_CLIENT *nicif() { return (d_nicif);}
    EVXIO_CLIENT *evxio() { return (d_evxioClient); }
    EAL_CLIENT *eal() { return (d_eal); }
    EVXAInternalStatus *status() { return (d_status); }


    // Member data.
    static SOCK_IPC *s_socket[];
    static SOCK_IPC *saved_socket[];
    static int s_connectionCount[];
    static SOCK_IPC *s_notificationSocket[];
    static int s_notificationSocketCount;
    static SOCK_IPC *c_notificationSocket[];
    static int c_notificationSocketCount;

    static const char *s_defaultLogFile;

    HString d_name;
    int d_timeout;
    int d_head;

    NICIF_CLIENT *d_nicif;
    EVXIO_CLIENT *d_evxioClient;
    EAL_CLIENT *d_eal;
    
    EVXAInternalStatus *d_status;
    STS d_sts;

    IPC_MSG d_msg;

    HString d_testerRevision;
    HString d_tcStatus;
    HString d_tcType;
    TC_STATUS *d_tcStatusStruct;
    
    HString d_userInfo;
    HString d_programName;
    HString d_programPath;
    HString d_userName;
    HString d_userId;
    HString d_startTime;
    HString d_display;
    HString d_nicLtxhome;

    unsigned int d_debugOutput;
    INT d_syntax_check_only;

    int d_inReconnect;

    bool m_bIMA;
    bool m_isTesterSinglesCreated;
    bool m_isTestheadSinglesCreated;
    bool m_isSemaphoreControlCreated;

    HString m_hostName;
    static std::string s_testerVersionString;
    static int s_testerVersion;
    static int s_testerBuildNumber;

private:
    std::string getBuildVersion();
    void updateTesterVersion();
    
//    std::vector<TesterConnectionSingle*> m_TesterConnectionSingleVec;
//    std::vector<TestheadConnectionSingle*> m_TestheadConnectionSingleVec;

}; // ConnectionImplTestExecUtl

#endif






