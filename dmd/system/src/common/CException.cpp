#include "CException.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on
#include "OutputImpl.h"
#include "cosmlib/thread_support/BasicThread.h"
#include <sstream>
//#include <stdio.h>
#include <cstdlib>

using namespace LTXC;

namespace {
	Cosmos::Mutex _mutex(__FILE__);
	typedef std::map<std::string, std::string> LookupTbl;
	LookupTbl _msgTbl;
	const std::string _nullStr;

	void _initMsgTable() {
		_msgTbl[_nullStr] = _nullStr; // Stuff a null value so table is not empty.

        // read message file from $DMD/sys/userMessage.txt
        char *dmdHome = getenv("DMD");
		std::string msgFile;
        if (dmdHome) { 
            msgFile = dmdHome;
            msgFile += "/" + MESSAGE_FILE;
        } else {
            msgFile = MESSAGE_FILE;
        }
		std::ifstream messageFile;
        messageFile.open(msgFile.c_str());
        if (!messageFile) {
           // CSCDebugMessage *debug = CSCDebugMessage::getInstance();
            CSCOutputImpl *debug = CSCOutputImpl::getInstance();
            debug->output(csc::Error_T, "can not open the input file %s\n", msgFile.c_str());  
			return;
        }

        std::string buf;
        std::string userMessage, classID;
		while (getline( messageFile, buf)){
			// remove the leading whitespace.
			std::string::size_type begIdx(buf.find_first_not_of(" "));
			if ((begIdx == std::string::npos) ||
				(buf.compare(begIdx, begIdx+2, "//" )==0)) 
				continue;                  
            
			// find the class name.
			std::string::size_type endIdx(buf.find_first_of('=', begIdx));
			std::string::size_type startIdx = endIdx + 1; // message start id.
			// find the tailing whitespace
			std::string::size_type tmpIdx(buf.find_first_of(" ", begIdx));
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
				if ( begIdx >userMessage.size())
					break;
			}

			// getline add a \ for all \n, \t . it needs removed.
			begIdx = 0;
			while ( (tmpIdx = userMessage.find("\\t", begIdx)) != std::string::npos ) {
				userMessage.replace(tmpIdx, 2, "\t");
				begIdx = tmpIdx+1;
				if ( begIdx >userMessage.size())
					break;
			}
			userMessage += "\n";
			_msgTbl[classID] = userMessage;
		}
	}
}

CSCException::CSCException(const std::string &message_in, const char *ename):
	BaseException(false, "", message_in, ename, "", 0)
{   
}

CSCException::CSCException(const CSCException &rhs):
	BaseException(rhs)
{
}

CSCException::~CSCException() throw()
{
}

const char *CSCException::getBaseName() const
{
	return "";
}

void CSCException::setWhere(char const *file, signed int line)
{
	_errorData.setWhere(file, line);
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

    _errorData.setSummary(buf);
}

const char *CSCException::getFormat() const
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (_msgTbl.empty()) _initMsgTable();
	LookupTbl::const_iterator itr(_msgTbl.find(_errorData.getType()));
	if (itr != _msgTbl.end()) return itr->second.c_str();
	return _nullStr.c_str();
}

std::string CSCException::getInternalMessage() const
{
	std::string msg(_errorData.where());
    if (msg.empty()) return _errorData.getDetail();
	return msg + " " + _errorData.getDetail() + "\n";
}

void CSCException::_buildMessage() const
{
	_whatStr = getBaseName(); // _bldString is mutable as it does not change our condition / state.
	int blen(_whatStr.size());
	if (_errorData.getSummary().empty()) _whatStr += getFormat();
	else                                 _whatStr += _errorData.getSummary();
    if ((_whatStr.size() == blen) || CSCOutputImpl::getInstance()->isDebugOn())
		_whatStr += _errorData.getDetail();
}

const std::string &CSCException::getMessage() const
{
	_buildMessage();
	return _whatStr;
}

const char* CSCException::what() const throw()
{
	_buildMessage();
    return _whatStr.c_str();
}

CSCException *CSCException::duplicate()
{
	return new CSCException(*this);
}

void CSCException::reThrow()
{
	startException(); // Disable thread cancelation.
	throw *this;
}

//--------------------------------------------------------------------------------------------
