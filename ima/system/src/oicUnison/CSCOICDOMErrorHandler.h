#ifndef _CSC_OIC_DOM_ERROR_HANDLER_H_

#include <string>
#include <xercesc/sax/ErrorHandler.hpp>
XERCES_CPP_NAMESPACE_USE

namespace CSC {
namespace OIC {

class DOMErrorHandler : public ErrorHandler
{
public:
	DOMErrorHandler()
	  : m_error(false) {}
	virtual ~DOMErrorHandler() {}

	virtual void warning(const SAXParseException& toCatch) {};
	virtual void error(const SAXParseException& toCatch);
	virtual void fatalError(const SAXParseException& toCatch);
	virtual void resetErrors() { m_error = false; }

	bool hasError() const { return m_error; };
	std::string getMessage() const { return m_message;}

private:
	bool m_error;
	std::string m_message;
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_DOM_ERROR_HANDLER_H_
#endif //_CSC_OIC_DOM_ERROR_HANDLER_H_
