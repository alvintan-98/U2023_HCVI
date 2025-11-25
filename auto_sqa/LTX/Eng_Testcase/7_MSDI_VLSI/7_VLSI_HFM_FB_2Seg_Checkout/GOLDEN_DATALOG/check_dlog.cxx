/*
  PROCEDURE

  Test Program Datalog Setup
  - N Output Multisite results in columns
  - Y Output extended data
  - N Output data for all segments
  - Y Collect test summary information
  - N Always output device information
  - N Always append object information to test text
  - N Apply uniform scaling to parametric test records
  - Set Functional Fail Count to 1000

  User & developer:

  - set datalog on
  - run program
  - Verify BINTOOL: Done and green for all 4 sites
  - datalog: save as /tmp/datalog.txt
  - > cd GOLDEN_DATALOG

  Developer only:

  - > check_dlog -creategoldenfiles [-debug]
  - Verify golden files are correct
  - Verify "Test Passed"

  User:

  - > check_dlog
  - Verify "Test Passed"

  COMPILE

   > g++ -g -ansi -pedantic-errors -Wall check_dlog.cxx -o check_dlog
*/

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool debug = false;
bool creategoldenfiles = false;

// Delete old datalog files
void DeleteOldNamedFiles()
{
    char cmd [512];
    sprintf(cmd, "rm -f /tmp/dlog_*.txt*");
    int result = system(cmd);
    if (debug)
	printf("cmd: %s. result: %d\n", cmd, result);
}

// open datalog.txt and break up into numbered files
void CreateNamedFiles(vector<string> &dlog_files)
{
    ifstream inFile;
    ofstream outFile;
    const string inFileStr("/tmp/datalog.txt");

    inFile.open (inFileStr.c_str());
    if (!inFile) {
	cerr << "Unable to open file " << inFileStr << endl;
	exit(1);
    }

    string line;
    int NumFiles = 0;
    bool WriteToFile = false;
   
    while (!inFile.eof() ) {
	getline (inFile,line);
	if(strstr(line.c_str(), "BEGIN DATALOG FILE")) {
	    WriteToFile = true;
	    if ( NumFiles > 0 )
		outFile.close();
	    NumFiles++;

	    string outFileStr = line.substr(line.find("dlog_"));
	    if(outFileStr.size() == 0) {
		cerr << "Invalid string " << line.c_str() << endl;
		exit(1);
	    } 
	    string outFilePathStr("/tmp/");
	    outFilePathStr += outFileStr;
	    outFile.open (outFilePathStr.c_str());
	    if (!outFile) {
		cerr << "Unable to open file " << outFileStr << endl;
		exit(1);
	    } 
	    dlog_files.push_back(outFileStr);
	}
	else if (strstr(line.c_str(), "END DATALOG FILE")) {
	    WriteToFile = false;
	}

	if (WriteToFile) {
	    outFile << line << endl;
	}
    }

    inFile.close();
    outFile.close();
}

// copy the just created files /tmp/<file> to gold_<file>
void CreateGoldenFiles(vector<string> &dlog_files)
{
    char cmd [512];
    char backupdir[512];
    int result;

    // backup old golden files into a time stamped directory
    time_t curtime = time(0); 
    tm now=*localtime(&curtime); 
    const char format[]="%Y%m%d%H%M%S_GOLDEN_DATALOG"; 
    if (strftime(backupdir, sizeof(backupdir)-1, format, &now) <= 0) {
	cerr << "strftime failed" << endl;
	exit(1);
    } 

    sprintf(cmd, "mkdir %s", backupdir);
    result = system(cmd);
    if (debug)
	printf("cmd: %s. result: %d\n", cmd, result);
    if (result) {
	cerr << cmd <<" failed" << endl;
	exit(1);
    } 

    sprintf(cmd, "mv gold_dlog_* %s", backupdir);
    result = system(cmd);
    if (debug)
	printf("cmd: %s. result: %d\n", cmd, result);

    vector<string>::const_iterator iter;
    for(iter=dlog_files.begin(); iter!=dlog_files.end(); ++iter) {
	sprintf(cmd, "cp -p /tmp/%s gold_%s", iter->c_str(), iter->c_str());
	result = system(cmd);
	if (debug)
	    printf("cmd: %s. result: %d\n", cmd, result);
	if (result) {
	    cerr << cmd <<" failed" << endl;
	    exit(1);
	} 
    }

    sprintf(cmd, "chmod 444 gold_dlog_*");
    result = system(cmd);
    if (debug)
	printf("cmd: %s. result: %d\n", cmd, result);
    if (result) {
	cerr << cmd <<" failed" << endl;
	exit(1);
    } 
}

// diff datalog files with golden files
void DiffFiles(vector<string> &dlog_files)
{
    int NumFails = 0;
    char cmd [512];
    char dlog[512];
    char gold[512];

    vector<string>::const_iterator iter;
    for(iter=dlog_files.begin(); iter!=dlog_files.end(); ++iter) {
	sprintf(dlog, "/tmp/%s", iter->c_str());
	sprintf(gold, "gold_%s", iter->c_str());
	sprintf(cmd, "diff %s %s", dlog, gold);
	int result = system(cmd);
	if (debug)
	    printf("cmd: %s. result: %d\n", cmd, result);
	if (result != 0) {
	    printf("%s failed\n", cmd);
	    ++NumFails;
	}
    }
    printf ("Number of fails = %d out of %d files\n", NumFails, dlog_files.size());
    if (NumFails == 0)
	printf ("Test Passed\n");
    else
	printf ("Test Failed\n");
}

void usage()
{
    cout << "check_dlog: " << endl;
    cout << "  -help " << endl;
    cout << "  -debug " << endl;
    cout << "  -creategoldenfiles (ENGINEERING ONLY)" << endl;
    exit(0);
}

void ParseInput(int argc, char *argv[])
{
    for (int i=1; i<argc; ++i) {
	if (strcmp(argv[i], "-help") == 0) {
	    usage();
	}
	else if (strcmp(argv[i], "-debug") == 0) {
	    debug = true;
	}
	else if (strcmp(argv[i], "-creategoldenfiles") == 0) {
	    creategoldenfiles = true;
	}
	else {
	    cout << "Unsupported argument " << argv[i] << endl;
	    usage();
	}
    }
}

int main(int argc, char *argv[])
{
    ParseInput(argc, argv);

    // delete old named datalog files
    DeleteOldNamedFiles();

    // open datalog.txt and break up into named files
    vector<string> dlog_files;
    CreateNamedFiles(dlog_files);

    if (creategoldenfiles) {
	// For eng only: create golden files
	CreateGoldenFiles(dlog_files);
    }

    // diff files and create test report
    DiffFiles(dlog_files);

    return 0;
}

