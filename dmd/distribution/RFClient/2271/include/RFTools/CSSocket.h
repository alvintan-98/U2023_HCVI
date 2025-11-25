/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/   

#ifndef CSSocket_H
#define CSSocket_H

#include "RFToolsLibrary.h"
#include "CSTypes.h"
#include <stdio.h>

#ifdef WIN32
    #include <windows.h>
//    #include <Winsock2.h>
#else
    typedef long SOCKET;
#endif

INTERNAL_USE_FILE

// this should be the size of the underlying "wire" packets

static const CSUInt32 CS_SOCKET_BUFFER_SIZE = 1500;

class RFTOOLS_LINKSPEC CSSocket 
{

public:

    typedef enum {
        DISCONNECTED = -1,
        WRITE_ERROR = -2,
        READ_ERROR = -3
    } ErrorCode;
    
/*============================================================*
    constructor
 *============================================================*/
    CSSocket();

/*============================================================*
    copy constructor
    should only be used by Server when forking off a server
    for a connected socket
    Socket should already be connected, and cannot be reconnected
 *============================================================*/
    CSSocket
    (
        const CSSocket& socket
    );

/*============================================================*
    destructor
 *============================================================*/
   virtual ~CSSocket();

/*============================================================*
    Returns: true if socket is connected
 *============================================================*/
    CSBoolean Connected();

/*============================================================*
    disconnect the socket
 *============================================================*/
    void Disconnect();

/*============================================================*
    Get an IP address
    Returns true if successful
 *============================================================*/
    static bool GetIPAddress
    (
        const char* nameString,         // [in] name of host can be a.b.c.d or 1.2.3.4
        unsigned char address[4]
    );

/*============================================================*
    Get the host name for an IP address
 *============================================================*/
    static void GetHostName
    (
        const unsigned char address[4],   // [in] IP address
        char* nameBuffer,           // [out] where you want the name
        CSUInt32 bufferLength       // [in] how big the buffer is
    );

/*============================================================*
    Get the host name for the invoking machine
 *============================================================*/
    static void CSSocket::GetHostName
    (
        CSChar* nameBuffer,      // [out] returned name
        CSUInt32 bufferLen       // [in] size of nameBuffer
    );


    const unsigned char*    GetHostIP(){return m_hostIP;}
    unsigned short          GetHostPortNumber(){return m_portNumber;}
    const unsigned char*    GetClientIP(){return m_clientIP;}
    unsigned short          GetClientPortNumber(){return m_clientPortNumber;}
    CSUInt32 GetSocket(){return (CSUInt32) m_socket;}

/*============================================================*
    Read the specified number of bytes
    Returns: number of bytes read
             0 if non-blocking, and no data
             < 0 if error occurred
 *============================================================*/
    virtual CSInt32 Read
    (
        CSUInt32 bufferSize,        // [in]  requested read size
        CSUInt8* buffer             // [out] buffer to read into
    );
    
/*============================================================*
    Set the log file
    All token are written to the log file if non-zero
 *============================================================*/
    void SetLogFile
    (
        FILE* fp
    );

/*============================================================*
    Send any buffered messages
    Returns: number of bytes sent, or error (<1)
 *============================================================*/
    CSInt32 Transmit();

/*============================================================*
    Write the specified number of bytes
    Returns: number of bytes written
             < 0 if error occurred
 *============================================================*/
    virtual CSInt32 Write
    (
        CSUInt32 bufferSize,        // [in] size of buffer to write
        const CSUInt8* buffer       // [in] buffer to write from
    );

/*============================================================*
    Write the specified number of bytes to an internal buffer
    message is not sent until buffer is full, or TransCSt
    is called
    Returns: number of bytes written
             < 0 if error occurred
 *============================================================*/
    CSInt32 WriteBuffered
    (
        CSUInt32 bufferSize,        // [in] size of buffer to write
        const CSUInt8* buffer       // [in] buffer to write from
    );

// various options

    CSBoolean           m_blockingReads;      // default is true
    CSBoolean           m_reconnectOnDrop;    // default is true

    static FILE*        debugFP;
    static CSUInt32     debug;
    static CSBoolean    allowPacketCoalescing;
    static CSBoolean    throwOnReadError;
    static CSBoolean    throwOnWriteError;

protected:

    SOCKET              m_socket;
    CSUInt32            m_messagesWritten;
    CSUInt32            m_messagesRead;
    unsigned char       m_hostIP[4];
    unsigned short      m_portNumber;
    unsigned char       m_clientIP[4];
    unsigned short      m_clientPortNumber;
    FILE*               m_logFP;

private:

    CSUInt8     m_buffer[CS_SOCKET_BUFFER_SIZE];
    CSUInt32    m_bufferLevel;

};



/**************************************************************
 **************************************************************
    class CSSocketServer
 **************************************************************
 **************************************************************/

class RFTOOLS_LINKSPEC CSSocketServer : public CSSocket
{

public:

/*============================================================*
    constructor
 *============================================================*/
    
    CSSocketServer
    (
        unsigned short portNumber   // [in] port number to accept on
    );

/*============================================================*
    Copies a connected server
    This socket will not be allowed to reconnect
    This transfers ownership of the connected socket (not the accept socket)
 *============================================================*/
    CSSocket* GetConnectedSocket();

/*============================================================*
    accept a connection from a client
 *============================================================*/
    CSBoolean Accept
    (
        CSBoolean waitForConnection // [in] true will wait until connected
    );
    
/*============================================================*
    Try to bind the socket
    Returns: true if we are bound
 *============================================================*/
    CSBoolean Bind();

private:

    SOCKET          m_listenSocket;
};



/**************************************************************
 **************************************************************
    class CSSocketClient
 **************************************************************
 **************************************************************/

class RFTOOLS_LINKSPEC CSSocketClient : public CSSocket
{

public:

    CSSocketClient(
        const unsigned char hostIP[4],  // [in] host IP address
        unsigned short portNumber       // [in] port number to connect to
    );

/*============================================================*
    Read the specified number of bytes
    Returns: number of bytes read
             0 if non-blocking, and no data
             < 0 if error occurred
 *============================================================*/
    
    virtual CSInt32 Read(
        CSUInt32 bufferSize,        // [in]  requested read size
        CSUInt8* buffer             // [out] buffer to read into
    );
    
/*============================================================*
    Write the specified number of bytes
    Returns: number of bytes written
             < 0 if error occurred
 *============================================================*/
    
    virtual CSInt32 Write(
        CSUInt32 bufferSize,        // [in] size of buffer to write
        const CSUInt8* buffer       // [in] buffer to write from
    );

/*============================================================*
    connect to server
    Returns: true if connected
 *============================================================*/
    
    CSBoolean Connect();

private:

};

#endif      // CSSocket_H

