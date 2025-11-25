#include "IT_ProgramInterface.h"

using namespace std;

//##ModelId=40804BF500E3
IT_ProgramInterface::IT_ProgramInterface()
{
}

//##ModelId=404E3EF50189
IT_ProgramInterface::IT_ProgramInterface( IT_ProfileReaderInterface *profileReader,
						IT_ExecutionTableInterface *execTable,
						IT_LogInterface *log,
						IT_StateTableInterface *stateTable )
{
	m_control = new( IT_ProgramController )( profileReader, execTable, log, stateTable );
}

//##ModelId=404E3EF50201
IT_ProgramInterface::~IT_ProgramInterface()
{
	if( m_control != NULL )
	{
		delete( m_control );
	}
}

//##ModelId=037774774617
bool
IT_ProgramInterface::Start( const string& profileName )
{
	return( m_control->Start( profileName ));
}

