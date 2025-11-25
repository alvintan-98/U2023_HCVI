#include "CmdVISCollection.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;


CSCCmdVISCollection::CSCCmdVISCollection()
{
}
CSCCmdVISCollection::~CSCCmdVISCollection()
{
	vector<CSCCmdVIS *>::iterator pos;
	for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) {
	    delete (*pos);
	}
	m_VIS.clear();
}
bool CSCCmdVISCollection::addVIS(CSCCmdVIS *vis, bool check)
{
    if ( check ) {
        vector<CSCCmdVIS *>::iterator pos;
        for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) {
            if ( (*pos)->getName() == vis->getName() ) {
                return false;
            }
        }
        m_VIS.push_back(vis);        
    }
    else {
        vector<CSCCmdVIS *>::iterator pos; 
        for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) { 
            if ( (*pos)->getName() == vis->getName() ) {
                if ( ((*pos)->getPatExecName().empty() && vis->getPatExecName().empty()) || ((*pos)->getPatExecName() == vis->getPatExecName())) {
                    // Linker to link multiple files.
                    if ((*pos)->isMatch(vis) == false ) {
                        CSCErrorDuplicateDCLevel e("CmdVISCollection"); 
                        e.setFormattedMessage(e.getFormat(), "VIS", vis->getName().c_str()); 
                        THROW_FORMAT(e);
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        m_VIS.push_back(vis);
    }
    return true;
}
void CSCCmdVISCollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
	    CSCErrorInvalidPointerException e("CSCCmdVIS::marshal - Null pointer");
	    e.setFormattedMessage(e.getFormat(), "Test Executive");
	    THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(elem);
	DOMDocument *doc = elem->getOwnerDocument();
	vector<CSCCmdVIS *>::iterator pos;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) {
		string objName = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * subelem = doc->createElement(X(objName.c_str()));
		(*pos)->marshal(subelem);
		elem->appendChild(subelem);
	}
}

void CSCCmdVISCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdVIS::marshal - Null pointer");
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
	    if ( addVIS((CSCCmdVIS *)result) == false ) {
            CSCErrorDuplicateDCLevel e("CSCCmdVISCollection::unmashal.");
            e.setFormattedMessage(e.getFormat(), ((CSCCmdVIS *)result)->getName().c_str());
            delete result;
        }
        XMLString::release(&name);
    }
}


std::string CSCCmdVISCollection::toSTILString()const
{
	ostringstream ostr;
	for (vector<CSCCmdVIS *>::const_iterator pos = m_VIS.begin();
	  pos != m_VIS.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}
