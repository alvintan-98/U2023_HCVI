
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

#ifndef CSTokenizerSocket_H
#define CSTokenizerSocket_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"
#include "CSString.h"
#include "CSTkzTables.h"
#include "CSTokenizer.h"

#ifdef WIN32
    #include <windows.h>
#else
    typedef long SOCKET;
#endif

#ifdef MSVC
#pragma warning( disable : 4512)  
#endif

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSTokenizerSocket : public CSTokenizer
{

public:


/*============================================================*
    Constructor
 *============================================================*/
    CSTokenizerSocket
    (
        SOCKET  s,
        CSTableBase& table = StandardTokenizer
    );

/*============================================================*
    Destructor
 *============================================================*/
    virtual ~CSTokenizerSocket();

/*============================================================*
    Get name as CSChar*
 *============================================================*/
    virtual CSChar GetChar();

/*============================================================*
    Get a buffer full of bytes
    This returns the next n bytes of data available
 *============================================================*/
    virtual void GetBytes
    (
        CSUInt32 bytesRequested,    // [in] number of bytes requested
        CSByte*  buffer             // [out] pointer buffer where data will be stored
    );

protected:

private:

    CSChar      m_socketBuffer[10240];
    CSInt32     m_currentIndex;
    CSInt32     m_bytesInBuffer;

    SOCKET      m_socket;

    CSTokenizerSocket(const CSTokenizerSocket& tkz);

    CSTokenizerSocket& operator=(const CSTokenizerSocket& tkz);
};

#endif
