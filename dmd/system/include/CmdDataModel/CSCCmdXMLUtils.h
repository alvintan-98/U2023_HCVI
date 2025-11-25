#include <sstream>
#if defined(_MSC_VER)
#define WIN32_LEAN_AND_MEAN
#endif
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

namespace cscCmdData {
namespace XML {

inline void addNode(DOMDocument& doc, DOMNode& node,
  const std::string& tag, const std::string& data)
{
	DOMElement *element = doc.createElement(X(tag.c_str()));
	element->appendChild(doc.createTextNode(X(data.c_str())));
	node.appendChild(element);
}

inline void addNode(DOMDocument& doc, DOMNode& node,
  const std::string& tag, unsigned int data)
{
	std::ostringstream os;
	os << data;
	addNode(doc, node, tag, os.str());
}

inline void addNode(DOMDocument& doc, DOMNode& node,
  const std::string& tag, unsigned long data)
{
	std::ostringstream os;
	os << data;
	addNode(doc, node, tag, os.str());
}

inline void addNode(DOMDocument& doc, DOMNode& node,
  const std::string& tag, bool data)
{
	std::string stringData = data == true ? "True" : "False";
	addNode(doc, node, tag, stringData);
}

inline void getNodeValue(DOMNode& node, std::string& data)
{
	data.clear();
	if (node.hasChildNodes() == true) {
		DOMNode *child = node.getFirstChild();
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			data = XMLtrim(Str(child->getNodeValue()));
		}
	}
}

inline void getNodeValue(DOMNode& node, unsigned int& data)
{
	data = 0;
	std::string value;
	getNodeValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

inline void getNodeValue(DOMNode& node, unsigned long& data)
{
	data = 0;
	std::string value;
	getNodeValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

inline void getNodeValue(DOMNode& node, bool& data)
{
	data = false;
	std::string value;
	getNodeValue(node, value);
	if (value == "True") {
		data = true;
	}
}

} // namespace XML
} // namespace cscCmdData
