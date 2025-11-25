#include <map>
#include <iostream>
#include <sstream>
#include "common.h"

using namespace std;

vector<Key> keys;

bool error(const string &msg, const string &val)
{
    cout << "ERROR: " << msg;
    if (!val.empty())
        cout << " '" << val << "'";
    cout << endl;

    return false;
}

bool searchHint(string &str, string &hint)
{
    // trim leading and trailing spaces
    const char *spaces = " \t\n\r";
    str.erase(0, str.find_first_not_of(spaces));
    str.erase(str.find_last_not_of(spaces) + 1);

     // search hint
    size_t blkStart = str.find_first_of('[');
    if (blkStart != str.npos) {
        size_t blkEnd = str.find_first_of(']', blkStart);
        if (blkEnd == str.npos)
            return error(" No ending bracket ']' in -lic string");
        if (blkEnd != str.size() - 1)
            return error("Unexpected data after hint [] in -lic string");

        hint = str.substr(blkStart + 1, blkEnd - blkStart - 1);
        str.erase(blkStart); // erase hint
    }

    return true;
}

vector<string> getTokens(const string &str, char delimiter)
{
    // split the delimiter delimited str to tokens
    vector<string> tokens;
    string         tok;
    istringstream strm(str);

    while (getline(strm, tok, delimiter)) {
        if (!tok.empty())
            tokens.push_back(tok);
    }

    return tokens;
}

bool processKeys(const string &str)
{
    vector<string> tokens = getTokens(str);
    map<string, string> definedKeys;
    for (vector<string>::iterator itr = tokens.begin(); itr != tokens.end(); ++itr) {
        vector<string> keyToks = getTokens(*itr, ':');
        if (keyToks.size() != 3)
            return error("Invalid key information", *itr);

        // check for duplicate keys
        map<string, string>::iterator kItr = definedKeys.find(keyToks[0]);
        if (kItr != definedKeys.end() && kItr->second == keyToks[2])
            return error ("Duplicate key in", *itr);
        definedKeys[keyToks[0]] = keyToks[2];

        Key key;
        key.key = keyToks[0];

        // check count is valid number
        key.count = strToNum(keyToks[1]);
        if (key.count < 1)
            return error("Invalid count in", *itr);

        // check type in modifier
        const string &mod = keyToks[2];
        if (mod[0] == 'N')
            key.floating = false;
        else if (mod[0] == 'F')
            key.floating = true;
        else
            return error("Invalid modifier type in", *itr);

        // check permanent of num days in modifier
        if (mod.size() < 2)
            return error("Invalid modifier expiration in", *itr);
        if (mod[1] == 'P')
            key.numDays = 0;
        else {
            key.numDays = strToNum(mod.substr(1));
            if (key.numDays < 1)
                return error("Invalid modifier expiration in", *itr);
        }

        keys.push_back(key);
    }
    return true;
}

