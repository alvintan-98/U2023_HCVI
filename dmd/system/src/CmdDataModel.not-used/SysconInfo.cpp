#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "SysconInfo.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCSysconInfo::toString()
{
	return "";
}

void CSCSysconInfo::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSysconInfo::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    setDataName("Default Configuration");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

    elem->setAttribute(X("TesterMode"), X(m_testerMode.c_str()));

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if (m_hostInfo != 0) {
        std::string name = nodeFactory->getObjName(m_hostInfo->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_hostInfo->marshal(subelem);
    }
    if (m_testHeadInfoCol != 0) {
        std::string name = nodeFactory->getObjName(m_testHeadInfoCol->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_testHeadInfoCol->marshal(subelem);
    }
}

void CSCSysconInfo::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSysconInfo::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);

    DOMNode *child;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (child = elem->getFirstChild(); child != 0; child=child->getNextSibling()){
    // skip empty text node.
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
        param->unmarshal((DOMElement *) child);
        m_hostInfo = dynamic_cast<CSCCdbSoftwareDepends *> (param);
        if (dynamic_cast<CSCCdbSoftwareDepends *>(param) != 0 ) {
            m_hostInfo = dynamic_cast<CSCCdbSoftwareDepends *> (param);
        } else if (dynamic_cast<CSCCmdTestHeadInfoCol *>(param) != 0 ) {
            m_testHeadInfoCol = dynamic_cast<CSCCmdTestHeadInfoCol *>(param);
        }
        XMLString::release(&name);
    }
}

CSCSysconInfo::~CSCSysconInfo()
{
    m_hostInfo = 0;
    m_testHeadInfoCol = 0;
}

void CSCSysconInfo::copyData(const CSCSysconInfo &inData)
{
    m_hostInfo = inData.getHostInfo();
    m_testHeadInfoCol = inData.getTestHeadInfoCol();
}




CSCSysconInfo &CSCSysconInfo::operator=(const CSCSysconInfo &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


