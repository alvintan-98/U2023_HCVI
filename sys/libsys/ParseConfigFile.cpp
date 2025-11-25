/*
 * ParseConfigFile.cpp
 *
 * Lightweight reader of config files (e.g. /opt/ltx/site/options.cfg) of the form:
 *
 *  [section123]
 *  entry1=true
 *  entry2=false
 *  entry3=true
 *  entry4=false
 *  [sectionABC]
 *  entryA = true
 *
 *  Leading and trailing spaces are ignored/stripped unless quoted.
 *
 * Created on: Mar 10, 2016
 *  Author: rmancuso
 */

#include "ParseConfigFile.h"
#include <string>
#include <deque>
#include <mutex>
#include <algorithm>
#include <vector>
#include <boost/algorithm/string.hpp>

/**
 * USAGE:
 */

using namespace LTXC;


// ----------------------------------------------------------------------
//                           PARSE CONFIG FILE
// ----------------------------------------------------------------------

/**
 * Constructor
 */
ParseConfigFile::ParseConfigFile(const std::string &filePath)
{
    std::string section;
    std::string option;
    std::string value;
    std::string singleLine;
    std::vector<std::string> lines;

    // Open file
    m_file.open (filePath);

    // Parse file for fields/variables/values
    if (m_file.is_open())
    {
        // Read whole file
        while (std::getline(m_file, singleLine))
            lines.push_back(singleLine);

        for (size_t i=0; i < lines.size(); ++i)
        {
            singleLine = lines[i];

            // Erase whitespace
            singleLine.erase(std::remove_if(singleLine.begin(), singleLine.end(), ::isspace), singleLine.end());

            // Check if this is a [section header]
            if (singleLine.find_first_of(PROFILE_SEC_HDR_OPEN)  == 0 &&
                singleLine.find_first_of(PROFILE_SEC_HDR_CLOSE) == singleLine.size()-1)
            {
                // This is a section header, extract name from it's brackets
                singleLine.erase(std::remove(singleLine.begin(), singleLine.end(), PROFILE_SEC_HDR_OPEN),  singleLine.end());
                singleLine.erase(std::remove(singleLine.begin(), singleLine.end(), PROFILE_SEC_HDR_CLOSE), singleLine.end());

                // Save the section name
                section = singleLine;
            }
            else
            {
                // These are the individual options
                if (section.empty())
                    continue;

                // Parse the options
                size_t equalIndex = singleLine.find_first_of('=');
                if (equalIndex != std::string::npos)
                {
                    option = singleLine.substr(0, equalIndex);
                    value  = singleLine.substr(equalIndex+1, singleLine.size()-equalIndex-1);

                    // Add the entry to the map (perform case-insensitve comparison)
                    if (boost::iequals(value, std::string("true"))) // SPR 165210 valgrind invalid read
                        m_fields[section][option] = true;
                    else if(boost::iequals(value, std::string("false"))) // SPR 165210 valgrind invalid read
                        m_fields[section][option] = false;
                }
            }
        }
    }
}

ParseConfigFile::~ParseConfigFile()
{
    m_file.close();
}

/**
 * Get the boolean value of an optionName under a particular section
 *
 * @param sectionName
 * @param optionName
 * @param defaultValue
 * @return boolean value of the option, or the defaultValue if the option is not found
 */
bool ParseConfigFile::getBool(const std::string &sectionName, const std::string &optionName, bool defaultValue)
{
    if (m_fields.count(sectionName))
    {
        if (m_fields[sectionName].count(optionName))
            return m_fields[sectionName][optionName];
    }
    return defaultValue;
}
