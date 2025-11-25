#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <string>

#include <unistd.h>
#include <string.h>

#include "CException.h"
#include "InterSlotCalReader.h"

using namespace std;

using namespace CSC::DMD::CalManager;

static const std::string goldFileName( "/tools/unitTestSupportFiles/UT_InterSlotCal.gold" );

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
void getAmodulesCalData ( std::string&        calFileData,
			  InterSlotCalReader* calReader,
			  int                 moduleNumber )
{
    std::vector<int> slotNumbers;

    calReader->getAllSlotNumbers ( moduleNumber, slotNumbers );

    std::stringstream oStream;

    std::vector<int>::iterator itor = slotNumbers.begin ( );
    for ( ; itor != slotNumbers.end ( ); ++itor ) {

	double calValue = calReader->getCalValue ( moduleNumber, *itor );
	oStream << setw(10) << "Module" << setw(3) << moduleNumber
		<< setw(5)  << "Slot"   << setw(3)   << *itor
		<< setw(15) << calValue << endl;
    }

    calFileData = calFileData + oStream.str ( );

}

/**************************************************************
 *
 *
 */
void getCalData ( std::string&          calFileData,
		  InterSlotCalReader* calReader )
{
    std::vector<int> moduleNumbers;

    calReader->getAllModuleNumbers ( moduleNumbers );

    std::vector<int>::iterator itor = moduleNumbers.begin ( );
    for ( ; itor != moduleNumbers.end ( ); ++itor ) {
	getAmodulesCalData ( calFileData, calReader, *itor);
    }
}

/**************************************************************
 *
 *
 */
void readOneCalFile ( std::string& calFileName, 
		      std::string& calFileData )
{
    InterSlotCalReader* calReader = 
	InterSlotCalReader::getFileReader ( );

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

    const char* calFileNames [ ] = { "NoneExistantFile.xml",
				     "InterSlotCal.xml",
				     };

    for ( size_t i = 0 ; i < sizeof ( calFileNames ) / sizeof ( char*) ; ++i ) {
	std::string fullCalFileName = calFilePath + calFileNames [ i ];
	setenv ( "DMD_DPIN96_SLOT_CAL_FILE", fullCalFileName.c_str(), 1 );
	calFileData = calFileData + "\n---> File " + calFileNames [ i ] + "\n";
	readOneCalFile ( fullCalFileName, calFileData );
    }

}

/**************************************************************
 *
 *
 */
void displayAndSaveToGoldFile ( std::string calFileData )
{
    char* baseDmdDir = getenv ( "DMD" );
    std::string goldFileFullName = baseDmdDir + goldFileName;

    if ( access ( goldFileFullName.c_str ( ) , W_OK ) != 0 ) {
	std::string cmd = "cleartool co -nc " + goldFileFullName;
	system ( cmd.c_str ( ) );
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
    if ( 0 == getenv ("DMD") ) {
	exit ( 0 );
    }

    int testStatus = 0;

    std::string calFileData;
    readCalFile ( calFileData );

    if ( argc > 1 && strcmp ( argv[ 1 ] , "ug" ) == 0 ) { 
	displayAndSaveToGoldFile ( calFileData );
    } 

    std::string goldCal;
    readGoldFile ( goldCal );

    if ( calFileData == goldCal ) testStatus = 0;
    else testStatus = 1;

    if ( argc > 1 && argv [ 1 ][ 0 ] == 'd' ) {
	cout << endl;
	cout << "Gold-->"   <<  goldCal.size ( )    <<  goldCal << "<---AAA" << endl;
	cout << endl;
        cout << "Actual-->" << calFileData.size ( ) << calFileData << "<---BBB" << endl;
	cout << endl;
    }

    cout << ( testStatus == 0 ? "Pass ": "Fail " ) << endl;

    return testStatus;
}




