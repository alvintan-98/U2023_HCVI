#include <iostream>
#include <string.h>
#include "IT_ExecutionTable.h"

using namespace std;

//##ModelId=404E41C902EB
IT_ExecutionTableElement::IT_ExecutionTableElement()
{
	m_testName = NULL;
	m_func = NULL;
	m_precursorName = NULL;
	m_apiList = NULL;
	m_tests = NULL;
}

//##ModelId=404E41C9031D
IT_ExecutionTableElement::~IT_ExecutionTableElement()
{
	if( m_testName != NULL )
	{
		delete[]( m_testName );
	}
	if( m_precursorName != NULL )
	{
		delete[]( m_precursorName );
	}
	if( m_apiList != NULL )
	{
		delete[]( m_apiList );
	}
}

//##ModelId=730737474617
const char *
IT_ExecutionTableElement::GetTestName()
{
	return( m_testName );
}

//##ModelId=404E61C702B2
IT_TEST_RESULTS
IT_ExecutionTableElement::ExecuteTest( bool verbose )
{
	IT_TEST_RESULTS 	results = IT_UNKNOWN;
	bool    offline = false;
	
	try
	{
		if( getenv( "DMD_TESTER_MODE" ) == NULL )
		{
			return( IT_NOT_RUN );
		}
		if( strcmp( "offline", getenv( "DMD_TESTER_MODE" )) == 0 )
		{
			offline = true;
		}
		results = ( m_tests->*m_func )( verbose, offline );
	}
	catch( ... )
	{
		cout << "Seg Fault caught during execution of test '" << m_testName << "'" << endl;
		results = IT_SEG_FAULT;
	}

	return( results );
}

//##ModelId=404E61CE01C2
const char *
IT_ExecutionTableElement::GetPrecursorName()
{
	return( m_precursorName );
}

//##ModelId=404E75020204
void 
IT_ExecutionTableElement::SetTest( const char *name, 
				   const char *precursor, 
				   const char *apiList, 
				   IT_APITests *tests,
				   ptr_mem func )
{
	//
	// test name
	//
	if( m_testName != NULL )
	{
		delete[]( m_testName );
	}
	if( name != NULL )
	{
		m_testName = new( char[ sizeof( char ) * ( strlen( name ) + 1 )]);
		strcpy( m_testName, name );
	}
	else
	{
		m_testName = NULL;
	}

	//
	// precursor
	//
	if( m_precursorName != NULL )
	{
		delete[]( m_precursorName );
	}
	if( precursor != NULL )
	{
		m_precursorName = new( char[ sizeof( char ) * ( strlen( precursor ) + 1 )]);
		strcpy( m_precursorName, precursor );
	}
	else
	{
		m_precursorName = NULL;
	}

	//
	// api list
	//
	if( m_apiList != NULL )
	{
		delete[]( m_apiList );
	}
	if( apiList != NULL )
	{
		m_apiList = new( char[ sizeof( char ) * ( strlen( apiList ) + 1 )]);
		strcpy( m_apiList, apiList );
	}
	else
	{
		m_apiList = NULL;
	}

	//
	// function ptr
	//
	m_tests = tests;
	m_func = func;

	return;
}
//##ModelId=404F88DD0241
const char *
IT_ExecutionTableElement::GetAPIList()
{
	return( m_apiList );
}

