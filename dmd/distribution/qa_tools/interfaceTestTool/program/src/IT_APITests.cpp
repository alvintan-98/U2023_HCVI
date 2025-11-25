#include <iostream>
#include <signal.h>
#include <fstream>
#include "IT_APITests.h"

using namespace std;

//##ModelId=404E6EB400A2
IT_APITests::IT_APITests()
{
}

//##ModelId=404E6EB4011A
IT_APITests::~IT_APITests()
{
}

//##ModelId=404E6D7C0200
IT_TEST_RESULTS 
IT_APITests::testTemplate( bool verbose, bool offline )
{
	//
	// use verbose mode = true to print
	// on cout interior results
	//
	// use offline to bypass bad get results
	// from offline mode, such as get() returns
	//
	IT_TEST_RESULTS	results = IT_FAIL;

	//
	// put code here
	//
	
	return( results );
}

//##ModelId=404FC2630161
IT_TEST_RESULTS 
IT_APITests::ut_Pass( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ut_pass" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=404FC2630189
IT_TEST_RESULTS 
IT_APITests::ut_Fail( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ut_Fail" << endl;
#endif
	return( IT_FAIL );
}

//##ModelId=404FC26301B1
IT_TEST_RESULTS 
IT_APITests::ut_SegFault( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ut_SegFault" << endl;
#endif
	throw( SIGSEGV );

	return( IT_PASS );
}

//##ModelId=4050A51600DF
IT_TEST_RESULTS 
IT_APITests::ut_VerboseMode( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ut_VerboseMode" << endl;
#endif
	ofstream file( "verbose_mode.txt" );

	//
	// use verbose mode = true to print
	// on cout interior results
	//
	if( verbose == true )
	{
		file << "true" << endl;
	}
	else
	{
		file << "false" << endl;
	}
	file.close();

	return( IT_PASS );
}

//##ModelId=407722D100C5
IT_TEST_RESULTS 
IT_APITests::ft_Indy_1( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Indy_1" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D10115
IT_TEST_RESULTS 
IT_APITests::ft_Indy_2( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Indy_2" << endl;
#endif
	return( IT_FAIL );
}

//##ModelId=407722D10147
IT_TEST_RESULTS 
IT_APITests::ft_Indy_3( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Indy_3" << endl;
#endif
	return( IT_FAIL );
}

//##ModelId=407722D10183
IT_TEST_RESULTS 
IT_APITests::ft_Indy_4( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Indy_4" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D101B5
IT_TEST_RESULTS 
IT_APITests::ft_Inter1_1( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Inter1_1" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D101F1
IT_TEST_RESULTS 
IT_APITests::ft_Inter1_2( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Inter1_2" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D1022D
IT_TEST_RESULTS 
IT_APITests::ft_Inter1_3( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Inter1_3" << endl;
#endif
	return( IT_FAIL );
}

//##ModelId=407722D10269
IT_TEST_RESULTS 
IT_APITests::ft_Inter1_4( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Inter1_4" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D102A5
IT_TEST_RESULTS 
IT_APITests::ft_Inter1_5( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_Inter1_5" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D102EB
IT_TEST_RESULTS 
IT_APITests::ft_SF_NoStr_1( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_NoStr_1" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D10328
IT_TEST_RESULTS 
IT_APITests::ft_SF_NoStr_2( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_NoStr_2" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D1036E
IT_TEST_RESULTS 
IT_APITests::ft_SF_NoStr_3( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_NoStr_3" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D103B4
IT_TEST_RESULTS 
IT_APITests::ft_SF_1Str_1( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_1STR_1" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D20012
IT_TEST_RESULTS 
IT_APITests::ft_SF_1Str_2( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_1Str_2" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D20058
IT_TEST_RESULTS 
IT_APITests::ft_SF_1Str_3( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_1Str_3" << endl;
#endif
	return( IT_PASS );
}

//##ModelId=407722D2009E
IT_TEST_RESULTS 
IT_APITests::ft_SF_1Str_4( bool verbose, bool offline  )
{
#ifdef ITT_DEBUG
	cout << "DEBUG APITests: executing ft_SF_1Str_4" << endl;
#endif
	return( IT_PASS );
}

