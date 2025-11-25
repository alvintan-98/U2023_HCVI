
#pragma once

// This is a compatibility class for legacy famodules.
//
// This should not be used for any other purpose

#include "EvxaDefs.h"
#include <string>

class envDbgData;

namespace LTXC { namespace Uxi { class UxiManager; }}

inline namespace FAMODULE // prevent symbol name conflicts with libevxa if that happens to get linked in
{
class TestheadConnection {
private:
    TestheadConnection() = delete;
    TestheadConnection(const TestheadConnection&);

    LTXC::Uxi::UxiManager& managerRef;

    LTXC::Uxi::UxiManager& manager();

    mutable EVXAStatus m_status;  // Global status returned by getStatus.
    mutable std::string m_statusBuffer;

public:
    TestheadConnection(LTXC::Uxi::UxiManager& manager);
    ~TestheadConnection();

    // Methods for connection.
    EVXAStatus reconnect(int numTrys = 1, int interval = 0);
    int getSocketId() const;
    void setTimeout(int time);
    
    // Methods for data members.
    const char *getName() const;
    int getHead() const;    

    // Methods to check tester.
    int isTesterReady() const;
    int isHeadPowered() const;
    int isProgramLoaded() const;
    int isCadenceLoaded() const;
    int isEnvisionLoaded() const;
    int isTesterLoaded() const;
    int isProgramRunning() const;
    int isLedRunning() const;
    int isGemRunning() const;
    int isScmSupported( char *iu_name) ;
	// Diamond remote interface helpers
	int dmdIsConnectionProcedureFinished();

    // For tester digital subsystem information
    int getDigitalHdwBaseline() const;
    
    // Methods for tester information.
    const char *getTesterRevision(int = 0) const;
    const char *getTesterBuildNumber() const;

    const char *getTcType() const;
    const char *getTcStatus() const;
    TC_STATUS *getTcStatusStruct() const;
    const char *getNicLtxhome() const;
    const long getTesterHostid() const;
    
    // Methods for user info.
    const char *getUserInfo() const;
    const char *getProgramName() const;
    const char *getProgramPath() const;
    EVXAStatus    setProgramPath(const char *path);
    const char *getUserName() const;
    const char *getUserId() const;
    const char *getStartTime() const;
    const char *getDisplay() const;

    // Methods for tester actions.
    EVXAStatus haltTc();
    EVXAStatus faultTc() const;
    EVXAStatus rebootTc();
    EVXAStatus restartTester(const char *options, const char *logFile = 0);
    EVXAStatus restartTesterIMAModulesOnly(const char *options, const char *logFile = 0);
    EVXAStatus connectFaprocToModules();
    EVXAStatus executeCmd(unsigned short dest, unsigned short cmd);
    EVXAStatus sendCmd(unsigned short dest, unsigned short cmd, 
                       EVXA_ULONG cmdsts, void *data,
                       int datalen, int verbose);
    EVXAStatus powerHdwr(POWER_HDWR option);

    // Methods for stream manipulation.
    EVXAStatus addClient(char *clientName,
                         EV_IO_TYPE ioType,
                         EV_IO_FLUSH flushType = DFLT_FLUSH,
                         EVXA_ULONG streamList = DFLT_STRM,
                         char *absPath = 0,
                         const char displayName[] = ":0.0");
    EVXAStatus deleteClient(char *clientName, EV_IO_TYPE ioType);
    int checkForClient(char *clientName, EV_IO_TYPE ioType);
    EVXAStatus getClient(int index,
                         char *clientName,
                         EV_IO_TYPE *ioType,
                         EV_IO_FLUSH *flushType,
                         EVXA_ULONG *streamList,
                         char *absPath = 0,
                         EVXA_LONG* the_pid = 0 ) const;
    EVXAStatus addStreams(char *clientName,
                          EV_IO_TYPE ioType,
                          EVXA_ULONG streamList);
    EVXAStatus deleteStreams(char *clientName,
                             EV_IO_TYPE ioType,
                             EVXA_ULONG streamList);
    EVXAStatus setStreams(char *clientName,
                          EV_IO_TYPE ioType,
                          EVXA_ULONG streamList = DFLT_STRM);
    EVXA_ULONG getStreams(char *clientName, EV_IO_TYPE ioType) const;
    EVXAStatus setStreamLock(char *clientName,
                          EV_IO_TYPE ioType,
                          boolean lock = false);
    boolean getStreamLock(char *clientName, EV_IO_TYPE ioType) const;
    int getNumDataviewerClients() const;
    int getNumClients() const;

    // //Methods to support I/O using streams. Callers need to allocate reply char buffer.    
    EVXAStatus readln(const char *prompt, const int reply_size, char *reply);
    EVXAStatus writeln(EVXA_ULONG streamList, const char *format, ...);
    EVXAStatus writestr(EVXA_ULONG streamList, const char* str);
    
    // // Misc methods.
    EVXAStatus setOperationMode(EVX_OPERATION_MODE mode);

    // // Methods for status.
    EVXAStatus getStatus() const;
    const char *getStatusBuffer() const;
    EVXAStatus clearStatus();

    EVXA_LONG getClientPid( char* the_client, EV_IO_TYPE the_io_type ) const;
    void partialpowerup();
};

} // namespace FAMODULE