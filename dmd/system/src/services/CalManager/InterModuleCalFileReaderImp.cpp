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

#include "InterModuleCalFileReaderImp.h"

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
InterModuleCalFileReaderImp::InterModuleCalFileReaderImp ( const std::string& calFileName ) 
    : m_calFileName ( calFileName ), m_errReporter ( 0 )
{
    m_errReporter = new DOMTreeErrorReporter();
}

/**************************************************************
 *
 *
 */
InterModuleCalFileReaderImp::~InterModuleCalFileReaderImp ( )
{
    delete m_errReporter;
}

/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::extractOneModuleCal ( DOMElement*  oneModuleCalElement,
							double&      calValue )
{
    if ( 0 == oneModuleCalElement ) return;

    calValue = -100;

    DOMNodeList*  oneModuleChildElements = oneModuleCalElement->getChildNodes ( );

    XMLSize_t numOfChildren = oneModuleChildElements->getLength ( );

    for ( XMLSize_t index = 0 ; index < numOfChildren; ++index ) {
	
	DOMNode* node =  oneModuleChildElements->item ( index );
	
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
void InterModuleCalFileReaderImp::extractModulesCal ( DOMElement* modulesCalElementsContainer )
{
    DOMNodeList* moduleElements = modulesCalElementsContainer->getElementsByTagName ( X("Module") );

    XMLSize_t numOfModules = moduleElements->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfModules; ++index ) {

	DOMElement* oneModuleCalElement = 
	    static_cast<DOMElement*>(moduleElements->item ( index ));

	m_currentModule = -1;
	m_xmlReader.getOneNodesAttributesIntValue ( oneModuleCalElement, "number", 
						    m_currentModule ) ;

	double calValue;

	extractOneModuleCal ( oneModuleCalElement, calValue );

	if ( m_moduleCalContainer.hasModule ( m_currentModule ) ) {
	    throwMultipleCalValueDefinition ( );
	} else {
	    m_moduleCalContainer.addOneModuleCal ( m_currentModule, calValue );
	}

    }
}

/**************************************************************
 *
 *
 */
double 
InterModuleCalFileReaderImp::extractTimeScale ( DOMElement* rootElement,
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
InterModuleCalFileReaderImp::validateFileType ( DOMElement* rootElement )
{
    string fileType;
    m_xmlReader.getElementTagName ( rootElement, fileType );

    if ( "DiamondInterModuleCal" != fileType ) {
	throwNotValidFileType ( m_calFileName );
    }
}

/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::readCalFile ( )
{

    if ( access ( m_calFileName.c_str( ) , R_OK ) != 0 ) {
	return;
    }

    DOMDocument *doc = m_xmlReader.parseXmlFile ( m_calFileName, m_errReporter );

    DOMElement* rootElement = doc->getDocumentElement();

    validateFileType ( rootElement );

    double timeScale = extractTimeScale ( rootElement, 1e-9 );
    m_moduleCalContainer.setCalValueTimeScale ( timeScale );

    DOMNodeList* moduleCalElements = doc->getElementsByTagName ( X("InterModuleCal") );
    
    if ( 0 != moduleCalElements && moduleCalElements->getLength ( ) >= 1 ) {
	DOMElement* modulesCalElements = static_cast<DOMElement*>( moduleCalElements->item( 0 ) );
	extractModulesCal ( modulesCalElements ) ;
    }
}


/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::throwNotValidFileType ( const std::string& calFileName )
{
    CSCCalErrorInvalidFileFormat e( "ModuleCalFileReaderImp::readCalFile"
				    " :-  Invalid file type.");

    e.setFormattedMessage( e.getFormat(), calFileName.c_str ( ), "Inter Module" );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::throwMultipleCalValueDefinition ( )
{
    CSCCalErrorMultipleCalValueDefinition e( "ModuleCalFileReaderImp::extractModuleCal"
					     " :- a module has multiple cal values ");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "" );

    THROW_FORMAT(e);
}


/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::throwNoneNumericValue ( const std::string& strCalValue )
{
    CSCCalErrorNoneNumericValue e( "InterModuleCalFileReaderImp::extractOneModuleCal"
				   " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "",
			   m_currentModule, strCalValue.c_str() );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
void 
InterModuleCalFileReaderImp::throwNoCalValue ( )
{
    CSCCalErrorNoCalValue e( "ModuleCalFileReaderImp::extractOneModuleCal"
			      " :- none numeric cal value.");

    e.setFormattedMessage( e.getFormat(), m_calFileName.c_str ( ), "",
			   m_currentModule );

    THROW_FORMAT(e);
}

/**************************************************************
 *
 *
 */
double
InterModuleCalFileReaderImp::getCalValue ( int moduleNumber ) const
{
    return m_moduleCalContainer.calValue ( moduleNumber );
}

/**************************************************************
 *
 *
 */
void
InterModuleCalFileReaderImp::getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const
{
    return m_moduleCalContainer.getAllModuleNumbers ( moduleNumbers );
}

/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::display( std::ostream& oStream,
				       bool scaled )
{
    m_moduleCalContainer.displayCal ( oStream, scaled );
}

/**************************************************************
 *
 *
 */
void InterModuleCalFileReaderImp::runTest( )
{
    readCalFile ( );

    display ( cout, true );
    
}
