#include "DspException.h"
#include <string>

DspException::DspException(const std::string& errMsg) throw()
  : m_errMsg(errMsg)
{
}

DspException::~DspException() throw()
{
}

const char* DspException::what() const throw()
{
    return (m_errMsg.c_str());
}

