//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize vis data class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizeVis.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCVisualizeVis
//----------------------------------------------------------------------------
CSCVisualizeVis::CSCVisualizeVis()
{
	m_signal = 0;

    CSCVisualizeEnumConversionGateControl   *gateStateConv 		= new CSCVisualizeEnumConversionGateControl();
    CSCVisualizeEnumConversionConnectStatus *connectStatusConv  = new CSCVisualizeEnumConversionConnectStatus();
    CSCVisualizeEnumConversionMeasMode * measModeConv = new CSCVisualizeEnumConversionMeasMode();
    CSCVisualizeEnumConversionSampleMode * sampleModeConv = new CSCVisualizeEnumConversionSampleMode();
    CSCVisualizeEnumConversionSlewRateSetting * slewRateConv = new CSCVisualizeEnumConversionSlewRateSetting();
    CSCVisualizeEnumConversionCompensationSetting * compConv = new CSCVisualizeEnumConversionCompensationSetting();
    
	m_attrs.addEnumAttr("vGateState", Visualize::VisVGate, GATE_OFF, gateStateConv);
 	m_attrs.addEnumAttr("iGateState", Visualize::VisIGate, GATE_OFF, gateStateConv);
 	m_attrs.addEnumAttr("oGateHiState", Visualize::VisOGateHi, GATE_OFF, gateStateConv);
 	m_attrs.addEnumAttr("oGateLoState", Visualize::VisOGateLo, GATE_OFF, gateStateConv);

 	m_attrs.addEnumAttr("kelvinLink", Visualize::VisKelvinLink, DISCONNECT, connectStatusConv);
 	m_attrs.addEnumAttr("kelvinClamp", Visualize::VisKelvinClamp, DISCONNECT, connectStatusConv);
                
   	m_attrs.addDoubleAttr("powerAmp", Visualize::VisPowerAmp, UNUSED_DOUBLE,"V", 3);        
	m_attrs.addDoubleAttr("forceV", Visualize::VisForceV, UNUSED_DOUBLE,"V", 3);    
	m_attrs.addDoubleAttr("vRange", Visualize::VisVRange, UNUSED_DOUBLE,"V", 0);
    
	m_attrs.addDoubleAttr("clampPos", Visualize::VisClampPos, UNUSED_DOUBLE,"A", 3);
	m_attrs.addDoubleAttr("clampNeg", Visualize::VisClampNeg, UNUSED_DOUBLE,"A", 3);
	m_attrs.addDoubleAttr("clampRange", Visualize::VisClampRange, UNUSED_DOUBLE,"A", 0);
      
 	m_attrs.addEnumAttr("measMode", Visualize::VisMeasMode, MEAS_VOLTAGE, measModeConv);    
	m_attrs.addDoubleAttr("measDiffVRange", Visualize::VisMeasDiffVRange, UNUSED_DOUBLE,"A", 3);
	m_attrs.addDoubleAttr("measFilter", Visualize::VisMeasFilter, UNUSED_DOUBLE,"Hz", 3);
 	m_attrs.addEnumAttr("measSampleMode", Visualize::VisMeasSampleMode, SAMPLE_AVERAGE, sampleModeConv);    
    
	m_attrs.addULongAttr("measSample", Visualize::VisMeasSample, UNUSED_LONG);
	m_attrs.addDoubleAttr("measFrequency", Visualize::VisMeasFrequency, UNUSED_DOUBLE,"Hz", 3);  
	m_attrs.addULongAttr("measPeriodic", Visualize::VisMeasPeriodic, UNUSED_LONG);
	m_attrs.addDoubleAttr("measDelay", Visualize::VisMeasDelay, UNUSED_DOUBLE,"Hz", 3);    
    
 	m_attrs.addEnumAttr("slewRate", Visualize::VisSlewRate, SLEW_NORMAL, slewRateConv);    
 	m_attrs.addEnumAttr("compensation", Visualize::VisCompensation, COMP_NORMAL, compConv);    
    
	m_attrs.addDoubleAttr("limitHi", Visualize::VisLimitHi, UNUSED_DOUBLE,"", 3);    
	m_attrs.addDoubleAttr("limitLo", Visualize::VisLimitLo, UNUSED_DOUBLE,"", 3);    
	m_attrs.addDoubleAttr("measResult", Visualize::VisResult, INVALIDMEASVALUE,"", 3);    
 	m_attrs.addStringAttr("measPassFail", Visualize::VisPassFail, "");    

	for (int i=0; i<Visualize::VisMaxParam; i++) {
		m_paramModifyFlag[i] = false;
	}
	m_paramModifyFlagCollection=0;
}

CSCVisualizeVis::~CSCVisualizeVis()
{
	if (m_signal) {
		delete m_signal;
	}

	if (m_paramModifyFlagCollection) {
		delete m_paramModifyFlagCollection;
	}
    
  
}

CSCVisualizeVis::CSCVisualizeVis(const CSCVisualizeVis&	source)
{
    if (&source != this) {
        copyData(source);
    }
}

CSCVisualizeVis &CSCVisualizeVis::operator=(const CSCVisualizeVis&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}


bool CSCVisualizeVis::setAttribute(std::string const & attributeName, std::string const & value,  bool setModify)
{
   CSCVisualizeAttr * attr =   m_attrs[attributeName];
    
   if(attr)
   {
      attr->setValue(value);   
      
      if(setModify && attr->getParnum() != -1)
     	  setModifyFlag(attr->getParnum(), true);
      
      return true;
   }     
   
   return false;
}


void CSCVisualizeVis::copyData(const CSCVisualizeVis&	source)
{
	m_signal =  new CSCCmdSignal(*(source.getSignal()));

    m_attrs = source.m_attrs;
        
	for (int i=0; i<Visualize::VisMaxParam; i++) {
		m_paramModifyFlag[i] = source.getModifyFlag(i);
	}
	addModifyFlagToCollection();
}

void CSCVisualizeVis::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeVis::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);

    // marshal all elments of the attribute collection
    m_attrs.toXml(parent);
    
	// child nodes
    DOMElement* elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	// signals
	if (m_signal) {
		string name = nodeFactory->getObjName(m_signal->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_signal->marshal(elem);
	}

	// modify flags
	if (m_paramModifyFlagCollection) {
		string name = nodeFactory->getObjName(m_paramModifyFlagCollection->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_paramModifyFlagCollection->marshal(elem);
	}
}

void CSCVisualizeVis::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeVis::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

	// attributes
    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
	
            setAttribute(name, value, false);

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}

	// child nodes
    DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){

	    char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
	    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
		if (dynamic_cast <CSCCmdSignal *>(result) != 0) {
			result->unmarshal((DOMElement *)child);
			m_signal = (CSCCmdSignal *) result;	
		}
		else if (dynamic_cast <CSCCmdIntCollection *>(result) != 0) {
			m_paramModifyFlagCollection = (CSCCmdIntCollection *)result;
		    m_paramModifyFlagCollection->unmarshal((DOMElement *)child);
		}

	    XMLString::release(&name);
	}
}

// add modify flags from array to collection
void CSCVisualizeVis::addModifyFlagToCollection()
{
	m_paramModifyFlagCollection = new CSCCmdIntCollection();
	for (int i=0; i<Visualize::VisMaxParam; i++) {
		unsigned int flag = 0;
		if (m_paramModifyFlag[i]){
			flag = 1;
		}
		m_paramModifyFlagCollection->add(flag);
	}
}


