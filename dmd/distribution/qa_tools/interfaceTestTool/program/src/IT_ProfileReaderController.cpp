#include <iostream>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "IT_ProfileReaderController.h"

using namespace std;

//##ModelId=404E415B016A
IT_ProfileReaderController::IT_ProfileReaderController()
{
	m_profileName = "";
}

//##ModelId=404E415B019E
IT_ProfileReaderController::~IT_ProfileReaderController()
{
}

//##ModelId=720C872B4617
bool
IT_ProfileReaderController::SetProfileName( const string& name )
{
	//
	// now check to see if the file 'name' actually exists
	// 
	ifstream profile( name.data());
	if( profile.is_open() == false )
	{
		return( false );
	}
	profile.close();
	
#ifdef ITT_DEBUG
	cout << "DEBUG ProfileReader: Setting profile name '" << name << "'" << endl;
#endif
	m_profileName = name;

	return( true );
}

//##ModelId=7727737C4617
bool
IT_ProfileReaderController::GetVerboseMode()
{
	bool mode = true;

	if( GetData( "VERBOSE_MODE", &mode ) != PR_PASS )
	{
		return( true );
	}
	
	return( mode );
}

//##ModelId=757071774617
const char *
IT_ProfileReaderController::GetTestName( int index )
{
	char testToken[ 100 ];

	if( index <= 0 )
	{
		return( NULL );
	}

	sprintf( testToken, "TEST_%d", index );
	if( GetData( testToken, m_returnChar ) != PR_PASS )
	{
		return( NULL );
	}
	
	return( m_returnChar );
}

//##ModelId=7C7776704617
const char *
IT_ProfileReaderController::GetLogfileName()
{
	if( GetData( "LOGFILE_NAME", m_returnChar ) != PR_PASS )
	{
		return( NULL );
	}
	
	return( m_returnChar );
}

//##ModelId=40587D620271
int
IT_ProfileReaderController::GetNumTests()
{
	int data = 0;

	if( GetData( "NUM_TESTS", &data ) != PR_PASS )
	{
		return( 0 );
	}
	
	return( data );
}

//##ModelId=405881DB00A7
IT_PRCStatus
IT_ProfileReaderController::GetData( const char *token, char *data )
{
	char	temp[ 100 ];
	char	temp_token[ 100 ];
	char	temp_data[ 100 ];
	int	num_items = 0;

	//
	// search from the beginning of the file
	//
	ifstream profile( m_profileName.data());
	if( profile.is_open() == false )
	{
		return( PR_FAIL );
	}

	while( !profile.eof())
	{
		profile.getline( temp, 100 );
		num_items = sscanf( temp, "%s%s", temp_token, temp_data );
		if( strcmp( token, temp_token ) == 0 )
		{
			if( num_items == 2 )
			{
				strcpy( data, temp_data );
				profile.close();
#ifdef ITT_DEBUG
				cout << "DEBUG ProfileReader: getting data '" << data << "' for token '";
				cout << token << "'" << endl;
#endif
				return( PR_PASS );
			}
			else
			{
				strcpy( data, "" );
				profile.close();
				return( PR_FAIL );
			}
		}
	}
	
	strcpy( data , "" );
	profile.close();
	return( PR_FAIL );
}

//##ModelId=405881DB01AB
IT_PRCStatus
IT_ProfileReaderController::GetData( const char *token, int *data )
{
	char	temp[ 100 ];
	int	length = 0;
	int	i = 0;

	if( GetData( token, temp ) != PR_PASS )
	{
		*data = 0;
		return( PR_FAIL );
	}
	
	//
	// make sure there is a string
	//
	length = strlen( temp );
	if( length == 0 )
	{
		return( PR_FAIL );
	}

	//
	// make sure each character is a digit
	//
	for( i=0 ; i<length ; i++ )
	{
		if( isdigit( temp[ i ]) == 0 )
		{
			return( PR_FAIL );
		}
	}

	//
	// convert to an int
	//
	*data = atoi( temp );

	return( PR_PASS );
}

//##ModelId=405881DB02A5
IT_PRCStatus
IT_ProfileReaderController::GetData( const char *token, bool *data )
{
	char	temp[ 100 ];
	
	if( GetData( token, temp ) != PR_PASS )
	{
		*data = 0;
		return( PR_FAIL );
	}

	if( strcmp( "true", temp ) == 0 )
	{
		*data = true;
		return( PR_PASS );
	}
	else if( strcmp( "false", temp ) == 0 )
	{
		*data = false;
		return( PR_PASS );
	}

	*data = 0;

	return( PR_FAIL );
}

