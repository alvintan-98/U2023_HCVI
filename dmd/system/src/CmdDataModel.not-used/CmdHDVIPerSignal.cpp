#include "CmdHDVIPerSignal.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes


using namespace std;
using namespace CSC::DMD;

double	CSCCmdHDVIPerSignal::m_initValue = UNUSED_DOUBLE;


void CSCCmdHDVIPerSignal::init() 
{
	m_signal = 0;
    m_HDVIName.clear();
    m_patExecName.clear();
	m_stilOrder = 0;
    
	m_VISVForce = 0;
    m_VISVForceRange = 0;
    m_VISIForce = 0;
    m_VISIForceRange = 0;
    m_VISVClampHi = 0;
    m_VISVClampHiRange = 0;
    m_VISVClampLo = 0;
    m_VISVClampLoRange = 0;
    m_VISIClampSrc = 0;
    m_VISIClampSrcRange = 0;
    m_VISIClampSink = 0;
    m_VISIClampSinkRange = 0;
	m_VISVLimitHi = 0;
	m_VISVLimitHiRange = 0;
	m_VISVLimitLo = 0;
	m_VISVLimitLoRange = 0;
	m_VISILimitHi = 0;
	m_VISILimitHiRange = 0;
	m_VISILimitLo = 0;
	m_VISILimitLoRange = 0;
	m_VISClockFreq = 0;
	m_VISSampleAvgCount = 0;
	
    m_PASVForce = 0;
    m_PASVForceRange = 0;
    m_PASClockFreq = 0;

	m_sigMode = CSC::DMD::HDVI_VIS;
    m_stilMap.clear();
}

CSCCmdHDVIPerSignal::CSCCmdHDVIPerSignal()
{
    init();
}

CSCCmdHDVIPerSignal::~CSCCmdHDVIPerSignal()
{
	delete m_signal;
    delete m_VISVForce;
    delete m_VISVForceRange;
    delete m_VISIForce;
    delete m_VISIForceRange;
    delete m_VISVClampHi;
    delete m_VISVClampHiRange;
    delete m_VISVClampLo;
    delete m_VISVClampLoRange;
    delete m_VISIClampSrc;
    delete m_VISIClampSrcRange;
    delete m_VISIClampSink;
    delete m_VISIClampSinkRange;
	delete m_VISVLimitHi;
	delete m_VISVLimitHiRange ;
	delete m_VISVLimitLo;
	delete m_VISVLimitLoRange;
	delete m_VISILimitHi;
	delete m_VISILimitHiRange;
	delete m_VISILimitLo;
	delete m_VISILimitLoRange;
	delete m_VISClockFreq;
	delete m_VISSampleAvgCount;

	for (std::map<CSC::DMD::CSCHDVIAlarmCond, CSCCmdValueSiteMap*>::const_iterator
		pos = m_VISAlarmLimit.begin(); pos != m_VISAlarmLimit.end(); ++pos) {		
		delete pos->second;
	}
	m_VISAlarmLimit.clear();
    
    delete m_PASClockFreq;
    delete m_PASVForce;
    delete m_PASVForceRange;
    m_stilMap.clear();
}

void CSCCmdHDVIPerSignal::marshal(DOMElement *elem)
{
    #define MARSHAL_VALUE(value)  \
        string name = nodeFactory->getObjName(value->getObjType()); \
        DOMElement * subelem = doc->createElement(X(name.c_str()));\
        elem->appendChild(subelem);\
        value->marshal(subelem); 
    
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    CSCCmdResult::marshal(elem);

    if ( !m_HDVIName.empty()) {
        elem->setAttribute(X("HDVI"), X(m_HDVIName.c_str()));
    }
    
	if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    
	char data[256];
	ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));
    
	ltoStr(m_sigMode, data);
    elem->setAttribute(X("Mode"), X(data));

	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_signal ) {
        MARSHAL_VALUE(m_signal)
    }
	if ( m_VISVForce ) {
        MARSHAL_VALUE(m_VISVForce)
    }
    if ( m_VISVForceRange ) {
        MARSHAL_VALUE(m_VISVForceRange)
    }
    if (m_VISIForce) {
        MARSHAL_VALUE(m_VISIForce)
    }
    if (m_VISIForceRange) {
        MARSHAL_VALUE(m_VISIForceRange)
    }
    if (m_VISVClampHi) {
        MARSHAL_VALUE(m_VISVClampHi)
    }
	if (m_VISVClampHiRange) {
        MARSHAL_VALUE(m_VISVClampHiRange)
    }
	if (m_VISVClampLo) {
        MARSHAL_VALUE(m_VISVClampLo)
    }
	if (m_VISVClampLoRange) {
        MARSHAL_VALUE(m_VISVClampLoRange)
    }
    if ( m_VISIClampSrc ) {
        MARSHAL_VALUE(m_VISIClampSrc);
    }
    if ( m_VISIClampSrcRange ) {
        MARSHAL_VALUE(m_VISIClampSrcRange);
    }
    if ( m_VISIClampSink ) {
        MARSHAL_VALUE(m_VISIClampSink);
    }
    if ( m_VISIClampSinkRange ) {
        MARSHAL_VALUE(m_VISIClampSinkRange);
    }
    if ( m_VISVLimitHi ) {
        MARSHAL_VALUE(m_VISVLimitHi);
    }
    if ( m_VISVLimitHiRange ) {
        MARSHAL_VALUE(m_VISVLimitHiRange);
    }
    if ( m_VISVLimitLo ) {
        MARSHAL_VALUE(m_VISVLimitLo);
    }
    if ( m_VISVLimitLoRange ) {
        MARSHAL_VALUE(m_VISVLimitLoRange);
    }
    if ( m_VISILimitHi ) {
        MARSHAL_VALUE(m_VISILimitHi);
    }
    if ( m_VISILimitHiRange ) {
        MARSHAL_VALUE(m_VISILimitHiRange);
    }
    if ( m_VISILimitLo ) {
        MARSHAL_VALUE(m_VISILimitLo);
    }
    if ( m_VISILimitLoRange ) {
        MARSHAL_VALUE(m_VISILimitLoRange);
    }
    if (m_VISClockFreq) {
        MARSHAL_VALUE(m_VISClockFreq)
    }
    if ( m_VISSampleAvgCount ) {
        MARSHAL_VALUE(m_VISSampleAvgCount);
    }

	if (m_PASClockFreq) {
        MARSHAL_VALUE(m_PASClockFreq)
    }
    if ( m_PASVForce ) {
        MARSHAL_VALUE(m_PASVForce);
    }
    if ( m_PASVForceRange ) {
        MARSHAL_VALUE(m_PASVForceRange);
    }

}

void CSCCmdHDVIPerSignal::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(elem);
    if ( elem->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = elem->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	        char *name = XMLString::transcode(pAttributeNode->getName());
	        char *value = XMLString::transcode(pAttributeNode->getValue());
            
			if ( !strcmp(name, "HDVI")) {
                m_HDVIName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
	        else if (!strcmp(name, "StilOrder")) {
		        m_stilOrder = atoi(value);
	        }
            else if ( !strcmp(name, "Mode")) {
                m_sigMode = (CSC::DMD::CSCHDVIMode)atoi(value);
            } 
	        XMLString::release(&name);
	        XMLString::release(&value);
	    }
    }
            
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMNode *subchild;
    for (subchild = elem->getFirstChild(); subchild != 0;
        subchild=subchild->getNextSibling()){
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        DOMElement *subelem = (DOMElement *)subchild; 
        char * name = XMLString::transcode(subelem->getTagName()); 
        CSCCmdResult *param = nodeFactory->getObject(name); 
        if ( param == 0 ) { 
            CSCErrorCmdInvalidParamException e("CSCCmdHDVIPerSignal::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdHDVIPerSignal:", name,"eXMLObjectType"); 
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
                case cscCmdData::CSC_VIS_VFORCE :
                        m_VISVForce = value;
                        break;
                case cscCmdData::CSC_VIS_VFORCE_RNG:
                        m_VISVForceRange = value;
                        break;
                case cscCmdData::CSC_VIS_IFORCE:
                        m_VISIForce= value;
                        break;
                case cscCmdData::CSC_VIS_IFORCE_RNG:
                        m_VISIForceRange = value;
                        break;
                case cscCmdData::CSC_VIS_VCLAMP_HI:
                        m_VISVClampHi = value;
                        break;
                case cscCmdData::CSC_VIS_VCLAMP_HI_RNG:
                        m_VISVClampHiRange = value;
                        break;
				case cscCmdData::CSC_VIS_VCLAMP_LO:
                        m_VISVClampLo = value;
                        break;
                case cscCmdData::CSC_VIS_VCLAMP_LO_RNG:
                        m_VISVClampLoRange = value;
                        break;
                case cscCmdData::CSC_VIS_ICLAMP_SRC:
                        m_VISIClampSrc = value;
                        break;
				case cscCmdData::CSC_VIS_ICLAMP_SRC_RNG:
                        m_VISIClampSrcRange = value;
                        break;
                case cscCmdData::CSC_VIS_ICLAMP_SINK:
                        m_VISIClampSink = value;
						break;
                case cscCmdData::CSC_VIS_ICLAMP_SINK_RNG:
                        m_VISIClampSinkRange = value;
                        break;            
				case cscCmdData::CSC_VIS_VLIMIT_HI:
                        m_VISVLimitHi = value;
                        break;
               case cscCmdData::CSC_VIS_VLIMIT_HI_RNG:
                        m_VISVLimitHiRange = value;
                        break;
				case cscCmdData::CSC_VIS_VLIMIT_LO:
                        m_VISVLimitLo = value;
                        break;
               case cscCmdData::CSC_VIS_VLIMIT_LO_RNG:
                        m_VISVLimitLoRange = value;
                        break;
				case cscCmdData::CSC_VIS_ILIMIT_HI:
                        m_VISILimitHi = value;
                        break;
               case cscCmdData::CSC_VIS_ILIMIT_HI_RNG:
                        m_VISILimitHiRange = value;
                        break;
				case cscCmdData::CSC_VIS_ILIMIT_LO:
                        m_VISILimitLo = value;
                        break;
               case cscCmdData::CSC_VIS_ILIMIT_LO_RNG:
                        m_VISILimitLoRange = value;
                        break;
                case cscCmdData::CSC_VIS_CLOCK_FREQ:
                        m_VISClockFreq= value;
                        break;
                case cscCmdData::CSC_VIS_SAMPLE_AVG_COUNT:
                        m_VISSampleAvgCount= value;
                        break;
                case cscCmdData::CSC_PAS_VFORCE:
                        m_PASVForce = value;
                        break;
                case cscCmdData::CSC_PAS_VFORCE_RNG:
                        m_PASVForceRange = value;
                        break;
				case cscCmdData::CSC_PAS_CLOCK_FREQ:
                        m_PASClockFreq= value;
                        break;
                default:
                        break;
                }
        }
        XMLString::release(&name);
    }
}

bool CSCCmdHDVIPerSignal::isMatch(CSCCmdHDVIPerSignal *HDVI)
{
    CSCCmdValueSiteMap *value, *range;
    if (m_VISVForce) {
        HDVI->getVISVForce(value, range);
        if ( !value || (m_VISVForce->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISVForceRange || ( m_VISVForceRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISIForce) {
        HDVI->getVISIForce(value, range);
        if ( !value || (m_VISIForce->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISIForceRange || ( m_VISIForceRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    
	if (m_VISVClampHi) {
        HDVI->getVISVClampHi(value, range);
        if ( !value || (m_VISVClampHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISVClampHiRange || ( m_VISVClampHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISVClampLo) {
        HDVI->getVISVClampLo(value, range);
        if ( !value || (m_VISVClampLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISVClampLoRange || ( m_VISVClampLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }

    if (m_VISIClampSrc) {
        HDVI->getVISIClampSrc(value, range);
        if ( !value || (m_VISIClampSrc->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISIClampSrcRange || ( m_VISIClampSrcRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISIClampSink) {
        HDVI->getVISIClampSink(value, range);
        if ( !value || (m_VISIClampSink->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISIClampSinkRange || ( m_VISIClampSinkRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    
    if (m_VISVLimitHi) {
        HDVI->getVISVLimitHi(value, range);
        if ( !value || (m_VISVLimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISVLimitHiRange || ( m_VISVLimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISVLimitLo) {
        HDVI->getVISVLimitLo(value, range);
        if ( !value || (m_VISVLimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISVLimitLoRange || ( m_VISVLimitLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISILimitHi) {
        HDVI->getVISILimitHi(value, range);
        if ( !value || (m_VISILimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISILimitHiRange || ( m_VISILimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_VISILimitLo) {
        HDVI->getVISILimitLo(value, range);
        if ( !value || (m_VISILimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_VISILimitLoRange || ( m_VISILimitLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }

    if (m_VISClockFreq) {
        HDVI->getVISClockFreq(value);
        if ( !value || (m_VISClockFreq->getExpr() != value->getExpr())) {
            return false;
        }
    }

    if (m_VISSampleAvgCount) {
        HDVI->getVISSampleAvgCount(value);
        if ( !value || (m_VISSampleAvgCount->getExpr() != value->getExpr())) {
            return false;
        }
    }

    if (m_PASVForce) {
        HDVI->getPASVForce(value, range);
        if ( !value || (m_PASVForce->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_PASVForceRange || ( m_PASVForceRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_PASClockFreq) {
        HDVI->getPASClockFreq(value);
        if ( !value || (m_PASClockFreq->getExpr() != value->getExpr())) {
            return false;
        }
    }

    return true;
}

std::string CSCCmdHDVIPerSignal::toSTILString() const
{
    ostringstream ostr;
    ostr << CSCCmdResult::m_tabSpace;
    ostr << CSC::STIL::quoteName(m_signal->getName()) << " {" << endl;
    map<int, CSCCmdValueSiteMap *>::const_iterator pos;
    for (pos = m_stilMap.begin(); pos != m_stilMap.end(); ++pos) {
        switch (pos->second->getValueType()) {
            case cscCmdData::CSC_VIS_VFORCE:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISVForce '" << m_VISVForce->getExpr() << "', '" << m_VISVForceRange->getExpr() << "';" << endl;
               break;
            case cscCmdData::CSC_VIS_IFORCE:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISIForce '" << m_VISIForce->getExpr() << "', '" << m_VISIForceRange->getExpr() << "';" << endl;
               break;
            case cscCmdData::CSC_VIS_VCLAMP_HI:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISVClampHi '" << m_VISVClampHi->getExpr() << "', '" << m_VISVClampHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_VCLAMP_LO:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISVClampLo '" << m_VISVClampLo->getExpr() << "', '" << m_VISVClampLoRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_ICLAMP_SRC:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISIClampSrc '" << m_VISIClampSrc->getExpr() << "', '" << m_VISIClampSrcRange->getExpr() << "';" << endl;
                break; 
            case cscCmdData::CSC_VIS_ICLAMP_SINK:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISIClampSink '" << m_VISIClampSink->getExpr() << "', '" << m_VISIClampSinkRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_VLIMIT_HI:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISVLimitHi '" << m_VISVLimitHi->getExpr() << "', '" << m_VISVLimitHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_VLIMIT_LO:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISVLimitLo '" << m_VISVLimitLo->getExpr() << "', '" << m_VISVLimitLoRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_ILIMIT_HI:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISILimitHi '" << m_VISILimitHi->getExpr() << "', '" << m_VISILimitHiRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_ILIMIT_LO:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISILimitLo '" << m_VISILimitLo->getExpr() << "', '" << m_VISILimitLoRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIS_SAMPLE_AVG_COUNT:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVISSampleAvgCount '" << m_VISSampleAvgCount->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_PAS_CLOCK_FREQ:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserPASClockFreq '" << m_PASClockFreq->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_PAS_VFORCE:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserPASVForce '" << m_PASVForce->getExpr() << "', '" << m_PASVForceRange->getExpr() << "';" << endl;
                break;
            default: break;
        }
    }
    ostr << CSCCmdResult::m_tabSpace << "}" << endl;
	
    std::string stilStr = ostr.str();
    return stilStr;
}

void CSCCmdHDVIPerSignal::serialize(iostream& stream, bool bSave, void* pParam)
{
    #define SAVE_VALUE(stream, value)  \
        if (value) \
        { \
            writeStream(stream, true); \
            value->serialize(stream, true, pParam); \
        } \
        else \
        { \
            writeStream(stream, false); \
        }

    #define LOAD_VALUE(stream, value, _Type)  \
        { \
            bool bValid; \
            readStream(stream, bValid); \
            if (bValid) \
            { \
                if (!value) \
                { \
                    value = new _Type(); \
                } \
                value->serialize(stream, false, pParam); \
            } \
            else \
            { \
                if (value) \
                { \
                    delete value; \
                    value = 0; \
                } \
            } \
        }

    if (bSave)
    {
        writeStream(stream, m_HDVIName);
        writeStream(stream, m_patExecName);
        writeStream(stream, m_stilOrder);
        writeStream(stream, m_initValue);
        writeStream(stream, (csc::UINT32)m_sigMode);

		SAVE_VALUE(stream, m_VISVForce)
		SAVE_VALUE(stream, m_VISVForceRange)
		SAVE_VALUE(stream, m_VISIForce)
		SAVE_VALUE(stream, m_VISIForceRange)
		SAVE_VALUE(stream, m_VISVClampHi)
		SAVE_VALUE(stream, m_VISVClampHiRange)
		SAVE_VALUE(stream, m_VISVClampLo)
		SAVE_VALUE(stream, m_VISVClampLoRange)
		SAVE_VALUE(stream, m_VISIClampSrc)
		SAVE_VALUE(stream, m_VISIClampSrcRange)
		SAVE_VALUE(stream, m_VISIClampSink)
		SAVE_VALUE(stream, m_VISIClampSinkRange)
		SAVE_VALUE(stream, m_VISVLimitHi)
		SAVE_VALUE(stream, m_VISVLimitHiRange)
		SAVE_VALUE(stream, m_VISVLimitLo)
		SAVE_VALUE(stream, m_VISVLimitLoRange)
		SAVE_VALUE(stream, m_VISILimitHi)
		SAVE_VALUE(stream, m_VISILimitHiRange)
		SAVE_VALUE(stream, m_VISILimitLo)
		SAVE_VALUE(stream, m_VISILimitLoRange)
		SAVE_VALUE(stream, m_VISClockFreq)
		SAVE_VALUE(stream, m_VISSampleAvgCount)

		SAVE_VALUE(stream, m_PASVForce)
		SAVE_VALUE(stream, m_PASVForceRange)
		SAVE_VALUE(stream, m_PASClockFreq)

    }
    else
    {
        //clear();

        csc::UINT32 uiValue;
        readStream(stream, m_HDVIName);
        readStream(stream, m_patExecName);
        readStream(stream, m_stilOrder);
        readStream(stream, m_initValue);
	    readStream(stream, uiValue);
        m_sigMode = (CSC::DMD::CSCHDVIMode)uiValue;

		LOAD_VALUE(stream, m_signal, CSCCmdSignal)
		LOAD_VALUE(stream, m_VISVForce, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVForceRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIForce, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIForceRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVClampHi, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVClampHiRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVClampLo, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVClampLoRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIClampSrc, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIClampSrcRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIClampSink, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISIClampSinkRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVLimitHi, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVLimitHiRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVLimitLo, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISVLimitLoRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISILimitHi, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISILimitHiRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISILimitLo, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISILimitLoRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISClockFreq, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_VISSampleAvgCount, CSCCmdValueSiteMap)

		LOAD_VALUE(stream, m_PASVForce, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_PASVForceRange, CSCCmdValueSiteMap)
		LOAD_VALUE(stream, m_PASClockFreq, CSCCmdValueSiteMap)
    }
	
}

