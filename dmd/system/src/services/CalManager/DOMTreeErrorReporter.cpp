
// ---------------------------------------------------------------------------
//  Includes
// ---------------------------------------------------------------------------
#include <xercesc/sax/SAXParseException.hpp>
#include "CmdDataModel/XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include <sstream>

#include "DOMTreeErrorReporter.h"
#include <xercesc/util/XercesDefs.hpp>

using namespace std;
using namespace CSC::DMD::CalManager;

void DOMTreeErrorReporter::warning(const SAXParseException&)
{
    //
    // Ignore all warnings.
    //
}

void DOMTreeErrorReporter::error(const SAXParseException& toCatch)
{
    fSawErrors = true;

    ostringstream ostr;
    ostr<< "Error at file \"" << Str(toCatch.getSystemId())
             << "\", line " << toCatch.getLineNumber()
             << ", column " << toCatch.getColumnNumber()
             << "\n   Message: " << Str(toCatch.getMessage()) <<endl;
    m_buffer = ostr.str();
}

void DOMTreeErrorReporter::fatalError(const SAXParseException& toCatch)
{
    fSawErrors = true;

    ostringstream ostr;
    ostr<< "Fatal Error at file \"" << Str(toCatch.getSystemId())
             << "\", line " << toCatch.getLineNumber()
	     << ", column " << toCatch.getColumnNumber()
	     << "\n   Message: " << Str(toCatch.getMessage()) << endl;
    m_buffer = ostr.str();
}

void DOMTreeErrorReporter::resetErrors()
{
    fSawErrors = false;
}


