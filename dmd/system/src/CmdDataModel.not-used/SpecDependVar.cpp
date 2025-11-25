#include <iostream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "SpecDependVar.h"
#include "CSCGenericException.h"
#include <sstream>
#include "CmdValueSiteMap.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.

void CSCSpecDependVar::initValSiteMap()
{
	m_valueTypeMap["CSC_VIH"] = cscCmdData::CSC_VIH; 
	m_valueTypeMap["CSC_VIL"] = cscCmdData::CSC_VIL; 
	m_valueTypeMap["CSC_VIHH"] = cscCmdData::CSC_VIHH;  
	m_valueTypeMap["CSC_VOH"] = cscCmdData::CSC_VOH; 
	m_valueTypeMap["CSC_VOL"] = cscCmdData::CSC_VOL; 
	m_valueTypeMap["CSCEDGE0"] = cscCmdData::CSC_EDGE_0; 
	m_valueTypeMap["CSCEDGE1"] = cscCmdData::CSC_EDGE_1; 
	m_valueTypeMap["CSCEDGE2"] = cscCmdData::CSC_EDGE_2; 
	m_valueTypeMap["CSCEDGE3"] = cscCmdData::CSC_EDGE_3;
	m_valueTypeMap["CSCPeriod"] = cscCmdData::CSC_PERIOD;

	m_valueTypeMap["CSC_VIS_VFORCE"] = cscCmdData::CSC_VIS_VFORCE;
	m_valueTypeMap["CSC_VIS_VFORCE_RNG"] = cscCmdData::CSC_VIS_VFORCE_RNG;
	m_valueTypeMap["CSC_VIS_IFORCE"] = cscCmdData::CSC_VIS_IFORCE;
	m_valueTypeMap["CSC_VIS_IFORCE_RNG"] = cscCmdData::CSC_VIS_IFORCE_RNG;  
	m_valueTypeMap["CSC_VIS_VCLAMP_HI"] = cscCmdData::CSC_VIS_VCLAMP_HI;
	m_valueTypeMap["CSC_VIS_VCLAMP_HI_RNG"] = cscCmdData::CSC_VIS_VCLAMP_HI_RNG;
	m_valueTypeMap["CSC_VIS_VCLAMP_LO"] = cscCmdData::CSC_VIS_VCLAMP_LO;
	m_valueTypeMap["CSC_VIS_VCLAMP_LO_RNG"] = cscCmdData::CSC_VIS_VCLAMP_LO_RNG,
	m_valueTypeMap["CSC_VIS_ICLAMP_SRC"] = cscCmdData::CSC_VIS_ICLAMP_SRC;
	m_valueTypeMap["CSC_VIS_ICLAMP_SRC_RNG"] = cscCmdData::CSC_VIS_ICLAMP_SRC_RNG;
	m_valueTypeMap["CSC_VIS_ICLAMP_SINK"] = cscCmdData::CSC_VIS_ICLAMP_SINK;
	m_valueTypeMap["CSC_VIS_ICLAMP_SINK_RNG"] = cscCmdData::CSC_VIS_ICLAMP_SINK_RNG;
	m_valueTypeMap["CSC_VIS_VLIMIT_HI"] = cscCmdData::CSC_VIS_VLIMIT_HI;
	m_valueTypeMap["CSC_VIS_VLIMIT_HI_RNG"] = cscCmdData::CSC_VIS_VLIMIT_HI_RNG;
	m_valueTypeMap["CSC_VIS_VLIMIT_LO"] = cscCmdData::CSC_VIS_VLIMIT_LO;
	m_valueTypeMap["CSC_VIS_VLIMIT_LO_RNG"] = cscCmdData::CSC_VIS_VLIMIT_LO_RNG;
	m_valueTypeMap["CSC_VIS_ILIMIT_HI"] = cscCmdData::CSC_VIS_ILIMIT_HI;
	m_valueTypeMap["CSC_VIS_ILIMIT_HI_RNG"] = cscCmdData::CSC_VIS_ILIMIT_HI_RNG;
	m_valueTypeMap["CSC_VIS_ILIMIT_LO"] = cscCmdData::CSC_VIS_ILIMIT_LO;
	m_valueTypeMap["CSC_VIS_ILIMIT_LO_RNG"] = cscCmdData::CSC_VIS_ILIMIT_LO_RNG;
	m_valueTypeMap["CSC_VIS_CLOCK_FREQ"] = cscCmdData::CSC_VIS_CLOCK_FREQ;
	m_valueTypeMap["CSC_VIS_ALARM_LIMIT"] = cscCmdData::CSC_VIS_ALARM_LIMIT;
	m_valueTypeMap["CSC_PAS_CLOCK_FREQ"] = cscCmdData::CSC_PAS_CLOCK_FREQ;
	m_valueTypeMap["CSC_PAS_VFORCE"] = cscCmdData::CSC_PAS_VFORCE;
	m_valueTypeMap["CSC_PAS_VFORCE_RNG"] = cscCmdData::CSC_PAS_VFORCE_RNG;
}

string CSCSpecDependVar::toString()
{
    ostringstream ostr;
    ostr<<"Depend Var:"<<m_name<<endl;
    ostr<<"\tType:"<<m_type<<endl;
    ostr<<"\tSpecBlock:"<<m_specBlock<<endl;
    ostr<<"\tCategory:"<<m_category<<endl;
    ostr<<"\tSelector:"<<m_selector<<endl;
    ostr<<"\tDCLevels:"<<m_dcLevels<<endl;
	ostr<<"\tHdvi:"<<m_hdvi<<endl;
    ostr<<"\tSignal:"<<m_signal<<endl;
    ostr<<"\tTimng:"<<m_timing<<endl;
    ostr<<"\tWFT:"<<m_wft<<endl;
    ostr<<"\tWFC:"<<m_wfc<<endl;
    ostr<<"\tPatternExec:"<<m_patternExec<<endl;
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<SpecDependVarCol>
//    < SpecDependVar Name = 'sp1' 
//        Category = 'tmode_slow'>
//    </SpecDependVar>
//<\SpecDependVarCol>
       
void CSCSpecDependVar::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecDependVar::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    char data[256];
    ltoStr(m_type, data);
    elem->setAttribute(X("Type"), X(data));

    ltoStr(m_selector, data );
    elem->setAttribute(X("Selector"), X(data));

    if ( !m_specBlock.empty()) {
        elem->setAttribute(X("SpecBlock"), X(m_specBlock.c_str()));
    }
    if (!m_category.empty()) {
        elem->setAttribute(X("Category"), X(m_category.c_str()));
    }
    if (!m_dcLevels.empty()) {
        elem->setAttribute(X("DCLevels"), X(m_dcLevels.c_str()));
    }
    if (!m_hdvi.empty()) {
        elem->setAttribute(X("Hdvi"), X(m_hdvi.c_str()));
    }
    if (!m_signal.empty()) {
        elem->setAttribute(X("Signal"), X(m_signal.c_str()));
    }
    if (!m_timing.empty()) {
        elem->setAttribute(X("Timing"), X(m_timing.c_str()));
    }
    if (!m_wft.empty()) {
        elem->setAttribute(X("WFT"), X(m_wft.c_str()));
    }
    if ( !m_wfc.empty()) {
        elem->setAttribute(X("WFC"), X(m_wfc.c_str()));
    }
    if ( !m_patternExec.empty()) {
        elem->setAttribute(X("PatternExec"), X(m_patternExec.c_str()));
    }
    
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMDocument *doc = elem->getOwnerDocument();
    if ( m_value ) {
        std::string name = nodeFactory->getObjName(m_value->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_value->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecDependVarCol>
//    < SpecDependVar Name = 'sp1'
//                    Category = 'tmode_slow'>
//    </specBlock>
//<\SpecDependVarCol>               
void CSCSpecDependVar::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecDependVar::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);
    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right.
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "Name") ) {
                m_name = value;
            }
            else if ( !strcmp(name, "Type")) {
                m_type = static_cast<csc::CSCSpecSymbolTableType>(atoi(value));
            }
            else if ( !strcmp(name, "Selector")) {
                m_selector = static_cast<CSCSpecValueType>(atoi(value));
            }
            else if ( !strcmp(name, "SpecBlock")) {
                m_specBlock = value;
            }
            else if ( !strcmp(name, "Category")) {
                m_category = value;
            }
            else if ( !strcmp(name, "DCLevels")) {
                m_dcLevels= value;
            }
            else if ( !strcmp(name, "Hdvi")) {
                m_hdvi= value;
            }
            else if ( !strcmp(name, "Signal")) {
                m_signal= value;
            }
            else if ( !strcmp(name, "Timing")) {
                m_timing= value;
            }
            else if ( !strcmp(name, "WFT")) {
                m_wft= value;
            }
            else if ( !strcmp(name, "WFC")) {
                m_wfc = value;
            }
            else if ( !strcmp(name, "PatternExec")) {
                m_patternExec = value;
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }
    // this is for value map <site, value>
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
            CSCErrorCmdInvalidParamException e("CSCSpecDependVar::umarshal-Invalid param");

            e.setFormattedMessage(e.getFormat(), "Spec Depend Var:", name,"eXMLObjectType");
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        m_value = (CSCCmdValueSiteMap*)param;
        XMLString::release(&name);
    }
}


CSCSpecDependVar::~CSCSpecDependVar()
{
}

void CSCSpecDependVar::copyData(const CSCSpecDependVar &inData)
{
    m_name = inData.getName();
    m_specBlock = inData.getSpecBlock();
    m_category = inData.getCategory();
    m_timing = inData.getTiming();
    m_wft = inData.getWFT();
    m_signal = inData.getSignal();
    m_wfc = inData.getWFC();
    m_dcLevels = inData.getDCLevels();
	m_hdvi = inData.getHdvi();
}


CSCSpecDependVar &CSCSpecDependVar::operator=(const CSCSpecDependVar &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
