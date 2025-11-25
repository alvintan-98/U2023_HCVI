#include <sstream>
#include <iomanip>

#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iterator>

#include <ctype.h>

#include <xercesc/dom/DOM.hpp>

#include "CmdDataModel/XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

#include "CSCGenericException.h"

#include <xercesc/util/XercesDefs.hpp>

#include "CSCXmlFileReader.h"
#include "CalUtility.h"


using namespace std;
using namespace CSC::DMD::CalManager;

namespace CSC {
    namespace DMD{
	namespace CalManager {


	}
    }
}


/**************************************************************
 *
 *
 */
CSCXmlFileReader::CSCXmlFileReader ( )
{
    m_parser = 0;

    initXMLUtils( );
}


/**************************************************************
 *
 *
 */
CSCXmlFileReader::~CSCXmlFileReader ( )
{
    delete m_parser;

    m_parser = 0;

    XMLPlatformUtils::Terminate();
}

/**************************************************************
 *
 *
 */
void CSCXmlFileReader::createParser ( DOMTreeErrorReporter *errReporter )
{
    m_parser = new XercesDOMParser;

    m_parser->setIncludeIgnorableWhitespace(false);
    m_parser->setDoNamespaces(false);
    m_parser->setErrorHandler(errReporter);
    m_parser->setValidationScheme(AbstractDOMParser::Val_Never);
}

/**************************************************************
 *
 *
 */
DOMDocument * CSCXmlFileReader::parseXmlFile ( const std::string& fileName,
					    DOMTreeErrorReporter* errReporter )
{
    createParser ( errReporter );

    try {
	
	m_parser->parse( fileName.c_str() );

    }  catch (const XMLException& e) {
	ostringstream ostr;
        ostr<<"An error occurred during parsing"<< endl <<"   Message: " 
	    << Str(e.getMessage()) <<endl;

        // rethrow csc exception
	CSCErrorXMLException ex("CSCCmdResult::parseXMLFile()-parse error.");
	ex.setFormattedMessage(ex.getFormat(), ostr.str().c_str());
	THROW_FORMAT(ex);
    } catch ( const DOMException& e ) {

	const unsigned int maxChars = 2047;
	XMLCh errText[maxChars + 1];

 	ostringstream ostr;

	ostr<<"\nDOM Error during parsing: '" << fileName.c_str() << "'\n"
	    << "DOMException code is:  " << static_cast<int>(e.code) <<endl;

	if (DOMImplementation::loadDOMExceptionMsg(e.code, errText, maxChars)) {
	    ostr<<"Message is: " << Str(errText) <<endl;
 	}
	// rethrow csc exception
 	CSCErrorXMLException ex("CSCCmdResult::parseXMLFile()-DOM error.");
 	ex.setFormattedMessage(ex.getFormat(), ostr.str().c_str());
 	THROW_FORMAT(ex);

    } catch (...) {

	ostringstream ostr;
	ostr<<"An error occurred during parsing\n " <<endl;
        // rethrow csc exception
	CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-other exceptions");
	e.setFormattedMessage(e.getFormat(), ostr.str().c_str());
	THROW_FORMAT(e);
    }

    DOMDocument *doc =  m_parser->getDocument();

    if ( true == errReporter->fSawErrors ) {
 	CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-fatal exception.");
 	e.setFormattedMessage(e.getFormat(),errReporter->getMessage().c_str() );
 	THROW_FORMAT(e);
    }
    

#ifdef DEBUG_XMLREADER

    AttributeType  attributes;
    getAttributes ( doc->getDocumentElement ( ), attributes );
    displayAttributes ( attributes );

#endif


    return doc; 
}


/**************************************************************
 *
 *
 */
void CSCXmlFileReader::initXMLUtils( )
{
    try {

        XMLPlatformUtils::Initialize();

    } catch(const XMLException& toCatch) {

        char *pMsg = XMLString::transcode(toCatch.getMessage());
	XERCES_STD_QUALIFIER cerr << "Error during Xerces-c Initialization.\n"
				  << "  Exception message:" << pMsg;
        XMLString::release(&pMsg);
        return ;
    }
}

/**************************************************************
 *
 *
 */
void CSCXmlFileReader::getAttributes ( DOMNode* topNode, 
				       AttributeType& attributes )
{
    if ( 0 == topNode ) return;

    DOMNamedNodeMap* attrNodeMap = topNode->getAttributes ( );
    
    if ( 0 == attrNodeMap ) return;

    XMLSize_t numOfAttr = attrNodeMap->getLength ( );
    for ( XMLSize_t index = 0 ; index < numOfAttr; ++index ) {
	DOMNode* node = attrNodeMap->item ( index );
	attributes[ Str( node->getNodeName ( ) ) ] = 
	    Str( node->getNodeValue ( )) ;
    }
}


/**************************************************************
 *
 *
 */
void CSCXmlFileReader::getTextNodeValue ( DOMText* textNode, 
					  std::string& textValue )
{
    textValue.clear ( );
    if ( NULL == textNode ) return;

    assert (  DOMNode::TEXT_NODE == textNode->getNodeType ( ) );

    textValue = ( Str( textNode->getNodeValue ( ) ) );

    int numCharsToDelete = 0;
    size_t i;
    for ( i = 0 ; i < textValue.size( ) &&
	      isspace ( textValue[ i ] ); ++i ) {
	numCharsToDelete++;
    }

    if ( numCharsToDelete > 0 ) textValue.erase  ( 0, numCharsToDelete );

    numCharsToDelete = 0;
    for (  i = textValue.size( ) - 1; i >= 0 &&
	      isspace ( textValue[ i ] ); --i ) {
	numCharsToDelete++;
    }

    if ( numCharsToDelete > 0 ) textValue.erase  ( i + 1, numCharsToDelete );
}

/**************************************************************
 *
 *
 */
bool CSCXmlFileReader::getOneNodesAttributesIntValue ( DOMNode*           node,
						       const std::string& attributeName,
						       int&               intValue )
{
    bool foundAttribute = false;

    std::string strValue;

    if ( getOneNodesAttributesTextValue ( node, attributeName, strValue ) ) {
	if ( isNumericString ( strValue ) ) {
	    foundAttribute = true;
	    stringToNumericValue ( strValue , intValue );
	}
    }

    return foundAttribute;
}

/**************************************************************
 *
 *
 */
bool CSCXmlFileReader::getOneNodesAttributesTextValue ( DOMNode*           node,
						       const std::string& attributeName,
						       std::string&       strValue )
{
    bool foundAttribute = false;

    AttributeType attributes;

    getAttributes ( node, attributes );

    if ( attributes.find ( attributeName ) != attributes.end ( ) ) {
	foundAttribute = true;
	strValue = attributes [ attributeName ];
    }

    return foundAttribute;
}


/**************************************************************
 *
 *
 */
void
CSCXmlFileReader::getElementTagName ( DOMElement*     domElement, 
				      std::string&    tagName )
{
    tagName =  Str( domElement->getTagName() );
}
