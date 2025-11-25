#include <sstream>
#include "CSCOICNewLotEntry.h"
#include "CSCOICDOMErrorHandler.h"
#include <xercesc/sax/SAXParseException.hpp>
#include <xercesc/util/XercesDefs.hpp>
#include "CSCOICFrame.h"
#include "CSCOICXMLUtils.h"
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

#include <xercesc/parsers/XercesDOMParser.hpp>
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif

using namespace CSC;
using namespace CSC::OIC;
using namespace CSC::OIC::NewLot;

Entry::~Entry()
{
}

void Entry::fromXML(DOMNode& node, const std::string& path)
{
	std::string parseError("File: ");
	parseError += path + "\n\n" + "XML parse error: ";
	if (node.hasAttributes() == false) {
		Frame::getInstance()->fatalError(parseError +
		  "elemental node <Entry> missing attributes");
	}
	DOMNamedNodeMap *attributes = node.getAttributes();
	for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
		DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
		std::string name(Str(attr->getName()));
		std::string value(Str(attr->getValue()));
		if (name == "Label") {
			;
		} else if (name == "Key") {
			;
		} else if (name == "Type") {
			if (value == "Text") {
				m_type = Text;
			} else if (value == "Unsigned") {
				m_type = Unsigned;
			} else if (value == "Signed") {
				m_type = Signed;
			} else if (value == "Float") {
				m_type = Float;
			} else if (value == "Choice") {
				m_type = Choice;
			} else {
				Frame::getInstance()->fatalError(parseError +
				"elemental node <Entry>, unknown Type: " + name);
			}
		} else if (name == "Optional") {
			if (value == "Yes") {
				m_optional = true;
			}
		} else if (name == "ReadOnly") {
			if (value == "Yes") {
				m_bReadOnly = true;
			}
		} else if (name == "Default") {
			m_defaultValue = value;
		} else {
			Frame::getInstance()->fatalError(parseError +
			  "elemental node <Entry>, unknown attribute: " + name);
		}
	}
	if (node.hasChildNodes() == true) {
		DOMNodeList *childNodes = node.getChildNodes();
		for (XMLSize_t i = 0; i < childNodes->getLength(); ++i) {
			DOMNode *child = childNodes->item(i);
			if (child->getNodeType() == DOMNode::COMMENT_NODE ||
			  child->getNodeType() == DOMNode::TEXT_NODE) {
				continue;
			} else if (child->getNodeType() != DOMNode::ELEMENT_NODE) {
				std::ostringstream os;
				os << parseError << "unexpected node type: " <<
				  child->getNodeType();
				Frame::getInstance()->fatalError(os.str());
			}
			std::string childTag(Str(child->getNodeName()));
			if (childTag != "Value") {
				Frame::getInstance()->fatalError(parseError +
				  "unexpected elemental node: " + childTag);
			}
			if (child->hasChildNodes() == true) {
				DOMNodeList *valueChildNodes = child->getChildNodes();
				for (XMLSize_t j = 0; j < valueChildNodes->getLength(); ++j) {
					DOMNode *valueNode = valueChildNodes->item(j);
					if (valueNode->getNodeType() == DOMNode::TEXT_NODE) {
						std::string text = XML::trim(Str(valueNode->
						  getNodeValue()));
						if (text.empty() == false) {
							m_values.push_back(text);
						} else if (text.empty() == true && m_type == Choice) {
							bool emptyValue = false;
							for (std::vector<std::string>::const_iterator
							  pos = m_values.begin(); pos != m_values.end() &&
							  emptyValue == false; ++pos) {
								emptyValue = pos->empty();
							}
							if (emptyValue == false) {
								m_values.push_back(text);
							}
						}
					}
				}
			}
		}
	}
}

std::vector<Entry*>Entry::loadFile(const std::string path)
{
	std::vector<Entry*>entries;
	XercesDOMParser parser;
	parser.setIncludeIgnorableWhitespace(false);
	parser.setDoNamespaces(false);
	DOMErrorHandler *errorHandler = new DOMErrorHandler;
	parser.setErrorHandler(errorHandler);
	std::string xmlError("File: ");
	xmlError += path + "\n\n" + "XML error: ";
	std::string parseError("File: ");
	parseError += path + "\n\n" + "XML parse error: ";
	try {
		parser.parse(path.c_str());
	} catch (const XMLException& e) {
		Frame::getInstance()->fatalError(xmlError + Str(e.getMessage()));
	} catch ( const DOMException& e ) {
		const unsigned int maxChars = 2047;
		XMLCh errText[maxChars + 1];
		std::ostringstream os;
		os << xmlError;
		if (DOMImplementation::loadDOMExceptionMsg(e.code, errText,
		  maxChars)) {
			os << Str(errText) << " Error Code("
			  << static_cast<int>(e.code) << ")";
		} else {
			os << "Error code: " << static_cast<int>(e.code);
		}
		Frame::getInstance()->fatalError(os.str());
	} catch (...) {
		Frame::getInstance()->fatalError(xmlError + "unknown error");
	}
	if (errorHandler->hasError() == true) {
		Frame::getInstance()->fatalError(errorHandler->getMessage());
	}
	delete errorHandler;
	DOMNodeList *nodeList = parser.getDocument()->getDocumentElement()->
	  getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::COMMENT_NODE ||
		  node->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		} else if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "Entry") {
				DatalogValue *entry = new DatalogValue;
				entry->fromXML(*node, path);
				entries.push_back(entry);
			} else if (tag == "UserEntry") {
				UserValue *entry = new UserValue;
				entry->fromXML(*node, path);
				entries.push_back(entry);
			} else {
				Frame::getInstance()->fatalError(parseError +
				  "unexpected elemental node: " + tag);
			}
		} else {
			std::ostringstream os;
			os << parseError << "unexpected node type: " <<
			  node->getNodeType();
			Frame::getInstance()->fatalError(os.str());
		}
	}

	return entries;
}


void DatalogValue::fromXML(DOMNode& node, const std::string& path)
{
	std::string parseError("File: ");
	parseError += path + "\n\n" + "XML parse error: ";
	Entry::fromXML(node, path);
	bool bInvalidLabel;
	DOMNamedNodeMap *attributes = node.getAttributes();
	for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
		DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
		std::string name(Str(attr->getName()));
		std::string value(Str(attr->getValue()));
		if (name == "Label") {
			setLabel(value);

			bInvalidLabel = false;
			bInvalidLabel = ( EVX_LotDevice == Entry::getEvxaLotInfoType(value.c_str())
							 &&   0 != strcmp("Device", value.c_str()) );

			if (bInvalidLabel) {
				Frame::getInstance()->fatalError(parseError +
												 "unknown Label attribute: " + value);
			}

		}
	}
}

void UserValue::fromXML(DOMNode& node, const std::string& path)
{
	std::string parseError("File: ");
	parseError += path + "\n\n" + "XML parse error: ";
	Entry::fromXML(node, path);
	DOMNamedNodeMap *attributes = node.getAttributes();
	for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
		DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
		std::string name(Str(attr->getName()));
		std::string value(Str(attr->getValue()));
		if (name == "Label") {
			setLabel(value);
		} else if (name == "Key") {
			m_key = value;
		}
	}
	if (m_key.empty() == true) {
		m_key = getLabel();
	}
}


bool Entry::isReadOnly()
{
//  if(!isDiamondTester())
//  {
//  	return (0 == strcasecmp("StartTime", getLabel().c_str())
//  			||  0 == strcasecmp("User", getLabel().c_str()));
//  }

	return m_bReadOnly;
}


EVX_LOTINFO_TYPE Entry::getEvxaLotInfoType() const
{
	const char* name = getLabel().c_str();
	return getEvxaLotInfoType(name);
}


EVX_LOTINFO_TYPE Entry::getEvxaLotInfoType(const char* name)
{
	switch(*name)
	{
		case 'T':   if(0 == strcmp(name, "TestMode"))
						return EVX_LotTestMode;
					if(0 == strcmp(name, "TesterType"))
						return EVX_LotTesterType;
					if(0 == strcmp(name, "TestPhase"))
						return EVX_LotTestPhase;
					if(0 == strcmp(name, "TestTemp"))
						return EVX_LotTestTemp;
					if(0 == strcmp(name, "TestFacility"))
						return EVX_LotTestFacility;
					if(0 == strcmp(name, "TestFloor"))
						return EVX_LotTestFloor;
					if(0 == strcmp(name, "TestSpecName"))
						return EVX_LotTestSpecName;
					if(0 == strcmp(name, "TestSpecRev"))
						return EVX_LotTestSpecRev;
					if(0 == strcmp(name, "TestSetup"))
						return EVX_LotTestSetup;
					if(0 == strcmp(name, "TesterSerNum"))
						return EVX_LotTesterSerNum;
					if(0 == strcmp(name, "TcName"))
						return EVX_LotTcName;
					if(0 == strcmp(name, "TargetName"))
						return EVX_LotTargetName;
					break;

		case 'L':   if(0 == strcmp(name, "LotID"))
						return EVX_LotLotID;
					if(0 == strcmp(name, "LotState"))
						return EVX_LotLotState;
					if(0 == strcmp(name, "LotStatus"))
						return EVX_LotLotStatus;
					if(0 == strcmp(name, "LotDescription"))
						return EVX_LotLotDescription;
					if(0 == strcmp(name, "LoadBrdType"))
						return EVX_LotLoadBrdType;
					if(0 == strcmp(name, "LoadBrdId"))
						return EVX_LotLoadBrdId;
					if(0 == strcmp(name, "LaserType"))
						return EVX_LotLaserType;
					if(0 == strcmp(name, "LaserId"))
						return EVX_LotLaserId;
					break;

		case 'C':   if(0 == strcmp(name, "CommandMode"))
						return EVX_LotCommandMode;
					if(0 == strcmp(name, "CardType"))
						return EVX_LotCardType;
					if(0 == strcmp(name, "CardId"))
						return EVX_LotCardId;
					if(0 == strcmp(name, "ContactorType"))
						return EVX_LotContactorType;
					if(0 == strcmp(name, "ContactorId"))
						return EVX_LotContactorId;
					break;

		case 'D':   if(0 == strcmp(name, "Device"))
						return EVX_LotDevice;
					if(0 == strcmp(name, "DateCode"))
						return EVX_LotDateCode;
					if(0 == strcmp(name, "DesignRev"))
						return EVX_LotDesignRev;
					if(0 == strcmp(name, "DispCode"))
						return EVX_LotDispCode;
					if(0 == strcmp(name, "DIBType"))
						return EVX_LotDIBType;
					break;

		case 'F':   if(0 == strcmp(name, "FileName"))
						return EVX_LotFileName;
					if(0 == strcmp(name, "FileNameRev"))
						return EVX_LotFileNameRev;
					if(0 == strcmp(name, "FabWaferId"))
						return EVX_LotFabWaferId;
					if(0 == strcmp(name, "FabWaferFrame"))
						return EVX_LotFabWaferFrame;
					if(0 == strcmp(name, "FabricationID"))
						return EVX_LotFabricationID;
					break;

		case 'S':   if(0 == strcmp(name, "SublotID"))
						return EVX_LotSublotID;
					if(0 == strcmp(name, "StartTime"))
						return EVX_LotStartTime;
					if(0 == strcmp(name, "Shift"))
						return EVX_LotShift;
					if(0 == strcmp(name, "SystemName"))
						return EVX_LotSystemName;
					if(0 == strcmp(name, "Supervisor"))
						return EVX_LotSupervisor;
					break;

		case 'A':   if(0 == strcmp(name, "AuxDataFile"))
						return EVX_LotAuxDataFile;
					if(0 == strcmp(name, "ActiveFlowName"))
						return EVX_LotActiveFlowName;
					if(0 == strcmp(name, "ActiveLoadBrdName"))
						return EVX_LotActiveLoadBrdName;
					if(0 == strcmp(name, "ActiveWaferMapName"))
						return EVX_LotActiveWaferMapName;
					break;

		case 'P':   if(0 == strcmp(name, "ProductID"))
						return EVX_LotProductID;
					if(0 == strcmp(name, "ProberHandlerID"))
						return EVX_LotProberHandlerID;
					if(0 == strcmp(name, "ProtectionCode"))
						return EVX_LotProtectionCode;
					if(0 == strcmp(name, "Package"))
						return EVX_LotPackage;
					break;

		case 'E':   if(0 == strcmp(name, "EngrLotId"))
						return EVX_LotEngrLotId;
					if(0 == strcmp(name, "ExecDesc"))
						return EVX_LotExecDesc;
					if(0 == strcmp(name, "ExtEquipId"))
						return EVX_LotExtEquipId;

		case 'W':   if(0 == strcmp(name, "WaferID"))
						return EVX_LotWaferID;
					if(0 == strcmp(name, "WaferMask"))
						return EVX_LotWaferMask;
					if(0 == strcmp(name, "WaferUserDesc"))
						return EVX_LotWaferUserDesc;
					break;

		case 'H':   if(0 == strcmp(name, "Head"))
						return EVX_LotHead;
					if(0 == strcmp(name, "HandlerType"))
						return EVX_LotHandlerType;
					break;

		case 'I':   if(0 == strcmp(name, "IfCableTyp"))
						return EVX_LotIfCableType;
					if(0 == strcmp(name, "IfCableId"))
						return EVX_LotIfCableId;

		case 'O':   if(0 == strcmp(name, "Operator"))
						return EVX_LotOperator;
					if(0 == strcmp(name, "OperFreq"))
						return EVX_LotOperFreq;
					break;

		case 'U':   if(0 == strcmp(name, "User"))
						return EVX_LotUser;
					if(0 == strcmp(name, "UserText"))
						return EVX_LotUserText;
					break;

		default:	if(0 == strcmp(name, "NextSerial"))
						return EVX_LotNextSerial;
					if(0 == strcmp(name, "RomCode"))
						return EVX_LotRomCode;
					if(0 == strcmp(name, "xtEquipType"))
						return EVX_LotExtEquipType;
	}

	// Don't know the sense, but in optool's sources EVX_LotDevice was returned if undefined.
	// So, just kept this logic.
	return EVX_LotDevice;
}





