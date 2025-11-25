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
//   Date:         April, 4, 2007
//
//   Author:       James Abbate
//
//   Description:  Create, a QA Framework Criteria file using the XML parser
//
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date        Rev ID.   Author       Description
//   --------    ------   --------      -------------------------------------
//   04/04/2005     1.0     Jim Abbate   Create
//
//=============================================================================

// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
#define COMPONENT "QA_GEN"
#define CCASE_ID_STR ""
#define CCASE_BUGFIX_LABEL ""
#define BASELINE "N/A - not an official release"
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <sys/param.h>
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

//----------------------------------------------------------------------------
// Forward declarations
//----------------------------------------------------------------------------
void printCriteria(CSCQaCriteriaOptions& options);

//----------------------------------------------------------------------------
// Globals variables
//----------------------------------------------------------------------------

/*******************************************************************************
Name: main
Parameters: argc, argv - command line options
Object: Start the qafGen process by reading the command line parameters
*******************************************************************************/
int main(int argc, char *argv[])
{

    std::string CCVersion = CCASE_ID_STR;
    std::string CCBaseline = BASELINE;
    std::string inFilename, qfcFilename;
    std::string optval, testname, description;
    std::string minswrev = "x.x.x";
    std::string maxswrev = "x.x.x";
    CSCQaCriteriaOptions::QaTestType       type = CSCQaCriteriaOptions::QA_FUNCTIONAL_TEST;

    // Initialize the XML result handler
    CSCCmdResult::initXML();

    // Get the fixture type XML file
    CSCQafFilterOptions& filterOptions = qafFilterProps::getInstance()->getOptions();
    std::map<std::string, long unsigned int>fixtureTypes = filterOptions.getFixtureType();
    std::map<std::string, long unsigned int>::const_iterator ftPos;
    long unsigned int defaultFixture = fixtureTypes["Any"]; // initialize to the default
    long unsigned int fixture = 0;

    CSCQaCriteriaOptions::QaTestResultType result = CSCQaCriteriaOptions::QA_RESULT_NONE;
    CSCQaCriteriaOptions::QaProgramType program = CSCQaCriteriaOptions::QA_PROG_DMD_EXE;
    CSCQaCriteriaOptions::QaTesterMode mode = CSCQaCriteriaOptions::QA_TESTER_BOTH;
    CSCQaCriteriaOptions::QaTesterType testerType = CSCQaCriteriaOptions::QA_TESTER_TYPE_D;

    bool debug = false;
    bool print = false;
    bool overwrite = false;
    bool status = true;
    bool script = false;
    bool uselogfileforcompare = false;
    QAFStatusFlag opterr = QAF_OK;
    unsigned int maxtime = 0;

    std::vector<std::string> results;
    std::vector<std::string>::iterator pos;
    std::string::size_type idx1, idx2;

    inFilename.erase();

    /* Implement command line parsing using getopts from src/common */
    Options listOpts;
    int switchInt;

    // Option 0 --    Short   Long	      Description	      Take args?
    listOpts.addOption("v", "version",   "Display version",          false);
    // Option 1 
    listOpts.addOption("d", "debug",     "Print Debug messages ",     false);
    // Option 2
    listOpts.addOption("o", "overwrite", "Overwrite existing Criteria file ", false);
    // Option 3
    listOpts.addOption("q", "quiet",  "No Standard Output ", false);
    // Option 4
    listOpts.addOption("p", "print",  "Print QA Criteria file only ", false);
    // Option 5
    listOpts.addOption("N",  "name",   "Test Name [80 character max] ", true);
    // Option 6
    listOpts.addOption("D",  "description",   "Test Description [80 character max] ", true);
    // Option 7
    listOpts.addOption("L",  "minswrev",   "Minimum supported software revision [string]", true);
    // Option 8
    listOpts.addOption("G",  "maxswrev",   "Maximum supported software revision [string]", true);
    // Option 9
    listOpts.addOption("S",  "status",   "Status [enable|disable] ", true);
    // Option 10
    listOpts.addOption("T",  "type",   "Type [functional|regression|performance] ", true);
    // Option 11
    listOpts.addOption("R",  "result", "Result Type(s) [pass:fail:dont_care:compare_file] ", true);
    // Option 12
    std::string fixtureChoices;
    fixtureChoices = "Fixture [";
    for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {
      fixtureChoices += (*ftPos).first + ":";
    }
    fixtureChoices[fixtureChoices.length()-1] =']';
    fixtureChoices += " ";
    listOpts.addOption("F",  "fixture", fixtureChoices.c_str(), true);
    // Option 13
    listOpts.addOption("P",  "program", "Program Type [exe|dsc|apgc|Link|script|hut|aut] ", true);
    // Option 14
    listOpts.addOption("C",  "script", "Use Command Script [enable|disable] ", true);
    // Option 15
    listOpts.addOption("M",  "mode", "Tester Mode [online|offline|both] ", true);
    // Option 16 
    listOpts.addOption("B",  "benchmark", "Max elapsed time to execute performance test [seconds: integer] ", true);
    // Option 17 
    listOpts.addOption("",  "",  "And the Job, STIL or APG Filename to test.", true);
    // Option 18
    listOpts.addOption("U",  "uselogfile", "Use Logfile for Compare [enable|disable] ", true);
    // Option 19
    listOpts.addOption("t",  "tester",  "Tester Type(s) [D:X:P] ", true);


    if (listOpts.parseOptions(argc, argv))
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
	    case 2: 	// Option: overwrite
	      overwrite = true;
	      break;
	    case 3: 	// Option: quiet
	      int fd;
	      if ((fd = open("/dev/null", O_RDWR)) != -1) {
		dup2(fd, 1); // Don't show stdout.
		close(fd);
	      }
	      break;
	    case 4: 	// Option: print only
	      print = true;
	      debug = true;
	      break;
	    case 5: 	// Test Name
	      testname = listOpts.getArgs(switchInt);
	      break;
	    case 6: 	// Test Description
	      description = listOpts.getArgs(switchInt);
	      break;
	    case 7: 	// Minimum supports SW Revision
	      minswrev = listOpts.getArgs(switchInt);
	      break;
	    case 8: 	// Maximum supports SW Revision
	      maxswrev = listOpts.getArgs(switchInt);
	      break;
	    case 9: 	// Status - enable or disable test
	      optval = listOpts.getArgs(switchInt);
	      // Default is true (enable) so only check for "disable"
	      if ( (optval[0] == 'd') || (optval[0] == 'D') ) {
		status = false;
	      } else {
		status = false;
	      }
	      break;
	    case 10: 	// Type: functional/regression/performance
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
	    case 11: 	// Result Type(s) [pass:fail:dont_care:compare_file] ", true);
	      optval = listOpts.getArgs(switchInt);
	      // yuck. cannot have multiple -R's so need to parse this up (ex: -R pass:c:stdf)
	      results.clear();
	      idx1=0;
	      idx2 = optval.find(':', idx1);
	      if (idx2 == std::string::npos) {
		// There has to be at least one type so get it
		results.push_back(optval);
	      } else {
		// There are more than one so grab each of them
		while (idx2 != std::string::npos) {
		  results.push_back(optval.substr(idx1, idx2-idx1));
		  idx1 = idx2+1;
		  idx2 = optval.find(':', idx1);
		}
		// Grab the last one
		results.push_back(optval.substr(idx1));
	      }
	      for (pos = results.begin(); pos != results.end(); ++pos) {
		if ( ((*pos)[0] == 'p') || ((*pos)[0] == 'P') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)result;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_EXPECT_PASS;
		  ordType = type1 | type2;
		  result = (CSCQaCriteriaOptions::QaTestResultType)ordType;
		} else if ( ((*pos)[0] == 'f') || ((*pos)[0] == 'F') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)result;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_EXPECT_FAIL;
		  ordType = type1 | type2;
		  result = (CSCQaCriteriaOptions::QaTestResultType)ordType;
		} else if ( ((*pos)[0] == 'd') || ((*pos)[0] == 'D') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)result;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_DONT_CARE;
		  ordType = type1 | type2;
		  result = (CSCQaCriteriaOptions::QaTestResultType)ordType;
		} else if ( ((*pos)[0] == 'c') || ((*pos)[0] == 'C') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)result;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_CMP_FILE;
		  ordType = type1 | type2;
		  result = (CSCQaCriteriaOptions::QaTestResultType)ordType;
		} else {
		  fprintf(stderr, "\nERROR:Result Type must be one or more of [pass|fail|dont_care|compare_file] separated by colons\n");
		  opterr = QAF_PARAM_ERR;
		}
	      }
	      break;
	    case 12:
	      // like: single193:dual193:threeBoard193:shorts:2shorts:VIS16:dmsi_loopback:none:any
	      // Requires the whole string to be typed in
	      optval = listOpts.getArgs(switchInt);
	      // yuck. cannot have multiple -F's so need to parse this up (ex: -F 1:d:t)
	      results.clear();
	      idx1=0;
	      idx2 = optval.find(':', idx1);
	      if (idx2 == std::string::npos) {
		// There has to be at least one type so get it
		results.push_back(optval);
	      } else {
		// There are more than one so grab each of them
		while (idx2 != std::string::npos) {
		  results.push_back(optval.substr(idx1, idx2-idx1));
		  idx1 = idx2+1;
		  idx2 = optval.find(':', idx1);
		}
		// Grab the last one
		results.push_back(optval.substr(idx1));
	      }
	      for (pos = results.begin(); pos != results.end(); ++pos) {
		if (fixtureTypes.find(*pos) != fixtureTypes.end()) {
		  fixture = fixture | fixtureTypes[*pos];
		} else {
		  fprintf(stderr, "\nERROR:Fixture (%s) must be one or more of %s\n", 
			  (*pos).c_str(), fixtureChoices.c_str());
		  opterr = QAF_PARAM_ERR;
		}
	      }
	      break;
	    case 13: 	// Program Type: exe|dsc|apgc|link
	      optval = listOpts.getArgs(switchInt);
	      if ( (optval[0] == 'e') || (optval[0] == 'E') ) {
		program = CSCQaCriteriaOptions::QA_PROG_DMD_EXE;
	      } else if ( (optval[0] == 'd') || (optval[0] == 'D') ) {
		program = CSCQaCriteriaOptions::QA_PROG_DSC;
	      } else if ( (optval[0] == 'l') || (optval[0] == 'L') ) {
		program = CSCQaCriteriaOptions::QA_PROG_LINK;
	      } else if ( (optval[0] == 's') || (optval[0] == 'S') ) {
		program = CSCQaCriteriaOptions::QA_PROG_SCRIPT;
		script = true;		
	      } else if ( (optval[0] == 'h') || (optval[0] == 'H') ) {
		program = CSCQaCriteriaOptions::QA_PROG_HUT_TEST;
	      } else if ( ((optval[0] == 'a') && (optval[1] == 'o')) || 
			  ((optval[0] == 'A') && (optval[1] == 'P'))) {
		program = CSCQaCriteriaOptions::QA_PROG_APGC;
	      } else if ( ((optval[0] == 'a') && (optval[1] == 'u')) || 
			  ((optval[0] == 'A') && (optval[1] == 'U'))) {
		program = CSCQaCriteriaOptions::QA_PROG_AUT_TEST;
	      } else {
		fprintf(stderr, "\nERROR:Program must be one of [exe|dsc|apgc|Link|script|hut|aut]\n");
		opterr = QAF_PARAM_ERR;
	      }
	      break;
	    case 14: 	// Command Script - enable or disable test
	      optval = listOpts.getArgs(switchInt);
	      // Default is false (disable) so only check for "enable"
	      if ( (optval[0] == 'e') || (optval[0] == 'E') ) {
		script = true;
	      } else {
		script = false;
	      }
	      break;
	    case 15: 	// Tester Mode: online|offline|both
	      optval = listOpts.getArgs(switchInt);
	      if ((optval.length() < 2) && (optval[0] != 'b') && (optval[0] != 'B') ) {
		fprintf(stderr, "\nERROR:Tester Mode must be one of [online|offline|both]\n");
		opterr = QAF_PARAM_ERR;
	      } else {
		if ( (optval[0] == 'b') || (optval[0] == 'B') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_BOTH;
		} else if ( (optval[1] == 'n') || (optval[1] == 'N') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_ONLINE;
		} else if ( (optval[1] == 'f') || (optval[1] == 'F') ) {
		  mode = CSCQaCriteriaOptions::QA_TESTER_OFFLINE;
		} else {
		  fprintf(stderr, "\nERROR:Tester Mode must be one of [online|offline|both]\n");
		  opterr = QAF_PARAM_ERR;
		}
	      }
	      break;
	    case 16: 	// Maximum Benchmark Time
	      optval = listOpts.getArgs(switchInt);
	      maxtime = atoi(optval.c_str());
	      break;
	    case 17: 	// Optionless 'is the jobfile
	      inFilename = listOpts.getArgs(switchInt);
	      break;
	    case 18: 	// Use Logfile for Compare - enable or disable test
	      optval = listOpts.getArgs(switchInt);
	      // Default is false (disable) so only check for "enable"
	      if ( (optval[0] == 'e') || (optval[0] == 'E') ) {
		uselogfileforcompare = true;
	      } else {
		uselogfileforcompare = false;
	      }
	      break;
	    case 19: 	// "Tester Type(s) [D:X:P] ", true);
	      optval = listOpts.getArgs(switchInt);
	      testerType = CSCQaCriteriaOptions::QA_TESTER_TYPE_NONE;

	      // yuck. cannot have multiple -t's so need to parse this up (ex: -t D:X )
	      results.clear();
	      idx1=0;
	      idx2 = optval.find(':', idx1);
	      if (idx2 == std::string::npos) {
		// There has to be at least one type so get it
		results.push_back(optval);
	      } else {
		// There are more than one so grab each of them
		while (idx2 != std::string::npos) {
		  results.push_back(optval.substr(idx1, idx2-idx1));
		  idx1 = idx2+1;
		  idx2 = optval.find(':', idx1);
		}
		// Grab the last one
		results.push_back(optval.substr(idx1));
	      }
	      for (pos = results.begin(); pos != results.end(); ++pos) {
		if ( ((*pos)[0] == 'D') || ((*pos)[0] == 'd') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)testerType;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_TESTER_TYPE_D;
		  ordType = type1 | type2;
		  testerType = (CSCQaCriteriaOptions::QaTesterType)ordType;
		} if ( ((*pos)[0] == 'X') || ((*pos)[0] == 'x') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)testerType;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_TESTER_TYPE_X;
		  ordType = type1 | type2;
		  testerType = (CSCQaCriteriaOptions::QaTesterType)ordType;
		} if ( ((*pos)[0] == 'P') || ((*pos)[0] == 'p') ) {
		  unsigned long type1, type2, ordType;
		  type1 = (unsigned long)testerType;
		  type2 = (unsigned long)CSCQaCriteriaOptions::QA_TESTER_TYPE_P;
		  ordType = type1 | type2;
		  testerType = (CSCQaCriteriaOptions::QaTesterType)ordType;
		} 
		if (testerType == CSCQaCriteriaOptions::QA_TESTER_TYPE_NONE) {
		  fprintf(stderr, "\nERROR:Tester Type must be one or more of [D|X|P] separated by colons\n");
		  opterr = QAF_PARAM_ERR;
		}
	      }
	      break;
	    default:
	      break;
	    }
	}

    /* In case we make them global, allow another program to cycle the options */
    listOpts.restoreCycle(); 

    // Make sure we have a filename to use as the basename
    if (inFilename.empty()) {
      fprintf(stderr, "\nERROR: Missing required JOB, STIL or APG file argument.\n");
      opterr = QAF_FILE_NOT_FOUND;
    }

    // If a benchmark test, make sure we have a maximum time
    if (type == CSCQaCriteriaOptions::QA_PERFORMANCE_TEST) {
      if (maxtime == 0) {
	fprintf(stderr, "\nERROR: Benchmark test missing benchmark maximum time argument.\n");
	opterr = QAF_PARAM_ERR;
      }
    }

    if (opterr) {
      fprintf (stderr, "\nAborting...\n");
      exit(opterr);
    }

    // Convert jobfile to the criteria file
    qfcFilename = replaceExt(inFilename, ".qfc");
    if (debug)
      cout << qfcFilename << endl;

    // If no test name given then use the QFC name
    if (testname.empty()) {
      testname = qfcFilename;
    }

    CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(qfcFilename)->getOptions();

    // Print the existing values before calling qacGen
    if (debug) {
      printCriteria(options);
      // If print only, then don't change anything.
      if (print) {
	exit(0);
      }
    }

    /*  If overwite flag is not set, then don't overwrite an existing makefile */
    struct stat buf;
    if ((!overwrite) && (stat(qfcFilename.c_str(), &buf) == 0)) {
      fprintf(stderr, "\nERROR: Output File Exists: %s\nUse the \"--overwrite\" command line argument if desired and try again.\n", qfcFilename.c_str());
      exit(QAF_PARAM_ERR);
    }

    // Set the new values in the properties class
    if (!testname.empty())
      options.setTestName(testname);
    if (!description.empty())
      options.setTestDesc(description);
    if (!minswrev.empty())
      options.setMinSwVersion(minswrev);
    if (!maxswrev.empty())
      options.setMaxSwVersion(maxswrev);
    options.setTestType(type);
    options.setOption(CSCQaCriteriaOptions::QaTestStatus, status);
    options.setOption(CSCQaCriteriaOptions::QaCmdScript, script);
    options.setOption(CSCQaCriteriaOptions::QaUseLogForCompare, uselogfileforcompare);
    options.setTesterMode(mode);
    options.setMaxTestTime(maxtime);
    options.setTestResultType(result, false);
    options.setTesterType(testerType);
    if (fixture == 0) {
      options.setFixtureType(defaultFixture);
    } else {
      options.setFixtureType(fixture);
    }
    options.setProgramType(program);

    // Save the new values
    qaCriteriaProps::getInstance()->save();

    if (debug) 
      cout << "****** Create QA Criteria File \"" << qfcFilename << "\" OK ******" << endl;
    exit(0);     
}
