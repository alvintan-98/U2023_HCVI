#include <iostream>
#include <sstream>

#include "CSCSFWVersion.h"

using std::cout;
using std::endl;

static std::string versionName ( "SfwVersionTest" );

struct RevVerBuild {
public:
    int rev;
    int ver;
    int bld;
};

int
main ( )
{
    CSCSFWVersion rhsSfwVersion ( versionName, 3, 2, 1 );

    rhsSfwVersion.setMajorVer ( 3 );
    rhsSfwVersion.setMinorVer ( 2 );
    rhsSfwVersion.setBuildVer ( 1 );

    RevVerBuild x[] = {
	{ 3 , 2, 0},
	{ 3,  2, 1},
	{ 3,  2, 2},

	{ 3 , 1, 0},
	{ 3,  2, 0},
	{ 3,  3, 0},

	{ 3 , 1, 1},
	{ 3,  2, 1},
	{ 3,  3, 1},

	{ 3 , 1, 2},
	{ 3,  2, 2},
	{ 3,  3, 2},

	{ 4 , 1, 2},
	{ 1,  4, 5},

    };

    unsigned int rhsVersionNum = rhsSfwVersion.toUnsignedInt ( );
	    
    bool testPassed = true;
    for ( size_t i = 0 ; i < sizeof ( x ) / sizeof ( RevVerBuild ); ++i ) {
	CSCSFWVersion lhsSfwVersion ( versionName, x[i].rev, x[i].ver, x[i].bld );
	
	unsigned int lhsVersionNum = lhsSfwVersion.toUnsignedInt ( );

	bool greater        = ( lhsSfwVersion > rhsSfwVersion) == ( lhsVersionNum > rhsVersionNum );
	bool less           = (lhsSfwVersion < rhsSfwVersion)  == ( lhsVersionNum < rhsVersionNum );
	bool equal          = (lhsSfwVersion == rhsSfwVersion) == (lhsVersionNum == rhsVersionNum );
	bool greaterOrEqual = (lhsSfwVersion >= rhsSfwVersion) == (lhsVersionNum >= rhsVersionNum );
	bool lessOrEqual    = (lhsSfwVersion <= rhsSfwVersion) == (lhsVersionNum <= rhsVersionNum );

	if ( greater != 1 || less != 1 || equal != 1 || greaterOrEqual != 1 or lessOrEqual !=1 ) {
	    testPassed = false;
	}

	cout << endl;
	cout << "The lhs rev level is " << lhsSfwVersion;
	cout << "The Rhs rev level is " << rhsSfwVersion;

	cout << "Lhs >  Rhs = " << (lhsSfwVersion >  rhsSfwVersion) << ( greater        ? "": "<--" ) << endl;
	cout << "Lhs <  Rhs = " << (lhsSfwVersion <  rhsSfwVersion) << ( less           ? "": "<--" ) << endl;
	cout << "Lhs == Rhs = " << (lhsSfwVersion == rhsSfwVersion) << ( equal          ? "": "<--" ) << endl;
	cout << "Lhs >= Rhs = " << (lhsSfwVersion >= rhsSfwVersion) << ( greaterOrEqual ? "": "<--" ) << endl;
	cout << "Lhs <= Rhs = " << (lhsSfwVersion <= rhsSfwVersion) << ( lessOrEqual    ? "": "<--" ) << endl;
		  
    }

    return testPassed;

}
