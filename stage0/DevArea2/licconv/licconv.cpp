// main.cpp
//
// Execute "make" to build the executable.
//
// It reads the legacy magic.txt and converts sw and hw license data to the new keywords.
// Any legacy keywords not supported by the new are ignored.
// It saves each line as below and the line will have 24 fields.
//
// original_text [ |0|0|0 ] | 0 | mac_address | converted_string | |
//
//   original_text    : original text from the legacy magic.txt
//   [ |0|0|0 ]       : added only if the original text has 16 fields
//   | 0              : virtual tester
//   mac_address      : to reserve an empty field for the mac address
//   converted_string : converted sw or hw keys if applicable.
//                      The hw string is converted only if it starts with "FX1" or "GEN"
//                      and it's not ambiguous. It's added to ambiguous.txt if ambiguous.
//   | |              : for future expansion

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

struct Line
{
    Line(const std::string org, vector<string> &strings)
            : original(org),
              certificate   (strings[0]),
              issued        (toBool(strings[1])),
              customer      (strings[2]),
              salesOrderNum (strings[3]),
              productCode   (strings[4]),
              floating      (isFloating(strings[5])),
              hostname      (strings[6]),
              hostid        (strings[7]),
              hwid          (strings[8]),
              numDigitalPins(strings[9]),
              serialNum     (strings[10]),
              hwString      (strings[11]),
              engQty        (toBool(strings[12])),
              deltaQty      (toBool(strings[13])),
              testModDev    (toBool(strings[14])),
              secsGem       (toBool(strings[15])),
              production    (false),
              development   (false),
              examinator    (false),
              addFields     (strings.size() <= 16)
    {
        if (strings.size() > 16) {
            production  = toBool(strings[16]);
            development = toBool(strings[17]);
            examinator  = toBool(strings[18]);
        }
    }

    bool toBool(string &str)
    {
        str.erase(remove(str.begin(), str.end(), ' '), str.end()); // remove spaces

        if (str.empty() || str == "0")
            return false;
        if (str == "1")
            return true;

        cout << "Error: Unexpected string '" << str << "' (expect 0 or 1)" << endl
             << original << endl;
        return false;
    }

    bool isFloating(const string &str)
    {
        if (str == "L")
            return false;
        if (str == "F")
            return true;

        cout << "Error: Unexpected string '" << str << "' (expect L or F)" << endl
             << original << endl;
        return false;
    }


    string original;

    string certificate;
    bool   issued;
    string customer;
    string salesOrderNum;
    string productCode;
    bool   floating; // true: floating, false: node locked
    string hostname;
    string hostid;

    // dual meaning: host names/ids are for sw license
    string hwid;           // hostname2
    string numDigitalPins; // hostid2
    string serialNum;      // hostname3
    string hwString;       // hostid3

    // envision
    bool engQty;
    bool deltaQty;
    bool testModDev;

    // envision/unison
    bool secsGem;

    // unison
    bool production;
    bool development;
    bool examinator;

    string newHwString; // converted from legacy hwString
    bool   addFields;   // to make 19 fields
};

struct Ambiguous
{
    Ambiguous(const Line &line) : issued(line.issued),
                                  customer(line.customer),
                                  salesOrderNum(line.salesOrderNum),
                                  productCode(line.productCode),
                                  certificate(line.certificate),
                                  serialNum(line.serialNum),
                                  hwString(line.hwString) {}

    bool   issued;
    string customer;
    string salesOrderNum;
    string productCode;
    string certificate;
    string serialNum;
    string hwString;
};

typedef vector<pair<string, int> > KeyValueArr;

vector<Line> lines;
std::string  outputFile;
std::string  ambiguousFile;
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

bool resolveVectorMemType(vector<string> &tokens, bool isDMD,
                          KeyValueArr &d96MemBoards, KeyValueArr &gx1MemBoards)
{
    bool hasGX           = false; // has M128M/M256M
    int  numCommonBoards = 0;     // # boards of M16M/M32M/M64M
    KeyValueArr legacyMems;
    KeyValueArr legacyFrequencies;

    // search for mem or frequency key and the number of boards of the key
    for (vector<string>::iterator itr = tokens.begin(); itr != tokens.end(); ++itr) {
        const string &tok = *itr;
        set<string>::iterator mItr = hwLegacyMemKeys.find(tok);
        if (mItr != hwLegacyMemKeys.end() && itr + 1 != tokens.end()) {
            int num = strToNum(*++itr); // number of boards of the mem key
            if (num >= 0) {
                legacyMems.push_back(make_pair(*mItr, num));

                if (tok == "M128M" || tok == "M256M")
                   hasGX = true;
                else
                   numCommonBoards += num;
            }
        }
        else if ((tok == "F100M" || tok == "F200M") && itr + 1 != tokens.end()) {
            int num = strToNum(*++itr);
            if (num >= 0)
                legacyFrequencies.push_back(make_pair(tok, num));
        }
    }

    // no legacy mem keys
    if (legacyMems.empty())
        return true;

    if (isDMD) // DMD has dpin96 only
        d96MemBoards = legacyMems;
    else if (hasGX && numCommonBoards == 0) // GX1
        gx1MemBoards = legacyMems;
    else if (!legacyFrequencies.empty()) {
        set<int> indices;
        for (KeyValueArr::iterator itr = legacyFrequencies.begin(); itr != legacyFrequencies.end(); ++itr) {
            // search the same number of boards
            bool found = false;
            for (size_t idx = 0; idx < legacyMems.size(); ++idx)
                if (legacyMems[idx].second == itr->second && indices.find(idx) == indices.end()) {
                    found = true;
                    indices.insert(idx);
                    gx1MemBoards.push_back(legacyMems[idx]); // assume GX1
                    break;
                }

            if (!found)
                return false;
        }

        // assume any remaining as DPIN96
        for (size_t idx = 0; idx < legacyMems.size(); ++idx)
            if (indices.find(idx) == indices.end())
                d96MemBoards.push_back(legacyMems[idx]);
    }
    else
        return false;

    return true;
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

bool readMagicFile(int argc, char *argv[])
{
    if (argc < 3) {
        cout << "Usage: " << argv[0] << " input_filename output_filename" << endl
             << "  input_filename  : legacy magic.txt file" << endl
             << "  output_filename : output magic file name" << endl << endl
             << "  The ambiguous.txt is also generated for unresolvable hw license strings." << endl;
        return false;
    }

    ifstream fstrm(argv[1]);
    if (!fstrm.good()) {
        cout << "Error: Failed to open " << argv[1] << endl;
        return false;
    }

    outputFile = argv[2];
    ambiguousFile = "ambiguous.txt";
    size_t pos = outputFile.find_last_of('/');
    if (pos != outputFile.npos)
        ambiguousFile = outputFile.substr(0, pos + 1) + ambiguousFile;

    string aline;
    while (getline(fstrm, aline)) {
        // to remove empty fields at the beginning
        size_t pos = aline.find_first_not_of('|');
        if (pos != 0)
            aline = aline.substr(pos);

        // split string delimited by '|'
        stringstream ss(aline);
        string field;
        vector<string> strings;
        strings.reserve(19);
        while (getline(ss, field, '|'))
            strings.push_back(field);

        bool added = false;
        if (strings.size() == 15) { // fix "0Texas Instuments" to "0|Texas Instuments"
            const string &issued = strings[1];
            if (issued.size() > 1 && (issued[0] == '0' || issued[0] == '1')) {
                size_t pos = aline.find('|');
                aline = aline.substr(0, pos + 2) + "|" + aline.substr(pos + 2);

                vector<string> newstrings;
                newstrings.reserve(19);
                newstrings.push_back(strings[0]);
                newstrings.push_back(issued.substr(0, 1));
                newstrings.push_back(issued.substr(1));
                for (size_t idx = 2; idx < strings.size(); ++idx)
                    newstrings.push_back(strings[idx]);
                lines.push_back(Line(aline, newstrings));
                added = true;
            }
        }

        if (!added)
            lines.push_back(Line(aline, strings));
    }

    return true;
}

bool processHwString(Line &line, vector<string> &tokens)
{
    // skip if not FX1 nor GEN
    if (tokens[0] != "FX1" && tokens[0] != "GEN")
        return true;

    KeyValueArr d96MemBoards; // d96 # of boards of new memory keys
    KeyValueArr gx1MemBoards; // gx1 # of boards of new memory keys

    // find system type
    string hint;
    bool   isGEN = false;
    if (tokens[0] == "FX1")
        hint = "XS";
    else { // GEN
        int num = 0;
        if (!line.serialNum.empty()) {
            if (line.serialNum.find("JP") == 0 || line.serialNum.find("PP") == 0)
                 num = strToNum(line.serialNum.substr(2));
            else
                 num = strToNum(line.serialNum);

            // ambiguous if serialNum is not a number
            if (num < 0)
                return false;
        }

        hint = (num > 0 && num < 90000 ? "DMD" : "DMDx");

        // resolve vector memory between DPIN96 and GX1 if necessary
        if (!resolveVectorMemType(tokens, hint == "DMD", d96MemBoards, gx1MemBoards))
            return false;

        isGEN = true;
    }

    string      str;
    set<string> defined;
    int f100m     = 0;
    int f100mBrds = 0;
    int f200mBrds = 0;

    vector<string>::iterator endItr = tokens.end();
    for (vector<string>::iterator itr = tokens.begin() + 1; itr != tokens.end(); ++itr) {
        const string &tok = *itr;

        if (hwSystemKeys.find(tok) != hwSystemKeys.end()) {
            if (!checkDuplicate(defined, tok))
                return false;
            addToken(str, tok, line.floating);
        }
        else if (tok == "SSP")
            addToken(str, "SWEPTS", line.floating);
        else if (!isGEN)
            continue;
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
            addToken(str, "MP-M512M", line.floating, numBrds);
            addHint(hint, "MP_512M", numBrds);
        }
        else if (hwLegacyMemKeys.find(tok) != hwLegacyMemKeys.end())
            // vector memory keys are handled together below
            ++itr; // to skip # of boards value
    }

    processVectorMem(str, hint, gx1MemBoards, true, line.floating);
    processVectorMem(str, hint, d96MemBoards, false, line.floating);

    // process frequency
    if (f100m > 0) {
        addToken(str, "GX-F100M", line.floating, f100m);
        if (f100mBrds > 0)
            addHint(hint, "GX_100", f100mBrds);
        if (f200mBrds > 0)
            addHint(hint, "GX_200", f200mBrds);
    }

    // save new string
    line.newHwString = str + " [ " + hint + " ]";

    return true;
}

void outputSwKeys(ofstream &ostrm, const Line &line, const string &type)
{
    // ignore sw fields if hw string is defined
    if (!type.empty() &&
        (type == "FX1" || type == "GEN" || type == "VX4" || type == "VX5"))
       return;

    bool prod = line.production;
    bool dev  = line.development;
    bool exam = line.examinator;

    if (!prod && !dev && !exam) {
        prod = line.deltaQty;
        dev  = line.engQty || line.testModDev;
    }

    bool space = false;
    if (prod) {
        if (!line.floating) {
            ostrm << "Production:1:NP";
            space = true;
        }
    }
    if (dev) {
        if (space) ostrm << " ";
        ostrm << "Development:" << (line.floating ? "1:FP" : "1:NP");
        space = true;
    }
    if (line.secsGem) {
        if (!line.floating) {
            if (space) ostrm << " ";
            ostrm << "FusionGem:1:NP";
            space = true;
        }
    }

    if (space && !line.newHwString.empty())
        ostrm << " ";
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

bool compareFunc(const Ambiguous &a1, const Ambiguous &a2)
{
    return a1.productCode < a2.productCode;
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
    vector<Ambiguous> ambiguous;
    for (vector<Line>::iterator itr = lines.begin(); itr != lines.end(); ++itr) {
        string type;
        if (!itr->hwString.empty()) {
            // split string to tokens
            vector<string> tokens = getTokens(itr->hwString);
            type = tokens[0];

            // process hw string
            if (!processHwString(*itr, tokens)) // ambiguous
                ambiguous.push_back(Ambiguous(*itr));
        }

        // save to the output file
        ostrm << itr->original;          // output original text
        if (itr->addFields)              // add 3 fields if has only 16 fields
            ostrm << "|0|0|0";
        ostrm << "|0||";                 // add virtual tester & mac address fields
        outputSwKeys(ostrm, *itr, type); // output sw string if hw string is not defined
        ostrm << itr->newHwString;       // output hw string
        ostrm << "||" << endl;           // for future expansion
    }

    // save all ambiguous ones to ambiguous.txt
    if (!ambiguous.empty()) {
        ofstream ambStrm(ambiguousFile.c_str(), ofstream::trunc);
        if (!ambStrm.good()) {
            cout << "Error: Failed to open " << ambiguousFile << endl;
            return 1;
        }

        sort(ambiguous.begin(), ambiguous.end(), compareFunc); // sort by productCode
        for (vector<Ambiguous>::iterator itr =  ambiguous.begin(); itr != ambiguous.end(); ++itr) {
            char buf[512];
            snprintf(buf, 512, "%d,  %-60s, %-20s, %-24s, %-7s, %-10s, %s\n",
                               (itr->issued ? 1 : 0),
                               itr->customer.c_str(),
                               itr->salesOrderNum.c_str(),
                               itr->productCode.c_str(),
                               itr->certificate.c_str(),
                               itr->serialNum.c_str(),
                               itr->hwString.c_str());
            ambStrm << buf;
        }
    }

    return 0;
}
