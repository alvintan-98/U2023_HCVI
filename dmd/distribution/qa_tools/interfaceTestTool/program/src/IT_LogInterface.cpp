#include "IT_LogInterface.h"

using namespace std;

//##ModelId=40804BF403C7
IT_LogInterface::IT_LogInterface()
{
}

//##ModelId=404E3F1E00AD
IT_LogInterface::IT_LogInterface( IT_StateTableInterface * stateTable )
{
	m_control = new( IT_LogController )( stateTable );
}

//##ModelId=404E3F1E0111
IT_LogInterface::~IT_LogInterface()
{
	if( m_control != NULL )
	{
		delete( m_control );
	}
}

//##ModelId=377747374617
void
IT_LogInterface::SetVerboseMode( bool flag )
{
	m_control->SetVerboseMode( flag );

	return;
}

//##ModelId=737250374617
void
IT_LogInterface::WriteLog( const char *testName )
{
	m_control->WriteLog( testName );

	return;
}

//##ModelId=40637E3500E3
bool
IT_LogInterface::GetVerboseMode()
{
	return( m_control->GetVerboseMode());
}

