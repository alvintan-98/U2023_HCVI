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
#include "CSCQAFApp.h"
#include "CSCQAFRun.h"
#include "utility.h"
#include <wx/file.h>

//----------------------------------------------------------------------------
// External declarations
//----------------------------------------------------------------------------
void printCriteria(CSCQaCriteriaOptions& options);

using namespace std;

#define MAX_LENGTH 1024

BEGIN_EVENT_TABLE (qafRun, wxDialog)
  EVT_IDLE(qafRun::OnIdle)
  EVT_TIMER(RUN_WAKEUP_TIMER_ID,      qafRun::OnTimer)
END_EVENT_TABLE()

qafRun::qafRun(qafFrame *parent, std::string qfcName)
{
      m_timerIdleWakeUp.SetOwner(this, RUN_WAKEUP_TIMER_ID);
      m_parent = parent;
      m_qfcFilename = qfcName;
      m_print = false;
      m_debug = false;
      m_gui = false;

      char curDir[MAXPATHLEN+1];
      ::getcwd(curDir, sizeof(curDir));
      m_cwdBefore=curDir;

      if (m_qfcFilename[0] != '/') {
	m_qfcFilename.insert(0, m_cwdBefore + "/");
      }
}


/*******************************************************************************
Object: Run a .qfc test case
*******************************************************************************/
QAFStatusFlag qafRun::Test(bool clean)
{
    if (m_gui) {
      ::wxStreamToTextRedirector redirect(qafFrame::getInstance()->getTestText());
    }

    cout << endl << "====== RUN QFC file: " << m_qfcFilename << " ======" << endl; 

    std::string qfcBasename, qfcDirname, logFilename, unitTestFilename;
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
    CSCQaCriteriaOptions::QaTesterType     testerType;


    bool script = false;

    m_error = QAF_OK;

    // To get ready to execute the test, change the directory to where the qfc file is
    std::string::size_type pos = m_qfcFilename.find_last_of('/');
    if (pos != std::string::npos) {
      qfcDirname = m_qfcFilename.substr(0, pos);
      qfcBasename = m_qfcFilename.substr(pos+1);
      if (m_debug) {
	cout << "\nINFO: Changing directory to: " << qfcDirname << endl;      
      }
      if (chdir(qfcDirname.c_str())) {
	cout << endl << "ERROR: Failed to change to directory containing Criteria File: " << 
	  qfcDirname << endl;
	m_error = QAF_FILE_NOT_FOUND;
      }
    } else {
      qfcBasename = m_qfcFilename;
    }

    if (checkError(0, 0) != 0) {
      return m_error;
    }
  
    // Get the criteria options
    CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcBasename)->getOptions();
    printCriteria(options);

    // will possibly need these files depending on the test type
    jobFilename = qaCriteriaProps::getInstance(qfcBasename)->getJobFilename();
    stilFilename = qaCriteriaProps::getInstance(qfcBasename)->getSTILFilename();
    apgFilename = qaCriteriaProps::getInstance(qfcBasename)->getAPGFilename();
    logFilename = qaCriteriaProps::getInstance(qfcBasename)->getLogFilename();
    unitTestFilename = qaCriteriaProps::getInstance(qfcBasename)->getUnitTestFilename();
#if 0
    resultFilename = qaCriteriaProps::getInstance(qfcBasename)->getResultFilename();
#endif
    outFilename = qaCriteriaProps::getInstance(qfcBasename)->getOutputFilename();
    goldenFilename = qaCriteriaProps::getInstance(qfcBasename)->getGoldenFilename();
    perlFilename = replaceExt(goldenFilename, ".pl");
    summaryFilename = qaCriteriaProps::getInstance(qfcBasename)->getSummaryFilename();
    scriptFilename = qaCriteriaProps::getInstance(qfcBasename)->getScriptFilename();
    makeFilename = qaCriteriaProps::getInstance(qfcBasename)->getMakeFilename();

    // Print the existing values before calling qacGen in debug or print mode
    if (m_print || m_debug) {
      printCriteria(options);
      if (m_print) { 
	// if print, that's all the user wanted
	qaCriteriaProps::getInstance()->unload();
	return (m_error);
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
	cout << endl << "ERROR: Required QA Framework Script file not found." << endl;
	m_error = static_cast<QAFStatusFlag>(QAF_FILE_NOT_FOUND | QAF_SCRIPT_ERR);
      } else {
	script = true;
      }
    }

    if (checkError(0, 0) != 0) {
      qaCriteriaProps::getInstance()->unload();
      return m_error;
    }

    // Get the critical values needed to run and judge the test result
    program = options.getProgramType();
    type = options.getTestType();
    result = options.getTestResultType();
    mode = options.getTesterMode();
    testerType = options.getTesterType();

    // Build the test program
    if (stat(makeFilename.c_str(), &fileStat) == 0) {
      startMakeTime = ::time(0);
      if (clean) {
	cmd = "make -f " + makeFilename + " clean";
	if (runCmd(cmd)) {
	  cout << endl << "WARNING: clean target not found in " << makeFilename
	       << " after --clean option specified." << endl;
	}
      }
      cmd = "make -f " + makeFilename;
      if (runCmd(cmd)) {
	cout << endl << "ERROR: make failed in " << makeFilename << endl;
	m_error = QAF_MAKE_ERR;
      }
      endMakeTime = ::time(0);
      makeTime = endMakeTime-startMakeTime;
    }

    if (checkError(makeTime, 0) != 0) {
      qaCriteriaProps::getInstance()->unload();
      return m_error;
    }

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
	char tmpName[32];
	tis_pid = getpid();
	sprintf(tmpName, "/tmp/loadRunExit.%d", tis_pid);
	wxFile fName(tmpName, wxFile::write);
	tmpFilename = tmpName;
	if (fName.IsOpened()) {
	  wxString oneCmd;
	  oneCmd = "load " + jobFilename + "\n";
	  fName.Write(oneCmd);
	  oneCmd = "run\n";
	  fName.Write(oneCmd);
	  oneCmd = "exit\n";
	  fName.Write(oneCmd);
	  cmd = "sh -c \"dmd_exe\" < " + tmpFilename + " >& " + logFilename;
	} else {
	  cmd = "dmd_cmd -c \"load " + jobFilename + "\" -c run -c exit";
	}
      }
      cout << "For dmd_exe Log (see: " << logFilename << ")" << endl;

      if (runCmd(cmd)) {
	if (script) {
	  cout << endl << "ERROR: dmd_exe: FAILED in script " << scriptFilename << endl;
	  m_error = static_cast<QAFStatusFlag>(QAF_DMD_EXE_ERR | QAF_SCRIPT_ERR);
	} else {
	  cout << endl << "ERROR: dmd_exe: FAILED" << endl;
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
	      cout << endl << "ERROR: " << line << ": FAILED in script " << scriptFilename << endl;
	      m_error = static_cast<QAFStatusFlag>(QAF_DSC_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "dsc -V0 -TDPIN96 -S " + stilFilename;
	if (runCmd(cmd)) {
	  cout << endl << "ERROR: dsc FAILED" << endl;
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
	      cout << endl << "ERROR: " << line << ": FAILED in script " << scriptFilename << endl;
	      m_error = static_cast<QAFStatusFlag>(QAF_APG_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "apgc " + apgFilename;
	if (runCmd(cmd)) {
	  cout << endl << "ERROR: " << cmd << ": FAILED" << endl;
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
	      cout << endl << "ERROR: " << line << ": FAILED in script " << scriptFilename << endl;
	      m_error = static_cast<QAFStatusFlag>(QAF_LINK_ERR | QAF_SCRIPT_ERR);
	    }
	  }
	}
      } else {
	cmd = "Link -S " + jobFilename;
	if (runCmd(cmd)) {
	  cout << endl << "ERROR: Link FAILED" << endl;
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
	      cout << endl << "ERROR: " << line << ": FAILED in script " << scriptFilename << endl;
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
      
      m_parent->SetTesterType(testerType);
      cmd = "sh -c \"./" + unitTestFilename + m_strRunPut + m_parent->GetRunSimMode() + "\" >& " + logFilename;
     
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
      cout << endl << "ERROR: Unknown QA Framework program type. Must be dmd_exe, dsc, apgc or Link" << endl;
      m_error = QAF_CRITERIA_ERR;
      if (checkError(0, 0) != 0) {
	qaCriteriaProps::getInstance()->unload();
	return m_error;
      }
      break;
    }

    // Record the end time if the script didn't do it
    if (!gotEndRunTime) {
      endRunTime = ::time(0);
    }
    runTime = endRunTime - startRunTime;     // Calculate the benchmark
    if (m_debug) {
      cout << "INFO: Elapsed Time = " << runTime << " secs." << endl;
    }

    // Now determine the reporting status based on the program type
    switch (program) {
    case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
    case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
    case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	// If dmd_exe or the .ut failed then cannot trust anything here. Just fail out
	if (m_error != QAF_PASS) {
		break;
	}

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
	    cmd = "diff " + outFilename + " " + goldenFilename + " > /dev/null";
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
	      if (system(cmd.c_str())) { // returns 0 if pass > 0
		got_pass = true;
	      }
	      cmd = "grep TotalFail " + summaryFilename + " | grep \"=0\" > /dev/null";
	      if (system(cmd.c_str())) { // return 0 if fail > 0
		got_fail = true;
	      }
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
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_DMD_EXE_ERR);	    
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
	if (options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_FAIL) {
	  if (m_error != QAF_OK) {
	    m_error = QAF_OK;
	  } else {
	    m_error = static_cast<QAFStatusFlag>(m_error | QAF_XPCT_FAIL_ERR);
	  }
	}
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
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_DSC_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_APGC:
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_APG_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_LINK:
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_LINK_ERR);
	      break;
	    case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	      m_error = static_cast<QAFStatusFlag>(m_error | QAF_FILE_NOT_FOUND | QAF_SCRIPT_ERR);
	      break;
	    default:
	      break;
	    }
	  } else {
	    // use diff to compare the <testName>.out file against the golden file
	    cmd = "diff " + outFilename + " " + goldenFilename + " > /dev/null";
	    if (system(cmd.c_str())) {
	      m_error = static_cast<QAFStatusFlag> (m_error | QAF_CMP_FILE_ERR);
	    }
	  }
	}
	break;
      default:
	break;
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

    if (m_debug) {
      cout << endl << "Result = 0x" << m_error << endl;
    }
    if (checkError(makeTime, runTime) != 0) {
      qaCriteriaProps::getInstance()->unload();
      return m_error;
    }
    qaCriteriaProps::getInstance()->unload();
    return(m_error);
}

QAFStatusFlag qafRun::checkError(long long makeTime, long long runTime)
{
  m_makeTime = makeTime;
  m_runTime = runTime;
  return(m_error);
}

int qafRun::runCmd(std::string command) 
{
#if 0
  if (logfile) {
    if (logging) {
      command += " >> " + logFilename;
    } else {
      logging = true;
      command += " >& " + logFilename;
    }
  }
#endif

  if (m_debug) {
    cout << "\nINFO: Running: " << command << endl;
  }

  // Only output to the gui log window if the command in the script is not
  // of the form "sh -c "dsc ..." >& out.file" because the file redirect
  // doesn't work with wxExecute!
  if ((m_gui) && (command.find("sh -c", 0) != 0)) {
    MyPipedProcess *process = new MyPipedProcess(this, command);
    if ( (m_pidLast = wxExecute(command, wxEXEC_ASYNC, process)) == 0) {
      wxLogError(_T("Execution of '%s' failed."), command.c_str());
      delete process;
    } else {
      AddAsyncProcess(process);
    }

    while (m_running.GetCount() > 0) {
      wxGetApp().Yield(TRUE);
      wxMilliSleep(100);
    }
  } else {
    // Running in a terminal
    m_status = system(command.c_str());
  }

  return m_status;
}

void qafRun::OnIdle(wxIdleEvent& event)
{
    size_t count = m_running.GetCount();
    for ( size_t n = 0; n < count; n++ )
    {
        if ( m_running[n]->HasInput() )
        {
	  event.RequestMore();
        }
    }
}

void qafRun::OnTimer(wxTimerEvent& WXUNUSED(event))
{
    size_t count = m_running.GetCount();
    for ( size_t n = 0; n < count; n++ )
    {
      m_running[n]->HasInput();
    }
    wxWakeUpIdle();
}

void qafRun::OnProcessTerminated(MyPipedProcess *process, int status)
{
  m_status = status;
  RemoveAsyncProcess(process);
  
}

// ----------------------------------------------------------------------------
// MyProcess
// ----------------------------------------------------------------------------

void MyProcess::OnTerminate(int pid, int status)
{
  wxString msg;

  if (status == 0) {
    msg.sprintf("Process %u ('%s') Successful.\n", pid, m_cmd.c_str());
  } else {
    msg.sprintf("Process %u ('%s') Failed with exit code %d.\n", pid, m_cmd.c_str(), status);
  }
  
  qafFrame::getInstance()->getTestText()->AppendText(msg);
  //  m_parent->GetDialogTextBox()->AppendText(msg);
  //  m_parent->ShowLastPosition();
  
  // we're not needed any more
  delete this;
}

// ----------------------------------------------------------------------------
// MyPipedProcess
// ----------------------------------------------------------------------------

bool MyPipedProcess::HasInput()
{
  bool hasInput = false;
  wxString msg, str;

  if ( IsInputAvailable() ) {
    wxTextInputStream tis(*GetInputStream());

    // this assumes that the output is always line buffered
    msg << tis.ReadLine() << _T('\n');

    // Replace any unprintable characters with the icon
    std::string t(msg);
    for (std::string::iterator pos = t.begin(); pos != t.end(); ++pos) {
      if (static_cast<unsigned char>(*pos) > 127) {
	*pos = '';
      }
    }
    stringTowxString(t, str);

    qafFrame::getInstance()->getTestText()->AppendText(str);

    hasInput = true;
  }

  if ( IsErrorAvailable() ) {
    wxTextInputStream tis(*GetErrorStream());

    // this assumes that the output is always line buffered
    msg << tis.ReadLine() << _T('\n');

    // Replace any unprintable characters with the icon
    std::string t(msg);
    for (std::string::iterator pos = t.begin(); pos != t.end(); ++pos) {
      if (static_cast<unsigned char>(*pos) > 127) {
	*pos = '';
      }
    }
    stringTowxString(t, str);

    qafFrame::getInstance()->getTestText()->AppendText(str);
    
    hasInput = true;
  }

  return hasInput;
}

void MyPipedProcess::OnTerminate(int pid, int status)
{
  // show the rest of the output
  while ( HasInput() )
    ;

  m_parent->OnProcessTerminated(this, status);

  MyProcess::OnTerminate(pid, status);
}

/////////
/*******************************************************************************
Object: Clean a .qfc test case
*******************************************************************************/
QAFStatusFlag qafRun::Clean()
{
    std::string qfcBasename, qfcDirname, logFilename, makeFilename, outFilename, summaryFilename;
    std::string cmd;
    struct stat fileStat; // For file existance test
    m_error = QAF_OK;

    if (m_gui) {
      ::wxStreamToTextRedirector redirect(qafFrame::getInstance()->getTestText());
    }

    cout << endl << "====== CLEAN QFC file: " << m_qfcFilename << " ======" << endl; 

    // To get clean-up the test, change the directory to where the qfc file is
    std::string::size_type pos = m_qfcFilename.find_last_of('/');
    if (pos != std::string::npos) {
      qfcDirname = m_qfcFilename.substr(0, pos);
      qfcBasename = m_qfcFilename.substr(pos+1);
      if (m_debug) {
	cout << "\nINFO: Changing directory to: " << qfcDirname << endl;      
      }
      if (chdir(qfcDirname.c_str())) {
	cout << endl << "ERROR: Failed to change to directory containing Criteria File: " << 
	  qfcDirname << endl;
	m_error = QAF_FILE_NOT_FOUND;
      }
    } else {
      qfcBasename = m_qfcFilename;
    }

    if (checkError(0, 0) != 0) {
      return m_error;
    }
  
    // Get the criteria options
    CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcBasename)->getOptions();

    // will possibly need these files depending on the test type
    logFilename = qaCriteriaProps::getInstance(qfcBasename)->getLogFilename();
    outFilename = qaCriteriaProps::getInstance(qfcBasename)->getOutputFilename();
    summaryFilename = qaCriteriaProps::getInstance(qfcBasename)->getSummaryFilename();
    makeFilename = qaCriteriaProps::getInstance(qfcBasename)->getMakeFilename();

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
    
    // Clean the test program
    if (stat(makeFilename.c_str(), &fileStat) == 0) {
      cmd = "make -f " + makeFilename + " clean";
      if (runCmd(cmd)) {
	cout << endl << "WARNING: clean target not found in " << makeFilename
	     << " after --clean option specified." << endl;
      }
    }
    qaCriteriaProps::getInstance()->unload();
    return(m_error);
}




