#include "CmdDCLevelsPerSignal.h"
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

double	CSCCmdDCLevelsPerSignal::m_initValue = UNUSED_DOUBLE;


CSCCmdDCLevelsPerSignal::CSCCmdDCLevelsPerSignal()
{
    m_signal = 0;
    m_vih = 0; 
    m_vihh = 0; 
    m_vil = 0; 
    m_voh = 0; 
    m_vol = 0; 
	//for LDI
	m_iol = 0;
	m_ioh = 0;
	m_cvoltage = 0;
	//
    m_driverVRange = m_initValue; 
    m_comparatorVRange = m_initValue; 
    m_VforceMode = UNKNOWN_VFORCEMODE; 
    m_driverEnable =DRIVER_DISABLE; 
    m_comparatorEnable =CMP_DISABLE; 
    m_driveMode =DRIVE_HIZ; 
    m_dcName.clear();
    m_patExecName.clear();
	m_stilOrder = 0;
    m_stilMap.clear();
}
CSCCmdDCLevelsPerSignal::~CSCCmdDCLevelsPerSignal()
{
    clear();
}

void CSCCmdDCLevelsPerSignal::clear()
{
	delete m_signal;
    delete m_vih;
    delete m_vihh;
    delete m_vil;
    delete m_vol;
    delete m_voh;
	//for LDI
	delete m_iol;
	delete m_ioh;
	delete m_cvoltage;
	//
    m_signal = 0;
    m_vih = 0; 
    m_vihh = 0; 
    m_vil = 0; 
    m_voh = 0; 
    m_vol = 0; 
	//for LDI
	m_iol = 0;
	m_ioh = 0;
	m_cvoltage = 0;
    m_stilMap.clear();
}

// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdDCLevelsPerSignal::marshal(DOMElement *elem)
{
    #define MARSHAL_VALUE(value)  \
        string name = nodeFactory->getObjName(value->getObjType()); \
        DOMElement * subelem = doc->createElement(X(name.c_str()));\
        elem->appendChild(subelem);\
        value->marshal(subelem); 
    
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDCLevelsPerSignal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);

    if ( !m_dcName.empty()) {
        elem->setAttribute(X("DCLevels"), X(m_dcName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    char data[256];
    ftoStr(m_driverVRange, data);
    elem->setAttribute(X("DriverVRange"), X(data));
    ftoStr(m_comparatorVRange, data);
    elem->setAttribute(X("ComparatorVRange"), X(data));
    ltoStr(m_VforceMode, data);
    elem->setAttribute(X("VForceMode"), X(data));
    ltoStr(m_driverEnable, data);
    elem->setAttribute(X("DriverEnable"), X(data));
    ltoStr(m_comparatorEnable, data); 
    elem->setAttribute(X("ComparatorEnable"), X(data));
    ltoStr(m_driveMode, data);
    elem->setAttribute(X("DriveMode"), X(data));
    ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_signal ) {
        // create signal child node.
        // make sure the node name is same as the class name.
        // this is defined in node factory class.
        MARSHAL_VALUE(m_signal)
    }
    if ( m_vih ) {
        MARSHAL_VALUE(m_vih)
    }
    if ( m_vil ) {
        MARSHAL_VALUE(m_vil)
    }
    if (m_vihh) {
        MARSHAL_VALUE(m_vihh)
    }
    if (m_vol) {
        MARSHAL_VALUE(m_vol)
    }
    if (m_voh) {
        MARSHAL_VALUE(m_voh)
    }
	//for LDI
	if (m_iol) {
        MARSHAL_VALUE(m_iol)
    }
	if (m_ioh) {
        MARSHAL_VALUE(m_ioh)
    }
	if (m_cvoltage) {
        MARSHAL_VALUE(m_cvoltage)
    }

}
void CSCCmdDCLevelsPerSignal::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDCLevelsPerSignal::marshal - Null pointer");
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
            if ( !strcmp(name, "DCLevels")) {
                m_dcName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
	        else if (!strcmp(name, "DriverVRange")) {
		        m_driverVRange = strtod(value,0);
	        }
	        else if (!strcmp(name, "ComparatorVRange")) {
		        m_comparatorVRange = strtod(value, 0);
	        }
	        else if (!strcmp(name, "DriveMode")) {
		        m_driveMode = (CSCDriveMode)atoi(value);
	        }
	        else if (!strcmp(name, "VForceMode")) {
		        m_VforceMode = (CSCVForceMode)atoi(value);
	        }
	        else if ( !strcmp(name, "DriverEnable")) {
		        m_driverEnable = (CSCDriverStatus)atoi(value);;
	        }
	        else if ( !strcmp(name, "ComparatorEnable")) {
		        m_comparatorEnable = (CSCCmpStatus)atoi(value);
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
            CSCErrorCmdInvalidParamException e("CSCCmdDCLevelsPerSignal::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdDCLevelsPerSignal:", name,"eXMLObjectType"); 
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
                case cscCmdData::CSC_VIH :
                        m_vih = value;
                        break;
                case cscCmdData::CSC_VIHH:
                        m_vihh = value;
                        break;
                case cscCmdData::CSC_VIL:
                        m_vil = value;
                        break;
                case cscCmdData::CSC_VOL:
                        m_vol = value;
                        break;
                case cscCmdData::CSC_VOH:
                        m_voh = value;
                        break;
				//for LDI
				case cscCmdData::CSC_IOL:
                        m_iol = value;
                        break;
				case cscCmdData::CSC_IOH:
                        m_ioh = value;
                        break;
				case cscCmdData::CSC_CVOLTAGE:
                        m_cvoltage = value;
                        break;
				//
                default:
                        break;
                }
        }
        XMLString::release(&name);
    }
}

void CSCCmdDCLevelsPerSignal::serialize(iostream& stream, bool bSave, void* pParam)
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
        writeStream(stream, m_dcName);
        writeStream(stream, m_patExecName);
        writeStream(stream, m_driverVRange);
        writeStream(stream, m_comparatorVRange);
        writeStream(stream, (csc::UINT32)m_VforceMode);
        writeStream(stream, (csc::UINT32)m_driverEnable);
        writeStream(stream, (csc::UINT32)m_comparatorEnable);
        writeStream(stream, (csc::UINT32)m_driveMode);
        writeStream(stream, m_stilOrder);

        SAVE_VALUE(stream, m_signal)
        SAVE_VALUE(stream, m_vih)
        SAVE_VALUE(stream, m_vil)
        SAVE_VALUE(stream, m_vihh)
        SAVE_VALUE(stream, m_vol)
        SAVE_VALUE(stream, m_voh)
        SAVE_VALUE(stream, m_iol)
        SAVE_VALUE(stream, m_ioh)
        SAVE_VALUE(stream, m_cvoltage)
    }
    else
    {
        //clear();

        csc::UINT32 uiValue;
        readStream(stream, m_dcName);
        readStream(stream, m_patExecName);
        readStream(stream, m_driverVRange);
        readStream(stream, m_comparatorVRange);
        readStream(stream, uiValue);
        m_VforceMode = (CSCVForceMode)uiValue;
        readStream(stream, uiValue);
        m_driverEnable = (CSCDriverStatus)uiValue;
        readStream(stream, uiValue);
        m_comparatorEnable = (CSCCmpStatus)uiValue;
        readStream(stream, uiValue);
        m_driveMode = (CSCDriveMode)uiValue;
        readStream(stream, m_stilOrder);

        LOAD_VALUE(stream, m_signal, CSCCmdSignal)
        LOAD_VALUE(stream, m_vih, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_vil, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_vihh, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_vol, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_voh, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_iol, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_ioh, CSCCmdValueSiteMap)
        LOAD_VALUE(stream, m_cvoltage, CSCCmdValueSiteMap)
    }
}

bool
CSCCmdDCLevelsPerSignal::isMatch(CSCCmdDCLevelsPerSignal *dcLevels)
{
    if (m_vih) {
        if ( dcLevels->getVih() == 0 ) {
            return false;
        }
        else if ( m_vih->getExpr() != dcLevels->getVih()->getExpr()) {
                return false;
        }
    }
    if (m_vil) { 
        if ( dcLevels->getVil() == 0 ) { 
            return false; 
        } 
        else  if ( m_vil->getExpr() != dcLevels->getVil()->getExpr()) { 
            return false; 
        }
    }    
    if (m_vihh) { 
        if ( dcLevels->getVihh() == 0 ) { 
            return false; 
        } 
        else  if ( m_vihh->getExpr() != dcLevels->getVihh()->getExpr()) { 
                return false; 
        } 
    }
    if (m_voh) {
        if ( dcLevels->getVoh() == 0 ) {
            return false;
        }
        else if ( m_voh->getExpr() != dcLevels->getVoh()->getExpr()) {
                return false;
        }
    }
    if (m_vol) { 
        if ( dcLevels->getVol() == 0 ) { 
            return false; 
        } 
        else  if ( m_vol->getExpr() != dcLevels->getVol()->getExpr()) { 
            return false; 
        }
    }    
	//for LDI
	if (m_iol) { 
        if ( dcLevels->getIol() == 0 ) { 
            return false; 
        } 
        else  if ( m_iol->getExpr() != dcLevels->getIol()->getExpr()) { 
            return false; 
        }
    }
	if (m_ioh) { 
        if ( dcLevels->getIoh() == 0 ) { 
            return false; 
        } 
        else  if ( m_ioh->getExpr() != dcLevels->getIoh()->getExpr()) { 
            return false; 
        }
    }    
	if (m_cvoltage) { 
        if ( dcLevels->getLoadVref0() == 0 ) { 
            return false; 
        } 
        else  if ( m_cvoltage->getExpr() != dcLevels->getLoadVref0()->getExpr()) { 
            return false; 
        }
    }
	if (m_cvoltage) { 
        if ( dcLevels->getLoadVref1() == 0 ) { 
            return false; 
        } 
        else  if ( m_cvoltage->getExpr() != dcLevels->getLoadVref1()->getExpr()) { 
            return false; 
        }
    }    
	//
    return true;
}

std::string CSCCmdDCLevelsPerSignal::toSTILString()const
{
	ostringstream ostr;
	ostr << *this;
 	std::string stilStr = ostr.str();
	return stilStr;
}

std::ostream& operator<<(std::ostream& stream, const CSCCmdDCLevelsPerSignal&
  object)
{
    stream << CSCCmdResult::m_tabSpace
	  << CSC::STIL::quoteName(object.getSignal()->getName())
	  << " {" << std::endl;
    std::map<int, CSCCmdValueSiteMap*> stilMap = object.getStilMap();
    map<int, CSCCmdValueSiteMap *>::const_iterator pos;
    for (pos = stilMap.begin(); pos != stilMap.end(); ++pos) {
        switch (pos->second->getValueType()) {
            case cscCmdData::CSC_VIH:
                stream <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                stream <<  "VIH '" << object.getVih()->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIL:
                stream <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                stream <<  "VIL '" << object.getVil()->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VIHH:
                stream <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                stream <<  "VIHH '" << object.getVihh()->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VOH:
                stream <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                stream <<  "VOH '" << object.getVoh()->getExpr() << "';" << endl;
                break;
            case cscCmdData::CSC_VOL:
                stream <<  CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
                stream <<  "VOL '" << object.getVol()->getExpr() << "';" << endl;
                break;
            default:
                break;
        }
    }
    stream << CSCCmdResult::m_tabSpace << "}" << std::endl;
    return stream;
}
