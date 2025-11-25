#include <sstream>
#include "CSCOICDOMErrorHandler.h"
#include <xercesc/sax/SAXParseException.hpp>
#include <xercesc/util/XercesDefs.hpp>

using namespace CSC::OIC;

class StrX
{
public:
	StrX(const XMLCh* const toTranscode)
	  : m_localForm(XMLString::transcode(toTranscode)) {}
	~StrX() { XMLString::release(&m_localForm); }
	const char *localForm() const { return m_localForm; }
private:
	char *m_localForm;
};

#ifdef Str
#undef Str
#endif
#define Str(str) StrX(str).localForm()

void DOMErrorHandler::error(const SAXParseException& toCatch)
{
	m_error = true;
	std::ostringstream os;
	os << "File: " << Str(toCatch.getSystemId()) << "\n\n"
	  << "XML parse error: " << " line: " << toCatch.getLineNumber()
	  << ", column: " << toCatch.getColumnNumber() << ":\n"
	  << Str(toCatch.getMessage());
	m_message = os.str();
}

void DOMErrorHandler::fatalError(const SAXParseException& toCatch)
{
	m_error = true;

	std::ostringstream os;
	os << "File: " << Str(toCatch.getSystemId()) << "\n\n"
	  << "XML parse error: " << " line: " << toCatch.getLineNumber()
	  << ", column: " << toCatch.getColumnNumber() << ":\n"
	  << Str(toCatch.getMessage());
	m_message = os.str();
}
