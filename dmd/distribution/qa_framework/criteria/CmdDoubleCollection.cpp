#include "CmdDoubleCollection.h"
#include "CSCTstExecException.h"

using namespace std;
//##ModelId=404932F50025
void CSCCmdDoubleCollection::add(double data)
{
    m_result.push_back(data);
}

//##ModelId=404932F50027
CSCCmdDoubleCollection::CSCCmdDoubleCollection()
{
}

CSCCmdDoubleCollection::CSCCmdDoubleCollection(const string &cmd):CSCCmdResult(cmd)
{
}


//##ModelId=404932F50031
CSCCmdDoubleCollection::~CSCCmdDoubleCollection()
{
	m_result.clear();
}
//##ModelId=404932F50039
void CSCCmdDoubleCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDoubletCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <double>::iterator pos;
    CSCCmdResult::marshal(parent);
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
	DOMElement * elem = doc->createElement(X("Data"));
	parent->appendChild(elem);
    char data[256];
    ftoStr(*pos, data);
	DOMText *value = doc->createTextNode(X(data));
	elem->appendChild(value);
    }
}
//##ModelId=404932F5003B
void CSCCmdDoubleCollection::unmarshal(DOMElement *parent)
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
        m_result.push_back(strtod(name, 0));
	XMLString::release(&name);
    }
}
//##ModelId=404932F50044
vector <double> CSCCmdDoubleCollection::getResult() const
{
    return m_result;
}

