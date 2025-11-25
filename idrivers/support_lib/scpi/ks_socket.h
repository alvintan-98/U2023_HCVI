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
    class KS_SOCKET : public SCPI_SOCKET
    {
    public:
        enum { SCPI_PORT_KEYSIGHT_TCP = 5040 };

        /// Connects to the specified server and port.
        KS_SOCKET(const std::string &host, int port);       
        ~KS_SOCKET(); /// Disconnects from the server and deletes internals.

        std::ostream &getCommandStream();

        /// Reads ASCII response upto \n with 10sec timeout
        const std::string &ReadString();

        /// Read data array of a given size directly into user buffer. 
        //   Returns the actual length read.
        int ReadRawData   (void*,   int);
        int ReadDoubleData(double*, int);
        int ignoredDataBytes() const { return _unprocessedDataBytes; }
        int lastTransferType() const { return _readTranType; }

        /// Load markers
        void LoadMarkers(const unsigned int *markers, unsigned int numMarkers);

        /// Read markers
        std::vector<unsigned int> ReadMarkers();

        /// Write double array
        void WriteDouble(int transferType, unsigned numPoints, const double *data);
        /// Write a Signal Studio WFM file
        void WriteWFMData(FILE *fd);

        KS_SOCKET(const KS_SOCKET&) = delete; // Cannot be copied
        KS_SOCKET &operator=(const KS_SOCKET&) = delete; // Cannot be assigned.

        //*********************************************************
        // Depreciated interfaces. ********************************
        //  Unison does not use floats. 
        //void WriteFloat(int transferType, unsigned numPoints, const float *data);
        //float* ReadFloat(int& length);

        // Depreciated interfaces.  Internal buffer usage forces extra data copy
        const void*   ReadBinary(int& length);
        const double* ReadDouble(int& length);
        void FreeMemory();
        
    private:
        bool m_trace = false;
        unsigned short m_tcpPort;
        TCP_SOCKET scpi_socket;    // for command interface
        TCP_SOCKET data_socket;    // for data transfer
        int _unprocessedDataBytes;
        int _readTranType;

        unsigned char GenerateEncryptionKey (unsigned numBytes, unsigned short tcpPort);
        
        // Depreciated: User provides buffers to read data into.
        /// Ascii read buffer pointer
        void*   BufferPtr;
        /// Ascii read buffer size
        size_t  BufferSize;
    };
}
