//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Sept 2005
//
//_____________________________________________________________________________
//

#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <sstream>

#include <iomanip>
#include <fstream>
#include "OutputImpl.h"
#include "CSCCalException.h"
#include "SignalBasedFixtureCalContainer.h"



//--------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
SignalBasedFixtureDataContainer::SignalBasedFixtureDataContainer ( )
{
}

/**************************************************************
 *
 *
 */
SignalBasedFixtureDataContainer::~SignalBasedFixtureDataContainer( )
{
    AllSignalsFixtureDataValueList::const_iterator itor = m_allSignalsCalValueList.begin ( );
    for ( ; itor != m_allSignalsCalValueList.end ( ); ++itor ) {
	delete itor->second;
    }

    m_allSignalsCalValueList.clear ( );


    itor = m_allSignalsResistanceValueList.begin ( );
    for ( ; itor != m_allSignalsResistanceValueList.end ( ); ++itor ) {
	delete itor->second;
    }

    m_allSignalsResistanceValueList.clear ( );

}

/**************************************************************
 *
 *
 */
bool 
SignalBasedFixtureDataContainer::hasSignal ( AllSignalsFixtureDataValueList& valueDataList,
					     const std::string& signalName )
{
    return valueDataList.find ( signalName ) != valueDataList.end ( ); 
}

/**************************************************************
 *
 *
 */
void
SignalBasedFixtureDataContainer::addOneAsignalData ( AllSignalsFixtureDataValueList&   valueDataList,
						     const std::string&               signalName,
						     const AsiagnalsPerSiteDataValues& aSigPerSiteData,
						     double                            dataScale )

{
    AsignalsFixtureDataContainer* aSigFixtureDataCtr = new AsignalsFixtureDataContainer ( signalName );

    AsiagnalsPerSiteDataValues::const_iterator itor = aSigPerSiteData.begin ( );
    for ( ; itor != aSigPerSiteData.end ( ); ++itor ) {
	aSigFixtureDataCtr->addDataValue( itor->first, itor->second, dataScale );
    }

    valueDataList[ signalName ] = aSigFixtureDataCtr;
}

/**************************************************************
 *
 *
 */
double 
SignalBasedFixtureDataContainer::dataValue ( AllSignalsFixtureDataValueList& valueDataList,
					     const std::string&             signalName, 
					     int                            site )
{
    double cal = 0;

    if ( valueDataList.find ( signalName ) != valueDataList.end ( ) ) {
	AsignalsFixtureDataContainer* sigFixCalCtr = valueDataList[ signalName ];
	cal = sigFixCalCtr->dataValue ( site );
    } else {
	displayMissingSignalWarning ( signalName );
    }

    return cal;
}

/**************************************************************
 *
 *
 */
void
SignalBasedFixtureDataContainer::displayMissingSignalWarning ( const std::string& signalName )
{
    if (  0 == m_numberOfWarningsDisplayed ) {
	CSCCalWarningFixtureCalSignalMissing e( "FixtureDataContainer::loadFixtureCal" );

	e.setFormattedMessage( e.getFormat(), "A" );

	CSCOutputImpl::getInstance()->output(csc::Warning_T, e.getMessage ( ).c_str ( ) );	  
    }

    static std::string name ( "    ");
    if ( (signalName.size ( ) + m_warningLineLength ) >= 79 ) {
	name = "\n    ";
	m_warningLineLength = 0;
    } 

    name = name + signalName + ' ' ;

    m_warningLineLength += name.size ( );

    CSCOutputImpl::getInstance()->output(csc::Warning_T, name.c_str ( ) );	  

    name.clear ( );

    m_numberOfWarningsDisplayed++;
}

/**************************************************************
 *
 *
 */
void 
SignalBasedFixtureDataContainer::getAllSignalNames ( AllSignalsFixtureDataValueList& valueDataList,
						     std::vector<std::string>& signalNames )
{
    AllSignalsFixtureDataValueList::const_iterator itor = valueDataList.begin ( );

    for ( ; itor != valueDataList.end ( ); ++itor ) {
	signalNames.push_back ( itor->first );
    }
}

/**************************************************************
 *
 *
 */
void 
SignalBasedFixtureDataContainer::displayData ( AllSignalsFixtureDataValueList& valueDataList,
					       std::ostream&                  oStream,
					       bool                           scaled,
					       double                         dataScale )
{
    AllSignalsFixtureDataValueList::const_iterator itor = valueDataList.begin ( );

    for ( ; itor != valueDataList.end ( ); ++itor ) {
	oStream << endl << "Signal " << itor->first << ":" << endl;
	itor->second->displayCal ( oStream, scaled ? dataScale : 1 );
    }
}

/**************************************************************
 *
 *
 */
AsignalsFixtureDataContainer::AsignalsFixtureDataContainer ( const std::string& sigName )
    : m_signalName ( sigName )
{
}

/**************************************************************
 *
 *
 */
void 
AsignalsFixtureDataContainer::addDataValue( int siteNumber, double _dataValue,
					    double valueBaseInFile )
{
    // change the cal value to seconds
    m_calValues[ siteNumber ] = _dataValue * valueBaseInFile;
}


	    
/**************************************************************
 *
 *
 */
double 
AsignalsFixtureDataContainer::dataValue ( int siteNumber )
{
    double cal = 0;

    if ( m_calValues.find ( siteNumber ) != m_calValues.end ( ) ) {
	cal = m_calValues[ siteNumber ];
    } else {
	// need to throw
    }

    return cal;
}
	    
/**************************************************************
 *
 *
 */
void 
AsignalsFixtureDataContainer::displayCal ( std::ostream& oStream,
					   double        calValueTimeScale )
{
    AsiagnalsPerSiteDataValues::const_iterator itor = m_calValues.begin ( );
    for ( ; itor != m_calValues.end ( ); ++itor ) {
	oStream << "\t site " << itor->first << " " 
		<< itor->second /  calValueTimeScale << endl;
    }
}
