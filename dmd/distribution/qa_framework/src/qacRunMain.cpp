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
//   Date:         May, 8, 2007
//
//   Author:       James Abbate
//
//   Description:  Run a test using the QA Framework Criteria file 
//
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date        Rev ID.   Author       Description
//   --------    ------   --------      -------------------------------------
//   05/08/2007     1.0     Jim Abbate   Create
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
#include "qacTypes.h"

using namespace std;

#define MAX_LENGTH 1024

std::string logFilename, resultFilename;
bool debug = false;
FILE *resFile;

void printCriteria(CSCQaCriteriaOptions& options);
int runCmd(std::string command);
void checkError(QAFStatusFlag opterr, long long makeTime, long long runTime, bool force = false);
std::string resultToString(const QAFStatusFlag thisResult);

/*******************************************************************************
Name: main
Parameters: argc, argv - command line options
Object: Start the qafGen process by reading the command line parameters
*******************************************************************************/
int main(int argc, char *argv[])
{

    std::string CCVersion = CCASE_ID_STR;
    std::string CCBaseline = BASELINE;

    std::string qfcFilename, qfcBasename, qfcDirname, unitTestFilename;
    std::string jobFilename, scriptFilename, makeFilename, stilFilename, apgFilename;
    std::string outFilename, goldenFilename, perlFilename, summaryFilename;
    std::string tmpFilename;

    ifstream scriptStream;

    struct stat fileStat; // For file existance test

    std::string optval;
    std::string cmd;
    long long startRunTime = 0, endRunTime = 0, runTime = 0, maxRunTime = 0;
    long long startMakeTime = 0, endMakeTime = 0, makeTime = 0;
    bool gotEndRunTime = false;

    CSCQaCriteriaOptions::QaProgramType    program;
    CSCQaCriteriaOptions::QaTestType       type;
    CSCQaCriteriaOptions::QaTestResultType result;
    CSCQaCriteriaOptions::QaTesterMode     mode;

    bool clean = false;
    bool script = false;
    bool print = false;

    QAFStatusFlag m_error = QAF_OK;

    qfcFilename.erase(); // make sure we get one
    resultFilename.erase(); // make sure it's empty until we create it

    /* Implement command line parsing using getopts from src/common */
    Options listOpts;
    int switchInt;

    // Option 0 --    Short   Long	  Description	         Take args?
    listOpts.addOption("v", "version", "Display version",           false);
    // Option 1 
    listOpts.addOption("d", "debug",   "Print debug messages ",     false);
    // Option 2 
    listOpts.addOption("c", "clean",   "make clean & then make ",   false);
    // Option 3 
    listOpts.addOption("p", "print",   "Print the Critera File and exit ",   false);
    // Option 4 
    listOpts.addOption("",  "",        "And the QA Criteria Filename.", true);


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
	    case 3: 	// Option: logfile
	      print = true;
	      break;
	    case 4: 	// Optionless 'is the qfc file
	      qfcFilename = listOpts.getArgs(switchInt);
	      break;
	    default:
	      break;
	    }
	}
    }

    /* In case we make them global, allow another program to cycle the options */
    listOpts.restoreCycle(); 

    // Make sure we have a filename to use as the basename
    if (qfcFilename.empty()) {
      printf("\nERROR: Missing required QA Framework Criteria file argument (*.qfc)\n");
      m_error = QAF_PARAM_ERR;
    } else {
      // Check if qfc file exists
      std::string sub = qfcFilename.substr(qfcFilename.size()-4, 4);
      if (sub.compare(".qfc") != 0) {
	printf("\nERROR: QA Framework Criteria filename argument must end in .qfc.\n");
	m_error = QAF_PARAM_ERR;
      } else {
	if (stat(qfcFilename.c_str(), &fileStat) != 0) {	
	  printf("\nERROR: QA Framework Criteria file %s not found\n", 
		  qfcFilename.c_str());
	  m_error = QAF_FILE_NOT_FOUND;
	}
      }
    }
    checkError(m_error, 0, 0);

    if (debug) {
      cout << "\nINFO: Processing QFC file: " << qfcFilename << endl;      
    }

    // To get ready to execute the test, change the directory
    std::string::size_type pos = qfcFilename.find_last_of('/');
    if (pos != std::string::npos) {
      qfcDirname = qfcFilename.substr(0, pos);
      qfcBasename = qfcFilename.substr(pos+1);
      if (debug) {
	cout << "\nINFO: Changing directory to: " << qfcDirname << endl;      
      }
      if (chdir(qfcDirname.c_str())) {
	printf("\nERROR: Failed to change to directory containing Criteria File: %s\n", 
		qfcDirname.c_str());
	m_error = QAF_FILE_NOT_FOUND;
      }
    } else {
      qfcDirname = "./";
      qfcBasename = qfcFilename;
    }
    checkError(m_error, 0, 0);

    // Initialize the XML result handler
    CSCCmdResult::initXML();
    CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcBasename)->getOptions();

    // will possibly need these files depending on the test type
    jobFilename = qaCriteriaProps::getInstance(qfcBasename)->getJobFilename();
    stilFilename = qaCriteriaProps::getInstance(qfcBasename)->getSTILFilename();
    apgFilename = qaCriteriaProps::getInstance(qfcBasename)->getAPGFilename();
    logFilename = qaCriteriaProps::getInstance(qfcBasename)->getLogFilename();
    unitTestFilename = qaCriteriaProps::getInstance(qfcBasename)->getUnitTestFilename();
    outFilename = qaCriteriaProps::getInstance(qfcBasename)->getOutputFilename();
    goldenFilename = qaCriteriaProps::getInstance(qfcBasename)->getGoldenFilename();
    perlFilename = replaceExt(goldenFilename, ".pl");
    summaryFilename = qaCriteriaProps::getInstance(qfcBasename)->getSummaryFilename();
    resultFilename = qaCriteriaProps::getInstance(qfcBasename)->getResultFilename();
    scriptFilename = qaCriteriaProps::getInstance(qfcBasename)->getScriptFilename();
    makeFilename = qaCriteriaProps::getInstance(qfcBasename)->getMakeFilename();

    // Print the existing values before calling qacGen in debug or print mode
    if (print || debug) {
      printCriteria(options);
      if (print) { 
	// if print, that's all the user wanted
	exit(0);
      }
    }

    // Remove existing result files so we don't get false passes
    if (options.getTestResultType() & CSCQaCriteriaOptions::QA_CMP_FILE) {
      if (stat(outFilename.c_str(), &fileStat) == 0) {
	unlink(outFilename.c_str());
      }
    }
    if ((options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_PASS)  || 
	(options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_FAIL)) {
      if (stat(summaryFilename.c_str(), &fileStat) == 0) {
	unlink(summaryFilename.c_str());
      }
    }
    if (stat(logFilename.c_str(), &fileStat) == 0) {
      unlink(logFilename.c_str());
    }

    
    // Check the script if it is included in the QFC
    if (options.getOption(CSCQaCriteriaOptions::QaCmdScript) ||
	(options.getProgramType() == CSCQaCriteriaOptions::QA_PROG_SCRIPT)) {
      // Make sure we can read it
      scriptStream.open(scriptFilename.c_str());
      if( !scriptStream ) {
	printf("\nERROR: Required QA Framework Script file not found.\n");
	m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_SCRIPT_ERR);
      } else {
	script = true;
      }
    }
    checkError(m_error,  0, 0);

    // Get the critical values needed to run and judge the test result
    program = options.getProgramType();
    type = options.getTestType();
    result = options.getTestResultType();
    mode = options.getTesterMode();

    // Build the test program
    if (stat(makeFilename.c_str(), &fileStat) == 0) {
      startMakeTime = ::time(0);
      if (clean) {
	cmd = "make -f " + makeFilename + " clean";
	if (runCmd(cmd)) {
	  printf("\nWARNING: clean target not found in %s after --clean option specified.\n", 
		  makeFilename.c_str());
	}
      }
      cmd = "make -f " + makeFilename;
      if (runCmd(cmd)) {
	printf("\n\nERROR: make failed in %s\n", makeFilename.c_str());
	m_error = QAF_MAKE_ERR;
      }
      endMakeTime = ::time(0);
      makeTime = endMakeTime-startMakeTime;
    }
    checkError(m_error, makeTime, 0);

    // Record the start time
    startRunTime = ::time(0);

    // Run the program now
    switch (program) {
    case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
      // Check if it uses a script. If so use it.
      if (script) {
	// Run using the script file
	cmd = "sh -c \"dmd_exe\" < " + scriptFilename + ">& " + logFilename;
      } else {
	// Default is to load, run and exit
	pid_t tis_pid;
	FILE *fName;
	char tmpName[32];
	tis_pid = getpid();
	sprintf(tmpName, "/tmp/loadRunExit.%d", tis_pid);
	tmpFilename = tmpName;
	fName = fopen(tmpName, "w");
	if (fName) {
	  std::string oneCmd;
	  oneCmd = "load " + jobFilename + "\n";
	  fprintf(fName, oneCmd.c_str());
	  fprintf(fName, "run\n");
	  fprintf(fName, "exit\n");
	  fclose(fName);
	  cmd = "sh -c \"dmd_exe\" < " + tmpFilename + " >& " + logFilename;
	} else {
	  cmd = "dmd_cmd -c \"load " + jobFilename + "\" -c run -c exit";
	}
      }
      cout << "For dmd_exe Log (see: " << logFilename << ")" << endl;

      if (runCmd(cmd)) {
	if (script) {
	  printf("\nERROR: dmd_exe: FAILED in script %s\n", 
		  scriptFilename.c_str());
	  m_error = static_cast<QAFStatusFlag>(QAF_DMD_EXE_ERR | QAF_SCRIPT_ERR);
	} else {
	  printf("\nERROR: dmd_exe: FAILED\n");
	  m_error = QAF_DMD_EXE_ERR;
	}
      }

      if (stat(tmpFilename.c_str(), &fileStat) == 0) {
	unlink(tmpFilename.c_str());
      }

      // If the option to use the logFilename as the file to compare to golden, then copy it
      if (options.getOption(CSCQaCriteriaOptions::QaUseLogForCompare)) {
	if (stat(logFilename.c_str(), &fileStat) == 0) {
	  cmd = "cp " + logFilename + " " + outFilename;
	  system(cmd.c_str());
	} else {
	  m_error = static_cast<QAFStatusFlag>(m_error | QAF_CMP_FILE_ERR);
	}
      }

      break;
    case CSCQaCriteriaOptions::QA_PROG_DSC:
      // Check if it uses a script. If so use it.
      if (script) {
	// could contain multiple commands so run each line in the file.
	char line[MAX_LENGTH];
	while (!m_error && scriptStream.getline(line, MAX_LENGTH)) {
	  strcond(line);
	  if (strlen(line) > 0) {
	    cmd = line;
	    // Check if the script command is a benchmarking only command
	    if (cmd.compare("StartBenchmark") == 0) {
	      startRunTime = ::time(0);
	    } else if (cmd.compare("EndBenchmark") == 0) {
	      endRunTime = ::time(0);
	      gotEndRunTime = true;
	    } else if (runCmd(cmd)) {
	      printf("\nERROR: %s: FAILED in script %s\n", 
		      line, scriptFilename.c_str());
	      m_error = static_cast<QAFStatusFlag>(QAF_DSC_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "dsc -V0 -TDPIN96 -S " + stilFilename;
	if (runCmd(cmd)) {
	  printf("\nERROR: dsc FAILED\n");
	  m_error = QAF_DSC_ERR;
	}
      }
      break;
    case CSCQaCriteriaOptions::QA_PROG_APGC:
      // Check if it uses a script. If so use it.
      if (script) {
	// could contain multiple commands so run each line in the file.
	char line[MAX_LENGTH];
	while (!m_error && scriptStream.getline(line, MAX_LENGTH)) {
	  strcond(line);
	  if (strlen(line) > 0) {
	    cmd = line;
	    // Check if the script command is a benchmarking only command
	    if (cmd.compare("StartBenchmark") == 0) {
	      startRunTime = ::time(0);
	    } else if (cmd.compare("EndBenchmark") == 0) {
	      endRunTime = ::time(0);
	      gotEndRunTime = true;
	    } else if (runCmd(cmd)) {
	      printf("\nERROR: %s: FAILED in script %s\n", 
		      line, scriptFilename.c_str());
	      m_error = static_cast<QAFStatusFlag>(QAF_APG_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "apgc " + apgFilename;
	if (runCmd(cmd)) {
	  printf("\nERROR: %s: FAILED\n", cmd.c_str());
	  m_error = QAF_APG_ERR;
	}
      }
      break;
    case CSCQaCriteriaOptions::QA_PROG_LINK:
      // Check if it uses a script. If so use it.
      if (script) {	// could contain multiple commands so run each line in the file.
	char line[MAX_LENGTH];
	while (!m_error && scriptStream.getline(line, MAX_LENGTH)) {
	  strcond(line);
	  if (strlen(line) > 0) {
	    cmd = line;
	    // Check if the script command is a benchmarking only command
	    if (cmd.compare("StartBenchmark") == 0) {
	      startRunTime = ::time(0);
	    } else if (cmd.compare("EndBenchmark") == 0) {
	      endRunTime = ::time(0);
	      gotEndRunTime = true;
	    } else if (runCmd(cmd)) {
	      printf("\nERROR: %s: FAILED in script %s\n", 
		      line, scriptFilename.c_str());
	      m_error = static_cast<QAFStatusFlag>(QAF_LINK_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "Link -S " + jobFilename;
	if (runCmd(cmd)) {
	  printf("\nERROR: Link FAILED\n");
	  m_error = QAF_LINK_ERR;
	}
      }
      break;
    case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
      // It must use a script
      if (script) {
	// could contain multiple commands so run each line in the file.
	char line[MAX_LENGTH];
	while (!m_error && scriptStream.getline(line, MAX_LENGTH)) {
	  strcond(line);
	  if (strlen(line) > 0) {
	    cmd = line;
	    // Check if the script command is a benchmarking only command
	    if (cmd.compare("StartBenchmark") == 0) {
	      startRunTime = ::time(0);
	    } else if (cmd.compare("EndBenchmark") == 0) {
	      endRunTime = ::time(0);
	      gotEndRunTime = true;
	    } else if (runCmd(cmd)) {
	      printf("\nERROR: %s: FAILED in script %s\n", 
		      line, scriptFilename.c_str());
	      m_error = QAF_SCRIPT_ERR;
	    }
	  }
	}
      } else {
	m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_SCRIPT_ERR);
      }
      break;
    case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
    case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
      // Run the unit test. It is the unitTestFilename and redirect to file
      cmd = "sh -c \"./" + unitTestFilename + "\" >& " + logFilename;
      
      cout << "For Unit Test  Log (see: " << logFilename << ")" << endl;

      if (runCmd(cmd)) {
	cout << endl << "ERROR: Unit Test: FAILED" << endl;
	m_error = QAF_UNIT_TEST_ERR;
      }

      // If the option to use the logFilename as the file to compare to golden, then copy it
      if (options.getOption(CSCQaCriteriaOptions::QaUseLogForCompare)) {
	if (stat(logFilename.c_str(), &fileStat) == 0) {
	  cmd = "cp " + logFilename + " " + outFilename;
	  system(cmd.c_str());
	} else {
	  m_error = static_cast<QAFStatusFlag>(m_error | QAF_CMP_FILE_ERR);	    
	}
      }
      break;
    default:
      printf("\nERROR: Unknown QA Framework program type. Must be dmd_exe, dsc, apgc or Link\n");
      m_error = QAF_CRITERIA_ERR;
      checkError(m_error, makeTime, 0);
      break;
    }

    // Record the end time if the script didn't do it
    if (!gotEndRunTime) {
      endRunTime = ::time(0);
    }
    runTime = endRunTime - startRunTime;      // Calculate the benchmark
    if (debug) {
      cout << "INFO: Elapsed Time = " << runTime << " secs." << endl;
    }
    
    if (m_error == QAF_PASS) {
      if (debug) 
	cout << "\nRESULT: Run :" << qfcBasename << ": SUCCESS" << endl;

      // Now determine the reporting status based on the program type
      switch (program) {
      case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
      case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
      case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:

	// Now we need to judge the result based on the other criteria
	if (options.getTestResultType() & CSCQaCriteriaOptions::QA_CMP_FILE) {
	  if (stat(perlFilename.c_str(), &fileStat) == 0) {
	    // Use the perl script. Assume it knows what to do
	    cmd = "perl " + perlFilename + " >& /dev/null";
	    if (system(cmd.c_str())) {
	      m_error = QAF_CMP_FILE_ERR;
	    }
	  } else if (stat(outFilename.c_str(), &fileStat) != 0) {	
	      printf("\nERROR: QA Framework Output file %s not found\n", 
		     outFilename.c_str());
	      switch (program) {
	      case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
		m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_DMD_EXE_ERR);
	      break;
	      case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	      case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
		m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_UNIT_TEST_ERR);
		break;
	      default:
		break;
	      }
	  } else {
	    // use diff to compare the <testName>.out file against the golden file
	    cmd = "diff " + outFilename + " " + goldenFilename + " >& /dev/null";
	    if (system(cmd.c_str())) {
	      m_error = QAF_CMP_FILE_ERR;
	    }
	  }
	}
	if ((options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_PASS)  || 
	    (options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_FAIL)) {
	  int got_pass = false, got_fail = false;

	  switch (program) {
	  case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
	    // make sure we have a .sum file to check
	    if (stat(summaryFilename.c_str(), &fileStat) == 0) {
	      cmd = "grep TotalPass " + summaryFilename + " | grep \"=0\" > /dev/null";
	      if (system(cmd.c_str())) // returns 0 if pass > 0
		got_pass = true;
	      cmd = "grep TotalFail " + summaryFilename + " | grep \"=0\" > /dev/null";
	      if (system(cmd.c_str())) // return 0 if fail > 0
		got_fail = true;
	    }
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	  case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	    // make sure we have a .log file to check
	    if (stat(logFilename.c_str(), &fileStat) == 0) {
	      cmd = "grep Success: " +logFilename + " | grep passed > /dev/null";
	      if (system(cmd.c_str()) == 0) { // returns 0 if found
		got_pass = true;
	      }
	      cmd = "grep FAILURE: " + logFilename + " | grep \"out of\" > /dev/null";
	      if (system(cmd.c_str()) == 0) { // return 0 if found
		got_fail = true;
	      }
	    }
	    break;
	  default:
	    break;
	  }
	  if (!got_pass && !got_fail) {
	    // Bad or missing Summary (.sum) or Log (.log) file
	    switch (program) {
	    case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:	    
	      m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_DMD_EXE_ERR);	    
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	    case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_UNIT_TEST_ERR);	    
	      break;
	    default:
	      break;
	    }
	  } else if (options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_PASS) {
	    if (!got_pass || got_fail) 
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_XPCT_PASS_ERR);
	  } else {
	    if (!got_fail || got_pass) 
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_XPCT_FAIL_ERR);
	  }
	}
	break;
      case CSCQaCriteriaOptions::QA_PROG_DSC:
      case CSCQaCriteriaOptions::QA_PROG_APGC:
      case CSCQaCriteriaOptions::QA_PROG_LINK:
      case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	// Now we need to judge the result based on the golden file is it was specified
	if (options.getTestResultType() & CSCQaCriteriaOptions::QA_CMP_FILE) {
	  if (stat(perlFilename.c_str(), &fileStat) == 0) {
	    // Use the perl script. Assume it knows what to do
	    cmd = "perl " + perlFilename + " >& /dev/null";
	    if (system(cmd.c_str())) {
	      m_error = QAF_CMP_FILE_ERR;
	    }
	  } else if (stat(outFilename.c_str(), &fileStat) != 0) {	
	    printf("\nERROR: QA Framework Output file %s not found\n", 
		   outFilename.c_str());
	    switch (program) {
	    case CSCQaCriteriaOptions::QA_PROG_DSC:
	      m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_DSC_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_APGC:
	      m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_APG_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_LINK:
	      m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_LINK_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	      m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_SCRIPT_ERR);
	      break;
	    default:
	      break;
	    }
	  } else {
	    // use diff to compare the <testName>.out file against the golden file
	    cmd = "diff " + outFilename + " " + goldenFilename + " >& /dev/null";
	    if (system(cmd.c_str())) {
	      m_error = QAF_CMP_FILE_ERR;
	    }
	  }
	}
	break;
      case CSCQaCriteriaOptions::QA_PROG_LAST:      
      case CSCQaCriteriaOptions::QA_PROG_NONE:      
	break;
      }
    } else {
      // Cannot go any further if the system status for the test returned a failure
      printf("\nRESULT: Run : %s : FAILURE\n", qfcBasename.c_str());
    }

    // If it was a performance test, go ahead and check the run time
    if (options.getTestType() == CSCQaCriteriaOptions::QA_PERFORMANCE_TEST) {
      if (program == CSCQaCriteriaOptions::QA_PROG_DMD_EXE) {
	// Check if the user wants to reduce the run time by the time it takes to start dmd_exe
	char *dmd_startup_env;
	int dmd_startup_time = 0;
	if ((dmd_startup_env = getenv("DMD_EXE_STARTUP_TIME")) != NULL) {
	  dmd_startup_time = atoi(dmd_startup_env);
	}
	if (runTime > dmd_startup_time) {
	  runTime -= dmd_startup_time;
	}
      }
      maxRunTime = options.getMaxTestTime();
      if (runTime > maxRunTime) {
	m_error = static_cast<QAFStatusFlag>(m_error | QAF_BENCHMARK_ERR);
	cout << endl << "Benchmark Failure: Test took (" << runTime 
	     << " sec.) Maximum is (" << maxRunTime << "sec.)" << endl;
      } else {
	cout << endl << "Benchmark Passed: Test took (" << runTime 
	     << " sec.) Maximum is (" << maxRunTime << "sec.)" << endl;
      }
    }

    if (debug) {
      printf ("\nResult = 0x%x\n", m_error);
      fflush(stdout);
    }
    checkError(m_error, makeTime, runTime, true);
    exit(0);
}

void checkError(QAFStatusFlag opterr, long long makeTime, long long runTime, bool force)
{
  if (opterr || force) {
    std::string thisResultString = resultToString(opterr);
    printf("\nQAC RUN: %s\n", resultToString(opterr).c_str());

    if (!resultFilename.empty()) {
      resFile = fopen(resultFilename.c_str(), "w");
      fprintf (resFile, "%i\n", opterr);
      fprintf (resFile, "%i\n", (unsigned int)makeTime);
      fprintf (resFile, "%i\n", (unsigned int)runTime);
      fclose(resFile);
    }

    if (opterr) {
      exit(opterr);
    }
  }
}

int runCmd(std::string command) 
{
  if (debug)
    cout << "\nINFO: Running: " << command << endl;
  return (system(command.c_str()));
}

std::string resultToString(const QAFStatusFlag thisResult) 
{
  std::string resultString;
  resultString.erase();
  
  // Convert the result to a string representing the result
  if (thisResult == QAF_PASS) {
    resultString = "PASS";
  } else {
    resultString = "FAIL: ";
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
    if (thisResult & QAF_UNIT_TEST_ERR) {
      resultString.append("|Unit Test Error");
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

