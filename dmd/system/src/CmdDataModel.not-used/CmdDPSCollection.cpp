#include "CmdDPSCollection.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;


CSCCmdDPSCollection::CSCCmdDPSCollection()
{
}
CSCCmdDPSCollection::~CSCCmdDPSCollection()
{
	vector<CSCCmdDPS *>::iterator pos;
	for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) {
	    delete (*pos);
	}
	m_DPS.clear();
}
bool CSCCmdDPSCollection::addDPS(CSCCmdDPS *vis, bool check)
{
    if ( check ) {
        vector<CSCCmdDPS *>::iterator pos;
        for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) {
            if ( (*pos)->getName() == vis->getName() ) {
                return false;
            }
        }
        m_DPS.push_back(vis);        
    }
    else {
        vector<CSCCmdDPS *>::iterator pos; 
        for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) { 
            if ( (*pos)->getName() == vis->getName() ) {
                if ( ((*pos)->getPatExecName().empty() && vis->getPatExecName().empty()) || ((*pos)->getPatExecName() == vis->getPatExecName())) {
                    // Linker to link multiple files.
                    if ((*pos)->isMatch(vis) == false ) {
                        CSCErrorDuplicateDCLevel e("CmdDPSCollection"); 
                        e.setFormattedMessage(e.getFormat(), vis->getName().c_str()); 
                        THROW_FORMAT(e);
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        m_DPS.push_back(vis);
    }
    return true;
}
void CSCCmdDPSCollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
	    CSCErrorInvalidPointerException e("CSCCmdDPS::marshal - Null pointer");
	    e.setFormattedMessage(e.getFormat(), "Test Executive");
	    THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(elem);
	DOMDocument *doc = elem->getOwnerDocument();
	vector<CSCCmdDPS *>::iterator pos;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) {
		string objName = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * subelem = doc->createElement(X(objName.c_str()));
		(*pos)->marshal(subelem);
		elem->appendChild(subelem);
	}
}

void CSCCmdDPSCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDPS::marshal - Null pointer");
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
	    if ( addDPS((CSCCmdDPS *)result) == false ) {
            CSCErrorDuplicateDCLevel e("CSCCmdDPSCollection::unmashal.");
            e.setFormattedMessage(e.getFormat(), ((CSCCmdDPS *)result)->getName().c_str());
            delete result;
        }
        XMLString::release(&name);
    }
}


std::string CSCCmdDPSCollection::toSTILString()const
{
	ostringstream ostr;
	for (vector<CSCCmdDPS *>::const_iterator pos = m_DPS.begin();
	  pos != m_DPS.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}
