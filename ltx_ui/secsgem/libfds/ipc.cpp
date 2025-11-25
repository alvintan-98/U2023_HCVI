/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:39 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netdb.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

// Program includes
#include "trace.h"
#include "ipc.h"
#include "IpcMsg.h"
#include "util/ltx_trans_path.h"

///	Contructor. Will create an IPC connection endpoint
///
/// \return		None
CIpc::CIpc
(
	std::string		&strName,
	IpcRole			eRole
) 
: 
	m_ifd(-1),
	m_strName(""),
	m_eRole( eRole ),
	m_eState( ipcNone )

{
	trace(TRACEFLW, "...");
	char *value = getenv("LTX_TESTER");
	//char *value = NULL;
	if (value)
	{
	    trace(TRACEFLW, "LTX_TESTER=%s", value);
	    m_strName += ltx_transform_path("/opt/ltx/ltx_os");
	    m_strName += "/testers/";
	    m_strName += value;
	    m_strName += "/ports/";
	}
	else
	{
	    trace(TRACEFLW, "LTX_TESTER env var not set");
	    m_strName += "/tmp/";
	}

	m_strName += strName; 
	open();
}

///	Contructor. Will create an IPC connection endpoint
///
/// \return		None
CIpc::CIpc
(
	const char *			pcName,
	IpcRole			eRole
) 
: 
	m_ifd(-1),
    	m_strName(""),
    	m_eRole( eRole ),
	m_eState( ipcNone )

{
	trace(TRACEFLW, "...");
	char *value = getenv("LTX_TESTER");
	//char *value = NULL;
	if (value)
	{
	    trace(TRACEFLW, "LTX_TESTER=%s", value);
	    m_strName += ltx_transform_path("/opt/ltx/ltx_os");
	    m_strName += "/testers/";
	    m_strName += value;
	    m_strName += "/ports/";
	}
	else
	{
	    trace(TRACEFLW, "LTX_TESTER env var not set");
	    m_strName += "/tmp/";
	}

	m_strName += pcName; 
	open();
}

///	Default destructor
///
/// \return		None
CIpc::~CIpc()
{
	trace(TRACEFLW, "...");
	close();
}

/// Send message
///
/// \return		number of chars sent or -1 on error
int
CIpc::send
(
	const char *	pcMsg,
	int				iLen
)
{
	int				iSent = -1;

	trace(TRACEFLW, "...");

	if(m_eState == ipcConnected)
	{
            if (GETTRC)
		GETTRC->dumpBytes(TRACEVBS, (Byte_T *)pcMsg, iLen);

		iSent = ::send(m_ifd, pcMsg, iLen, 0);
		if (iSent < 0)
		{
			trace(TRACEERR, "send failed");
		}
	}

	return iSent;
}

/// Receive message
///
/// \return		number of chars received or -1 on error
int
CIpc::recv
(
	char *			pcMsg,
	int				iLen
)
{
	int				iGot = -1;

	trace(TRACEFLW, "buffer size %d bytes",iLen);

	if(m_eState == ipcConnected)
	{
		iGot = ::recv(m_ifd, pcMsg, iLen, 0);
		if (iGot < 0)
		{
			trace(TRACEERR, "recv failed");
		}
		else
		{
			trace(TRACEFLW, "%d bytes",iGot);
			if(GETTRC)
                            GETTRC->dumpBytes(TRACEVBS, (Byte_T *)pcMsg, iGot);
		}
	}

	return iGot;
}

/// Open connection.
///
/// \return		int fd
int
CIpc::open
(
	void
)
{
	int					iLen;
	struct sockaddr_un	saun;
    char szError[1024];

	trace(TRACEFLW, "...");
	if ((m_ifd = socket (AF_UNIX, SOCK_STREAM, 0)) < 0)
	{
		trace(TRACEERR, "socket() failed: %s", strerror_r(errno, szError, 1024));
	}
	else
	{
	    	unsigned int slen = sizeof(saun.sun_path)-1;
		saun.sun_family = AF_UNIX;
		strncpy(saun.sun_path, m_strName.c_str(), slen);
		if (strlen(m_strName.c_str()) > slen)
		{
		   trace(TRACEERR, "gem bind failed length too long: max=%d %s", 
			 slen, m_strName.c_str()); 
		}

		iLen = sizeof(saun);

		if(m_eRole == ipcServer)
		{
			trace(TRACEFLW, "server: %s",m_strName.c_str());

			unlink(m_strName.c_str());
			if (bind(m_ifd, (struct sockaddr *)&saun, iLen) < 0)
			{
			    trace(TRACEERR, "server: bind() failed: %s", strerror_r(errno, szError, 1024));  
				m_eState = ipcFailed;
				m_ifd = -1;
			}
			else if (listen(m_ifd, 5) < 0) 
			{
			    trace(TRACEERR, "server: listen() failed: %s", strerror_r(errno, szError, 1024));  
				m_eState = ipcFailed;
				m_ifd = -1;
			}
			else
			{
			        trace(TRACEEVT, "server: connection established");  
				m_eState = ipcListen;
			}
		}
		else
		{
			trace(TRACEFLW, "client: %s",m_strName.c_str());
			if (connect(m_ifd, (struct sockaddr *)&saun, iLen) < 0) 
			{
			        trace(TRACEERR, "client: connect() failed: %s", strerror_r(errno, szError, 1024));  
				m_eState = ipcFailed;
				m_ifd = -1;
			}
			else
			{
			        trace(TRACEEVT, "client: connection established");
				m_eState = ipcConnected;
			}
		}
	}
	return m_ifd;
}

/// Close connection.
///
/// \return		none
void
CIpc::close
(
	void
)
{
	trace(TRACEFLW, "...");
	if(m_eState == ipcConnected || m_eState == ipcListen)
	{
		shutdown(m_ifd, SHUT_RDWR);
		if (::close(m_ifd) == -1)
		{
            char szError[1024];
		        trace(TRACEERR, "close() failed: %s", strerror_r(errno, szError, 1024));  
 		}
		if (m_eRole == ipcServer)  // only the server can delete the socket file
		{
                     trace(TRACEEVT, "removing socket file %s", m_strName.c_str());         
                     unlink(m_strName.c_str());
                }
	}
	m_eState = ipcNone;
}

/// Accept
///
/// \return		int fd
int
CIpc::accept
(
	void
)
{
	socklen_t			iLen;
	struct	sockaddr_un fsaun;

	trace(TRACEFLW, "%d", m_ifd);

	if(m_eRole == ipcServer)
	{

		iLen = sizeof(fsaun.sun_family) + strlen(fsaun.sun_path);
		if ((m_ifdClient = ::accept(m_ifd, (struct sockaddr *)&fsaun, &iLen)) < 0) 
		{
            char szError[1024];
			trace(TRACEERR, "accept() failed: %s", strerror_r(errno, szError, 1024));  
			m_eState = ipcFailed;
			m_ifdClient = -1;
		}
		else
		{
			shutdown(m_ifd, SHUT_RDWR);
			::close(m_ifd);

			m_eState = ipcConnected;
		}
		m_ifd = m_ifdClient;
		trace(TRACEFLW, "%d", m_ifd);
	}

	return m_ifd;
}

/// Send message
///
/// \return		true if msg sent, false otherwise
bool
CIpc::sendMsg
(
	IpcMsg&			ipcMsg
)
{
	trace(TRACEFLW, "...");

	int				iLen = ipcMsg.getLen();
	bool			blOk = true;

	if( send( reinterpret_cast<char *>(&iLen), sizeof(iLen) ) < 0 )
	{
		blOk = false;
	}
	else if ( send(ipcMsg.getPtr(), ipcMsg.getLen() ) < 0 )
	{
		blOk = false;
	}
	return blOk;
}

/// Send message
///
/// \return		true if msg received, false otherwise
bool
CIpc::recvMsg
(
	IpcMsg&			ipcMsg
)
{
	trace(TRACEFLW, "...");
	
	bool			blOk = true;
	int				iLen;

	if( recv( reinterpret_cast<char *>(&iLen), sizeof(iLen)) <= 0)
	{
		trace(TRACEERR, "recv error");
		blOk = false;
	}
	else
	{
		//try
		{
			char *			pcBuf = new char[iLen];
			
			if( recv( pcBuf, iLen) < 0)
			{
				blOk = false;
			}
			else
			{
				ipcMsg.erase();
				ipcMsg.append(pcBuf, iLen);
			}
			delete[] pcBuf;
		}
		//catch (std::bad_alloc)
		//{
		//	blOk = false;
		//}
	}

	return blOk;
}

/// Get file desc. Use in select() call
///
/// \return		int fd
int
CIpc::getFd
(
	void
)
{
	trace(TRACEFLW, "%d",	m_ifd);
	return m_ifd;
}

/// Get state
///
/// \return		IpcState
int
CIpc::getState
(
	void
)
{
	trace(TRACEFLW, "...");
	return m_eState;
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CIpc::sendCString
(
	const char			cTag,					///< command
	const char *		pcString,				///< char ptr to c string
	int					iStatus					///< status value
)
{
	trace(TRACEFLW, "...");

	IpcMsg				ipcMsg( cTag );
	dataMsg_t			dataMsg;

	dataMsg.iStatus = iStatus;
	dataMsg.iData = strlen( pcString );

	ipcMsg.append( reinterpret_cast<const char *>(&dataMsg), sizeof(dataMsg) );
	ipcMsg.append( pcString, dataMsg.iData );

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send command string param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CIpc::sendString
(
	const char			cTag,					///< command
	const std::string&	strData,				///< string
	int					iStatus					///< status value
)
{
	trace(TRACEFLW, "...");

	IpcMsg				ipcMsg( cTag );
	dataMsg_t			dataMsg;

	dataMsg.iStatus = iStatus;
	dataMsg.iData = strData.size();

	ipcMsg.append( reinterpret_cast<const char *>(&dataMsg), sizeof(dataMsg) );
	ipcMsg.append( strData.c_str(), dataMsg.iData );

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ int param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CIpc::sendInt
(
	const char			cTag,					///< command
	const int			iData,				///< int param
	int					iStatus					///< status value
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( cTag );
	dataMsg_t		dataMsg;

	dataMsg.iStatus = iStatus;
	dataMsg.iData = iData;

	ipcMsg.append( reinterpret_cast<const char *>(&dataMsg), sizeof(dataMsg) );
	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string list, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CIpc::sendStringList
(
	const char			cTag,					///< command
	StringList_T&		stringList,				///< reference to vector list of strings
	int					iStatus					///< status value
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( cTag );
	dataMsg_t		dataMsg;

	dataMsg.iStatus	= iStatus;
	dataMsg.iData = stringList.size();

	ipcMsg.append( reinterpret_cast<const char *>(&dataMsg), sizeof(dataMsg) );

	for (StringList_T::iterator it = stringList.begin(); it != stringList.end(); it++)
	{
		int				iSize = it->size();
		ipcMsg.append( reinterpret_cast<const char *>(&iSize), sizeof(iSize) );
		ipcMsg.append( it->c_str(), iSize );
	}

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// get standard response
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CIpc::sendTag
(
	const char			cTag					///< command
)
{
	IpcMsg				ipcMsg( cTag );

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
int
CIpc::getStringListParam
(
	IpcMsg &			msg,
	StringList_T&		stringList				///< reference to vector list of strings
)
{
	trace(TRACEFLW, "...");

	dataMsg_t			dataMsg;
	const char *		pData;

	pData = msg.getDataPtr();

	memcpy( &dataMsg, pData, sizeof(dataMsg) );
	pData += sizeof(dataMsg);

	stringList.clear();

	for (int ii = 0; ii < dataMsg.iData; ii++)
	{
		int					iLen;

		memcpy( &iLen, pData, sizeof(iLen) );
		stringList.push_back( std::string(pData + sizeof(iLen), iLen) );
		pData += iLen + sizeof(iLen);
	}

	return dataMsg.iStatus;
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
int
CIpc::getStringParam
(
	IpcMsg &			msg,
	std::string &		strData					///< string
)
{
	trace(TRACEFLW, "...");

	dataMsg_t			dataMsg;
	const char *		pData;
	
	pData = msg.getDataPtr();

	memcpy( &dataMsg, pData, sizeof(dataMsg) );
	pData += sizeof(dataMsg);

	strData.assign( pData, dataMsg.iData );

	return dataMsg.iStatus;
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string param, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
int
CIpc::getIntParam
(
	IpcMsg &			msg
)
{
	trace(TRACEFLW, "...");

	dataMsg_t			dataMsg;
	
	memcpy( &dataMsg, msg.getDataPtr(), sizeof(dataMsg) );

	return dataMsg.iData;
}

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
