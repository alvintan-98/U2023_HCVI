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
#include <vector>

namespace SCPI
{
    ////////////////////////////////////////////////////////////////////////////////////
    //
    /// This class implements SCPI controller APIs.
    class M9336A_SOCKET : public SCPI_SOCKET
    {
    public:
        enum { SCPI_PORT_KEYSIGHT_TCP = 5040 };

        /// Connects to the specified server and port.
        M9336A_SOCKET(const std::string &host, int port);
        ~M9336A_SOCKET(); /// Disconnects from the server and deletes internals.

        std::ostream &getCommandStream();

        /// Reads ASCII response upto \n with 10sec timeout
        const std::string &ReadString();
        int ignoredDataBytes() const { return _unprocessedDataBytes; }
        int lastTransferType() const { return _readTranType; }

        /// Load markers
        void LoadMarkers(const unsigned int *markers, unsigned int numMarkers);

        /// Write double array
        void WriteDouble(int, unsigned numPoints, const double *data);

        M9336A_SOCKET(const M9336A_SOCKET&) = delete; // Cannot be copied
        M9336A_SOCKET &operator=(const M9336A_SOCKET&) = delete; // Cannot be assigned.
;
        void FreeMemory(){};
        
    private:
        unsigned short m_tcpPort;
        TCP_SOCKET scpi_socket;    // for command interface
        int _unprocessedDataBytes;
        int _readTranType;
    };
}
