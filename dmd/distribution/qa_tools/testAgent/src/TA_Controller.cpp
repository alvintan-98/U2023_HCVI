//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 
//   $Date: 
//   $Author:
//
//****************************************************************************
//
//   $Workfile:
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0
//
//   Date: 5/14/03
//
//   Author:  don hoskin
//
//   Description: 
//
// **THIS IS NOT COMPLETE**
// It is archived to suspend development until gnu linux supports p_threads
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "TA_Controller.h"
#include "EH_ErrorData.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  name: TA_Controller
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
//##ModelId=3EC175360294
TA_Controller::TA_Controller()
{
	initialize();
	connectTestFrameComm();
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: TA_Controller
//
//  Description: copy constructor
//
//  Arguments: object to be copied
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1753602D2
TA_Controller::TA_Controller(const TA_Controller& right)
{
	initialize();

	m_currentInstruction = right.m_currentInstruction;

	connectTestFrameComm();
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: ~TA_Controller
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
//##ModelId=3EC1753603AC
TA_Controller::~TA_Controller()
{
	disconnectTestFrameComm();
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: initialize
//
//  Description: initialize members and instruction table
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC165190145
void
TA_Controller::initialize()
{
	m_toFrame_fd = 0;
	m_fromFrame_fd = 0;
	m_currentInstruction = 0;
	
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: connectTestFrameComm
//
//  Description: Connect to the named pipes which allow communication 
//  with the test framework
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1651F00D5
void
TA_Controller::connectTestFrameComm()
{
	m_toFrame_fd = open( "/tmp/AGENT_TO_FRAME", O_WRONLY );
	if( m_toFrame_fd <= 0 )
	{
		char message[ 1000 ];
		sprintf( message, "open() returned file descriptor: %d ", m_toFrame_fd );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	m_fromFrame_fd = open( "/tmp/FRAME_TO_AGENT", O_RDONLY );
	if( m_fromFrame_fd <= 0 )
	{
		char message[ 1000 ];
		sprintf( message, "open() returned file descriptor: %d", m_fromFrame_fd );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: disconnectTestFrameComm
//
//  Description: disconnect named pipes which allow communication 
//  with the test framework
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC976F502B8
void
TA_Controller::disconnectTestFrameComm()
{
	if( m_toFrame_fd > 0 )
	{
		close( m_toFrame_fd );
	}
	if( m_fromFrame_fd > 0 )
	{
		close( m_fromFrame_fd );
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: receiveTestInstructions
//
//  Description: receive instructions from the test framework
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1652B006F
void
TA_Controller::receiveTestInstructions()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: setCurrentInstruction
//
//  Description: set the current instruction member for later examination
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC165390169
void
TA_Controller::setCurrentInstruction()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: get current instruction
//
//  Description: read back the current instruction member
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1654402A5
void
TA_Controller::getCurrentInstruction()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: startBenchmark
//
//  Description: start a benchmark test
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1655002DF
void
TA_Controller::startBenchmark()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: checkINstruction
//
//  Description: determine if two instructions are the same
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1655C0001
void
TA_Controller::checkInstruction()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: finishBenchmark
//
//  Description: end a benchmark test
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC165650357
void
TA_Controller::finishBenchmark()
{
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name: getData
//
//  Description: return data for a test
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC1656E016F
void
TA_Controller::getData()
{
	return;
}

