#include "IT_ExecutionController.h"

using namespace std;

//##ModelId=409AB2A500E1
IT_ExecutionController::IT_ExecutionController()
{
}

//##ModelId=404E3EDF037C
IT_ExecutionController::IT_ExecutionController( const char *job )
{
	m_states = NULL;
	m_failMessages = NULL;
	m_numFailMessages = 0;
	m_job = NULL;

	m_job = new( char[ strlen( job ) + 1 ]);
	strcpy( m_job, job );

	init();
	//
	// state table creation must follow initialization here
	//
	m_states = new( IT_StateTableInterface );
}

//##ModelId=404E3EDF03A4
IT_ExecutionController::~IT_ExecutionController()
{
	if( m_states != NULL )
	{
		delete( m_states );
	}
	if( m_job != NULL )
	{
		delete[]( m_job );
	}

	deleteFailMessages();
}

//##ModelId=717516764617
void
IT_ExecutionController::RunTest()
{
	compilePatterns();
	linkJob();
	runJob();

	while( recover() == true )
	{	
		cout << "=> Recovering <=" << endl;
		runJob();
	}

	return;
}

//##ModelId=773218734617
void
IT_ExecutionController::getProfile()
{
	return;
}

//##ModelId=733737764617
void
IT_ExecutionController::reStart()
{
	return;
}

//##ModelId=674153734617
void
IT_ExecutionController::compilePatterns()
{
	char	pat_file[ 1000];
	char	stil_file[ 1000 ];
	char	dsc_inst[ 1000 ];
	int	dot_pos = 1;
	int	pat_file_length = 0;

	//
	// open the job file and get the pattern name
	//
	ifstream	job( m_job );
	if( job.is_open() == false )
	{
		cout << "Can't open job file" << endl;
		return;
	}

	while( !job.eof())
	{
		job >> pat_file;
		if( strcmp( "Pattern", pat_file ) == 0 )
		{
			//
			// next string is the pattern name
			//
			job >> pat_file;
			pat_file_length = strlen( pat_file );
			if( pat_file_length < 6 )
			{
				cout << "pattern file path/name too short" << endl;
				job.close();
				return;
			}
			//
			// check '.job' extension
			//
			while( dot_pos < pat_file_length && strncmp( ".pat", pat_file + dot_pos, 4 ) != 0 )
			{
				dot_pos++;
			}
			if( strncmp( ".pat", pat_file + dot_pos, 4 ) != 0 )
			{
				cout << "poorly formed pattern file name" << endl;
				job.close();
				return;
			}

			strncpy( stil_file, pat_file + 1, dot_pos );
			stil_file[ dot_pos ] = '\0';
			strcat( stil_file, "stil" );
			
			//
			// form the dsc instruction
			//
			strcpy( dsc_inst, BIN_DIR );
			strcat( dsc_inst, "/dsc " );
			strcat( dsc_inst, stil_file );
			strcat( dsc_inst, " -TDPIN128 -V0" );

			//
			// run the instruction
			//
			system( dsc_inst );
			job.close();
			return;
		}
	}
	
	job.close();
	cout << "Couldn't compile the patterns" << endl;

	return;
}

//##ModelId=737536474617
void
IT_ExecutionController::linkJob()
{
	char	link_inst[ 1000 ];

	//
	// form the instruction
	//
	strcpy( link_inst, BIN_DIR );
	strcat( link_inst, "/Link " );
	strcat( link_inst, m_job );

	//
	// run the instruction
	//
	system( link_inst );

	return;
}

//##ModelId=473572754617
void
IT_ExecutionController::startTester()
{
	return;
}

//##ModelId=7770707C4617
void
IT_ExecutionController::runJob()
{
	char	expect_inst[ 1000 ];

	if( m_job == NULL )
	{
		return;
	}
	
	strcpy( expect_inst, SCRIPT_DIR );
	strcat( expect_inst, "/control.exp " );
	strcat( expect_inst, m_job );
	strcat( expect_inst, " " );
	strcat( expect_inst, BIN_DIR );
	strcat( expect_inst, " | tee " );
	strcat( expect_inst, EXPECT_RESULTS );

	system( expect_inst );
	
	return;
}

//##ModelId=409AB2A50041
void
IT_ExecutionController::init()
{
	whackFile( CTRL_FILE );
	whackFile( TEST_RESULTS );
	setFailMessages();
}

//##ModelId=409AB2A5005F
void
IT_ExecutionController::whackFile( const char *filename )
{
	char temp[ 1000 ];
	if( strlen( filename ) > 900 )
	{
		return;
	}

	sprintf( temp, "rm -rf %s", filename );
	system( temp );

	return;
}

//##ModelId=409AB2A50091
void
IT_ExecutionController::setFailMessages()
{
	char	*messages[] =
	{
		"invalid spawn",
		"segmentation",
		"Abort",
		"exception",
		NULL
	};
	int i = 0;
	struct failMessage *last = NULL;

	while( messages[ i ] != NULL )
	{
		if( i == 0 )
		{
			m_failMessages = new( struct failMessage );
			m_failMessages->message = new( char[ strlen( messages[ i ]) + 1 ]);
			strcpy( m_failMessages->message, messages[ i ]);
			m_failMessages->next = NULL;
			last = m_failMessages;
		}
		else
		{
			last->next = new( struct failMessage );
			last = last->next;
			last->message = new( char[ strlen( messages[ i ]) + 1 ]);
			strcpy( last->message, messages[ i ]);
			last->next = NULL;
		}
		i++;
		m_numFailMessages = i;
	}

	return;
}

//##ModelId=409AB2A500A5
void
IT_ExecutionController::deleteFailMessages()
{
	int i = 0;
	struct failMessage	*temp = NULL;

	while( m_failMessages != NULL )
	{
		temp = m_failMessages;
		m_failMessages = m_failMessages->next;
		delete[]( temp->message );
		delete( temp );
	}
			
	return;
}

//##ModelId=409AB2A403C5
const char *
IT_ExecutionController::GetFailMessage( int mess )
{
	if( mess < 0 || mess >= m_numFailMessages )
	{
		return( NULL );
	}

	int i = 0;
	struct failMessage *temp = m_failMessages;

	while( temp != NULL && i < mess )
	{
		temp = temp->next;
		i++;
	}

	if( temp == NULL )
	{
		return( NULL );
	}

	return( temp->message );
}
//##ModelId=409AB2A500C3
bool
IT_ExecutionController::recover()
{
	char    *fail_messages[] =
	{
		"invalid spawn",
		"segmentation",
		"Abort",
		"exception",
		NULL
	};
	char	message[ 100 ];
	int	i = 0;

	ifstream	expect( EXPECT_RESULTS );
	
	if( expect.is_open() == false )
	{
		cout << "Cannot find " << EXPECT_RESULTS << endl;
		cout << "Recovery test not possible" << endl;
	}

	while( !expect.eof())
	{
		expect >> message;
		i = 0;
		while( fail_messages[ i ] != NULL )
		{
			if( strcmp( fail_messages[ i ], message ) == 0 )
			{
				expect.close();
				return( true );
			}
			i++;
		}
	}
	
	expect.close();

	return( false );
}

