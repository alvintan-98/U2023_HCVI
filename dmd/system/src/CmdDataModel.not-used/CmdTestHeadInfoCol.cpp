#include "CmdTestHeadInfoCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

 using namespace std;
CSCCmdTestHeadInfoCol::CSCCmdTestHeadInfoCol()
{
}


CSCCmdTestHeadInfoCol::~CSCCmdTestHeadInfoCol()
{
	for (std::vector<CSCCmdTestHeadInfo*>::iterator pos = m_result.begin();
	    pos != m_result.end(); ++pos) {
		delete *pos;
	}
    m_result.clear();
}


void CSCCmdTestHeadInfoCol::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdTestHeadInfoCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <CSCCmdTestHeadInfo *>::iterator pos;
    CSCCmdResult::marshal(parent);
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
	string name = nodeFactory->getObjName((*pos)->getObjType());
	DOMElement * elem = doc->createElement(X(name.c_str()));
	(*pos)->marshal(elem);
	parent->appendChild(elem);
    }
}
void CSCCmdTestHeadInfoCol::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdTestHeadInfoCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    DOMNode *child;
    CSCCmdResult::unmarshal(parent);
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    // get <result> node.
    // traverse all child nodes, get the data and set to m_result.
    for ( child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) {
        // skip empty text node.
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
        param->unmarshal((DOMElement *) child);
        m_result.push_back((CSCCmdTestHeadInfo *)param);
        XMLString::release(&name);
    }
}

