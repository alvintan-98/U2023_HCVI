#include <sstream>
#include "PatToolOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace cscCmdData;

void CSCPatToolOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCPatToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	XML::addNode(*doc, *parent, "ViewNumbers", m_options[ViewNumbers]);
	XML::addNode(*doc, *parent, "ViewAddresses", m_options[ViewAddresses]);
	XML::addNode(*doc, *parent, "ViewCycles", m_options[ViewCycles]);
	XML::addNode(*doc, *parent, "ViewWft", m_options[ViewWft]);
	XML::addNode(*doc, *parent, "ViewInstruction", m_options[ViewInstruction]);
	XML::addNode(*doc, *parent, "ViewLoops", m_options[ViewLoops]);
	XML::addNode(*doc, *parent, "ViewLabels", m_options[ViewLabels]);
	XML::addNode(*doc, *parent, "ViewFails", m_options[ViewFails]);
	XML::addNode(*doc, *parent, "ViewExpected", m_options[ViewExpected]);
	XML::addNode(*doc, *parent, "ViewActual", m_options[ViewActual]);
	XML::addNode(*doc, *parent, "ViewMasks", m_options[ViewMasks]);
	XML::addNode(*doc, *parent, "ViewEdits", m_options[ViewEdits]);

	DOMElement *node = doc->createElement(X("Frame"));
	XML::addNode(*doc, *node, "X", m_frameX);
	XML::addNode(*doc, *node, "Y", m_frameY);
	XML::addNode(*doc, *node, "Width", m_frameWidth);
	XML::addNode(*doc, *node, "Height", m_frameHeight);
	parent->appendChild(node);

	XML::addNode(*doc, *parent, "NumbersWidth", m_numbersWidth);
	XML::addNode(*doc, *parent, "AddressesWidth", m_addressesWidth);
	XML::addNode(*doc, *parent, "CyclesWidth", m_cyclesWidth);
	XML::addNode(*doc, *parent, "WftWidth", m_wftWidth);
	XML::addNode(*doc, *parent, "InstructionWidth", m_instructionWidth);
	XML::addNode(*doc, *parent, "LoopsWidth", m_loopsWidth);
	XML::addNode(*doc, *parent, "HeaderHeight", m_headerHeight);

	if (m_failCaptureCount != std::numeric_limits<unsigned int>::max()) {
		XML::addNode(*doc, *parent, "FailCaptureCount", m_failCaptureCount);
	}
	XML::addNode(*doc, *parent, "NumBeforeFail", m_numBeforeFail);
	XML::addNode(*doc, *parent, "NumAfterFail", m_numAfterFail);

	m_backgroundColor.toXML(*doc, *parent, "BackgroundColor");
	m_textColor.toXML(*doc, *parent, "TextColor");
	m_editColor.toXML(*doc, *parent, "EditColor");
	m_modifyColor.toXML(*doc, *parent, "ModifyColor");
	m_failColor.toXML(*doc, *parent, "FailColor");
	m_multiFailColor.toXML(*doc, *parent, "MultiFailColor");
	m_maskColor.toXML(*doc, *parent, "MaskColor");
	m_selectPenColor.toXML(*doc, *parent, "SelectPenColor");
	m_selectBrushColor.toXML(*doc, *parent, "SelectBrushColor");
	m_cursorPenColor.toXML(*doc, *parent, "CursorPenColor");
	m_cursorBrushColor.toXML(*doc, *parent, "CursorBrushColor");
	m_inactiveColor.toXML(*doc, *parent, "CursorInactiveColor");
	m_inactiveFailColor.toXML(*doc, *parent, "InactiveFailColor");
	m_inactiveMultiFailColor.toXML(*doc, *parent, "InactiveMultiFailColor");
	m_inactiveMaskColor.toXML(*doc, *parent, "InactiveMaskColor");
	m_learnPassedColor.toXML(*doc, *parent, "LearnPassedColor");
	m_learnFailedColor.toXML(*doc, *parent, "LearnFailedColor");
	m_learnUnstableColor.toXML(*doc, *parent, "LearnUnstableColor");
	m_learnErrorColor.toXML(*doc, *parent, "LearnErrorColor");
}

void CSCPatToolOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCPatToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	// Attributes method obsolete and is left here for backwards compatiblity
	// with old files.
	DOMNamedNodeMap *attributes = parent->getAttributes();
	for(XMLSize_t i = 0; i < attributes->getLength(); ++i) {
		DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
		std::string name(Str(attr->getName()));
		std::string value(Str(attr->getValue()));
		if (name == "ViewNumbers") {
			m_options[ViewNumbers] = true;
		} else if (name == "ViewAddresses") {
			m_options[ViewAddresses] = true;
		} else if (name == "ViewCycles") {
			m_options[ViewCycles] = true;
		} else if (name == "ViewWft") {
			m_options[ViewWft] = true;
		} else if (name == "ViewInstruction") {
			m_options[ViewInstruction] = true;
		} else if (name == "ViewLoops") {
			m_options[ViewLoops] = true;
		} else if (name == "ViewLabels") {
			m_options[ViewLabels] = true;
		} else if (name == "ViewFails") {
			m_options[ViewFails] = true;
		} else if (name == "ViewExpected") {
			m_options[ViewExpected] = true;
		} else if (name == "ViewActual") {
			m_options[ViewActual] = true;
		} else if (name == "ViewMasks") {
			m_options[ViewMasks] = true;
		} else if (name == "ViewEdits") {
			m_options[ViewEdits] = true;
		} else if (name == "FrameX") {
			m_frameX = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "FrameY") {
			m_frameY = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "FrameWidth") {
			m_frameWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "FrameHeight") {
			m_frameHeight = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "NumbersWidth") {
			m_numbersWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "AddressesWidth") {
			m_addressesWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "CyclesWidth") {
			m_cyclesWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "WftWidth") {
			m_wftWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "InstructionWidth") {
			m_instructionWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "LoopsWidth") {
			m_loopsWidth = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "HeaderHeight") {
			m_headerHeight = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "NumBeforeFail") {
			m_numBeforeFail = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "NumAfterFail") {
			m_numAfterFail = static_cast<unsigned int>(atoi(value.c_str()));
		} else if (name == "Background") {
			m_backgroundColor.setPixel(atol(value.c_str()));
		} else if (name == "Text") {
			m_textColor.setPixel(atol(value.c_str()));
		} else if (name == "Edit") {
			m_editColor.setPixel(atol(value.c_str()));
		} else if (name == "Modify") {
			m_modifyColor.setPixel(atol(value.c_str()));
		} else if (name == "Fail") {
			m_failColor.setPixel(atol(value.c_str()));
		} else if (name == "MultiFail") {
			m_multiFailColor.setPixel(atol(value.c_str()));
		} else if (name == "Mask") {
			m_maskColor.setPixel(atol(value.c_str()));
		} else if (name == "SelectPen") {
			m_selectPenColor.setPixel(atol(value.c_str()));
		} else if (name == "SelectBrush") {
			m_selectBrushColor.setPixel(atol(value.c_str()));
		} else if (name == "CursorPen") {
			m_cursorPenColor.setPixel(atol(value.c_str()));
		} else if (name == "CursorBrush") {
			m_cursorBrushColor.setPixel(atol(value.c_str()));
		} else if (name == "CursorInactive") {
			m_inactiveColor.setPixel(atol(value.c_str()));
		}
	}
	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			bool flag;
			if (tag == "ViewNumbers") {
				XML::getNodeValue(*node, flag);
				m_options[ViewNumbers] = flag;
			} else if (tag == "ViewAddresses") {
				XML::getNodeValue(*node, flag);
				m_options[ViewAddresses] = flag;
			} else if (tag == "ViewCycles") {
				XML::getNodeValue(*node, flag);
				m_options[ViewCycles] = flag;
			} else if (tag == "ViewWft") {
				XML::getNodeValue(*node, flag);
				m_options[ViewWft] = flag;
			} else if (tag == "ViewInstruction") {
				XML::getNodeValue(*node, flag);
				m_options[ViewInstruction] = flag;
			} else if (tag == "ViewLoops") {
				XML::getNodeValue(*node, flag);
				m_options[ViewLoops] = flag;
			} else if (tag == "ViewLabels") {
				XML::getNodeValue(*node, flag);
				m_options[ViewLabels] = flag;
			} else if (tag == "ViewFails") {
				XML::getNodeValue(*node, flag);
				m_options[ViewFails] = flag;
			} else if (tag == "ViewExpected") {
				XML::getNodeValue(*node, flag);
				m_options[ViewExpected] = flag;
			} else if (tag == "ViewActual") {
				XML::getNodeValue(*node, flag);
				m_options[ViewActual] = flag;
			} else if (tag == "ViewMasks") {
				XML::getNodeValue(*node, flag);
				m_options[ViewMasks] = flag;
			} else if (tag == "ViewEdits") {
				XML::getNodeValue(*node, flag);
				m_options[ViewEdits] = flag;
			} else if (tag == "Frame") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "X") {
							XML::getNodeValue(*childNode, m_frameX);
						} else if (childTag == "Y") {
							XML::getNodeValue(*childNode, m_frameY);
						} else if (childTag == "Width") {
							XML::getNodeValue(*childNode, m_frameWidth);
						} else if (childTag == "Height") {
							XML::getNodeValue(*childNode, m_frameHeight);
						}
					}
				}
			} else if (tag == "NumbersWidth") {
				XML::getNodeValue(*node, m_numbersWidth);
			} else if (tag == "AddressesWidth") {
				XML::getNodeValue(*node, m_addressesWidth);
			} else if (tag == "CyclesWidth") {
				XML::getNodeValue(*node, m_cyclesWidth);
			} else if (tag == "WftWidth") {
				XML::getNodeValue(*node, m_wftWidth);
			} else if (tag == "InstructionWidth") {
				XML::getNodeValue(*node, m_instructionWidth);
			} else if (tag == "LoopsWidth") {
				XML::getNodeValue(*node, m_loopsWidth);
			} else if (tag == "HeaderHeight") {
				XML::getNodeValue(*node, m_headerHeight);
			} else if (tag == "FailCaptureCount") {
				XML::getNodeValue(*node, m_failCaptureCount);
			} else if (tag == "NumBeforeFail") {
				XML::getNodeValue(*node, m_numBeforeFail);
			} else if (tag == "NumAfterFail") {
				XML::getNodeValue(*node, m_numAfterFail);
			} else if (tag == "BackgroundColor") {
				m_backgroundColor.fromXML(*node);
			} else if (tag == "TextColor") {
				m_textColor.fromXML(*node);
			} else if (tag == "EditColor") {
				m_editColor.fromXML(*node);
			} else if (tag == "ModifyColor") {
				m_modifyColor.fromXML(*node);
			} else if (tag == "FailColor") {
				m_failColor.fromXML(*node);
			} else if (tag == "MultiFailColor") {
				m_multiFailColor.fromXML(*node);
			} else if (tag == "MaskColor") {
				m_maskColor.fromXML(*node);
			} else if (tag == "SelectPenColor") {
				m_selectPenColor.fromXML(*node);
			} else if (tag == "SelectBrushColor") {
				m_selectBrushColor.fromXML(*node);
			} else if (tag == "CursorPenColor") {
				m_cursorPenColor.fromXML(*node);
			} else if (tag == "CursorBrushColor") {
				m_cursorBrushColor.fromXML(*node);
			} else if (tag == "CursorInactiveColor") {
				m_inactiveColor.fromXML(*node);
			} else if (tag == "InactiveFailColor") {
				m_inactiveFailColor.fromXML(*node);
			} else if (tag == "InactiveMultiFailColor") {
				m_inactiveMultiFailColor.fromXML(*node);
			} else if (tag == "InactiveMaskColor") {
				m_inactiveMaskColor.fromXML(*node);
			} else if (tag == "LearnPassedColor") {
				m_learnPassedColor.fromXML(*node);
			} else if (tag == "LearnFailedColor") {
				m_learnFailedColor.fromXML(*node);
			} else if (tag == "LearnUnstableColor") {
				m_learnUnstableColor.fromXML(*node);
			} else if (tag == "LearnErrorColor") {
				m_learnErrorColor.fromXML(*node);
			}
		}
	}
}

void CSCPatToolJobOptions::setDisplaySignals(const std::string& path,
  const std::vector<std::string>& signalNames)
{
	std::map<std::string,std::vector<std::string> >::iterator pos =
	  m_displaySignals.find(path);
	if (pos != m_displaySignals.end()) {
		m_displaySignals.erase(pos);
	}
	m_displaySignals.insert(std::make_pair(path, signalNames));
}


void CSCPatToolJobOptions::setDisplayRadix(const std::string& path,
  const std::string& groupName, Radix radix)
{
	std::map<std::string,std::map<std::string,Radix> >::iterator pos =
	  m_displayRadicies.find(path);
	if (pos == m_displayRadicies.end()) {
		std::map<std::string,Radix>groupMap;
		groupMap[groupName] = radix;
		m_displayRadicies.insert(std::make_pair(path, groupMap));
	} else {
		pos->second[groupName] = radix;
	} 
}

CSCPatToolJobOptions::Radix CSCPatToolJobOptions::getDisplayRadix(
  const std::string& path, const std::string& groupName) const
{
	Radix radix = VectorChars;
	std::map<std::string,std::map<std::string,Radix> >::const_iterator pathPos
	  = m_displayRadicies.find(path);
	if (pathPos != m_displayRadicies.end()) {
		std::map<std::string,Radix>::const_iterator groupPos =
		  pathPos->second.find(groupName);
		if (groupPos != pathPos->second.end()) {
			radix = groupPos->second;
		}
	}
	return radix;
}

void CSCPatToolJobOptions::addRadixValue(const std::string& path,
  char vectorChar, unsigned int value)
{
	std::map<std::string,std::map<char,unsigned int> >::iterator pos =
	  m_radixValues.find(path);
	if (pos == m_radixValues.end()) {
		std::map<char,unsigned int>valueMap;
		valueMap[vectorChar] = value;
		m_radixValues.insert(std::make_pair(path, valueMap));
	} else {
		pos->second[vectorChar] = value;
	} 
}


void CSCPatToolJobOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCPatToolJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	for (std::map<std::string,std::vector<std::string> >::const_iterator pos =
	  m_displaySignals.begin(); pos != m_displaySignals.end(); ++pos) {
		DOMElement *node = doc->createElement(X("SignalDisplay"));
		node->setAttribute(X("Path"), X(pos->first.c_str()));
		for (std::vector<std::string>::const_iterator signalPos =
		  pos->second.begin(); signalPos != pos->second.end(); ++signalPos) {
			DOMElement *signalNode = doc->createElement(X("Signal"));
			Radix radix = getDisplayRadix(pos->first, *signalPos);
			switch (radix) {
			  case Binary:
				signalNode->setAttribute(X("Radix"), X("Binary"));
				break;
			  case Octal:
				signalNode->setAttribute(X("Radix"), X("Octal"));
				break;
			  case Hex:
				signalNode->setAttribute(X("Radix"), X("Hex"));
				break;
			  default:
				break;
			}
			signalNode->appendChild(doc->createTextNode(X(signalPos->
			  c_str())));
			node->appendChild(signalNode);
		}
		parent->appendChild(node);
	}
	for (std::map<std::string,std::map<char,unsigned int> >::const_iterator
	  pos = m_radixValues.begin(); pos != m_radixValues.end(); ++pos) {
		DOMElement *node = doc->createElement(X("RadixMap"));
		node->setAttribute(X("Path"), X(pos->first.c_str()));
		DOMElement *vcNode = doc->createElement(X("Values"));
		for (std::map<char,unsigned int>::const_iterator vcPos =
		  pos->second.begin(); vcPos != pos->second.end(); ++vcPos) {
			std::string vc("vc-");
			vc += vcPos->first;
			std::ostringstream os;
			os << vcPos->second;
			vcNode->setAttribute(X(vc.c_str()), X(os.str().c_str()));
		}
		node->appendChild(vcNode);
		parent->appendChild(node);
	}
}

void CSCPatToolJobOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCPatToolJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "SignalDisplay") {
				std::vector<std::string>signalNames;
				std::string path;
				if (node->hasAttributes() == false) {
					continue;
				}
				DOMNamedNodeMap *attributes = node->getAttributes();
				for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
					std::string name(Str(attr->getName()));
					std::string value(Str(attr->getValue()));
					if (name == "Path") {
						path = value;
					}
				}
				if (path.empty() == true) {
					continue;
				}
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*childNode, signalName);
							signalNames.push_back(signalName);
							if (childNode->hasAttributes() == true) {
								DOMNamedNodeMap *sigAttrs = childNode->
								  getAttributes();
								for (XMLSize_t k = 0; k < sigAttrs->
								  getLength(); ++k) {
									DOMAttr *attr = dynamic_cast<DOMAttr*>(
									  sigAttrs->item(k));
									std::string name(Str(attr->getName()));
									std::string value(Str(attr->getValue()));
									if (name == "Radix") {
										if (value == "Binary") {
											setDisplayRadix(path, signalName,
											  Binary);
										} else if (value == "Octal") {
											setDisplayRadix(path, signalName,
											  Octal);
										} else if (value == "Hex") {
											setDisplayRadix(path, signalName,
											  Hex);
										}
									}
								}
							}
						}
					}
				}
				setDisplaySignals(path, signalNames);
			} else if (tag == "RadixMap") {
				std::string path;
				if (node->hasAttributes() == false) {
					continue;
				}
				DOMNamedNodeMap *attributes = node->getAttributes();
				for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
					std::string name(Str(attr->getName()));
					std::string value(Str(attr->getValue()));
					if (name == "Path") {
						path = value;
					}
				}
				if (path.empty() == true) {
					continue;
				}
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Values") {
							attributes = childNode->getAttributes();
							for (XMLSize_t k = 0; k < attributes->getLength();
							  ++k) {
								DOMAttr *attr = 
								  dynamic_cast<DOMAttr*>(attributes->item(k));
								std::string name(Str(attr->getName()));
								name.erase(0, 3);
								std::istringstream is(Str(attr->getValue()));
								unsigned int value;
								is >> value;
								addRadixValue(path, name[0], value);
							}
						}
					}
				}
			}
		}
	}

}
