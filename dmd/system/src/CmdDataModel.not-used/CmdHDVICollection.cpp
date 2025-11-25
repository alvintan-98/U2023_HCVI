#include "CmdHDVICollection.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes


using namespace std;


CSCCmdHDVICollection::CSCCmdHDVICollection()
{
}

CSCCmdHDVICollection::~CSCCmdHDVICollection()
{
	vector<CSCCmdHDVI *>::iterator pos;
	for ( pos = m_HDVI.begin(); pos != m_HDVI.end(); ++pos) {
	    delete (*pos);
	}
	m_HDVI.clear();
}

bool CSCCmdHDVICollection::addHDVI(CSCCmdHDVI *HDVI, bool check)
{
    if ( check ) {
        vector<CSCCmdHDVI *>::iterator pos;
        for ( pos = m_HDVI.begin(); pos != m_HDVI.end(); ++pos) {
            if ( (*pos)->getName() == HDVI->getName() ) {
                return false;
            }
        }
        m_HDVI.push_back(HDVI);        
    }
    else {
        vector<CSCCmdHDVI *>::iterator pos; 
        for ( pos = m_HDVI.begin(); pos != m_HDVI.end(); ++pos) { 
            if ( (*pos)->getName() == HDVI->getName() ) {
                if ( ((*pos)->getPatExecName().empty() && HDVI->getPatExecName().empty()) || ((*pos)->getPatExecName() == HDVI->getPatExecName())) {
                    // Linker to link multiple files.
                    if ((*pos)->isMatch(HDVI) == false ) {
                        CSCErrorDuplicateDCLevel e("CmdHDVICollection"); 
                        e.setFormattedMessage(e.getFormat(), "HDVI", HDVI->getName().c_str()); 
                        THROW_FORMAT(e);
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        m_HDVI.push_back(HDVI);
    }
    return true;
}

void CSCCmdHDVICollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
	    CSCErrorInvalidPointerException e("CSCCmdHDVI::marshal - Null pointer");
	    e.setFormattedMessage(e.getFormat(), "Test Executive");
	    THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(elem);
	DOMDocument *doc = elem->getOwnerDocument();
	vector<CSCCmdHDVI *>::iterator pos;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_HDVI.begin(); pos != m_HDVI.end(); ++pos) {
		string objName = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * subelem = doc->createElement(X(objName.c_str()));
		(*pos)->marshal(subelem);
		elem->appendChild(subelem);
	}
}

void CSCCmdHDVICollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVI::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    
	CSCCmdResult::unmarshal(parent);
    DOMElement *child;
    for ( child = (DOMElement *)parent->getFirstChild(); child != 0; child = (DOMElement *)child->getNextSibling()) {
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }

        char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
	    result->unmarshal((DOMElement *) child);
	    if ( addHDVI((CSCCmdHDVI *)result) == false ) {
            CSCErrorDuplicateDCLevel e("CSCCmdHDVICollection::unmashal.");
            e.setFormattedMessage(e.getFormat(), ((CSCCmdHDVI *)result)->getName().c_str());
            delete result;
        }
        XMLString::release(&name);
    }
}


std::string CSCCmdHDVICollection::toSTILString()const
{
	ostringstream ostr;
	for (vector<CSCCmdHDVI *>::const_iterator pos = m_HDVI.begin();
	  pos != m_HDVI.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}

void CSCCmdHDVICollection::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        vectorIO<CSCCmdHDVI>::writeRef(stream, m_HDVI, pParam);
    }
    else
    {
        //clear();
        vector<CSCCmdHDVI*> listHdvi;
        vectorIO<CSCCmdHDVI>::readRef(stream, listHdvi, pParam);
        vector<CSCCmdHDVI*>::iterator iter;
        for (iter = listHdvi.begin(); iter != listHdvi.end(); ++iter)
        {
	        if (addHDVI(*iter) == false)
            {
                delete *iter;
            }
        }
    }
}
