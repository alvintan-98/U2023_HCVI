#pragma once
#include <string>
#include <iostream>
#include <vector>

std::pair<int, std::string>                      DiffFile(const std::string& a, const std::string& b, bool ignoreSpace = false);
void                                             CheckProgram(const std::string& program, const std::string& error_file, const std::string& gold_file);
std::vector<std::pair<std::string, std::string>> CompareProgram(const std::string& loaddir, const std::string& savedir);

// so BOOST_TEST can output the error vector from the parse
inline std::ostream& operator<<(std::ostream& out, const std::vector<std::pair<std::string, std::string>>& stringPairList)
{
    for (auto entry : stringPairList)
        out << entry.second;
    return out;
}
