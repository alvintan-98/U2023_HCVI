#pragma once

#include <string>
#include <vector>

// Control of Resource-Instrument type name matching distionary modes/options 
#define RIDICT_UNIT_TEST_MODE  0

// 1 for "LTXC_PHX_<instr>" form, 0 for "PHX_<instr>" short form
#define RIDICT_USE_FULL_INSTRUMENT_NAME  1

// Define the following variables to file path in SmcHwNameDictionary.cpp file
// to enable proper information extraction 
#if RIDICT_UNIT_TEST_MODE
    extern const char* g_szPath_ExtractNonMatchedResources;
    extern const char* g_szPath_ExtractNonMatchedTesterBusResources;
    extern const char* g_szPath_ExtractNonMatched3rdPartyResources;
    extern const char* g_szPath_ExtractHwTypesWithMultipleResources;
    extern const char* g_szPath_ExtractAllRequestedTaskResourcesFromTaskXML;
    extern const char* g_szPath_DumpDictionary;
#endif

// #include <unordered_map> // Why do we have no <unordered_map>?
#include <map>

class SmcInstrType;
class UT_SmcHwNameDictionary;

class SmcHwNameDictionary
{
public:
    SmcHwNameDictionary()            { }
    virtual ~SmcHwNameDictionary();

    static SmcHwNameDictionary* GetInstance();

    // Returns NULL if successfull, error string if not
    const char* Initialize();
    bool GetInstrumentTypes(std::vector<std::string>& instrumentTypes, const char* szResourceName)  const;

    // For size optimization, register all actually used resources
    // to compact later the map and leave only keys of resources that are used
//    void Compact();
//    void ClearRegisteredHwResources() {  m_mapRegisteredResources.clear(); }

    // Short name dictionary control
    bool RegisterInstrumentShortName(const char* szFactoryName, const char* szShortName);
    const char* GetShortInstrumentName(const char* szFactoryName) const;

protected:
    size_t GetAllRequestedResources();
    bool RegisterHwResource(const char* szHwResourceName, const char* attributes);
    bool LoadInternallHelperFile(const std::string& strSysConfiguratorName);
    int  Scan3rdPartyFiles(const std::string& strSysConfiguratorName);
    bool AddFromFile(const char* szPath, const char* szSysConfiguratorName);

protected:
    std::map<std::string, std::vector<std::string>>   m_mapResToInstType;

//    std::map<std::string, std::string>   m_mapRegisteredResources;
    std::map<std::string, std::string>   m_mapInstShortName;

#if RIDICT_UNIT_TEST_MODE
    friend class UT_SmcHwNameDictionary;
#endif
};


////////////////////////////////////////////////////////////////////
//   Unit Test area
#if RIDICT_UNIT_TEST_MODE


    class DebugLogFile
    {
        FILE*          m_fLog;
    public:
        DebugLogFile()  :  m_fLog(NULL) {}
        DebugLogFile(const char* szFile)  {  Open(szFile); }

        virtual ~DebugLogFile() { if(m_fLog) fclose(m_fLog); }

        bool IsReady() {   return m_fLog != NULL;  }

        bool Open(const char* szFileName)
        {
            m_fLog = fopen(szFileName, "w+");

            return IsReady();
        }

        void Write(const char* szOutText)
        {
            if(m_fLog)
            {
                fwrite(szOutText, strlen(szOutText), 1, m_fLog);
            }
        }

        void Write(int value)
        {
            static char buf[50];
            sprintf(buf, "%d", value);
            Write(buf);
        }

        int Flush()  {   return (IsReady()   ?   fflush(m_fLog)  :  0);  }
    };


    struct UT_mapDiff
    {
        UT_mapDiff(const std::string& key, const std::string&  val1, const std::string& val2)
           : m_key(key), m_val1(val1), m_val2(val2) 
        {}

        virtual ~UT_mapDiff() {}
    
        std::string m_key;
        std::string m_val1;
        std::string m_val2;
    };

    class UT_SmcHwNameDictionary
    {
    public:
        UT_SmcHwNameDictionary() : m_bDumtToStdout(false) {}
        ~UT_SmcHwNameDictionary() {}

        void SetStdoutDump(bool bOn) {  m_bDumtToStdout = bOn;  }

        // Dumps content of SmcHwNameDictionary
        // if 'm_bDumtToStdout' is true dumps to stdout
        // and/or if szFileName != NULL writes to the file.
        void DumpMapDataToFile(const char* szFileName);
        void ExtractNotMatchedResources(const char* szFileName);

        // Two alternative maps to compare  A and B.
        void AddMapAName(const char* szKey, const char* szValue) {  m_mapA[szKey] = szValue; }
        void AddMapBName(const char* szKey, const char* szValue) {  m_mapB[szKey] = szValue; }

        void ClearA() {  m_mapA.clear(); }
        void ClearB() {  m_mapB.clear(); }

        void DumpMapA(const char* szFileName) { DumpX(m_mapA, szFileName); }
        void DumpMapB(const char* szFileName) { DumpX(m_mapB, szFileName); }

        // Compare contents of A or B with SmcHwNameDictionary and prodice diff report
        // (in stdout or file)
        int  DiffAToData(const char* szFileName) {  return DiffXToData(m_mapA, szFileName);  }
        int  DiffBToData(const char* szFileName) {  return DiffXToData(m_mapB, szFileName);  }

    protected:
        void DumpX(const std::map<std::string, std::string>& mapToDump, const char* szFileName = NULL);
        int  DiffXToData(const std::map<std::string, std::string>& mapToCmp, const char* szFileName);
        int  DiffXToData(const std::map<std::string, std::string>& mapToCmp, 
                               std::vector<UT_mapDiff>&  arrOfDiffs);
    protected:
        // Two alternative maps to compare  A and B.
        std::map<std::string, std::string>   m_mapA;
        std::map<std::string, std::string>   m_mapB;

        bool                                 m_bDumtToStdout;
    };

    extern UT_SmcHwNameDictionary UT_debugDict;
#endif // RIDICT_UNIT_TEST_MODE


