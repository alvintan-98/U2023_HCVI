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

#include <unistd.h>
#include <sstream>
#include <iomanip>

#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iterator>

#include <ctype.h>

#include "xercesc/dom/DOM.hpp"
#include "xercesc/dom/DOMImplementation.hpp"
#include "xercesc/dom/DOMImplementationLS.hpp"
#include "xercesc/parsers/XercesDOMParser.hpp"
#include "xercesc/framework/MemBufInputSource.hpp"
#include "xercesc/framework/LocalFileFormatTarget.hpp"
#include "xercesc/framework/MemBufFormatTarget.hpp"

#include "CmdDataModel/XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

#include "CSCCalException.h"

#include <xercesc/util/XercesDefs.hpp>

#include "FixtureCalFileReaderImp.h"
#include "system/include/services/CalManager/CalUtility.h"
#include "SignalBasedFixtureCalContainer.h"

#include <iostream>
#include "ChannelBasedFixtureCalContainer.h"
#include "OutputImpl.h"
#include "testerbus/manager/TesterBusIf.h"

namespace {
  unsigned int INVALID_SLOT(9999);
}

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
FixtureCalFileReaderImp::FixtureCalFileReaderImp ( const std::string& calFileNameArg )
    : m_calFileName ( calFileNameArg ),
      m_domDoc ( 0 ),
      m_fixtureFileType ( eUnKnownFixtureCalType ),
      m_revLevel ( -1 ),
      m_fixtureDataContainer ( 0 ),
      m_errReporter ( 0 )
{
    m_errReporter = new DOMTreeErrorReporter();
}

/**************************************************************
 *
 *
 */
FixtureCalFileReaderImp::~FixtureCalFileReaderImp ( )
{
    delete m_fixtureDataContainer;

    delete m_errReporter;
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractOneSiteDataValue ( DOMElement*  oneSiteCalElement,
						   double&      calValue )
{
    if ( 0 == oneSiteCalElement ) return;

    calValue = -100;

    DOMNodeList*  oneSiteElements = oneSiteCalElement->getChildNodes ( );

    XMLSize_t numOfChildren = oneSiteElements->getLength ( );

    for ( XMLSize_t index = 0 ; index < numOfChildren; ++index ) {
	
	DOMNode* node =  oneSiteElements->item ( index );
	
	if ( DOMNode::TEXT_NODE != node->getNodeType ( ) ) continue;
	
	std::string strCalValue;

	m_xmlReader.getTextNodeValue ( static_cast<DOMText*>(node), strCalValue );

	if ( strCalValue.size ( ) == 0 ) continue;

	if ( isNumericString ( strCalValue ) == false ) {
	    throwNoneNumericValue ( strCalValue );
	}

	std::stringstream strStrem ( strCalValue );

	strStrem >> calValue;
    }

    if ( -100 == calValue ) {
	throwNoCalValue ( );
    }
}


/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractOneSignalMultiSiteData ( DOMElement*                 oneSignalCalElement,
							 AsiagnalsPerSiteDataValues& aSigPerSiteValue) 
{
    if ( 0 == oneSignalCalElement ) return;

    DOMNodeList*  siteElements = oneSignalCalElement->getElementsByTagName ( X("Site") );

    XMLSize_t numOfSiteElements = siteElements->getLength ( );

    for ( XMLSize_t index = 0 ; index < numOfSiteElements; ++index ) {

	DOMElement* siteElement = static_cast<DOMElement*>( siteElements->item ( index ) );

	m_xmlReader.getOneNodesAttributesIntValue ( siteElement, "number", m_currentSite );

	double dataValue;
	extractOneSiteDataValue ( siteElement, dataValue );

	aSigPerSiteValue[ m_currentSite ] = dataValue;
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractOneSignalNoSiteData ( DOMElement*                 oneSignalCalElement,
						      AsiagnalsPerSiteDataValues& aSigPerSiteValue ) 
{
    if ( 0 == oneSignalCalElement ) return;

    double calValue;

    m_currentSite = 0;

    extractOneSiteDataValue ( oneSignalCalElement, calValue );

    aSigPerSiteValue[ m_currentSite ] = calValue;
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractOneSignalData ( DOMElement*                 oneSignalCalElement,
						AsiagnalsPerSiteDataValues& aSigPerSiteValue ) 
{

    if ( 0 == oneSignalCalElement ) return;

    DOMNodeList*  siteElements = oneSignalCalElement->getElementsByTagName ( X("Site") );

    XMLSize_t numOfSiteElements = siteElements->getLength ( );
    
    if ( numOfSiteElements >= 1 ) {
	extractOneSignalMultiSiteData ( oneSignalCalElement, aSigPerSiteValue );
    } else {
	extractOneSignalNoSiteData ( oneSignalCalElement, aSigPerSiteValue );
    }

}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractChannelBasedData (  DOMElement*   oneChannelDataElement,
						    unsigned int& slot,
						    unsigned int& pin,
						    double&       dataValue)
{
    int attribValue = -1;
    m_xmlReader.getOneNodesAttributesIntValue ( oneChannelDataElement, "module", attribValue ) ;
    int module(attribValue);

    attribValue = -1;
    m_xmlReader.getOneNodesAttributesIntValue ( oneChannelDataElement, "slot", attribValue ) ;
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    if (module >= translator.getMaxPhysicalCages() || attribValue >= translator.getMaxPhysicalSlotsPerCage())
      slot = INVALID_SLOT;
    else
      slot = translator.physicalCageSlot2systemSlot(module, attribValue);

    attribValue = -1;
    m_xmlReader.getOneNodesAttributesIntValue ( oneChannelDataElement, "pin", attribValue ) ;
    pin = static_cast<unsigned int>(attribValue);

    extractOneSiteDataValue ( oneChannelDataElement, dataValue );
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractChannelBasedFixtureCal ( DOMElement* channelCalElements )
{
    DOMNodeList* channelElements = channelCalElements->getElementsByTagName ( X("Channel") );

    XMLSize_t numOfChannels = channelElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfChannels; ++index ) {

	DOMElement* oneChannelCalElement = static_cast<DOMElement*>(channelElements->item ( index ));

	unsigned int slot, pin;

	double calValue;

	extractChannelBasedData(oneChannelCalElement, slot, pin, calValue);

	if (slot == INVALID_SLOT || pin >= 96) {
	    throwIlligalChannelNumber(slot, pin);
	}

 	if (m_fixtureDataContainer->calDataHasChannel(slot, pin)) {
 	    throwMultipleCalValueDefinition(slot, pin);
 	} else {
 	    m_fixtureDataContainer->addOneChannelCal(slot, pin, calValue);
 	}
    }
}


/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractSignalBasedFixtureCal ( DOMElement* signalsCalElements )
{
    DOMNodeList* signalElements = signalsCalElements->getElementsByTagName ( X("Signal") );

    XMLSize_t numOfSignals = signalElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfSignals; ++index ) {

	DOMElement* oneSiganlCalElement = static_cast<DOMElement*>(signalElements->item ( index ));

	m_xmlReader.getOneNodesAttributesTextValue ( oneSiganlCalElement, "name", 
						     m_currentSignalName ) ;

	AsiagnalsPerSiteDataValues aSigPerSiteValue;

	extractOneSignalData ( oneSiganlCalElement, aSigPerSiteValue );

	if ( m_fixtureDataContainer->calDataHasSignal ( m_currentSignalName ) ) {
	    throwMultipleCalValueDefinition ( );
	} else {
	    m_fixtureDataContainer->addOneAsignalCal ( m_currentSignalName, aSigPerSiteValue );
	}
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractChannelBasedResistanceCal ( DOMElement* channelCalElements )
{
    DOMNodeList* channelElements = channelCalElements->getElementsByTagName ( X("Channel") );

    XMLSize_t numOfChannels = channelElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfChannels; ++index ) {

	DOMElement* oneChannelCalElement = static_cast<DOMElement*>(channelElements->item ( index ));

	unsigned int slot, pin;

	double resValue;

	extractChannelBasedData(oneChannelCalElement, slot, pin, resValue);

	if (slot == INVALID_SLOT || pin >= 96) {
	    throwIlligalChannelNumber(slot, pin);
	}

 	if (m_fixtureDataContainer->calDataHasChannel(slot, pin)) {
 	    throwMultipleCalValueDefinition(slot, pin);
 	} else {
 	    m_fixtureDataContainer->addOneChannelResistance(slot, pin, resValue);
 	}
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractSignalBasedResistanceCal ( DOMElement* signalsCalElements )
{
    DOMNodeList* signalElements = signalsCalElements->getElementsByTagName ( X("Signal") );

    XMLSize_t numOfSignals = signalElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfSignals; ++index ) {

	DOMElement* oneSiganlCalElement = static_cast<DOMElement*>(signalElements->item ( index ));

	m_xmlReader.getOneNodesAttributesTextValue ( oneSiganlCalElement, "name", 
						     m_currentSignalName ) ;

	AsiagnalsPerSiteDataValues aSigPerSiteValue;

	extractOneSignalData ( oneSiganlCalElement, aSigPerSiteValue );

	if ( m_fixtureDataContainer->resistanceDataHasSignal ( m_currentSignalName ) ) {
	    throwMultipleCalValueDefinition ( );
	} else {
	    m_fixtureDataContainer->addOneAsignalResistance ( m_currentSignalName, aSigPerSiteValue );
	}
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::getSerialNumber ( string& serialNumber )
{
    serialNumber = m_serialNumber;
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::extractSerialNumber ( DOMElement*   rootElement)
{
    m_xmlReader.getOneNodesAttributesTextValue ( rootElement, "serialNumber", m_serialNumber ) ;
}

/**************************************************************
 *
 *
 */
double 
FixtureCalFileReaderImp::extractRev ( DOMElement* rootElement,
				      double      defaultRev)
{
    m_revLevel = defaultRev;

    DOMNodeList* revElement   = rootElement->getElementsByTagName ( X("LoadBoardCal") );

    if ( revElement != 0 && revElement->getLength ( ) >= 1 ) {

	std::string strRev;
	m_xmlReader.getOneNodesAttributesTextValue ( revElement->item( 0 ), "Rev",
						       strRev ) ;

	stringToNumericValue ( strRev , m_revLevel );
    }

    return m_revLevel;
}

/**************************************************************
 *
 *
 */
double 
FixtureCalFileReaderImp::extractTimeScale ( DOMElement* rootElement,
					    double      defaultTimeScale)
{
    double timeScale = defaultTimeScale;

    DOMNodeList* timeScaleElement   = rootElement->getElementsByTagName ( X("Time") );

    if ( timeScaleElement != 0 && timeScaleElement->getLength ( ) >= 1 ) {

	std::string strTimeScale;
	m_xmlReader.getOneNodesAttributesTextValue ( timeScaleElement->item( 0 ), "scale",
					 strTimeScale ) ;

	timeScaleToDouble ( strTimeScale, timeScale );
    }

    return timeScale;
}

/**************************************************************
 *
 *
 */
double 
FixtureCalFileReaderImp::extractResistanceScale ( DOMElement* rootElement,
						  double      defaultResScale)
{
    double resistanceScale = defaultResScale;

    DOMNodeList* resistanceScaleElement   = rootElement->getElementsByTagName ( X("Resistance") );

    if ( resistanceScaleElement->getLength ( ) >= 1 ) {

	std::string strResistanceScale;
	m_xmlReader.getOneNodesAttributesTextValue ( resistanceScaleElement->item( 0 ), "scale",
						     strResistanceScale ) ;

	resistanceScaleToDouble ( strResistanceScale, resistanceScale );
    }

    return resistanceScale;
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::validateFileType ( DOMElement* rootElement,
					    const char*& tagName )
{
    const static char* fixtureTag   = "FixtureCal";
    const static char* loadBoardTag = "LoadBoardCal";

    string fileType;
    m_xmlReader.getElementTagName ( rootElement, fileType );

    if ("DiamondFixtureCal" == fileType ) {
	tagName = fixtureTag;
    } else if ( "DiamondLoadBoardCal" == fileType ) {
	tagName = loadBoardTag;
    } else {
	throwNotValidFileType ( m_calFileName );
    }

    m_xmlReader.getElementTagName ( rootElement, fileType );
}

/**************************************************************
 *
 *
 */
eFixtureFileType 
FixtureCalFileReaderImp::getCalFileType (  )
{
    if ( eUnKnownFixtureCalType == m_fixtureFileType  ) {

	parseCalFile ( );


	DOMNodeList* calElements = m_domDoc->getElementsByTagName ( X("Channel") );

	int numberOfChannelElements = calElements->getLength ( );

	m_fixtureFileType = (( numberOfChannelElements != 0 ) ? eChannelBasedFixtureCal :
			     eSignalBasedFixtureCal );
    }

    return m_fixtureFileType;
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::parseCalFile ( )
{
    if ( 0 != m_domDoc ) return ;

    if ( access ( m_calFileName.c_str( ) , R_OK ) != 0 ) {
        warningFileNotAccessable ( m_calFileName );
    }

    m_domDoc = m_xmlReader.parseXmlFile ( m_calFileName, m_errReporter );

}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::readSignalBasedCalFile ( const char* tagName )
{

    DOMNodeList* fixtureCalElements = m_domDoc->getElementsByTagName ( X(tagName) );
    
    if ( 0 != fixtureCalElements && fixtureCalElements->getLength ( ) >= 1 ) {
	DOMElement* signalsCalElements = static_cast<DOMElement*>( fixtureCalElements->item( 0 ) );
	extractSignalBasedFixtureCal ( signalsCalElements ) ;
    }

    DOMNodeList* ldbPathResistanceElements = m_domDoc->getElementsByTagName ( X("LoadBoardPathResistance") );
    if ( 0 != ldbPathResistanceElements && ldbPathResistanceElements->getLength ( ) >= 1 ) {
	DOMElement* resistanceElements = static_cast<DOMElement*>( ldbPathResistanceElements->item( 0 ) );
	extractSignalBasedResistanceCal ( resistanceElements ) ;
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::readChannelBasedCalFile ( const char* tagName )
{

    DOMNodeList* fixtureCalElements = m_domDoc->getElementsByTagName ( X(tagName) );
    
    if ( 0 != fixtureCalElements && fixtureCalElements->getLength ( ) >= 1 ) {
	DOMElement* channelCalElements = static_cast<DOMElement*>( fixtureCalElements->item( 0 ) );
	extractChannelBasedFixtureCal ( channelCalElements ) ;
    }

    DOMNodeList* ldbPathResistanceElements = m_domDoc->getElementsByTagName ( X("LoadBoardPathResistance") );
    if ( 0 != ldbPathResistanceElements && ldbPathResistanceElements->getLength ( ) >= 1 ) {
	DOMElement* resistanceElements = static_cast<DOMElement*>( ldbPathResistanceElements->item( 0 ) );
	extractChannelBasedResistanceCal ( resistanceElements ) ;
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::createCalContainer ( )
{
    if (getCalFileType()==eUnKnownFixtureCalType) return;
    if ( getCalFileType (  ) == eChannelBasedFixtureCal ) {
	m_fixtureDataContainer = new ChannelBasedFixtureDataContainer ( );
    } else {
	m_fixtureDataContainer = new SignalBasedFixtureDataContainer ( );
    }
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::readCalFile ( )
{
    parseCalFile();

    DOMElement *rootElement = m_domDoc->getDocumentElement();

    const char* tagName;
    validateFileType ( rootElement, tagName );

    createCalContainer ( );

    assert ( m_fixtureDataContainer );

    extractSerialNumber ( rootElement ); 

    m_fixtureDataContainer->setRev ( extractRev ( rootElement, 0.01 ) ); 

    double timeScale = extractTimeScale ( rootElement, 1e-9 );
    m_fixtureDataContainer->setCalValueTimeScale ( timeScale );

    double resistanceScale = extractResistanceScale ( rootElement, 1e-3 );
    m_fixtureDataContainer->setResistanceValueScale ( resistanceScale );


    if ( getCalFileType (  ) == eChannelBasedFixtureCal ) {
	readChannelBasedCalFile ( tagName );
    } else {
	readSignalBasedCalFile ( tagName );
    }

}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::warningFileNotAccessable ( const std::string& calFileName )
{
    std::string errmsg=" FixtureCalFileReaderImp::readCalFile:- Cal File ";
    errmsg+=calFileName;
    errmsg+=" is not accessible ";
    CSCCalWarningCalFileNotAccessible e( errmsg.c_str());
    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::throwNotValidFileType ( const std::string& calFileName )
{
    CSCCalErrorInvalidFileFormat e( "FixtureCalFileReaderImp::readCalFile"
				    " :-  Invalid file type.");

    e.setFormattedMessage( e.getFormat(), calFileName.c_str ( ), "Fixture " );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void FixtureCalFileReaderImp::throwIlligalChannelNumber(unsigned int slot, unsigned int pin)
{
    CSCCalErrorIlligalChannelNumber e( "FixtureCalFileReaderImp::extractFixtureCal"
				       " :- multiple cal value elements foa a channel ");

    e.setFormattedMessage(e.getFormat(), m_calFileName.c_str ( ), slot, pin);

    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void FixtureCalFileReaderImp::throwMultipleCalValueDefinition(unsigned int slot, unsigned int pin)
{
    CSCCalErrorChannelBasedMultipleCalValueDefinition e( "FixtureCalFileReaderImp::extractFixtureCal"
							 " :- multiple cal value elements for a channel ");

    e.setFormattedMessage(e.getFormat(), m_calFileName.c_str ( ), slot, pin);

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::throwMultipleCalValueDefinition ( )
{
    CSCCalErrorMultipleCalValueDefinition e( "FixtureCalFileReaderImp::extractFixtureCal"
					     " :- multiple signal cal value.elements ");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), m_currentSignalName.c_str ( ) );

    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::throwNoneNumericValue ( const std::string& strCalValue )
{
    CSCCalErrorNoneNumericValue e( "FixtureCalFileReaderImp::extractOneSiteDataValue"
				   " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), m_currentSignalName.c_str ( ),
			   m_currentSite, strCalValue.c_str() );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::throwNoCalValue ( )
{
    CSCCalErrorNoCalValue e( "FixtureCalFileReaderImp::extractOneSiteDataValue"
			     " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), m_currentSignalName.c_str ( ),
			   m_currentSite );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
double 
FixtureCalFileReaderImp::getCalValue ( const std::string& signalName,
				       int siteNumber )
{
    return m_fixtureDataContainer->calValue ( signalName, siteNumber );
}

/**************************************************************
 *
 *
 */
double FixtureCalFileReaderImp::getCalValue(unsigned int slot, unsigned int channel)
{
    return m_fixtureDataContainer->calValue(slot, channel);
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::getAllCalSignalNames ( std::vector<std::string>& signalNames )
{
    return m_fixtureDataContainer->getAllCalSignalNames ( signalNames );
}

/**************************************************************
 *
 *
 */
double FixtureCalFileReaderImp::getResistanceValue (const std::string& signalName, 
						    int                siteNumber )
{
    return m_fixtureDataContainer->resistanceValue ( signalName, siteNumber );
}

/**************************************************************
 *
 *
 */
double FixtureCalFileReaderImp::getResistanceValue(unsigned int slot, unsigned int channelNumber)
{
    return m_fixtureDataContainer->resistanceValue(slot, channelNumber);
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::getAllResistanceSignalNames ( std::vector<std::string>& signalNames )
{
    return m_fixtureDataContainer->getAllResistanceSignalNames ( signalNames );
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::getAllCalChannels ( std::vector<ChannelID>& channelIds )
{
    return m_fixtureDataContainer->getAllCalChannels ( channelIds );
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::getAllResistanceChannels ( std::vector<ChannelID>& channelIds )
{
    return m_fixtureDataContainer->getAllResistanceChannels ( channelIds );
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::display( std::ostream& oStream,
				  bool scaled )
{
    m_fixtureDataContainer->displayAll ( oStream, scaled );
}

/**************************************************************
 *
 *
 */
void
FixtureCalFileReaderImp::runTest( )
{
    readCalFile ( );

    display ( cout, true );
    
}
