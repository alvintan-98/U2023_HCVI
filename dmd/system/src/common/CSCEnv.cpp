//*****************************************************************************
//
//  $Workfile: Env.cpp $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
// All rights reserved
//
// Description:
// This class is to manage the variables defined in the sys/dmd.env file
//
//
// @Author: Regine Tai
// @Version:
//*****************************************************************************
#include "CSCEnvParser.hpp"
#include <iostream>
#if !defined(_MSC_VER)
#include <unistd.h>
#include <sys/time.h>
#endif

using namespace std;

void CSCEnv::load()
{
    if (m_load) {  // if loaded already, just return
        return;
    }
    string dmdEnvFile;
    char *dmd = ::getenv("DMD");
    dmdEnvFile = dmd;
    dmdEnvFile += "/" + DMDENV_FILE;
    ifstream file(dmdEnvFile.c_str());
    if ( file.is_open() ) {
        CSCEnvLexer lexer(file);
        CSCEnvParser parser(lexer);
        try {
            lexer.initialize();
            parser.initialize();
            parser.compilationUnit();
            file.close();
        }
        catch (CSCErrorException &ex) {
            file.close();
            THROW_FORMAT(ex);
        }
        catch (exception &ex) {
            file.close();
            CSCErrorParseException e("Parse error");
            e.setFormattedMessage(e.getFormat(), dmdEnvFile.c_str(), lexer.getLine(),
            lexer.getColumn(), ex.what());
            THROW_FORMAT(e);
        }
    }
    m_load = true;

}

void CSCEnv::setEnv(string name, string value)
{
    m_EnvMap[name] = value;

}

string CSCEnv::getEnv(const std::string &name)
{
    std::map <std::string, std::string>::iterator pos;

    if ( (pos = m_EnvMap.find(name)) != m_EnvMap.end() ) {
        return pos->second;
    } else {
        return "";
    }
}

void CSCEnv::setVersion(string version)
{
    m_version = version;
}

void CSCEnv::setTitle(string title)
{
    m_title = title;
}

void CSCEnv::setDate(string date)
{
    m_date = date;
}


CSCEnv::CSCEnv()
{
    //empty
}

CSCEnv::~CSCEnv()
{
    m_EnvMap.clear();
    if (m_instance != 0) {
        delete m_instance;
    }
}

CSCEnv * CSCEnv::getInstance()
{
    if (m_instance == 0) {
        m_instance = new CSCEnv;
        m_instance->load();
    }
    return m_instance;
}

CSCEnv * CSCEnv::m_instance = 0;
bool CSCEnv::m_load = false;




