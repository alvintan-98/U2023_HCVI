#include "CWarningException.h"

CSCWarningException::CSCWarningException(const std::string &message_in, const char *ename):
	CSCException(message_in, ename)
{
}

CSCWarningException::CSCWarningException(const CSCWarningException &rhs):
	CSCException(rhs)
{
}

CSCWarningException::~CSCWarningException() throw()
{                                           
}

const char *CSCWarningException::getBaseName() const
{
	return "CSCWARNING: ";
}

CSCException *CSCWarningException::duplicate()
{
	return new CSCWarningException(*this);
}

void CSCWarningException::reThrow() 
{ 
	startException(); 
	throw *this;  // throw DERIVED exception
}
