// licconv_hw.cpp
//
// Execute "make" to build the executable.
//

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include "string.h"

using namespace std;

struct Line
{
    Line(const string &org, vector<string> &strs, bool conv) : original(org),
                                                               strings(strs),
                                                               convert(conv)
    {
    }

    bool isFloating() const
    {
        const string &str = strings[5]; // floating
        if (str == "L")
            return false;
        if (str == "F")
            return true;

        cout << "Error: Unexpected string '" << str << "' (expect L or F)" << endl;
        return false;
    }

    string         original;
    vector<string> strings;
    bool           convert; // convert hw string

    string newHwString; // converted from legacy hwString
};

typedef vector<pair<string, int> > KeyValueArr;

bool         isGX = false;
vector<Line> lines;
std::string  outputFile;
set<string>  hwSystemKeys;
set<string>  hwLegacyMemKeys; // legacy vector memory keywords

inline int strToNum(const string &str)
{
    return (str.find_first_not_of("0123456789") == str.npos ? atoi(str.c_str()) : -1);
}

inline void addToken(string &str, const string &tok, bool floating, int num = 1)
{
    char buf[256];
    snprintf(buf, 256, "%s:%d:%s", tok.c_str(), num, (floating ? "FP" : "NP"));

    if (!str.empty())
        str += " ";
    str += buf;
}

inline void addHint(string &str, const string &tok, int num = 1)
{
    char buf[256];
    snprintf(buf, 256, "%s:%d", tok.c_str(), num);

    if (!str.empty())
        str += " ";
    str += buf;
}

vector<string> getTokens(const string &str)
{
    // split the str to tokens

    vector<string> tokens;
    istringstream strm(str);

    do {
        string tok;
        strm >> tok;
        if (!tok.empty())
            tokens.push_back(tok);
    } while (strm);

    return tokens;
}

KeyValueArr getVectorMemType(vector<string> &tokens)
{
    KeyValueArr mems;

    // search for mem key and the number of boards of the key
    for (vector<string>::iterator itr = tokens.begin(); itr != tokens.end(); ++itr) {
        const string &tok = *itr;
        set<string>::iterator mItr = hwLegacyMemKeys.find(tok);
        if (mItr != hwLegacyMemKeys.end() && itr + 1 != tokens.end()) {
            int num = strToNum(*++itr); // number of boards of the mem key
            if (num >= 0)
                mems.push_back(make_pair(*mItr, num));
        }
    }

    return mems;
}

bool checkDuplicate(set<string> &defined, const string &key)
{
    if (defined.find(key) != defined.end()) {
        cout << "Error: Duplicate keywoards are not allowed: " << key << endl;
        return false;
    }

    defined.insert(key);
    return true;
}

void processVectorMem(string &str, string &hint, const KeyValueArr &memBrds, bool gx1, bool floating)
{
    if (memBrds.empty())
        return;

    enum type { M16M, M32M, M64M, M128M, M256M };
    vector<int> numBrds(5, 0);

    int numInstances = 0;

    for (KeyValueArr::const_iterator itr = memBrds.begin(); itr != memBrds.end(); ++itr) {
        const string &tok = itr->first;

        if (tok == "M128M") {
            numInstances += itr->second * 24; // 24 instances per board of GX1
            numBrds[M128M] += itr->second;
        }
        else if (tok == "M256M") {
            numInstances += itr->second * 48; // 48 instances per board of GX1
            numBrds[M256M] += itr->second;
        }
        else {
            int num = itr->second * (gx1 ? 3 : 1); // M16M: 1 instance of D96 or 3 instance of GX1
            if (tok == "M32M") {
                num *= 2; // 2 instances of D96 or 6 instances of GX1
                numBrds[M32M] += itr->second;
            }
            else if (tok == "M64M") {
                num *= 4; // 3 instances of D96 or 12 instances of GX1
                numBrds[M64M] += itr->second;
            }
            else
                numBrds[M16M] += itr->second;
            numInstances += num;
        }
    }

    addToken(str, (gx1 ? "GX-M16M" : "D96-M16M"), floating, numInstances);

    if (numBrds[M16M] > 0)
        addHint(hint, (gx1 ? "GX_16M" : "DP_16M"), numBrds[M16M]);
    if (numBrds[M32M] > 0)
        addHint(hint, (gx1 ? "GX_32M" : "DP_32M"), numBrds[M32M]);
    if (numBrds[M64M] > 0)
        addHint(hint, (gx1 ? "GX_64M" : "DP_64M"), numBrds[M64M]);
    if (numBrds[M128M] > 0)
        addHint(hint, "GX_128M", numBrds[M128M]);
    if (numBrds[M256M] > 0)
        addHint(hint, "GX_256M", numBrds[M256M]);
}

bool printUsage(const char *arg0)
{
    const char *pos = strrchr(arg0, '/');
    const char *cmd = (pos ? pos + 1 : arg0);
    cout << "Usage: " << endl
         << " " << cmd << " -i file -o file [-gx] -certs cert1 cert2 ..." << endl << endl
         << " -i     : U1709 magic file name" << endl
         << " -o     : maigc file name to save the converted output" << endl
         << " -gx    : convert to GX type. default is DP." << endl
         << " -certs : certificate numbers to convert the hw license string" << endl;
    return false;
}

bool readMagicFile(int argc, char *argv[])
{
    set<string> certs;
    string      inputFile;
    bool        isCerts = false;

    for (int idx = 1; idx < argc; ++idx) {
        if (strcmp(argv[idx], "-i") == 0 && idx + 1 < argc)
            inputFile = argv[++idx];
        else if (strcmp(argv[idx], "-o") == 0 && idx + 1 < argc)
            outputFile = argv[++idx];
        else if (strcmp(argv[idx], "-certs") == 0)
            isCerts = true;
        else if (strcmp(argv[idx], "-gx") == 0)
            isGX = true;
        else if (isCerts)
            certs.insert(argv[idx]);
        else {
            cout << "Invalid option" <<  argv[idx] << endl << endl;
            return printUsage(argv[0]);
        }
    }

    if (inputFile.empty() || outputFile.empty() || certs.empty())
        return printUsage(argv[0]);

    ifstream fstrm(inputFile.c_str());
    if (!fstrm.good()) {
        cout << "Error: Failed to open " << inputFile << endl;
        return false;
    }

    string aline;
    while (getline(fstrm, aline)) {
        // split string delimited by '|'
        stringstream ss(aline);
        string field;
        vector<string> strings;
        strings.reserve(24);
        while (getline(ss, field, '|'))
            strings.push_back(field);

        // convert if new hw string field is empty and certificate is found in certs
        // strings[0] is certificate number
        lines.push_back(Line(aline, strings, strings[21].empty() && certs.find(strings[0]) != certs.end()));
    }

    return true;
}

void processHwString(Line &line, vector<string> &tokens)
{
    // skip if not GEN
    if (tokens[0] != "GEN")
        return;

    // get vector memory keys
    KeyValueArr memBoards = getVectorMemType(tokens);

    string      hint = "DMDx";
    string      str;
    set<string> defined;

    int  f100m     = 0;
    int  f100mBrds = 0;
    int  f200mBrds = 0;
    bool floating  = line.isFloating();

    vector<string>::iterator endItr = tokens.end();
    for (vector<string>::iterator itr = tokens.begin() + 1; itr != tokens.end(); ++itr) {
        const string &tok = *itr;

        if (hwSystemKeys.find(tok) != hwSystemKeys.end()) {
            if (!checkDuplicate(defined, tok)) return;
            addToken(str, tok, floating);
        }
        else if (tok == "SSP")
            addToken(str, "SWEPTS", floating);
        else if ((tok == "F100M" || tok == "F200M") && itr + 1 != endItr) {
            int numInstances = (tok == "F200M" ? 6 : 3); // instances per board
            int numBrds      = strToNum(*++itr);
            f100m += numBrds * numInstances;

            if (tok == "F200M")
                f200mBrds += numBrds;
            else
                f100mBrds += numBrds;
        }
        else if (tok == "M512M" && itr + 1 != endItr) {
            int numBrds = strToNum(*++itr);
            addToken(str, "MP-M512M", floating, numBrds);
            addHint(hint, "MP_512M", numBrds);
        }
        else if (hwLegacyMemKeys.find(tok) != hwLegacyMemKeys.end())
            // vector memory keys are handled together below
            ++itr; // to skip # of boards value
    }

    processVectorMem(str, hint, memBoards, isGX, floating);

    // process frequency
    if (f100m > 0) {
        addToken(str, "GX-F100M", floating, f100m);
        if (f100mBrds > 0)
            addHint(hint, "GX_100", f100mBrds);
        if (f200mBrds > 0)
            addHint(hint, "GX_200", f200mBrds);
    }

    // save new string
    line.newHwString = str + " [ " + hint + " ]";
}

void buildHwKeys()
{
    // hw system wide keys
    hwSystemKeys.insert("SCAN");
    hwSystemKeys.insert("MTO");
    hwSystemKeys.insert("DSP");
    hwSystemKeys.insert("HBF400");
    hwSystemKeys.insert("HBC4");
    hwSystemKeys.insert("HBC8");
    hwSystemKeys.insert("SWEPTS");
    hwSystemKeys.insert("UDS");

    // legacy mem keys of DPIN96 & GX1
    hwLegacyMemKeys.insert("M16M");
    hwLegacyMemKeys.insert("M32M");
    hwLegacyMemKeys.insert("M64M");
    hwLegacyMemKeys.insert("M128M"); // GX1 only
    hwLegacyMemKeys.insert("M256M"); // GX1 only
}

int main(int argc, char *argv[])
{
    if (!readMagicFile(argc, argv))
        return 1;

    ofstream ostrm(outputFile.c_str(), ofstream::trunc);
    if (!ostrm.good()) {
        cout << "Error: Failed to open " << outputFile << endl;
        return 1;
    }

    // build hw license key lists
    buildHwKeys();

    // process each line
    for (vector<Line>::iterator itr = lines.begin(); itr != lines.end(); ++itr) {
        if (!itr->convert) {
            ostrm << itr->original << endl;
            continue;
        }

        // split hw string to tokens
        vector<string> tokens = getTokens(itr->strings[11]); // hwString

        // process hw string
        processHwString(*itr, tokens);

        // save to the output file
        int idx = 0;
        for ( ; idx < 21; ++idx)
            ostrm << itr->strings[idx] << "|";

        ostrm << itr->newHwString; // output new hw string

        int num = itr->strings.size();
        for ( ; idx < num; ++idx)
            ostrm << "|" << itr->strings[idx];
        ostrm << endl;
    }

    return 0;
}
