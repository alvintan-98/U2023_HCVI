#include <sstream>
#include <iostream>
#if defined(_MSC_VER)
#pragma warning(disable : 4671)
#pragma warning(disable : 4673)
#endif
#include <xercesc/parsers/XercesDOMParser.hpp>
#include <xercesc/framework/MemBufInputSource.hpp>
#include "xercesc/framework/LocalFileFormatTarget.hpp"
#include "xercesc/framework/MemBufFormatTarget.hpp"
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "CSCTstExecException.h"
#include "DOMTreeErrorReporter.h"

using namespace std;

std::string CSCCmdResult::m_tabSpace = "    ";

//##ModelId=404932F5011F
//generate XML doc in buffer. It will send to client through socket.
const string  CSCCmdResult::toXML()
{
	string data;
	genXMLString(data);
	return (data);
}

void CSCCmdResult::toTaggedXML(string& data)
{
	char buf[32];
	sprintf(buf, "%d", static_cast<int>(getObjType()));
	data = buf;
	data += '!';
	genXMLString(data);
}

//generate XML doc in buffer. It will send to client through socket.
//##ModelId=406207E20376
void  CSCCmdResult::toXMLFile(const std::string &fileName)
{
	DOMImplementation *impl		  = DOMImplementation::getImplementation();
	DOMDocument *doc = impl->createDocument(
			0,				   // root element namespace URI.
			X("XMLData"),	 // root element name. No SPACE ALLOWED.
			0);				  // document type object (DTD).
	DOMWriter *writer = ((DOMImplementationLS*)impl)->createDOMWriter();
	DOMElement* rootElem = doc->getDocumentElement();
	DOMElement * cmdElem = doc->createElementNS(X("csc"), X("Data"));
	rootElem->appendChild(cmdElem);
	marshal(cmdElem);
	// If save to file, save it .
	if ( fileName.empty()) {
		CSCErrorFileNotAccessible e;
		e.setFormattedMessage(e.getFormat(), "toXMLFile", "No file name");
		THROW_FORMAT(e);
	}

	//CR #47176 LocalFileFormatTarget will core dump if the file cannot be opened
	ofstream   tstFile(fileName.c_str());
	if (!tstFile.is_open())
	{
		CSCErrorFileNotAccessible e("File write error");
		e.setFormattedMessage(e.getFormat(), fileName.c_str(), "Write");
		THROW_FORMAT(e);
	}
	tstFile.close();

	XMLFormatTarget * file = new LocalFileFormatTarget(fileName.c_str());
	writer->setFeature(X("format-pretty-print"), true);
	writer->writeNode(file,  *doc);
	writer->release();
	doc->release();
	delete file;
}


//##ModelId=404932F50120
//for stdOut display.
string CSCCmdResult::toString()
{
	return "";
}

//##ModelId=404932F5012A
void CSCCmdResult::parseXMLstring(const string & memBuf)
{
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

bool CSCCmdResult::parseTaggedXMLstring(const string & memBuf)
{
	string::size_type index = memBuf.find("!");
	if (index == string::npos) {
		return false;
	}
	string tag = memBuf.substr(0, index);
	if (atoi(tag.c_str()) != static_cast<int>(getObjType())) {
		return false;
	}
	parseXMLstring(memBuf.substr(index + 1));
	return true;
}

CSCCmdResult *CSCCmdResult::getXMLObject(const std::string& memBuf)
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
		object->parseXMLstring(memBuf.substr(index + 1));
	}
	return object;
}

//##ModelId=406207E3004C
void CSCCmdResult::parseXMLFile(const string & filename)
{
	XercesDOMParser *parser = new XercesDOMParser;

	//
	//  Parse the XML file, catching any XML exceptions that might propogate
	//  out of it.

	parser->setIncludeIgnorableWhitespace(false);
	parser->setDoNamespaces(true);
	DOMTreeErrorReporter *errReporter = new DOMTreeErrorReporter();
	parser->setErrorHandler(errReporter);
	try {
	parser->parse(filename.c_str());
	}
	  catch (const XMLException& e)
	{
	ostringstream ostr;
		ostr<<"An error occurred during parsing"<<endl<<"   Message: " << Str(e.getMessage()) <<endl;

		// rethrow csc exception
	CSCErrorXMLException ex("CSCCmdResult::parseXMLFile()-parse error.");
	ex.setFormattedMessage(ex.getFormat(), ostr.str().c_str());
	delete errReporter;
	delete parser;
	THROW_FORMAT(ex);
	}

	catch (const DOMException& e)
	{
		const unsigned int maxChars = 2047;
		XMLCh errText[maxChars + 1];
	ostringstream ostr;
		ostr<<"\nDOM Error during parsing: '" << filename.c_str() << "'\n"
		<< "DOMException code is:  " << e.code <<endl;
		if (DOMImplementation::loadDOMExceptionMsg(e.code, errText, maxChars)) {
		 ostr<<"Message is: " << Str(errText) <<endl;
	}
		// rethrow csc exception
	CSCErrorXMLException ex("CSCCmdResult::parseXMLFile()-DOM error.");
	ex.setFormattedMessage(ex.getFormat(), ostr.str().c_str());
	delete errReporter;
	delete parser;
	THROW_FORMAT(ex);

	}
	catch (...)
	{
	ostringstream ostr;
	ostr<<"An error occurred during parsing\n " <<endl;
		// rethrow csc exception
	CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-other exceptions");
	e.setFormattedMessage(e.getFormat(), ostr.str().c_str());
	delete errReporter;
	delete parser;
	THROW_FORMAT(e);
	}

   // If the parse was successful, output the document data from the DOM tree
		DOMDocument *doc = parser->getDocument();
	if ( doc == 0 ) {
		CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-fatal exception.");
		e.setFormattedMessage(e.getFormat(),errReporter->getMessage().c_str() );
		delete errReporter;
		THROW_FORMAT(e);
	}
	delete errReporter;

	//doc->normalize();
	if ( doc ) {
			DOMElement* rootElem = doc->getDocumentElement();
#if 0
		// the empty text nodes are created, it could include " \n\t",
		// we need strip out those text nodes, to get the real element.
		// this is for experiment, and handle the whitespace text node.
		cout<<"rootElem:"<<Str(rootElem->getTagName())<<endl;
		cout<<"parentElem:"<<Str(((DOMElement *)(rootElem->getFirstChild()))->getTagName())<<endl;
		cout<<"Elem count:"<<doc->getElementsByTagName(X("*"))->getLength()<<endl;
#endif
		DOMNode *child;
		for (child = rootElem->getFirstChild(); child != 0; child=child->getNextSibling())
		{
			if ( child->lookupNamespaceURI(X("csc")) ) {
				cout<<"namespace:"<<Str(child->lookupNamespaceURI(X("csc")))<<endl;
			}
			//cout<<"Node type:"<<child->getNodeType()<<endl;
			//to skip the empty text node generated by writer.
			if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			if (((DOMText *)child)->isIgnorableWhitespace()) {
				continue;
			}
			continue;
		}
		else {
			break;
		}
		}
		try {
		unmarshal((DOMElement *)(child));
		}
		catch (CSCErrorException &e) {
			delete parser;
			THROW_FORMAT(e);
		}
	}
	delete parser;   
}

//##ModelId=404932F5013D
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

//##ModelId=404932F50147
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

//##ModelId=406207E3010B
string CSCCmdResult::getDataName() const
{
	return m_data;
}

//##ModelId=406207E30147
void CSCCmdResult::setDataName(const string &command)
{
	m_data = command;
}

//##ModelId=404932F5016F
//display stdOut.
void CSCCmdResult::displayResult()
{
	cout<<m_buffer<<endl;
}

//##ModelId=404932F50170
CSCCmdResult::CSCCmdResult(const string &command)
{
	m_data = command;
}

//##ModelId=404932F5017A
CSCCmdResult::CSCCmdResult()
{
}

//##ModelId=406207E3020F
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

//##ModelId=404932F50183
CSCCmdResult::~CSCCmdResult()
{
	m_data.clear();
}
//##ModelId=406207E30269
void CSCCmdResult::unsetXML()
{
	XMLPlatformUtils::Terminate();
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


