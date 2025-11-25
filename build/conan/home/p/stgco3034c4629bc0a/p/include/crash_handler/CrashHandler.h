#pragma once

#include <deque>
#include <mutex>
#include <map>
#include <vector>
#include <mutex>
#include <thread>
#include <set>

// Forward declarations

namespace stgcore {
namespace CommUtils {
    class CrashHandler
    {

        struct actionHistory
        {
            std::string actionText;
            std::string timeStamp;
        };

    public:
        /**
             * To be enabled the crash logger requires both an entry in the options.cfg
             * file, and to be locally enabled in a tool through enableReporting(true).
             *
             * Example usage:
             * @code
             * // CRASH HANDLER REPORT SETUP
             * stgcore::CommUtils::CrashHandler::getInstance()->enableReporting(true);
             * stgcore::CommUtils::CrashHandler::getInstance()->setToolName("TestTool");
             * stgcore::CommUtils::CrashHandler::getInstance()->setUserName(getenv("LOGNAME"));
             * stgcore::CommUtils::CrashHandler::getInstance()->setHostName(getenv("HOSTNAME"));
             *
             * stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - startup request");
             * @endcode
             *
             * @return Instance of the CrashHandler
             */
        static CrashHandler* getInstance();

        virtual ~CrashHandler();

        void addAction(const std::string& actionText);
        void dumpCrashLog(void* callerAddress);

        void enableCrashReporting(bool enable);
        bool isCrashReportingEnabled() const { return m_iniEnableCrashLogs; }

        void enableCoreDumps(bool enable);
        bool isCoreDumpEnabled() const { return m_iniEnableCoreDumps; }

        std::string timeStamp();

        // GETTERS, SETTERS
        void setExitOnCrash(bool exitOnCrash);
        bool getExitOnCrash() const { return m_exitOnCrash; }

        void         setActionHistorySize(unsigned int maxSize);
        unsigned int getActionHistorySize() const { return m_actionHistorySize; }

        void        setCrashLogPath(const std::string& path);
        std::string getCrashLogPath() const { return m_crashDirectory; }

        void        setToolName(const std::string& name);
        std::string getToolName() const { return m_toolName; }

        void        setTesterName(const std::string& name);
        std::string getTesterName() const { return m_testerName; }

        void        setApplicationName(const std::string& name);
        std::string getApplicationName() const { return m_applicationName; }

        void        setDebuggerType(const std::string& name);
        std::string getDebuggerType() const { return m_debuggerType; }

        void setActionListSharing(bool ActionListSharing);
        bool getActionListSharing() const { return (m_enableActionListSharing && m_iniWriteActionsRealtime); }

        void registerOtherActions(const std::string& processName);

        std::string getLastLogPath();

        bool ftpCrashLogs(const std::string& filePath);

    protected:
    private:
        // Private Constructor
        CrashHandler();
        // Stop the compiler generating methods that copy the object
        CrashHandler(CrashHandler const& copy);            // Not Implemented
        CrashHandler& operator=(CrashHandler const& copy); // Not Implemented

        void startRecursiveCheck();
        void endRecursiveCheck();

        void        cleanUp();
        void        uploadCrashLogs();
        void        readConfigFile();
        bool        convertToBool(const char* value);
        void        saveActionToDisk();
        std::thread m_ftpThread;

        std::recursive_mutex m_mutex;
        bool                 m_recursiveCheck;
        // INI file settings
        bool        m_iniEnableCrashLogs;
        bool        m_iniEnableCoreDumps;
        bool        m_iniEnableScreenshots;
        bool        m_iniWriteActionsRealtime;
        std::string m_iniFtpSite;
        std::string m_iniFtpUsername;
        std::string m_iniFtpPassword;
        std::string m_iniFtpDirectory;

        bool                            m_enableActionListSharing;
        bool                            m_exitOnCrash;
        unsigned int                    m_actionHistorySize;
        pid_t                           m_pid;
        std::string                     m_testerName;
        std::string                     m_applicationName;
        std::string                     m_debuggerType;
        std::string                     m_toolName;
        std::string                     m_filePrefix;
        std::string                     m_actionFilePrefix;
        std::string                     m_crashDirectory;
        std::string                     m_currentWorkingPath;
        std::map<long int, std::string> m_tmpFileMap;
        std::vector<std::string>        m_lookForActionList;
        std::deque<actionHistory>       m_actionHistory;
        std::string                     m_lastLog;
        std::set<std::string>           packages;
    };
}
}
