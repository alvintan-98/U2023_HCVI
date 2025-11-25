#include <fstream>
#include <sstream>
#include <iostream>
#include <string.h>

#include "HelpLinksParser.h"

using namespace std;

// Setup parser to use help files dir
bool HelpLinksParser::SetHelpDir(const std::string& helpDir)
{
    LoadDefaultTagsText(helpDir + "/default.tags");

    ParseNames("", 0, m_compoundStartPos);
    ParseCompounds();

    return true;
}

// Load 'default.tags' file to string
bool HelpLinksParser::LoadDefaultTagsText(const std::string& fileName)
{
    std::ifstream loadFile;
    loadFile.open( fileName.c_str(), ios::in|ios::binary );
    if( !loadFile.is_open() )
    {
        m_defaultTagsText.clear();
        return false;
    }

    std::stringstream buffer;
    buffer << loadFile.rdbuf();
    loadFile.close();

    m_defaultTagsText = buffer.str();

    size_t start = m_defaultTagsText.find("<compound kind=\"");
    bool checkType = (start != string::npos);
    while (checkType)
    {
        size_t typeStart = start + strlen("<compound kind=\"");
        size_t typeEnd = m_defaultTagsText.find("\"", typeStart);
        string compoundType = m_defaultTagsText.substr(typeStart, typeEnd-typeStart);
        // Our docs have some overlapping group and class names. Skip to the first class,
        // struct or namespace (skipping over things like file, page, group, dir). We have
        // to do that because the previous implementation skipped directly to the first 
        // <compound kind=\"class\">...but this messes up if the (user) docs starts with a struct 
        // (or our docs get reorganized to start with a struct...we just barely have one class before 
        // a struct currently). 
        // We have to skip over the starting "group" (mainly because of common names), and other compounds
        // until we hit a valid class/struct/namespace so that we don't change the user experience
        // to System documentation. 
        if (   (compoundType == "class")
            || (compoundType == "struct")
            || (compoundType == "namespace")
           )
        {
            checkType = false;
        }
        else
        {
            start = m_defaultTagsText.find("<compound kind=\"", typeEnd);
            checkType = (start != string::npos);
        }
    }
    m_compoundStartPos = start;
    return true;
}

void HelpLinksParser::ParseScope(const std::string& fullName, std::string& namesp, std::string& name)
{
    if(fullName == "::")
    {
        namesp = "";
        name = "::";
        return;
    }

    size_t idx = fullName.rfind( "::" );
    if( idx != string::npos )
    {
        name = fullName.substr(idx+2);
        namesp = fullName.substr(0, idx);
    }
    else
    {
        name = fullName;
        namesp = "";
    }
}

// Get link for compound name, e.g. class
bool HelpLinksParser::GetCompoundLink(const std::string& compound, std::string& link)
{
    string key(compound);
    key += "|";

    std::map<std::string,std::string>::iterator it = m_mapLinks.find(key);

    if(it != m_mapLinks.end())
    {
        link = it->second;
        return true;
    }

    link = "";
    return false;
}

// Get link for any name, e.g. enum, typedef
bool HelpLinksParser::GetNameLink(const std::string& name, std::string& link)
{
    string key("|");
    key += name;

    std::map<std::string,std::string>::iterator it = m_mapLinks.find(key);

    if(it != m_mapLinks.end())
    {
        link = it->second;
        return true;
    }

    link = "";
    return false;
}

// Get link for compound (e.g. class) members
bool HelpLinksParser::GetCompoundNameLink(const std::string& compound, const std::string& name, std::string& link)
{
    string key(compound);
    key += "|";
    key += name;

    std::map<std::string,std::string>::iterator it = m_mapLinks.find(key);

    if(it != m_mapLinks.end())
    {
        link = it->second;
        return true;
    }

    link = "";
    return false;
}

bool HelpLinksParser::ParseNames(const std::string &compound, size_t startPos, size_t endPos)
{
    if(m_defaultTagsText.empty())
    {
        return false;
    }

    size_t posSrt = m_defaultTagsText.find("<name>", startPos);
    size_t posEnd = string::npos;
    size_t posNext = string::npos;
    while(posSrt != string::npos && posSrt < endPos)
    {
        string name;
        string link;

        posSrt += strlen("<name>");
        posEnd = m_defaultTagsText.find("</name>", posSrt);

        if(posSrt != string::npos && posEnd != string::npos)
            name = m_defaultTagsText.substr(posSrt, posEnd-posSrt);

        posNext = m_defaultTagsText.find("<name>", posSrt );

        string anchorFile;
        string anchor;

        posSrt = m_defaultTagsText.find("<anchorfile>", posSrt);
        posSrt += strlen("<anchorfile>");
        posEnd = m_defaultTagsText.find("</anchorfile>", posSrt);

        if(posSrt != string::npos && posEnd != string::npos)
            anchorFile = m_defaultTagsText.substr(posSrt, posEnd-posSrt);

        posSrt = m_defaultTagsText.find("<anchor>", posSrt);
        posSrt += strlen("<anchor>");
        posEnd = m_defaultTagsText.find("</anchor>", posSrt);

        if(posSrt != string::npos && posEnd != string::npos)
            anchor = m_defaultTagsText.substr(posSrt, posEnd-posSrt);

        link = anchorFile + "#" + anchor;

        if(posEnd < posNext)
        {
            string key(compound);
            key += "|";
            key += name;

            std::map<std::string,std::string>::iterator it = m_mapLinks.find(key);
            if(it == m_mapLinks.end())
                m_mapLinks[key] = link;
        }

        posSrt = posNext;
    }

    return true;
}

bool HelpLinksParser::ParseCompounds()
{
    if(m_defaultTagsText.empty())
    {
        return false;
    }

    size_t posSrt = m_defaultTagsText.find("<compound kind=", m_compoundStartPos);
    size_t posEnd = string::npos;
    size_t posNext = string::npos;
    while(posSrt != string::npos)
    {
        string compound;
        string link;

        posSrt = m_defaultTagsText.find("<name>", posSrt);
        posSrt += strlen("<name>");
        posEnd = m_defaultTagsText.find("</name>", posSrt);

        if(posSrt != string::npos && posEnd != string::npos)
            compound = m_defaultTagsText.substr(posSrt, posEnd-posSrt);

        posNext = m_defaultTagsText.find("<compound kind=", posSrt );

        posSrt = m_defaultTagsText.find("<filename>", posSrt);
        posSrt += strlen("<filename>");
        posEnd = m_defaultTagsText.find("</filename>", posSrt);

        if(posSrt != string::npos && posEnd != string::npos)
            link = m_defaultTagsText.substr(posSrt, posEnd-posSrt);

        if(posEnd < posNext)
        {
            string namesp, compName;
            ParseScope(compound, namesp, compName);
            string key(compName);
            key += "|";

            std::map<std::string,std::string>::iterator it = m_mapLinks.find(key);
            if(it == m_mapLinks.end())
                m_mapLinks[key] = link;
                
            ParseNames(compName, posEnd, posNext);
        }

        posSrt = posNext;
    }

    return true;
}

