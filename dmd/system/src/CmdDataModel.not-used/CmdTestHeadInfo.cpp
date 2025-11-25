#include "CmdTestHeadInfo.h"
#include <string>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;



CSCCmdTestHeadInfo::CSCCmdTestHeadInfo()
{
    m_chassis = UNUSED_LONG;
    m_slot = UNUSED_LONG;
    m_name = "";
    m_version = "";
    m_revision = "";
    m_vendorID = "";
    m_deviceID = "";
    m_partNo = "";
    m_sequence = UNUSED_LONG;
    m_FPGA_Rev = new CSCCmdStringCollection;
}

CSCCmdTestHeadInfo::~CSCCmdTestHeadInfo()
{
    if (m_FPGA_Rev) {
        m_FPGA_Rev = 0;
        delete m_FPGA_Rev;
    }
}
// marshal/unmarshal the attribute name has to be match, otherwise, 
// can not find the attribute.
void CSCCmdTestHeadInfo::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdTestHeadInfo::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal(parent);
    // max data digit.
    char data[256];
    if ( m_chassis != UNUSED_LONG) {
        ltoStr(m_chassis, data);
	    parent->setAttribute(X("Chassis"), X(data));
    }
    if ( m_slot != UNUSED_LONG ) {
	    ltoStr(m_slot, data);
        parent->setAttribute(X("Slot"), X(data));
    }
    parent->setAttribute(X("Name"), X(m_name.c_str()));
    if (m_version != "") {
        parent->setAttribute(X("Version"), X(m_version.c_str()));
    }
    if (m_revision != "") { 
        parent->setAttribute(X("Revision"), X(m_revision.c_str()));
    }
    if (m_vendorID != "") {
        parent->setAttribute(X("VendorID"), X(m_vendorID.c_str()));
    }
    if (m_deviceID != "") {
        parent->setAttribute(X("DeviceID"), X(m_deviceID.c_str()));
    }
    if (m_partNo != "") {
        parent->setAttribute(X("PartNo"), X(m_partNo.c_str()));
    }
    if (m_sequence != UNUSED_LONG) {
        ltoStr(m_sequence, data);
        parent->setAttribute(X("Sequence"), X(data));
    }

    DOMDocument *doc = parent->getOwnerDocument();
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    string name = nodeFactory->getObjName(m_FPGA_Rev->getObjType());
    DOMElement *elem = doc->createElement(X(name.c_str()));
    parent->appendChild(elem);
    m_FPGA_Rev->marshal(elem);

}
void CSCCmdTestHeadInfo::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdTestHeadInfo::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(parent);
    // get <result> node.
    // traverse all attributes, get the data and set to m_<data>.
    if ( parent->hasAttributes()) {
	    DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
	    for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	        // get attribute name
	        char *name = XMLString::transcode(pAttributeNode->getName());
	        char *value = XMLString::transcode(pAttributeNode->getValue());
	        if (!strcmp(name, "Chassis")){
                m_chassis = atoi(value);
            } else if (!strcmp(name, "Slot")){
		        m_slot = atoi(value);
	        } else if ( !strcmp(name,"Name")) {
	            m_name = value;
	        } else if ( !strcmp(name, "Version")) {
		        m_version = value;
            } else if ( !strcmp(name, "Revision")) {
		        m_revision = value;
            } else if ( !strcmp(name, "VendorID")) {
		        m_vendorID = value;
            } else if ( !strcmp(name, "DeviceID")) {
		        m_deviceID = value;
	        } else if ( !strcmp(name,"PartNo")) {
	            m_partNo = value;
            } else if ( !strcmp(name, "Sequence")) {
		        m_sequence = atoi(value);
            }
	        XMLString::release(&name);
	        XMLString::release(&value);
        }	
    }
    // child node, actually these is only one child
    DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){
        char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
        CSCCmdResult *result = nodeFactory->getObject(name);
        if (dynamic_cast <CSCCmdStringCollection *>(result) != 0) {
            result->unmarshal((DOMElement *)child);
            m_FPGA_Rev = (CSCCmdStringCollection *) result;    
        }
        XMLString::release(&name);
    }

}

void CSCCmdTestHeadInfo::copyData(const CSCCmdTestHeadInfo &inData)
{
	m_chassis = inData.getChassis();
	m_slot = inData.getSlot();
    m_name = inData.getName();
    m_version = inData.getVersion();
    m_revision = inData.getRevision();
    m_vendorID = inData.getVendorID();
    m_deviceID = inData.getDeviceID();
    m_partNo = inData.getPartNo();
    m_sequence = inData.getSequence();
    m_FPGA_Rev = inData.getFPGA_Rev();
}



CSCCmdTestHeadInfo &CSCCmdTestHeadInfo::operator=(const CSCCmdTestHeadInfo &inData)
{
	if ( &inData != this ) {
		copyData(inData);
	}
	return *this;
}
