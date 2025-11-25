#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

#include <unistd.h>
#include <string.h>

#include "CException.h"
#include "FixtureCalReader.h"

using namespace std;

using namespace CSC::DMD::CalManager;

static const std::string goldFileName( "/tools/unitTestSupportFiles/UT_FixtureCal.gold" );

/**************************************************************
 *
 *
 */
void readGoldFile ( std::string& goldCal )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    std::fstream goldFile ( goldFileFullName.c_str ( ), ios::in );

    while ( goldFile ) {
	char buf[ 500 ];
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
void getChannelBasedTimingCalData ( std::string&      calFileData,
				    FixtureCalReader* calReader )
{
    std::stringstream oStream;

    std::vector<ChannelID> channelIds;

    calReader->getAllCalChannels ( channelIds );

    oStream << endl << endl << "Timing Cal Data Start :- " << endl ;

    std::vector<ChannelID>::const_iterator itor = channelIds.begin ( );

    for ( ; itor != channelIds.end ( ); ++itor ) {
	double calValue = calReader->getCalValue ( itor->module ( ), 
						   itor->slot ( ), itor->pin ( ) );
	oStream << "\tChannel " << *itor << " :- " << calValue << endl;
    }

    oStream << endl << endl << "Timing Cal Data End " << endl ;
    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void getChannelBasedResistanceCalData ( std::string&      calFileData,
					FixtureCalReader* calReader )
{
    std::stringstream oStream;

    std::vector<ChannelID> channelIds;

    calReader->getAllResistanceChannels ( channelIds );

    oStream << endl << endl << "Resistence Cal Data Start :- " << endl ;

    std::vector<ChannelID>::const_iterator itor = channelIds.begin ( );

    for ( ; itor != channelIds.end ( ); ++itor ) {
	double calValue = calReader->getResistanceValue ( itor->module ( ), 
							  itor->slot ( ), itor->pin ( ) );
	oStream << "\tChannel " << *itor << " :- " << calValue << endl;
    }

    oStream << "Resistence Cal Data End " << endl ;

    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void getSignalBasedTimingCalData ( std::string&      calFileData,
				   FixtureCalReader* calReader )
{
    std::stringstream oStream;

    std::vector<std::string> signalNames;

    calReader->getAllCalSignalNames ( signalNames );

    oStream << endl << endl << "Timing Cal Data Start :- " << endl ;

    for ( int siteNumber = 0 ; siteNumber < 2; ++siteNumber ) {

	oStream << "Site " << siteNumber << endl;

	std::vector<std::string>::iterator itor = signalNames.begin ( );
	for ( ; itor != signalNames.end ( ); ++itor ) {

	    double calValue = calReader->getCalValue ( *itor, siteNumber );
	    oStream << "\tSignal " << *itor << " " << calValue << endl;
	}
    }

    oStream << endl << endl << "Timing Cal Data End " << endl ;
    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void getSignalBasedResistanceCalData ( std::string&      calFileData,
				       FixtureCalReader* calReader )
{
    std::stringstream oStream;

    std::vector<std::string> signalNames;

    calReader->getAllResistanceSignalNames ( signalNames );
    oStream << endl << endl << "Resistence Cal Data Start :- " << endl ;

    for ( int siteNumber = 0 ; siteNumber < 2; ++siteNumber ) {

	oStream << "Site " << siteNumber << endl;

	std::vector<std::string>::iterator itor = signalNames.begin ( );
	for ( ; itor != signalNames.end ( ); ++itor ) {

	    double calValue = calReader->getResistanceValue ( *itor, siteNumber );
	    oStream << "\tSignal " << *itor << " " << calValue << endl;
	}
    }

    oStream << "Resistence Cal Data End " << endl ;

    calFileData = calFileData + oStream.str ( );
}

/**************************************************************
 *
 *
 */
void getCalData ( std::string& calFileData,
		  FixtureCalReader* calReader )
{
    if ( calReader->getCalFileType ( ) == CSC::DMD::CalManager::eChannelBasedFixtureCal ) {
	getChannelBasedTimingCalData ( calFileData, calReader );
	getChannelBasedResistanceCalData ( calFileData, calReader );
    } else {
	getSignalBasedTimingCalData ( calFileData, calReader );
	getSignalBasedResistanceCalData ( calFileData, calReader );
    }
}

/**************************************************************
 *
 *
 */
void readOneCalFile ( std::string& calFileName, 
		      std::string& calFileData )
{
    FixtureCalReader* calReader = 
	FixtureCalReader::getFileReader ( calFileName );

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

    string serialNumber;
    calReader->getSerialNumber ( serialNumber );
    calFileData +=  "\nserial number ";
    calFileData += (serialNumber + "\n");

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

    const char* calFileNames [ ] = { "NoneExiStantFile.xml",
				     "FixtureCalBadHeader.xml",
				     "FixtureCalBadNumeric.xml",
				     "FixtureCalNoCalValue.xml",
				     "FixtureCal.xml",
				     "FixtureCalWithResistance.xml",
				     "MultiSiteFixtureCal.xml",
				     "ChannelBasedFixtureCal.xml",
				     "ChannelBasedFixtureCalMissingPin.xml"};

    for ( size_t i = 0 ; i < sizeof ( calFileNames ) / sizeof ( char*) ; ++i ) {
	std::string fullCalFileName = calFilePath + calFileNames [ i ];
	calFileData = calFileData + "\n---> File " + calFileNames [ i ] + "\n";
	readOneCalFile ( fullCalFileName, calFileData );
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

	cout << calFileData;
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
	displayAndSaveToGoldFile ( argv[ 1 ], calFileData );
    } 

    std::string goldCal;
    readGoldFile ( goldCal );

    if ( calFileData == goldCal ) testStatus = 0;
    else testStatus = 1;

    if ( argc > 1 && argv [ 1 ][ 0 ] == 'd' ) {
	cout << "Gold-->"   <<  goldCal.size ( ) << endl << goldCal << "<---AAA" << endl;
        cout << "Actual-->" << calFileData.size ( ) << calFileData << "<---BBB" << endl;
    }

    cout << ( testStatus == 0 ? "Pass ": "Fail " ) << endl;

    return testStatus;
}
