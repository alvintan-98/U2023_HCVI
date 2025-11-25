#include "file_functions.h"
using namespace std;

namespace LTXCapps
{

LogData::LogData(const char *FileName, int do_append=0)
{
    if(do_append)
        outFile.open(FileName, ios::app);
    else
        outFile.open(FileName, ios::out);
    Warning();
}
LogData::LogData(const char *FileName)
{
    outFile.open(FileName, ios::out);
    Warning();
}
void LogData::Warning()
{
    if (!outFile )
    {
        cerr << "File could not be opened" << endl;
	exit(1);
    }
}
void LogData::PrintContents(const char *FileName)
{
    string a_line;
    if (!inFile.is_open())
    {
        inFile.open(FileName,ios::in);
	if (!inFile)
	{
	    cerr << "File could not be opened" << endl;
	    exit(1);
	}
    }
    else
        inFile.seekg(0,ios::beg);

    while(!inFile.eof())
    {
        getline(inFile,a_line);
	cout << a_line << endl;
    }
    inFile.close();

}
LogData::~LogData()
{
    if (outFile.is_open())
        outFile.close();
}
}

