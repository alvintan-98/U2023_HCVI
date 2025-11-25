#include "CFatalException.h"

CSCFatalException::CSCFatalException(const std::string &message_in, const char *ename):
	CSCException( message_in, ename)
{
}

CSCFatalException::CSCFatalException(const CSCFatalException &rhs):
	CSCException(rhs)
{
}

CSCFatalException::~CSCFatalException() throw()
{
}

const char *CSCFatalException::getBaseName() const
{
	return "CSCFATAL: ";
}

CSCException *CSCFatalException::duplicate()
{
	return new CSCFatalException(*this);
}

void CSCFatalException::reThrow() 
{ 
	startException(); 
	throw *this;  // throw DERIVED exception
}

