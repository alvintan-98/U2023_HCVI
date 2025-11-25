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

#include <xercesc/dom/DOM.hpp>
#include <xercesc/dom/DOMImplementation.hpp>
#include <xercesc/dom/DOMImplementationLS.hpp>

#include <xercesc/parsers/XercesDOMParser.hpp>
#include <xercesc/framework/MemBufInputSource.hpp>
#include <xercesc/framework/LocalFileFormatTarget.hpp>
#include <xercesc/framework/MemBufFormatTarget.hpp>


#include "CmdDataModel/XStrUtil.h"
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

#include "CSCCalException.h"

#include <xercesc/util/XercesDefs.hpp>

#include "InterSlotCalFileReaderImp.h"

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
InterSlotCalFileReaderImp::InterSlotCalFileReaderImp ( const std::string& calFileName ) 
    : m_calFileName ( calFileName ), m_errReporter ( 0 )
{
    m_errReporter = new DOMTreeErrorReporter();
}

/**************************************************************
 *
 *
 */
InterSlotCalFileReaderImp::~InterSlotCalFileReaderImp ( )
{
    delete m_errReporter;
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalFileReaderImp::extractOneSlotCal ( DOMElement*  oneSlotCalElement,
					       double&      calValue )
{
    if ( 0 == oneSlotCalElement ) return;

    calValue = -100;

    DOMNodeList*  oneSlotChildElements = oneSlotCalElement->getChildNodes ( );

    XMLSize_t numOfChildren = oneSlotChildElements->getLength ( );

    for ( XMLSize_t index = 0 ; index < numOfChildren; ++index ) {
	
	DOMNode* node =  oneSlotChildElements->item ( index );
	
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
void InterSlotCalFileReaderImp::extractSlotsCal ( DOMElement* slotsCalElementsContainer )
{
    DOMNodeList* slotElements = slotsCalElementsContainer->getElementsByTagName ( X("Slot") );

    XMLSize_t numOfSlots = slotElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfSlots; ++index ) {

	DOMElement* oneSlotCalElement = 
	    static_cast<DOMElement*>(slotElements->item ( index ));

	m_currentSlot = -1;
	m_xmlReader.getOneNodesAttributesIntValue ( oneSlotCalElement, "number", m_currentSlot ) ;

	double calValue;

	extractOneSlotCal ( oneSlotCalElement, calValue );

	if (m_slotCalContainer.hasSlot(m_currentSlot)) {
	    throwMultipleCalValueDefinition ( );
	} else {
	    m_slotCalContainer.addOneSlotCal(m_currentSlot, calValue);
	}

    }
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalFileReaderImp::extractModulesSlotsCal ( DOMElement* moduleSlotCalElements )
{
    DOMNodeList* moduleElements = moduleSlotCalElements->getElementsByTagName ( X("Module") );

    XMLSize_t numOfModules = moduleElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfModules; ++index ) {

	DOMElement* oneModuleCalElement = 
	    static_cast<DOMElement*>( moduleElements->item ( index ));

	//m_currentModule = -1;
	//m_xmlReader.getOneNodesAttributesIntValue ( oneModuleCalElement, "number", m_currentModule ) ;

	extractSlotsCal ( oneModuleCalElement );
    }
}

/**************************************************************
 *
 *
 */
void
InterSlotCalFileReaderImp::setDefaultCalValue ( DOMElement* rootElement )
{
    DOMNodeList* defaultCalElementList  = rootElement->getElementsByTagName ( X("DefaultCal") );

    if ( defaultCalElementList->getLength ( ) >= 1 ) {

	double calValue;

	DOMElement* defaultCalElement =  static_cast<DOMElement*>
	    (defaultCalElementList->item( 0 ) );

	extractOneSlotCal (defaultCalElement, calValue );

	calValue *= m_slotCalContainer.calValueTimeScale ( );

	m_slotCalContainer.setDefaultCalValue ( calValue );

    } else {
	m_slotCalContainer.setDefaultCalValue ( );
    }

}

/**************************************************************
 *
 *
 */
double 
InterSlotCalFileReaderImp::extractTimeScale ( DOMElement* rootElement,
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
void 
InterSlotCalFileReaderImp::validateFileType ( DOMElement* rootElement )
{
    string fileType;
    m_xmlReader.getElementTagName ( rootElement, fileType );

    if ( "DiamondInterSlotCal" != fileType ) {
	throwNotValidFileType ( m_calFileName );
    }
}

/**************************************************************
 *
 *
 */
void InterSlotCalFileReaderImp::readCalFile ( )
{

    if ( access ( m_calFileName.c_str( ) , R_OK ) != 0 ) {
	return;
    }

    DOMDocument *doc = m_xmlReader.parseXmlFile ( m_calFileName, m_errReporter );

    DOMElement* rootElement = doc->getDocumentElement();

    validateFileType ( rootElement );

    double timeScale = extractTimeScale ( rootElement, 1e-9 );
    m_slotCalContainer.setCalValueTimeScale ( timeScale );

    DOMNodeList* interSlotCalElements = doc->getElementsByTagName ( X("InterSlotCal") );
    
    if ( 0 != interSlotCalElements && interSlotCalElements->getLength ( ) >= 1 ) {

	DOMElement* moduleSlotCalElements = static_cast<DOMElement*>
	    ( interSlotCalElements->item( 0 ) );

	extractModulesSlotsCal ( moduleSlotCalElements ) ;

    }

    // this has to be the last thing we do.
    setDefaultCalValue ( rootElement );

}


/**************************************************************
 *
 *
 */
void InterSlotCalFileReaderImp::throwNotValidFileType ( const std::string& calFileName )
{
    CSCCalErrorInvalidFileFormat e( "SlotCalFileReaderImp::readCalFile"
				    " :-  Invalid file type.");

    e.setFormattedMessage( e.getFormat(), calFileName.c_str ( ), "Inter Slot" );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void InterSlotCalFileReaderImp::throwMultipleCalValueDefinition ( )
{
    CSCCalErrorMultipleCalValueDefinition e( "SlotCalFileReaderImp::extractSlotCal"
					     " :- a slot has multiple cal values ");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "" );

    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void InterSlotCalFileReaderImp::throwNoneNumericValue ( const std::string& strCalValue )
{
    CSCCalErrorNoneNumericValue e( "InterSlotCalFileReaderImp::extractOneSlotCal"
				   " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "",
			   m_currentSlot, strCalValue.c_str() );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalFileReaderImp::throwNoCalValue ( )
{
    CSCCalErrorNoCalValue e( "SlotCalFileReaderImp::extractOneSlotCal"
			      " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "",
			   m_currentSlot );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
double
InterSlotCalFileReaderImp::getCalValue(int slotNumber) const
{
    return m_slotCalContainer.calValue(slotNumber);
}

/**************************************************************
 *
 *
 */
void
InterSlotCalFileReaderImp::getAllSlotNumbers(std::vector<int>& slotNumbers) const
{
  //TODO module
    return m_slotCalContainer.getAllSlotNumbers(slotNumbers);
}

/**************************************************************
 *
 *
 */
void
InterSlotCalFileReaderImp::getAllModuleNumbers ( std::vector<int>& slotNumbers ) const
{
    return m_slotCalContainer.getAllModuleNumbers ( slotNumbers );
}

 
/**************************************************************
 *
 *
 */
void 
InterSlotCalFileReaderImp::getAllInterSlotCalValues ( AllModuleInterSlotCalMap&
						      modulesInterSlotCal ) const
{
    m_slotCalContainer.getAllInterSlotCalValues ( modulesInterSlotCal );
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalFileReaderImp::display( std::ostream& oStream,
				    bool scaled )
{
    m_slotCalContainer.displayCal ( oStream, scaled );
}

/**************************************************************
 *
 *
 */
void InterSlotCalFileReaderImp::runTest( )
{
    readCalFile ( );

    display ( cout, true );
    
}
