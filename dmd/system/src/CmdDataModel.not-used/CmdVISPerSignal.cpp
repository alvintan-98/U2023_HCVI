#include "CmdVISPerSignal.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;
using namespace CSC::DMD;

double	CSCCmdVISPerSignal::m_initValue = UNUSED_DOUBLE;


CSCCmdVISPerSignal::CSCCmdVISPerSignal()
{
    m_signal = 0;
    m_visName.clear();
    m_patExecName.clear();
	m_stilOrder = 0;
    m_vlimitHi = 0;
    m_vlimitHiRange = 0;
    m_vlimitLo = 0;
    m_vlimitLoRange = 0;
    m_ilimitHi = 0;
    m_ilimitHiRange = 0;
    m_ilimitLo = 0;
    m_ilimitLoRange = 0;
    m_voltage = 0;
    m_voltageRange = 0;
    m_current = 0;
    m_currentRange = 0;
    m_limitHi = 0;
    m_limitLo = 0;
    m_vgateDelay = 0;
    m_vgateDuration = 0;
    m_vgateMode = TIMER_NOCHANGE;
    m_igateDelay = 0;
    m_igateDuration = 0;
    m_igateMode = TIMER_NOCHANGE;
    m_mgateDelay = 0;
    m_mgateDuration = 0;
    m_mgateMode = TIMER_NOCHANGE;
    m_ogateHiDelay = 0;
    m_ogateHiDuration = 0;
    m_ogateHiMode = TIMER_NOCHANGE;
    m_ogateLoDelay = 0;
    m_ogateLoDuration = 0;
    m_ogateLoMode = TIMER_NOCHANGE;
    m_generatorDelay = 0;
    m_generatorDuration = 0;
    m_generatorMode = TIMER_NOCHANGE;
    m_measPeriodic = 0;
    m_measDelay = 0;
    m_measFreq = 0;
    m_pcurrent = 0;
    m_ncurrent = 0;
    m_ibipolarRange = 0;
    m_measSampleCount = 0;
    m_diffVmeasRange = 0;
    m_measSampleMode = SAMPLE_AVERAGE;
    m_stilMap.clear();
}
CSCCmdVISPerSignal::~CSCCmdVISPerSignal()
{
	delete m_signal;
    delete m_vlimitHi;
    delete m_vlimitHiRange;
    delete m_vlimitLo;
    delete m_vlimitLoRange;
    delete m_ilimitHi;
    delete m_ilimitHiRange;
    delete m_ilimitLo;
    delete m_ilimitLoRange;
    delete m_voltage;
    delete m_voltageRange;
    delete m_current;
    delete m_currentRange;
    delete m_limitHi;
    delete m_limitLo;
    delete m_vgateDelay;
    delete m_vgateDuration;
    delete m_igateDelay;
    delete m_igateDuration;
    delete m_mgateDelay;
    delete m_mgateDuration;
    delete m_ogateHiDelay;
    delete m_ogateHiDuration;
    delete m_ogateLoDelay;
    delete m_ogateLoDuration;
    delete m_generatorDelay;
    delete m_generatorDuration;
    delete m_measPeriodic;
    delete m_measDelay;
    delete m_measFreq;
    delete m_pcurrent;
    delete m_ncurrent;
    delete m_ibipolarRange;
    delete m_measSampleCount;
    delete m_diffVmeasRange;
    m_stilMap.clear();
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdVISPerSignal::marshal(DOMElement *elem)
{
    #define MARSHAL_VALUE(value)  \
        string name = nodeFactory->getObjName(value->getObjType()); \
        DOMElement * subelem = doc->createElement(X(name.c_str()));\
        elem->appendChild(subelem);\
        value->marshal(subelem); 
    
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdVISPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);

    if ( !m_visName.empty()) {
        elem->setAttribute(X("VIS"), X(m_visName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    char data[256];
    if ( m_vgateMode != TIMER_NOCHANGE) {
        ltoStr(m_vgateMode, data);
        elem->setAttribute(X("VgateMode"), X(data));
    }
    if ( m_mgateMode != TIMER_NOCHANGE) {
        ltoStr(m_mgateMode, data);
        elem->setAttribute(X("MgateMode"), X(data));
    }
    if ( m_igateMode != TIMER_NOCHANGE) {
        ltoStr(m_igateMode, data);
        elem->setAttribute(X("IgateMode"), X(data));
    }
    if ( m_ogateHiMode != TIMER_NOCHANGE) {
        ltoStr(m_ogateHiMode, data);
        elem->setAttribute(X("OgateHiMode"), X(data));
    }
    if ( m_ogateLoMode != TIMER_NOCHANGE) {
        ltoStr(m_ogateLoMode, data);
        elem->setAttribute(X("OgateLoMode"), X(data));
    }
    if ( m_generatorMode != TIMER_NOCHANGE) {
        ltoStr(m_generatorMode, data);
        elem->setAttribute(X("GeneratorMode"), X(data));
    }
    if ( m_measSampleMode != SAMPLE_AVERAGE) {
        ltoStr(m_measSampleMode, data);
        elem->setAttribute(X("MeasSampleMode"), X(data));
    }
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
    if ( m_vlimitHiRange ) {
        MARSHAL_VALUE(m_vlimitHiRange)
    }
    if (m_vlimitLo) {
        MARSHAL_VALUE(m_vlimitLo)
    }
    if (m_vlimitLoRange) {
        MARSHAL_VALUE(m_vlimitLoRange)
    }
    if (m_ilimitHi) {
        MARSHAL_VALUE(m_ilimitHi)
    }
	if (m_ilimitHiRange) {
        MARSHAL_VALUE(m_ilimitHiRange)
    }
	if (m_ilimitLo) {
        MARSHAL_VALUE(m_ilimitLo)
    }
	if (m_ilimitLoRange) {
        MARSHAL_VALUE(m_ilimitLoRange)
    }
    if ( m_voltage ) {
        MARSHAL_VALUE(m_voltage);
    }
    if ( m_voltageRange ) {
        MARSHAL_VALUE(m_voltageRange);
    }
    if ( m_current ) {
        MARSHAL_VALUE(m_current);
    }
    if ( m_currentRange ) {
        MARSHAL_VALUE(m_currentRange);
    }
    if (m_limitHi) {
        MARSHAL_VALUE(m_limitHi)
    }
    if (m_limitLo) {
        MARSHAL_VALUE(m_limitLo)
    }
    if ( m_vgateDelay ) {
        MARSHAL_VALUE(m_vgateDelay);
    }
    if ( m_vgateDuration ) {
        MARSHAL_VALUE(m_vgateDuration);
    }
    if ( m_igateDelay ) {
        MARSHAL_VALUE(m_igateDelay);
    }
    if ( m_igateDuration ) {
        MARSHAL_VALUE(m_igateDuration);
    }
    if ( m_mgateDelay ) {
        MARSHAL_VALUE(m_mgateDelay);
    }
    if ( m_mgateDuration ) {
        MARSHAL_VALUE(m_mgateDuration);
    }
    if ( m_ogateHiDelay ) {
        MARSHAL_VALUE(m_ogateHiDelay);
    }
    if ( m_ogateHiDuration ) {
        MARSHAL_VALUE(m_ogateHiDuration);
    }
    if ( m_ogateLoDelay ) {
        MARSHAL_VALUE(m_ogateLoDelay);
    }
    if ( m_ogateLoDuration ) {
        MARSHAL_VALUE(m_ogateLoDuration);
    }
    if ( m_generatorDelay ) {
        MARSHAL_VALUE(m_generatorDelay);
    }
    if ( m_generatorDuration ) {
        MARSHAL_VALUE(m_generatorDuration);
    }
    if ( m_measPeriodic) {
        MARSHAL_VALUE(m_measPeriodic);
    }
    if ( m_measDelay ) {
        MARSHAL_VALUE(m_measDelay);
    }
    if ( m_measFreq ) {
        MARSHAL_VALUE(m_measFreq);
    }
    if ( m_pcurrent ) {
        MARSHAL_VALUE(m_pcurrent);
    }
    if ( m_ncurrent ) {
        MARSHAL_VALUE(m_ncurrent);
    }
    if ( m_ibipolarRange ) {
        MARSHAL_VALUE(m_ibipolarRange);
    }
    if ( m_measSampleCount ) {
        MARSHAL_VALUE(m_measSampleCount);
    }
    if ( m_diffVmeasRange) {
        MARSHAL_VALUE(m_diffVmeasRange);
    }
}
void CSCCmdVISPerSignal::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdVISPerSignal::marshal - Null pointer");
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
            if ( !strcmp(name, "VIS")) {
                m_visName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
            else if ( !strcmp(name, "VgateMode")) {
                m_vgateMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "IgateMode")) {
                m_igateMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "MgateMode")) {
                m_mgateMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "OgateHiMode")) {
                m_ogateHiMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "OgateLoMode")) {
                m_ogateLoMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "GeneratorMode")) {
                m_generatorMode = (CSC::DMD::CSCTimerTrigger)atoi(value);
            }
            else if ( !strcmp(name, "MeasSampleMode")) {
                m_measSampleMode = (CSC::DMD::CSCSampleMode)atoi(value);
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
            CSCErrorCmdInvalidParamException e("CSCCmdVISPerSignal::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdVISPerSignal:", name,"eXMLObjectType"); 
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
				case cscCmdData::CSC_LIMIT_HI:
                        m_limitHi = value;
                        break;
                case cscCmdData::CSC_LIMIT_LO:
                        m_limitLo = value;
                        break;
		case cscCmdData::CSC_VOLTAGE:
                        m_voltage = value;
                        break;
                case cscCmdData::CSC_VOLTAGE_RNG:
                        m_voltageRange = value;
                        break;
                case cscCmdData::CSC_CURRENT:
                        m_current = value;
                        break;
                case cscCmdData::CSC_CURRENT_RNG:
                        m_currentRange = value;
                        break;
                case cscCmdData::CSC_VGATE_DELAY:
                        m_vgateDelay = value;
                        break;
                case cscCmdData::CSC_VGATE_DURATION:
                        m_vgateDuration = value;
                        break;
                case cscCmdData::CSC_IGATE_DELAY:
                        m_igateDelay = value;
                        break;
                case cscCmdData::CSC_IGATE_DURATION:
                        m_igateDuration = value;
                        break;
                case cscCmdData::CSC_MGATE_DELAY:
                        m_mgateDelay = value;
                        break;
                case cscCmdData::CSC_MGATE_DURATION:
                        m_mgateDuration = value;
                        break;
                case cscCmdData::CSC_OGATE_HI_DELAY:
                        m_ogateHiDelay = value;
                        break;
                case cscCmdData::CSC_OGATE_HI_DURATION:
                        m_ogateHiDuration = value;
                        break;
                case cscCmdData::CSC_OGATE_LO_DELAY:
                        m_ogateLoDelay = value;
                        break;
                case cscCmdData::CSC_OGATE_LO_DURATION:
                        m_ogateLoDuration = value;
                        break;
                case cscCmdData::CSC_GENERATOR_DELAY:
                        m_generatorDelay = value;
                        break;
                case cscCmdData::CSC_GENERATOR_DURATION:
                        m_generatorDuration = value;
                        break;
                case cscCmdData::CSC_MEAS_PERIODIC:
                        m_measPeriodic = value;
                        break;
                case cscCmdData::CSC_MEAS_DELAY:
                        m_measDelay = value;
                        break;
                case cscCmdData::CSC_MEAS_FREQ:
                        m_measFreq = value;
                        break;
                case cscCmdData::CSC_PCURRENT:
                        m_pcurrent  = value;
                        break;
                case cscCmdData::CSC_NCURRENT:
                        m_ncurrent  = value;
                        break;
                case cscCmdData::CSC_IBIPOLAR_RNG:
                        m_ibipolarRange = value;
                        break;
                case cscCmdData::CSC_MEAS_SAMPLE_COUNT:
                        m_measSampleCount = value;
                        break;
                case cscCmdData::CSC_DIFF_V_MEAS_RNG:
                        m_diffVmeasRange = value;
                        break;
                default:
                        break;
                }
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdVISPerSignal::isMatch(CSCCmdVISPerSignal *VIS)
{
    CSCCmdValueSiteMap *value, *range;
    if (m_vlimitHi) {
        VIS->getVlimitHi(value, range);
        if ( !value || (m_vlimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_vlimitHiRange || ( m_vlimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_vlimitLo) {
        VIS->getVlimitLo(value, range);
        if ( !value || (m_vlimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_vlimitLoRange || ( m_vlimitLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_ilimitHi) {
        VIS->getIlimitHi(value, range);
        if ( !value || (m_ilimitHi->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_ilimitHiRange || ( m_ilimitHiRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_ilimitLo) {
        VIS->getIlimitLo(value, range);
        if ( !value || (m_ilimitLo->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_ilimitLoRange || ( m_ilimitLoRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }

    if (m_limitHi) {
        VIS->getLimitHi(value);
        if ( !value || (m_limitHi->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if (m_limitLo) {
        VIS->getLimitLo(value);
        if ( !value || (m_limitLo->getExpr() != value->getExpr())) {
            return false;
        }
    }
    if ( m_diffVmeasRange) {
        VIS->getDiffVmeasRange(value);
        if ( !value || (m_diffVmeasRange->getExpr() != value->getExpr())) {
            return false;
        }
    }    
    if (m_voltage) {
        VIS->getVoltage(value, range);
        if ( !value || (m_voltage->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_voltageRange || ( m_voltageRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    if (m_current) {
        VIS->getCurrent(value, range);
        if ( !value || (m_current->getExpr() != value->getExpr())) {
            return false;
        }
        if (!range || !m_currentRange || ( m_currentRange->getExpr() !=
range->getExpr()) ) {
            return false;
        }
    }
    CSCCmdValueSiteMap *delay;
    CSCCmdValueSiteMap *duration;
    CSC::DMD::CSCTimerTrigger mode;
    if ( m_vgateDelay && m_vgateDuration ) {
        VIS->getVGateTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_vgateMode 
            || (delay->getExpr() != m_vgateDelay->getExpr())
            || (duration->getExpr() != m_vgateDuration->getExpr())) {
            return false;
        }
    }
    if ( m_mgateDelay && m_mgateDuration ) {
        VIS->getMGateTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_mgateMode
            || (delay->getExpr() != m_mgateDelay->getExpr())
            || (duration->getExpr() != m_mgateDuration->getExpr())) {
            return false;
        }
    }
    if ( m_igateDelay && m_igateDuration ) {
        VIS->getIGateTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_igateMode
            || (delay->getExpr() != m_igateDelay->getExpr())
            || (duration->getExpr() != m_igateDuration->getExpr())) {
            return false;
        }
    }
    if ( m_ogateHiDelay && m_ogateHiDuration ) {
        VIS->getOGateHiTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_ogateHiMode
            || (delay->getExpr() != m_ogateHiDelay->getExpr())
            || (duration->getExpr() != m_ogateHiDuration->getExpr())) {
            return false;
        }
    }
    if ( m_ogateLoDelay && m_ogateLoDuration ) {
        VIS->getOGateLoTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_ogateLoMode
            || (delay->getExpr() != m_ogateLoDelay->getExpr())
            || (duration->getExpr() != m_ogateLoDuration->getExpr())) {
            return false;
        }
    }
    if ( m_generatorDelay && m_generatorDuration ) {
        VIS->getGeneratorTimer(delay, duration, mode);
        if ( !delay || !duration || mode != m_generatorMode
            || (delay->getExpr() != m_generatorDelay->getExpr())
            || (duration->getExpr() != m_generatorDuration->getExpr())) {
            return false;
        }
    }
    if ( m_measPeriodic ) {
        value = VIS->getMeasPeriodic();
        if ( !value || value->getExpr() != m_measPeriodic->getExpr()) {
            return false;
        }
    }
    if ( m_measDelay) {
        value = VIS->getMeasDelay();
        if ( !value || value->getExpr() != m_measDelay->getExpr()) {
            return false;
        }
    }
    if ( m_measFreq) {
        value = VIS->getMeasFreq();
        if ( !value || value->getExpr() != m_measFreq->getExpr()) {
            return false;
        }
    }
    if ( m_measSampleCount) {
        value = VIS->getMeasSampleCount();
        if ( !value || value->getExpr() != m_measSampleCount->getExpr()) {
            return false;
        }
    }
    if ( m_pcurrent && m_ncurrent && m_ibipolarRange ) {
        CSCCmdValueSiteMap *pcurrent;
        CSCCmdValueSiteMap *ncurrent;
        CSCCmdValueSiteMap *range;
        VIS->getCurrentBipolar(pcurrent, ncurrent, range);
        if ( !pcurrent || !ncurrent || !range 
            || (pcurrent->getExpr() != m_pcurrent->getExpr())
            || (ncurrent->getExpr() != m_ncurrent->getExpr())
            || (range->getExpr() != m_ibipolarRange->getExpr())) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdVISPerSignal::toSTILString()
{
    ostringstream ostr;
    ostr << CSCCmdResult::m_tabSpace;
    ostr << CSC::STIL::quoteName(m_signal->getName()) << " {" << endl;
    map<int, CSCCmdValueSiteMap *>::const_iterator pos;
    for (pos = m_stilMap.begin(); pos != m_stilMap.end(); ++pos) { 
        switch (pos->second->getValueType()) {
            case cscCmdData::CSC_VLIMIT_HI:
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
            case cscCmdData::CSC_VOLTAGE:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVoltage '" << m_voltage->getExpr() << "', '" << m_voltageRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_CURRENT:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserCurrent '" << m_current->getExpr() << "', '" << m_currentRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_LIMIT_HI:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserLimitHi '" << m_limitHi->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_LIMIT_LO:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserLimitLo '" << m_limitLo->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_PERIODIC:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserMeasPeriodic '" << m_measPeriodic->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserMeasDelay '" << m_measDelay->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_FREQ:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserMeasFreq '" << m_measFreq->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_PCURRENT:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserCurrentBipolar '" << m_pcurrent->getExpr() << "', '" << m_ncurrent->getExpr() << "', '" << m_ibipolarRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_MEAS_SAMPLE_COUNT:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserMeasSampleCount '" << m_measSampleCount->getExpr()  << "', " << sampleModeString(m_measSampleMode)  << ";" << endl;
                break;
            case cscCmdData::CSC_DIFF_V_MEAS_RNG:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserDiffVMeasRange '" << m_diffVmeasRange->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VGATE_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserVGateTimer '" << m_vgateDelay->getExpr() << "', '" << m_vgateDuration->getExpr() << "', " << gateString(m_vgateMode) << ";" << endl;
               break;
            case cscCmdData::CSC_IGATE_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserIGateTimer '" << m_igateDelay->getExpr() << "', '" << m_igateDuration->getExpr() << "', " << gateString(m_igateMode) << ";" << endl;
                break;
            case cscCmdData::CSC_MGATE_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserMGateTimer '" << m_mgateDelay->getExpr() << "', '" << m_mgateDuration->getExpr() << "', " << gateString(m_mgateMode) << ";" << endl;
                break;
            case cscCmdData::CSC_OGATE_HI_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserOGateHiTimer '" << m_ogateHiDelay->getExpr() << "', '" << m_ogateHiDuration->getExpr() << "', " << gateString(m_ogateHiMode) << ";" << endl;
                break;
            case cscCmdData::CSC_OGATE_LO_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserOGateLoTimer '" << m_ogateLoDelay->getExpr() << "', '" << m_ogateLoDuration->getExpr() << "', " << gateString(m_ogateLoMode) << ";" << endl;
                break;
            case cscCmdData::CSC_GENERATOR_DELAY:
                ostr <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                ostr <<  "UserGeneratorTimer '" << m_generatorDelay->getExpr() << "', '" << m_generatorDuration->getExpr() << "', " << gateString(m_generatorMode) << ";" << endl;
                break;
            default: break;
        }
    }
    ostr << CSCCmdResult::m_tabSpace << "}" << endl;
    std::string stilStr = ostr.str();
    return stilStr;
}

std::string CSCCmdVISPerSignal::gateString(CSC::DMD::CSCTimerTrigger mode)
{
    string str = "";
    switch (mode) {
    case TIMER_NOCHANGE:
       str = "TIMER_NOCHANGE";
       break;
    case TIMER_SOFTWARE:
       str = "TIMER_SOFTWARE";
       break;
    case TIMER_EXTERNAL:
       str = "TIMER_RISING";
       break;
    case TIMER_FALLING:
       str = "TIMER_FALLING";
       break;
    case TIMER_ANY:
       str = "TIMER_ANY";
       break;
    default:
       break;
    }
    return str;
}

std::string CSCCmdVISPerSignal::sampleModeString(CSC::DMD::CSCSampleMode mode)
{
    string str = "";
    switch (mode) {
        case SAMPLE_AVERAGE:
            str = "SAMPLE_AVERAGE";
            break;
        case SAMPLE_CAPTURE:
            str = "SAMPLE_CAPTURE";
            break;
        default:
            break;
    }
    return str;
}
