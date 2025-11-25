#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecBlockCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdStringCollection.h"
#include <sstream>
#include "serialization.h"
#include <cstring>


using namespace std;
using namespace cscCmdData;
//for stdOut display.

//##ModelId=41B0ADC80092
string CSCSpecBlockCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec Block Collection:"<<endl;
    map <std::string, CSCSpecBlock *>::iterator pos;
    for ( pos = m_specBlocks.begin(); pos != m_specBlocks.end(); ++pos ) {
         ostr<<(pos->second)->toString()<<endl;
    }
    if ( m_specSelectorCol ) {
        ostr<<m_specSelectorCol->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecBlockCollection>
//    < SpecBlock Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = 'sp1'
//                        Expr = '100ns'
//                        Value = '100e-9'>
//              <\variable>
//        <\Category>
//    </SpecBlock>
//    <SpecSelectorCollection>
//        <SpecSelector Name = 'tmode_mix'>
//            <SpecValTypeCollection>
//                <SpecValType Name = 'sp1' Type = 'SPEC_MIN'/>
//            </SpecValTypeCollection>
//        </SpecSelector>
//    </SpecSelectorCollection>
//</SpecBlockCollection>
//    <PatternExecCollection>
//       <PatternExec Name = "func1"
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' <\Category>
//              <Selector> 'tmode_mix' <\Selector>
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//    </PatternExecCollection>
       
//##ModelId=41B0ADC80094
void CSCSpecBlockCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecBlockCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
	setDataName("Spec Sheet");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map <std::string, CSCSpecBlock *>::iterator pos;
    if ( !m_specBlocks.empty() ) {
		for ( pos = m_specBlocks.begin(); pos != m_specBlocks.end(); ++pos ) {
	   		CSCSpecBlock specBlock;
	    	std::string name = nodeFactory->getObjName(specBlock.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
    if ( m_specSelectorCol) {
        CSCSpecSelectorCol specSelectorCol;
        std::string name = nodeFactory->getObjName(specSelectorCol.getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_specSelectorCol->marshal(subelem);
    }
    /*
    if ( m_patternExecCol) {
        CSCPatternExecCol patternExecCol;
        std::string name = nodeFactory->getObjName(patternExecCol.getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_patternExecCol->marshal(subelem);
    } */
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecBlockCol>
//    < SpecBlock Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </specBlock>
//    <SpecSelectorCollection>
//        <SpecSelector Name = 'tmode_mix'>
//            <SpecValTypeCollection>
//                <SpecValType Name = 'sp1' Type = 'SPEC_MIN'/>
//            </SpecValTypeCollection>
//        </SpecSelector>
//    </SpecSelectorCollection>
//    <PatternExecCollection>
//       <PatternExec Name = "func1"
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' <\Category>
//              <Selector> 'tmode_mix' <\Selector>
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//    </PatternExecCollection>
//<\SpecBlockCol>               
//##ModelId=41B0ADC800B2
void CSCSpecBlockCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecBlockCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);

    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
        if ( param == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCSpecBlock::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Param:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
        if ( dynamic_cast<CSCSpecSelectorCol*>(param) !=0) {
            if ( getSpecSelectorCol() == 0 ) {
                setSelectorCol(static_cast<CSCSpecSelectorCol*>(param));
            }
            else {
                m_specSelectorCol->append((CSCSpecSelectorCol*)param);
            }
        }
	/*	else if ( dynamic_cast<CSCPatternExecCol *>(param) != 0 ) {
            if ( getPatternExecCol() == 0 ) {
                setPatternExecCol(static_cast<CSCPatternExecCol*>(param));
            }
            else {
                m_patternExecCol->append((CSCPatternExecCol*)param);
            }
        } */
        else if ( addSpecBlock((CSCSpecBlock *)param) == false) {
            // The block exists.
            // append the new spec block contents to the existing block.
            append((CSCSpecBlock *)param);
            delete param;
        }
        XMLString::release(&name);
    }
}

void CSCSpecBlockCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<string, CSCSpecBlock>::writeValueToRef(stream, m_specBlocks, pParam);
        if (m_specSelectorCol)
        {
            writeStream(stream, true);
            m_specSelectorCol->serialize(stream, true, pParam);
        }
        else
        {
            writeStream(stream, false);
        }
    }
    else
    {
        //clear();
        mapIO<string, CSCSpecBlock>::readValueToRef(stream, m_specBlocks, pParam);
        bool bSpecSelCol;
        readStream(stream, bSpecSelCol);
        if (bSpecSelCol)
        {
            if (m_specSelectorCol == 0)
            {
                m_specSelectorCol = new CSCSpecSelectorCol();
            }
            m_specSelectorCol->serialize(stream, false, pParam);
        }
    }
}

// search spec block.
//##ModelId=41B0ADC801DE
CSCSpecBlock *CSCSpecBlockCol::getSpecBlock(const std::string &name)
{
    map<string, CSCSpecBlock*>::iterator pos;
    if ((pos = m_specBlocks.find(name)) != m_specBlocks.end()) {
        return pos->second;
    }
    return 0;
}
// append a spec block to collection.
//##ModelId=41B0ADC800E2
void CSCSpecBlockCol::append(CSCSpecBlock *specBlock)
{
    CSCSpecBlock *spec = getSpecBlock(specBlock->getName());
    spec->append(specBlock->getSpecCatCol());
}


//##ModelId=41B0ADC801CA
CSCSpecBlockCol::CSCSpecBlockCol()
{
    m_specSelectorCol = 0;
	m_specBlocks.clear();
}
                        
//##ModelId=41B0ADC801E7
CSCSpecBlockCol::~CSCSpecBlockCol()
{
    clear();
}

void CSCSpecBlockCol::clear()
{
    map <std::string, CSCSpecBlock *>::iterator pos;
    for ( pos = m_specBlocks.begin(); pos != m_specBlocks.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_specBlocks.clear();
 //   delete m_patternExecCol;
    if (m_specSelectorCol)
    {
        delete m_specSelectorCol;
        m_specSelectorCol = 0;
    }
}

// return true, add success. false, exist, not added.
//##ModelId=41B0ADC801CB
bool CSCSpecBlockCol::addSpecBlock(CSCSpecBlock *specBlock)
{
    map <std::string, CSCSpecBlock *>::iterator pos;
    if ( (pos = m_specBlocks.find(specBlock->getName())) == m_specBlocks.end())
    {
        m_specBlocks[specBlock->getName()] = specBlock;
        return true;
    }
    return false;
}


//##ModelId=41B0ADC801FC
void CSCSpecBlockCol::copyData(const CSCSpecBlockCol &inData)
{
    map <string, CSCSpecBlock *>::const_iterator pos;
    const map <string, CSCSpecBlock *> &specBlocks = inData.getSpecBlocks();
    CSCSpecBlock * specBlock;
    clear();
    for ( pos = specBlocks.begin(); pos != specBlocks.end(); ++pos ) {
        specBlock = new CSCSpecBlock;
        *specBlock = *(pos->second);
        addSpecBlock(specBlock);
    }
    CSCSpecSelectorCol *inSelCol = inData.getSpecSelectorCol();
    if ( inSelCol ) {
        CSCSpecSelectorCol *selCol = new CSCSpecSelectorCol;
        *selCol = *inSelCol;
        m_specSelectorCol = selCol;
    }
}


//##ModelId=41B0ADC80088
CSCSpecBlockCol &CSCSpecBlockCol::operator=(const CSCSpecBlockCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


std::string CSCSpecBlockCol::toSTILString()const
{
	std::ostringstream ostr;
	std::map <std::string, CSCSpecBlock *>::const_iterator pos;
    for ( pos = m_specBlocks.begin(); pos != m_specBlocks.end(); ++pos ) {
		ostr << (pos->second)->toSTILString() << std::endl;
    }

	if (m_specSelectorCol) {
        ostr << m_specSelectorCol->toSTILString() << std::endl;
    }

	std::string stilStr = ostr.str();
	return stilStr;
}



