//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:  $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//   Version:      1.0
//
//   Date:         June 7, 2007
//
//   Author:       James Abbate
//
//   Description:  Create and run of a suite of tests using the QA Framework Criteria file 
//
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date        Rev ID.   Author       Description
//   --------    ------   --------      -------------------------------------
//   06/07/2007     1.0     Jim Abbate   Create
//
//=============================================================================

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include <string>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <sys/param.h>
#include <time.h>
#include <fcntl.h>
#include <libgen.h>
#include <wx/textctrl.h>
#include "CSCQAFFrame.h"
#include "CSCQAFSuite.h"

using namespace std;

#define MAX_LENGTH 1024

/*******************************************************************************
Name: createTestcases
Parameters: None
Object: create the test list from the repository using the current filters
*******************************************************************************/
bool qafSuite::createTestcases(bool sortLB)
{

	pid_t tis_pid;
	bool debug = false;

	std::string qfcFilename, qafTestcaseRepository;
	std::string optval, cmd, swver;

	ifstream findStream;

	// If running using the GUI for output, redirect it to the output text control
	if (m_gui) {
	  ::wxStreamToTextRedirector redirect(qafFrame::getInstance()->getTestText());
	}

    // Set the qafTestcaseRepository if not given
    if (m_qafTestcaseRepository.empty()) {
      // Use environment or from the CWD if the environment variable is not set
      char *qa_testcase_repository_env = getenv("DMD_QA_TESTCASE_REPOSITORY");
      if (qa_testcase_repository_env == NULL) {
	m_qafTestcaseRepository = "./";
      } else {
	m_qafTestcaseRepository = qa_testcase_repository_env;
      }
    }
    if (chdir(m_qafTestcaseRepository.c_str())) {
      cout << endl << "ERROR: Failed to change to directory containing Test Cases to run: " << 
	   m_qafTestcaseRepository << endl;
      return false;
    }

    // Create a list of all .qfc files in the path starting from the m_qafTestcaseRepository
    char tmpName[32];
    tis_pid = getpid();
    sprintf(tmpName, "/tmp/qfc.%d", tis_pid);

    std::string tempFile(tmpName);
    cmd = "find . -name \"*.qfc\" > " + tempFile;
    if (debug) {
      cout << "\nINFO: " << cmd << endl;
    }
    system (cmd.c_str());

    // Initialize the XML result handler
    CSCCmdResult::initXML();

    // Go through the .qfc files and build a list of test cases to run 
    // using the criteria given on the command line
    m_testCases.clear();
    m_testTimes.clear();
    m_makeTimes.clear();
    m_runStatus.clear();

    findStream.open(tempFile.c_str());
    if( findStream ) {

      std::map<std::string, long unsigned int> testCaseMap;
      std::map<std::string, long unsigned int>::const_iterator TCpos;

      char line[MAX_LENGTH];
      while (findStream.getline(line, MAX_LENGTH)) {
	if (debug) {
	  cout << "\nINFO: Checking: " << line;
	}
	std::string qfcFilename(line);
	CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcFilename)->getOptions();
	if (matchCriteria(options)) {
	  if (debug) {
	    cout << "- added" << endl;
	  }
	  // Add to the map for alphabetized list
	  testCaseMap[qfcFilename]=options.getFixtureType();
	  m_testResults[qfcFilename] = QAF_OK;
	  m_testTimes[qfcFilename] = 0;
	  m_makeTimes[qfcFilename] = 0;
	  m_runStatus[qfcFilename] = QAF_PENDING;
	} else {
	  if (debug) {
	    cout << "- skipped" << endl;
	  }
	}
	qaCriteriaProps::getInstance(qfcFilename)->unload();
      }
      remove(tempFile.c_str());

      if (testCaseMap.size() == 0) {
	return true;
      }

      if (sortLB) {
	// Sort the test cases by fixture type. Test cases cannot depend on each other because they will
	// no longer be sorted alphabetically
	bool sort_done = false;
	long unsigned int current_lb;
	current_lb = 128;
      
	while (!sort_done) {
	  for (TCpos=testCaseMap.begin(); TCpos!=testCaseMap.end(); ++TCpos) {
	    if (TCpos->second == current_lb) {
	      m_testCases.push_back(TCpos->first);
	      testCaseMap[TCpos->first] = 0;
	    }
	  }
	  current_lb = 0;
	  for (TCpos=testCaseMap.begin(); TCpos!=testCaseMap.end(); ++TCpos) {
	    if (TCpos->second != 0) {
	      current_lb = TCpos->second;
	      break;
	    }
	  }
	  if (current_lb == 0) {
	    sort_done = true;
	  }
	}
      } else {
	// Test cases will be sorted alphabetically. To use dependancies make sure the ones that
	// depend on each other are in ascending alphabetical order
	for (TCpos=testCaseMap.begin(); TCpos!=testCaseMap.end(); ++TCpos) {
	  m_testCases.push_back(TCpos->first);
	}
      }

      testCaseMap.clear();
    } else {
      cout << endl << "ERROR: could not read temporary file: " << tempFile << endl;
      return false;
    }
    return true;
}
int qafSuite::mergeTestcases(qafSuite* suite) 
{
  vector<std::string> newTestCases = suite->getTestCases();
  vector<std::string>::iterator Npos; // New suite testcases
  vector<std::string>::iterator Opos; // Existing suite testcases

#ifdef DEBUG
  printf("\nBEFORE");
  for (Opos = m_testCases.begin(); Opos != m_testCases.end(); ++Opos) {      
    printf("\n%s", (*Opos).c_str());
  }
  printf("\n");

  printf("\nMERGE");
  for (Npos = newTestCases.begin(); Npos != newTestCases.end(); ++Npos) {      
    printf("\n%s", (*Npos).c_str());
  }
  printf("\n");
#endif
  
  for (Npos = newTestCases.begin(); Npos != newTestCases.end(); ++Npos) {  
    for (Opos = m_testCases.begin(); Opos != m_testCases.end(); ++Opos) {      
      if (*Npos == *Opos) {
	break;
      }
    }
    if (Opos == m_testCases.end()) {
      m_testCases.push_back(*Npos);
      m_testResults[*Npos] = QAF_OK;
      m_testTimes[*Npos] = 0;
      m_makeTimes[*Npos] = 0;
      m_runStatus[*Npos] = QAF_PENDING;
    }
  }

#ifdef DEBUG
  printf("\nAFTER");
  for (Opos = m_testCases.begin(); Opos != m_testCases.end(); ++Opos) {      
    printf("\n%s", (*Opos).c_str());
  }
  printf("\n");
#endif
    
  return 0;
}

void qafSuite::SaveResult(const std::string& qafBase, const std::string&qafGroup) 
{

    std::string rptFilename(qafBase);
    rptFilename += "/" + qafGroup + "/";
  
    // Accumulate the status for each test case into a single file (yy_mm_dd_hh_mm_ss_qaf.rpt)
    time_t rawtime;
    struct tm * timeinfo;
    time ( &rawtime );
    timeinfo = localtime ( &rawtime );
    char timeStr[256];
    sprintf(timeStr, "%d_%d_%d_%d_%d_%d.csv", timeinfo->tm_year+1900, timeinfo->tm_mon+1,
	    timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    rptFilename += timeStr;
    std::string sysFilename =  replaceExt(rptFilename, "_syscon.txt");
    std::string cmd = "syscon > " + sysFilename;
    system(cmd.c_str());

    FILE *csvResultFile;
    csvResultFile = fopen(rptFilename.c_str(), "w");
    if (!csvResultFile) {
      fprintf(stderr, "\nERROR: could not open %s to write the final report\n", rptFilename.c_str());
      return;
    } else {
      // Print the link to syscon and the header to the test results
      fprintf(csvResultFile, "System Configuration, %s\n", sysFilename.c_str());
      fprintf(csvResultFile, "Test Name,QFC Filename,Result,Fail Reason, Make Time,Run Time,Max Time\n");
    }
    
    std::string finalResult;    
    vector<std::string>::iterator pos;    
    for (pos = m_testCases.begin(); pos != m_testCases.end(); ++pos) {
      CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(*pos)->getOptions();

      if (m_runStatus[*pos] != QAF_COMPLETE) {
	finalResult = "Not Run";
      } else if (m_testResults[*pos] == QAF_OK) {
	finalResult = "Pass";
      } else {
	finalResult = "Fail";
      }
      
      // print TestName, QFC Filename, Result Status, Make Time, Test Time, Expect Time
      fprintf(csvResultFile, "%s,%s,%s,%s,%llu,%llu,%d\n", 
	      options.getTestName().c_str(), 
	      (*pos).c_str(), 
	      finalResult.c_str(),
	      resultToString(m_testResults[*pos]).c_str(),
	      m_makeTimes[*pos], m_testTimes[*pos], options.getMaxTestTime());
      qaCriteriaProps::getInstance(*pos)->unload();
    }
    fclose(csvResultFile);
    m_saved_results = true;
}


std::string qafSuite::resultToString(const QAFStatusFlag thisResult) 
{
  std::string resultString;
  resultString.erase();
  
  // Convert the result to a string representing the result
  if (thisResult == QAF_PASS) {
    resultString = "";
  } else {
    resultString = "";
    if (thisResult & QAF_PARAM_ERR) {
      resultString.append(" | Bad Parameter");
    }
    if (thisResult & QAF_FILE_NOT_FOUND) {
      resultString.append(" | File not found");
    }
    if (thisResult & QAF_MAKE_ERR) {
      resultString.append(" | Make failure");
    }
    if (thisResult & QAF_CRITERIA_ERR) {
      resultString.append(" | Invalid Criteria");
    }
    if (thisResult & QAF_DSC_ERR) {
      resultString.append(" | STIL Compiler Error");
    }
    if (thisResult & QAF_APG_ERR) {
      resultString.append(" | APG Compiler Error");
    }
    if (thisResult & QAF_DMD_EXE_ERR) {
      resultString.append(" | dmd_exe Error");
    }
    if (thisResult & QAF_UNIT_TEST_ERR) {
      resultString.append(" | Unit Test Error");
    }
    if (thisResult & QAF_CMP_FILE_ERR) {
      resultString.append(" | Golden file did not match");
    }
    if (thisResult & QAF_XPCT_PASS_ERR) {
      resultString.append(" | Expected Pass got Fail");
    }
    if (thisResult & QAF_XPCT_FAIL_ERR) {
      resultString.append(" | Expected Fail got Pass");
    }
    if (thisResult & QAF_LINK_ERR) {
      resultString.append(" | Job Link Error");
    }
    if (thisResult & QAF_BENCHMARK_ERR) {
      resultString.append(" | Benchmark time exceeded");
    }
    if (thisResult & QAF_SCRIPT_ERR) {
      resultString.append(" | Error running script");
    }
  }
  return resultString;
}

bool qafSuite::matchCriteria(CSCQaCriteriaOptions& options)
{
  // Check status first. If disabled, then skip
  if (!options.getOption(CSCQaCriteriaOptions::QaTestStatus))
    return false;

  if (m_program != CSCQaCriteriaOptions::QA_PROG_LAST) {
    if ((options.getProgramType() & m_program) == 0) {
      return false;
    }
  }

  if (m_type != CSCQaCriteriaOptions::QA_TEST_TYPE_LAST) {
    if ((options.getTestType() & m_type) == 0) {
      return false;
    }
  }

  if ((m_mode != CSCQaCriteriaOptions::QA_TESTER_BOTH) &&
      (options.getTesterMode() != CSCQaCriteriaOptions::QA_TESTER_BOTH)) {
    if (options.getTesterMode() != m_mode) {
      return false;
    }
  }

  // Need to match any one of the tester types
  if ((options.getTesterType() & m_tester_type) == 0) {
    return false;
  }

  CSCQafFilterOptions& filterOptions = qafFilterProps::getInstance()->getOptions();
  std::map<std::string, long unsigned int>fixtureTypes = filterOptions.getFixtureType();

  if (m_fixture != fixtureTypes["Any"]) {
    // Need to match any one of the stored fixture types
    if ((options.getFixtureType() & m_fixture) == 0) {
      return false;
    }
  }

  if (!m_swVersion.empty()) {
    if (!matchSwVersion(m_swVersion, options.getMinSwVersion(), options.getMaxSwVersion()))
      return false;
  }

  return true;
}

bool qafSuite::matchSwVersion(std::string inSwVersion, 
		    std::string minSwVersion, std::string maxSwVersion)
{

  if (!isdigit(inSwVersion.c_str()[0]) && (inSwVersion.c_str()[0] != 'x'))
    inSwVersion.erase(0,1);
  if (!isdigit(minSwVersion.c_str()[0]) && (minSwVersion.c_str()[0] != 'x')) 
    minSwVersion.erase(0,1);
  if (!isdigit(maxSwVersion.c_str()[0]) && (maxSwVersion.c_str()[0] != 'x'))
    maxSwVersion.erase(0,1);

#ifdef DEBUG
  cout << "swVersion: " << inSwVersion << endl;
  cout << "Min Version: " << minSwVersion << endl;
  cout << "Max Version: " << maxSwVersion << endl
#endif

  std::string::size_type idxInMinor, idxInVer;
  std::string inMajor, inMinor, inVer;
  int inMajorVal, inMinorVal, inVerVal;
  
  std::string::size_type idxMinMinor, idxMinVer;
  std::string minMajor, minMinor, minVer;
  int minMajorVal, minMinorVal, minVerVal;

  std::string::size_type idxMaxMinor, idxMaxVer;
  std::string maxMajor, maxMinor, maxVer;
  int maxMajorVal, maxMinorVal, maxVerVal;

  idxInMinor = inSwVersion.find_first_of(".");
  idxInVer = inSwVersion.find_last_of(".");
  inMajor = inSwVersion.substr(0, idxInMinor);
  inMinor = inSwVersion.substr(idxInMinor+1, idxInVer-idxInMinor-1);
  inVer = inSwVersion.substr(idxInVer+1);
  inMajorVal = atoi(inMajor.c_str());
  inMinorVal = atoi(inMinor.c_str());
  inVerVal = atoi(inVer.c_str());

  if ((minSwVersion != "x.x.x") && (inSwVersion != "x.x.x")){
    // comparing SwVersion = int.int.int to minSwVersion int.int.int
    idxMinMinor = minSwVersion.find_first_of(".");
    idxMinVer = minSwVersion.find_last_of(".");
    minMajor = minSwVersion.substr(0, idxMinMinor);
    minMinor = minSwVersion.substr(idxMinMinor+1, idxMinVer-idxMinMinor-1);
    minVer = minSwVersion.substr(idxMinVer+1);
    minMajorVal = atoi(minMajor.c_str());
    minMinorVal = atoi(minMinor.c_str());
    minVerVal = atoi(minVer.c_str());
    if (inMajorVal <= minMajorVal) {
      if (inMajorVal < minMajorVal) return false;
      if (inMinorVal <= minMinorVal) {
	if (inMinorVal < minMinorVal) return false;
	if (inVerVal <= minVerVal) {
	  if (inVerVal < minVerVal) return false;
	}
      }
    }
  }

  if (maxSwVersion != "x.x.x") {
    // comparing SwVersion = int.int.int to maxSwVersion int.int.int or x.x.x
    idxMaxMinor = maxSwVersion.find_first_of(".");
    idxMaxVer = maxSwVersion.find_last_of(".");
    maxMajor = maxSwVersion.substr(0, idxMaxMinor);
    maxMinor = maxSwVersion.substr(idxMaxMinor+1, idxMaxVer-idxMaxMinor-1);
    maxVer = maxSwVersion.substr(idxMaxVer+1);
    maxMajorVal = atoi(maxMajor.c_str());
    maxMinorVal = atoi(maxMinor.c_str());
    maxVerVal = atoi(maxVer.c_str());
    if (inMajorVal >= maxMajorVal) {
      if (inMajorVal > maxMajorVal) return false;
      if (inMinorVal >= maxMinorVal) {
	if (inMinorVal > maxMinorVal) return false;
	if (inVerVal >= maxVerVal) {
	  if (inVerVal > maxVerVal) return false;
	}
      }
    }
  }
  return true;
}
