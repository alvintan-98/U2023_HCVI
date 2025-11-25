#ifndef  _CSC_DATALOG_XML_UTILS_H_

#include <xercesc/dom/DOM.hpp>
XERCES_CPP_NAMESPACE_USE
#include "CSCDatalogDefs.h"

namespace CSC {
namespace Datalog {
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

extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const std::string& data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const int data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const unsigned int data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const unsigned long long data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const char data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const bool data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const double data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const BinType data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MapOrientation data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MapUnits data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MeasurementType data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const Order data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const PinType data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const RecordType data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestMode data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestScale data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestStatus data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestType data);
extern void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const VectorState data);

extern std::string trim(const std::string& str);

extern void getValue(DOMNode& node, std::string& data);
extern void getValue(DOMNode& node, unsigned int& data);
extern void getValue(DOMNode& node, unsigned long long& data);
extern void getValue(DOMNode& node, signed int& data);
extern void getValue(DOMNode& node, long& data);
extern void getValue(DOMNode& node, char& data);
extern void getValue(DOMNode& node, bool& data);
extern void getValue(DOMNode& node, double& data);
extern void getValue(DOMNode& node, BinType& data);
extern void getValue(DOMNode& node, MapOrientation& data);
extern void getValue(DOMNode& node, MapUnits& data);
extern void getValue(DOMNode& node, MeasurementType& data);
extern void getValue(DOMNode& node, Order& data);
extern void getValue(DOMNode& node, PinType& data);
extern void getValue(DOMNode& node, RecordType& data);
extern void getValue(DOMNode& node, TestMode& data);
extern void getValue(DOMNode& node, TestScale& data);
extern void getValue(DOMNode& node, TestStatus& data);
extern void getValue(DOMNode& node, TestType& data);
extern void getValue(DOMNode& node, VectorState& data);

} // namespace XML
} // namespace Datalog
} // namespace CSC

#ifdef X
#undef X
#endif
#define X(str) CSC::Datalog::XML::XStr(str).unicodeForm()
#ifdef Str
#undef Str
#endif
#define Str(str) CSC::Datalog::XML::StrX(str).localForm()

#define  _CSC_DATALOG_XML_UTILS_H_
#endif //_CSC_DATALOG_XML_UTILS_H_
