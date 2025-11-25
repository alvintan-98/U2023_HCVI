#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

#include <unistd.h>
#include <string.h>
#include <strings.h>

#include "CException.h"
#include "VenusType.h"

#include "Dpin96AcCalReader.h"
#include "Dpin96AcCalNvmContainer.h"

using namespace std;

using namespace CSC::DMD::CalManager;

static const std::string goldFileName( "/tools/unitTestSupportFiles/UT_Dpin96AcCal.gold" );

/**************************************************************
 *
 *
 */
void readGoldFile ( std::string& goldCal )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    std::ifstream goldFile ( goldFileFullName.c_str ( ) );

    while ( goldFile ) {
	char buf[ 700 ];
	goldFile.getline ( buf, sizeof ( buf ) );
	char* p;
	if ( (p = index ( buf, '\r' ) ) != 0 ) *p = '\0';
	if ( goldFile )	{
	    strcat ( buf , "\n" );
	    goldCal += buf ;
	}
    }

}

/**************************************************************
 *
 *
 */
void getCalData ( std::string& calFileData,
		  Dpin96AcCalReader* calReader )
{

    std::stringstream oStream;

    const char* edgeNames [ ] = { "DrvH",
				  "DrvL",
				  "StrbH",
				  "StrbL" };

    int channelNumbers[ ] = { 0, 1 };
    int tgNumbers[ ] = { 0, 1, 2, 3 };

    int numberOfEdgeNames = sizeof ( edgeNames ) / sizeof ( char* );
    int numberOfChannels = sizeof ( channelNumbers ) / sizeof ( int );
    int numberOfTgs = sizeof ( tgNumbers ) / sizeof ( int );

    for ( int chnlIndex = 0 ; chnlIndex < numberOfChannels; ++chnlIndex ) {
	int chnlNum = channelNumbers [ chnlIndex ];
	for ( int tgIndex = 0 ; tgIndex < numberOfTgs; ++tgIndex ) {
	    int tgNumber = tgNumbers[ tgIndex ];
	    for ( int edgeIndex = 0 ; edgeIndex < numberOfEdgeNames; ++edgeIndex ) {
		double calValue = calReader->getTgCalValue ( chnlNum,
							     tgNumber, 
							     edgeNames[ edgeIndex ] );
		oStream << " Channel " << chnlNum
			<< " Tg " << tgNumber
			<< " Edge " << edgeNames[ edgeIndex ]
			<< " " << calValue << endl;
	    }
	}
    }

    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void readOneCalFile ( int module, int slot,
		      std::string& calFileData )
{
    Dpin96AcCalNvmContainer dpin96AcCalNvmContainer ( 0, 0 );
    dpin96AcCalNvmContainer.m_tgCalibrated = false;

    Dpin96AcCalReader* calReader = 
	Dpin96AcCalReader::getFileReader ( module, slot,
					   dpin96AcCalNvmContainer,
					   CSC::DMD::keVenus2R3 );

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

    int slots [ ] = { 1, 2 };

    int module = 0;

     for ( size_t i = 0 ; i < sizeof ( slots ) / sizeof ( int ) ; ++i ) {
 	readOneCalFile ( module, slots[ i ], calFileData );
     }

    const char* calFileNames [ ] = { "NoneExiStantFile_",
				     "Dpin96AcCalBadHeader_",
				     "Dpin96AcCalBadNumeric_",
				     "Dpin96AcCalNoCalValue_"};

    int numberOfCalFiles = sizeof ( calFileNames ) / sizeof (char *);
    for ( int i = 0 ; i < numberOfCalFiles; ++i ) {
	setenv ( "DMD_DPIN96_AC_CAL_FILE", calFileNames[ i ] , 1 );
	readOneCalFile ( 0, 1, calFileData );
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

	std::ofstream goldFile ( goldFileFullName.c_str ( ) );
	goldFile << calFileData;
	goldFile.close ( );
    }
}

/**************************************************************
 *
 *
 */
int main ( int argc, char** argv )
{
    if ( 0 == getenv ("DMD") ) {
	exit ( 0 );
    }

    int testStatus = 0;

    std::string calFileData;
    readCalFile ( calFileData );

    if ( argc > 1 ) {
	displayAndSaveToGoldFile ( argv[ 1 ] , calFileData );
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
