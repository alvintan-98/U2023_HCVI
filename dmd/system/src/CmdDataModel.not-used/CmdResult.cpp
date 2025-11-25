//
//  Change log:
//  26-Feb-08  CSC00158949  dghahram   "dsc seg-faults on huge pattern"
//

#include <sstream>
#include <stdexcept>
#include <iostream>
#if defined(_MSC_VER)
#pragma warning(disable : 4671)
#pragma warning(disable : 4673)
#endif
#include <xercesc/framework/XMLErrorCodes.hpp>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include <xercesc/framework/MemBufInputSource.hpp>
#include "xercesc/framework/LocalFileFormatTarget.hpp"
#include "xercesc/framework/MemBufFormatTarget.hpp"
#include <xercesc/sax/SAXParseException.hpp>



#include "CmdResult.h"
#include "CSCMemStream.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "DOMTreeErrorReporter.h"
#include <xercesc/util/XercesDefs.hpp>
#include "CmdDataModel/XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

using namespace std;

std::string CSCCmdResult::m_tabSpace = "    ";

//generate XML doc in buffer. It will send to client through socket.
const string  CSCCmdResult::toXML()
{
	if (dynamic_cast<CSCMemStream*>(this) != 0) {
		std::invalid_argument e("CSCCmdResult::toXML() - not supported on MemStream classes.");
		throw e;
	}
	string data;
	genXMLString(data);
	return (data);
}

void CSCCmdResult::toTaggedXML(string& data)
{
	if (dynamic_cast<CSCMemStream*>(this) != 0) {
		std::invalid_argument e("CSCCmdResult::toTaggedXML() - not supported on MemStream classes.");
		throw e;
	}
	char buf[32];
	sprintf(buf, "%d", static_cast<int>(getObjType()));
	data = buf;
	data += '!';
	genXMLString(data);
}


//for stdOut display.
string CSCCmdResult::toString()
{
	return "";
}

void CSCCmdResult::parseXMLstring(const string & memBuf)
{
	if (dynamic_cast<CSCMemStream*>(this) != 0) {
		std::invalid_argument e("CSCCmdResult::parseXMLstring() - not supported on MemStream classes.");
		throw e;
	}
	const char*  gMemBufId = "commandResult";
	// for MemParse.
	MemBufInputSource* memBufIS = new MemBufInputSource
	(
	   (XMLByte *)memBuf.c_str()
	   , static_cast<unsigned int>(memBuf.size())
		, gMemBufId
		, false
	 );

	XercesDOMParser *parser = new XercesDOMParser;

	//
	//  Parse the XML file, catching any XML exceptions that might propogate
	//  out of it.
	bool errorsOccured = false;
	//parser->setIncludeIgnorableWhitespace(false);
	//parser->setCreateCommentNodes(false);
	//parser->parse("myXML");
	parser->parse(*memBufIS);
   // If the parse was successful, output the document data from the DOM tree
	if (!errorsOccured ) {
		DOMDocument *doc = parser->getDocument();
		if ( doc ) {
			DOMElement* rootElem = doc->getDocumentElement();
		try {
			unmarshal((DOMElement *)(rootElem->getFirstChild()));
		}
		catch (CSCErrorException &e) {
			delete parser;
			delete memBufIS;
			THROW_FORMAT(e);
		}
		}
	}
	delete parser;   
	delete memBufIS;
}


void CSCCmdResult::toBuffer(std::string& buffer)
{
	toTaggedXML(buffer);
}

CSCCmdResult *CSCCmdResult::getObject(const std::string& memBuf)
{
	string::size_type index = memBuf.find("!");
	if (index == string::npos) {
		return 0;
	}
	string tag = memBuf.substr(0, index);
	cscCmdData::eXMLObjectType type = static_cast<cscCmdData::eXMLObjectType>
	  (atoi(tag.c_str()));
	CSCCmdResult *object = CSCCmdNodeFactory::getInstance()->getObject(
	  CSCCmdNodeFactory::getInstance()->getObjName(type));
	if (object != 0) {
		object->fromBuffer(memBuf.substr(index + 1));
	}
	return object;
}

//put command name in XML doc.
//<CmdResult>
//	<Result Name = 'cmdkeyword' >
//		<Data>value1</Data>
//		<Data>value2</Data>
//	<\Result>
//</CmdResult>
void CSCCmdResult::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e("CSCCmdResult::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	if ( !m_data.empty()){
		parent->setAttribute(X("CSCCommandKeyword"), X(m_data.c_str()));
	}
}

//unmarshal the XML doc to set the command name. 
void CSCCmdResult::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e("CSCCmdResult::unmarshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	// parent is the root element.
	char *name;
	DOMAttr *pAttributeNode;
	DOMNamedNodeMap *pAttributes = parent->getAttributes();
	if ( pAttributes) {
		pAttributeNode = (DOMAttr*)(pAttributes->item(0));
	if ( pAttributeNode ) {
		char *attrName = XMLString::transcode(pAttributeNode ->getName());
		if ( !strcmp(attrName, "CSCCommandKeyword")) {
				// the format is one attribute name = 'command keyword'
				name = XMLString::transcode(pAttributeNode->getValue());
				m_data = name;
				// cout<<"m_data:"<<m_data<<endl;
				XMLString::release(&name);
		}
		XMLString::release(&attrName);
	}
	}
}


void CSCCmdResult::setDataName(const string &command)
{
	m_data = command;
}


CSCCmdResult::CSCCmdResult()
{
}

void CSCCmdResult::initXML()
{
	try {
		XMLPlatformUtils::Initialize();
				}
	catch(const XMLException& toCatch)
	{
		char *pMsg = XMLString::transcode(toCatch.getMessage());
			XERCES_STD_QUALIFIER cerr << "Error during Xerces-c Initialization.\n"
			   << "  Exception message:" << pMsg;
		XMLString::release(&pMsg);
		return ;
	}
}

CSCCmdResult::~CSCCmdResult()
{
	m_data.clear();
}
void CSCCmdResult::unsetXML()
{
	XMLPlatformUtils::Terminate();
}

void CSCCmdResult::fromBuffer(const std::string& buffer)
{
	parseXMLstring(buffer);
}

void CSCCmdResult::genXMLString(string& data)
{
	DOMImplementation *impl		  = DOMImplementation::getImplementation();
	DOMDocument *doc = impl->createDocument(
			0,				   // root element namespace URI.
			X("XMLData"),		 // root element name.
			0);				  // document type object (DTD).
	DOMWriter *writer = ((DOMImplementationLS*)impl)->createDOMWriter();
	DOMElement* rootElem = doc->getDocumentElement();
	DOMElement * cmdElem = doc->createElement(X("Data"));
	rootElem->appendChild(cmdElem);
	marshal(cmdElem);
	// for debug purpose, writing to a file.
	XMLFormatTarget *memBuf = new MemBufFormatTarget;
	writer->writeNode(memBuf,  *doc);
	data += (char *)((MemBufFormatTarget *)memBuf)->getRawBuffer();
	writer->release();
	doc->release();
	delete memBuf;
}

void CSCCmdResult::toSTILFile(const std::string &fileName)
{
	if (fileName.empty()) {
		CSCErrorFileNotAccessible e;
		e.setFormattedMessage(e.getFormat(), "toSTILFile", "No file name");
		THROW_FORMAT(e);
	}

	ofstream   stilFile;
	stilFile.open(fileName.c_str(), std::ios::out|std::ios::trunc);
	if (!stilFile.is_open()) {
		CSCErrorFileNotAccessible e;
		e.setFormattedMessage(e.getFormat(), fileName.c_str(), "Open");
		THROW_FORMAT(e);
	}

	std::string stilStr = toSTILString();
	stilFile << stilStr;

	if (stilFile.is_open()) {
		stilFile.close();
	}
}


