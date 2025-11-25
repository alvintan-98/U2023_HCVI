//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// EVXA.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EVXA_HXX
#define EVXA_HXX

#include <evxa/EVX_Types.hxx>

extern	bool	LtxSoftwareUnitTest;

class EVXA_i;

class EVXA {
private:
    static EVXA_i *s_this;

public:
    EVXA();
    ~EVXA();

    enum EVXAStatus {
        OK = 0,
        UNKNOWN_COMMAND = 1,
        BAD_REPLY = 2,
        BAD_TC_DATA = 3,
        BAD_INDEX = 4,
        NOT_EXIST = 5,
        NO_NICIF = 6,
        CONNECT_NOT_ALLOW = 7,
        CONNECTION_TIMEDOUT = 8,
        CONNECTION_RESET = 9,
        DEBUG_SESSION = 10,
        FILE_NOT_OPEN = 11,
        ILLEGAL_VAL = 12,
        BAD_STATUS = 13,
        MULT_PROGS = 14,
        NEED_STRUCTURE = 15,
        LOAD_FAILED = 16,
        PROGRAM_LOADED = 17,
        NO_PROGRAM_LOADED = 18,
        SAVE_FAILED = 19,
        PROGRAM_RUNNING = 20,
        SET_SIGHANDLER_ERR = 21,
        TC_IS_BOOTING = 22,
        TC_IS_BUSY = 23,
        TC_IS_DOWN = 24,
        MODEVAR_NO_EXIST = 25,
        UNIX_ERR = 26,
        EVXIO_ERR = 27,
        FILE_NOT_FOUND = 28,
        FILE_NOT_EXECUTABLE = 29,
        FORK_FAILED = 30,
        RECONNECT_FAILED = 31,
        NO_LTXHOME = 32,
        UNKNOWN_TOOL = 33,
        NO_WINDOW_ID = 34,
        OBJECT_DOWN = 35,
        NO_ENVIF = 36,
        NAME_TOO_LONG = 37,
        ILLEGAL_NULL_PTR = 38,
        OUT_OF_MEMORY = 39,
        NO_MV_NAME = 40,
        UNKNOWN_MV_TYPE = 41,
        NO_MODEVARS = 42,
        NO_MV_VALUE = 43,
        PARSE_ERROR = 44,
        MV_TYPE_MISMATCH = 45,
        INVALID_MV_DATA = 46,
        CANNOT_SET_ARRAY = 47,
        NO_LTX = 48,
        PUTENV_FAILED = 49,
        ILLEGAL_NOTIFICATION_SOCKET_ID = 50,
        NOTIFICATION_REGISTRATION_FAILED = 51,
        NOTIFICATION_UNREGISTRATION_FAILED = 52,
        EXPRESSION_REGISTRATION_FAILED = 53,
        EXPRESSION_UNREGISTRATION_FAILED = 54,
        OBJECT_REGISTRATION_FAILED = 55,
        OBJECT_UNREGISTRATION_FAILED = 56,
        CANNOT_APPEND_VAR = 57,
        KILL_FAILED = 58,
        OPEN_FAILED = 59,
        LOCKF_FAILED = 60,
        POPEN_FAILED = 61,
        UNLOAD_FAILED = 62,
        FILE_NOT_READABLE = 63,
        INVALID_PRINTER = 64,
        NO_PRINTER = 65,
        ILLEGAL_EXPR_VALUE = 66,
        ILLEGAL_EXPR_TYPE = 67,
        ILLEGAL_FAIL_ALARM = 68,
        ILLEGAL_SAMPLE = 69,
        NO_FILE_NAME = 70,
        FOPEN_FAILED = 71,
        SELECT_FAILED = 72,
        SYSTEM_FAILED = 73,
        NO_CLIENTS_CONNECTED = 74,
        NO_SUCH_CLIENT = 75,
        ILLEGAL_STREAM = 76,
        ILLEGAL_OBJECT = 77,
        TOO_FEW_ARGS = 78,
        TESTER_NOT_RESET = 79,
        TESTER_MEMORY_NOT_CLEARED = 80,
        UNKNOWN_DISPLAY_MODE_TYPE = 81,
        UNKNOWN_FILTER_TYPE = 82,
        BAD_CLIENT_NAME = 83,
        FILE_EXISTS = 84,
        BACKUP_OK = 85,
        BACKUP_FAILED = 86,
        NO_DATAVIEWER = 87,
        SUNTC_NOT_RUN = 88,
        ABORT_LOAD_FAILED = 89,
        PROGRAM_NOT_READY = 90,
        DMD_RI_NOT_CONNECTED = 91,
        DMD_RI_SOCKET_ERROR = 92,
        DMD_RI_CONNECTION_LOST = 93,
        DMD_RI_TEST_EXECUTIVE_ERROR = 94,
        DMD_RI_CONNECTION_REFUSED = 95,
		DMD_RI_HOST_RESOLVE_ERROR = 96,
        DMD_RI_FORK_ERROR = 97,
        DMD_RI_INVALID_ARGUMENT = 98,
        DMD_RI_UNKNOWN_ERROR = 99,
        CONNECTION_REFUSED = 100,
        IMA_CONFIGURATION_FAILED = 101,
        IMA_CHECK_VERSIONS_FAILED = 102,
        IMA_VERSIONS_INCOMPATIBLE = 103,
        IMA_UNABLE_GET_MOD_SW_VER = 104,
        IMA_CUR_VER_EMPTY = 105,
        IMA_STATE_NOTIF_THREAD_FAILED = 106,
        IMA_EVXIO_STREAMS_CLIENT_THREAD_FAILED = 107,
        IMA_DATALOG_FILTER_MISMATCH = 108,
        UNSUPPORTED_LEGACY_COMMAND = 109,
	START_BLOCKED = 110,
        COMMAND_NOTIFICATION_REGISTRATION_FAILED = 111,
        COMMAND_NOTIFICATION_UNREGISTRATION_FAILED = 112,
        LAST = 113
    };
    // When adding new status codes, be sure you also add the corresponding
    // name to the s_codeString[] array in EVXA.cxx!


    enum PATH_MODIFY {
        PATH_REPLACE = 0,
        PATH_APPEND,
        PATH_APPEND_ORIG,
        PATH_PREPEND
    };

    enum WAIT_MODE {
        NO_WAIT,
        WAIT
    };

    enum DISPLAY_MODE {
        NO_DISPLAY,
        DISPLAY
    };

    enum ON_OFF_TYPE {
        OFF = 0,
        ON
    };

    enum LOT_TYPE {
        SUBLOT = EVX_SUBLOT_SUMMARY,
        LOT    = EVX_LOT_SUMMARY
    };

    enum REPORT_TYPE {
        PARTIAL,
        FINAL
    };

    enum DEST_TYPE {
        IO,
        DISK_FILE,
        PRINTER
    };

    enum PAGE_FMT_TYPE {
        CONTINUOUS,
        PART_PER_PAGE
    };

    enum FAIL_ALARM_TYPE {
        FA_UNKNOWN,
        FA_ALL,
        FA_ONLY,
        FA_ANY,
        FA_NONE,
        FA_ALARM_OR_FAIL
    };

    enum CADENCE_FILTER {
        CF_OFF,
        CF_ON,
        CF_FAILS,
        CF_ALARMS,
        CF_FAILS_OR_ALARMS,
        CF_CUSTOM
    };

    enum EXPRESSION_TYPE {
        ET_UNKNOWN,
        ET_PATTERN,
        ET_NUMERIC
    };

    enum EXPRESSION_VAL {
        EV_UNDEFINED,
        EV_ALL,
        EV_EXPR
    };

    enum OPTION_TYPE {
        ALL = 0,
        CRATE,
        TESTHEAD
    };
    

    static EVXAStatus clearStatus();
    static const char *codeString(EVXAStatus code);
    static const char *getTesterType(const char *testerName, int testerDir = 1);
    static const char *getHeadType(const char *testerName, int head);
    static EVXAStatus initEnv(int force = 0);
    static const char *setXLtxhome(const char *releaseName,
                                   const char *testerType);
    static const char *setLtxhome(const char *releaseName,
                                  const char *testerType);
    static const char *setLtxhome(const char *releaseName,
                                  const char *testerType, 
                                  const char *buildNumber);
    static const char *getLtxhome();
    static const char *setLtxpath(const char *pathList,
                                  PATH_MODIFY mod = PATH_APPEND);
    static const char *getLtxpath();
    static const char *searchLtxpath(const char *file);
    static const char *getRevision(const int = 0);
    static const char *getBuildNumber();
    static EVXAStatus setEnvisionEnvironment(char *buildString);
    static EVXAStatus startTool(char *const argv[], pid_t* pid = 0);
    static EVXAStatus killTool(pid_t pid);
    static EVXAStatus restartTester(const char *testerName,
                                    const char *options,
                                    const char *logFile = 0);
    static EVXAStatus endTester(const char *testerName,
                                const char *options,
                                const char *logFile = 0);
    static EVXAStatus getStatus();
    static const char *getStatusBuffer();
    static char *getReleaseInfo(int full = 0);
    static int isEnvifRunning();
    static char *getApplicationName(char* testerName=NULL);
    static EVXAStatus getExitCode(const EVXA_ULONG exit_code);
};

typedef EVXA::EVXAStatus EVXAStatus;
typedef EVXA::PATH_MODIFY PATH_MODIFY;
typedef EVXA::ON_OFF_TYPE ON_OFF_TYPE;
typedef EVXA::WAIT_MODE WAIT_MODE;
typedef EVXA::DISPLAY_MODE DISPLAY_MODE;
typedef EVXA::LOT_TYPE LOT_TYPE;
typedef EVXA::REPORT_TYPE REPORT_TYPE;
typedef EVXA::DEST_TYPE DEST_TYPE;
typedef EVXA::PAGE_FMT_TYPE PAGE_FMT_TYPE;
typedef EVXA::FAIL_ALARM_TYPE FAIL_ALARM_TYPE;
typedef EVXA::CADENCE_FILTER CADENCE_FILTER;
typedef EVXA::EXPRESSION_TYPE EXPRESSION_TYPE;
typedef EVXA::EXPRESSION_VAL EXPRESSION_VAL;

#endif
