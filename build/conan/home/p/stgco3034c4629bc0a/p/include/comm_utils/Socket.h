//-----------------------------------------------------------------------------
/*
Copyright LTX-Credence Corp. unpublished work, created 2010. This computer
program includes Confidential, Proprietary Information and is a Trade Secret
of LTX-Credence Corp. All use, disclosure, and/or reproduction is prohibited
unless authorized in writing. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#pragma once

#include <sstream>
#include <netinet/in.h>


namespace stgcore {
namespace CommUtils {
    //! A wrapper around sockets which permits C++ stream operations.

    class Socket : public std::iostream
    {
    public:
        Socket(const char* hostname, unsigned short port);
        Socket(int file_descriptor);
        virtual ~Socket();

        operator int() const;

    private:
        // Disallow implicitly generated methods.

        Socket(const Socket&);            //!< Disallowed, not implemented.
        Socket& operator=(const Socket&); //!< Disallowed, not implemented.

        //! The handle of the underlying socket.

        int sock;

        //! Do we own the socket or not?

        bool owns;

        //! An IOStream buffer which implements a line-buffering strategy.

        class Buffer : public std::streambuf
        {
            //! Shortcut for the traits::eof() method.

            typedef std::char_traits<char> traits;

        public:
            Buffer();
            virtual ~Buffer();
            void Attach(int file_descriptor);

        protected:
            // All these are inherited from std::streambuf.

            virtual int             overflow(int c = traits::eof());
            virtual std::streamsize showmanyc();
            virtual int             sync();
            virtual int             underflow();

        private:
            //! The handle of the underlying socket.

            int sock;

            //! The "get" buffer.
            /*! This buffer stores characters that have been read from the
				socket but have not yet been given back to the stream. */

            enum
            {
                BUFFER_SIZE = 1024 * 16
            };
            char get_buffer[BUFFER_SIZE];

            //! The "put" buffer.
            /*! This buffer stores characters that have been passed to
				us, but have not yet been written out to the socket. */

            char put_buffer[BUFFER_SIZE];
        };

        //! This implements our IOStream buffering strategy (line-buffered).

        Buffer buffer;
    };
}
}
