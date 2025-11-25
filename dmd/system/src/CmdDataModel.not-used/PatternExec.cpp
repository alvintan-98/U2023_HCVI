#include <algorithm>
#include <iostream>
#include <sstream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "PatternExec.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>

// CR 158301 version compatibility
#include "CSCRtomVersion.h"
#include <string>
#include "CSCRtomResources.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

string CSCPatternExec::toString()
{
    ostringstream ostr;
    ostr<<"Pattern Exec:"<<m_name<<endl;
    ostr<<"Internal:"<<m_internal<<endl;
    ostr<<"\tTiming:"<<m_timing<<endl;
    ostr<<"\tDCLevels:"<<m_dcLevels<<endl;
    ostr<<"\tPinPMU:"<<m_ppmu<<endl;
    ostr<<"\tDPS:"<<m_dps<<endl;
    ostr<<"\tVIS:"<<m_vis<<endl;
    ostr<<"\tHDVI VIS:"<<m_hdvivis<<endl;
    ostr<<"\tHDVI PAS:"<<m_hdvipas<<endl;
    ostr<<"\tHDVI :"<<m_hdvi<<endl;
    ostr<<"\tAPGSteering:"<<m_APGSteering<<endl;
    ostr<<"\tDSMConfig:"<<m_DSMConfig<<endl;
    ostr<<"\tAPGCaptureConfig:"<<m_apgCaptureConfig<<endl;
    ostr<<"\tDCMCaptureSet:"<<m_dcmCaptureSet<<endl;    
    ostr<<"\tPatternBurst:"<<m_patternBurst<<endl;
    vector<string>::iterator pos;
    ostr<<"\tCategory:"<<endl;
    for (pos = m_cats.begin(); pos != m_cats.end(); ++pos) {
       ostr<<"\t\t"<<*pos;
    }
 
    ostr<<"\n\tSelector:"<<endl;
    for (pos = m_selectors.begin(); pos != m_selectors.end(); ++pos) {
       ostr<<"\t\t"<<*pos;
    }

    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<PatternExecCol>
//        <PatternExec Name = 'tmode_slow'
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' <\Category>
//              <Selector> 'tmode_mix' <\Selector>
//              APGSteering = 'FlashMem1'
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//<\PatternExecCol>       
void CSCPatternExec::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternExec::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    char data[256];
    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    if (!m_timing.empty()) {
        elem->setAttribute(X("Timing"), X(m_timing.c_str()));
        ltoStr(m_timingOrder, data);
        elem->setAttribute(X("TimingOrder"), X(data));
    }
    if (!m_dcLevels.empty()) {
        elem->setAttribute(X("DCLevels"), X(m_dcLevels.c_str()));
        ltoStr(m_dcLevelsOrder, data);
        elem->setAttribute(X("DCLevelsOrder"), X(data));
    }
    if (!m_ppmu.empty()) {
        elem->setAttribute(X("UserPinPMU"), X(m_ppmu.c_str()));
        ltoStr(m_ppmuOrder, data);
        elem->setAttribute(X("UserPinPMUOrder"), X(data));
    }
    if (!m_dps.empty()) {
        elem->setAttribute(X("UserDPS"), X(m_dps.c_str()));
        ltoStr(m_dpsOrder, data);
        elem->setAttribute(X("UserDPSOrder"), X(data));
    }
    if (!m_vis.empty()) {
        elem->setAttribute(X("UserVIS"), X(m_vis.c_str()));
        ltoStr(m_visOrder, data);
        elem->setAttribute(X("UserVISOrder"), X(data));
    }
    if ( !m_hdvivis.empty()) {
        elem->setAttribute(X("UserHDVIVIS"), X(m_hdvivis.c_str()));
        ltoStr(m_hdvivisOrder, data);
        elem->setAttribute(X("UserHDVIVISOrder"), X(data));
    }
    if ( !m_hdvipas.empty()) {
        elem->setAttribute(X("UserHDVIPAS"), X(m_hdvipas.c_str()));
        ltoStr(m_hdvipasOrder, data);
        elem->setAttribute(X("UserHDVIPASOrder"), X(data));
    }
    if ( !m_hdvi.empty()) {
        elem->setAttribute(X("UserHDVI"), X(m_hdvi.c_str()));
        ltoStr(m_hdviOrder, data);
        elem->setAttribute(X("UserHDVIOrder"), X(data));
    }
    if (!m_patternBurst.empty()) {
        elem->setAttribute(X("PatternBurst"), X(m_patternBurst.c_str()));
    }
    if ( !m_APGSteering.empty()) {
        elem->setAttribute(X("APGSteering"), X(m_APGSteering.c_str()));
    }
    if ( !m_DSMConfig.empty()) {
        elem->setAttribute(X("DSMConfig"), X(m_DSMConfig.c_str()));
    }
    if ( !m_apgCaptureConfig.empty()) {
        elem->setAttribute(X("APGCaptureConfig"), X(m_apgCaptureConfig.c_str()));
    }
    if ( !m_dcmCaptureSet.empty()) {
        elem->setAttribute(X("dcmCaptureSet"), X(m_dcmCaptureSet.c_str()));
    }    
    if ( m_internal == true ) {
        elem->setAttribute(X("Internal"), X("1"));
    }
    else {
        elem->setAttribute(X("Internal"), X("0"));
    }
    DOMDocument *doc = elem->getOwnerDocument();
    if ( !m_cats.empty() ) {
        vector <string>::iterator pos;
        for (pos = m_cats.begin(); pos != m_cats.end(); ++pos) {
            DOMElement *subelem = doc->createElement(X("Category"));
            elem->appendChild(subelem);
            DOMText *value = doc->createTextNode(X(pos->c_str()));
            subelem->appendChild(value);
        }
    }
    if ( !m_selectors.empty()) {
        vector <string>::iterator pos;
        for (pos = m_selectors.begin(); pos != m_selectors.end(); ++pos) {
            DOMElement *subelem = doc->createElement(X("Selector"));
            elem->appendChild(subelem);
            DOMText *value = doc->createTextNode(X(pos->c_str()));
            subelem->appendChild(value);
        }
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<PatternExecCol>
//        <PatternExec Name = 'tmode_slow'
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' <\Category>
//              <Selector> 'tmode_mix' <\Selector>
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//<\PatternExecCol>
void CSCPatternExec::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternExec::unmarshal - Null pointer");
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
            else if ( !strcmp(name, "Internal")) {
				m_internal = atoi(value) == 1 ? true : false;
            }
            else if ( !strcmp(name, "Timing")) {
                m_timing = value;
            }
            else if ( !strcmp(name, "TimingOrder")) {
                m_timingOrder = atoi(value);
            }
            else if ( !strcmp(name, "DCLevels")) {
                m_dcLevels = value;
            }
            else if ( !strcmp(name, "DCLevelsOrder")) {
                m_dcLevelsOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserPinPMU")) {
                m_ppmu = value;
            }
            else if ( !strcmp(name, "UserPinPMUOrder")) {
                m_ppmuOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserDPS")) {
                m_dps = value;
            }
            else if ( !strcmp(name, "UserDPSOrder")) {
                m_dpsOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserVIS")) {
                m_vis = value;
            }
            else if ( !strcmp(name, "UserVISOrder")) {
                m_visOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserHDVIVIS")) {
                m_hdvivis = value;
            }
            else if ( !strcmp(name, "UserHDVIVISOrder")) {
                m_hdvivisOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserHDVIPAS")) {
                m_hdvipas = value;
            }
            else if ( !strcmp(name, "UserHDVIPASOrder")) {
                m_hdvipasOrder = atoi(value);
            }
            else if ( !strcmp(name, "UserHDVI")) {
                m_hdvi = value;
            }
            else if ( !strcmp(name, "UserHDVIOrder")) {
                m_hdviOrder = atoi(value);
            }
            else if ( !strcmp(name, "PatternBurst")) {
                m_patternBurst = value;
            }
            else if ( !strcmp(name, "APGSteering")) {
                m_APGSteering = value;
            }
            else if ( !strcmp(name, "DSMConfig")) {
                m_DSMConfig = value;
            }
            else if ( !strcmp(name, "APGCaptureConfig")) {
                m_apgCaptureConfig = value;
            }
            else if ( !strcmp(name, "dcmCaptureSet")) {
                m_dcmCaptureSet = value;
            }            
            
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }
    DOMNode *child;
    for ( child = elem->getFirstChild(); child != 0; child = child->getNextSibling()) {
        // skip empty text node.
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
        // Text node. the string data.
        DOMNode *snode = child->getFirstChild();
        char *data = XMLString::transcode(((DOMCharacterData *)snode)->getData());
        if ( !strcmp(name, "Category" )) {
            m_cats.push_back(data);
        }
        else if ( !strcmp(name, "Selector")) {
            m_selectors.push_back(data);
        }
        XMLString::release(&name);
        XMLString::release(&data);
    }
}


void CSCPatternExec::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        writeStream(stream, m_timing);
        writeStream(stream, m_dcLevels);
        writeStream(stream, m_patternBurst);
        writeStream(stream, m_APGSteering);
        writeStream(stream, m_DSMConfig);
        writeStream(stream, m_apgCaptureConfig);
        writeStream(stream, m_dcmCaptureSet);        
        writeStream(stream, m_internal);

        writeStream(stream, m_ppmu);
        writeStream(stream, m_dps);
        writeStream(stream, m_vis);
        writeStream(stream, m_hdvivis);
        writeStream(stream, m_hdvipas);
        writeStream(stream, m_hdvi);
        writeStream(stream, m_timingOrder);
        writeStream(stream, m_dcLevelsOrder);
        writeStream(stream, m_ppmuOrder);
        writeStream(stream, m_dpsOrder);
        writeStream(stream, m_visOrder);
        writeStream(stream, m_hdvivisOrder);
        writeStream(stream, m_hdvipasOrder);
        writeStream(stream, m_hdviOrder);

        vectorIO<string>::writeValue(stream, m_cats);
        vectorIO<string>::writeValue(stream, m_selectors);
    }
    else
    {
        //clear();
        readStream(stream, m_name);
        readStream(stream, m_timing);
        readStream(stream, m_dcLevels);
        readStream(stream, m_patternBurst);
        readStream(stream, m_APGSteering);
        if (CSCRtomVersion::getInterface()->getFileVersion() >= CSC::DMD::RTOMFORMAT_VER27)
        {
            readStream(stream, m_DSMConfig);
            readStream(stream, m_apgCaptureConfig);
            readStream(stream, m_dcmCaptureSet);            
        }
        readStream(stream, m_internal);
        // CR 158301 version compatibility
	if (CSCRtomVersion::getInterface()->getFileVersion() > CSC::DMD::RTOMFORMAT_VER24) {
        readStream(stream, m_ppmu);
        readStream(stream, m_dps);
        readStream(stream, m_vis);
        readStream(stream, m_hdvivis);
        readStream(stream, m_hdvipas);
        if ( CSCRtomVersion::getInterface()->getFileVersion() >= RTOMFORMAT_REL_2_1_0 ) {
            readStream(stream, m_hdvi);
        } 
        readStream(stream, m_timingOrder);
        readStream(stream, m_dcLevelsOrder);
        readStream(stream, m_ppmuOrder);
        readStream(stream, m_dpsOrder);
        readStream(stream, m_visOrder);
        readStream(stream, m_hdvivisOrder);
        readStream(stream, m_hdvipasOrder);
        if ( CSCRtomVersion::getInterface()->getFileVersion() >= RTOMFORMAT_REL_2_1_0 ) {
           readStream(stream, m_hdviOrder);
        }
       }

        vectorIO<string>::readValue(stream, m_cats);
        vectorIO<string>::readValue(stream, m_selectors);
    }
}


bool 
CSCPatternExec::compareVectors(vector<string> data1, vector<string> data2)
{
    std::sort(data1.begin(), data1.end());
    std::sort(data2.begin(), data2.end());
    if ( data1 != data2) {
        return false;
    }
    else {
        return true;
    }
}
bool CSCPatternExec::isMatch(CSCPatternExec *patternExec)
{
    if ( m_timing != patternExec->getTimingName() ||
        m_dcLevels != patternExec->getDCLevelsName() ||
        m_patternBurst != patternExec->getPatternBurst() ||
        m_APGSteering != patternExec->getAPGSteeringName() ||
        m_DSMConfig != patternExec->getDSMConfigName() ||
        m_apgCaptureConfig != patternExec->getAPGCaptureConfigName() ||
        m_dcmCaptureSet != patternExec->getDCMCaptureSetName() ||        
        m_ppmu != patternExec->getPinPMUName() ||
        m_dps != patternExec->getDPSName() ||
        m_vis != patternExec->getVISName() ||
        !compareVectors(m_cats , patternExec->getCats()) ||
        !compareVectors(m_selectors , patternExec->getSelectors())) {
       return false;
    }
    return true;
}


CSCPatternExec::~CSCPatternExec()
{
}

void CSCPatternExec::copyData(const CSCPatternExec &inData)
{
    m_name = inData.getName();
    m_timing = inData.getTimingName();
    m_dcLevels = inData.getDCLevelsName();
    m_patternBurst = inData.getPatternBurst();
    m_cats = inData.getCats();
    m_selectors = inData.getSelectors();
	m_internal =  inData.getInternal();
    m_APGSteering = inData.getAPGSteeringName();
    m_DSMConfig = inData.getDSMConfigName();
    m_apgCaptureConfig = inData.getAPGCaptureConfigName();
    m_dcmCaptureSet = inData.getDCMCaptureSetName();
    m_ppmu = inData.getPinPMUName();
    m_dps = inData.getDPSName();
    m_vis = inData.getVISName();
	m_hdvivis = inData.getHDVIVISName();
	m_hdvipas = inData.getHDVIPASName();
	m_hdvi = inData.getHDVIName();
	m_timingOrder = inData.getTimingOrder();
    m_dcLevelsOrder = inData.getDCLevelsOrder();
    m_ppmuOrder = inData.getPinPMUOrder();
    m_dpsOrder = inData.getDPSOrder();
    m_visOrder = inData.getVISOrder();
    m_hdvivisOrder = inData.getHDVIVISOrder();
    m_hdvipasOrder = inData.getHDVIPASOrder();
    m_hdviOrder = inData.getHDVIOrder();
	m_lineNumber = inData.getLineNumber();
}


CSCPatternExec &CSCPatternExec::operator=(const CSCPatternExec &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCPatternExec::toSTILString()const
{
	ostringstream ostr;
	ostr << *this;
 	std::string stilStr = ostr.str();
	return stilStr;
}



std::ostream& operator<<(std::ostream& stream, const CSCPatternExec& object)
{
	stream << "PatternExec ";
	//
	// Don't save internally generated names.
	//
	if (object.getInternal() == false) {
		stream << CSC::STIL::quoteName(object.getName()) << " ";
	}
	stream << "{" << std::endl;

	std::vector<std::string>categories = object.getCats();
	for (std::vector<std::string>::const_iterator pos = categories.begin();
	  pos != categories.end(); ++pos) {
 		stream << CSCCmdResult::m_tabSpace << "Category "
		  << CSC::STIL::quoteName(*pos) << ";" << std::endl;
	}
	std::vector<std::string>selectors = object.getSelectors();
	for (std::vector<std::string>::const_iterator pos = selectors.begin();
	  pos != selectors.end(); ++pos) {
 		stream << CSCCmdResult::m_tabSpace << "Selector "
		  << CSC::STIL::quoteName(*pos) << ";" << std::endl;
	}
	if (object.getTimingName().empty() == false) {
	 	stream << CSCCmdResult::m_tabSpace << "Timing "
		  << CSC::STIL::quoteName(object.getTimingName()) << ";"
		  << std::endl;
	}
	if (object.getDCLevelsName().empty() == false) {
	 	stream << CSCCmdResult::m_tabSpace << "DCLevels "
		  << CSC::STIL::quoteName(object.getDCLevelsName()) << ";"
		  << std::endl;
	}
	if (object.getPatternBurst().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "PatternBurst "
		  << CSC::STIL::quoteName(object.getPatternBurst()) << ";"
		  << std::endl;
	}
	if (object.getPinPMUName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserPinPMU "
		  << CSC::STIL::quoteName(object.getPinPMUName()) << ";" << std::endl;
    }
    if (object.getDPSName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserDPS "
		  << CSC::STIL::quoteName(object.getDPSName()) << ";" << std::endl;
    }
    if (object.getVISName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserVIS "
		  << CSC::STIL::quoteName(object.getVISName()) << ";" << std::endl;
    }
    if (object.getHDVIVISName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserHDVIVIS "
		  << CSC::STIL::quoteName(object.getHDVIVISName()) << ";" << std::endl;
    }
    if (object.getHDVIPASName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserHDVIPAS "
		  << CSC::STIL::quoteName(object.getHDVIPASName()) << ";" << std::endl;
    }
	if (object.getAPGSteeringName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserAPGSteering "
		  << CSC::STIL::quoteName(object.getAPGSteeringName()) << ";"
		  << std::endl;
	}
	if (object.getDSMConfigName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserDSMConfig "
		  << CSC::STIL::quoteName(object.getDSMConfigName()) << ";"
		  << std::endl;
	}
	if (object.getAPGCaptureConfigName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserAPGCaptureConfig "
		  << CSC::STIL::quoteName(object.getAPGCaptureConfigName()) << ";"
		  << std::endl;
	}
	if (object.getDCMCaptureSetName().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << "UserDCMCaptureSet "
		  << CSC::STIL::quoteName(object.getDCMCaptureSetName()) << ";"
		  << std::endl;
	}
	stream << "}" << std::endl << std::endl;
	return stream;
}
