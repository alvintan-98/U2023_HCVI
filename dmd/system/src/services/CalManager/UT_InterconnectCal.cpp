#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

#include <unistd.h>
#include <string.h>

#include "CException.h"

#include "InterconnectCalFileReaderImp.h"
#include "InterconnectCalReader.h"

using namespace std;

using namespace CSC::DMD::CalManager;

static std::string goldFileName( "/tools/unitTestSupportFiles/UT_InterConnect.gold" );

/**************************************************************
 *
 *
 */
void readGoldFile ( std::string& gldEvents )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    std::ifstream goldFile ( goldFileFullName.c_str ( ) );

    while ( goldFile ) {
	char buf[ 500 ];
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
void getCalData ( std::string& calFileData,
		  InterconnectCalReader* calReader )
{
    int module[ ] = { 0, 0, 3 };
    int slot [ ]  = { 0, 1, 2 };
    int channelNumbers[ ] = { 0, 1, 2, 3, 4, 5 };

    int numberOfChannels = sizeof ( channelNumbers ) / sizeof ( int );

    std::stringstream oStream;

    for ( size_t i = 0 ; i < sizeof ( module ) / sizeof ( int ); ++ i ) {

	for ( int chnlIndex = 0 ; chnlIndex < numberOfChannels ; ++ chnlIndex ) {

	    double calValue = calReader->getCalValue ( module[ i ],
						       slot[ i ] ,
						       channelNumbers[ chnlIndex ] );
	    oStream << "Module " << module [ i ] << " slot " << slot[ i ] 
		    << " Channel " << channelNumbers[ chnlIndex ]
		    << " " << calValue << endl;
	}
    }

    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void readOneCalFile ( std::string& calFileData )
{
    InterconnectCalReader* calReader = 
	InterconnectCalReader::getFileReader ();

    try {
	calReader->readCalFile ( );
    } catch  ( CSCException e ) {
	std::string msg = e.getUserMessage ( );
	size_t pos;
	while ( ( pos = msg.find ( '\r' )) != string::npos ) {
	    msg.erase( pos, 1 );
	}
	calFileData = calFileData + msg + '\n';
	delete calReader;
	return;
    }

    bool scaled = true;

    for ( int i = 0 ; i < 2; ++i ) {
	stringstream oStream;
	calReader->display ( oStream, scaled );
	calFileData = calFileData + oStream.str ( );
	scaled = false;
    }

    getCalData ( calFileData, calReader );

    delete calReader;
}

/**************************************************************
 *
 *
 */
void readCalFile ( std::string& calFileData )
{

    std::string dmdBaseDir ( getenv ( "DMD" ) );

    const std::string calManagerDir ( "/src/services/CalManager/" );
    
    std::string calFilePath = dmdBaseDir + calManagerDir;
    setenv ( "DMD_CAL_HOME_DIR", calFilePath.c_str( ), 1 );

    const char* calFileNames [ ] = { "NoneExiStantFile.xml",
				     "InterconnectCalBadHeader.xml",
				     "InterconnectCalBadNumeric.xml",
				     "InterconnectCalNoCalValue.xml",
				     "InterconnectCal.xml" };

    for ( size_t i = 0 ; i < sizeof ( calFileNames ) / sizeof ( char*) ; ++i ) {
	setenv ( "DMD_INTERCONNECT_CAL_FILE", calFileNames[ i ] , 1 );
	readOneCalFile ( calFileData );
    }
}

/**************************************************************
 *
 *
 */
void displayAndSaveToGoldFile ( char* arg, std::string calFileData )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    if ( strcmp ( arg , "ug" ) == 0 ) {
	if ( access ( goldFileFullName.c_str ( ) , W_OK ) != 0 ) {
	    std::string cmd = "cleartool co -nc " + goldFileFullName;
	    system ( cmd.c_str ( ) );
	}
    }

    std::ofstream goldFile ( goldFileFullName.c_str ( ) );
    goldFile << calFileData;
    goldFile.close ( );
    cout << calFileData;
}

/**************************************************************
 *
 *
 */
int main ( int argc, char** argv )
{
    int testStatus = 0;

    if ( 0 == getenv ("DMD") ) {
	exit ( 0 );
    }

    std::string calFileData;

    readCalFile ( calFileData );

    if ( argc > 1 && argv[ 1 ] [ 0 ] == 'u' ) {
	displayAndSaveToGoldFile ( argv[ 1 ], calFileData );
	exit ( 0 );
    } 

    std::string goldCal;
    readGoldFile ( goldCal );

    if ( calFileData == goldCal ) testStatus = 0;
    else testStatus = 1;

    if ( argc > 1 && argv [ 1 ][ 0 ] == 'd' ) {
        cout << "GoldCal-->" << goldCal.size ( ) << endl << goldCal << "<---AAA" << endl;
        cout << "CalFileData-->" << calFileData.size ( ) << endl << calFileData << "<---BBB" << endl;
    }

    cout << ( testStatus == 0 ? "Pass ": "Fail " ) << endl;

    return testStatus;
}
