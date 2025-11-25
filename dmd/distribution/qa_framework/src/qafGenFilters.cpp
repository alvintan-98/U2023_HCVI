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
#define COMPONENT "QA_FILT"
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
#include "qafFilterProps.h"
#include "qaParserUtils.h"
#include "qacTypes.h"
using namespace std;

//----------------------------------------------------------------------------
// Forward declarations
//----------------------------------------------------------------------------
void printFilters(CSCQafFilterOptions& options);

//----------------------------------------------------------------------------
// Globals variables
//----------------------------------------------------------------------------

/*******************************************************************************
Name: main
Parameters: argc, argv - command line options
Object: Start the qafGenFilters process by reading the command line parameters
*******************************************************************************/
int main(int argc, char *argv[])
{

    std::string CCVersion = CCASE_ID_STR;
    std::string CCBaseline = BASELINE;
    std::string optval, fixture;
    long unsigned int value;

    bool debug = false;
    bool print = false;
    bool add_fix = false;
    bool add_val = false;
    QAFStatusFlag opterr = QAF_OK;

    /* Implement command line parsing using getopts from src/common */
    Options listOpts;
    int switchInt;

    // Option 0 --    Short   Long	      Description	      Take args?
    listOpts.addOption("v", "version",   "Display version",          false);
    // Option 1 
    listOpts.addOption("d", "debug",     "Print Debug messages ",     false);
    // Option 2
    listOpts.addOption("p", "print", "Print Contents ", false);
    // Option 3
    listOpts.addOption("f",  "fixture", "New Fixture to add", true);
    // Option 4
    listOpts.addOption("n",  "value", "Enumerated value for fixture", true);


    if (listOpts.parseOptions(argc, argv)) {
      while ((switchInt = listOpts.cycleOptions()) >= 0) {
	  switch(switchInt)
	    {
	    case 0:		// Option 'version'
	      cout << "Version ID: " << CCVersion << endl;
	      cout << "Baseline:   " << CCBaseline << endl;
	      break;
	    case 1: 	// Option: debug
	      debug = true;
	      break;
	    case 2: 	// Option: print only
	      print = true;
	      debug = true;
	      break;
	    case 3: 	// new fixture name
	      fixture = listOpts.getArgs(switchInt);
	      add_fix = true;
	      break;
	    case 4: 	// new fixture name
	      value = static_cast<unsigned long int>(atoll(listOpts.getArgs(switchInt).c_str()));
	      add_val = true;
	      break;
	    default:
	      break;
	    }
      }
    }

    /* In case we make them global, allow another program to cycle the options */
    listOpts.restoreCycle(); 

    // Initialize the XML result handler
    CSCCmdResult::initXML();

    CSCQafFilterOptions& options = qafFilterProps::getInstance()->getOptions();

    if (add_fix && add_val) {
      options.addFixtureType(fixture, value);
    }

    // Print the existing values before calling qacGen
    if (debug) {
      printFilters(options);
      // If print only, then don't change anything.
      if (print) {
	exit(0);
      }
    }

    // Save the new values
    qafFilterProps::getInstance()->save();

    if (debug) 
      cout << "****** QAF Filter File Updated ******" << endl;
    exit(opterr);     
}


void printFilters(CSCQafFilterOptions& options)
{

  std::map<std::string, long unsigned int>fixtureTypes = options.getFixtureType();
  std::map<std::string, long unsigned int>::const_iterator ftPos;

  printf("\nFixture Types\n");
  for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {
    printf("  %s=0x%lx\n", (*ftPos).first.c_str(), (*ftPos).second);
  }
}
