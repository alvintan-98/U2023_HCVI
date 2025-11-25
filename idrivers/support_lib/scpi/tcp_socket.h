#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include <iostream>

namespace SCPI {

    ///////////////////////////////////////////////////////////////////////////////
    // This class implements  TCP/IP socket as a general purpose iostream
    class TCP_SOCKET : public std::iostream {
        std::string _hostPort;
        int _sockFd;  //! The handle of the underlying socket.

        // for debug print
        char         _clientIP[16];
        unsigned int _clientPort;

        //! Shortcut for the traits::eof() method.
        typedef std::char_traits<char> traits;
        enum { BUFFER_SIZE = 4096 }; // 4kbyte = One kernel page, 4x for better efficiency.
        class Buffer : public std::streambuf {
            TCP_SOCKET &_parent;

            //! The "get" buffer.
            /*! This buffer stores characters that have been read from the
              socket but have not yet been given back to the stream. */
            char _getBuffer[BUFFER_SIZE];

            //! The "put" buffer.
            /*! This buffer stores characters that have been passed to
              us, but have not yet been written out to the socket. */
            char _putBuffer[BUFFER_SIZE];

        public:
            Buffer(TCP_SOCKET&);
            ~Buffer();

            Buffer(const Buffer&) = delete;
            Buffer &operator=(const Buffer&) = delete;

            int inbufAvail() const; // Number of characters in getBuffer

            // All these are inherited from std::streambuf.
            int overflow(int c = traits::eof());
            std::streamsize showmanyc();
            int sync();
            int underflow();
        };
        bool _sendData(const char*,int);
        int  _readData(char*,int);

        //! This implements our IOStream buffering strategy.
        Buffer      _tcpBuffer;
        std::string _lastGetS;

    public:
        TCP_SOCKET();
        ~TCP_SOCKET();

        void open(const std::string& host, int port);
        operator int() const { return _sockFd; }

        int read(void* buffer, int size, double timeout =10.0, bool supressTimeoutExeptions = false);
        bool ignore(int size, double timeout =1.0, bool supressTimeoutExeptions = false);
        const std::string &gets(double timeout = 120.0, bool oneLineOnly=true);
        const std::string &gets_multiple(double time = 30.0);  // return as a string everything that arrives during specified time.

        TCP_SOCKET(const TCP_SOCKET&) = delete; // Disallow copy.
        TCP_SOCKET &operator=(const TCP_SOCKET&) = delete; // Disallow assignment.
    };
}
