#include <iostream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "PatternBurst.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>
#include "PatternExec.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>
#include "CSCRtomVersion.h"
#include <string>
#include "CSCRtomResources.h"

using namespace std;
using namespace cscCmdData;

string CSCPatternBurst::toString()
{
    ostringstream ostr;
    ostr<<"Pattern Burst:"<<m_name<<endl;

    const std::vector<CSCPatBurstPatListItemBase*>& patList = getPatList();
    std::vector<CSCPatBurstPatListItemBase*>::const_iterator it;
    for(    it = patList.begin();
            it != patList.end();
            ++it)
    {
        ostr << "\t\t" << (*it)->getPatternName();
        std::string startLabel = (*it)->getStartLabel();
        std::string stopLabel = (*it)->getStopLabel();

        if( "" == startLabel && "" == stopLabel )
        {
        }
        else
        {
            ostr << "{";

            if( "" != startLabel )
            {
                ostr << " Start " << startLabel << ";";
            }
    
            if( "" != stopLabel )
            {
                ostr << " Stop " << stopLabel << ";";
            }

            ostr << "}";
        }                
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
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//<\PatternExecCol>       
void CSCPatternBurst::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternBurst::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }

    //>>CSC00060398
    //"PatFile" marshal is moved to CSCPatBurstPatList::marshal, see bellow
    /*DOMDocument *doc = elem->getOwnerDocument();
    if ( !m_patFiles.empty() ) {
        vector <string>::iterator pos;
        for (pos = m_patFiles.begin(); pos != m_patFiles.end(); ++pos) {
            DOMElement *subelem = doc->createElement(X("PatFile"));
            elem->appendChild(subelem);
            DOMText *value = doc->createTextNode(X(pos->c_str()));
            subelem->appendChild(value);
        }
    }*/
    
    m_patBurstPatList.marshal( elem );
    //<<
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
void CSCPatternBurst::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternBurst::unmarshal - Null pointer");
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
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

    //>>CSC00060398
    if ( CSCRtomVersion::getInterface()->getFileVersion() < CSC::DMD::RTOMFORMAT_VER26 )
    {
        DOMNode *child;
        for ( child = elem->getFirstChild(); child != 0; child = child->getNextSibling()) {
            // skip empty text node.
            if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
                continue;
            }
            
            DOMNode *snode = child->getFirstChild();
            char *data = XMLString::transcode(((DOMCharacterData *)snode)->getData());
            
            //m_patFiles.push_back(data);
            CSCPatBurstPatListItemRTOM* pItem = new CSCPatBurstPatListItemRTOM();
            pItem->setPatternName( data );
            m_patBurstPatList.addPatListItem( pItem );
              
            XMLString::release(&data);
        }
    }
    else
    {
        m_patBurstPatList.unmarshal( elem );
    }
    //<<
}


void CSCPatternBurst::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        //>>CSC00060398 
        //vectorIO<string>::writeValue(stream, m_patFiles);
        m_patBurstPatList.serialize( stream, bSave, pParam );
        //<<
    }
    else
    {
        //clear();
        readStream(stream, m_name);
        //>>CSC00060398 
        //create a patListItem w/o Start/Stop lebels if the version is lower than CSC::DMD::RTOMFORMAT_VER26
        if ( CSCRtomVersion::getInterface()->getFileVersion() < CSC::DMD::RTOMFORMAT_VER26 )
        {
            vector<string> patFiles;
            vector<string>::iterator it;
            vectorIO<string>::readValue( stream, patFiles );

            for(    it = patFiles.begin();
                    it != patFiles.end();
                    ++it )
            {
                CSCPatBurstPatListItemRTOM* pItem = new CSCPatBurstPatListItemRTOM();
                pItem->setPatternName( *it );
                m_patBurstPatList.addPatListItem( pItem );
            }
        }
        else//if vesrion is higher than CSC::DMD::RTOMFORMAT_VER26, then serialize it in a separeate function
        {
            m_patBurstPatList.serialize( stream, bSave, pParam );
        }
        //<<
    }
}

bool CSCPatternBurst::isMatch(CSCPatternBurst *patternBurst)
{
    return ( m_patBurstPatList == patternBurst->m_patBurstPatList );
}


CSCPatternBurst::~CSCPatternBurst()
{
    m_patBurstPatList.clear();
}

void CSCPatternBurst::copyData(const CSCPatternBurst &inData)
{
    m_name = inData.getName();
    //m_patFiles = inData.getPatFiles();
    m_patBurstPatList = inData.m_patBurstPatList;
	m_lineNumber = inData.m_lineNumber;
}


CSCPatternBurst &CSCPatternBurst::operator=(const CSCPatternBurst &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCPatternBurst::toSTILString()const
{
	ostringstream ostr;
	ostr << *this;
 	std::string stilStr = ostr.str();
	return stilStr;
}


std::ostream& operator<<(std::ostream& stream, const CSCPatternBurst& object)
{
	
    stream << "PatternBurst " << CSC::STIL::quoteName(object.getName());
	stream << " {" << std::endl << CSCCmdResult::m_tabSpace << "PatList {" << std::endl;
    const std::vector<CSCPatBurstPatListItemBase*>& patList = object.getPatList();
    std::vector<CSCPatBurstPatListItemBase*>::const_iterator it;
    for(    it = patList.begin();
            it != patList.end();
            ++it)
    {
        std::string patternName = (*it)->getPatternName();
        std::string startLabel = (*it)->getStartLabel();
        std::string stopLabel = (*it)->getStopLabel();

        stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSC::STIL::quoteName( patternName );
        if( "" == startLabel && "" == stopLabel )
        {
            stream <<";" << std::endl;
        }
        else
        {
            stream << " { ";

            if( "" != startLabel )
            {
                stream << "Start " << CSC::STIL::quoteName( startLabel ) << "; ";
            }
    
            if( "" != stopLabel )
            {
                stream << "Stop " << CSC::STIL::quoteName( stopLabel ) << ";";
            }

            stream << " }" << std::endl;
        }    
    }


	stream << CSCCmdResult::m_tabSpace << "}" << std::endl << "}" << std::endl
	  << std::endl;

    return stream;
}
