// pre1709.cpp
//
// It generates the pre U1709 license keywords from the new license string saves to a file.

#include <string.h>
#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <algorithm>
#include "common.h"

using namespace std;

map<string, int> hints;
string           hwType;
string           filename;


bool printUsage(const char *arg0)
{
    const char *pos = strrchr(arg0, '/');
    const char *cmd = (pos ? pos + 1 : arg0);
    cout << "Usage: " << endl
         << " " << cmd << " -lic \"keys [hints]\" -o file" << endl << endl
         << " -lic : license keys and hints" << endl
         << "    keys : list of space delimited <key>:<count>:<modifier>" << endl
         << "           <key>      unique license key string" << endl
         << "           <count>    number of keys (a number greater than zero)" << endl
         << "           <modifier> license type info <type><expiration>" << endl
         << "                      <type>       N(Node locked) or F(Floating)" << endl
         << "                      <expiration> P(Permanent) or number(of days until expiration)" << endl
         << "    hints: list of space delimited <type> or <key>:<count>" << endl
         << "           <type>  DMDx, DMD, or XS" << endl
         << "           <key>   (DP | GX | MP)_(16M | 32M | 64M | 128M | 256M | 512M | 100 | 200)" << endl
         << "           <count> number of keys (a number greater than zero)" << endl << endl
         << " -o : file name to save generated pre 1709 license strings and the file will have up to three lines of string" << endl
         << "      SWLocked   = node locked software license keys" << endl
         << "      SWFloating = floating software license keys" << endl
         << "      HWLocked   = node locked hardware license keys" << endl << endl
         << "Example: " << endl << " % " << cmd
         << " -o lic.txt -lic \"Production:1:NP Development:1:NP VirtualTest:1:FP"
         << " SCAN:1:NP DSP:1:NP D96-M16M:5:NP GX-M16M:1:NP GX-F100M:9:NP"
         << " [DMDx DP_64M:1 DP_16M:1 GX_128M:1 GX_16M:1 GX_200:1 GX_100:1]\"" << endl;
    return false;
}

bool processArguments(int argc, char *argv[])
{
    string lic;
    for (int idx = 1; idx < argc; ++idx) {
        if (strcmp(argv[idx], "-lic") == 0 && idx + 1 < argc)
            lic = argv[++idx];
        else if (strcmp(argv[idx], "-o") == 0 && idx + 1 < argc)
            filename = argv[++idx];
        else {
            error("Invalid option", argv[idx]);
            return printUsage(argv[0]);
        }
    }

    if (lic.empty() || filename.empty())
        return printUsage(argv[0]);

    // search hint and remove hint from lic
    string hint;
    if (!searchHint(lic, hint))
        return false;

    // process keys
    if (!processKeys(lic))
        return false;

    // process hints
    if (!hint.empty()) {
        vector<string> hintTokens = getTokens(hint);

        for (vector<string>::iterator itr = hintTokens.begin(); itr != hintTokens.end(); ++itr) {
            vector<string> hintToks = getTokens(*itr, ':');

            switch (hintToks.size()) {
            case 1:
                if (hintToks[0] == "DMDx" || hintToks[0] == "DMD" || hintToks[0] == "DMDX")
                    hwType = "GEN";
                else if (hintToks[0] == "XS")
                    hwType = "FX1";
                break;

            case 2: {
                int count = strToNum(hintToks[1]);
                if (count < 1)
                    return error("Invalid hint count in", *itr);
                hints[hintToks[0]] = count;
                break;
            }

            default:
                return error("Invalid hint information", *itr);
            }
        }
    }

    return true;
}

set<string> getHwSystemKeys()
{
    set<string> keys;
    keys.insert("SCAN");
    keys.insert("MTO");
    keys.insert("DSP");
    keys.insert("HBF400");
    keys.insert("HBC4");
    keys.insert("HBC8");
    keys.insert("SWEPTS");
    keys.insert("UDS");
    return keys;
}

map<string, string> getHWHintMap()
{
    map<string, string> memMap;
    memMap["DP_16M"]  = "M16M";
    memMap["DP_32M"]  = "M32M";
    memMap["DP_64M"]  = "M64M";
    memMap["GX_16M"]  = "M16M";
    memMap["GX_32M"]  = "M32M";
    memMap["GX_64M"]  = "M64M";
    memMap["GX_128M"] = "M128M";
    memMap["GX_256M"] = "M256M";
    memMap["MP_512M"] = "M512M";
    memMap["GX_100"]  = "F100M";
    memMap["GX_200"]  = "F200M";
    return memMap;
}

int main(int argc, char *argv[])
{
    // process arguments
    if (!processArguments(argc, argv))
        return 0;

    // get hw system wide keys
    set<string> hwSystemKeys = getHwSystemKeys();

    typedef vector<pair<string, int> > KeyPairs;
    KeyPairs       hwLocked;
    vector<string> swLocked;
    vector<string> swFloating;
    bool           hasHBC = false;
    bool           hasHBF = false;

    for (vector<Key>::iterator itr = keys.begin(); itr != keys.end(); ++itr) {
        if (!itr->permanent()) // ignore if not FP nor NP
            continue;

        const string &key      = itr->key;
        bool          floating = itr->floating;

        // sw license keys
        if      (key == "Production")
            (floating ? swFloating.push_back("UD-PROD-F")    : swLocked.push_back("UD-PROD-L"));
        else if (key == "Development")
            (floating ? swFloating.push_back("UD-DEV-F")     : swLocked.push_back("UD-DEV-L"));
        else if (key == "Examinator")
            (floating ? swFloating.push_back("UD-SECSGEM-F") : swLocked.push_back("UD-SECSGEM-L"));
        else if (key == "FusionGem")
            (floating ? swFloating.push_back("UD-SECSGEM-F") : swLocked.push_back("UD-SECSGEM-L"));
        else if (key == "VirtualTest")
            (floating ? swFloating.push_back("UD-VTMX-F")    : swLocked.push_back("UD-VTMX-L"));
        else if (hwType.empty() || floating) // ignore if no hw type is defined in hint or floating
            continue;
        // hw system wide license keys
        else if (hwSystemKeys.find(key) != hwSystemKeys.end()) {
            if (key == "SWEPTS")
                hwLocked.push_back(make_pair(string("SSP"), 0));
            else if (key == "HBC4" && itr->count == 2)
                hwLocked.push_back(make_pair(string("HBC8"), 0));
            else
                hwLocked.push_back(make_pair(key, 0));

            if (key.find("HBC") == 0)
                hasHBC = true;
            else if (key.find("HBF") == 0)
                hasHBF = true;
        }
    }

    if (hasHBC && !hasHBF)
        hwLocked.push_back(make_pair(string("HBF250"), 0));
    else if (hasHBF && !hasHBC)
        hwLocked.push_back(make_pair(string("HBC2"), 0));

    // add only UD-DEV-L if both defined
    vector<string>::iterator pitr = find(swLocked.begin(), swLocked.end(), "UD-PROD-L");
    if (pitr != swLocked.end()) {
        vector<string>::iterator ditr = find(swLocked.begin(), swLocked.end(), "UD-DEV-L");
        if (ditr != swLocked.end())
            swLocked.erase(pitr);
    }

    // get memory type and frequency mapping from hint key to legacy key
    map<string, string> hintMap = getHWHintMap();

    // search mem type and frequency keys in hints
    for (map<string, int>::iterator hItr = hints.begin(); hItr != hints.end(); ++hItr) {
        map<string, string>::iterator itr = hintMap.find(hItr->first);
        if (itr == hintMap.end())
            continue;

        const string &keyword = itr->second;

        // search the same key
        KeyPairs::iterator hwItr = hwLocked.begin();
        for ( ; hwItr != hwLocked.end(); ++hwItr)
            if (hwItr->first == keyword)
                break;

        if (hwItr != hwLocked.end()) // found the key
            hwItr->second += hItr->second;
        else // new key
            hwLocked.push_back(make_pair(keyword, hItr->second));
    }

    // nothing to write
    if (swLocked.empty() && swFloating.empty() && hwLocked.empty()) {
        error("No license string is generated");
        return 0;
    }

    // open file to generate
    ofstream fstrm(filename.c_str(), ofstream::trunc);
    if (!fstrm.good()) {
        error("Failed to open", filename);
        return 0;
    }

    // save to file
    if (!swLocked.empty()) {
        fstrm << "SWLocked =";
        for (vector<string>::iterator itr = swLocked.begin(); itr != swLocked.end(); ++itr)
            fstrm << " " << *itr;
        fstrm << endl;
    }
    if (!swFloating.empty()) {
        fstrm << "SWFloating =";
        for (vector<string>::iterator itr = swFloating.begin(); itr != swFloating.end(); ++itr)
            fstrm << " " << *itr;
        fstrm << endl;
    }
    if (!hwLocked.empty()) {
        fstrm << "HWLocked = " << hwType;
        for (KeyPairs::iterator itr = hwLocked.begin(); itr != hwLocked.end(); ++itr) {
            fstrm << " " << itr->first;
            if (itr->second > 0)
                fstrm << " " << itr->second;
        }
        if (hwType == "FX1")
            fstrm << " VX200 0";
        fstrm << endl;
    }

    return 1;
}
