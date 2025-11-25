#include "amcl_logger.h"
#include "amcl_time.h"
#include <iostream>
#include <sstream>
#include <fstream>

using namespace amcl::util;
using namespace amcl::mt;
using namespace amcl::sys;

Logger* Logger::m_self = NULL;
int Logger::m_nRefCount = 0;
std::string Logger::m_sFileName = "";
Mutex Logger::m_mutLog;
Logger::eLogVerb Logger::m_verb = VERB_ALL;

Logger* Logger::getInst()
{
    if(!m_self) 
    {
        m_self = new Logger();
        ++m_nRefCount;
    }
    return m_self;
}

void Logger::freeInst() 
{ 
    --m_nRefCount; 
    if(!m_nRefCount) 
    {
        delete this; 
        m_self = NULL;
    }
}  

void Logger::setLogFileName(const std::string& sFileName)
{
    MutexLock lock(m_mutLog);
    m_sFileName = sFileName;
}

const char* Logger::getLogTypeStr(eLogType lt)
{
    if(lt == INFO)
    {
        return "INFO";
    }
    else if(lt == DIAG)
    {
        return "DIAG";
    }
    else if(lt == ERRR)
    {
        return "ERRR";
    }
    else
    {
        return "UNKNOWN";
    }
}

void Logger::setLogVerb(Logger::eLogVerb verb)
{
    m_verb = verb;
}

Logger::eLogVerb Logger::getLogVerb()
{
    return m_verb;
}

void Logger::out(eLogType lt, const char* pszFrom, const char* pszText)
{
    MutexLock lock(m_mutLog);

    std::ostringstream ss;
    ss << Time::getCurTimeStr() << "  " << getLogTypeStr(lt) << "  " << pszFrom 
        << "  " << pszText << std::endl;

    if(lt == INFO || lt == DIAG)
    {
        std::cout << ss.str();
    }
    else
    {
        std::cerr << ss.str();
    }

    if(!m_sFileName.empty())
    {
        std::ofstream fs(m_sFileName.c_str(), 
            std::ios_base::app | std::ios_base::out);

        if(!fs)
        {
            std::cerr << "Unable to open " << m_sFileName << "file!\n";
            return;
        }
        fs << ss.str() ;
        fs.flush();
    }
}
