#ifndef FILE_FUNCTIONS_H
#define FILE_FUNCTIONS_H

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <iomanip>

using namespace std;

namespace LTXCapps
{

class LogData
{
public:
    ofstream outFile;
    ifstream inFile;
    LogData(const char *FileName,int do_append);
    LogData(const char *FileName);
    void PrintContents(const char *FileName);
    ~LogData();
private:
    void Warning();
};

}
#endif
