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
#include "EH_ErrorData.h"
#include "TF_Test.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  TF_Test()
//
//  Description: constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: add functions to execute here.  They may have to be declared
//  static in the test class
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB701F3
TF_Test::TF_Test()
{
	//table.setNextEntry( "name", function_ptr );
}

/////////////////////////////////////////////////////////////////////////////
//
//  ~TF_Test()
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
//##ModelId=3EA9AFB701F4
TF_Test::~TF_Test()
{
}

/////////////////////////////////////////////////////////////////////////////
//
//  runTest()
//
//  Description: run a test 
//
//  Arguments: int, which test to run
//
//  Return Value: bool, results of test
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70202
bool
TF_Test::runTest( int whichTest, DS_Data *data )
{
	return( table.runTest( whichTest, data ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  getNumTests()
//
//  Description: get the number of tests in the list
//
//  Arguments: void
//
//  Return Value: int, number of tests
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB701F5
int
TF_Test::getNumTests()
{
	return( table.getNumTests());
}

/////////////////////////////////////////////////////////////////////////////
//
//  getTestNme()
//
//  Description: get the name of a test
//
//  Arguments: int, which test to get the name of
//
//  Return Value: test name
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70205
const char *const
TF_Test::getTestName( int whichTest )
{
	return( table.getTestName( whichTest ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  getTestType()
//
//  Description: get test type
//
//  Arguments: int, which test to get the name of
//
//  Return Value: test type
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EE03B9
TT_TEST_TYPE
TF_Test::getTestType( int whichTest )
{
	return( table.getTestType( whichTest ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  addTest()
//
//  Description: add a test to the test table
//
//  Arguments: name and pointer to the test
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70212
void
TF_Test::addTest( char *name, bool( *test )( DS_Data *data ), TT_TEST_TYPE type )
{
	table.setNextEntry( name, test, type );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  addTest()
//
//  Description: add a test to the test table
//
//  Arguments: name and pointer to the test
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=40B25B1A00EC
void
TF_Test::addTest( char *name, bool( *test )( DS_Data *data ))
{
	table.setNextEntry( name, test, TT_UNIT_TEST );

	return;
}

void
TF_Test::addTest( char *name, 
		  bool( *test1 )( DS_Data *data, const char *path, const char *test ), 
		  const char *path, 
		  const char *test )
{
	table.setNextEntry( name, test1, path, test, TT_UNIT_TEST );

	return;
}

//##ModelId=40C09DEC00EF
void
TF_Test::addTest( char *name,
		  bool( *test3 )(DS_Data *data, const char *path, const char *diag, const char *log ),
		  const char *path,
		  const char *diag,
		  const char *log )
{
	table.setNextEntry( name, test3, path, diag, log, TT_UNIT_TEST );

	return;
}

//##ModelId=40B25B1A01A1
void
TF_Test::addTest( char *name, 
		  bool( *test2 )( DS_Data *data, const char *tool_path, const char *tool_name,
			 		const char *script_path, const char *script_name,
			 		const char *tool_log_path, const char *tool_log_name,
			 		const char *tp_log_name,
			 		bool tp_log_all ), 
		  const char *tool_path, const char *tool_name,
		  const char *script_path, const char *script_name,
		  const char *tool_log_path, const char *tool_log_name,
		  const char *tp_log_name, bool tp_log_all )
{
	table.setNextEntry( name, test2, 
				tool_path, tool_name, 
				script_path, script_name, 
				tool_log_path, tool_log_name, 
				tp_log_name, tp_log_all, TT_UNIT_TEST );

	return;
}

