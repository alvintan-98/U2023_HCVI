#include "Exception.h"
#include <sstream>

using namespace std;


Exception::Exception(const string& message)
    : fullMessage(message)
{
}


Exception::Exception(const string& message, const string& token, int lineno)
{
    stringstream str;
    str << "Error: " << message << " at '" << token << "' on line " << lineno;

    fullMessage = str.str();
}


Exception::~Exception() throw()
{
}


const char* Exception::what() const throw()
{
    return fullMessage.c_str();
}
