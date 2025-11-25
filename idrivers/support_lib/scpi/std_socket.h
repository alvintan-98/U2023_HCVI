#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "SCPI.h"
#include "tcp_socket.h"

namespace SCPI
{
    ///////////////////////////////////////////////////////////////////////////////
    // This class implements SCPI interface for  PI_X40872 (Pickering RF multiplexer).
    class STD_SOCKET : public SCPI_SOCKET
    {
    public:
        STD_SOCKET(const std::string &host, int port);
        virtual ~STD_SOCKET();

        std::ostream &getCommandStream();

        /// Reads ASCII response upto \n with 10sec timeout
        const std::string &ReadString();

        void WriteDouble(int transferType, unsigned numPoints, const double *data);
        int  ReadRawData   (void*,   int bufByteLen);
        int  ReadDoubleData(double*, int bufDblLen);
        int ignoredDataBytes() const { return _ignoredBytes; }
        int lastTransferType() const { return _readTranType; }

        STD_SOCKET(const STD_SOCKET&) = delete; // Cannot be copied
        STD_SOCKET &operator=(const STD_SOCKET&) = delete; // Cannot be assigned.

    public:
        TCP_SOCKET scpi;
        int _readTranType;
        int _ignoredBytes;
    };

} // SCPI namespace
