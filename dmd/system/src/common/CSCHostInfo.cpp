//*****************************************************************************
//
//  $Workfile: CSCHostInfo.cpp $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
// All rights reserved
//
// Description:
// This class is to get the Host information, such as CPU speed, Host name,
// Memory and Disk size and OS version and DMD software version
//
//
// @Author: Regine Tai
// @Version:
//*****************************************************************************
#include "CSCHostInfo.h"
#include "iostream"
#include <fstream>
#include <string>
#if !defined(_MSC_VER)
#include <unistd.h>
#include <sys/time.h>
#endif

#include <cstring>
#include <cstdlib>

using namespace std;

string CSCHostInfo::getCpuSpeed()
{
    string cpuFile("/proc/cpuinfo");
    ifstream inFile(cpuFile.c_str(), ios::in);
    if (!inFile) {
        return "unknown";
    }
    string word, tmp;
    while (!inFile.eof()) {
        inFile >> word;
        if (word.compare("cpu") == 0) {
            inFile >> word;
            if (word.compare("MHz") == 0) {
                inFile >> tmp >> word;
                return word;
            }
        }
    }
    return "unknown";
}

string CSCHostInfo::getHostName()
{
    char hostName[1024];
    gethostname(hostName, sizeof(hostName));
    return hostName;
}

CSCHostInfo::~CSCHostInfo()
{
    // empty
}




