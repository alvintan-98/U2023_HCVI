#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecSelectorCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include <sstream>
#include "serialization.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCSpecSelectorCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec Selector Collection:"<<endl;
    map <std::string, CSCSpecSelector *>::iterator pos;
    for ( pos = m_specSelectors.begin(); pos != m_specSelectors.end(); ++pos ) {
         ostr<<(pos->second)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecSelectorCol>
//    < SpecSelector Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "Typ"
//              <\variable>
//    </SpecSelector>
//<\SpecSelectorCol>
       
void CSCSpecSelectorCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecSelectorCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }
	setDataName("Spec Selector");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map <std::string, CSCSpecSelector *>::iterator pos;
    if ( !m_specSelectors.empty() ) {
		for ( pos = m_specSelectors.begin(); pos != m_specSelectors.end(); ++pos ) {
	   		CSCSpecSelector specSelector;
	    	std::string name = nodeFactory->getObjName(specSelector.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecSelectorCol>
//    < SpecSelector Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "Typ"
//              <\variable>
//    </specSelector>
//<\SpecSelectorCol>               
//##ModelId=41B0ADC800B2
void CSCSpecSelectorCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecSelectorCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecSelector::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Test Method:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        if ( addSpecSelector((CSCSpecSelector *)param) == false) {
            // The block exists.
            // append the new spec block contents to the existing block.
            append((CSCSpecSelector *)param);
            delete param;
        }
        XMLString::release(&name);
    }
}

void CSCSpecSelectorCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<std::string, CSCSpecSelector>::writeValueToRef(stream, m_specSelectors, pParam);
//cout << "Selectors saved : " << toString() << endl;
    }
    else
    {
        //clear();
        mapIO<std::string, CSCSpecSelector>::readValueToRef(stream, m_specSelectors, pParam);
//cout << "Selectors loaded : " << toString() << endl;
    }
}

// search spec block.
CSCSpecSelector *CSCSpecSelectorCol::getSpecSelector(const std::string &name)
{
//cout << "Selectors present : " << toString() << endl;
    map<string, CSCSpecSelector*>::iterator pos;
    if ((pos = m_specSelectors.find(name)) != m_specSelectors.end()) {
        return pos->second;
    }
    return 0;
}
// append a spec selector to collection.
void CSCSpecSelectorCol::append(CSCSpecSelector *specSelector)
{
    CSCSpecSelector *spec = getSpecSelector(specSelector->getName());
    spec->append(specSelector->getSpecValTypeCol());
}


CSCSpecSelectorCol::CSCSpecSelectorCol()
{
	m_specSelectors.clear();
}
                        
CSCSpecSelectorCol::~CSCSpecSelectorCol()
{
    clear();
}

void CSCSpecSelectorCol::clear()
{
    removeAllSpecSelector();
}

// append the selector block to existing one.
void CSCSpecSelectorCol::append(CSCSpecSelectorCol *selectorCol)
{
    map <std::string, CSCSpecSelector *> selectors = selectorCol->getSpecSelectors();
    map <std::string, CSCSpecSelector *>::iterator pos;
    for ( pos = selectors.begin(); pos != selectors.end(); ++pos) {
        if (addSpecSelector(pos->second) == false) {
            append(pos->second);
            delete pos->second;
        }
    }        
}
// return true, add success. false, exist, not added.
bool CSCSpecSelectorCol::addSpecSelector(CSCSpecSelector *specSelector)
{
    map <std::string, CSCSpecSelector *>::iterator pos;
    if ( (pos = m_specSelectors.find(specSelector->getName())) == m_specSelectors.end())
    {
        m_specSelectors[specSelector->getName()] = specSelector;
        return true;
    }
    return false;
}


void CSCSpecSelectorCol::copyData(const CSCSpecSelectorCol &inData)
{
    map <string, CSCSpecSelector *>::iterator pos;
    map <string, CSCSpecSelector *> specSelectors = inData.getSpecSelectors();
    CSCSpecSelector * specSelector;
    m_specSelectors.clear();
    for ( pos = specSelectors.begin(); pos != specSelectors.end(); ++pos ) {
        specSelector = new CSCSpecSelector;
        *specSelector = *(pos->second);
        addSpecSelector(specSelector);
    }
}


//##ModelId=41B0ADC80088
CSCSpecSelectorCol &CSCSpecSelectorCol::operator=(const CSCSpecSelectorCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


void CSCSpecSelectorCol::removeAllSpecSelector()
{
	map<string, CSCSpecSelector *>::iterator pos;
	for ( pos = m_specSelectors.begin(); pos != m_specSelectors.end(); ++pos ) {
		delete (pos->second);
	}
	m_specSelectors.clear();
	return;
}

std::string CSCSpecSelectorCol::toSTILString()const
{
    ostringstream ostr;

    map <std::string, CSCSpecSelector *>::const_iterator pos;
    for ( pos = m_specSelectors.begin(); pos != m_specSelectors.end(); ++pos ) {
         ostr<<(pos->second)->toSTILString();
    }

 	std::string stilStr = ostr.str();
	return stilStr;
}


