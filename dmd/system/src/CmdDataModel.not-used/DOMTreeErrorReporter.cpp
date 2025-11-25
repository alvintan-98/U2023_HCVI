// ---------------------------------------------------------------------------
//  Includes
// ---------------------------------------------------------------------------
#include <xercesc/sax/SAXParseException.hpp>
#include "DOMTreeErrorReporter.h"
#include <xercesc/util/XercesDefs.hpp>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include <sstream>

using namespace std;

void DOMTreeErrorReporter::warning(const SAXParseException&)
{
    // Ignore all warnings.
}

void DOMTreeErrorReporter::error(const SAXParseException& toCatch)
{
    fSawErrors = true;
    ostringstream ostr;
    ostr<< "Error parsing file: " << Str(toCatch.getSystemId()) << ":\nLine "
	  << toCatch.getLineNumber() << ", column: " << toCatch.getColumnNumber()
	  << ": " << Str(toCatch.getMessage()) << endl;
    m_buffer = ostr.str();
}

void DOMTreeErrorReporter::fatalError(const SAXParseException& toCatch)
{
    fSawErrors = true;
    ostringstream ostr;
    ostr<< "Error parsing file: " << Str(toCatch.getSystemId()) << ":\nLine "
	  << toCatch.getLineNumber() << ", column: " << toCatch.getColumnNumber()
	  << ": " << Str(toCatch.getMessage()) << endl;
    m_buffer = ostr.str();

	//printf("FATAL ERROR\n");	
	throw toCatch;

}

void DOMTreeErrorReporter::resetErrors()
{
    fSawErrors = false;
}
