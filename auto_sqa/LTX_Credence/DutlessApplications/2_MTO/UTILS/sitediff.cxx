// utility to extract bitmap site data from a datalog file.
// to recompile: g++ -ansi -pedantic-errors -Wall sitediff.cxx
//
#include <iostream>
#include <fstream>
using namespace std;

void removeOtherSites(const string &inFileStr, const string &outFileStr, const string &compare)
{
    ifstream inFile;
    ofstream outFile;

    inFile.open (inFileStr.c_str());
    if (!inFile) {
	cerr << "Unable to open file " << inFileStr;
	exit(1);   // call system to stop
    } 

    outFile.open (outFileStr.c_str());
    if (!outFile) {
	cerr << "Unable to open file " << outFileStr;
	exit(1);   // call system to stop
    } 

    string line;
    bool readingThisSite = false;

    while (!inFile.eof() ) {
	getline (inFile,line);
	if(strstr(line.c_str(), "Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description"))
	   break;

	if(strstr(line.c_str(), "Memory Bit Map")) {
	    if(strstr(line.c_str(), compare.c_str())) 
		readingThisSite = true;
	    else
		readingThisSite = false;
	}
	if(readingThisSite)
	    outFile << line << endl;
    }

    inFile.close();
    outFile.close();
}

int main(int argc, char *argv[])
{
    if(argc != 2) {
	cout << "Usage: sitediff <datalog_file_name>" << endl;
	exit(-1);
    }

    removeOtherSites(argv[1], "site_1.txt", "Site [1]");
    removeOtherSites(argv[1], "site_2.txt", "Site [2]");
    removeOtherSites(argv[1], "site_3.txt", "Site [3]");
    removeOtherSites(argv[1], "site_4.txt", "Site [4]");

    return 0;
}




















