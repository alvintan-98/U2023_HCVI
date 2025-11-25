#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "WaveformParams.h"
#include "CmdNodeFactory.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//put command name in XML doc.
//<WaveformParams Status = 0 WaveData= 'VCD....'>
//      
//</WaveformParams>        
void CSCCmdWaveformParams::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWaveformParams::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), " Executive");
        THROW_FORMAT(e);
    }
    DOMDocument *doc = elem->getOwnerDocument();
    char data[256];
    // m_status 
    if ( m_startCycle != -1 ) {
        lltoStr(m_startCycle, data);
        elem->setAttribute(X("StartCycle"), X(data));
    }
    if ( m_stopCycle != -1 ) {
        lltoStr(m_stopCycle, data);
        elem->setAttribute(X("StopCycle"), X(data));
    }
    if ( m_startTime != -1 ) {
        lltoStr(m_startTime, data);
        elem->setAttribute(X("StartTime"), X(data));
    }
    if ( m_stopTime != -1 ) {
        lltoStr(m_stopTime, data); 
        elem->setAttribute(X("StopTime"), X(data));
    }
    if ( m_failBefore != -1 ) {
        lltoStr(m_failBefore, data); 
        elem->setAttribute(X("FailBefore"), X(data));
    }
    if ( m_failAfter != -1 ) {
        lltoStr(m_failAfter, data);
        elem->setAttribute(X("FailAfter"), X(data));
    }
    if ( !m_startAddress.empty() ) {
        elem->setAttribute(X("StartAddr"), X(m_startAddress.c_str()));
    }
    if ( !m_startAddress.empty()) { 
        elem->setAttribute(X("StopAddr"), X(m_stopAddress.c_str())); 
    }
    if ( m_startVecIter != -1 ) {
        lltoStr(m_startVecIter, data);
        elem->setAttribute(X("StartVecIter"), X(data));
    }
    if ( m_stopVecIter != -1 ) {
        lltoStr(m_stopVecIter, data);
        elem->setAttribute(X("StopVecIter"), X(data));
    }
    if ( m_startScanOffset != -1 ) {
        lltoStr(m_startScanOffset, data);
        elem->setAttribute(X("StartScanOffset"), X(data));
    }
    if ( m_stopScanOffset != -1 ) {
        lltoStr(m_stopScanOffset, data);
        elem->setAttribute(X("StopScanOffset"), X(data));
    }
    ltoStr(m_captureMode, data);
    elem->setAttribute(X("CaptureMode"), X(data));
    ltoStr(m_site, data);
    elem->setAttribute(X("Site"), X(data));
    ftoStr(m_step, data);
    elem->setAttribute(X("Step"), X(data));
    for (std::vector<std::string>::const_iterator pos = m_sigNames.begin();
              pos != m_sigNames.end(); ++pos) { 
        DOMElement *subelem = doc->createElement(X("Signal")); 
        subelem->setAttribute(X("Name"), X(pos->c_str()));
        elem->appendChild(subelem); 
       // DOMText *value = doc->createTextNode(X(pos->c_str()));
       // subelem->appendChild(value);
    }
    for (std::vector<std::string>::const_iterator pos = m_actualSigNames.begin();
              pos != m_actualSigNames.end(); ++pos) {
        DOMElement *subelem = doc->createElement(X("ActualSignal"));
        elem->appendChild(subelem);
        subelem->setAttribute(X("Name"), X(pos->c_str()));

        double hi, lo, range;
        if ( getCompareLevel(*pos, hi, lo, range)) {
            ftoStr(hi, data);
            subelem->setAttribute(X("CompareHi"), X(data));
            ftoStr(lo, data);
            subelem->setAttribute(X("CompareLo"), X(data));
            ftoStr(range, data);
            subelem->setAttribute(X("Range"), X(data));
        }
   //     DOMText *value = doc->createTextNode(X(pos->c_str())); 
   //     subelem->appendChild(value); 
    }

    
}

//unmarshal the XML doc to set the command name. 
void CSCCmdWaveformParams::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWaveformParams::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), " Executive");
        THROW_FORMAT(e);
    }
        // parent is the root element.
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            char *name = XMLString::transcode(pAttributeNode->getName());
                // get attribute value. The order has to be right. 
	        char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "StartCycle") ) {
	            m_startCycle = atoll(value);
            } else if ( !strcmp(name, "StopCycle")) {
                    m_stopCycle = atoll(value);
            }
            else if ( !strcmp(name, "StartTime")) {
                    m_startTime = atoll(value);
            }
            else if ( !strcmp(name, "StopTime")) { 
                    m_stopTime = atoll(value);
            }
            else if ( !strcmp(name, "FailBefore")) {
                    m_failBefore = atoll(value);
            }
            else if ( !strcmp(name, "FailAfter")) {
                    m_failAfter = atoll(value);
            }
            else if ( !strcmp(name, "StartAddr")) {
                    m_startAddress = value;
            }
            else if ( !strcmp(name, "StopAddr")) {
                    m_stopAddress = value;
            }
            else if ( !strcmp(name, "StartVecIter")) {
                    m_startVecIter = atoll(value);
            }
            else if ( !strcmp(name, "StopVecIter")) {
                    m_stopVecIter = atoll(value);
            }
            else if ( !strcmp(name, "StartScanOffset")) {
                    m_startScanOffset = atoll(value);
            }
            else if ( !strcmp(name, "StopScanOffset")) {
                    m_stopScanOffset = atoll(value);
            }
            else if ( !strcmp(name, "CaptureMode")) {
                    m_captureMode = atol(value);
            }
            else if ( !strcmp(name, "Site")) {
                    m_site = atol(value);
            }
            else if ( !strcmp(name, "Step")) {
                    m_step = strtod(value, 0);
            } 
            XMLString::release(&name);
	        XMLString::release(&value);
	    }
    }
    for (DOMNode *child = parent->getFirstChild(); child != 0; child =
              child->getNextSibling()) { 
     //   DOMNode *snode = child->getFirstChild(); 
     //   char *sigName = XMLString::transcode(((DOMCharacterData *)snode)->getData());
        char * tagname = XMLString::transcode(((DOMElement *)child)->getTagName()); 
#if 0
        if ( !strcmp(tagname, "Signal")) {
            m_sigNames.push_back(sigName); 
            continue;
        }
        m_actualSigNames.push_back(sigName);
#endif
        pAttributes = static_cast<DOMElement *>(child)->getAttributes();
        if ( pAttributes) { 
            int nSize = pAttributes->getLength();
            double hi, lo, range;
            bool capLevelDefined = false;
            string sigName;
            for(int i=0;i<nSize;++i) {
                DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i); 
                char *name = XMLString::transcode(pAttributeNode->getName()); 
                // get attribute value. The order has to be right. 
                char *value = XMLString::transcode(pAttributeNode->getValue()); 
                if ( !strcmp(name, "Name")) {
                    if ( !strcmp(tagname, "Signal")) {
                        m_sigNames.push_back(value);
                    }
                    else {
                         m_actualSigNames.push_back(value);
                    }
                    sigName = value;
                }     
                else if ( !strcmp(name, "CompareHi")) {
                    hi = strtod(value, 0);
                    capLevelDefined = true;
                }
                else if ( !strcmp(name, "CompareLo")) {
                    lo = strtod(value, 0);
                    capLevelDefined = true;
                }
                else if ( !strcmp(name, "Range")) {
                    range = strtod(value, 0);
                    capLevelDefined = true;
                }

                XMLString::release(&name);
                XMLString::release(&value);
            }
            if ( capLevelDefined ) {
                cout<<sigName<<":"<<hi<<" "<<lo<<endl;
                setCompareLevels(sigName, hi, lo, range);
            }
        }
        XMLString::release(&tagname);
    }
}

void
CSCCmdWaveformParams::cleanup()
{
    std::map<std::string, CSCWaveToolCompareLevel*>::iterator pos;
    for ( pos = m_compareLevelData.begin(); pos != m_compareLevelData.end();
    ++pos) {
        delete(pos->second);
    }
}

void CSCCmdWaveformParams::copyData(const CSCCmdWaveformParams &inData)
{
	m_startCycle = inData.getStartCycle();
    m_stopCycle = inData.getStopCycle();
    m_startTime = inData.getStartTime();
    m_stopTime = inData.getStopTime();
    m_failBefore = inData.getFailBefore();
    m_failAfter = inData.getFailAfter();
    m_sigNames = inData.m_sigNames;
    m_startAddress=inData.m_startAddress;
    m_stopAddress=inData.m_stopAddress;
    m_startVecIter=inData.m_startVecIter;
    m_stopVecIter=inData.m_stopVecIter;
    m_startScanOffset=inData.m_startScanOffset;
    m_stopScanOffset=inData.m_stopScanOffset;

    if ( !inData.m_compareLevelData.empty() )  {
        std::map<std::string, CSCWaveToolCompareLevel*>::const_iterator pos;
        for ( pos = inData.m_compareLevelData.begin(); pos != inData.m_compareLevelData.end(); ++pos) {
            double hi, lo, range;
            pos->second->getCompareLevels(hi, lo, range);
            CSCWaveToolCompareLevel *data = new
            CSCWaveToolCompareLevel(pos->second->getSignalName(), hi, lo, range);
            m_compareLevelData.insert(make_pair(pos->second->getSignalName(), data));
        }
    }
}

CSCCmdWaveformParams &CSCCmdWaveformParams::operator=(const CSCCmdWaveformParams &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


CSCCmdWaveformParams::~CSCCmdWaveformParams()
{
    cleanup();
}

