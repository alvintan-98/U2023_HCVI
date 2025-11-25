#ifndef  _CSC_OIC_XML_UTILS_H_

#if defined(_MSC_VER)
#define WIN32_LEAN_AND_MEAN
#pragma warning (disable : 4671)
#pragma warning (disable : 4673)
#endif

#include <string>
#include <xercesc/dom/DOM.hpp>
XERCES_CPP_NAMESPACE_USE

namespace CSC {
namespace OIC {
namespace XML {

class XStr
{
public:
	XStr(const char * const toTranscode)
	  : m_unicodeForm(XMLString::transcode(toTranscode)) {}
	XStr(const std::string& toTranscode)
	  : m_unicodeForm(XMLString::transcode(toTranscode.c_str())) {}
	~XStr() { XMLString::release(&m_unicodeForm); }
	const XMLCh *unicodeForm() const { return m_unicodeForm; }
private:
	XMLCh *m_unicodeForm;
};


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

inline std::string trim(const std::string& str)
{
	static const std::string whitespace(" \t\n\r\f\v");
	std::string::size_type fpos = str.find_first_not_of(whitespace);
	if (fpos == std::string::npos) {
		return "";
	}
	std::string::size_type rpos = str.find_last_not_of(whitespace);
	return str.substr(fpos, (rpos - fpos) + 1);
}

} // namespace XML
} // namespace OIC
} // namespace CSC

#ifdef X
#undef X
#endif
#define X(str) CSC::OIC::XML::XStr(str).unicodeForm()
#ifdef Str
#undef Str
#endif
#define Str(str) CSC::OIC::XML::StrX(str).localForm()

#define  _CSC_OIC_XML_UTILS_H_
#endif //_CSC_OIC_XML_UTILS_H_
