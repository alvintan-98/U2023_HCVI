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
#include "InterconnectCalFileReaderImp.h"
#include "testerbus/manager/TesterBusIf.h"

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
InterconnectCalFileReaderImp::InterconnectCalFileReaderImp ( const std::string& calFileNameArg )
    : m_calFileName ( calFileNameArg )
{
    m_errReporter = new DOMTreeErrorReporter();
}

/**************************************************************
 *
 *
 */
InterconnectCalFileReaderImp::~InterconnectCalFileReaderImp ( )
{
    delete m_errReporter;
}

/**************************************************************
 *
 *
 */
void 
InterconnectCalFileReaderImp::extractOneChannelCal ( DOMElement*  oneChnlCalElement,
						     double&      calValue )
{
    if ( 0 == oneChnlCalElement ) return;

    calValue = -100;

    DOMNodeList*  oneSiteElements = oneChnlCalElement->getChildNodes ( );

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
void InterconnectCalFileReaderImp::extractOneInstrumentCal(DOMElement *oneSlotCalElement, unsigned int slot)
{
    DOMNodeList* channelElements = oneSlotCalElement->getElementsByTagName ( X("channel") );

    XMLSize_t numOfChannels = channelElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfChannels; ++index ) {

	DOMElement* oneChnlCalElement = static_cast<DOMElement*>( channelElements->item ( index ) );

	m_xmlReader.getOneNodesAttributesIntValue ( static_cast<DOMNode*>(oneChnlCalElement),
					"number", m_currentChannelNumber ) ;
	double calValue ;

	extractOneChannelCal ( oneChnlCalElement, calValue );

	if (m_interconnectCalContainer.channelHasCalValue(slot, m_currentChannelNumber)) {
	    throwMultipleCalValueDefinition ( );
	} else {
	    m_interconnectCalContainer.addCalValue(slot, m_currentChannelNumber, calValue);
	}
    }
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::extractInterconnectCal ( DOMElement* anInterconnectCal )
{
    DOMNodeList* instrumentElements = anInterconnectCal->getElementsByTagName ( X("Instrument") );

    XMLSize_t numOfInstruments = instrumentElements->getLength ( );
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    for ( XMLSize_t index = 0 ; index < numOfInstruments; ++index ) {

	DOMNode* oneInstrumentElement = instrumentElements->item ( index );

	int module;
	m_xmlReader.getOneNodesAttributesIntValue(oneInstrumentElement, "module", module);
	m_xmlReader.getOneNodesAttributesIntValue(oneInstrumentElement, "slot",  m_currentSlot);
	m_currentSlot = translator.physicalCageSlot2systemSlot(module, m_currentSlot);

	extractOneInstrumentCal(static_cast<DOMElement*>(oneInstrumentElement), m_currentSlot);

    }
}

/**************************************************************
 *
 *
 */
double 
InterconnectCalFileReaderImp::extractTimeScale ( DOMElement* rootElement,
						 double      defaultTimeScale)
{
    double timeScale = defaultTimeScale;

    DOMNodeList* timeScaleElement   = rootElement->getElementsByTagName ( X("Time") );

    if ( timeScaleElement->getLength ( ) >= 1 ) {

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
void InterconnectCalFileReaderImp::checkForValidFileType ( DOMElement* rootElement )
{
    string fileType;
    m_xmlReader.getElementTagName ( rootElement, fileType );

    if ( "DiamondInterconnectCal" != fileType ) {
	throwNotValidFileType ( m_calFileName );
    }
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::readCalFile ( )
{

    if ( access ( m_calFileName.c_str( ) , R_OK ) != 0 ) {
	throwFileNotAccessable ( m_calFileName );
    }

    DOMDocument *doc = m_xmlReader.parseXmlFile ( m_calFileName, m_errReporter );

    DOMElement* rootElement = doc->getDocumentElement();

    checkForValidFileType ( rootElement );

    // the default time scale is nano seconds 1e-9
    double timeScale = extractTimeScale ( rootElement, 1e-9 );
    m_interconnectCalContainer.setCalValueTimeScale ( timeScale );

    DOMNodeList* interconnectCalElements = doc->getElementsByTagName ( X("InterconnectCal") );
    
    if ( 0 != interconnectCalElements && interconnectCalElements->getLength ( ) >= 1 ) {
	DOMElement* anInterconnectCal = static_cast<DOMElement*>( interconnectCalElements->item( 0 ) );
	extractInterconnectCal ( anInterconnectCal ) ;
    }
}


/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::throwFileNotAccessable ( const std::string& calFileName )
{
    CSCCalErrorInterconnectCalFileNotAccessible e( "InterconnectCalFileReaderImp::readCalFile"
					      " :- The Cal file is not accessible ");

    e.setFormattedMessage( e.getFormat(), calFileName.c_str ( ) );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::throwNotValidFileType ( const std::string& calFileName )
{
    CSCCalErrorInvalidInterconnectFileFormat e( "InterconnectCalFileReaderImp::readCalFile"
				    " :-  Invalid file type.");

    e.setFormattedMessage( e.getFormat(), calFileName.c_str ( ) );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::throwMultipleCalValueDefinition ( )
{
    CSCCalErrorMultipleInterconnectCalValueDefinition e( "InterconnectCalFileReaderImp::extractInterconnectCal"
					     " :- multiple channel cal value.elements ");

    e.setFormattedMessage(e.getFormat(), m_calFileName.c_str(), m_currentSlot, m_currentChannelNumber);

    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::throwNoneNumericValue ( const std::string& strCalValue )
{
    CSCCalErrorInterconnectNoneNumericValue e( "InterconnectCalFileReaderImp::extractOneSiteCal"
					       " :- none numeric cal value.");

    e.setFormattedMessage(e.getFormat(), m_calFileName.c_str(), m_currentSlot, m_currentChannelNumber, strCalValue.c_str());

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::throwNoCalValue ( )
{
    CSCCalErrorInterconnectNoCalValue e( "InterconnectCalFileReaderImp::extractOneSiteCal"
			      " :- none numeric cal value.");

    e.setFormattedMessage(e.getFormat(), m_calFileName.c_str(), m_currentSlot, m_currentChannelNumber);

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
double
InterconnectCalFileReaderImp::getCalValue(unsigned int slot, unsigned int channelNumber)
{
    return m_interconnectCalContainer.calValue(slot, channelNumber);
}


/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::display ( ostream& oStream,
					     bool     scaled )
{
    m_interconnectCalContainer.display ( oStream, scaled  );
}

/**************************************************************
 *
 *
 */
void InterconnectCalFileReaderImp::runTest( )
{
    readCalFile ( );

    display ( cout, true);
}
