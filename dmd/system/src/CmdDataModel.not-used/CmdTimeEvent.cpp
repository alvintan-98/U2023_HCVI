#include <sstream>
#include "CmdTimeEvent.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

using namespace std;
void CSCCmdTimeEvent::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimeEvent::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(elem);
	char data[256];
	
	ltoStr(m_eventNumber, data);
	elem->setAttribute(X("eventNumber"), X(data));
	
	if (!m_event.empty()) {
	elem->setAttribute(X("Event"), X(m_event.c_str())); 
	}

	ftoStr(m_time, data);
	elem->setAttribute(X("Time"), X(data));

	unsigned int passFlag = 1;
	if (!m_passFlag) {
		passFlag = 0;
	}
    ltoStr(passFlag, data);
	elem->setAttribute(X("passFlag"), X(data));

	if (!m_message.empty()) {
        elem->setAttribute(X("message"), X(m_message.c_str()));
    }

    if ( m_timeVal ) { 
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
        DOMDocument *doc = elem->getOwnerDocument();
        std::string name = nodeFactory->getObjName(m_timeVal->getObjType()); 
        DOMElement * subelem = doc->createElement(X(name.c_str())); 
        elem->appendChild(subelem); 
        m_timeVal->marshal(subelem); 
    }
}

void CSCCmdTimeEvent::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimeEvent::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "eventNumber") == 0) {
				m_eventNumber = atoi(value);
			}			
			else if (strcmp(name, "Time") == 0) {
				m_time = strtod(value, 0);
			} 
			else if (strcmp(name, "Event") == 0) {
				m_event = value;
			}
            else if ( strcmp(name, "passFlag") == 0 ) {
				m_passFlag = true;
				int passFlag = atol(value);
				if (passFlag == 0) {
					m_passFlag = false;
				}
            }
            else if ( strcmp(name, "message") == 0 ) {
                m_message = value;
            }

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) { 
        if ( child->getNodeType() == DOMNode::TEXT_NODE) { 
            continue; 
        }
        char *name = XMLString::transcode(((DOMElement *)child)->getTagName()); 
        CSCCmdResult *result = nodeFactory->getObject(name); 
        result->unmarshal((DOMElement *)child);
        m_timeVal = static_cast<CSCCmdValueSiteMap *>(result);
		XMLString::release(&name);
    }
}

std::string CSCCmdTimeEvent::toSTILString()const
{
	ostringstream ostr;
	
	ostr << "'" << m_timeVal->getExpr() << "' " << m_event << "; " ;

 	std::string stilStr = ostr.str();
	return stilStr;
}

