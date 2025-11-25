//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: CheckFiles.cpp
// Created: Nov 18, 2013
// Description:
//

#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>

#include <string>
#include <map>
#include <iostream>
#include <sstream>

//#define SHOW_DEBUG

// The firmware revision maps are encapsulated in a class, in order to avoid
// the creation of global objects.
typedef std::map<std::string, std::string> str2strMap;
class FirmwareRevCheck {
	public:
		bool checkCPI(std::string bufStr, FILE *logfile);
		void resetMaps();
		static FirmwareRevCheck *getInstance();
		~FirmwareRevCheck();
	private:
		str2strMap CPI_previous_revision_map;
		str2strMap CPI_previous_fileName_map;
		static FirmwareRevCheck *_instance;
		// Don't allow copies.
		FirmwareRevCheck() {};
		FirmwareRevCheck(FirmwareRevCheck const &) {};
		void operator=(FirmwareRevCheck const &) {};
};
FirmwareRevCheck *FirmwareRevCheck::_instance = 0;

FirmwareRevCheck *FirmwareRevCheck::getInstance()
{
	if (_instance == 0) {
		_instance = new FirmwareRevCheck();
	}
	return _instance;
}

// Check to see if all CPIn firmware revs specified in the CDB file match each
// other, and likewise for the CPIq, CPId, and CPIx.  It is an architectural
// requirement that all CPI firmware revs are the same (within a given type).
// Args:
//   line    - current input line from the CDB file.
//   logfile - unit test message log
// Return:
//   true - is a match (i.e. okay), false - found a mismatch
bool FirmwareRevCheck::checkCPI(std::string bufStr, FILE *logfile)
{
	using namespace std;
	bool success = true;


	std::string const fwRevNames[] = {
		"CPIn=", "CPId=", "CPIx=", "CPIq=", "CPIxp=" }; 
	unsigned const NUM_REV_NAMES = sizeof(fwRevNames) / sizeof(fwRevNames[0]);
	std::string const fwFileNames[] = {
		"cpin_", "cpid_", "cpix_", "cpiq_", "cpixp_" }; 
	unsigned const NUM_FILE_NAMES = sizeof(fwFileNames) / sizeof(fwFileNames[0]);

	// First check for matching firmware rev number, e.g. CPIN="1.4.4"
	for (int r=0; r < NUM_REV_NAMES; ++r) {
		size_t pos = 0;
		if ((pos = bufStr.find(fwRevNames[r])) != string::npos) {
			size_t openQuote = bufStr.find('"', pos);
			if (openQuote > pos) {
				size_t closeQuote = bufStr.find('"', openQuote+1);
				if (closeQuote > openQuote) {
					int cpiLen = closeQuote-openQuote-1;
					std::string CPI_rev = bufStr.substr(openQuote+1, cpiLen);
#if SHOW_DEBUG
					cout << "raw CPI_rev = " << CPI_rev << endl;
#endif
					// Note that doing this comparison will create the map entry if it
					// does not exist, but it will be created with the empty string, so
					// comparison will work as intended.
					if (CPI_previous_revision_map[fwRevNames[r]] == "") {
						CPI_previous_revision_map[fwRevNames[r]] = CPI_rev;
					}
					else {
						if (CPI_previous_revision_map[fwRevNames[r]] != CPI_rev) {
							ostringstream buff;
							buff << "FAILURE: firmware rev " << CPI_rev << 
								" does not match previous rev " << CPI_previous_revision_map[fwRevNames[r]] ;
							cout << buff.str() << endl;
							fprintf(logfile, "%s\n", buff.str().c_str());
							success = false;
						}
					}
				}  // if closeQuote
			}  // if openQuote
		}  // if pos
	}  // for r

	// Next check firmware file name, e.g.
	// "/opt/ltx/FMI/Firmware/fpga/common/cpin/cpin_1_4_4.hexout"
	for (int r=0; r < NUM_FILE_NAMES; ++r) {
		size_t pos = 0;
		if ((pos = bufStr.find("LOAD_CMD=")) != string::npos) {
			size_t openQuote = bufStr.find('"', pos);
			if (openQuote > pos) {
				size_t closeQuote = bufStr.find('"', openQuote+1);
				if (closeQuote > openQuote) {
					int fileNameLen = closeQuote-openQuote-1;
					std::string fileName = bufStr.substr(openQuote+1, fileNameLen);
					if (fileName.find(fwFileNames[r]) != string::npos) {
#if SHOW_DEBUG
						cout << "fileName = " << fileName << endl;
#endif
						if (CPI_previous_fileName_map[fwFileNames[r]] == "") {
							CPI_previous_fileName_map[fwFileNames[r]] = fileName;
						}
						else {
							if (CPI_previous_fileName_map[fwFileNames[r]] != fileName) {
								ostringstream buff;
								buff << "FAILURE: file name " << fileName << 
									" does not match previous file " <<
									CPI_previous_fileName_map[fwFileNames[r]] ;
								cout << buff.str() << endl;
								fprintf(logfile, "%s\n", buff.str().c_str());
								success = false;
							}
						}
					} // if filename found
				}  // if closeQuote
			}  // if openQuote
		}  // if pos
	}  // for r

	return success;
}

// Clear / Reset the firmware revision maps.  This is done, for instance, when
// changing from one firmware database (CDB file) to the next.  CPI revision
// consistency is enforced only within a single software release.
void FirmwareRevCheck::resetMaps()
{
		CPI_previous_revision_map.clear();
		CPI_previous_fileName_map.clear();
}

bool CheckFile(const char *filename, FILE *logfile)
{
  if (logfile == NULL) {
    printf("FAILURE: CheckFile received a NULL logfile name\n");
    return false;
  }
  if (filename == NULL) {
    printf("FAILURE: CheckFile received a NULL filename\n");
    fprintf(logfile, "FAILURE: CheckFile received a NULL filename\n");
    return false;
  }

  printf("Reading %s\n", filename);

  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("FAILURE: Could not open %s.\n", filename);
    fprintf(logfile, "FAILURE: Could not open %s.\n", filename);
    return false;
  }

	// Clear / reset the firmware revision history at the beginning of each new
	// CDB file (database).
	FirmwareRevCheck::getInstance()->resetMaps();
  bool success = true;
  char buffer[5000];
  while(fgets(buffer, 5000, file) != NULL) {
    std::string bufStr(buffer);

    if (bufStr.size() < 2) 
      // too small to be a LOAD_CMD or a comment
      continue;

    // see if this is a comment or blank line and ignore if it is
    // first find the first non-whitespace
    std::size_t firstChar = bufStr.find_first_not_of(" ");
    if (firstChar == std::string::npos)
      // then all the characters are " " so this is a blank line
      continue;
    else if (bufStr.at(firstChar) == '<'  &&  bufStr.at(firstChar+1) == '!')
      // then this is a comment -- note that technically it must also 
      // end in "!>" but Bill F. is ok with this simple check
      continue;

    int cmdLoc = bufStr.find("LOAD_CMD");

    if (cmdLoc >= 0) {
      int openQuote = bufStr.find('"', cmdLoc);
      if (openQuote > cmdLoc) {
        int closeQuote = bufStr.find('"', openQuote+1);
        if (closeQuote > openQuote) {
          int fnameLen = closeQuote-openQuote-1;
          char firmwareFilename[fnameLen+1];
          strncpy(firmwareFilename, bufStr.c_str()+openQuote+1, fnameLen);
          firmwareFilename[fnameLen] = '\0';

          printf("Checking file: %s\n", firmwareFilename);
          fprintf(logfile, "%s\n", firmwareFilename);

          // make sure the file name begins /opt/ltx/FMI
          if (strncmp(firmwareFilename, "/opt/ltx/FMI", 12) != 0) {
            printf("FAILURE: Firmware file %s is not located under /opt/ltx/FMI\n",
                   firmwareFilename);
            fprintf(logfile, "FAILURE: Firmware file %s is not located under /opt/ltx/FMI\n",
                    firmwareFilename);
            success = false;
          }
          else {
            // if we can't open the file assume that means it is not there
            FILE *file = fopen(firmwareFilename, "r");
            if (file == NULL) {
              printf("FAILURE: Firmware file %s was not found\n", firmwareFilename);
              fprintf(logfile, "FAILURE: Firmware file %s was not found\n", firmwareFilename);
              success = false;
            }
            else
              fclose(file);
          }
        }
      }
    }

    bool fwmatch = FirmwareRevCheck::getInstance()->checkCPI(bufStr, logfile);
    if (fwmatch == false) {
      success = false;
    }
  }

  return success;
}


bool FindFiles(const char *path, FILE *logfile)
{
  if (path == NULL) {
    printf("FAILURE: Received NULL path to traverse\n");
    if (logfile) fprintf(logfile, "FAILURE: Received NULL path to traverse\n");
    return false;
  }

  // traverse path looking for all instances of CdbInsrumentsDepends.xml
  // first look in path itself
  DIR *dir = opendir(path);
  if (dir == NULL) {
    printf("FAILURE: Unable to read directory %s\n", path);
    if (logfile) fprintf(logfile, "FAILURE: Unable to read directory %s\n", path);
    return false;
  }

  printf("\n\nReading directory: %s\n", path);

  errno = 0;
  struct dirent *dent = NULL;
  struct dirent entry_;
  bool status = true;

  while (true) {
    errno = readdir_r(dir, &entry_, &dent);
    
    if (dent == NULL)  // no more entries in the directory
      break;

    if (errno != 0) {
      printf("FAILURE: An error occurred trying to read from directory %s\n", path);
      if (logfile) 
        fprintf(logfile, "FAILURE: An error occurred trying to read from directory %s\n", path);
      return false;
    }

    const char *fileName = dent->d_name;
    if (fileName == NULL) {
      printf("FAILURE: Got back NULL filename while reading from directory %s\n", path);
      if (logfile) 
        fprintf(logfile, "FAILURE: Got back NULL filename while reading from directory %s\n", path);
      return false;
    }

    if (strcmp(fileName, ".") == 0  ||  strcmp(fileName, "..") == 0)
      continue;

    // Combine path with filename
    std::string fullName(path);
    fullName.append("/");
    fullName.append(fileName);

    // Note: if we have any failures from the actual file checking we want to keep
    // going so we find all the failures that might occur
    if (dent->d_type == DT_DIR) {
      // if this entry is a directory traverse into it
      bool stat = FindFiles(fullName.c_str(), logfile);
      if (!stat) status = false;
    }
    else if (strcmp(fileName, "CdbInstrumentDepends.xml") == 0) {
      // we found an instruments file -- check all its firmware files
      bool stat = CheckFile(fullName.c_str(), logfile);
      if (!stat) status = false;
    }
  }

  closedir(dir);

  return status;
}

void OutputUsage()
{
  printf("Usage:  FMIConsistencyChecker \n");
  printf("Optional arguments:\n");
  printf("  -path <directory>   where directory is the path to traverse looking for CdbInstrumentDepends.xml files\n");
  printf("                      if not given, defaults to /opt/ltx/FMI/Definitions\n");
  printf("  -log <logfile>      outputs the list of firmware files found in all the xml files\n");
  printf("                      if not given defaults to ./FirmwareFiles.log\n");
  printf("  -help               ooutputs this help\n");
}

int main(int argc, char** args)
{
  // Note: I wanted to traverse starting from /opt/ltx/FMI, but that is a symbolic
  // link on our internal machines and readdir does not traverse the link so it
  // finds no files.  So had to add the Definitions directory but this should be ok.
  const char *defPath = "/opt/ltx/FMI/Definitions";
  const char *defLog = "./FirmwareFiles.log";

  const char *path = NULL;
  const char *log = NULL;
  bool usageValid = true;
  for (int arg = 1; arg < argc; arg++) {
    if (strcmp(args[arg], "-path") == 0  || strcmp(args[arg], "-p") == 0) {
      if (argc > arg) 
        path = args[++arg];
      else 
        usageValid = false;
    }
    else if (strcmp(args[arg], "-log") == 0 || strcmp(args[arg], "-l") == 0) {
      if (argc > arg) 
        log = args[++arg];
      else 
        usageValid = false;
    }
    else if (strcmp(args[arg], "-help") == 0 || strcmp(args[arg], "-h") == 0) {
      OutputUsage();
      return 0;
    }
    else 
      usageValid = false;
  }

  bool status = false;
  if (usageValid) {
    if (path == NULL)
      path = defPath;
    if (log == NULL)
      log = defLog;

    FILE *logFile = fopen(log, "w");
    if (logFile == NULL) {
      printf("FAILURE: unable to open logfile %s\n", log);
      status = false;
    }
    else {
      status = FindFiles(path, logFile);
      fclose(logFile);
    }
  }
  else {
    printf("FAILURE: FMIConsistencyChecker received invalid argument.\n");
    OutputUsage();
  }

  int retVal = 0;
  if (status) 
    printf("\nFMI Consistency Checker PASSED, logfile of Firmware files is:\n%s\n", log);
  else {
    printf("\nFMI Consistency Checker FAILED\n");
    retVal = 1;
  }

  //FindFiles("/opt/ltx/releases/diana_UDIG_151003.1118D/common/fpga");
  return retVal;
}


