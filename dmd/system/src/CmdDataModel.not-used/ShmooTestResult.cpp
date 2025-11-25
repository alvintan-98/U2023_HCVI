#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestResult.h"
#include "CmdNodeFactory.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
//##ModelId=40649D0C00A4
string CSCShmooTestResult::toString()
{
    ostringstream ostr;
    
    if (m_measValue == UNUSED_DOUBLE) {
	if ( m_status == SHMOO_PASS ) {
            ostr<<".";
	}
        else if (m_status == SHMOO_FAIL) {
	    ostr<<"*";
	}
        else {
	    ostr<<" ";
        }
    }
    else {
	ostr<<m_measValue;
    }
    cout<<"X:"<<m_X<<"Y:"<<m_Y;
    m_buffer = ostr.str();
    return m_buffer;
}

//put command name in XML doc.
//<ShmooTestResult>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
//</ShmooTestResult>        
//##ModelId=40649D0C00C3
void CSCShmooTestResult::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestResult::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	
    char data[256];
    // m_X - X Axis 
    ltoStr(m_X, data);
    parent->setAttribute(X("X"), X(data));
    // m_Y - Y Axis
    ltoStr(m_Y, data);
    parent->setAttribute(X("Y"), X(data));

	ftoStr(m_Xvalue, data);
	parent->setAttribute(X("Xvalue"), X(data));

	ftoStr(m_Yvalue, data);
	parent->setAttribute(X("Yvalue"), X(data));

    // test status
    ltoStr(m_status, data);
    parent->setAttribute(X("Status"), X(data));
    // fail cycle.
    ltoStr(m_failCycle, data);
    parent->setAttribute(X("FailCycle"), X(data));
    // fail loc.
    ltoStr(m_failLoc, data);
    parent->setAttribute(X("FailLoc"), X(data));
	parent->setAttribute(X("FailVec"), X(m_failVec.c_str()));
    // meas value
    ftoStr(m_measValue, data);
    parent->setAttribute(X("MeasValue"), X(data));

	if (m_isTransCell == true ) {
		parent->setAttribute(X("TransCell"), X("1"));
	}
	else {
		parent->setAttribute(X("TransCell"), X("0"));
	}
}

//unmarshal the XML doc to set the command name. 
// <ShmooTestResult>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
// <\ShmooTestResult>                 
//##ModelId=40649D0C00CE
void CSCShmooTestResult::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestResult::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    // parent is the root element.
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right. 
	   char *value = XMLString::transcode(pAttributeNode->getValue());
	   switch  (i) 
	   {
		   // the attribute is alphabet order.
	   case 0:
	       m_failCycle = atol(value);
	       break;
		case 1:
	       m_failLoc = atol(value);
	       break;
		case 2:
		   m_failVec = value;
	   case 3:
			m_measValue = strtod(value,0);
	       break;
	   case 4:
	       m_status = static_cast<SHMOO_RESULT>(atoi(value));
	       break;
	   case 5:
		   m_isTransCell = atoi(value) == 0 ? false : true;
		   break;
	   case 6:
			m_X = atol(value);
	       break;
	   case 7:
			m_Xvalue = strtod(value, 0);
			break;
	   case 8:
			m_Y = atol(value);
			break;
	   case 9:
		   m_Yvalue = strtod(value, 0);
		   break;
	   default:
	       break;
	   }
	       
	   XMLString::release(&value);
	}
    }
}


//##ModelId=40649D0C014F
CSCShmooTestResult::CSCShmooTestResult()
{
	m_X = m_Y = m_failCycle = m_failLoc = m_repeatCnt = UNUSED_LONG;
	m_measValue = m_Xvalue = m_Yvalue = UNUSED_DOUBLE;
	m_status = SHMOO_NOT_RUN;
	m_isTransCell = false;
}

void CSCShmooTestResult::copyData(const CSCShmooTestResult &inData)
{
	m_failLoc = inData.getFailLoc();
	m_failCycle = inData.getFailCycle();
	m_X = inData.getX();
	m_Y = inData.getY();
	m_Xvalue = inData.getXvalue();
	m_Yvalue = inData.getYvalue();
	m_measValue = inData.getMeasValue();
	m_status = inData.getStatus();
	m_failVec= inData.getFailVec();
	m_repeatCnt = inData.getFailRptCnt();
	m_isTransCell = inData.isTransCell();
}

CSCShmooTestResult &CSCShmooTestResult::operator=(const CSCShmooTestResult &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


//##ModelId=40649D0C0158
CSCShmooTestResult::~CSCShmooTestResult()
{
}

