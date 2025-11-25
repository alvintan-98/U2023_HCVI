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
//   Date: 3/21/03
//
//   Author: dhoskin       
//
//   Description: interface for the unit test framework to the test cases
//
//-----------------------------------------------------------------------------
#include "TF_CUTInterface.h"

//##ModelId=3E6F6A2C01E6
/////////////////////////////////////////////////////////////////////////////
//
//  TF_CUTInterface()
//
//  Description: constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_CUTInterface::TF_CUTInterface()
{
	m_tests = 0;
}

//##ModelId=3E6F6A2C0236
/////////////////////////////////////////////////////////////////////////////
//
//  TF_CUTInterface()
//
//  Description: copy constructor
//
//  Arguments: interface to be copied
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_CUTInterface::TF_CUTInterface(const TF_CUTInterface& right)
{
	m_tests = right.m_tests;
}

//##ModelId=3E6F6A2C034F
/////////////////////////////////////////////////////////////////////////////
//
//  ~TF_CUTInterface()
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
TF_CUTInterface::~TF_CUTInterface()
{
}

/////////////////////////////////////////////////////////////////////////////
//
//  setTests()
//
//  Description: set the tests object pointer
//
//  Arguments: pointer to the tests
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB7007D
void
TF_CUTInterface::setTests( TF_Test *tests )
{
	m_tests = tests;

	return;
}

//##ModelId=3E6E73CD02CB
/////////////////////////////////////////////////////////////////////////////
//
//  runTest()
//
//  Description: run a test
//
//  Arguments: int, which test to run
//
//  Return Value: true for test passing, false for test failing
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
bool
TF_CUTInterface::runTest( int whichTest, DS_Data *data )
{
	if( whichTest <= 0 || m_tests == 0 )
	{
		return( false );
	}
	return( m_tests->runTest( whichTest, data ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  getNumType()
//
//  Description: get the test type
//
//  Arguments: which test
//
//  Return Value: test type
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=40B25B4700BF
TT_TEST_TYPE
TF_CUTInterface::getTestType( int whichTest )
{
	return( m_tests->getTestType( whichTest ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  getNumTests()
//
//  Description: get the number of tests in the suite
//
//  Arguments: none
//
//  Return Value: int, number of tests
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7BBFF70012
int
TF_CUTInterface::getNumTests()
{
	if( m_tests == 0 )
	{
		return( 0 );
	}
	return( m_tests->getNumTests());
}

/////////////////////////////////////////////////////////////////////////////
//
//  getTestName()
//
//  Description: get the name of this test
//
//  Arguments: int, which test to get the name of
//
//  Return Value: test name
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7BBFF7001C
const char *const
TF_CUTInterface::getTestName( int whichTest )
{
	if( whichTest <= 0 || m_tests == 0 )
	{
		return( 0 );
	}
	return( m_tests->getTestName( whichTest ));
}

