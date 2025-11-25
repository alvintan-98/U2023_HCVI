#include "CErrorException.h"

CSCErrorException::CSCErrorException(const std::string &message_in, const char *ename):
	CSCException(message_in, ename)
{
}

CSCErrorException::CSCErrorException(const CSCErrorException &rhs):
	CSCException(rhs)
{
}

CSCErrorException::~CSCErrorException() throw()
{
}

const char *CSCErrorException::getBaseName() const
{
	return "CSCERROR: ";
}

CSCException *CSCErrorException::duplicate()
{
	return new CSCErrorException(*this);
}

void CSCErrorException::reThrow() 
{ 
	startException(); 
	throw *this;  // throw DERIVED exception
}

