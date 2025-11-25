#include "IT_StateTableInterface.h"

using namespace std;

//##ModelId=4059E831036E
IT_StateTableInterface::IT_StateTableInterface()
{
}

//##ModelId=404E3F3A01D0
IT_StateTableInterface::~IT_StateTableInterface()
{
}

//##ModelId=73A974754617
void
IT_StateTableInterface::SetVerboseMode( bool flag )
{
	m_control.SetVerboseMode( flag );

	return;
}

//##ModelId=4058FA4A039C
bool
IT_StateTableInterface::GetVerboseMode()
{
	return( m_control.GetVerboseMode());
}

//##ModelId=4058FA4B002C
void
IT_StateTableInterface::SetCurrentTestName( const char *name )
{
	m_control.SetCurrentTestName( name );

	return;
}

//##ModelId=4058FA4B0195
bool
IT_StateTableInterface::GetCurrentTestName( char *storage )
{
	return( m_control.GetCurrentTestName( storage ));
}

//##ModelId=275077734617
void
IT_StateTableInterface::SetTestResult( const char *test, IT_TEST_RESULTS result )
{
	m_control.SetTestResult( test, result );

	return;
}

//##ModelId=4058FE0F03B8
void
IT_StateTableInterface::SetTestResult( IT_TEST_RESULTS result )
{
	m_control.SetTestResult( result );

	return;
}

//##ModelId=4058FA4C0023
IT_TEST_RESULTS
IT_StateTableInterface::GetTestResult( const char *test )
{
	return( m_control.GetTestResult( test ));
}

//##ModelId=4058FA4C018C
IT_TEST_RESULTS
IT_StateTableInterface::GetTestResult( int index )
{
	return( m_control.GetTestResult( index ));
}

//##ModelId=4058FA4C02F4
IT_TEST_RESULTS
IT_StateTableInterface::GetLastTestResult()
{
	return( m_control.GetLastTestResult());
}

//##ModelId=4058FA4C0377
bool
IT_StateTableInterface::GetLastTestName( char *storage )
{
	return( m_control.GetLastTestName( storage ));
}

//##ModelId=4058FA4D0007
int
IT_StateTableInterface::GetNumberTests()
{
	return( m_control.GetNumberTests());
}

//##ModelId=4059D2BD031B
void
IT_StateTableInterface::SetRecoveryFlag( bool flag )
{
	m_control.SetRecoveryFlag( flag );

	return;
}

//##ModelId=4059D2BD0343
bool
IT_StateTableInterface::GetRecoveryState()
{
	return( m_control.GetRecoveryState());
}

bool
IT_StateTableInterface::GetRecoveryFlag()
{
	return( m_control.GetRecoveryFlag());
}

//##ModelId=40609E290108
bool
IT_StateTableInterface::HasTestRun( const char *test )
{
	return( m_control.HasTestRun( test ));
}

//##ModelId=4068BE7B027E
bool
IT_StateTableInterface::GetTestName( int test_num, char *storage )
{
	return( m_control.GetTestName( test_num, storage ));
}

