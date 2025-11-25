// fne.cpp
//
// It generates the FNE license keywords

#include <time.h>
#include <string.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "common.h"

using namespace std;

string mac;
string cert;
string filenameLocked;
string filenameFloating;

bool printUsage(const char *arg0)
{
    const char *pos = strrchr(arg0, '/');
    const char *cmd = (pos ? pos + 1 : arg0);
    cout << "Usage:" << endl
         << " " << cmd << " -lic string -mac address -cert num -floating file -locked file" << endl << endl
         << " -lic      : list of license keys in format of <key>:<count>:<modifier>" << endl
         << " -mac      : MAC address of the host" << endl
         << " -cert     : certificate number" << endl
         << " -locked   : output file name for node locked license keys (used only if -lic has node locked keys)" << endl
         << " -floating : output file name for floating license keys (used only if -lic has floating keys)" << endl << endl
         << "Examples: " << endl << " % " << cmd
         << " -lic \"Production:1:NP VirtualTest:1:FP SCAN:1:NP DSP:1:N30 D96-M16M:5:NP GX-M16M:27:NP GX-F100M:9:F365\""
         << " -mac 000babb2b7e5 -cert 1234 -locked llic.txt -floating flic.txt" << endl;

    return false;
}

bool processArguments(int argc, char *argv[])
{
    string lic;
    for (int idx = 1; idx < argc; ++idx) {
        if (strcmp(argv[idx], "-lic") == 0 && idx + 1 < argc)
            lic = argv[++idx];
        else if (strcmp(argv[idx], "-mac") == 0 && idx + 1 < argc)
            mac = argv[++idx];
        else if (strcmp(argv[idx], "-cert") == 0 && idx + 1 < argc)
            cert = argv[++idx];
        else if (strcmp(argv[idx], "-floating") == 0 && idx + 1 < argc)
            filenameFloating = argv[++idx];
        else if (strcmp(argv[idx], "-locked") == 0 && idx + 1 < argc)
            filenameLocked = argv[++idx];
        else {
            error("Invalid option", argv[idx]);
            return printUsage(argv[0]);
        }
    }

    if (lic.empty())
        return printUsage(argv[0]);
    if (mac.empty())
        return error("Missing -mac option");
    if (filenameFloating.empty() && filenameLocked.empty())
        return error("Missing -floating and -locked options");

    // convert mac to upper case
    transform(mac.begin(), mac.end(), mac.begin(), ::toupper);

    if (mac.find_first_not_of("0123456789ABCDEF") != mac.npos)
        return error("MAC address should consist of only 0123456789abcdefABCDEF");

    // search hint and remove hint from lic
    string hint;
    if (!searchHint(lic, hint))
        return false;

    // process keys
    if (!processKeys(lic))
        return false;

    return true;
}

void outputLine(ostringstream &strm, const Key &key)
{
    string date;
    if (key.permanent())
        date = "permanent";
    else { // get the date of (today + numDays)
        struct tm *t;
        time_t now = time(0);
        t = localtime(&now);
        t->tm_mday += key.numDays;
        mktime(t);

        char buf[80];
        strftime(buf, 80, "%e-%b-%Y", t); // dd-mmm-yyyy
        buf[3] = tolower(buf[3]);
        date = (buf[0] == ' ' ? buf + 1 : buf); // remove leading space
    }

    char buf[512];
    if (key.floating) // floating
        snprintf(buf, 512, "INCREMENT %-12s 1.0  %-12s %4d",
                 key.key.c_str(), date.c_str(), key.count);
    else              // node locked
        snprintf(buf, 512, "INCREMENT %-12s 1.0  %-12s %4d HOSTID=\"%s\"",
                 key.key.c_str(), date.c_str(), key.count, mac.c_str());
    strm << buf;

    if (!cert.empty())
        strm << " VENDOR_STRING=\"cert=" << cert << "\"";
    strm << endl;
}

void outputCommand(ofstream &strm, int argc, char *argv[])
{
    bool quotes = false;
    strm << "# Generated from:" << endl << "#";
    for (int idx = 0; idx < argc; ++idx) {
        if (quotes) {
            strm << " \"" << argv[idx] << "\"";
            quotes = false;
            continue;
        }

        strm << " " << argv[idx];

        if (strcmp(argv[idx], "-lic") == 0)
            quotes = true;
    }
    strm << endl << endl;
}

int main(int argc, char *argv[])
{
    // process arguments
    if (!processArguments(argc, argv))
        return 0;

    ostringstream floating;
    ostringstream locked;
    bool          firstFloating = true;
    for (vector<Key>::iterator itr = keys.begin(); itr != keys.end(); ++itr) {
        ostringstream &strm = (itr->floating ? floating : locked);
        if (itr->floating && firstFloating) {
            strm << "SERVER host \"" << mac << "\"" << endl << endl;
            firstFloating = false;
        }
        outputLine(strm, *itr);
    }

    const std::string fstr = floating.str();
    const std::string lstr = locked.str();

    if (fstr.empty() && lstr.empty()) {
        error("No license file is generated");
        return 0;
    }

    if (!fstr.empty()) {
        if (filenameFloating.empty()) {
            error("Missing -floating option");
            return 0;
        }
        ofstream fstrm(filenameFloating.c_str(), ofstream::trunc);
        if (!fstrm.good()) {
            error("Failed to open", filenameFloating);
            return 0;
        }

        outputCommand(fstrm, argc, argv);
        fstrm << fstr;
    }

    if (!lstr.empty()) {
        if (filenameLocked.empty()) {
            error("Missing -locked option");
            return 0;
        }
        ofstream fstrm(filenameLocked.c_str(), ofstream::trunc);
        if (!fstrm.good()) {
            error("Failed to open", filenameLocked);
            return 0;
        }

        outputCommand(fstrm, argc, argv);
        fstrm << lstr;
    }

    return 1;
}
