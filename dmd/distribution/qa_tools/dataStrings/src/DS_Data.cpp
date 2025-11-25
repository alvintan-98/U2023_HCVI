//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: $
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
//   Description: Table used for flow control of instances/tests/stages
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <string.h>
#include "DS_Data.h"
#include "EH_ErrorData.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603AB
DS_Data::DS_Data()
{
	m_data = 0;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603AC
DS_Data::DS_Data( const char *data )
{
	m_data = 0;
	if( data != 0 )
	{
		m_data = new( char[ strlen( data ) + 1 ]);
		if( m_data == 0 )
		{
			throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
		}
		strcpy( m_data, data );	
	}
	else
	{
		m_data = 0;
		EH_ErrorData warning( EH_WARNING, "null pointer passed into constructor", __LINE__, __FILE__ );
		warning.handleError();
	}
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603AE
DS_Data::DS_Data( const DS_Data& right )
{
	m_data = 0;
	m_data = new( char[ strlen( right.m_data ) + 1 ]);
	if( m_data == 0 )
	{
		throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
	}
	strcpy( m_data, right.m_data );
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603B9
DS_Data::~DS_Data()
{
	clear();
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603BA
void
DS_Data::clear()
{
	if( m_data != 0 )
	{
		delete[]( m_data );
		m_data = 0;
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603BB
void
DS_Data::set( const char *data )
{
	if( data == 0 || strlen( data ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "null pointer passed into set()", __LINE__, __FILE__ );
		warning.handleError();
		return;
	}

	clear();
	m_data = new( char[ strlen( data ) + 1 ]);
	if( m_data == 0 )
	{
		throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
	}
	strcpy( m_data, data );
	
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603BD
const char *
DS_Data::get()
{
	return( m_data );
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603BE
void
DS_Data::add( const char *data )
{
	if( data == 0 || strlen( data ) == 0 )
	{
		//EH_ErrorData warning( EH_WARNING, "null pointer passed into add()", __LINE__, __FILE__ );
		//warning.handleError();
		return;
	}

	if( m_data == 0 )
	{
		m_data = new( char[ strlen( data ) + 1 ]);
		if( m_data == 0 )
		{
			throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
		}
		strcpy( m_data, data );
	}
	else
	{
		char *tempData = new( char[ strlen( m_data ) + strlen( data ) + 1 ]);
		if( m_data == 0 )
		{
			throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
		}
		strcpy( tempData, m_data );
		strcat( tempData, data );
		clear();
		m_data = tempData;
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603CA
void
DS_Data::add( int data )
{
	add(( long )data );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603CC
void
DS_Data::add( long data )
{
	char tempDataArray[ TEMP_DATA_SIZE ];
	char *tempData = 0;

	sprintf( tempDataArray, "%ld", data );
	if( m_data != 0 )
	{
		tempData = new( char[ strlen( m_data ) + strlen( tempDataArray ) + 1 ]);
		if( m_data == 0 )
		{
			throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
		}
		strcpy( tempData, m_data );
		strcat( tempData, tempDataArray );
		clear();
		m_data = tempData;
	}
	else
	{
		m_data = new( char[ strlen( tempDataArray ) + 1 ]);
		if( m_data == 0 )
		{
			throw EH_ErrorData( "memory allocation with new() failed", __LINE__, __FILE__ );
		}
		strcpy( m_data, tempDataArray );
	}
		
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603CE
void
DS_Data::add( float data )
{
	add(( double )data );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB603D8
void
DS_Data::add( double data )
{
	char tempDataArray[ TEMP_DATA_SIZE ];
	char *tempData = 0;

	sprintf( tempDataArray, "%lf", data );
	if( m_data != 0 )
	{
		tempData = new( char[ strlen( m_data ) + strlen( tempDataArray ) + 1 ]);
		strcpy( tempData, m_data );
		strcat( tempData, tempDataArray );
		clear();
		m_data = tempData;
	}
	else
	{
		m_data = new( char[ strlen( tempDataArray ) + 1 ]);
		strcpy( m_data, tempDataArray );
	}
	
	return;
}

