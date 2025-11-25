//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 2 $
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
//   Description: unit test table individual entries
//
//-----------------------------------------------------------------------------
#include <string.h>
#include "TT_TestTableEntry.h"
#include "EH_ErrorData.h"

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
//##ModelId=3E7910B30308
TT_TestTableEntry::TT_TestTableEntry()
{
	m_name		= NULL;
	m_exeName	= NULL;
	m_path		= NULL;
	m_toolPath	= NULL;
	m_toolName	= NULL;
	m_scriptPath	= NULL;
	m_scriptName	= NULL;
	m_toolLogPath	= NULL;
	m_toolLogName	= NULL;
	m_tpLogName	= NULL;
	m_diagName	= NULL;
	m_log		= NULL;

	m_tpLogFlag	= false;
	
	m_test		= NULL;
	m_test1		= NULL;
	m_test2		= NULL;
	m_test3		= NULL;
    	
	m_thisTest	= -1;
    	m_next		= NULL;
	m_type 		= TT_UNIT_TEST;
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
//##ModelId=3E7910B30312
TT_TestTableEntry::~TT_TestTableEntry()
{
	if( m_name != NULL )
	{
		delete[]( m_name );
		m_name = NULL;
	}
	if( m_exeName != NULL )
	{
		delete[]( m_exeName );
		m_exeName = NULL;
	}
	if( m_path != NULL )
	{
		delete[]( m_path );
		m_path = NULL;
	}
	if( m_toolPath != NULL )
	{
		delete[]( m_toolPath );
		m_toolPath = NULL;
	}
	if( m_toolName != NULL )
	{
		delete[]( m_toolName );
		m_toolName = NULL;
	}
	if( m_scriptPath != NULL )
	{
		delete[]( m_scriptPath );
		m_scriptPath = NULL;
	}
	if( m_scriptName != NULL )
	{
		delete[]( m_scriptName );
		m_scriptName = NULL;
	}
	if( m_toolLogPath != NULL )
	{
		delete[]( m_toolLogPath );
		m_toolLogPath = NULL;
	}
	if( m_toolLogName != NULL )
	{
		delete[]( m_toolLogName );
		m_toolLogName = NULL;
	}
	if( m_tpLogName != NULL )
	{
		delete[]( m_tpLogName );
		m_tpLogName = NULL;
	}
	if( m_diagName != NULL )
	{
		delete[]( m_diagName );
		m_diagName = NULL;
	}
	if( m_log != NULL )
	{
		delete[]( m_log );
		m_log = NULL;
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
//##ModelId=3E7910B30313
void TT_TestTableEntry::setName( char *name )
{
	if( m_name != NULL )
	{
		delete[]( m_name );
		m_name = NULL;
	}

	m_name = new( char[ strlen( name ) + 1 ]);
	if( m_name == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_name, name );

	return;
}

//##ModelId=40B25B1C00D1
void TT_TestTableEntry::setExeName( const char *name )
{
	if( m_exeName != NULL )
	{
		delete[]( m_exeName );
		m_exeName = NULL;
	}

	m_exeName = new( char[ strlen( name ) + 1 ]);
	if( m_exeName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_exeName, name );

	return;
}

//##ModelId=40B25B1C006D
void TT_TestTableEntry::setPath( const char *path )
{
	if( m_path != NULL )
	{
		delete[]( m_path );
		m_path = NULL;
	}

	m_path = new( char[ strlen( path ) + 1 ]);
	if( m_path == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_path, path );

	return;
}

//##ModelId=40C09DED0082
void TT_TestTableEntry::setDiagName( const char *diag )
{
	if( m_diagName != NULL )
	{
		delete[]( m_diagName );
		m_diagName = NULL;
	}

	m_diagName = new( char[ strlen( diag ) + 1 ]);
	if( m_diagName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_diagName, diag );

	return;
}

//##ModelId=40C09DED010E
void TT_TestTableEntry::setLog( const char *log )
{
	if( m_log != NULL )
	{
		delete[]( m_log );
		m_log = NULL;
	}

	m_log = new( char[ strlen( log ) + 1 ]);
	if( m_log == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_log, log );

	return;
}

//##ModelId=40B25B1C012B
void TT_TestTableEntry::setToolPath( const char *tool_path )
{
	if( m_toolPath != NULL )
	{
		delete[]( m_toolPath );
		m_toolPath = NULL;
	}

	if( tool_path == NULL )
	{
		return;
	}

	m_toolPath = new( char[ strlen( tool_path ) + 1 ]);
	if( m_toolPath == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_toolPath, tool_path );

	return;
}

//##ModelId=40B25B1C0190
void TT_TestTableEntry::setToolName( const char *tool_name )
{
	if( m_toolName != NULL )
	{
		delete[]( m_toolName );
		m_toolName = NULL;
	}

	if( tool_name == NULL )
	{
		return;
	}

	m_toolName = new( char[ strlen( tool_name ) + 1 ]);
	if( m_toolName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_toolName, tool_name );

	return;
}

//##ModelId=40B25B1C01EA
void TT_TestTableEntry::setScriptPath( const char *script_path )
{
	if( m_scriptPath != NULL )
	{
		delete[]( m_scriptPath );
		m_scriptPath = NULL;
	}

	if( script_path == NULL )
	{
		return;
	}

	m_scriptPath = new( char[ strlen( script_path ) + 1 ]);
	if( m_scriptPath == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_scriptPath, script_path );

	return;
}

//##ModelId=40B25B1C0262
void TT_TestTableEntry::setScriptName( const char *script_name )
{
	if( m_scriptName != NULL )
	{
		delete[]( m_scriptName );
		m_scriptName = NULL;
	}

	if( script_name == NULL )
	{
		return;
	}

	m_scriptName = new( char[ strlen( script_name ) + 1 ]);
	if( m_scriptName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_scriptName, script_name );

	return;
}

//##ModelId=40B25B1C02C6
void TT_TestTableEntry::setToolLogPath( const char *tool_log_path )
{
	if( m_toolLogPath != NULL )
	{
		delete[]( m_toolLogPath );
		m_toolLogPath = NULL;
	}

	if( tool_log_path == NULL )
	{
		return;
	}

	m_toolLogPath = new( char[ strlen( tool_log_path ) + 1 ]);
	if( m_toolLogPath == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_toolLogPath, tool_log_path );

	return;
}

//##ModelId=40B25B1C032A
void TT_TestTableEntry::setToolLogName( const char *tool_log_name )
{
	if( m_toolLogName != NULL )
	{
		delete[]( m_toolLogName );
		m_toolLogName = NULL;
	}

	if( tool_log_name == NULL )
	{
		return;
	}

	m_toolLogName = new( char[ strlen( tool_log_name ) + 1 ]);
	if( m_toolLogName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_toolLogName, tool_log_name );

	return;
}

//##ModelId=40B25B1D0014
void TT_TestTableEntry::setTpLogName( const char *tp_log_name )
{
	if( m_tpLogName != NULL )
	{
		delete[]( m_tpLogName );
		m_tpLogName = NULL;
	}

	if( tp_log_name == NULL )
	{
		return;
	}

	m_tpLogName = new( char[ strlen( tp_log_name ) + 1 ]);
	if( m_tpLogName == NULL )
	{
		throw EH_ErrorData( "new returns NULL", __LINE__, __FILE__ );
	}
	strcpy( m_tpLogName, tp_log_name );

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
//##ModelId=3E7910B3031C
const char *TT_TestTableEntry::getName()
{
    return( m_name );
}

////////////////////////////////////////////////////////////////////////////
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
//##ModelId=3E7910B3031D
void
TT_TestTableEntry::setTest( bool( *newTest )( DS_Data *data ))
{
	m_test = newTest;

	return;
}

//##ModelId=40B25B1D00FB
void
TT_TestTableEntry::setTest( bool( *newTest1 )( DS_Data *data, const char *path, const char *test ))
{
	m_test1 = newTest1;

	return;
}

//##ModelId=40B25B1D0169
void
TT_TestTableEntry::setTest( bool( *newTest2 )( DS_Data *data,
					       const char *tool_path, const char *tool_name,
					       const char *script_path, const char *script_name,
					       const char *tool_log_path, const char *tool_log_name,
					       const char *tp_log_name,
					       bool tp_log_all ))
{
	m_test2 = newTest2;

	return;
}

//##ModelId=40C09DED0190
void
TT_TestTableEntry::setTest( bool( *newTest3 )( DS_Data *data,
					       const char *path,
					       const char *diag,
					       const char *log ))
{
	m_test3 = newTest3;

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
//##ModelId=3E7910B30326
bool TT_TestTableEntry::executeTest( DS_Data *data )
{
	if( m_test1 != NULL )
	{
		return( m_test1( data, m_path, m_exeName ));
	}
	else if( m_test != NULL )
	{
		return( m_test( data ));
	}
	else if( m_test2 != NULL )
	{
		return( m_test2( data,
				 m_toolPath, m_toolName,
				 m_scriptPath, m_scriptName,
				 m_toolLogPath, m_toolLogName,
				 m_tpLogName,
				 m_tpLogFlag ));
	}
	else if( m_test3 != NULL )
	{
		return( m_test3( data, m_path, m_diagName, m_log ));
	}

	return( false );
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
//##ModelId=3E7910B30327
void TT_TestTableEntry::setTestNumber( int newNum )
{
	m_thisTest = newNum;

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
//##ModelId=3E7910B30331
int TT_TestTableEntry::getTestNumber()
{
	return( m_thisTest );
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
//##ModelId=3E7910B3033A
void TT_TestTableEntry::setNext( TT_TestTableEntry* newEntry )
{
	m_next = newEntry;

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
//##ModelId=3E7910B3033C
TT_TestTableEntry* TT_TestTableEntry::getNext()
{
	return( m_next );
}

/////////////////////////////////////////////////////////////////////////////
//
//  setTestType()
//
//  Description: set the test type
//
//  Arguments: test type
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF00C1
void
TT_TestTableEntry::setTestType( TT_TEST_TYPE type )
{
	m_type = type;

	return;
}
/////////////////////////////////////////////////////////////////////////////
//
//  getTestType()
//
//  Description: get the test type
//
//  Arguments: none
//
//  Return Value: test type
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF0107
TT_TEST_TYPE
TT_TestTableEntry::getTestType()
{
	return( m_type );
}

//##ModelId=40B25B1D0097
void
TT_TestTableEntry::setTpLogFlag( bool tp_log_all )
{
	m_tpLogFlag = tp_log_all;

	return;
}

