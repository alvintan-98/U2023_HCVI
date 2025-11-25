/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "std_socket.h" // First include to assure can compile standalone

#include <cosmlib/exception/Exceptions.h>

using namespace LTXC;
using SCPI::STD_SOCKET;

#define REPORT_ERROR(s) COSMOS_THROW(Cosmos::RuntimeError, std::string(s) + ".", "" )
///////////////////////////////////////////////////////////////////////////////
// This class implements SCPI interface.
STD_SOCKET::STD_SOCKET(const std::string &host, int port):
    _readTranType(-1), _ignoredBytes(0)
{
    scpi.open(host, port);
}

STD_SOCKET::~STD_SOCKET()
{
}

///////////////////////////////////////////////////////////////////////////////
//
std::ostream &STD_SOCKET::getCommandStream()
{
    return scpi;
}

const std::string &STD_SOCKET::ReadString()
{
    return scpi.gets();
}

///////////////////////////////////////////////////////////////////////////////
void STD_SOCKET::WriteDouble(int transferType, unsigned numPoints, const double *data)
{
    if (numPoints == 0) return;

    std::string blenStr(std::to_string(numPoints * sizeof(double)));
    if (blenStr.size() > 9) {
        REPORT_ERROR(("SCPI: Invalid doubleDataSize: "+blenStr));
        return;
    }
    // Compose the heading: "#Ln...n" where L is the number of digits in
    // the byte length and n...n is the byte length.
    scpi<<"#"<<blenStr.size()<<blenStr;
    const int64_t* start_ptr = (const int64_t*) data;
    const int64_t* end_ptr = start_ptr + numPoints;
    int64_t point_data;
    while (start_ptr < end_ptr) {
        point_data = __builtin_bswap64(*start_ptr++);
        scpi.write((char*)&point_data, sizeof(int64_t));
    }
    scpi<<std::endl; // Issue "\n" and flush the stream.
}

int STD_SOCKET::ReadRawData(void *bufPtr, int bufSize)
{
    char header[16]; // Header. Read in incrementally so we donot read any next data in case of error.
    scpi.read(header, 1); // Get prefix character
    _readTranType = header[0];
    if (header[0] != '#') {
        REPORT_ERROR("SCPI: Invalid binary data");
        return 0;
    }
    scpi.read(&header[1], 1); // Get byteCount len
    int lCode(header[1] - '0');
    if ((lCode <= 0) || (lCode > 9)) {
        REPORT_ERROR("SCPI: Invalid binary data size");
        return 0;
    }
    if (scpi.read(&header[2], lCode) != lCode) {
        REPORT_ERROR("SCPI: Can't read binary");
        return 0;
    }
    header[lCode+2] = 0; // Null terminate the string.
    int rdSize(atoi(&header[2]));
    if (rdSize >= bufSize) {
        _ignoredBytes = rdSize - bufSize;
        rdSize = bufSize; // Cannot over run user buffer.
    }
    else _ignoredBytes = 0;
    int skipSize(_ignoredBytes +1); // Account for termination character.

    // Read the data directly into the user buffer.
    scpi.read(bufPtr, rdSize, 1.0); //default timeout is 1.0 second
    scpi.ignore(skipSize, 1.0);

    return rdSize;
}

int STD_SOCKET::ReadDoubleData(double *dtbl, int tblSize)
{
    int rlen(ReadRawData(dtbl, tblSize*sizeof(double)) / sizeof(double));
    // Fix the endianness
    int64_t* start_ptr = (int64_t*) dtbl;
    int64_t* stop_ptr = start_ptr + tblSize;
    while (start_ptr < stop_ptr) {
        *start_ptr = __builtin_bswap64(*start_ptr);
        ++start_ptr;
    }
    return rlen;
}

///////////////////////////////////////////////////////////////////////////////
