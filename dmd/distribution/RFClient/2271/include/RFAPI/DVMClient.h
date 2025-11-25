/*======================================================*
 |                                                      |
 | Copyright (C) 2002, Credence Systems Corp.           |
 | 7899 Lexington Drive, Suite 201                      |
 | Colorado Springs, CO 80920                           |
 |                                                      |
 | All rights reserved.                                 |
 | The source code contained in this file is a          |
 | proprietary trade secret of Credence Systems Corp.   |
 | No part of this program may be copied,               |
 | transmitted, or duplicated by any means without      |
 | prior written approval of Credence Systems Corp.     |
 |                                                      |
 *======================================================*/

#ifndef DVMClient_H
#define DVMClient_H

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSSocket.h"
#include "RFTools/CSString.h"

INTERNAL_USE_FILE

class RFAPI_LINKSPEC DVMClient
{
public:


/*============================================================*
    Constructor
 *============================================================*/
    DVMClient 
	(
		const CSChar* NameOrIP 		// [in] id host running the DVM server
	);

/*============================================================*
    Destructor
 *============================================================*/
    ~DVMClient();

/*======================================================================*
    Obtain the multimeter identification string
 *======================================================================*/
    CSString Identify();

/*======================================================================*
    Returns if closed current session with multimeter.
 *======================================================================*/
    CSBoolean mmSessionIsClosed() { return m_viSessionClosed; }

/*======================================================================*
    Obtain the DC voltage reading 
 *======================================================================*/
    const CSFloat64 MeasureVoltsDC();

/*======================================================================*
    Obtain the AC voltage reading 
 *======================================================================*/
    const CSFloat64 MeasureVoltsAC();

/*======================================================================*
    Request DVM Server to shutdown
 *======================================================================*/
    void RequestServerShutdown();

private:

/*======================================================================*
    Initiate a session with the multimeter.  A transaction with the 
    multimeter (via DMM Server) consists of a singular call to 
    InitMultimeter() via ctor, followed by measurement request(s), 
	ending with a call to CloseMultimeter() via dtor.  
 *======================================================================*/
    void InitMultimeter();

/*======================================================================*
    Close current session with multimeter.
 *======================================================================*/
    void CloseMultimeter();

/*======================================================================*
    Connects to DMM server socket
 *======================================================================*/
    CSBoolean Connect
    (
        const CSChar*   hostAddress     // [in] host address (dotted name or number string)
    );

/*======================================================================*
    Disconnects from DMM server socket
 *======================================================================*/
    CSBoolean Disconnect();

/*======================================================================*
    Read data from DVM server
 *======================================================================*/
    CSBoolean Read();


/*======================================================================*
    Reads a message from the socket
 *======================================================================*/
    CSBoolean DVMClient::Read
    (
        char* buffer,
		CSUInt32 bufLen
    );

/*======================================================================*
    Write data to DVM server
 *======================================================================*/
	CSBoolean Write 
	(
		const CSChar* message			// [in]  what type of measurement to issue
	);

    CSSocketClient*     m_pSocket;
    CSUInt16            m_portNumber;
    CSFloat64           m_measurement;

// true if the multimeter session is closed via CloseMultiMeter()
// Session is opened in InitMultimeter()

    static CSBoolean    m_viSessionClosed;  
	static CSUInt16     m_numSessions;

};

#endif
