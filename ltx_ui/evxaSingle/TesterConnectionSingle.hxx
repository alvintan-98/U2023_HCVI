//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// TesterConnectionSingle.hxx  --
//
//     This class represents an enVision++ Tester Connection.
//
//     The connection to the tester is established implicitly in the
//     constructor and should be verified after construction.  The
//     connection to the tester is terminated implicitly in the
//     destructor.
//
//     Methods are provided to get information about the tester, get
//     information about the current status of the connection, get the
//     status of commands sent to the tester, and perform actions that
//     affect the entire tester.
//
//////////////////////////////////////////////////////////////////////
#ifndef TESTERCONNECTIONSingle_HXX
#define TESTERCONNECTIONSingle_HXX

#include "EVXASingle.hxx"
#include "../evxa/tcStatus.hxx"

class ConnectionImplSingle;
class TestheadConnectionSingle;

class TesterConnectionSingle {
    friend class TestheadConnectionSingle;
    
private:
    TesterConnectionSingle();
    TesterConnectionSingle& operator= (const TesterConnectionSingle&);

    ConnectionImplSingle *d_impl;

public:
    TesterConnectionSingle(const char *testerName, int timeout = 20);
    TesterConnectionSingle(const TesterConnectionSingle&);
    virtual ~TesterConnectionSingle();

    // Methods for connection.
    EVXAStatus reconnect(int numTrys = 1, int interval = 0);
    void setTimeout(int time);
    // Methods to check tester.
    int isTesterReady(int /*head*/) const;
    int isHeadPowered(int /*head*/) const;
    int isProgramLoaded(int /*head*/) const;
    int isEnvisionLoaded(int /*head*/) const;
    int isProgramRunning(int /*head*/) const;
    
    // Methods for tester information.
    const char *getTesterRevision(int getBuildNumber = 0) const;
    const char *getTcStatus(int /*head*/) const;
    TC_STATUS *getTcStatusStruct(int /*head*/) const;

    // Methods for user info.
    const char *getUserInfo(int /*head*/) const;
    const char *getProgramName(int /*head*/) const;
    const char *getProgramPath(int /*head*/) const;
    const char *getUserName(int /*head*/) const;
    const char *getUserId(int /*head*/) const;
    const char *getStartTime(int /*head*/) const;
    const char *getDisplay(int /*head*/) const;

    // Methods for tester actions.
    EVXAStatus haltTc() const;
    EVXAStatus faultTc() const;
    EVXAStatus rebootTc();
    EVXAStatus executeCmd(unsigned short dest, unsigned short cmd);
    EVXAStatus sendCmd(unsigned short dest, unsigned short cmd, 
                       EVXA_ULONG cmdsts, void *data,
                       int datalen, int verbose);

    // Misc methods.
    EVXAStatus setOperationMode(EVX_OPERATION_MODE mode, int /*head*/);

    // Methods for status.
    EVXAStatus getStatus() const;
    const char *getStatusBuffer() const;
    EVXAStatus clearStatus();

    //Methods for IMA
    void setModuleId(int ID);
    
};  // TesterConnectionSingle

#endif


