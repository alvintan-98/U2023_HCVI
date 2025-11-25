#pragma once

#include <Unison.h>
#include <UTL_ModDemod.h>
#include "SetupFile.h"
#include <vector>
#include<map>
#include <queue>

namespace UTL {
    namespace APPS {

std::vector<std::string> split(std::string text);
std::vector<std::string> split(std::string text, char delimiter);

class UnisonLogger
{

    public:
    UnisonLogger();
    ~UnisonLogger();

    void LogData(std::string Tag, FloatS1D &Data);
    void LogMessage(std::string Message);

    void WriteLogFiles(std::string FileName);
    void ReadLogFiles(std::string FileName);

    std::vector<std::string> GetLogMessages();
    std::map<std::string, FloatS1D> GetLogData();

    private:
    std::vector<std::string> m_logMessages;
    std::map<std::string, FloatS1D> m_logData;

    void AddDataFile(std::string FileName, FloatS1D &Data, UTL::APPS::SetupFileWrite &fileHandle);
    void AddMessageFile( std::string FileName, std::vector<std::string>  Messages, UTL::APPS::SetupFileWrite &fileHandle);

};

class LogEntry
{
    public:
        LogEntry(std::queue<std::string> &logs, std::map<std::string, FloatS1D> &plotData, int verboseLevel);
        LogEntry(std::queue<LogEntry> &logs);
        LogEntry(std::string message, std::vector<FloatS1D> plotData, int verboseLevel);
        
        void PlayMessage();

        std::vector<LogEntry> GetLogs() { return m_lowerLevelLogs; };
    
    private:
        int m_verboseLevel;
        std::string m_message;
        FloatS1D m_plotData;
        std::vector<LogEntry> m_lowerLevelLogs;

        int ParseVerboseLevel(std::string message);
};


class CalLogger
{

    public:
    CalLogger(bool EnableLog);

    void LogMessage(const StringS &LogMessage, int VerboseLvl=1);

    void LogData(const StringS &PlotName, const StringS& TagName, FloatS1D &Data, int VerboseLvl=1);
    void LogData(const StringS &PlotName, const StringS& TagName, FloatM1D &Data, int VerboseLvl=1);

    void WriteLogFiles();
    std::vector<LogEntry> ReadLogFiles(const StringS &FileName);

    private:
        UnisonLogger m_log;
        bool m_enableLog;
};
    }; //APPS
}; //UTL