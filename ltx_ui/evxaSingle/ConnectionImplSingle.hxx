//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ConnectionImplSingle.hxx  --  This class holds all of the private member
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
#ifndef CONNECTIONIMPLSINGLE_HXX
#define CONNECTIONIMPLSINGLE_HXX

#include <signal.h>
#include "EVXASingle.hxx"
#include "classlib/hstring.hxx"
#include "mtplib/nicif_client.hxx"
#include "mtplib/eal_client.hxx"
#include "../evxa/EVXA_Structs.hxx"
#include "../evxa/tcStatus.hxx"


class SOCK_IPC;
class EVXAInternalStatusSingle;
class EVXIO_CLIENT;

class ConnectionImplSingle
{
private:
    ConnectionImplSingle();
    ConnectionImplSingle& operator= (const ConnectionImplSingle&);

    void init();
    std::string getBuildVersion();

public:
    ConnectionImplSingle(const char *testerName, int timeout, int head = NO_HEAD);
    ConnectionImplSingle(const ConnectionImplSingle& cxn, int timeout, int head = NO_HEAD);
    ConnectionImplSingle(const ConnectionImplSingle& cxn);
    ~ConnectionImplSingle();
    // Methods for connections.
    EVXAStatus doConnect();
    EVXAStatus reconnect(int numTrys = 1, int interval = 0);

    // Methods to check tester.
    int isTesterReady();
    int isHeadPowered(int head);
    int does_scm_support_iu(int head, char *iu_name);
    int isProgramLoaded();
#ifdef UNUSED_CADENCE
    int isCadenceLoaded();
#endif // UNUSED_CADENCE
    int isEnvisionLoaded();
    int isTesterLoaded();
    int isProgramRunning();
    int isLedRunning();
    int isGemRunning();

    // Methods for tester info.
    const char *getTesterRevision(int = 0);
    const char *getTesterBuildNumber();
#ifdef UNUSED_CADENCE
    const char *getTcType(int head);
#endif // UNUSED_CADENCE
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

    // Misc methods.
    int holdNotificationSocket(SOCK_IPC *notificationSocket);
    void dropNotificationSocket(int index);
    EVXAStatus setOperationMode(EVX_OPERATION_MODE mode);
    EVXAStatus executeCmd(unsigned short dest, unsigned short cmd);
    EVXAStatus sendCmd(unsigned short dest, unsigned short cmd, 
                       EVXA_ULONG cmdsts, void *data,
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
    void setTimeout(int time);
    void ta_printer(char *printer);
    void ta_status_cmdf(CMDF_STATUS *cmdf_status);
    void ta_status_debug(DEBUG_STATUS *debug_status);
    void ta_status_printer(PRINTER_STATUS *printer_status);
    void ta_set_timeout(int time);
    

    // Inline methods to get often used data.
    SOCK_IPC *socket() { return (s_socket[d_head]); }
    NICIF_CLIENT *nicif() { return (d_nicif);}
    EVXIO_CLIENT *evxio() { return (d_evxioClient); }
    EAL_CLIENT *eal() { return (d_eal); }
    EVXAInternalStatusSingle *status() { return (d_status); }

    //Methods for IMA
    void setModuleId(int ID);

    // Member data.
    SOCK_IPC *s_socket[3];
    SOCK_IPC *saved_socket[3];
    int s_connectionCount[3];
    SOCK_IPC *s_notificationSocket[64];
    int s_notificationSocketCount;

    const char *s_defaultLogFile;
    HString d_name;
    int d_timeout;
    int d_head;

    NICIF_CLIENT *d_nicif;
    EVXIO_CLIENT *d_evxioClient;
    EAL_CLIENT *d_eal;
    
    EVXAInternalStatusSingle *d_status;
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

    EVXA_ULONG d_debugOutput;
    INT d_syntax_check_only;

    int d_inReconnect;

    int m_Id;
    
}; // ConnectionImplSingle

#endif






