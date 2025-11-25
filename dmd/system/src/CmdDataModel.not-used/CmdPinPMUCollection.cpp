#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdPinPMUCollection.h"

using namespace std;


CSCCmdPinPMUCollection::CSCCmdPinPMUCollection()
{
}

CSCCmdPinPMUCollection::~CSCCmdPinPMUCollection()
{
	vector<CSCCmdPinPMU *>::iterator pos;
	for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) {
	    delete (*pos);
	}
	m_PinPMU.clear();
}
bool CSCCmdPinPMUCollection::addPinPMU(CSCCmdPinPMU *ppmu, bool check)
{
    if ( check ) {
        vector<CSCCmdPinPMU *>::iterator pos;
        for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) {
            if ( (*pos)->getName() == ppmu->getName() ) {
                return false;
            }
        }
        m_PinPMU.push_back(ppmu);        
    }
    else {
        vector<CSCCmdPinPMU *>::iterator pos; 
        for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) { 
            if ( (*pos)->getName() == ppmu->getName() ) {
                if ( ((*pos)->getPatExecName().empty() && ppmu->getPatExecName().empty()) || ((*pos)->getPatExecName() == ppmu->getPatExecName())) {
                    // Linker to link multiple files.
                    if ((*pos)->isMatch(ppmu) == false ) {
                        CSCErrorDuplicateDCLevel e("CmdPinPMUCollection"); 
                        e.setFormattedMessage(e.getFormat(), "PinPMU", ppmu->getName().c_str()); 
                        THROW_FORMAT(e);
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        m_PinPMU.push_back(ppmu);
    }
    return true;
}
void CSCCmdPinPMUCollection::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
	    CSCErrorInvalidPointerException e("CSCCmdPinPMU::marshal - Null pointer");
	    e.setFormattedMessage(e.getFormat(), "Test Executive");
	    THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(elem);
	DOMDocument *doc = elem->getOwnerDocument();
	vector<CSCCmdPinPMU *>::iterator pos;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) {
		string objName = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * subelem = doc->createElement(X(objName.c_str()));
		(*pos)->marshal(subelem);
		elem->appendChild(subelem);
	}
}

void CSCCmdPinPMUCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPinPMU::marshal - Null pointer");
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
	    if ( addPinPMU((CSCCmdPinPMU *)result) == false ) {
            CSCErrorDuplicateDCLevel e("CSCCmdPinPMUCollection::unmashal.");
            e.setFormattedMessage(e.getFormat(), ((CSCCmdPinPMU *)result)->getName().c_str());
            delete result;
        }
        XMLString::release(&name);
    }
}


std::string CSCCmdPinPMUCollection::toSTILString()const
{
	ostringstream ostr;
	for (vector<CSCCmdPinPMU *>::const_iterator pos = m_PinPMU.begin();
	  pos != m_PinPMU.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}
