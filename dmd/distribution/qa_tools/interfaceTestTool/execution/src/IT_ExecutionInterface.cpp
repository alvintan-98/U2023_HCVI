#include "IT_ExecutionInterface.h"

using namespace std;

//##ModelId=409AB2A50145
IT_ExecutionInterface::IT_ExecutionInterface()
{
	m_exec = NULL;
}

//##ModelId=404E3E6E00EC
IT_ExecutionInterface::IT_ExecutionInterface( const char *job )
{
	m_exec = NULL;

	m_exec = new( IT_ExecutionController )( job );
}

//##ModelId=404E3E6E011E
IT_ExecutionInterface::~IT_ExecutionInterface()
{
	if( m_exec != NULL )
	{
		delete( m_exec );
	}
}

//##ModelId=760747374617
void
IT_ExecutionInterface::RunTest()
{
	m_exec->RunTest();

	return;
}

//##ModelId=409AB2A50127
const char *
IT_ExecutionInterface::GetFailMessage( int mess )
{
	return( m_exec->GetFailMessage( mess ));
}

