#include <stdlib.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <sstream>
#include <iomanip>
#include <iterator>
#include <algorithm>
#include <functional>


#include <vector>
#include <string>
#include <map>

#include <iostream>                          //    cout, cin, cerr

#include "CSCFormatNumber.h"
#include "CSCDpsDiagSetGet.h"

using namespace csc;
using namespace CSC::DMD;
using namespace std;
using namespace dps16;
using namespace CSC;
using namespace CSC::Diag::Dps16;

const static int NumOfChannels = 30;
static int dpsGangMap [ NumOfChannels ][ 9 ]  = {
    /* 0 */     { 0, -1},
    /* 1 */      { 1, -1},
    /* 2 */      { 2, -1},
    /* 3 */      { 3, -1},
    /* 4 */      { 4, -1},
    /* 5 */      { 5, -1},
    /* 6 */      { 6, -1},
    /* 7 */      { 7, -1},
    /* 8 */      { 8, -1},
    /* 9 */      { 9, -1},
    /* 10 */     { 10, -1},
    /* 11 */     { 11, -1},
    /* 12 */     { 12, -1},
    /* 13 */     { 13, -1},
    /* 14 */     { 14, -1},
    /* 15 */     { 15, -1},
    /* 16 */     { 0,  1, -1},
    /* 17 */     { 2,  3, -1},
    /* 18 */     { 4,  5, -1},
    /* 19 */     { 6,  7, -1},
    /* 20 */     { 8,  9, -1},
    /* 21 */     { 10, 11, -1},
    /* 22 */     { 12, 13, -1},
    /* 23 */     { 14, 15, -1},
    /* 24 */     { 0,  1,  2,  3,  -1},
    /* 25 */     { 4,  5,  6,  7,  -1},
    /* 26 */     { 8,  9,  10, 11, -1},
    /* 27 */     { 12, 13, 14, 15, -1},
    /* 28 */     { 0,  1,  2,  3, 4,  5,  6,  7,  -1},
    /* 29 */     { 8,  9,  10, 11, 12, 13, 14, 15, -1},
};


/********************************************************************************
 *
 *
 */
CSCDpsDiagSetGet::CSCDpsDiagSetGet( const std::string &configuration,
				    int                slot,
				    CTaskBase         *dcInterface,
				    CSCDPS16CardImp   *dps16CardImp)
    : CSCDpsDiagBaseClass( dcInterface )
{
    setenv( "DPS_STATE_FROM_HDW", "1", 1 );

    m_currentSlot = slot;

    if ( 0 == dps16CardImp ) {
	dps16CardImp = new CSCDPS16CardImp(m_MsgIF->getInstInfoObj(m_currentSlot), m_currentSlot , "");
    }

    m_DPS16CardImp = dps16CardImp;


    // this is to support bringup tool
    // it should be taken out when bring up tool has a way to set
    // and display the group table, and site map;
    UINT32 dpsConfiguration;
    getConfiguration( dpsConfiguration );
    if ( 0 == dpsConfiguration ) {
	resetInstrument ( );
    }

    m_savedSiteMask = 0xFFFFFFFF;
}

/********************************************************************************
 *
 *
 */
CSCDpsDiagSetGet::~CSCDpsDiagSetGet()
{

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::resetInstrument ( )
{
    m_DPS16CardImp->init ( );
    loadSysInitResource ( );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::loadSysInitResource( )
{
    m_DPS16CardImp->loadSysInitResource ( );

    csc::UINT32 qualifiedSites[ dps16::QUALIFIED_SITES_MASK_TABLE_SIZE ];
    memset ( qualifiedSites, 0, sizeof ( qualifiedSites ) );
    qualifiedSites[ loadIntSiteNumber / 32 ] |= 1 << ( loadIntSiteNumber % 32 );

    m_DPS16CardImp->setQualifySite( QUALIFIED_SITES_MASK_TABLE_SIZE, qualifiedSites );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::createSiteMask ( const std::vector<int>& dpsToLookAt,
				   unsigned int&           siteMask )
{
    siteMask = 0;

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );

    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	if ( dps16::allChnlsVirtualChannel == *dpsItor ) siteMask = 0x3FFFFFFF;
	else siteMask |= ( 1 << *dpsItor );
    }
}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getSiteMask ( unsigned int& siteMask )
{
    csc::UINT32 adrs = 0xA0;

    csc::UINT32 data;
    m_DPS16CardImp->readReg( adrs, data, -1 );

    siteMask = data & 0x3FFFFFFF;
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::setSiteMask ( unsigned int siteMask )
{
    csc::UINT32 adrs = 0xA0;

    m_DPS16CardImp->writeReg( adrs, siteMask, -1 );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::setSiteMask ( const std::vector<int>& dpsToLookAt )
{
    unsigned int siteMask;

    createSiteMask ( dpsToLookAt, siteMask );

    getSiteMask ( m_savedSiteMask );

    m_savedSiteMask &= 0x3FFFFFFF;

    setSiteMask( siteMask );

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::restoreSiteMask ( const std::vector<int>& dpsToLookAt )
{
    if ( 0xFFFFFFFF != m_savedSiteMask ) {
	setSiteMask( m_savedSiteMask );
	m_savedSiteMask = 0xFFFFFFFF ;
    }
}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpssTolookAt (  std::vector<int>& dpsToLookAt,
				     bool              expandGangedDps )
{
    UINT32 configuration;
    getConfiguration( configuration );

    for ( int dps = 0; dps < 30; ++dps ) {
	if ( configuration & ( 1 << dps ) ) {
	    if ( false == expandGangedDps ) dpsToLookAt.push_back ( dps );
	    for ( int i = 0 ; expandGangedDps && dpsGangMap[dps][ i ] != -1; ++i ) {
		dpsToLookAt.push_back ( dpsGangMap[dps][ i ] );
	    }
	}
    }

    std::sort ( dpsToLookAt.begin ( ), dpsToLookAt.end ( ) );
    dpsToLookAt.erase ( std::unique ( dpsToLookAt.begin ( ), dpsToLookAt.end ( ) ),
			dpsToLookAt.end ( ) );

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getConfiguration( UINT32& configuration )
{
    m_DPS16CardImp->getConfiguration( configuration );
}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsMeasureParams ( const std::vector<int>&  dpsToLookAt,
					 std::vector<double>&    dpsFilter,
					 std::vector<double>&    delay,
					 std::vector<double>&    sampleInterval,
					 std::vector<int>&       location,
					 std::vector<int>&       numberOfSample )
{
    setSiteMask (  dpsToLookAt );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {

	UINT32 hexValue;
	m_DPS16CardImp->getMeasFilter( *dpsItor, hexValue);

	double filter;
	switch (hexValue) {
	case NoFilterHex:
	    filter = NoFilterTime;
	    break;
	case FastFilterHex:
	    filter = dps16::FastFilterTime;
	    break;
	case MedFilterHex:
	    filter = dps16::MedFilterTime;
	    break;
	case SlowFilterHex:
	    filter = dps16::SlowFilterTime;
	    break;
	}

	dpsFilter.push_back ( filter );

	UINT32 loc = 0;
	UINT32 getNS;
	double getDelay;
	double getSI;
	UINT32 delayHex;
	UINT32 sampleRateHex;

	m_DPS16CardImp->getMeasParam(  loc, delayHex, sampleRateHex, getNS);

	getDelay = (static_cast<double>(delayHex * intADCDelayRes)) / intADCDelay;

	getSI = (static_cast<double> (sampleRateHex * intADCSampleIntervalRes)) / intADCSampleInterval;

	location.push_back ( loc );
	delay.push_back ( getDelay );
	sampleInterval.push_back ( getSI );
	numberOfSample.push_back ( getNS );
    }

    restoreSiteMask ( dpsToLookAt );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::dumpDpsMeasureParams ( const std::vector<int>& dpsToLookAt,
					 std::ostream&           oStream    )
{
    std::vector<double> dpsFilter;
    std::vector<double> delay;
    std::vector<double> sampleInterval;
    std::vector<int>    location;
    std::vector<int>    numberOfSample;

    getDpsMeasureParams ( dpsToLookAt, dpsFilter, delay,
			  sampleInterval, location, numberOfSample );

    oStream << endl
	 << " Measure Parameters :-" << endl
	 << setw ( 11 ) << "Measure Loc"
	 << setw ( 10 ) << "Filter"
	 << setw ( 10 ) << "Delay"
	 << setw ( 15 ) << "Sample Intrvl"
	 << setw ( 15 ) << "Num Of Samples"
	 << endl;

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	oStream << setw ( 11 ) << location[ *dpsItor ]
	     << setw ( 10 ) << dpsFilter [ *dpsItor ]
	     << setw ( 10 ) << delay[ *dpsItor ]
	     << setw ( 15 ) << sampleInterval[ *dpsItor ]
	     << setw ( 15 ) << numberOfSample[ *dpsItor ]
	     << endl ;
    }

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsVoltage ( const std::vector<int>& dpsToLookAt,
				   std::vector<double>&   dpsVoltages )
{
    setSiteMask (  dpsToLookAt );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	double vForce;
	m_DPS16CardImp->getVForce( *dpsItor, vForce);
	dpsVoltages.push_back ( vForce );
    }

    restoreSiteMask ( dpsToLookAt );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsVoltage ( const std::vector<int>&   dpsToLookAt,
				  std::vector<std::string>& strDpsVoltages )
{
    std::vector<double> dpsVoltages;
    getDpsVoltage ( dpsToLookAt, dpsVoltages );

    std::vector<double>::iterator dpsItor = dpsVoltages.begin ( );
    for ( ; dpsItor != dpsVoltages.end ( ); ++dpsItor ) {
	std::string strVoltage( "V" );
	CSCFormatNumber::valToString ( *dpsItor , strVoltage );
	strDpsVoltages.push_back ( strVoltage );
    }

}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::setVForce ( const std::vector<int>& dpsToSet,
			      double                 dpsVoltage )
{
    setSiteMask (  dpsToSet );

    std::vector<int>::const_iterator dpsItor = dpsToSet.begin ( );
    for ( ; dpsItor != dpsToSet.end ( ); ++dpsItor ) {
	csc::SignalID sigID = m_DPS16CardImp->internalSigIdFor ( *dpsItor );
	m_DPS16CardImp->setVForce ( sigID, dpsVoltage );
    }

    restoreSiteMask ( dpsToSet );

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsClamps( const std::vector<int>& dpsToLookAt,
				std::vector<double>&     dpsClamps)
{
    setSiteMask (  dpsToLookAt );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	double iClamp;
	m_DPS16CardImp->getIClamp(*dpsItor, iClamp);
	dpsClamps.push_back ( iClamp );
    }

    restoreSiteMask ( dpsToLookAt );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsClamps( const std::vector<int>&   dpsToLookAt,
				std::vector<std::string>& strDpsClamps)
{
    std::vector<double> iClamps;
    getDpsClamps( dpsToLookAt, iClamps );

    std::vector<double>::iterator iClampItor = iClamps.begin ( );
    for ( ; iClampItor != iClamps.end ( ); ++iClampItor ) {
	std::string strCurrent( "A" );
	CSCFormatNumber::valToString ( *iClampItor , strCurrent );
	strDpsClamps.push_back ( strCurrent );
    }

}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::setIClamp ( const std::vector<int>& dpsToSet,
			      double                  iLimit )
{
    setSiteMask (  dpsToSet );

    std::vector<int>::const_iterator dpsItor = dpsToSet.begin ( );
    for ( ; dpsItor != dpsToSet.end ( ); ++dpsItor ) {
	csc::SignalID sigID = m_DPS16CardImp->internalSigIdFor ( *dpsItor );
	m_DPS16CardImp->setIClamp ( sigID, iLimit );
    }

    restoreSiteMask ( dpsToSet );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getIrange( const std::vector<int>& dpsToLookAt,
			     std::vector<double>&   dpsIranges )
{
    setSiteMask (  static_cast<unsigned int>(0x3FFFFFFFFULL) );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	double  iRange = 0.0;
	m_DPS16CardImp->getIRange( *dpsItor, iRange);
	dpsIranges.push_back ( iRange );
    }

    restoreSiteMask ( dpsToLookAt );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getIrange( const std::vector<int>&    dpsToLookAt,
			      std::vector<std::string>& strDpsIranges )
{

    std::vector<double>     dpsIranges;
    getIrange( dpsToLookAt, dpsIranges );

    std::vector<double>::iterator iRangeItor = dpsIranges.begin ( );
    for ( ; iRangeItor != dpsIranges.end ( ); ++iRangeItor ) {
	std::string strIrange( "A" );
	CSCFormatNumber::valToString ( *iRangeItor , strIrange );
	strDpsIranges.push_back ( strIrange );
    }

}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::setIRange ( const std::vector<int>& dpsToSet,
			      dps16::IRangeHexCode    iRangeCode )
{
    setSiteMask (  dpsToSet );

    std::vector<int>::const_iterator dpsItor = dpsToSet.begin ( );
    for ( ; dpsItor != dpsToSet.end ( ); ++dpsItor ) {
	csc::SignalID sigID = m_DPS16CardImp->internalSigIdFor ( *dpsItor );
	m_DPS16CardImp->setIRange ( sigID, iRangeCode );
    }

    restoreSiteMask ( dpsToSet );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getMeasureSource( const std::vector<int>&  dpsToLookAt,
				    std::vector<std::string>& msrSrc)
{
    setSiteMask (  dpsToLookAt );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {

	UINT32 msrSrcHex;
	m_DPS16CardImp->getMeasSource(*dpsItor, msrSrcHex);

	dps16::MeasSource hdwMeasSrc;
	hdwMeasSrc = static_cast<dps16::MeasSource>( msrSrcHex );

	switch ( hdwMeasSrc ) {
	case 0x0: msrSrc.push_back( "8V Range"); break;
	case 0x1: msrSrc.push_back( "4V Range"); break;
	case 0x2: msrSrc.push_back( "Current "); break;
	case 0x3: msrSrc.push_back( "VRef 4V "); break;
	case 0x4: msrSrc.push_back( "VRef 8V "); break;
	case 0x5: msrSrc.push_back( "VMeas Cal Resistor  4V"); break;
	case V_MEAS_RCAL_8V: msrSrc.push_back ( "Cal Resistor 8V" ); break;
	default:  msrSrc.push_back( "Unknown "); break;
	}
    }

    restoreSiteMask ( dpsToLookAt );
}


/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::getDpsOutputConnectedStatus ( const std::vector<int>&  dpsToLookAt,
						std::vector<bool>&       outputConnected )
{
    setSiteMask (  dpsToLookAt );

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {

	csc::SignalID sigID = m_DPS16CardImp->internalSigIdFor ( *dpsItor );

	CSCConnectStatus cStat = m_DPS16CardImp->getOutPutConnectStatus( sigID );

	outputConnected.push_back ( cStat == CONNECT ? true : false );
    }

    restoreSiteMask ( dpsToLookAt );
}

/********************************************************************************
 *
 *
 */
void
CSCDpsDiagSetGet::dumpDpsState( std::ostream& oStream )
{
    oStream << endl <<"Dump DPS State"<< endl;
    oStream << "\t -----------------------------------------------------------------" << endl;
    oStream << "\t Slot " << m_currentSlot << endl;

    UINT32 config;
    getConfiguration( config );
    oStream << " \t Config = " << hex << config << dec << endl;

    unsigned int siteReg;
    getSiteMask ( siteReg );
    oStream << " \t Site = " << hex << siteReg << dec << endl;
    oStream << endl;

    std::vector<std::string> dpsVoltage;
    std::vector<std::string> dpsClamps;
    std::vector<std::string> dpsIrange;
    std::vector<std::string> dpsMsrSrc;
    std::vector<bool>        outputConnected;

    std::vector<int> dpsToLookAt;
    bool expandGangedDps = true;
    getDpssTolookAt ( dpsToLookAt, expandGangedDps );

    getDpsVoltage ( dpsToLookAt, dpsVoltage );
    getDpsClamps( dpsToLookAt, dpsClamps );
    getMeasureSource ( dpsToLookAt, dpsMsrSrc );
    getIrange( dpsToLookAt, dpsIrange );
    getDpsOutputConnectedStatus ( dpsToLookAt, outputConnected );

    oStream << endl
	 << setw ( 10 ) << "Voltage"
	 << setw ( 12 ) << "IClamp"
	 << setw ( 12 ) << "Irange"
	 << setw ( 10 ) << "MeasSrc"
	 << setw ( 15 ) << "Dps Connected"
	 << endl;

    std::vector<int>::const_iterator dpsItor = dpsToLookAt.begin ( );
    for ( ; dpsItor != dpsToLookAt.end ( ); ++dpsItor ) {
	oStream << setw ( 10 ) << dpsVoltage[ *dpsItor ]
	     << setw ( 12 ) << dpsClamps[ *dpsItor ]
	     << setw ( 12 ) << dpsIrange[ *dpsItor ]
	     << setw ( 10 ) << dpsMsrSrc[ *dpsItor ]
		<< setw ( 12 ) << ( outputConnected[ *dpsItor ] ? "True" : "false" )
		<< endl;
    }

    dumpDpsMeasureParams ( dpsToLookAt, oStream );
}

/********************************************************************************
 *
 *
 */
CSC::Diag::teDiagResult CSCDpsDiagSetGet::runTest( )
{
    while ( 1 ) {
	dumpDpsState ( );
	cout << "Enter a command .. " ;
	cout.flush ( );
	char c;
	cin >> c ;
    }

    return keCalDiagPass;
}
