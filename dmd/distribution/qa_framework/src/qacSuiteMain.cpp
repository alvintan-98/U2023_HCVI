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
//   Date:         May 9, 2007
//
//   Author:       James Abbate
//
//   Description:  Run a suite of tests using the QA Framework Criteria file 
//
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date        Rev ID.   Author       Description
//   --------    ------   --------      -------------------------------------
//   05/09/2007   1.0     Jim Abbate    Create
//   08/09/2007   2.0     Jim Abbate    Make Fixture type a multiple option
//
//=============================================================================

// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
#define COMPONENT "QA_RUN"
#define CCASE_ID_STR ""
#define CCASE_BUGFIX_LABEL ""
#define BASELINE "N/A - not an official release"
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY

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
#include "getopts.h"
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "qaCriteriaProps.h"
#include "qaParserUtils.h"
#include "qafFilterProps.h"
#include "qacTypes.h"

using namespace std;

#define MAX_LENGTH 1024

int processResult(std::string qfcFilename, std::vector<int>&makeTime, std::vector<int>&testTime);
std::string resultToString(const QAFStatusFlag thisResult);

bool matchCriteria(CSCQaCriteriaOptions& options,
	      CSCQaCriteriaOptions::QaProgramType    program,
	      CSCQaCriteriaOptions::QaTestType       type,
	      CSCQaCriteriaOptions::QaTesterMode     mode,
	      long unsigned int                      fixture,
	      std::string SWVersion );
bool matchSwVersion(std::string inSwVersion, 
		    std::string minSwVersion, std::string maxSwVersion);

/*******************************************************************************
Name: main
Parameters: argc, argv - command line options
Object: Start the qafGen process by reading the command line parameters
*******************************************************************************/
int main(int argc, char *argv[])
{

    // Initialize the XML result handler
    CSCCmdResult::initXML();

    std::string CCVersion = CCASE_ID_STR;
    std::string CCBaseline = BASELINE;

    std::string qfcFilename, qfcTestcaseRepository;
    std::string optval, cmd, swver;

    vector<std::string> testCases;
    map<std::string, int> testResults;
    vector<int> testTimes;
    vector<int> makeTimes;

    ifstream findStream;

    CSCQaCriteriaOptions::QaProgramType    program = CSCQaCriteriaOptions::QA_PROG_LAST;
    CSCQaCriteriaOptions::QaTestType       type = CSCQaCriteriaOptions::QA_TEST_TYPE_LAST;
    CSCQaCriteriaOptions::QaTesterMode     mode = CSCQaCriteriaOptions::QA_TESTER_LAST;

    // Get the fixture type XML file
    CSCQafFilterOptions& filterOptions = qafFilterProps::getInstance()->getOptions();
    std::map<std::string, long unsigned int>fixtureTypes = filterOptions.getFixtureType();
    std::map<std::string, long unsigned int>::const_iterator ftPos;
    long unsigned int fixture = fixtureTypes["Any"]; // initialize to the default

    bool debug = false;
    bool clean = false;
    QAFStatusFlag opterr = QAF_OK;

    QAFStatusFlag overallStatus = QAF_OK;

    /* Implement command line parsing using getopts from src/common */
    Options listOpts;
    int switchInt;

    // Option 0 --    Short   Long	  Description	         Take args?
    listOpts.addOption("v", "version", "Display version",          false);
    // Option 1 
    listOpts.addOption("d", "debug",   "Print debug messages ",    false);
    // Option 2 
    listOpts.addOption("c", "clean",   "make clean & then make ",  false);
    // Option 3
    listOpts.addOption("t", "type",    "Filter by Type [functional|regression|performance] ", true);
    // Option 4
    std::string fixtureChoices;
    fixtureChoices = "Fixture [";
    for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {
      fixtureChoices += (*ftPos).first + "|";
    }
    fixtureChoices[fixtureChoices.length()-1] =']';
    fixtureChoices += " ";
    listOpts.addOption("F",  "fixture", fixtureChoices.c_str(), true);
    // Option 5
    listOpts.addOption("p", "program", "Filter by Program Type [exe|dsc|apgc|Link|script] ", true);
    // Option 6
    listOpts.addOption("m", "mode",    "Filter by Tester Mode [online|offline|both] ", true);
    // Option 7
    listOpts.addOption("s", "swver",   "Filter by Supported software versions [string]", true);

    if (listOpts.parseOptions(argc, argv)) {
      while ((switchInt = listOpts.cycleOptions()) >= 0)
	{
	  switch(switchInt)
	    {
	    case 0:		// Option 'version'
	      cout << "Version ID: " << CCVersion << endl;
	      cout << "Baseline:   " << CCBaseline << endl;
	      break;
	    case 1: 	// Option: debug
	      debug = true;
	      break;
	    case 2: 	// Option: clean
	      clean = true;
	      break;
	    case 3: 	// Type: functional/regression/performance
	      optval = listOpts.getArgs(switchInt);
	      if ( (optval[0] == 'f') || (optval[0] == 'F') ) {
		type = CSCQaCriteriaOptions::QA_FUNCTIONAL_TEST;
	      } else if ( (optval[0] == 'r') || (optval[0] == 'R') ) {
		type = CSCQaCriteriaOptions::QA_REGRESSION_TEST;
	      } else if ( (optval[0] == 'p') || (optval[0] == 'P') ) {
		type = CSCQaCriteriaOptions::QA_PERFORMANCE_TEST;
	      } else {
		fprintf(stderr, "\nERROR: Type must be one of [functional|regressoion|performance]\n");
		opterr = QAF_PARAM_ERR;
	      }
	      break;
	    case 4: 	// Fixture: 193/dual193/three_board169/shorts/2shorts/VIS/dmsi_loopback/none
	      optval = listOpts.getArgs(switchInt);
	      if (fixtureTypes.find(optval) != fixtureTypes.end()) {
		fixture = fixtureTypes[optval];
	      } else {
		fprintf(stderr, "\nERROR:Fixture (%s) must be one of %s\n", optval.c_str(),
			fixtureChoices.c_str());
		opterr = QAF_PARAM_ERR;
	      }
	      break;
	    case 5: 	// Program Type: exe|dsc|apgc|link
	      optval = listOpts.getArgs(switchInt);
	      if ( (optval[0] == 'e') || (optval[0] == 'E') ) {
		program = CSCQaCriteriaOptions::QA_PROG_DMD_EXE;
	      } else if ( (optval[0] == 'd') || (optval[0] == 'D') ) {
		program = CSCQaCriteriaOptions::QA_PROG_DSC;
	      } else if ( (optval[0] == 'a') || (optval[0] == 'A') ) {
		program = CSCQaCriteriaOptions::QA_PROG_APGC;
	      } else if ( (optval[0] == 'l') || (optval[0] == 'L') ) {
		program = CSCQaCriteriaOptions::QA_PROG_LINK;
	      } else if ( (optval[0] == 's') || (optval[0] == 'S') ) {
		program = CSCQaCriteriaOptions::QA_PROG_SCRIPT;
	      } else {
		fprintf(stderr, "\nERROR:Program must be one of [exe|dsc|apgc|Link|script]\n");
		opterr = QAF_PARAM_ERR;
	      }
	      break;
	    case 6: 	// Tester Mode: online|offline|both
	      optval = listOpts.getArgs(switchInt);
	      if (optval.length() < 2) {
		fprintf(stderr, "\nERROR:Tester Mode must be one of [online|offline|both]\n");
		opterr = QAF_PARAM_ERR;
	      } else {
		if ( (optval[1] == 'n') || (optval[1] == 'N') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_ONLINE;
		} else if ( (optval[1] == 'f') || (optval[1] == 'F') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_OFFLINE;
		} else if ( (optval[1] == 'o') || (optval[1] == 'o') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_BOTH;
		} else {
		  fprintf(stderr, "\nERROR:Tester Mode must be one of [online|offline|both]\n");
		  opterr = QAF_PARAM_ERR;
		}
	      }
	      break;
	    case 7: 	// SW Version under test
	      swver = listOpts.getArgs(switchInt);
	      break;

	    default:
	      break;
	    }
	}
    }

    /* In case we make them global, allow another program to cycle the options */
    listOpts.restoreCycle(); 


    // Change the directory to the $DMD_QA_TESTCASE_REPOSITORY
    // or from the CWD if the environment variable is not set
    char *qa_testcase_repository_env = getenv("DMD_QA_TESTCASE_REPOSITORY");
    if (qa_testcase_repository_env == NULL) {
      qfcTestcaseRepository = "./";
    } else {
      qfcTestcaseRepository = qa_testcase_repository_env;
    }
    if (chdir(qfcTestcaseRepository.c_str())) {
      fprintf(stderr, "\nERROR: Failed to change to directory containing Test Cases to run: %s\n", 
	      qfcTestcaseRepository.c_str());
      opterr = QAF_FILE_NOT_FOUND;
    }

    if (opterr) {
      fprintf (stderr, "\nAborting...\n");
      exit(opterr);
    }
    
    // Create a list of all .qfc files in the path starting from the DMD_QA_TESTCASE_REPOSITORY
    char* tmpName;
    tmpName = tempnam("/tmp", "qfc.");
    std::string tempFile(tmpName);
    cmd = "find . -name \"*.qfc\" > " + tempFile;
    if (debug) {
      cout << "\nINFO: " << cmd << endl;
    }
    system (cmd.c_str());

    // Go through the .qfc files and build a list of test cases to run 
    // using the criteria given on the command line
    testCases.clear();
    findStream.open(tempFile.c_str());
    if( findStream ) {

      // Use a map to get the testcases into alphabetical order
      // This is needed when qfc files are dependent on each other
      std::map<std::string, int> testCaseMap;
      std::map<std::string, int>::const_iterator TCpos;

      char line[MAX_LENGTH];
      while (findStream.getline(line, MAX_LENGTH)) {
	if (debug) {
	  cout << "\nINFO: Checking: " << line;
	}
	std::string qfcFilename(line);
	CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcFilename)->getOptions();
	if (matchCriteria(options, program, type, mode, fixture, swver)) {
	  if (debug) {
	    cout << "- added" << endl;
	  }
	  // Add to the map for alphabetized list
	  testCaseMap[qfcFilename]=1;
	} else {
	  if (debug) {
	    cout << "- skipped" << endl;
	  }
	}
	qaCriteriaProps::getInstance(qfcFilename)->unload();
      }
      remove(tempFile.c_str());

      // Move the alphabetized list to the final testcase vector
      for (TCpos=testCaseMap.begin(); TCpos!=testCaseMap.end(); ++TCpos) {
	testCases.push_back(TCpos->first);
      }
      testCaseMap.clear();    
    } else {
      fprintf(stderr, "\nERROR: could not read temporary file %s containing all .qfc files.\n", 
	      tempFile.c_str());
      opterr = QAF_FILE_NOT_FOUND;
    }

    if (opterr) {
      fprintf (stderr, "\nAborting...\n");
      exit(opterr);
    }

    // Accumulate the status for each test case into a single file (yy_mm_dd_hh_mm_ss_qaf.rpt)
    time_t rawtime;
    struct tm * timeinfo;
    time ( &rawtime );
    timeinfo = localtime ( &rawtime );
    char timeStr[256];
    sprintf(timeStr, "%d_%d_%d_%d_%d_%d", timeinfo->tm_year+1900, timeinfo->tm_mon+1,
	    timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    std::string sysFilename(timeStr);
    sysFilename.append("_syscon.txt");
    cmd = "syscon > " + sysFilename;
    system(cmd.c_str());

    std::string rptFilename(timeStr);
    rptFilename.append("_results.csv");
    FILE *csvResultFile;
    csvResultFile = fopen(rptFilename.c_str(), "w");
    if (!csvResultFile) {
      fprintf(stderr, "\nERROR: could not open %s to write the final report\n", rptFilename.c_str());
      opterr = QAF_FILE_NOT_FOUND;
    } else {
      // Print the link to syscon and the header to the test results
      fprintf(csvResultFile, "System Configuration, %s\n", sysFilename.c_str());
      fprintf(csvResultFile, "Test Name,QFC Filename,Result,Fail Reason, Make Time,Run Time,Max Time\n");
    }
    
    // Don't waste the users time by running the tests if we cannot store the results!!
    if (opterr) {
      fprintf (stderr, "\nAborting...\n");
      exit(opterr);
    }

    // Run each test case and process the results
    int thisResult;
    int idx = 0;
    testResults.clear();
    makeTimes.clear();
    testTimes.clear();
    vector<std::string>::iterator pos;    
    for (pos = testCases.begin(); pos != testCases.end(); ++pos) {
      CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(*pos)->getOptions();
      // call: qacRun -l testcase.qfc to run the test case
      cmd = "qacRun "; // redirect output to the log file
      if (clean)          // do a complete make before running?
	cmd += "-c "; 
      if (debug)          // print debug messages into log file?
	cmd += "-d ";
      cmd +=  (*pos);
      cout << "\nINFO: Running \"" << cmd << "\": ";
      int systemResult = system(cmd.c_str()); // writes the result to a file
      int checkResult = WEXITSTATUS(systemResult); // writes the result to a file
      cout << checkResult << " : ";
      if ((checkResult == 0) || (checkResult > 0xF)) {
	thisResult = processResult(qaCriteriaProps::getInstance(*pos)->getResultFilename(),
				   makeTimes, testTimes);
      } else {
	thisResult = checkResult;
	makeTimes.push_back(0);
	testTimes.push_back(0);
      }

      cout << thisResult;
      overallStatus = static_cast<QAFStatusFlag>(thisResult | (int)overallStatus);
      testResults[*pos] = thisResult;

      // print TestName, QFC Filename, Result Status, Make Time, Test Time, Expect Time
      std::string thisResultString = resultToString((QAFStatusFlag)thisResult);
      fprintf(csvResultFile, "%s,%s,%s,%d,%d,%d\n", 
	      options.getTestName().c_str(), (*pos).c_str(), thisResultString.c_str(),
	      makeTimes[idx], testTimes[idx], options.getMaxTestTime());
      idx++;
      qaCriteriaProps::getInstance(*pos)->unload();
    }
    cout << endl;

    exit(0);

}

int processResult(std::string resultFilename, vector<int>&makeTime, vector<int>&testTime) 
{
  ifstream resStream;
  int resultVal;
  
  resStream.open(resultFilename.c_str());
  if( resStream ) {
    char line[MAX_LENGTH];
    resStream.getline(line, MAX_LENGTH);
    resultVal = atoi(line);
    resStream.getline(line, MAX_LENGTH);
    makeTime.push_back(atoi(line));
    resStream.getline(line, MAX_LENGTH);
    testTime.push_back(atoi(line));
  }
  resStream.close();
  return resultVal;
}

std::string resultToString(const QAFStatusFlag thisResult) 
{
  std::string resultString;
  resultString.erase();
  
  // Convert the result to a string representing the result
  if (thisResult == QAF_PASS) {
    resultString = "Pass,";
  } else {
    resultString = "Fail,";
    if (thisResult & QAF_PARAM_ERR) {
      resultString.append("|Bad Parameter");
    }
    if (thisResult & QAF_FILE_NOT_FOUND) {
      resultString.append("|File not found");
    }
    if (thisResult & QAF_MAKE_ERR) {
      resultString.append("|Make failure");
    }
    if (thisResult & QAF_CRITERIA_ERR) {
      resultString.append("|Invalid Criteria");
    }
    if (thisResult & QAF_DSC_ERR) {
      resultString.append("|STIL Compiler Error");
    }
    if (thisResult & QAF_APG_ERR) {
      resultString.append("|APG Compiler Error");
    }
    if (thisResult & QAF_DMD_EXE_ERR) {
      resultString.append("|dmd_exe Error");
    }
    if (thisResult & QAF_CMP_FILE_ERR) {
      resultString.append("|Golden file did not match");
    }
    if (thisResult & QAF_XPCT_PASS_ERR) {
      resultString.append("|Expected Pass got Fail");
    }
    if (thisResult & QAF_XPCT_FAIL_ERR) {
      resultString.append("|Expected Fail got Pass");
    }
    if (thisResult & QAF_LINK_ERR) {
      resultString.append("|Job Link Error");
    }
    if (thisResult & QAF_BENCHMARK_ERR) {
      resultString.append("|Benchmark time exceeded");
    }
    if (thisResult & QAF_SCRIPT_ERR) {
      resultString.append("|Error running script");
    }
  }
  return resultString;
}

bool matchCriteria(CSCQaCriteriaOptions& options,
	      CSCQaCriteriaOptions::QaProgramType    program,
	      CSCQaCriteriaOptions::QaTestType       type,
	      CSCQaCriteriaOptions::QaTesterMode     mode,
	      long unsigned int                      fixture,
	      std::string SWVersion ) 
{
  // Check status first. If disabled, then skip
  if (!options.getOption(CSCQaCriteriaOptions::QaTestStatus))
    return false;

  if (program != CSCQaCriteriaOptions::QA_PROG_LAST) {
    if (options.getProgramType() != program) {
      return false;
    }
  }

  if (type != CSCQaCriteriaOptions::QA_TEST_TYPE_LAST) {
    if (options.getTestType() != type) {
      return false;
    }
  }

  if (mode != CSCQaCriteriaOptions::QA_TESTER_LAST) {
    if ((mode != CSCQaCriteriaOptions::QA_TESTER_BOTH) ||
	(options.getTesterMode() != CSCQaCriteriaOptions::QA_TESTER_BOTH)) {
      if (options.getTesterMode() != mode) {
	return false;
      }
    }
  }

  CSCQafFilterOptions& filterOptions = qafFilterProps::getInstance()->getOptions();
  std::map<std::string, long unsigned int>fixtureTypes = filterOptions.getFixtureType();

  if (fixture != fixtureTypes["Any"]) {
    // Need to match any one of the stored fixture types
    if ((options.getFixtureType() & fixture) == 0) {
      return false;
    }
  }

  if (!SWVersion.empty()) {
    if (!matchSwVersion(SWVersion, options.getMinSwVersion(), options.getMaxSwVersion()))
      return false;
  }

  return true;
}

bool matchSwVersion(std::string inSwVersion, 
		    std::string minSwVersion, std::string maxSwVersion)
{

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

  if (minSwVersion != "x.x.x") {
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
      if (inMinorVal < minMajorVal) return false;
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
