//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 20 $
//   $Date: 3/06/03 9:51a $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0       
//
//   Date: 3/13/03          
//
//   Author: dhoskin        
//
//   Description: Unit test error data handling mechaisims
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include <time.h>
#include <string.h>
#include <errno.h>
#include "EH_ErrorData.h"

using namespace std;

//##ModelId=3E6F6A2F00A0
/////////////////////////////////////////////////////////////////////////////
//
//  EH_ErrorData()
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
EH_ErrorData::EH_ErrorData()
{
	m_message = 0;
}


//##ModelId=3E7BBFF60350
/////////////////////////////////////////////////////////////////////////////
//
//  EH_ErrorData()
//
//  Description: copy constructor 
//
//  Arguments: EH_ErrorData
//
//  Return Value: none
//
//  Comments:
//
/////////////////////////////////////////////////////////////////////////////
EH_ErrorData::EH_ErrorData(const EH_ErrorData& right)
{
	m_message = new( char [ strlen( right.m_message ) + 1 ]);
	strcpy( m_message, right.m_message );
}

/////////////////////////////////////////////////////////////////////////////
//
//  EH_ErrorData()
//
//  Description: consrtuctor using only a message 
//
//  Arguments: a message
//
//  Return Value: none
//
//  Comments: for a message when no file or line information is required
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E6F6A2F00FA
EH_ErrorData::EH_ErrorData( const char *message )
{
	m_message = 0;

	setErrorData( message );
}

//##ModelId=3E70C1F30134
/////////////////////////////////////////////////////////////////////////////
//
//  EH_ErrorData()
//
//  Description: constructor 
//
//  Arguments: message, line number of occurance, file of occurance
//
//  Return Value: none
//
//  Comments: main constructor, use ANSI standard __LINE__ for line, 
//  	__FILE__ for file
//
/////////////////////////////////////////////////////////////////////////////
EH_ErrorData::EH_ErrorData( const char *message, int line, const char *file )
{	
	m_message = 0;

	setErrorData( EH_ERROR, message, line, file );
}

/////////////////////////////////////////////////////////////////////////////
//
//  EH_ErrorData()
//
//  Description: constructor 
//
//  Arguments: error type message, line number of occurance, file of occurance
//
//  Return Value: none
//
//  Comments: main constructor, use ANSI standard __LINE__ for line, 
//  	__FILE__ for file
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E70C1F30166
EH_ErrorData::EH_ErrorData( enum EH_ErrorType type, const char *message, int line, const char *file )
{	
	m_message = 0;

	setErrorData( type, message, line, file );
}

//##ModelId=3E6F6A2F01FF
/////////////////////////////////////////////////////////////////////////////
//
//  ~EH_ErrorData()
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
EH_ErrorData::~EH_ErrorData()
{
	if( m_message != 0 )
	{
		delete[]( m_message );
	}
}

//##ModelId=3E6E74BB01E7
/////////////////////////////////////////////////////////////////////////////
//
//  setErrorData()
//
//  Description: set the incoming data into the members
//
//  Arguments: simple string message
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
EH_ErrorData::setErrorData( const char *message )
{
	addToMessage( message );
	getErrno();
	addToMessage( "\n" );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  setErrorData()
//
//  Description: set the incoming data into the members
//
//  Arguments: string message, and line number and file where occuring
//
//  Return Value: none
//
//  Comments: use ANSI standard __LINE__ for line and __FILE__ for file
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7116A000C5
char *
EH_ErrorData::setErrorData( enum EH_ErrorType type, const char *message, int line, const char *file )
{
	char temp [ 1000 ];
	if( type == EH_WARNING )
	{
		sprintf( temp, "\nWARNING:\n%s\n\tLine: %d\n\tFile: %s\n",
				message, line, file );
	}
	else
	{
		sprintf( temp, "\nERROR:\n%s\n\tLine: %d\n\tFile: %s\n",
				message, line, file );
	}
	addToMessage( temp );
	getErrno();
	addToMessage( "\n" );

	return( m_message );
}

//##ModelId=3E6FC77E0333
/////////////////////////////////////////////////////////////////////////////
//
//  logError()
//
//  Description: log error to file 
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void EH_ErrorData::logError()
{
	time_t systime;
	systime = time( 0 );

	ofstream log;
	log.open( "EH_errorLog", ios_base::app );
	log << "EH_errorLog";
	log << "\nError Date and Time: " << ctime( &systime );
	if( m_message != 0 )
	{
		log << m_message;
	}
	log.close();

	return;
}

//##ModelId=3E6FC78B01B5
/////////////////////////////////////////////////////////////////////////////
//
//  displayError()
//
//  Description: display error 
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: initial design, just stream to screen
//
/////////////////////////////////////////////////////////////////////////////
void EH_ErrorData::displayError()
{
	if( getMessage() == 0 )
	{
		return;
	}

	cout << getMessage();

	return;
}

//##ModelId=3E70C1F3018E
/////////////////////////////////////////////////////////////////////////////
//
//  addToMessage()
//
//  Description: utility for adding to the message
//
//  Arguments: char *
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
EH_ErrorData::addToMessage( const char *message )
{
	if( message == 0 )
	{
		return;
	}
	if( m_message == 0 )
	{
		m_message = new( char[ strlen( message ) + 1 ]);
		strcpy( m_message, message );
	}
	else
	{
		char *temp = m_message;
		m_message = new( char [ strlen( temp ) + strlen( message ) + 1 ]);
		strcpy( m_message, temp );
		delete[]( temp );
		strcat( m_message, message );
	}
	
	return;
}

//##ModelId=3E70C1F30184
/////////////////////////////////////////////////////////////////////////////
//
//  handleError()
//
//  Description: display and write error log file
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
EH_ErrorData::handleError()
{
	displayError();
	logError();
	
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  getMessage()
//
//  Description: return the message
//
//  Arguments: none
//
//  Return Value: const message
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7116A0024C
const char *
EH_ErrorData::getMessage()
{
	return( m_message );
}

/////////////////////////////////////////////////////////////////////////////
//
//  setMessage()
//
//  Description: set message string
//
//  Arguments: const message
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7116A00288
void
EH_ErrorData::setMessage( const char *message )
{
	if( m_message != 0 )
	{
		delete[]( message );
	}

	m_message = new( char[ strlen( message ) + 1 ]);
	strcpy( m_message, message );

	return;
}

//////////////////////////////////////////////////////////////////////////
//
// getErrno
//
// Description:  If errno is not zero, automatically add it to 
// the error message at the end and its description
//
// Arguments: none
//
// Return Value: void
//
// Comments:
//
////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EE037D
void
EH_ErrorData::getErrno()
{
	if( errno != 0 )
	{
		char message[ 1000 ];
		sprintf( message, "errno: %d, %s\n", errno, strerror( errno ));
		addToMessage( message );
	}
	
	return;
}	
