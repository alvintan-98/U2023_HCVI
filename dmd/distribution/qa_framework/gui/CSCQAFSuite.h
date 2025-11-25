#ifndef _QA_FRAMEWORK_SUITE_H_

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "qaCriteriaProps.h"
#include "qaParserUtils.h"
#include "qafFilterProps.h"
#include "qacTypes.h"

class qafSuite
{
public:

  qafSuite(std::string qafTestRepository) { 

    CSCQafFilterOptions& options = qafFilterProps::getInstance()->getOptions();
    std::map<std::string, long unsigned int>fixtureTypes = options.getFixtureType();

    m_qafTestcaseRepository = qafTestRepository; 
    m_program = CSCQaCriteriaOptions::QA_PROG_LAST;
    m_type = CSCQaCriteriaOptions::QA_TEST_TYPE_LAST;
    m_mode = CSCQaCriteriaOptions::QA_TESTER_LAST;
    m_tester_type = CSCQaCriteriaOptions::QA_TESTER_TYPE_D;
    m_fixture = fixtureTypes["Any"];
    m_swVersion.empty();
    m_gui = false;
  }
  bool createTestcases(bool sortLB);
  int mergeTestcases(qafSuite* suite);
  std::vector<std::string> const getTestCases() { return m_testCases; }
  void setProgramFilter (CSCQaCriteriaOptions::QaProgramType program) { m_program = program; }
  void setTypeFilter (CSCQaCriteriaOptions::QaTestType type) { m_type = type; }
  void setModeFilter (CSCQaCriteriaOptions::QaTesterMode mode) { m_mode = mode; }
  void setTesterTypeFilter (CSCQaCriteriaOptions::QaTesterType type) { m_tester_type = type; }
  void setFixtureFilter (long unsigned int fixture) { m_fixture = fixture; }
  void setSwVersionFilter (std::string swVersion) { m_swVersion = swVersion; }
  void setTestResult (const std::string& testCase, QAFStatusFlag testResult) { m_testResults[testCase]=testResult; }
  void setRunStatus (const std::string& testCase, QAFRunStatus runStatus) { m_runStatus[testCase]=runStatus; }
  void setTestTime (const std::string& testCase, long long testTime) { m_testTimes[testCase]=testTime; }
  void setMakeTime (const std::string& testCase, long long makeTime) { m_makeTimes[testCase]=makeTime; }
  void setGUI (bool gui) { m_gui = gui; }

  void SaveResult(const std::string& qafBase, const std::string&qafGroup);
  void setSavedResults(bool result) { m_saved_results = result; }
  bool getSavedResults() { return m_saved_results; }

  ~qafSuite() {m_testCases.clear();m_testResults.clear();m_testTimes.clear();m_makeTimes.clear();}
  
  void printCriteria(CSCQaCriteriaOptions& options);
  bool matchCriteria(CSCQaCriteriaOptions& options);
  bool matchSwVersion(std::string inSwVersion, 
		    std::string minSwVersion, std::string maxSwVersion);
  std::string resultToString(const QAFStatusFlag thisResult);

private:

    std::vector<std::string> m_testCases;
    std::map<std::string, QAFStatusFlag> m_testResults;
    std::map<std::string, long long> m_testTimes;
    std::map<std::string, long long> m_makeTimes;
    std::map<std::string, QAFRunStatus> m_runStatus;

    CSCQaCriteriaOptions::QaProgramType    m_program;
    CSCQaCriteriaOptions::QaTestType       m_type;
    CSCQaCriteriaOptions::QaTesterMode     m_mode;
    CSCQaCriteriaOptions::QaTesterType     m_tester_type;
    long unsigned int  m_fixture;
    std::string m_swVersion;
    std::string m_qafTestcaseRepository;
    bool m_gui;
    bool m_saved_results;
};

#define  _QA_FRAMEWORK_SUITE_H_
#endif //_QA_FRAMEWORK_SUITE_H_
