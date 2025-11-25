#include "CException.h"
#include "time.h"
#include <sstream>
#include <stdio.h>

using namespace std;

std::string CSCException::m_component = "";
std::map<std::string, std::string> g_cache;

CSCException::CSCException(const std::string &message_in)
{   
    m_userMessage = "";
    m_internalMessage = message_in;
}

CSCException::CSCException()
{
    m_userMessage = "";
    m_internalMessage = ""; // internal message is same as user message.
}

CSCException::~CSCException() throw()
{
    m_userMessage.clear();
    m_internalMessage.clear();
}
std::string CSCException::readMessageFile(std::string &className)
{
    map<string, string>::iterator iter;
    if (g_cache.size() > 0)
    {
        iter = g_cache.find(className);
        if (iter != g_cache.end())
        {
            return iter->second;
        }
    }
    else
    {
        std::string buf;
        std::string::size_type begIdx, endIdx, tmpIdx, startIdx;
        std::string userMessage, classID;

        ifstream messageFile;
        // read message file from $DMD_QA_FRAMEWORK/sys/userMessage.txt
        char *qaHome = getenv("DMD_QA_FRAMEWORK");
        string msgFile;
        if (qaHome) { 
            msgFile = qaHome;
            msgFile += "/" + MESSAGE_FILE;
        } else {
            msgFile = MESSAGE_FILE;
        }
        messageFile.open(msgFile.c_str());
        if (!messageFile) {
	  fprintf(stderr, "\nERROR: can not open the input file %s\n", msgFile.c_str());
        }
        else {
            while (getline( messageFile, buf)){
                // remove the leading whitespace.
                begIdx = buf.find_first_not_of(" ");
                if (begIdx == std::string::npos) {
                    continue;
                }

                if (buf.compare(begIdx, begIdx+2, "//" )==0 ) {
                     continue;                  
                }
            
                // find the class name.
                endIdx = buf.find_first_of('=', begIdx);
                startIdx = endIdx + 1; // message start id.
                // find the tailing whitespace
                tmpIdx = buf.find_first_of(" ", begIdx);
                if (tmpIdx <endIdx) {
                    // find the whitespace before the "=".
                    endIdx = tmpIdx;
                }

                // cache all values first
                classID.assign(buf, begIdx, endIdx - begIdx);
                userMessage.assign(buf, startIdx, std::string::npos);
                // getline add a \ for all \n, \t . it needs removed.
                // 
                begIdx = 0;
                while ( (tmpIdx = userMessage.find("\\n", begIdx)) != std::string::npos ) {
                    userMessage.replace(tmpIdx, 2, "\n");
                    begIdx = tmpIdx+1;
                    if ( begIdx >userMessage.size() ) {
                        break;
                    }
                }

                // getline add a \ for all \n, \t . it needs removed.
                begIdx = 0;
                while ( (tmpIdx = userMessage.find("\\t", begIdx)) != std::string::npos ) {
                    userMessage.replace(tmpIdx, 2, "\t");
                    begIdx = tmpIdx+1;
                    if ( begIdx >userMessage.size() ) {
                        break;
                    }
                }
                userMessage += "\n";
                g_cache[classID] = userMessage;

                /*
                if (buf.compare(begIdx, endIdx-begIdx, className) ==0){
                    userMessage.assign(buf, startIdx, std::string::npos);
                    // getline add a \ for all \n, \t . it needs removed.
                    // 
                    begIdx = 0;
                    while ( (tmpIdx = userMessage.find("\\n", begIdx)) != std::string::npos ) {
                        userMessage.replace(tmpIdx, 2, "\n");
                        begIdx = tmpIdx+1;
                        if ( begIdx >userMessage.size() ) {
                            break;
                        }
                    }

                    // getline add a \ for all \n, \t . it needs removed.
                    begIdx = 0;
                    while ( (tmpIdx = userMessage.find("\\t", begIdx)) != std::string::npos ) {
                        userMessage.replace(tmpIdx, 2, "\t");
                        begIdx = tmpIdx+1;
                        if ( begIdx >userMessage.size() ) {
                            break;
                        }
                    }

                    userMessage += "\n";
                    messageFile.close();
                    return userMessage;
                }
                */
            }
            messageFile.close();
            iter = g_cache.find(className);
            if (iter != g_cache.end())
            {
                return iter->second;
            }
           // cout<<"can not find the class name: "<<className<<endl;
           // can not find class id in userMessage.txt, then use the internal message
           // which user pass in.
        }
    }
    return ""  ;
}

std::string CSCException::getUserMessage()
{
    string className = getClassName();

    if ( m_userMessage.empty() ){
        m_userMessage = readMessageFile(className);
    }

    return m_userMessage;
}

void CSCException::setFormattedMessage(const char *format, ...)
{
    char buf[5 * 1024]; // it just a big number to hold the message.
    va_list pvar;

    va_start(pvar, format);
#if defined(_MSC_VER)
    _vsnprintf(buf, sizeof(buf), format, pvar);
#else
    vsnprintf(buf, sizeof(buf), format, pvar);
#endif

    m_userMessage = buf;

}

void CSCException::setStdExceptionMessage(const char *message)
{
    m_stdExceptionMessage = message;
}

const char * CSCException::getFormat()
{
    // use static to avoid memory problem.
    static string format;
    format.clear();
    format = getUserMessage();
    return (format.c_str());
}

std::string CSCException::getInternalMessage()
{
    ostringstream ostr;
    
    if ( m_internalMessage.empty()) {
        m_internalMessage = getUserMessage();
    }
    if ( m_file.empty())  {
        // ite exception.
        return m_internalMessage;
    }
    if (m_stdExceptionMessage.empty()) {
       ostr<< m_file<<":"<<m_line<< " "<<m_internalMessage<<endl;
    }
    else {
        ostr<< m_file<<":"<<m_line<<" "<<m_internalMessage<< " - "<<m_stdExceptionMessage<<endl;
    }
    return ostr.str();
}

std::string CSCException::getMessage()
{
    string  message(getUserMessage());

    if (message.empty()) {
       
       message += getInternalMessage();
    }
    return message;
}

void CSCException::appendInternalMessage(const std::string &msg) 
{
    if (! m_internalMessage.empty()) {
        m_internalMessage += msg;
    }
    else {
        m_internalMessage = getUserMessage() + msg;
    }
}

void CSCException::setFile(char const*file)
{
   m_file = file;
}

void CSCException::setLine(long line)
{
    m_line = line;
}

void CSCException::setComponentName(const std::string componentName) 
{
    m_component = componentName;
}


