/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////////////////////
// SCPI_SOCKET
////////////////////////////////////////////////////////////////////////////////////////////////
#include "SCPI.h" // First include to assure compiles standalone

#include <instrument_generic/generic/Instrument.h>
#include <testerbus/manager/InstrumentTable.h>
#include <cosmlib/exception/Exceptions.h>
#include <cosmlib/string_util/EnvAccess.h>
#include <chrono>

#include <cstdarg>
#include <boost/regex.hpp>
#include <cxxabi.h> // __cxa_demangle

using namespace LTXC;

namespace
{
int enableTrace(Cosmos::EnvAccess::getInt("PXI_SCPI_TRACE_ENABLE", 0));

///////////////////////////////////////////////////////////////////////////////
//  In a case if any method in derived class (DERIVED_SOCKET) is not implemented,
//  for example ReadBinary(int& length), the macro METHOD_IS_NOT_SUPPORTED()
//  throws RuntimeError with message on behalf of the derived class:
//  SCPI: method "DERIVED_SOCKET::ReadBinary(int&)" is not supported.
//
//  demangle(typeid(*this)) returns actual name of derived class - "DERIVED_SOCKET" ,
//  macro __METHOD_NAME__ returns name of method without class prefix - "ReadBinary(int&)".
//

    std::string demangle(const std::type_info& ti) {
        int status = -1;
        char* ptr = abi::__cxa_demangle(ti.name(), 0, 0, &status);
        std::string str;
        if (ptr)
        {
            str = ptr;
            free(ptr);
        }
        return str;
    }

    std::string methodName(const std::string& function, const std::string& prettyFunction) {
        size_t begin = prettyFunction.rfind(function);
        size_t end = prettyFunction.size() - begin;
        return prettyFunction.substr(begin, end);
    }
}  // anonymous namespace

#define __METHOD_NAME__ methodName(__FUNCTION__, __PRETTY_FUNCTION__)

#define METHOD_IS_NOT_SUPPORTED() COSMOS_USER_THROW(Cosmos::RuntimeError, std::string("method \"") + demangle(typeid(*this)) + "::" +  __METHOD_NAME__ + "\" isn't implemented or isn't supported.", "");

namespace {
    class NullIO : public std::iostream {
        class NullBuf : public std::streambuf {
        public:
            NullBuf() {}
            ~NullBuf() {}
        private: // All these are inherited from std::streambuf.
            typedef std::char_traits<char> traits;
            int           overflow(int) { return traits::eof(); }
            std::streamsize showmanyc() { return 0; }
            int               sync()    { return traits::eof(); }
            int          underflow()    { return traits::eof(); }
        };
        NullBuf _nullBuf;
        NullIO(): std::iostream(&_nullBuf) { }
        ~NullIO() {}
    public:
        static NullIO &get() {
            static NullIO *self(new NullIO); // Compiler assures onetime thread-safe construction.
            return *self;
        }
    };
}

namespace SCPI {

///////////////////////////////////////////////////////////////////////////////
// This class implements SCPI interface in simulation mode

/// Connects to the specified server and port.
SCPI_SOCKET::SCPI_SOCKET()
{
    // Intentionally left blank
}

/// Disconnects from the server and frees the input buffer
SCPI_SOCKET::~SCPI_SOCKET()
{
    // Intentionally left blank
}


std::ostream &SCPI_SOCKET::getCommandStream() 
{
    METHOD_IS_NOT_SUPPORTED();
    return NullIO::get();
}

/// Returns empty string.
const std::string &SCPI_SOCKET::ReadString()
{
    METHOD_IS_NOT_SUPPORTED();
    static std::string nullStr;
    return nullStr;
}

/// Read data array of a given size directly into user buffer. 
//   Returns the actual length read.
int SCPI_SOCKET::ReadRawData(void*,   int bufLen) {
    METHOD_IS_NOT_SUPPORTED();
    return 0;
}

int SCPI_SOCKET::ReadDoubleData(double*, int bufLen)
{
    METHOD_IS_NOT_SUPPORTED();
    return 0;
}

int SCPI_SOCKET::ignoredDataBytes() const
{
    METHOD_IS_NOT_SUPPORTED();    
    return 0;
}

int SCPI_SOCKET::lastTransferType() const
{
    METHOD_IS_NOT_SUPPORTED();    
    return -1;
}

void SCPI_SOCKET::WriteDouble(int transferType, unsigned numPoints, const double *data)
{
    METHOD_IS_NOT_SUPPORTED();
}

void SCPI_SOCKET::WriteWFMData(FILE *f)
{
    METHOD_IS_NOT_SUPPORTED();
}

/// Writes a command. Adds a new-line termination automatically.
void SCPI_SOCKET::WriteString(const std::string &command, bool newline)
{
    std::ostream &ostr(getCommandStream());
    ostr << command;

    if (enableTrace)
    {
        long int ns = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        long int us = ns / 1000;
        long int ms = us / 1000;
        long int sec = ms / 1000;
        printf("=> %6ld.%03ld.%03ld %s\n", sec % 1000, ms % 1000, us % 1000, command.c_str());
    }
    if (newline) ostr << std::endl;    // Add \n termination and flush.
    else ostr.flush();    // Message has termination and just needs flushed.
}

/// Formats and Writes command similarly to printf. Adds a new-line termination automatically.
void SCPI_SOCKET::WriteStringFmt(const std::string &format, ...)
{
    char s[1024];
    va_list arglist;
    va_start(arglist, format);
    int size = vsnprintf(s, 1024, format.c_str(), arglist);
    WriteString(s);
    va_end(arglist);
}

/// Formats and Writes command similarly to printf. Adds a new-line termination automatically.
void SCPI_SOCKET::WriteFmt(const std::string &format, ...)
{
    char s[1024];
    va_list arglist;
    va_start(arglist, format);
    int size = vsnprintf(s, 1024, format.c_str(), arglist);
    WriteString(s, false);
    va_end(arglist);
}


/// Reads ASCII response and scans it similarly to scanf format conversion
void SCPI_SOCKET::ScanStringFmt(const std::string& format, ...)
{
    va_list arglist;
    va_start(arglist, format);
    vsscanf(ReadString().c_str(), format.c_str(), arglist);
    va_end(arglist);
}

const void* SCPI_SOCKET::ReadBinary(int& length)
{
    METHOD_IS_NOT_SUPPORTED();
    length = 0;
    return 0;
}

const double* SCPI_SOCKET::ReadDouble(int& length)
{
    METHOD_IS_NOT_SUPPORTED();
    length = 0;
    return 0;
}

void SCPI_SOCKET::FreeMemory() 
{
    METHOD_IS_NOT_SUPPORTED();
}

}
