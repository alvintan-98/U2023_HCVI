#include <stdlib.h>
#include <string>
#include <vector>

struct Key
{
    bool permanent() const { return (numDays == 0); }

    std::string key;
    int         count;
    bool        floating; // true if floating, false if node locked license
    int         numDays;  // 0 if permanet, number of days till expiration otherwise
};

extern std::vector<Key> keys;

inline int strToNum(const std::string &str)
{
    return (str.find_first_not_of("0123456789") == str.npos ? atoi(str.c_str()) : -1);
}

bool error(const std::string &msg, const std::string &val = "");
bool searchHint(std::string &str, std::string &hint);
std::vector<std::string> getTokens(const std::string &str, char delimiter = ' ');
bool processKeys(const std::string &str);
