#include "CSCMultiWaveRipplesRW.h"
#include "CInstrumentType.h"	// for CSCException
#include <set>
#include <vector>
#include <map>

#include <iostream>

using namespace std;

CSCMultiWaveRipplesRW::CSCMultiWaveRipplesRW(CSCMultiWaveRipples *mother)
{
	m_mother = mother;
	
	// init xml parser

	try 
	{
		XMLPlatformUtils::Initialize();
	}
	catch (const XMLException& toCatch) 
	{
		std::ostringstream message;

		message << "CSCMultiWaveRipplesRW::CSCMultiWaveRipplesRW: XMLPlatformUtils::Initialize() fails!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// make parser
	
	m_parser = new XercesDOMParser();
	
	// set up parser
	
	m_parser->setIncludeIgnorableWhitespace(false);
	m_parser->setDoNamespaces(false);
	m_parser->setValidationScheme(AbstractDOMParser::Val_Never);
	
	// make errorhandler
	
	m_parserErrorHandler = (ErrorHandler*) new HandlerBase();
	m_parser->setErrorHandler(m_parserErrorHandler);  
	
	//
}

CSCMultiWaveRipplesRW::~CSCMultiWaveRipplesRW()
{
	// xml delete
	
	if(m_parserErrorHandler)
		delete m_parserErrorHandler;
		
	if(m_parser)
		delete m_parser;
		
	XMLPlatformUtils::Terminate();
}
