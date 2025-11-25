#include <iostream>
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "ShmooSetup.h"
#include "CmdNodeFactory.h"
#include "ShmooParamLevel.h"
#include "ShmooParamTime.h"
#include "ShmooParamPeriod.h"
#include "ShmooParamDpsVForce.h"
#include "ShmooParamDpsIlimit.h"
#include "ShmooParamVis.h"
#include "ShmooParamHdvi.h"
#include "ShmooParamPinPmu.h"
#include "ShmooParamSpec.h"
#include "ShmooParamUserDefined.h"
#include "ShmooParamTestMethod.h"
#include "ShmooParamMeasureGraph.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
//##ModelId=40649D0B00B7
string CSCShmooSetup::toString()
{
	return "";
}

//
//put command name in XML doc.
//<Shmoo Setup>
//    <Setup Name = 'mySetup' >
//        <Period TimingName = 'myTiming'
//                Signal = 'mySig'>
//        <\Period>
//    <\Setup>
//</Shmoo Setup>        
//##ModelId=40649D0B00B9
void CSCShmooSetup::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    DOMDocument *doc = elem->getOwnerDocument();
#if 0
    DOMElement * elem = doc->createElement(X("ShmooSetup"));
    parent->appendChild(elem);
#endif
    if ( !m_setupName.empty()){
        elem->setAttribute(X("Name"), X(m_setupName.c_str()));
    }
    char data[256];
    // step count.
    ltoStr(m_step, data);
    elem->setAttribute(X("Step"), X(data));
    // set axis (X or Y ).
    if ( m_axis != SHMOO_UNKNOWN) {
        ltoStr(m_axis, data);
        elem->setAttribute(X("Axis"), X(data));
    }
    // set delay time.
    ftoStr(m_delay, data);
    elem->setAttribute(X("Delay"), X(data));

    vector <CSCShmooParamData *>::iterator pos;
    if ( !m_param.empty() ) {
	string name;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_param.begin(); pos != m_param.end(); ++pos ) {
	    eXMLObjectType paramType = (*pos)->getParamType();
	    if ( paramType == UserParam ) {
	//	name = (*pos)->getParamName();
            name = "UserParam";
	    }
	    else {
		// the paramType is to seperate Vih, Vil, ....
		// Since all levels are same class type.
	        name = nodeFactory->getObjName((*pos)->getParamType());
	    }
	    if ( name.empty() ) {
		    //throw exception.
		    ;
	    }
	    DOMElement *subelem;
            subelem = doc->createElement(X(name.c_str()));
            elem->appendChild(subelem);
	    (*pos)->marshal(subelem);
	}
    }
}

//unmarshal the XML doc to set the command name. 
// <ShmooSetup>
//     <Setup name = "mySetup">
//          <Xparam name = "Period" start = "10.0e-9" stop = "100.0e-9" >
//              <Period Timing = "myTiming" Signal = "mySig"\>
//          <\Xparam>
//          <Yparam name = "Vih" start = "1.0" stop = "5.0" >
//              <Vih DCName = "myDC" Signal = "mySig" \>
//          <\Yparam>
//     <\Setup>
// <\ShmooSetup>                 
//##ModelId=40649D0B00C2
void CSCShmooSetup::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMNode *child = parent;
    // search for ShmooSetup.a
  
	    DOMNamedNodeMap *pAttributes = child->getAttributes();
	    int nSize = pAttributes->getLength();
	    for(int i=0;i<nSize;++i) {
	       DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
              // get attribute name
              char *name = XMLString::transcode(pAttributeNode->getName());
	      if ( !strcmp(name, "Name")) {
                // the format is one attribute name = 'mySetup'
                  char *value = XMLString::transcode(pAttributeNode->getValue());
                  m_setupName = value;
                  XMLString::release(&value);
	      }
	      else if ( !strcmp(name, "Step")) {
		      char *value = XMLString::transcode(pAttributeNode->getValue());
		      m_step = atoi(value);
		      XMLString::release(&value);
	      }
	      else if ( !strcmp(name, "Axis")) {
		      char *value = XMLString::transcode(pAttributeNode->getValue());
		      m_axis = static_cast <SHMOO_AXIS>(atoi(value));
		      XMLString::release(&value);
	      }
          else if ( !strcmp(name, "Delay")) {
              char *value = XMLString::transcode(pAttributeNode->getValue());
              m_delay = strtod(value, 0);
              XMLString::release(&value);
          }
	      XMLString::release(&name);
	    }

	    DOMNode *subchild;
            CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
            for (subchild = child->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
	    // skip empty text node.
                if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
	            continue;
                }
                char *name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
	        CSCCmdResult *param = nodeFactory->getObject(name);
			if ( param == 0 ) {
				CSCErrorCmdInvalidParamException e("CSCShmooSetup::umarshal-Invalid param");
				e.setFormattedMessage(e.getFormat(), "Parameter", name, "eXMLObjectType");
				THROW_FORMAT(e);
			}
	        ((CSCShmooParamData *)param)->unmarshal((DOMElement *) subchild);
		// the param type to seperate for Vih, Vil....
		// All levels are same class type.
		((CSCShmooParamData *)param)->setParamType(nodeFactory->getObjTypeByName(name));
	        addParam((CSCShmooParamData *)param);
	        XMLString::release(&name);
	    }
//	}
    //}
}


//##ModelId=40649D0B0111
CSCShmooSetup::CSCShmooSetup() :
    m_buffer(""),
    m_setupName(""),
    m_axis(SHMOO_UNKNOWN),
    m_step(0),
    m_min(0.0),
    m_max(0.0),
    m_delay(0.0),
    m_lastPassFail(PASS),
    m_firstPassFail(PASS)
    
{
}

//##ModelId=407CA1A3006E
void CSCShmooSetup::copyData(const CSCShmooSetup &inData) 
{
	m_setupName = inData.getSetupName();
	m_axis = inData.getAxis();
	m_min = inData.getMinLimit();
	m_max = inData.getMaxLimit();
    m_delay = inData.getDelay();
	m_firstPassFail = inData.getFirstPassFail();
	m_lastPassFail = inData.getLastPassFail();
	m_step = inData.getStep();
	std::vector <CSCShmooParamData *> params = inData.getParam();
	std::vector <CSCShmooParamData *>::iterator pos;
	for ( pos = params.begin(); pos != params.end(); ++pos) {
	   if (dynamic_cast<CSCShmooParamLevel *>(*pos) != 0) {
	       CSCShmooParamLevel *param = new CSCShmooParamLevel;
	       *param = *dynamic_cast<CSCShmooParamLevel *>(*pos);
	       addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamPeriod *>(*pos) != 0) {
		CSCShmooParamPeriod *param = new CSCShmooParamPeriod;
	       *param = *dynamic_cast<CSCShmooParamPeriod *>(*pos);
	       addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamTime *>(*pos) != 0) {
		CSCShmooParamTime *param = new CSCShmooParamTime;
	       *param = *dynamic_cast<CSCShmooParamTime *>(*pos);
	       addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamDpsVForce *>(*pos) != 0) {
		   CSCShmooParamDpsVForce *param = new CSCShmooParamDpsVForce;
		   *param = *dynamic_cast<CSCShmooParamDpsVForce *>(*pos);
		   addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamDpsIlimit *>(*pos) != 0) {
		   CSCShmooParamDpsIlimit *param = new CSCShmooParamDpsIlimit;
		   *param = *dynamic_cast<CSCShmooParamDpsIlimit *>(*pos);
		   addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamVis *>(*pos) != 0 ) {
			CSCShmooParamVis *param = new CSCShmooParamVis;
			*param = *dynamic_cast<CSCShmooParamVis *>(*pos);
			addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamHdvi *>(*pos) != 0 ) {
			CSCShmooParamHdvi *param = new CSCShmooParamHdvi;
			*param = *dynamic_cast<CSCShmooParamHdvi *>(*pos);
			addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamPinPmu *>(*pos) != 0 ) {
			CSCShmooParamPinPmu *param = new CSCShmooParamPinPmu;
			*param = *dynamic_cast<CSCShmooParamPinPmu *>(*pos);
			addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamSpec *>(*pos) != 0 ) {
			CSCShmooParamSpec *param = new CSCShmooParamSpec;
			*param = *dynamic_cast<CSCShmooParamSpec *>(*pos);
			addParam(param);
	   }
	   else if ( dynamic_cast<CSCShmooParamUserDefined *>(*pos) != 0 ) {
			  CSCShmooParamUserDefined *param = new CSCShmooParamUserDefined;
			  *param = *dynamic_cast<CSCShmooParamUserDefined *>(*pos);
			  addParam(param);
	   }
	   else if (dynamic_cast<CSCShmooParamTestMethod*>(*pos) != 0 ) {
			addParam(new CSCShmooParamTestMethod(
			  *dynamic_cast<CSCShmooParamTestMethod*>(*pos)));
	   }
	   else if ( dynamic_cast<CSCShmooParamMeasureGraph *>(*pos) != 0 ) {
			  CSCShmooParamMeasureGraph *param = new CSCShmooParamMeasureGraph;
			  *param = *dynamic_cast<CSCShmooParamMeasureGraph *>(*pos);
			  addParam(param);
	   }
	}
}
// overload operator =
//##ModelId=407CA1A2029D
CSCShmooSetup &CSCShmooSetup::operator=(const CSCShmooSetup &inData)
{
	if ( &inData != this ) {
	    copyData(inData);
	}
	return *this;
}


//##ModelId=40649D0B011B
CSCShmooSetup::~CSCShmooSetup()
{
    vector <CSCShmooParamData *>::iterator pos;
    for ( pos = m_param.begin(); pos != m_param.end(); ++pos ) {
	if ((*pos) == 0 ) {
	    continue;
	}
	delete (*pos);
    }
    m_param.clear();
}
