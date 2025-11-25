//************************************************
//
// timingAPITest.cpp
//
// Description:
// 	Methods for class TP_timingAPITest
//
// Revision History:
// 	9/24/03		dh	initial
//
//--------------------------------------------------
#include <unistd.h>
#include <string.h>
#include "timingAPITest.h"
#include "CscDmd.h"

using namespace std;

///////////////////////////////////////////////////
//
//  TP_timingAPITest()
//
//  Description: constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
////////////////////////////////////////////////////
TP_timingAPITest::TP_timingAPITest()
{
	int i;
	int j;
	char	temp_buf[ CHAR_BUF_SIZE ];

	//
	// create timing so we can easily change number of
	// groups with the #define NUM_TIMING_GROUPS above
	//
	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		m_timing[ i ] = NULL;

		sprintf( temp_buf, "myTiming%d", i );
		m_timingNames[ i ] = new( char[ strlen( temp_buf ) + 1 ]);
		strcpy( m_timingNames[ i ], temp_buf );
	}

	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		for( j=0 ; j<NUM_WFT ; j++ )
		{
			m_wft[ i ][ j ] = NULL;
		}
	}

	for( i=0 ; i<NUM_WFT ; i++ )
	{
		sprintf( temp_buf, "myWFT%d", i );
		m_wftNames[ i ] = new( char[ strlen( temp_buf ) + 1 ]);
		strcpy( m_wftNames[ i ], temp_buf );
	}
	
	m_testLog.open( "timingAPITest.log" );
}

////////////////////////////////////////////////////
//
//  ~TP_timingAPITest()
//
//  Description: destructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
////////////////////////////////////////////////////
TP_timingAPITest::~TP_timingAPITest()
{
	int i;

	m_testLog.close();

	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		delete[]( m_timingNames[ i ]);
	}

	for( i=0 ; i<NUM_WFT ; i++ )
	{
		delete[]( m_wftNames[ i ]);
	}
}

////////////////////////////////////////////////////
//
//  createTimingGroups()
//
//  Description: create timing groups
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::createTimingGroups( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;
	
	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		cout << "Creating timing " << m_timingNames[ i ] << "\n";
		m_testLog << "Creating timing " << m_timingNames[ i ] << "\n";
		m_timing[ i ] = cscTester->createTiming( m_timingNames[ i ]);
		cout << hex << "Timing interface pointer = 0x" << m_timing[ i ] << "\n";
		m_testLog << hex << "Timing interface pointer = 0x" << m_timing[ i ] << "\n";
		if( m_timing == NULL )
		{
			cout << "TEST_ERROR: Null interface pointer\n\n";
			m_testLog << "TEST_ERROR: Null interface pointer\n\n";
			return( false );
		}
	}
	cout << "\n";
	m_testLog << "\n";

	return( true );
}

////////////////////////////////////////////////////
//
//  removeTimingGroups()
//
//  Description: delete timing groups
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::removeTimingGroups( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;

	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		cout << "Remove timing " << m_timingNames[ i ] << "\n";
		m_testLog << "Remove timing " << m_timingNames[ i ] << "\n";
		cscTester->removeTiming( m_timingNames[ i ]);
	}
	cout << "\n";
	m_testLog << "\n";

	return( true );
}

////////////////////////////////////////////////////
//
//  checkTimingGroupNames()
//
//  Description: check existence and number of timing groups
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::checkTimingGroupNames( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;

	vector<string> timingNames;
	cscTester->getTimingNames( timingNames );
	if( timingNames.size() != NUM_TIMING_GROUPS )
	{
		cout << "TEST_ERROR: # of timing groups is " << timingNames.size();
		cout << " should be " << NUM_TIMING_GROUPS << "\n\n";
		m_testLog << "TEST_ERROR: # of timing groups is " << timingNames.size();
		m_testLog << " should be " << NUM_TIMING_GROUPS << "\n\n";

		return( false );
	}

	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		cout << "Checking Timing Group Name " << m_timingNames[ i ] << "\n";
		m_testLog << "Checking Timing Group Name " << m_timingNames[ i ] << "\n";
		if( strcmp(( timingNames[ i ]).data(), m_timingNames[ i ]) != 0 )
		{
			cout << ( timingNames[ i ]).data() << " does not";
		        cout << " correspond to " << m_timingNames[ i ] << "\n\n";
			m_testLog << ( timingNames[ i ]).data() << " does not";
		        m_testLog << " correspond to " << m_timingNames[ i ] << "\n\n";
			
			return( false );
		}
	}
	cout << "\n";
	m_testLog << "\n";

	return( true );
}

////////////////////////////////////////////////////
//
//  removeAll()
//
//  Description: remove all interface artifacts
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::removeAll( char *message )
{
	bool status = true;

	if( removeTimingGroups( message ) == false )
	{
		status = false;
	}

	if( removeWFT( message ) == false )
	{
		status = false;
	}

	return( status );
}

////////////////////////////////////////////////////
//
//  createWFT()
//
//  Description: create waveform tables
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::createWFT( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;
	int j;
	
	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		for( j=0 ; j<NUM_WFT ; j++ )
		{
			cout << "Creating WFT " << m_wftNames[ j ] << " for " << m_timingNames[ i ] << "\n";
			m_testLog << "Creating WFT " << m_wftNames[ j ] << " for " << m_timingNames[ i ] << "\n";
			m_wft[ i ][ j ] = cscTester->Timing( m_timingNames[ i ])->createWaveformTable( m_wftNames[ j ]);
			cout << hex << "WFT interface pointer = 0x" << m_wft[ i ][ j ] << "\n";
			m_testLog << hex << "WFT interface pointer = 0x" << m_wft[ i ][ j ] << "\n";
			if( m_wft[ i ][ j ] == NULL )
			{
				cout << "TEST_ERROR: Null interface pointer\n\n";
				m_testLog << "TEST_ERROR: Null interface pointer\n\n";
				return( false );
			}
		}
	}
	cout << "\n";
	m_testLog << "\n";

	return( true );
}

////////////////////////////////////////////////////
//
//  removeWFT()
//
//  Description: remove waveform tables
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::removeWFT( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;
	int j;

	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		for( j=0 ; j<NUM_WFT ; j++ )
		{
			cout << "Remove " << m_timingNames[ i ] << " waveform table " << m_wftNames[ j ] << "\n";
			m_testLog << "Remove " << m_timingNames[ i ] << " waveform table " << m_wftNames[ j ] << "\n";
			cscTester->Timing( m_timingNames[ i ])->removeWaveformTable( m_wftNames[ j ]);
		}
	}
	cout << "\n";
	m_testLog << "\n";
	
	return( false );
}

////////////////////////////////////////////////////
//
//  checkWFTNames()
//
//  Description: check existence and number of waveform tables
//
//  Arguments: none
//
//  Return Value: bool, true = pass, false = fails
//
//  Comments: 
//
////////////////////////////////////////////////////
bool
TP_timingAPITest::checkWFTNames( char *message )
{
	cout << message << "\n";
	cout << "====================\n";
	m_testLog << message << "\n";
	m_testLog << "====================\n";

	int i;
	int j;

	vector<string> wftNames;
	
	//
	// test size
	//
	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		cscTester->Timing( m_timingNames[ i ])->getWaveformTableNames( wftNames );
		if( wftNames.size() != NUM_WFT )
		{
			cout << "TEST_ERROR: # of timing groups is " << wftNames.size();
			cout << " should be " << NUM_WFT << "\n\n";
			m_testLog << "TEST_ERROR: # of timing groups is " << wftNames.size();
			m_testLog << " should be " << NUM_WFT << "\n\n";

			return( false );
		}
	}

	//
	// test numbers
	//
	for( i=0 ; i<NUM_TIMING_GROUPS ; i++ )
	{
		for( j=0 ; j<NUM_WFT ; j++ )
		{
			cout << "Checking " << m_timingNames[ i ] << " WFT name " << m_wftNames[ j ] << "\n";
			m_testLog << "Checking " << m_timingNames[ i ] << " WFT name " << m_wftNames[ j ] << "\n";
			if( strcmp(( wftNames[ j ]).data(), m_wftNames[ j ]) != 0 )
			{
				cout << ( wftNames[ j ]).data() << " does not";
		        	cout << " correspond to " << m_wftNames[ j ] << "\n\n";
				m_testLog << ( wftNames[ j ]).data() << " does not";
		        	m_testLog << " correspond to " << m_wftNames[ j ] << "\n\n";
			
				return( false );
			}
		}
	}
	cout << "\n";
	m_testLog << "\n";
	
	return( false );
}

