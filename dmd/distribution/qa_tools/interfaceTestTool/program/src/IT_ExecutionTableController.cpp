#include <iostream>
#include "IT_ExecutionTableController.h"

using namespace std;

//##ModelId=404E41AA00A1
IT_ExecutionTableController::IT_ExecutionTableController()
{
	Initialize();
}

//##ModelId=404E41AA00D5
IT_ExecutionTableController::~IT_ExecutionTableController()
{
}

//##ModelId=727046734617
void
IT_ExecutionTableController::SetVerboseMode( bool flag )
{
	m_verboseMode = flag;

	return;
}

//##ModelId=7777772D4617
void
IT_ExecutionTableController::Initialize()
{
	m_tableSize = 0;
	m_verboseMode = true;

//#ifdef UT_EN
	//
	// set up test apis here
	//
	//		Test Name		Precursors	comments	pointer
	SetTableElement( "pass", 		NULL, 		NULL, 		&IT_APITests::ut_Pass );
	SetTableElement( "fail", 		"pass", 	"api1", 	&IT_APITests::ut_Fail );
	SetTableElement( "seg_fault", 		"pass", 	"", 		&IT_APITests::ut_SegFault );
	SetTableElement( "verbose",		"pass",		"api6 api7 api8",&IT_APITests::ut_VerboseMode );
	
	SetTableElement( "FT_Indy_1",		NULL,		NULL,		&IT_APITests::ft_Indy_1 );
	SetTableElement( "FT_Indy_2",		NULL,		NULL,		&IT_APITests::ft_Indy_2 );
	SetTableElement( "FT_Indy_3",		NULL,		NULL,		&IT_APITests::ft_Indy_3 );
	SetTableElement( "FT_Indy_4",		NULL,		NULL,		&IT_APITests::ft_Indy_4 );
	
	SetTableElement( "FT_Inter1_1",		NULL,		NULL,		&IT_APITests::ft_Inter1_1 );
	SetTableElement( "FT_Inter1_2",		NULL,		NULL,		&IT_APITests::ft_Inter1_2 );
	SetTableElement( "FT_Inter1_3",		"FT_Inter1_1",	NULL,		&IT_APITests::ft_Inter1_3 );
	SetTableElement( "FT_Inter1_4",		"FT_Inter1_2",	NULL,		&IT_APITests::ft_Inter1_4 );
	SetTableElement( "FT_Inter1_5",		"FT_Inter1_3",	NULL,		&IT_APITests::ft_Inter1_5 );

	SetTableElement( "FT_SF_NoStr_1",	NULL,		NULL, 		&IT_APITests::ft_SF_NoStr_1 );
	SetTableElement( "FT_SF_NoStr_2", 	NULL,		NULL, 		&IT_APITests::ft_SF_NoStr_2 );
	SetTableElement( "FT_SF_NoStr_3", 	NULL,		NULL, 		&IT_APITests::ft_SF_NoStr_3 );

	SetTableElement( "FT_SF_1Str_1", 	NULL,		NULL, 		&IT_APITests::ft_SF_1Str_1 );
	SetTableElement( "FT_SF_1Str_2", 	"FT_SF_1Str_1",	NULL, 		&IT_APITests::ft_SF_1Str_2 );
	SetTableElement( "FT_SF_1Str_3", 	NULL,		NULL, 		&IT_APITests::ft_SF_1Str_3 );
	SetTableElement( "FT_SF_1Str_4", 	"FT_SF_1Str_2",	NULL, 		&IT_APITests::ft_SF_1Str_4 );

//#else	
	//
	// set up real apis here
	//
	
//#endif
	return;
}

//##ModelId=275D75474617
const char *
IT_ExecutionTableController::GetPrecursor( int testIndex )
{
	if( testIndex >= m_tableSize || testIndex < 0 )
	{
		return( NULL );
	}

	return(( m_table[ testIndex ]).GetPrecursorName());
}

//##ModelId=404E7BD903DC
const char *
IT_ExecutionTableController::GetPrecursor( const char *testName )
{
	return( GetPrecursor( FindTest( testName )));
}

//##ModelId=404E7BDA017B
IT_TEST_RESULTS
IT_ExecutionTableController::ExecuteTest( int testIndex )
{
	if( testIndex >= m_tableSize || testIndex < 0 )
	{
		return( IT_ACCESS_VIOLATION );
	}
	return(( m_table[ testIndex ]).ExecuteTest( m_verboseMode ));
}

//##ModelId=404E7BDA02F7
IT_TEST_RESULTS
IT_ExecutionTableController::ExecuteTest( const char *testName )
{
	return( ExecuteTest( FindTest( testName )));
}

//##ModelId=404E7BDB00A0
const char *
IT_ExecutionTableController::GetTestName( int testIndex )
{
	if( testIndex >= m_tableSize || testIndex < 0 )
	{
		return( NULL );
	}

	return(( m_table[ testIndex ]).GetTestName());
}

//##ModelId=404E7BDB0230
int
IT_ExecutionTableController::FindTest( const char *testName )
{
	int 	i = 0;
	
	for( i=0 ; i<m_tableSize && i<1000 ; i++ )
	{
		if( strcmp( testName, ( m_table[ i ]).GetTestName()) == 0 )
		{
			return( i );
		}
	}

	return( -1 );
}

//##ModelId=404FC26301F7
const char *
IT_ExecutionTableController::GetAPIList( int testIndex )
{
	if( testIndex >= m_tableSize || testIndex < 0 )
	{
		return( NULL );
	}

	return(( m_table[ testIndex ]).GetAPIList( ));
}

//##ModelId=404FC2630298
const char *
IT_ExecutionTableController::GetAPIList( const char *testName )
{
	return( GetAPIList( FindTest( testName )));
}

//##ModelId=404FC5F60352
int
IT_ExecutionTableController::GetTableSize()
{
	return( m_tableSize );
}

//##ModelId=4050DF4C0396
void
IT_ExecutionTableController::SetTableElement( const char *name,
					      const char *precursor,
					      const char *apiList,
					      ptr_mem ptr )
{
	( m_table[ m_tableSize ]).SetTest( name, precursor, apiList, &m_tests, ptr );
	m_tableSize++;

	return;
}

