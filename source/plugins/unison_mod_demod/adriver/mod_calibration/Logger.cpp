#include "Logger.h"
#include "SetupFile.h"
#include <sstream>

namespace UTL {
    namespace APPS {


//free helper functions, do NOT put inside class, decreases encapsulation
std::vector<std::string> split(std::string text) {
    std::string line;
    std::vector<std::string> vec;
    std::stringstream splitter(text);
    while(std::getline(splitter, line)) {
        vec.push_back(line);
    }
    return vec;
}

std::vector<std::string> split(std::string text, char delimiter) {
    std::string line;
    std::vector<std::string> vec;
    std::stringstream splitter(text);
    while(std::getline(splitter, line, delimiter)) {
        vec.push_back(line);
    }
    return vec;
}



UnisonLogger::UnisonLogger()
{
}

UnisonLogger::~UnisonLogger()
{
}

void UnisonLogger::LogData(std::string Tag, FloatS1D &Data)
{
    m_logData[static_cast<std::string>(Tag)] = Data;
}

void UnisonLogger::LogMessage(std::string Message)
{
    m_logMessages.push_back(Message);
}

void UnisonLogger::WriteLogFiles(std::string FileName)
{
    UTL::APPS::SetupFileWrite newFile;
    newFile.CreateFile(static_cast<std::string>(FileName) + ".zip");

    for(auto data : m_logData){
        AddDataFile(data.first, data.second, newFile);
    }
    
    std::vector<std::string> dataFiles;
    std::string filesList("data_files_inventory.txt");
    for(auto data : m_logData){
        dataFiles.push_back(data.first+".bin");
    }
    AddMessageFile(filesList, dataFiles, newFile);
    
    std::string fname("message_log.txt");
    AddMessageFile(fname, m_logMessages, newFile);
    
    newFile.CloseFile();
}

void UnisonLogger::ReadLogFiles(std::string FileName)
{
    UTL::APPS::SetupFile fileReader;
    fileReader.OpenFile(FileName);
    
    std::string filesList("data_files_inventory.txt");
    auto fileSize = fileReader.GetEntrySizeBytes(filesList);

    std::string dataFiles;
    dataFiles.resize(fileSize);
    fileReader.UnCompressToBuff(filesList, &dataFiles[0], fileSize);

    std::vector<std::string> files = split(dataFiles);
    
    for(auto name :files){
        auto fileSize = fileReader.GetEntrySizeBytes(name);
        
        auto UnisonFloatSize = fileSize/sizeof(double);
        FloatS1D data(UnisonFloatSize);
        
        double* start;
        double* dummy;
        data.GetPointers(start, dummy);
        fileReader.UnCompressToBuff(name, start, fileSize);
        
        m_logData[name.substr(0, name.size()-4)] = data;
    }
    
    std::string logFileName("message_log.txt");
    auto logFileSize = fileReader.GetEntrySizeBytes(logFileName);
    std::string logMessages;
    logMessages.resize(logFileSize);
    fileReader.UnCompressToBuff(logFileName, &logMessages[0], logFileSize);
    
    m_logMessages = std::move(split(logMessages));
    
    fileReader.CloseFile();
}

void UnisonLogger::AddDataFile(std::string FileName, FloatS1D &Data, UTL::APPS::SetupFileWrite &fileHandle)
{
    std::vector<std::string> tokenz = fileHandle.SplitPath(static_cast<std::string>(FileName));

    if (tokenz.size() == 0)
        tokenz.push_back("SavedDataArray");

    std::string fname = tokenz[tokenz.size() - 1];

    std::vector<double> saveData;
    for(auto i =0; i < Data.GetSize(); ++i){
        saveData.push_back(Data[i]);
    }
    fileHandle.AddBufferToFile(fname + ".bin", saveData.data() ,
                            sizeof(double) * saveData.size());
}
    
    
void UnisonLogger::AddMessageFile(std::string FileName, std::vector<std::string>  Messages, UTL::APPS::SetupFileWrite &fileHandle)
{
    std::string fileString;
    for(auto message : Messages){
        fileString = fileString + message + "\n";
    }
    fileHandle.AddBufferToFile(FileName, reinterpret_cast<char*>(&fileString[0]), fileString.size());
}

std::vector<std::string> UnisonLogger::GetLogMessages()
{
    return m_logMessages;
}

std::map<std::string, FloatS1D> UnisonLogger::GetLogData()
{
    return m_logData;
}



LogEntry::LogEntry(std::queue<std::string> &logs, std::map<std::string, FloatS1D> &plotData, int verboseLevel)
: m_verboseLevel(verboseLevel)
{
    if(logs.empty())
            return;

    std::string message = logs.front();
    int level = ParseVerboseLevel(message);

    if(level > m_verboseLevel) //this shouldn't happen
        return;

    if(level == m_verboseLevel){
        m_message = message;
        auto tokens = split(message, '|');
        if(tokens[1].compare("PLOT") == 0){
            m_plotData = plotData.at(tokens[2]);
        }
        logs.pop();

        if(logs.empty())
            return;

        if(ParseVerboseLevel(logs.front()) <= m_verboseLevel){
            return;
        }
        else{
            while(ParseVerboseLevel(logs.front()) > m_verboseLevel){
                LogEntry newMessage(logs, plotData, m_verboseLevel + 1);
                m_lowerLevelLogs.push_back(newMessage);

                if(logs.empty())
                    return;
            }
        }
    }
    else {
        while(ParseVerboseLevel(logs.front()) > m_verboseLevel){
                LogEntry newMessage(logs, plotData, m_verboseLevel + 1);
                m_lowerLevelLogs.push_back(newMessage);

                if(logs.empty())
                    return;
            }
    }
}

LogEntry::LogEntry(std::queue<LogEntry> &logs)
{
}

LogEntry::LogEntry(std::string message, std::vector<FloatS1D> plotData, int verboseLevel)
{
}

void LogEntry::PlayMessage()
{
    std::cout << m_message << std::endl;
    if(m_plotData.GetSize() > 0){
        VSAPlotter::PLOT.BasicLine("Log Plot", "Plot Data", "tag", m_plotData);
    }
}

int LogEntry::ParseVerboseLevel(std::string message)
{
    if(message.size() < 5) //should have at least LVL= and some integer
        return 1;
        
    auto tokens = split(message, '|');
    int verboseLevel = std::stoi(tokens[0].substr(4, tokens[0].size()-1));
    return verboseLevel;
}

CalLogger::CalLogger(bool EnableLog)
: m_enableLog(EnableLog)
{}

void CalLogger::LogMessage(const StringS &LogMessage, int VerboseLvl)
{
    if(!m_enableLog) { return; };

    m_log.LogMessage("LVL="+std::to_string(VerboseLvl)+"|"+static_cast<std::string>(LogMessage));
}

void CalLogger::LogData(const StringS &PlotName, const StringS& TagName, FloatS1D &Data, int VerboseLvl)
{
    if(!m_enableLog) { return; };

    std::string name =  static_cast<std::string>(PlotName) + "::" +
                        static_cast<std::string>(TagName);

    m_log.LogMessage("LVL="+std::to_string(VerboseLvl)+"|PLOT|" + name);
    m_log.LogData(name, Data);
}
void CalLogger::LogData(const StringS &PlotName, const StringS& TagName, FloatM1D &Data, int VerboseLvl)
{
    if(!m_enableLog) { return; };

    for(SiteIter it=ActiveSites.Begin(); !it.End(); ++it){
        FloatS1D dataSingleSite = Data[*it];
        LogData(PlotName, TagName + it.GetText(), dataSingleSite, VerboseLvl);
    }
}

void CalLogger::WriteLogFiles()
{
    if(!m_enableLog) { return; };

    StringS path = "/tmp/";
    StringS fileName = path + SYS.GetProgramFileName();

    fileName += "_IQCalLog_";
    UnsignedS year, month, day, hour, minute, second;
    TIME.GetDate(month, day, year);
    TIME.GetTime(hour, minute, second);
    fileName = fileName + 
            CONV.UnsignedToString(year)+ 
            CONV.UnsignedToString(month)+ 
            CONV.UnsignedToString(day) + "_" + 
            CONV.UnsignedToString(hour)+ 
            CONV.UnsignedToString(minute);
    
    m_log.WriteLogFiles(static_cast<std::string>(fileName));
}

std::vector<LogEntry> CalLogger::ReadLogFiles(const StringS &FileName)
{
    m_log.ReadLogFiles(static_cast<std::string>(FileName));
    std::queue<std::string> messageFIFO;
    auto messages = m_log.GetLogMessages();
    auto data = m_log.GetLogData();
    
    for(auto message : messages){
        messageFIFO.push(message);
    }
    
    std::vector<LogEntry> logs;
    
    while(!messageFIFO.empty()){
        LogEntry newMessage(messageFIFO, data, 1);
        logs.push_back(newMessage);
    }
    return logs;
}
    }; //APPS
}; //UTL
