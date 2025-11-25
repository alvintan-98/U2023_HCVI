#include <iostream>
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "ShmooSetupCollection.h"
#include "ShmooTestMethodFunc.h"
#include "ShmooTestMethodDps.h"
#include "ShmooTestMethodVis.h"
#include "ShmooTestMethodHdvi.h"
#include "ShmooTestMethodADCMeas.h"
#include "ShmooTestMethodPinPmu.h"
#include "ShmooTestMethodUserDefined.h"
#include "ShmooTestMethodTestObject.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCShmooSetupCollection::toString()
{
	return "";
}

void CSCShmooSetupCollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
		CSCErrorInvalidPointerException e("CSCShmooSetupCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	setDataName("Shmoo Setup");
	CSCCmdResult::marshal(elem);	
	DOMDocument *doc = elem->getOwnerDocument();
   // DOMElement * elem = doc->createElement(X("ShmooSetupCollection"));
   // parent->appendChild(elem);
	char data[256];
	ltoStr(m_method, data);
	elem->setAttribute(X("SrchMethod"), X(data));
	ltoStr(m_type, data);
	elem->setAttribute(X("SrchType"), X(data));
	ltoStr(m_xStartEnd, data);
	elem->setAttribute(X("XstartEnd"), X(data));
	ltoStr(m_PMXStartEnd, data);
	elem->setAttribute(X("PMXstartEnd"), X(data));
	ltoStr(m_yStartEnd, data);
	elem->setAttribute(X("YstartEnd"), X(data));
	ltoStr(m_fastMethod, data);
	elem->setAttribute(X("FastMethod"), X(data));
	if ( !m_XsetupName.empty()) {
		elem->setAttribute(X("XSetup"), X(m_XsetupName.c_str()));
	}
	if ( !m_YsetupName.empty()) {
		elem->setAttribute(X("YSetup"), X(m_YsetupName.c_str()));
	}
	if ( m_XSkip != 0 ) {
		ltoStr(m_XSkip, data);
		elem->setAttribute(X("XSkip"), X(data));
	}
	if ( m_YSkip != 0 ) {
		ltoStr(m_YSkip, data);
		elem->setAttribute(X("YSkip"), X(data));
	}
	if ( m_PMSkip != 0 ) {
		ltoStr(m_PMSkip, data);
		elem->setAttribute(X("PMSkip"), X(data));
	}
	if (m_showFail == true) {
		ltoStr(m_showFail, data);
		elem->setAttribute(X("ShowFail"), X(data));
	}
	if (m_progressive == true) {
		ltoStr(m_progressive, data);
		elem->setAttribute(X("Progressive"), X(data));
	}
	if ( !m_measRangeSetName.empty()) {
		elem->setAttribute(X("MeasRangeSet"), X(m_measRangeSetName.c_str()));
	}
	if ( m_setToHw == true ) {
		elem->setAttribute(X("SetToHw"), X("1"));
	}
	else {
		elem->setAttribute(X("SetToHw"), X("0"));
	}
	if ( m_setToHwX != -1 ) {
		ltoStr(m_setToHwX, data);
		elem->setAttribute(X("SetToHwX"), X(data));
	}
	if ( m_setToHwY != -1 ) {
		ltoStr(m_setToHwY, data);
		elem->setAttribute(X("SetToHwY"), X(data));
	}
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	if ( m_testMethod ) {
		std::string name = nodeFactory->getObjName(m_testMethod->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		m_testMethod->marshal(subelem);
	}
	vector <CSCShmooSetup *>::iterator pos;
	if ( !m_setups.empty() ) {
		for ( pos = m_setups.begin(); pos != m_setups.end(); ++pos ) {
	   		CSCShmooSetup mySetup;
			std::string name = nodeFactory->getObjName(mySetup.getObjType());
			DOMElement * subelem = doc->createElement(X(name.c_str()));
			elem->appendChild(subelem);
			(*pos)->marshal(subelem);
		}
	}
	if (m_measRangeSetCol != 0) {
		std::string name = nodeFactory->getObjName(m_measRangeSetCol->
		  getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		m_measRangeSetCol->marshal(subelem);
	}
}

void CSCShmooSetupCollection::unmarshal(DOMElement *elem)
{
	if ( elem == 0 ) {
		CSCErrorInvalidPointerException e("CSCShmooSetupCollection::unmarshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::unmarshal(elem);
	DOMNamedNodeMap *pAttributes = elem->getAttributes();
	int nSize = pAttributes->getLength();
	for(int i=0;i<nSize;++i) {
		DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
		// get attribute name
		char *name = XMLString::transcode(pAttributeNode->getName());
		char *value = XMLString::transcode(pAttributeNode->getValue());
		if ( !strcmp(name, "SrchMethod")) {
			m_method = static_cast <CSCSearchMethod>( atoi(value));
		}
		else if ( !strcmp(name, "SrchType")) {
		   m_type = static_cast <CSCSearchType> (atoi(value));
		}
		else if ( !strcmp(name, "XstartEnd")) {
		   m_xStartEnd = static_cast <AXIS_START>(atoi(value));
		}
		else if ( !strcmp(name, "PMXstartEnd")) {
			m_PMXStartEnd = static_cast <AXIS_START>(atoi(value));
		}
		else if ( !strcmp(name, "YstartEnd")) {
		   m_yStartEnd = static_cast <AXIS_START>(atoi(value));
		}
		else if ( !strcmp(name, "FastMethod")) {
		   m_fastMethod = static_cast <SHMOO_FAST>(atoi(value));
		}
		else if ( !strcmp(name, "XSetup")) {
		   m_XsetupName = value;
		}
		else if ( !strcmp(name, "YSetup")) {
		   m_YsetupName = value;
		}
		else if ( !strcmp(name, "XSkip")) {
			m_XSkip = atoi(value);
		}
		else if ( !strcmp(name, "YSkip")) {
			m_YSkip = atoi(value);
		}
		else if ( !strcmp(name, "PMSkip")) {
			m_PMSkip = atoi(value);
		}
		else if ( !strcmp(name, "ShowFail")) {
			m_showFail = atoi(value) == 0 ? false : true;
		}
		else if ( !strcmp(name, "Progressive")) {
			m_progressive = atoi(value) == 0 ? false : true;
		}
		else if ( !strcmp(name, "MeasRangeSet")) {
		   m_measRangeSetName = value;
		}
		else if ( !strcmp(name, "SetToHw")) {
			m_setToHw = atoi(value) == 0 ? false : true;
		}
		else if ( !strcmp(name, "SetToHwX")) {
			m_setToHwX = atoi(value);
		}
		else if ( !strcmp(name, "SetToHwY")) {
			m_setToHwY = atoi(value);
		}
		XMLString::release(&name);
		XMLString::release(&value);
	}

	DOMNode *subchild;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
	// skip empty text node.
		if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
		cscCmdData::eXMLObjectType objType = nodeFactory->getObjTypeByName(name);
		CSCCmdResult *param = nodeFactory->getObject(name);
		if ( param == 0 ) {
		   CSCErrorCmdInvalidParamException e("CSCShmooSetup::umarshal-Invalid param");
		   e.setFormattedMessage(e.getFormat(), "Test Method:", name, "eXMLObjectType");
		   THROW_FORMAT(e);
		}
		param->unmarshal((DOMElement *) subchild);
		if (dynamic_cast<CSCShmooSetup *>(param) != 0 ) {
			addSetup((CSCShmooSetup *)param);
			// set width, height used in gui.
			if (((CSCShmooSetup *)param)->getAxis() == SHMOO_X) {
					m_width = ((CSCShmooSetup *)param)->getStep() +1;
			}
			else if (((CSCShmooSetup *)param)->getAxis() == SHMOO_Y) {
					m_height = ((CSCShmooSetup *)param)->getStep() +1;
			}
		} else if (dynamic_cast<CSCShmooTestMethodData*>(param) != 0) {
			m_testMethod = dynamic_cast<CSCShmooTestMethodData*>(param);
			// the test type used to decide to call test() or measure().
			m_testMethod->setTestMethodType(nodeFactory->getTestMethodType(
			  objType));
		} else if (dynamic_cast<CSCShmooMeasureRangeSetCollection*>(param)
		  != 0) {
			m_measRangeSetCol =
			  dynamic_cast<CSCShmooMeasureRangeSetCollection*>(param);
		}
		XMLString::release(&name);
	}
}


CSCShmooSetupCollection::CSCShmooSetupCollection()
{
	m_setups.clear();
	m_method = BINARY;
	m_type = GROUP;
	m_xStartEnd = LEFT;
	m_PMXStartEnd = LEFT;
	m_yStartEnd = BOTTOM;
	m_fastMethod = XFAST;
	m_testMethod = 0;
	m_width = m_height = 0;
	m_XSkip = 0;
	m_YSkip = 0;
	m_PMSkip = 0;
	m_showFail = false;
	m_progressive = false;
	m_measRangeSetCol = 0;
	m_setToHw = false;
	m_setToHwX = -1;
	m_setToHwY = -1;
}

CSCShmooSetupCollection::~CSCShmooSetupCollection()
{
	vector <CSCShmooSetup *>::iterator pos;
	for ( pos = m_setups.begin(); pos != m_setups.end(); ++pos) {
		if ( *pos) {
			delete(*pos);
		}
	}
	m_setups.clear();
	if ( m_testMethod ) {
		delete m_testMethod;
	}
	delete m_measRangeSetCol;
}


void CSCShmooSetupCollection::copyData(const CSCShmooSetupCollection &inData)
{
	m_method = inData.getSrchMethod();
	m_type = inData.getSrchType();
	m_xStartEnd = inData.getXstartEnd();
	m_PMXStartEnd = inData.getPMXStartEnd();
	m_yStartEnd = inData.getYstartEnd();
	m_fastMethod = inData.getFastMethod();
	m_width = inData.getWidth();
	m_height = inData.getHeight();
	m_XSkip = inData.getXSkip();
	m_YSkip = inData.getYSkip();
	m_PMSkip = inData.getPMSkip();
	m_showFail = inData.getShowFail();
	m_progressive = inData.getProgressive();
	m_XsetupName = inData.getXsetupName();
	m_YsetupName = inData.getYsetupName();

	CSCShmooTestMethodData *inMethod = inData.getTestMethod();
	if (dynamic_cast<CSCShmooTestMethodFunc*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodFunc(
		  *(dynamic_cast<CSCShmooTestMethodFunc*>(inMethod)));
	} else if (dynamic_cast<CSCShmooTestMethodDps*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodDps(
		  *(dynamic_cast<CSCShmooTestMethodDps*>(inMethod)));
	} else if (dynamic_cast<CSCShmooTestMethodVis*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodVis(
		  *(dynamic_cast<CSCShmooTestMethodVis*>(inMethod)));
	} else if (dynamic_cast<CSCShmooTestMethodHdvi*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodHdvi(
		  *(dynamic_cast<CSCShmooTestMethodHdvi*>(inMethod)));
	} else if (dynamic_cast<CSCShmooTestMethodADCMeas*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodADCMeas(
		  *(dynamic_cast<CSCShmooTestMethodADCMeas*>(inMethod)));
	} else if (dynamic_cast<CSCShmooTestMethodPinPmu*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodPinPmu(
		  *(dynamic_cast<CSCShmooTestMethodPinPmu*>(inMethod)));
	} else if ( dynamic_cast<CSCShmooTestMethodUserDefined*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodUserDefined(
		  *(dynamic_cast<CSCShmooTestMethodUserDefined*>(inMethod)));
	} else if ( dynamic_cast<CSCShmooTestMethodTestObject*>(inMethod) != 0) {
		m_testMethod = new CSCShmooTestMethodTestObject(
		  *(dynamic_cast<CSCShmooTestMethodTestObject*>(inMethod)));
	}

	vector <CSCShmooSetup *>::iterator pos;
	vector <CSCShmooSetup *> setups = inData.getSetup();
	CSCShmooSetup * mySetup;
	m_setups.clear();
	for ( pos = setups.begin(); pos != setups.end(); ++pos ) {
		mySetup = new CSCShmooSetup;
		*mySetup = *(*pos);
		addSetup(mySetup);
		//m_setups.push_back(mySetup);
	}
	if (inData.m_measRangeSetCol != 0) {
		m_measRangeSetCol = new CSCShmooMeasureRangeSetCollection(*inData.m_measRangeSetCol);
	} else {
		m_measRangeSetCol = 0;
	}
	m_measRangeSetName = inData.m_measRangeSetName;
	m_setToHw = inData.getSetToHw();
	m_setToHwX = inData.getSetToHwX();
	m_setToHwY = inData.getSetToHwY();
}


CSCShmooSetupCollection &CSCShmooSetupCollection::operator=(const CSCShmooSetupCollection &inData)
{
	if ( &inData != this ) {
		copyData(inData);
	}
	return *this;
}

