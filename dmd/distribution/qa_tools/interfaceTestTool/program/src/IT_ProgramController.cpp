#include "IT_ProgramController.h"

using namespace std;

//##ModelId=40804BF5007F
IT_ProgramController::IT_ProgramController()
{
}

//##ModelId=404E3F0D012A
IT_ProgramController::IT_ProgramController( IT_ProfileReaderInterface *profileReader,
	       					IT_ExecutionTableInterface *execTable,
						IT_LogInterface *log,
						IT_StateTableInterface *stateTable )
{
	m_profile = profileReader;
	m_states = stateTable;
	m_log = log;
	m_execTable = execTable;
}

//##ModelId=404E3F0D01C0
IT_ProgramController::~IT_ProgramController()
{
}

//##ModelId=373750174617
bool
IT_ProgramController::Start( const string& profileName )
{
	int	start 		= 1;
	int	test 		= 0;
	int	testMax 	= 0;
	char	testName[ 100 ];
	char	precursorName[ 100 ];
	char	lastTest[ 100 ];
	char	temp[ 100 ];
	struct	precursor
	{
		char	testName[ 100 ];
		struct precursor	*next;
		struct precursor	*previous;
	};
	struct precursor *precursors = NULL;
	struct precursor *lastPrecursor = NULL;
	bool precursorFail = false;

	//
	// save and set profile name
	//
#ifdef ITT_DEBUG
	cout << "DEBUG Program: Setting profile name '" << profileName << "'" << endl;
#endif
	if( m_profile->SetProfileName( profileName ) == false )
	{
		return( false );
	}

	//
	// get, set, and distribute verbose mode
	//
	m_verboseMode = m_profile->GetVerboseMode();
	m_states->SetVerboseMode( m_verboseMode );
	m_execTable->SetVerboseMode( m_verboseMode );
	m_log->SetVerboseMode( m_verboseMode );
	
	testMax = m_profile->GetNumTests();
#ifdef ITT_DEBUG
	cout << "DEBUG Program: Getting Number of Tests '" << testMax << "'" << endl;
#endif

	//
	// check for state recovery
	// if true, do the following:
	// Get current test and last test from test results file
	// if current test name is different, add to end as seg faulto
	// if current test name and last test name are the same, make sure 
	// last test is a seg fault
	// find the current test in the profile
	// find the number of that test in the profile
	// set start to the next test
	//
	if( m_states->GetRecoveryState() == true || m_states->GetRecoveryFlag() == true )
	{
		//
		// for the recovery flag to have been set we need to 
		// either have RESTARTED from a seg fault, not just
		// caught one in the test itself
		// so all we need to do is set the test result as seg fault
		//
		m_states->SetTestResult( IT_SEG_FAULT );
#ifdef ITT_DEBUG
		cout << "DEBUG Program Recovery: Setting Test Result 'IT_SEG_FAULT'" << endl;
#endif
		//
		// now find the test position in the profile
		//
		m_states->GetCurrentTestName( lastTest );
#ifdef ITT_DEBUG
		cout << "DEBUG Program Recovery: Getting test name '" << lastTest << "'" << endl;
#endif
		while( start<=testMax && strcmp( lastTest, m_profile->GetTestName( start )) != 0 )
		{
			start++;
		}
		//
		// move past the seg faulting test
		//
		start++;
	}
	
	//
	// run the tests for no recovery
	//
	for( test=start ; test<=testMax ; test++ )
	{
		precursorFail = false;
		strcpy( testName, m_profile->GetTestName( test ));
#ifdef ITT_DEBUG
		cout << "DEBUG Program: Getting test name '" << testName << "' for test #" << test << endl;
#endif
		//
		// check precursors
		// 
		if( m_execTable->GetPrecursor( testName ) != NULL 
			&& m_states->HasTestRun( m_execTable->GetPrecursor( testName )) == false  )
		{
			precursors = new( struct precursor );
			lastPrecursor = precursors;
			lastPrecursor->next = NULL;
			lastPrecursor->previous = NULL;
			strcpy( lastPrecursor->testName, m_execTable->GetPrecursor( testName ));
			//
			// build precursor list
			//
			while( m_execTable->GetPrecursor( lastPrecursor->testName ) != NULL
				&& m_states->HasTestRun( m_execTable->GetPrecursor( lastPrecursor->testName )) == false )
			{
				lastPrecursor->next = new( struct precursor );
				lastPrecursor->next->next = NULL;
				lastPrecursor->next->previous = lastPrecursor;
				strcpy( lastPrecursor->next->testName, m_execTable->GetPrecursor( lastPrecursor->testName ));
				lastPrecursor = lastPrecursor->next;
			}
			//
			// now check if we can run it
			//
			if( m_states->GetTestResult( lastPrecursor->testName ) != IT_PASS )
			{
				precursorFail = true;
			}
			else
			{
				struct precursor *currentPrecursor = lastPrecursor;
				//
				// run precursor list
				//
				while( precursorFail == false && currentPrecursor != NULL )
				{
					m_states->SetCurrentTestName( currentPrecursor->testName );
#ifdef ITT_DEBUG
					cout << "DEBUG Program: Running precursor '" << currentPrecursor->testName << "'" << endl;
#endif
					m_states->SetTestResult( m_execTable->ExecuteTest( currentPrecursor->testName ));
					if( m_states->GetTestResult( currentPrecursor->testName ) != IT_PASS )
					{
						precursorFail = true;
					}
					else
					{
						currentPrecursor = currentPrecursor->previous;
					}
				}
			}
		}
		//
		// delete precursor list
		//
		while( lastPrecursor != NULL )
		{
			struct precursor *temp = lastPrecursor->previous;
			delete( lastPrecursor );
			lastPrecursor = temp;
		}

		//
		// execute the test itself
		//
		if( precursorFail == false )
		{
			m_states->SetCurrentTestName( testName );
#ifdef ITT_DEBUG
			cout << "DEBUG Program: Executing test '" << testName << "'";
#endif
			m_states->SetTestResult( m_execTable->ExecuteTest( testName ));
		}
		else
		{
			m_states->SetCurrentTestName( testName );
			m_states->SetTestResult( IT_NOT_RUN );
		}
	}
	
	//
	// write log
	//
	m_log->WriteLog( m_profile->GetLogfileName());
	
	return( true );
}

//##ModelId=074747474617
void
IT_ProgramController::SetVerboseMode( bool flag )
{
	return;
}

//##ModelId=472757564617
void
IT_ProgramController::CheckStateRecovery()
{
	return;
}

//##ModelId=676377204617
void
IT_ProgramController::RunTests()
{
	int	num_tests = 0;
	//
	// get number of tests
	//
	
	//
	// loop on tests
	//
	
	//
	// check and run precursors
	//
	
	//
	// run the test
	//
	
	return;
}

//##ModelId=3724A7274617
void
IT_ProgramController::RunOneTest()
{
	return;
}

//##ModelId=276257774617
void
IT_ProgramController::CheckPrecursor()
{
	return;
}

//##ModelId=757113704617
void
IT_ProgramController::ExecuteTest()
{
	return;
}

//##ModelId=737364714617
void
IT_ProgramController::RunPrecursors()
{
	return;
}

//##ModelId=372447374617
void
IT_ProgramController::CleanUp()
{
	return;
}

