/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////////////////////
// M9336A_SOCKET
////////////////////////////////////////////////////////////////////////////////////////////////
#include "M9336A_socket.h" // First include to assure compiles standalone

#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "testerbus/manager/TesterBusIf.h"
#include <cosmlib/string_util/EnvAccess.h>
#include <chrono>

#include <sys/sendfile.h>
#include <sys/stat.h>

using namespace LTXC;
using SCPI::M9336A_SOCKET;
using namespace std;

namespace
{
int enableTrace(Cosmos::EnvAccess::getInt("PXI_SCPI_TRACE_ENABLE", 0));
}

#define REPORT_ERROR(s) COSMOS_THROW(Cosmos::RuntimeError, std::string(s) + ".", "" )

///////////////////////////////////////////////////
/// Connects to the specified server and port.
M9336A_SOCKET::M9336A_SOCKET(const std::string &host, int port) :
    _unprocessedDataBytes(0), _readTranType(-1)
{
    scpi_socket.open(host, port);
    m_tcpPort = port;
}

/// Disconnects from the server and frees the input buffer
M9336A_SOCKET::~M9336A_SOCKET()
{
    FreeMemory();
}

std::ostream &M9336A_SOCKET::getCommandStream()
{
    return scpi_socket;
}

const std::string &M9336A_SOCKET::ReadString()
{
    static std::string s;
    s = scpi_socket.gets();
    if (enableTrace)
    {
        long int ns = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        long int us = ns / 1000;
        long int ms = us / 1000;
        long int sec = ms / 1000;
        printf("<= %6ld.%03ld.%03ld %s\n", sec % 1000, ms % 1000, us % 1000, s.c_str());
    }
    return s;
}

void M9336A_SOCKET::LoadMarkers(const unsigned int *markers, unsigned int numMarkers)
{
    int size = markers[numMarkers-1]+1;
    std::string blen(std::to_string(size));
    char* buff = (char* ) calloc (size,1);
    for(unsigned int i = 0; i< numMarkers; i++)
    {
        buff[markers[i]] = 1;
    }
    scpi_socket<<",#"<<blen.size()<<blen;
    scpi_socket.write((char*) buff, size);
    scpi_socket<<endl;
    free(buff);
}

void M9336A_SOCKET::WriteDouble(int, unsigned numPoints, const double *data)
{
    unsigned int dataSize = numPoints*sizeof(float);
    float* buff = (float* ) malloc (dataSize);
    for (unsigned i(0); i < numPoints; ++i)
    {
        buff[i]=data[i];
    }

    std::string blen(std::to_string(dataSize));
    scpi_socket<<",#"<<blen.size()<<blen;
    scpi_socket.write((char*) buff, dataSize);
    scpi_socket<<endl;
    free(buff);
}

