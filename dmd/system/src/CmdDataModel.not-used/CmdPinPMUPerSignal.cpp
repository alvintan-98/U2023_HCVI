#include "CmdPinPMUPerSignal.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;
using namespace CSC::DMD;

double	CSCCmdPinPMUPerSignal::m_initValue = UNUSED_DOUBLE;


CSCCmdPinPMUPerSignal::CSCCmdPinPMUPerSignal()
{
    m_signal = 0;
    m_vlimitHi = 0;
    m_vlimitLo = 0;
    m_ilimitHi = 0;
    m_ilimitLo = 0;
    m_vforce = 0;
    m_iforce = 0;
    m_vclampHi = 0;
    m_vclampLo = 0;
    m_vlimitHiRange = 0;
    m_vlimitLoRange = 0;
    m_ilimitHiRange = 0;
    m_ilimitLoRange = 0;
    m_vforceRange = 0;
    m_iforceRange = 0;
    m_vclampHiRange = 0;
    m_vclampLoRange = 0;
    m_forceMode = UNKNOWN_FORCEMODE;
    m_pinPmuName.clear();
    m_patExecName.clear();
	m_stilOrder = 0;
    m_stilMap.clear();
}
CSCCmdPinPMUPerSignal::~CSCCmdPinPMUPerSignal()
{
	delete m_signal;
    delete m_vlimitHi;
    delete m_vlimitLo;
    delete m_ilimitHi;
    delete m_ilimitLo;
    delete m_vforce;
    delete m_iforce;
    delete m_vclampHi;
    delete m_vclampLo;
    delete m_vlimitHiRange;
    delete m_vlimitLoRange;
    delete m_ilimitHiRange;
    delete m_ilimitLoRange;
    delete m_vforceRange;
    delete m_iforceRange;
    delete m_vclampHiRange;
    delete m_vclampLoRange;
    m_stilMap.clear();
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdPinPMUPerSignal::marshal(DOMElement *elem)
{
    #define MARSHAL_VALUE(value)  \
        string name = nodeFactory->getObjName(value->getObjType()); \
        DOMElement * subelem = doc->createElement(X(name.c_str()));\
        elem->appendChild(subelem);\
        value->marshal(subelem); 
    
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPinPMUPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);

    if ( !m_pinPmuName.empty()) {
        elem->setAttribute(X("PinPMU"), X(m_pinPmuName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    char data[256];
    ltoStr(m_forceMode, data);
    elem->setAttribute(X("ForceMode"), X(data));
    ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_signal ) {
        // create signal child node.
        // make sure the node name is same as the class name.
        // this is defined in node factory class.
        MARSHAL_VALUE(m_signal)
    }
    if ( m_vlimitHi ) {
        MARSHAL_VALUE(m_vlimitHi)
    }
    if ( m_vlimitLo ) {
        MARSHAL_VALUE(m_vlimitLo)
    }
    if (m_ilimitHi) {
        MARSHAL_VALUE(m_ilimitHi)
    }
    if (m_ilimitLo) {
        MARSHAL_VALUE(m_ilimitLo)
    }
    if (m_vforce) {
        MARSHAL_VALUE(m_vforce)
    }
	if (m_iforce) {
        MARSHAL_VALUE(m_iforce)
    }
	if (m_vclampHi) {
        MARSHAL_VALUE(m_vclampHi)
    }
	if (m_vclampLo) {
        MARSHAL_VALUE(m_vclampLo)
    }
    if ( m_vlimitHiRange ) {
        MARSHAL_VALUE(m_vlimitHiRange);
    }
    if ( m_vlimitLoRange ) {
        MARSHAL_VALUE(m_vlimitLoRange);
    }
    if ( m_ilimitHiRange ) {
        MARSHAL_VALUE(m_ilimitHiRange);
    }
    if ( m_ilimitLoRange ) {
        MARSHAL_VALUE(m_ilimitLoRange);
    }
    if ( m_vforceRange ) {
        MARSHAL_VALUE(m_vforceRange);
    }
    if ( m_iforceRange) {
        MARSHAL_VALUE( m_iforceRange);
    }
    if ( m_vclampHiRange ) {
        MARSHAL_VALUE(m_vclampHiRange);
    }
    if ( m_vclampLoRange ) {
        MARSHAL_VALUE(m_vclampLoRange);
    }
}
void CSCCmdPinPMUPerSignal::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPinPMUPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(elem);
    if ( elem->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = elem->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	      // get attribute name
	        char *name = XMLString::transcode(pAttributeNode->getName());
	        char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "PinPMU")) {
                m_pinPmuName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
	        else if (!strcmp(name, "ForceMode")) {
		        m_forceMode = (CSC::DMD::CSCForceMode ) strtod(value,0);
	        }
	        else if (!strcmp(name, "StilOrder")) {
		        m_stilOrder = atoi(value);
	        }
	        XMLString::release(&name);
	        XMLString::release(&value);
	    }
    }
            
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMNode *subchild;
    for (subchild = elem->getFirstChild(); subchild != 0;
        subchild=subchild->getNextSibling()){
        // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        DOMElement *subelem = (DOMElement *)subchild; 
        char * name = XMLString::transcode(subelem->getTagName()); 
        CSCCmdResult *param = nodeFactory->getObject(name); 
        if ( param == 0 ) { 
            CSCErrorCmdInvalidParamException e("CSCCmdPinPMUPerSignal::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdPinPMUPerSignal:", name,"eXMLObjectType"); 
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        CSCCmdSignal *signal;
        CSCCmdValueSiteMap *value;
        if ( (signal = dynamic_cast<CSCCmdSignal *>(param)) != 0 ) {
            m_signal = signal;
        }
        else if ( (value = dynamic_cast<CSCCmdValueSiteMap *>(param)) != 0) { 
                switch ( value->getValueType()) {
                case cscCmdData::CSC_VLIMIT_HI :
                        m_vlimitHi = value;
                        break;
                case cscCmdData::CSC_VLIMIT_HI_RNG:
                        m_vlimitHiRange = value;
                        break;
                case cscCmdData::CSC_VLIMIT_LO:
                        m_vlimitLo = value;
                        break;
                case cscCmdData::CSC_VLIMIT_LO_RNG:
                        m_vlimitLoRange = value;
                        break;
                case cscCmdData::CSC_ILIMIT_HI:
                        m_ilimitHi = value;
                        break;
                case cscCmdData::CSC_ILIMIT_HI_RNG:
                        m_ilimitHiRange = value;
                        break;
                case cscCmdData::CSC_ILIMIT_LO:
                        m_ilimitLo = value;
                        break;
                case cscCmdData::CSC_ILIMIT_LO_RNG:
                        m_ilimitLoRange = value;
                        break;
		case cscCmdData::CSC_VFORCE:
                        m_vforce = value;
                        break;
                case cscCmdData::CSC_VFORCE_RNG:
                        m_vforceRange = value;
                        break;
		case cscCmdData::CSC_IFORCE:
                        m_iforce = value;
                        break;
                case cscCmdData::CSC_IFORCE_RNG:
                        m_iforceRange = value;
                        break;
		case cscCmdData::CSC_VCLAMP_HI:
                        m_vclampHi = value;
                        break;
                case cscCmdData::CSC_VCLAMP_LO:
                        m_vclampLo = value;
                        break;
                case cscCmdData::CSC_VCLAMP_HI_RNG:
                        m_vclampHiRange = value;
                        break;
                case cscCmdData::CSC_VCLAMP_LO_RNG:
                        m_vclampLoRange = value;
                        break;
                default:
                        break;
                }
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdPinPMUPerSignal::isMatch(CSCCmdPinPMUPerSignal *PinPMU)
{
    CSCCmdValueSiteMap *value, *range;
    if (m_vlimitHi) {
        PinPMU->getVlimitHi(value, range);
        if ( !value || (m_vlimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_vlimitHiRange || ( m_vlimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        } 
    }
    if (m_vlimitLo) {
        PinPMU->getVlimitLo(value, range);
        if ( !value || (m_vlimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_vlimitLoRange || ( m_vlimitLoRange->getExpr() != range->getExpr()) ) {
            return false;
        }
    }

    if (m_ilimitHi) {
        PinPMU->getIlimitHi(value, range);
        if ( !value || (m_ilimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_ilimitHiRange || ( m_ilimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_ilimitLo) {
        PinPMU->getIlimitLo(value, range);
        if ( !value || (m_ilimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_ilimitLoRange || ( m_ilimitLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }

    if (m_vforce) { 
        PinPMU->getVforce(value, range); 
        if (!value || ( m_vforce->getExpr() != value->getExpr())) { 
            return false; 
        }
        if (!range || ( m_vforceRange->getExpr() != range->getExpr())) {
            return false;
        }
    }
    if (m_iforce) {
        PinPMU->getIforce(value, range);
        if (!value || ( m_iforce->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || ( m_iforceRange->getExpr() != range->getExpr())) {
            return false;
        }
    }    
	if (m_vclampHi) { 
        PinPMU->getVclampHi(value, range); 
        if ( !value || (m_vclampHi->getExpr() != value->getExpr())) { 
            return false; 
        }
        if (!range || ( m_vclampHiRange->getExpr() != range->getExpr())) {
            return false;
        }

    }
    if (m_vclampLo) {
        PinPMU->getVclampLo(value, range);
        if ( !value || (m_vclampLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || ( m_vclampLoRange->getExpr() != range->getExpr())) {
            return false;
        }
                                                                                
    }    
    return true;
}

std::string CSCCmdPinPMUPerSignal::toSTILString()const
{
    ostringstream ostr;
    ostr << CSCCmdResult::m_tabSpace;
    ostr << CSC::STIL::quoteName(m_signal->getName()) << " {" << endl;
    map<int, CSCCmdValueSiteMap *>::const_iterator pos; 
    for (pos = m_stilMap.begin(); pos != m_stilMap.end(); ++pos) { 
        switch (pos->second->getValueType()) {
            case cscCmdData::CSC_VLIMIT_HI :
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserVLimitHi '" << m_vlimitHi->getExpr() << "', '" << m_vlimitHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VLIMIT_LO:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserVLimitLo '" << m_vlimitLo->getExpr() << "', '" << m_vlimitLoRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_ILIMIT_HI:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserILimitHi '" << m_ilimitHi->getExpr() << "', '" << m_ilimitHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_ILIMIT_LO:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserILimitLo '" << m_ilimitLo->getExpr() << "', '" << m_ilimitLoRange->getExpr() << "';" << endl;
                break;
	    case cscCmdData::CSC_VFORCE:
	        ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
	        ostr <<  "UserVForce '" << m_vforce->getExpr() << "', '" << m_vforceRange->getExpr() << "';" << endl;
                break;
	    case cscCmdData::CSC_IFORCE:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserIForce '" << m_iforce->getExpr() << "', '" << m_iforceRange->getExpr() << "';" << endl;
                break;
	    case cscCmdData::CSC_VCLAMP_HI:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserVClampHi '" << m_vclampHi->getExpr() << "', '" << m_vclampHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VCLAMP_LO:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserVClampLo '" << m_vclampLo->getExpr() << "', '" << m_vclampLoRange->getExpr() << "';" << endl;
                break;
            default:
                break;
          }
    }
    ostr << CSCCmdResult::m_tabSpace << "}" << endl;
    std::string stilStr = ostr.str();
    return stilStr;
}



