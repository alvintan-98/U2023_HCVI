#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <fstream>
#include <map>
#include <sstream>

#ifdef OLD_DEBUG

#ifdef MEMORY_LEAK_CHECKER

//#pragma comment( lib, "uafxcwd.lib" )

#ifdef STREAM_FILE
std::ofstream LogsOutputter::m_LogFile;
#else
FILE *LogsOutputter::m_pFileDescr;
#endif

AllocDataContType LogsOutputter::m_AllocDataCont;

LogsOutputter::LogsOutputter()
{
}

LogsOutputter::~LogsOutputter()
{
	PrintAllocationData();
}

void* LogsOutputter::CombineLogForNew( void *a_pPointer, char *a_strFileName, unsigned int a_iLine )
{
	// Combine log string string.
	std::string strLog;
	std::ostringstream strStreamLog;
	strStreamLog << "New operator: pointer is 0x" << a_pPointer << ".";
	if( a_iLine && a_strFileName )
		strStreamLog << std::endl << "\tNew called from: line is " << a_iLine << ", file is " << a_strFileName << ".";
	strLog = strStreamLog.str();

	// Set log string in container.
	m_AllocDataCont.insert( std::make_pair( a_pPointer, strLog ) );

	return a_pPointer;
}

void LogsOutputter::CombineLogForDelete( void *a_pPointer )
{
	// Check if deleted pointer exists in container remove corresponding item from it.
	if( m_AllocDataCont.find( a_pPointer ) != m_AllocDataCont.end() )
		m_AllocDataCont.erase( a_pPointer );
}

void LogsOutputter::PrintAllocationData()
{
#ifdef STREAM_FILE
	m_LogFile.open( "C:\\MemoryLeakLogFile.txt" );
#else
	if( fopen_s( &m_pFileDescr, "C:\\Temp\\MemoryLeakLogFile.txt", "w" ) != 0 )
		m_pFileDescr = NULL;
#endif

	AllocDataContConstIterType EndIter = m_AllocDataCont.end();
	for( AllocDataContConstIterType Iter = m_AllocDataCont.begin(); Iter != EndIter; ++Iter )
	{
#ifdef STREAM_FILE
		m_LogFile << Iter->second << std::endl;
#else
		if( m_pFileDescr )
			fprintf( m_pFileDescr, "%s\n", Iter->second.c_str() );
#endif
	}

#ifdef STREAM_FILE
	m_LogFile.close();
#else
	if( m_pFileDescr )
		fclose( m_pFileDescr );
#endif
}

LogsOutputter g_LogsOut;

#endif // MEMORY_LEAK_CHECKER

#endif // OLD_DEBUG
