//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: unit test class
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "EH_ErrorData.h"
#include "TF_TestAgentInterface.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  TF_TestAgentInterface()
//
//  Description: default constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774E03C0
TF_TestAgentInterface::TF_TestAgentInterface()
{
	m_toAgent_fd = 0;
	m_fromAgent_fd = 0;

	createAgentLink();
}

/////////////////////////////////////////////////////////////////////////////
//
//  TF_TestAgentInterface()
//
//  Description: copy constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774E03D0
TF_TestAgentInterface::TF_TestAgentInterface( const TF_TestAgentInterface& right )
{
	m_toAgent_fd = 0;
	m_fromAgent_fd = 0;

	createAgentLink();
}

/////////////////////////////////////////////////////////////////////////////
//
//  ~TF_TestAgentInterface()
//
//  Description: destructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774E03DF
TF_TestAgentInterface::~TF_TestAgentInterface()
{
	destroyAgentLink();
}

/////////////////////////////////////////////////////////////////////////////
//
//  sendTestInstructions()
//
//  Description: send some instructions to the test agent
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC3F002019D
void
TF_TestAgentInterface::sendTestInstructions()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  getData()
//
//  Description: get some data from the test agent
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC3F01F02ED
void
TF_TestAgentInterface::getData()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  connectTestAgentComm()
//
//  Description: open links to test agent
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774F0017
void
TF_TestAgentInterface::connectTestAgentComm()
{
	//
	// these open() calls are non blocking here so that we can check
	// if the agent side has opened.  Agent MUST open() first,
	// then these become a check if the other side is alive.
	// Agent side open()'s are blocking
	//
	m_toAgent_fd = open( "/tmp/FRAME_TO_AGENT", O_WRONLY );
	if( m_toAgent_fd <= 0 )
	{
		char message[ 1000 ];
		sprintf( message, "open() returned file descriptor: %d", m_toAgent_fd );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	m_fromAgent_fd = open( "/tmp/AGENT_TO_FRAME", O_RDONLY );
	if( m_fromAgent_fd <= 0 )
	{
		char message[ 1000 ];
		sprintf( message, "open() returned file descriptor: %d", m_fromAgent_fd );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  disconnectTestAgentComm()
//
//  Description: close test agent link
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774F0026
void
TF_TestAgentInterface::disconnectTestAgentComm()
{
	if( m_toAgent_fd > 0 )
	{
		close( m_toAgent_fd );
	}
	if( m_fromAgent_fd > 0 )
	{
		close( m_fromAgent_fd );
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  createAgentLink()
//
//  Description: create the agent link fifo
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774E03E0
void
TF_TestAgentInterface::createAgentLink()
{
	int status = 0;
	status = mkfifo( "/tmp/AGENT_TO_FRAME", S_IRWXU );
	if( status < 0 )
	{
		char message[ 1000 ];
		sprintf( message, "mkfifo() returned status : %d", status );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	status = 0;
	status = mkfifo( "/tmp/FRAME_TO_AGENT", S_IRWXU );
	if( status < 0 )
	{
		char message[ 1000 ];
		sprintf( message, "mkfifo() returned status: %d", status );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  destroyAgentLink()
//
//  Description: destroy the test agent link fifos's test agent link
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC9774F0007
void
TF_TestAgentInterface::destroyAgentLink()
{
	unlink( "/tmp/AGENT_TO_FRAME" );
	unlink( "/tmp/FRAME_TO_AGENT" );

	return;
}
