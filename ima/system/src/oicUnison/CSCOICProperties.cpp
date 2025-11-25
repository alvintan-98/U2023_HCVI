#include <fstream>
#include <sstream>
#include "CSCOICProperties.h"
#include "wx/file.h"
#include "wx/filename.h"
#include <wx/utils.h>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include "xercesc/framework/LocalFileFormatTarget.hpp"

using namespace CSC::OIC;

Properties *Properties::m_instance = 0;

static const std::string fileName("OIC.properties");

Properties::Properties()
  : m_statusView(SiteStatus::StatusOnly),
	m_showYield(0),
	m_showHardBin(0),
	m_showSoftBin(0)
{
	std::string homeDir(::wxGetHomeDir().c_str());
	if (homeDir.empty() == true) {
		return;
	}
	std::string path;
#if defined(_MSC_VER)
	path = homeDir + "\\.credence\\" + fileName;
#else
	path = homeDir + "/.credence/" + fileName;
#endif
	if (wxFile::Access(path.c_str(), wxFile::read) == false) {
		// Look for old properties file.
		wxFileName fName(homeDir.c_str(), ".oic");
		path = fName.GetFullPath();
		if (wxFile::Access(path.c_str(), wxFile::read) == false) {
			return;
		}
	}
	XercesDOMParser parser;
	parser.setIncludeIgnorableWhitespace(false);
	parser.setDoNamespaces(false);
	try {
		parser.parse(path.c_str());
	} catch (...) {
		::wxRemoveFile(path.c_str());
		return;
	}
	DOMDocument *doc = parser.getDocument();
	if (doc == 0) {
		::wxRemoveFile(path.c_str());
		return;
	}
	DOMNode *rootNode = doc->getDocumentElement();
	if (rootNode == 0) {
		::wxRemoveFile(path.c_str());
		return;
	}
	DOMNodeList *nodeList = rootNode->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "Frame") {
				getRect(*node, m_frameRect);
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "StatusView") {
							getValue(*childNode, m_statusView);
						}
					}
				}
			} else if (tag == "Yield") {
				getRect(*node, m_yieldRect);
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Show") {
							getValue(*childNode, m_showYield);
						}
					}
				}
			} else if (tag == "HardBin") {
				getRect(*node, m_hardBinRect);
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Show") {
							getValue(*childNode, m_showHardBin);
						}
					}
				}
			} else if (tag == "SoftBin") {
				getRect(*node, m_softBinRect);
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Show") {
							getValue(*childNode, m_showSoftBin);
						}
					}
				}
			}
		}
	}
}

Properties::~Properties()
{
	DOMImplementation *impl =
	  DOMImplementationRegistry::getDOMImplementation(X("Core"));
	if (impl == 0) {
		return;
	}
	wxString homeDir(::wxGetHomeDir());
	if (homeDir.IsEmpty() == true) {
		return;
	}
	wxFileName propsDir(homeDir, ".credence");
	if (::wxDirExists(propsDir.GetFullPath()) == false &&
	  ::wxMkdir(propsDir.GetFullPath()) == false) {
		return;
	}
	wxFileName propsFile(propsDir.GetFullPath(), fileName.c_str());
	std::ofstream file(propsFile.GetFullPath().c_str());
	if (!file) {
		return;
	}
	file.close();
	try {
		DOMDocument *doc = impl->createDocument(0, X("OICProperties"), 0);
		DOMElement *rootNode = doc->getDocumentElement();
		DOMElement *node = doc->createElement(X("Frame"));
		addRect(*doc, *node, m_frameRect);
		addElement(*doc, *node, "StatusView", m_statusView);
		rootNode->appendChild(node);

		node = doc->createElement(X("Yield"));
		addRect(*doc, *node, m_yieldRect);
		addElement(*doc, *node, "Show", m_showYield);
		rootNode->appendChild(node);

		node = doc->createElement(X("HardBin"));
		addRect(*doc, *node, m_hardBinRect);
		addElement(*doc, *node, "Show", m_showHardBin);
		rootNode->appendChild(node);

		node = doc->createElement(X("SoftBin"));
		addRect(*doc, *node, m_softBinRect);
		addElement(*doc, *node, "Show", m_showSoftBin);
		rootNode->appendChild(node);

		DOMWriter *writer = dynamic_cast<DOMImplementationLS*>(impl)->
		  createDOMWriter();
		if (writer->canSetFeature(XMLUni::fgDOMWRTDiscardDefaultContent,
		  true)) {
			writer->setFeature(XMLUni::fgDOMWRTDiscardDefaultContent, true);
		}
		if (writer->canSetFeature(XMLUni::fgDOMWRTFormatPrettyPrint, true)) {
			writer->setFeature(XMLUni::fgDOMWRTFormatPrettyPrint, true);
		}
		XMLFormatTarget *target = new LocalFileFormatTarget(
		  propsFile.GetFullPath().c_str());
		writer->writeNode(target, *doc);

		writer->release();
		delete target;
		doc->release();
	} catch (...) {
		::wxRemoveFile(propsFile.GetFullPath().c_str());
	}
}

void Properties::addRect(DOMDocument& doc, DOMNode& rootNode,
  const wxRect& rect)
{
	addElement(doc, rootNode, "X", rect.x);
	addElement(doc, rootNode, "Y", rect.y);
	addElement(doc, rootNode, "Width", rect.width);
	addElement(doc, rootNode, "Height", rect.height);
}

void Properties::getRect(const DOMNode& rootNode, wxRect& rect)
{
	DOMNodeList *nodeList = rootNode.getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "X") {
				getValue(*node, rect.x);
			} else if (tag == "Y") {
				getValue(*node, rect.y);
			} else if (tag == "Width") {
				getValue(*node, rect.width);
			} else if (tag == "Height") {
				getValue(*node, rect.height);
			}
		}
	}
}

void Properties::addElement(DOMDocument& doc, DOMNode& node,
  const std::string& tag, const std::string& data)
{
	DOMElement *element = doc.createElement(X(tag));
	element->appendChild(doc.createTextNode(X(data)));
	node.appendChild(element);
}

void Properties::addElement(DOMDocument& doc, DOMNode& node,
  const std::string& tag, int data)
{
	std::ostringstream os;
	os << data;
	addElement(doc, node, tag, os.str());
}

void Properties::addElement(DOMDocument& doc, DOMNode& node,
  const std::string& tag, bool data)
{
	std::string stringData = data == true ? "True" : "False";
	addElement(doc, node, tag, stringData);
}

void Properties::addElement(DOMDocument& doc, DOMNode& node,
  const std::string& tag, SiteStatus::View data)
{
	std::string stringData;
	switch(data) {
	case SiteStatus::StatusOnly:
		stringData = "StatusOnly";
		break;
	case SiteStatus::Yields:
		stringData = "Yields";
		break;
	case SiteStatus::Binning:
		stringData = "Binning";
		break;
	case SiteStatus::Pass_Fail:
		stringData = "Pass_Fail";
		break;
	case SiteStatus::HardBinNumbers:
		stringData = "HardBinNumbers";
		break;
	case SiteStatus::SoftBinNumbers:
		stringData = "SoftBinNumbers";
		break;
	}

	addElement(doc, node, tag, stringData);
}

void Properties::getValue(DOMNode& node, std::string& data)
{
	data.clear();
	if (node.hasChildNodes() == true) {
		DOMNode *child = node.getFirstChild();
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			data = XML::trim(Str(child->getNodeValue()));
		}
	}
}

void Properties::getValue(DOMNode& node, int& data)
{
	data = 0;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

void Properties::getValue(DOMNode& node, bool& data)
{
	data = false;
	std::string value;
	getValue(node, value);
	if (value == "True") {
		data = true;
	}
}

void Properties::getValue(DOMNode& node, SiteStatus::View& data)
{
	data = SiteStatus::StatusOnly;
	std::string value;
	getValue(node, value);
	if (value == "Yields") {
		data = SiteStatus::Yields;
	} else if (value == "Binning") {
		data = SiteStatus::Binning;
	}else if (value == "Pass_Fail") {
		data = SiteStatus::Pass_Fail;
	}else if (value == "HardBinNumbers") {
		data = SiteStatus::HardBinNumbers;
	}else if (value == "SoftBinNumbers") {
		data = SiteStatus::SoftBinNumbers;
	}
}

