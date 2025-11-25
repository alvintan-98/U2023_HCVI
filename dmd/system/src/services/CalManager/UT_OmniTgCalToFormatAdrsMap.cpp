#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

#include <unistd.h>
#include <string.h>

#include "OmniTgCalToFormatAdrsMap.h"

using namespace std;

using namespace CSC::DMD::CalManager;

static const std::string goldFileName( "/tools/unitTestSupportFiles/UT_OmniTgCalToFormatAdrsMap.gold" );

/**************************************************************
 *
 *
 */
void readGoldFile ( std::string& gldEvents )
{
    char* baseDmdDir = getenv ( "DMD" );
    if ( 0 == baseDmdDir ) {
	cout << "The environment variable DMD is not set " << endl;
	exit ( 0 );
    }

    std::string goldFileFullName = baseDmdDir + goldFileName;

    std::fstream goldFile ( goldFileFullName.c_str ( ), ios::in );

    while ( goldFile ) {
	char buf[ 100 ];
	goldFile.getline ( buf, sizeof ( buf ) );
	char* p;
	if ( (p = index ( buf, '\r' ) ) != 0 ) *p = '\0';
	if ( goldFile )	{
	    strcat ( buf , "\n" );
	    gldEvents += buf ;
	}
    }
}

/**************************************************************
 *
 *
 */
void displayAndSaveToGoldFile ( char* arg, std::string tgEvents )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    cout << tgEvents;

    if ( strcmp ( arg , "ug" ) == 0 ) {
	if ( access ( goldFileFullName.c_str ( ) , W_OK ) != 0 ) {
	    cout << "Save to gold file" << endl;
	    std::string cmd = "cleartool co -nc " + goldFileFullName;
	    system ( cmd.c_str ( ) );
	}

	std::ofstream goldFile ( goldFileFullName.c_str ( ) );
	goldFile << tgEvents;
	goldFile.close ( );
    }
}

/**************************************************************
 *
 *
 */
void readtgCalToFormatAdrsMap ( std::string& tgCalToFormatAdrsMap )
{

    OmniTgCalToFormatAdrsMap*  omniTgCalToFormatAdrsMap = 
	OmniTgCalToFormatAdrsMap::OmniTgCalToFormatAdrsMapInstance ( );
    
    std::stringstream oStream;

    omniTgCalToFormatAdrsMap->display ( oStream );
    tgCalToFormatAdrsMap = oStream.str ( );

}

/**************************************************************
 *
 *
 */
int main ( int argc, char** argv )
{
    std::string goldCalToFormatAdrsMap;
    std::string tgCalToFormatAdrsMap;

    readtgCalToFormatAdrsMap ( tgCalToFormatAdrsMap );

    if ( argc > 1 && argv[ 1 ][ 0 ] == 'u' ) {
	displayAndSaveToGoldFile ( argv[ 1 ] , tgCalToFormatAdrsMap );
	exit ( 0 );
    } 

    int testStatus = 0;

    readGoldFile ( goldCalToFormatAdrsMap );

    if ( tgCalToFormatAdrsMap == goldCalToFormatAdrsMap ) testStatus = 0;
    else testStatus = 1;

    if ( argc > 1 && argv [ 1 ][ 0 ] == 'd' ) {
	cout << "Gold -->" << goldCalToFormatAdrsMap.size ( ) << endl << goldCalToFormatAdrsMap << "<---AAA" << endl;
	cout << "Actual -->" << tgCalToFormatAdrsMap.size ( ) << endl << tgCalToFormatAdrsMap << "<---BBB" << endl;
    }

    cout << ( testStatus == 0 ? "Pass " :  "Fail " ) << endl;

    return testStatus;

}
