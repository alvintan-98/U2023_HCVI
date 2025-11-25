#include "CmdCharCollection.h"
#include <string>
#include "CSCTstExecException.h"

using namespace std;

CSCCmdCharCollection::CSCCmdCharCollection(const string &cmd):CSCCmdResult(cmd)
{
}



CSCCmdCharCollection::~CSCCmdCharCollection()
{
	m_result.clear();
}


void CSCCmdCharCollection::add(const char &result)
{
    m_result.push_back(result);
}


void CSCCmdCharCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdResult::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <char>::iterator pos;
    CSCCmdResult::marshal(parent);
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
        DOMElement * elem = doc->createElement(X("Data"));
        parent->appendChild(elem);
        char data[2];
        data[0] = *pos;
        data[1] = 0;
        DOMText *value = doc->createTextNode(X(data));
        elem->appendChild(value);
    }   
}


void CSCCmdCharCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdResult::marshal - Null pointer");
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
        m_result.push_back(*name);
	XMLString::release(&name);
    }
}


vector <char> CSCCmdCharCollection::getResult() const
{
	return  m_result;
}


string CSCCmdCharCollection::toString()
{
	vector <char>::iterator pos;
	m_buffer = m_data;
	for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
            m_buffer += *pos;
	}
	return m_buffer;
}

