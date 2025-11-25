#include <time.h>
#include "IT_LogController.h"

using namespace std;

//##ModelId=40804BF4038A
IT_LogController::IT_LogController()
{
	m_verboseMode = true;
}

//##ModelId=404E3F290293
IT_LogController::IT_LogController( IT_StateTableInterface *stateTable )
{
	m_verboseMode = true;
	m_states = stateTable;
}

//##ModelId=404E3F290316
IT_LogController::~IT_LogController()
{
}

//##ModelId=177757374617
void
IT_LogController::SetVerboseMode( bool flag )
{
	m_verboseMode = flag;

	return;
}

//##ModelId=774467274617
void
IT_LogController::WriteLog( const char *fileName )
{
	//
	// check fileName
	//
	if( fileName == NULL || strlen( fileName ) > 100 )
	{
		return;
	}

	//
	// copy fileName
	//
	strcpy( m_logName, fileName );

	//
	// open file
	//
	ofstream log( m_logName );
	if( log.is_open() == false )
	{
		return;
	}

	//
	// write header
	//
	WriteHeader( &log );

	//
	// write data
	//
	WriteData( &log );

	//
	// close file
	//
	log.close();

	return;
}

//##ModelId=720977A74617
void
IT_LogController::WriteHeader( ofstream *log )
{
	struct tm	tmtime;
	char	weekday[ 10 ];
	char	month[ 10 ];
	int	day;
	char	junk1[ 20 ];
	char	junk2[ 20 ];
	time_t	systime;

	if( log == NULL || log->is_open() == false )
	{
		return;
	}

	systime = time( NULL );
	tmtime = *localtime( &systime );
	sscanf( asctime( &tmtime ), "%s %s %d %s %s", weekday, month, &day, junk1, junk2 );

	( *log ) << "Interface Test Tool" << endl;
	( *log ) << "Date: " << weekday << " " << month << " " << day << endl;
	( *log ) << "Number of Tests: " << m_states->GetNumberTests() << endl;
	( *log ) << endl;
	( *log ) << "TEST#\tNAME\tRESULTS" << endl;
	( *log ) << "=========================" << endl;
	
	return;
}

//##ModelId=472329734617
void
IT_LogController::WriteData( ofstream *log )
{
	int	numTests = 0;
	int	i = 0;
	char	temp[ 100 ];
	IT_TEST_RESULTS 	results = IT_UNKNOWN;

	if( log == NULL || log->is_open() == false )
	{
		return;
	}
	
	numTests = m_states->GetNumberTests();

	for( i=1 ; i<=numTests ; i++ )
	{
		if( m_states->GetTestName( i, temp ) == true )
		{
			( *log ) << i << "\t" << temp << "\t";
			results = m_states->GetTestResult( i );
			switch( results )
			{
				case IT_PASS:
					( *log ) << "IT_PASS" << endl;
					break;

				case IT_FAIL:
					( *log ) << "IT_FAIL" << endl;
					break;

				case IT_SEG_FAULT:
					( *log ) << "IT_SEG_FAULT" << endl;
					break;

				case IT_ACCESS_VIOLATION:
					( *log ) << "IT_ACCESS_VIOLATION" << endl;
					break;

				case IT_NOT_RUN:
					( *log ) << "IT_NOT_RUN" << endl;
					break;

				case IT_UNKNOWN:
				default:
					( *log ) << "IT_UNKNOWN" << endl;
					break;
			}
		}
	}
	
	return;
}

//##ModelId=40637E35006B
bool
IT_LogController::GetVerboseMode()
{
	return( m_verboseMode );
}

