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
#include "TT_TestTable.h"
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
//##ModelId=3E7910B3029A
TT_TestTable::TT_TestTable()
{
	m_numTests = 0;
	int i;
	//
	// create hash table
	//
	for( i=0 ; i<TT_UNIT_TEST_TABLE_SIZE ; i++ )
	{
		m_table[ i ] = 0;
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
//##ModelId=3E7910B3029B
TT_TestTable::~TT_TestTable()
{
	TT_TestTableEntry *temp;
	int i;

	for( i=0 ; i<TT_UNIT_TEST_TABLE_SIZE ; i++ )
	{
		while(( m_table[ i ]) != 0 )
		{
			temp = m_table[ i ];
			m_table[ i ] = ( m_table[ i ])->getNext();
			delete( temp );
		}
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
//##ModelId=3E7910B302A4
void TT_TestTable::setNextEntry( char *name, bool( *test )( DS_Data *data ), TT_TEST_TYPE type )
{
	int hashTest = 0;
	TT_TestTableEntry *temp = 0;

	TT_TestTableEntry *newEntry = new( TT_TestTableEntry );
	if( newEntry == 0 )
	{
		throw EH_ErrorData( "new() fails", __LINE__, __FILE__ );
	}

	//
	// increment number of tests
	//
	m_numTests++;
	hashTest = m_numTests % TT_UNIT_TEST_TABLE_SIZE;

	//
	// set up the new entry
	//
	newEntry->setName( name );
	newEntry->setTest( test );
	newEntry->setTestNumber( m_numTests );
	newEntry->setTestType( type );

	//
	// find the proper place to insert
	//
	temp = m_table[ hashTest ];
	if( temp == 0 )
	{
		m_table[ hashTest ] = newEntry;
	}
	else
	{
		while( temp->getNext() != 0 )
		{
			temp = temp->getNext();
		}
	
		//
		// now insert the new element
		//
		temp->setNext( newEntry );
	}

	return;
}

//##ModelId=40B25B1A0327
void TT_TestTable::setNextEntry( char *name, 
			         bool( *test1 )( DS_Data *data, const char *path, const char *test ), 
				 const char *path,
				 const char *test,
				 TT_TEST_TYPE type )
{
	int hashTest = 0;
	TT_TestTableEntry *temp = 0;

	TT_TestTableEntry *newEntry = new( TT_TestTableEntry );
	if( newEntry == 0 )
	{
		throw EH_ErrorData( "new() fails", __LINE__, __FILE__ );
	}

	//
	// increment number of tests
	//
	m_numTests++;
	hashTest = m_numTests % TT_UNIT_TEST_TABLE_SIZE;

	//
	// set up the new entry
	//
	newEntry->setName( name );
	newEntry->setTest( test1 );
	newEntry->setTestNumber( m_numTests );
	newEntry->setTestType( type );
	newEntry->setExeName( test );
	newEntry->setPath( path );

	//
	// find the proper place to insert
	//
	temp = m_table[ hashTest ];
	if( temp == 0 )
	{
		m_table[ hashTest ] = newEntry;
	}
	else
	{
		while( temp->getNext() != 0 )
		{
			temp = temp->getNext();
		}
	
		//
		// now insert the new element
		//
		temp->setNext( newEntry );
	}

	return;
}

//##ModelId=40C09DEC01FE
void TT_TestTable::setNextEntry( char *name, 
			         bool( *test3 )( DS_Data *data, const char *path, const char *diag, const char *log ), 
				 const char *path,
				 const char *diag,
				 const char *log,
				 TT_TEST_TYPE type )
{
	int hashTest = 0;
	TT_TestTableEntry *temp = 0;

	TT_TestTableEntry *newEntry = new( TT_TestTableEntry );
	if( newEntry == 0 )
	{
		throw EH_ErrorData( "new() fails", __LINE__, __FILE__ );
	}

	//
	// increment number of tests
	//
	m_numTests++;
	hashTest = m_numTests % TT_UNIT_TEST_TABLE_SIZE;

	//
	// set up the new entry
	//
	newEntry->setName( name );
	newEntry->setTest( test3 );
	newEntry->setTestNumber( m_numTests );
	newEntry->setTestType( type );
	newEntry->setDiagName( diag );
	newEntry->setPath( path );
	newEntry->setLog( log );

	//
	// find the proper place to insert
	//
	temp = m_table[ hashTest ];
	if( temp == 0 )
	{
		m_table[ hashTest ] = newEntry;
	}
	else
	{
		while( temp->getNext() != 0 )
		{
			temp = temp->getNext();
		}
	
		//
		// now insert the new element
		//
		temp->setNext( newEntry );
	}

	return;
}

//##ModelId=40B25B1A03B3
void TT_TestTable::setNextEntry( char *name, 
			         bool( *test2 )( DS_Data *data, 
					 	 const char *tool_path, const char *tool_name,
						 const char *script_path, const char *script_name,
						 const char *tool_log_path, const char *tool_log_name,
						 const char *tp_log_name,
						 bool tp_log_all ),
				 const char *tool_path, const char *tool_name,
				 const char *script_path, const char *script_name,
				 const char *tool_log_path, const char *tool_log_name,
				 const char *tp_log_name,
				 bool tp_log_all,
				 TT_TEST_TYPE type )
{
	int hashTest = 0;
	TT_TestTableEntry *temp = 0;

	TT_TestTableEntry *newEntry = new( TT_TestTableEntry );
	if( newEntry == 0 )
	{
		throw EH_ErrorData( "new() fails", __LINE__, __FILE__ );
	}

	//
	// increment number of tests
	//
	m_numTests++;
	hashTest = m_numTests % TT_UNIT_TEST_TABLE_SIZE;

	//
	// set up the new entry
	//
	newEntry->setName( name );
	newEntry->setTest( test2 );
	newEntry->setTestNumber( m_numTests );
	newEntry->setTestType( type );
	newEntry->setToolPath( tool_path );
	newEntry->setToolName( tool_name );
	newEntry->setScriptPath( script_path );
	newEntry->setScriptName( script_name );
	newEntry->setToolLogPath( tool_log_path );
	newEntry->setToolLogName( tool_log_name );
	newEntry->setTpLogName( tp_log_name );
	newEntry->setTpLogFlag( tp_log_all );

	//
	// find the proper place to insert
	//
	temp = m_table[ hashTest ];
	if( temp == 0 )
	{
		m_table[ hashTest ] = newEntry;
	}
	else
	{
		while( temp->getNext() != 0 )
		{
			temp = temp->getNext();
		}
	
		//
		// now insert the new element
		//
		temp->setNext( newEntry );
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
//##ModelId=3E7910B302AE
bool TT_TestTable::runTest( int whichTest, DS_Data *data )
{
	int	hashTest = whichTest % TT_UNIT_TEST_TABLE_SIZE;

	if( whichTest > m_numTests || whichTest < 1 )
	{
		throw EH_ErrorData( "test out of range", __LINE__, __FILE__ );
	}
	
	TT_TestTableEntry *temp = m_table[ hashTest ];

	while( temp->getTestNumber()!=whichTest && temp->getNext()!=0 )
	{
		temp = temp->getNext();
	}
	if( temp == 0 )
	{
		throw EH_ErrorData( "test not found", __LINE__, __FILE__ );
	}

	return( temp->executeTest( data ));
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
//##ModelId=3E7910B302B8
int TT_TestTable::getNumTests()
{
	return( m_numTests );
}

/////////////////////////////////////////////////////////////////////////////
//
//  getEntry()
//
//  Description: get the test table entry
//
//  Arguments: the test number
//
//  Return Value: test table entry
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7910B302C2
TT_TestTableEntry *TT_TestTable::getEntry(int test)
{
	int	hashTest = test % TT_UNIT_TEST_TABLE_SIZE;

	//
	// make sure this is a legal request
	//
	if( test<1 || test>m_numTests )
	{
		throw EH_ErrorData( "test out of range", __LINE__, __FILE__ );
	}

	TT_TestTableEntry *temp = m_table[ hashTest ];

	while( temp->getTestNumber()!=test && temp->getNext()!=0 )
	{
		temp = temp->getNext();
	}

	if( temp == 0 )
	{
		throw EH_ErrorData( "no test found", __LINE__, __FILE__ );
	}

	return( temp );
}

//##ModelId=3E7910B302B9
/////////////////////////////////////////////////////////////////////////////
//
//  getTestName()
//
//  Description: get the test name
//
//  Arguments: test number
//
//  Return Value: test name
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
const char *const TT_TestTable::getTestName( int whichTest )
{
	TT_TestTableEntry *test = getEntry( whichTest );

	return( test->getName());
}

/////////////////////////////////////////////////////////////////////////////
//
//  getTestType()
//
//  Description: get the test type
//
//  Arguments: which test
//
//  Return Value: test name
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF0049
TT_TEST_TYPE
TT_TestTable::getTestType( int whichTest )
{
	TT_TestTableEntry *test = getEntry( whichTest );

	return( test->getTestType());
}

