#include "CmdDPSPerSignal.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;
using namespace CSC::DMD;

double	CSCCmdDPSPerSignal::m_initValue = UNUSED_DOUBLE;


CSCCmdDPSPerSignal::CSCCmdDPSPerSignal()
{
    m_signal = 0;
    m_limitHi = 0;
    m_limitLo = 0;
    m_ilimitHi = 0;
    m_ilimitLo = 0;
    m_vforce = 0;
    m_vforceRange = 0;
    m_iclamp = 0;
    m_iclampRange = 0;
    m_irange = 0;
    m_measVrange = 0;
    m_measFilter = 0;
    m_dpsName.clear();
    m_patExecName.clear();
    m_stilOrder = 0;
    m_stilMap.clear();
    m_measDelay = 0;
    m_measDuration = 0;
    m_measSample = 0;
    m_measIndex = 0;
}
CSCCmdDPSPerSignal::~CSCCmdDPSPerSignal()
{
	delete m_signal;
    delete m_limitHi;
    delete m_limitLo;
    delete m_ilimitHi;
    delete m_ilimitLo;
    delete m_irange;
    delete m_measVrange;
    delete m_vforce;
	delete m_vforceRange;
	delete m_iclamp;
	delete m_iclampRange;
	//
    delete m_measFilter;
    m_stilMap.clear();
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdDPSPerSignal::marshal(DOMElement *elem)
{
    #define MARSHAL_VALUE(value)  \
        string name = nodeFactory->getObjName(value->getObjType()); \
        DOMElement * subelem = doc->createElement(X(name.c_str()));\
        elem->appendChild(subelem);\
        value->marshal(subelem); 
    
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDPSPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);

    if ( !m_dpsName.empty()) {
        elem->setAttribute(X("DPS"), X(m_dpsName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    char data[256];
    ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));
    if ( m_measDelay) {
        ltoStr(m_measIndex, data);
        elem->setAttribute(X("MeasIndex"), X(data));
    }
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_signal ) {
        // create signal child node.
        // make sure the node name is same as the class name.
        // this is defined in node factory class.
        MARSHAL_VALUE(m_signal)
    }
    if ( m_limitHi ) {
        MARSHAL_VALUE(m_limitHi)
    }
    if ( m_ilimitHi ) {
        MARSHAL_VALUE(m_ilimitHi)
    }
    if (m_vforce) {
        MARSHAL_VALUE(m_vforce)
    }
    if (m_vforceRange) {
        MARSHAL_VALUE(m_vforceRange)
    }
    if (m_iclamp) {
        MARSHAL_VALUE(m_iclamp)
    }
	if (m_iclampRange) {
        MARSHAL_VALUE(m_iclampRange)
    }
	if (m_limitLo) {
        MARSHAL_VALUE(m_limitLo)
    }
	if (m_ilimitLo) {
        MARSHAL_VALUE(m_ilimitLo)
    }
    if ( m_irange ) {
        MARSHAL_VALUE(m_irange);
    }
    if ( m_measVrange ) {
        MARSHAL_VALUE(m_measVrange);
    }
    if ( m_measFilter ) {
        MARSHAL_VALUE(m_measFilter);
    }
    if (m_measDelay) {
        MARSHAL_VALUE(m_measDelay);
    }
    if (m_measDuration) {
        MARSHAL_VALUE(m_measDuration);
    }
    if (m_measSample) {
        MARSHAL_VALUE(m_measSample);
    }
}
void CSCCmdDPSPerSignal::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDPSPerSignal::marshal - Null pointer");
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
            if ( !strcmp(name, "DPS")) {
                m_dpsName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
	        else if (!strcmp(name, "StilOrder")) {
		        m_stilOrder = atoi(value);
	        }
	        else if (!strcmp(name, "MeasIndex")) {
		        m_measIndex = atoi(value);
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
            CSCErrorCmdInvalidParamException e("CSCCmdDPSPerSignal::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdDPSPerSignal:", name,"eXMLObjectType"); 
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
                case cscCmdData::CSC_LIMIT_HI :
                        m_limitHi = value;
                        break;
                case cscCmdData::CSC_ILIMIT_HI:
                        m_ilimitHi = value;
                        break;
                case cscCmdData::CSC_LIMIT_LO:
                        m_limitLo = value;
                        break;
                case cscCmdData::CSC_ILIMIT_LO:
                        m_ilimitLo = value;
                        break;
                case cscCmdData::CSC_VFORCE:
                        m_vforce = value;
                        break;
				case cscCmdData::CSC_VFORCE_RNG:
                        m_vforceRange = value;
                        break;
				case cscCmdData::CSC_ICLAMP:
                        m_iclamp = value;
                        break;
				case cscCmdData::CSC_ICLAMP_RNG:
                        m_iclampRange = value;
                        break;
                case cscCmdData::CSC_CURRENT_RNG:
                        m_irange = value;
                        break;
                case cscCmdData::CSC_MEAS_V_RNG:
                        m_measVrange = value;
                        break;
                case cscCmdData::CSC_MEAS_FILTER:
                        m_measFilter = value;
                        break;
                case cscCmdData::CSC_MEAS_DELAY:
                        m_measDelay = value;
                        break;
                case cscCmdData::CSC_MEAS_DURATION:
                        m_measDuration = value;
                        break;
                case cscCmdData::CSC_MEAS_SAMPLE_COUNT:
                        m_measSample = value;
                        break;
                default:
                        break;
                }
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdDPSPerSignal::isMatch(CSCCmdDPSPerSignal *DPS)
{
    CSCCmdValueSiteMap *value, *range, *delay, *duration, *sample;
    unsigned int index;
    if (m_limitHi) {
        DPS->getLimitHi(value);
        if ( !value || (m_limitHi->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if (m_limitLo) {
        DPS->getLimitLo(value);
        if ( !value || (m_limitLo->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if (m_ilimitHi) {
        DPS->getIlimitHi(value);
        if ( !value || (m_ilimitHi->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if (m_ilimitLo) {
        DPS->getIlimitLo(value);
        if ( !value || (m_ilimitLo->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if ( m_irange) {
        DPS->getIrange(value);
        if ( !value || (m_irange->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if ( m_measVrange) {
        DPS->getMeasVrange(value);
        if ( !value || (m_measVrange->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if (m_iclamp) {
        DPS->getIclamp(value, range);
        if ( !value || (m_iclamp->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_iclampRange || ( m_iclampRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_vforce) {
        DPS->getVforce(value, range);
        if ( !value || (m_vforce->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_vforceRange || ( m_vforceRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if ( m_measFilter) {
        DPS->getMeasFilter(value);
        if ( !value || (m_measFilter->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if ( m_measDelay) {
        DPS->getMeasParam(index, delay, duration, sample);
        if (m_measIndex != index)  { 
            return false;
        }
        if ( !delay || (m_measDelay->getExpr() != delay->getExpr())) {
            return false;
        }
        if ( !duration || (m_measDuration->getExpr() != duration->getExpr())) {
            return false;
        }
        if ( !sample || (m_measSample->getExpr() != sample->getExpr())) {
            return false;
        }
    }


    return true;
}

std::string CSCCmdDPSPerSignal::toSTILString()const
{
    ostringstream ostr;
    ostr << CSCCmdResult::m_tabSpace;
    ostr << CSC::STIL::quoteName(m_signal->getName()) << " {" << endl;
    map<int, CSCCmdValueSiteMap *>::const_iterator pos;
    for (pos = m_stilMap.begin(); pos != m_stilMap.end(); ++pos) {
        switch (pos->second->getValueType()) {
            case cscCmdData::CSC_LIMIT_HI:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserLimitHi '" << m_limitHi->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_LIMIT_LO:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserLimitLo '" << m_limitLo->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_ICLAMP:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserIClamp '" << m_iclamp->getExpr() << "', '" << m_iclampRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VFORCE: 
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserVForce '" << m_vforce->getExpr() << "', '" << m_vforceRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_CURRENT_RNG:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserIRange '" << m_irange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_V_RNG:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserMeasVRange '" << m_measVrange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_FILTER:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr <<  "UserMeasFilter '" << m_measFilter->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_DELAY:
		ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                char data[2];
                ltoStr(m_measIndex, data);  
		ostr <<  "UserMeasParam " << data << ", '" << m_measDelay->getExpr() << "', '"  <<  m_measDuration->getExpr() << "', '" <<  m_measSample->getExpr() << "';" << endl;
                break;
            default:
                break;
	}
    }
    ostr << CSCCmdResult::m_tabSpace << "}" << endl;
    std::string stilStr = ostr.str();
    return stilStr;
}


