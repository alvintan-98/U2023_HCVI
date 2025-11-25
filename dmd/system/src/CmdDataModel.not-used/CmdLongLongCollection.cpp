#include "CmdLongLongCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;

CSCCmdLongLongCollection::CSCCmdLongLongCollection()
{
}


CSCCmdLongLongCollection::~CSCCmdLongLongCollection()
{
    m_result.clear();
}


void CSCCmdLongLongCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdLongLongCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <unsigned long long>::iterator pos;
    CSCCmdResult::marshal(parent);
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
	DOMElement * elem = doc->createElement(X("Data"));
	parent->appendChild(elem);
    char data[256];
    lltoStr(*pos, data);
	DOMText *value = doc->createTextNode(X(data));
	elem->appendChild(value);
    }
}


void CSCCmdLongLongCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdLongLongCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    DOMNode *child;
    CSCCmdResult::unmarshal(parent);
    // get <result> node.
    // traverse all child nodes, get the data and set to m_result.
    for ( child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) {
	// Text node. the string data.
	DOMNode *snode = child->getFirstChild();
	char *name = XMLString::transcode(((DOMCharacterData *)snode)->getData());
        m_result.push_back(
#if defined(_MSC_VER)
		  _atoi64(name)
#else
		  atoll(name)
#endif
		);
	XMLString::release(&name);
    }
}

