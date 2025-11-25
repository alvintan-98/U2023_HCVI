#ifndef _QFC_PARSER_
#define _QFC_PARSER_

#include <vector>
#include <QMainWindow>
#include "QAFMainWindow.h"

class QfcFileParser
{
public:
   
    QfcFileParser();
    virtual ~QfcFileParser() {;}
    
    bool isInvalidTestCase() const;
    int ReadQfcFile(const std::string &a_strQfcFile = "");
    int WriteQfcFile(const std::string &a_strQfcFile = "");
    void SetFileName(const std::string &a_strFileName);                 
    void SetTestName(const std::string &a_strTestName) ;                
    void SetTestDescription(const std::string &a_strTestDescription);   
    void SetMinSWVersion(const std::string &a_strMinSWVersion);         
    void SetMaxSWVersion(const std::string &a_strMaxSWVersion);         
    void SetTestStatus(const std::string &a_strTestStatus);             
    void SetTestType(const std::string &a_strTestType);         
    void SetMaxTestTime(const std::string &a_strMaxTestTime);           
    void SetTesterMode(const std::string &a_strTesterMode);             
    void SetTesterType(const std::string &a_strTesterType);             
    void SetTestResultType(const std::string &a_strTestResultType);     
    void SetFixtureType(const std::string &a_strFixtureType);           
    void SetProgramType(const std::string &a_strProgramType);           
    void SetCommandScript(const std::string &a_strCommandScript);       
    void SetUseLogForCompare(const std::string &a_strUseLogForCompare); 

    void SetTestTypeOptions(int a_iTestType, const std::string &a_strTypeName);
    void SetTesterModeOptions(int a_iTesterMode, const std::string &a_strTesterModeName);
//     void SetFixtureTypeOptions(int a_iFixtureType, const std::string &a_strFixtureType);
    void SetFixtureTypeOptions(const std::string &a_strFixtureType = "");
    void SetProgramTypeOptions(int a_iProgramType, const std::string &a_strProgramType);    
    void SetTesterTypeOptions(int a_iTesterType, const std::string &a_strTesterTypeName);

//  void SetTesterTypeOptions(int a_iTesterType);
    void SetTestResultTypeOptions(int a_iTestResultType);
    void SetOptions(int a_iTestType);
    
    std::string GetFileName() const         { return m_strFileName ;}
    std::string GetTestName() const         { return m_strTestName ;}
    std::string GetTestDescription() const  { return m_strTestDescription ;}
    std::string GetMinSWVersion() const     { return m_strMinSWVersion ;}
    std::string GetMaxSWVersion() const     { return m_strMaxSWVersion ;}
    std::string GetTestStatus() const       { return m_strTestStatus ;}
    std::string GetTestType() const         { return m_strTestType ;}
    std::string GetMaxTestTime() const      { return m_strMaxTestTime ;}
    std::string GetTesterMode() const       { return m_strTesterMode ;}
    std::string GetTesterType() const       { return m_strTesterType ;}
    std::string GetTestResultType() const   { return m_strTestResultType ;}
    std::string GetFixtureType() const      { return m_strFixtureType ;}
    std::string GetProgramType() const      { return m_strProgramType ;}
    std::string GetCommandScript() const    { return m_strCommandScript ;}
    std::string GetUseLogForCompare() const { return m_strUseLogForCompare ;}
    
    long long GetLoadBoardNumber() const;
    std::string GetLoadBoardName() const;
    std::map<const std::string,const std::string> GetLoadBoardNameMap() const;// {return g_mapLoadBoard;}
    
    std::string GetTestResultTypeName() const;
    std::map<std::string, std::string> GetTestResultTypeNameMap() const {return m_mapTestResultTypes;}
    
    std::string GetTestTypeName() const;
    std::map<std::string, std::string> GetTestTypeNameMap() const {return m_mapTestTypes;}
    
    std::string GetTesterTypeName() const;
    std::map<std::string, std::string> GetTesterTypeNameMap() const {return m_mapTesterTypes;}
    
    std::string GetTesterModeName() const;
    std::map<std::string, std::string> GetTesterModeNameMap() const {return m_mapTesterModes;}

    std::string GetProgramTypeName() const;
    std::map<std::string, std::string> GetProgramTypeNameMap() const {return m_mapProgramTypes;}
    
    //void SetLoadBoardName(); 
    //void SetTestStatusName(); 
    //void SetTestTypeName(); 
    //void SetTesterTypeName(); 
    //void SetTesterModeName(); 
    //void SetProgramTypeName(); 
    bool operator == (const QfcFileParser &a_obLeft) const;

    
private:
    void InitQfcFileAttribute(const std::string &a_strTagName, const std::string &a_strTagText);
    std::string GetElementText(const std::string &a_strTagName);
    void InitQfcOptionsMaps();   
    bool CmpTestType(const QfcFileParser &a_obLeft) const;
    bool CmpTesterMode(const QfcFileParser &a_obLeft) const;
    bool CmpTesterType(const QfcFileParser &a_obLeft) const;
    bool CmpTestResultType(const QfcFileParser &a_obLeft) const;
    bool CmpProgramType(const QfcFileParser &a_obLeft) const;

    bool CmpFixtureType(const QfcFileParser &a_obLeft) const;
    bool CmpOptions(const QfcFileParser &a_obLeft) const;
    
    std::string m_strArsen;
    std::string m_strFileName;
    std::string m_strTestName;
    std::string m_strTestDescription;
    std::string m_strMinSWVersion;
    std::string m_strMaxSWVersion;
    std::string m_strTestStatus;
    std::string m_strTestType;
    std::string m_strMaxTestTime;
    std::string m_strTesterMode;
    std::string m_strTesterType;
    std::string m_strTestResultType;
    std::string m_strFixtureType;
    std::string m_strProgramType;
    std::string m_strCommandScript;
    std::string m_strUseLogForCompare;
    QStringList m_strListTagName;
    QStringList m_strListAllTagNames;
    QStringList m_strListMissingFields;
  
//public:
    
    std::map<int, std::string> m_mapTestTypeOptions;
    std::map<int, std::string> m_mapFixtureTypeOptions;
    std::map<int, std::string> m_mapTesterModeOptions;
    std::map<int, std::string> m_mapTesterTypeOptions;
    std::map<int, std::string> m_mapTestResultTypeOptions;
    std::map<int, std::string> m_mapProgramTypeOptions;
    std::map<int, std::string> m_mapOptions;
    
    std::map<std::string, std::string> m_mapTestTypes;
    std::map<std::string, std::string> m_mapTesterModes;
    std::map<std::string, std::string> m_mapTesterTypes;
    std::map<std::string, std::string> m_mapTestResultTypes;
    std::map<std::string, std::string> m_mapProgramTypes;
};
// // ------------------------------------------------------- Enums
//     typedef enum {
//             QA_TEST_TYPE_NONE = 0,
//             QA_FUNCTIONAL_TEST = 1,
//             QA_REGRESSION_TEST = 2,
//             QA_PERFORMANCE_TEST = 4,
//             QA_TEST_TYPE_LAST = 0xFFFF
//     } QaTestType;
// 
//     typedef enum {
//             QA_TESTER_NONE = 0,
//             QA_TESTER_OFFLINE = 1,
//             QA_TESTER_ONLINE = 2,
//             QA_TESTER_BOTH = 3,
//             QA_TESTER_LAST = 0xFFFF
//     } QaTesterMode;
// 
//     typedef enum {
//             QA_TESTER_TYPE_NONE = 0,
//             QA_TESTER_TYPE_D = 1,
//             QA_TESTER_TYPE_X = 2,
//             QA_TESTER_TYPE_P = 4,
//             QA_TESTER_TYPE_LAST = 0xFFFF
//     } QaTesterType;
// 
//     typedef enum {
//             QA_RESULT_NONE = 0,
//             QA_EXPECT_PASS = 1,
//             QA_EXPECT_FAIL = 2,
//             QA_DONT_CARE = 4,
//             QA_CMP_FILE = 8,
//             QA_CMP_STDF = 16,
//             QA_CMP_LAST = 0xFFFF
//     } QaTestResultType;
// 
//     typedef enum {
//             QA_PROG_NONE = 0,
//             QA_PROG_DMD_EXE = 1,
//             QA_PROG_DSC = 2,
//             QA_PROG_APGC = 4,
//             QA_PROG_LINK = 8,
//             QA_PROG_SCRIPT = 16,
//             QA_PROG_HUT_TEST = 32,
//             QA_PROG_AUT_TEST = 64,
//             QA_PROG_FUT_TEST = 128,
//             QA_PROG_DUT_TEST = 256,
//             QA_PROG_PUT_TEST = 512,
//             QA_PROG_VUT_TEST = 1024,
//             QA_PROG_LAST = 0xFFFF
//     } QaProgramType;
// 
//     typedef enum {
//             QaTestStatus = 0,
//             QaCmdScript,
//             QaUseLogForCompare,
//             NumOptions
//     } Options;
//                                            
//     // --------------------------------------------------------------


#endif // _QFC_PARSER_

