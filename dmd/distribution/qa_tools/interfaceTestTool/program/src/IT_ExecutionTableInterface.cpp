#include <iostream>
#include "IT_ExecutionTableInterface.h"

using namespace std;

//##ModelId=404E4182023D
IT_ExecutionTableInterface::IT_ExecutionTableInterface()
{
}

//##ModelId=404E4182027E
IT_ExecutionTableInterface::~IT_ExecutionTableInterface()
{
}

//##ModelId=4703297A4617
void
IT_ExecutionTableInterface::SetVerboseMode( bool flag )
{
	m_control.SetVerboseMode( flag );

	return;
}

//##ModelId=404FC26303E2
const char *
IT_ExecutionTableInterface::GetPrecursor( int testIndex )
{
	return( m_control.GetPrecursor( testIndex ));
}

//##ModelId=404FC264007C
const char *
IT_ExecutionTableInterface::GetPrecursor( const char *testName )
{
	return( m_control.GetPrecursor( testName ));
}

//##ModelId=404FC26400FE
IT_TEST_RESULTS
IT_ExecutionTableInterface::ExecuteTest( int testIndex )
{
	return( m_control.ExecuteTest( testIndex ));
}

//##ModelId=404FC2640181
IT_TEST_RESULTS
IT_ExecutionTableInterface::ExecuteTest( const char *testName )
{
	return( m_control.ExecuteTest( testName ));
}

//##ModelId=404FC2640203
const char *
IT_ExecutionTableInterface::GetTestName( int testIndex )
{
	return( m_control.GetTestName( testIndex ));
}

//##ModelId=404FC264028F
int
IT_ExecutionTableInterface::FindTest( const char *testName )
{
	return( m_control.FindTest( testName ));
}

//##ModelId=404FC2640311
const char *
IT_ExecutionTableInterface::GetAPIList( int testIndex )
{
	return( m_control.GetAPIList( testIndex ));
}

//##ModelId=404FC2640393
const char *
IT_ExecutionTableInterface::GetAPIList( const char *testName )
{
	return( m_control.GetAPIList( testName ));
}

//##ModelId=404FC5F7000A
int
IT_ExecutionTableInterface::GetTableSize()
{
	return( m_control.GetTableSize());
}

