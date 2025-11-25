#include "CmdIntCollection.h"
#include "CSCTstExecException.h"

 using namespace std;
//##ModelId=404932F5006B
CSCCmdIntCollection::CSCCmdIntCollection()
{
}

CSCCmdIntCollection::CSCCmdIntCollection(const string &cmd):CSCCmdResult(cmd)
{
}


//##ModelId=404932F5006E
CSCCmdIntCollection::~CSCCmdIntCollection()
{
    m_result.clear();
}
//##ModelId=404932F50061
void CSCCmdIntCollection::add(unsigned long data)
{
    m_result.push_back(data);
}

//##ModelId=404932F50076
void CSCCmdIntCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdIntCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <unsigned long>::iterator pos;
    CSCCmdResult::marshal(parent);
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
	DOMElement * elem = doc->createElement(X("Data"));
	parent->appendChild(elem);
    char data[256];
    ltoStr(*pos, data);
	DOMText *value = doc->createTextNode(X(data));
	elem->appendChild(value);
    }
}
//##ModelId=404932F50078
void CSCCmdIntCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdIntCollection::marshal - Null pointer");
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
        m_result.push_back(atol(name));
	XMLString::release(&name);
    }
}

//##ModelId=404932F50080
vector <unsigned long> CSCCmdIntCollection::getResult() const
{
    return m_result;
}

