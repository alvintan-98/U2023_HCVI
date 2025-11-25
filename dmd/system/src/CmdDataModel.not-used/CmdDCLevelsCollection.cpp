#include "CmdDCLevelsCollection.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes


using namespace std;


CSCCmdDCLevelsCollection::CSCCmdDCLevelsCollection()
{
}
CSCCmdDCLevelsCollection::~CSCCmdDCLevelsCollection()
{
    clear();
}
void CSCCmdDCLevelsCollection::clear()
{
    removeAllDCLevels();
}
bool CSCCmdDCLevelsCollection::addDCLevels(CSCCmdDCLevels *dcLevel, bool check)
{
    if ( check ) {
        vector<CSCCmdDCLevels *>::iterator pos;
        for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) {
            if ( (*pos)->getName() == dcLevel->getName() ) {
                return false;
            }
        }
        m_dcLevels.push_back(dcLevel);        
    }
    else {
        vector<CSCCmdDCLevels *>::iterator pos; 
        for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) { 
            if ( (*pos)->getName() == dcLevel->getName() ) {
                if ( ((*pos)->getPatExecName().empty() && dcLevel->getPatExecName().empty()) || ((*pos)->getPatExecName() == dcLevel->getPatExecName())) {
                    // Linker to link multiple files.
                    if ((*pos)->isMatch(dcLevel) == false ) {

                        CSCErrorDuplicateDCLevel e("CmdDCLevelsCollection"); 
                        e.setFormattedMessage(e.getFormat(), dcLevel->getName().c_str()); 
                        THROW_FORMAT(e);
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        m_dcLevels.push_back(dcLevel);
    }
    return true;
}
void CSCCmdDCLevelsCollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
	    CSCErrorInvalidPointerException e("CSCCmdDCLevels::marshal - Null pointer");
	    e.setFormattedMessage(e.getFormat(), "Test Executive");
	    THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(elem);
	DOMDocument *doc = elem->getOwnerDocument();
	vector<CSCCmdDCLevels *>::iterator pos;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) {
		string objName = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * subelem = doc->createElement(X(objName.c_str()));
		(*pos)->marshal(subelem);
		elem->appendChild(subelem);
	}
}

void CSCCmdDCLevelsCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDCLevels::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(parent);
    DOMElement *child;
    // traverse all child nodes, get the data and set to m_result.
    for ( child = (DOMElement *)parent->getFirstChild(); child != 0; child = (DOMElement *)child->getNextSibling()) {
        // skip empty text node.
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }

        char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
	    result->unmarshal((DOMElement *) child);
	    if ( addDCLevels((CSCCmdDCLevels *)result) == false ) {
            CSCErrorDuplicateDCLevel e("CSCCmdDCLevelsCollection::unmashal.");
            e.setFormattedMessage(e.getFormat(), ((CSCCmdDCLevels *)result)->getName().c_str());
            delete result;
        }
        XMLString::release(&name);
    }
}

void CSCCmdDCLevelsCollection::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        vectorIO<CSCCmdDCLevels>::writeRef(stream, m_dcLevels, pParam);
    }
    else
    {
        //clear();
        vector<CSCCmdDCLevels*> listDCLevels;
        vectorIO<CSCCmdDCLevels>::readRef(stream, listDCLevels, pParam);
        vector<CSCCmdDCLevels*>::iterator iter;
        for (iter = listDCLevels.begin(); iter != listDCLevels.end(); ++iter)
        {
	        if (addDCLevels(*iter) == false)
            {
                delete *iter;
            }
        }
    }
}


// remove all dc levels from vector
void CSCCmdDCLevelsCollection::removeAllDCLevels()
{
	std::vector<CSCCmdDCLevels *>::iterator pos;
	for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) {
	    delete (*pos);
	}
	m_dcLevels.clear();
}


std::string CSCCmdDCLevelsCollection::toSTILString()const
{
	ostringstream ostr;
	for (vector<CSCCmdDCLevels *>::const_iterator pos = m_dcLevels.begin();
	  pos != m_dcLevels.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}
