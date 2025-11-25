#include "CmdStringCollection.h"
#include <string>
#include "CSCTstExecException.h"

using namespace std;
//##ModelId=404932F503B4
CSCCmdStringCollection::CSCCmdStringCollection(const string &cmd):CSCCmdResult(cmd)
{
}


//##ModelId=404932F503BF
CSCCmdStringCollection::~CSCCmdStringCollection()
{
	m_result.clear();
}

void CSCCmdStringCollection::addStrElement(string strElement)
{
    m_result.push_back(strElement);
}

//##ModelId=404932F503C1
void CSCCmdStringCollection::add(const string &result)
{
    m_result.push_back(result);
}

//##ModelId=404932F503C9
void CSCCmdStringCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdResult::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();;
    vector <string>::iterator pos;
    CSCCmdResult::marshal(parent);
    for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
	DOMElement * elem = doc->createElement(X("Data"));
	parent->appendChild(elem);
	DOMText *value = doc->createTextNode(X(pos->c_str()));
	elem->appendChild(value);
    }
}
//##ModelId=404932F503D2
void CSCCmdStringCollection::unmarshal(DOMElement *parent)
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
    for ( child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		// Text node. the string data.
		DOMNode *snode = child->getFirstChild();
		if (snode != 0) {
			char *name = XMLString::transcode(((DOMCharacterData *)snode)->
			  getData());
			m_result.push_back(name);
			XMLString::release(&name);
		}
    }
}

//##ModelId=404932F503D4
vector <string> CSCCmdStringCollection::getResult() const
{
	return  m_result;
}

//##ModelId=404932F503DD
string CSCCmdStringCollection::toString()
{
	vector <string>::iterator pos;
	m_buffer = m_data;
	for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
            m_buffer += *pos;
	}
	return m_buffer;
}

void CSCCmdStringCollection::removeString(const std::string& item)
{
	vector <string>::iterator pos;
	for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
		if (*pos == item) {
            m_result.erase(pos);
			return;
		}
	}
}

void CSCCmdStringCollection::addStringNoDuplicated(const std::string &item)
{
	vector <string>::iterator pos;
	for (pos = m_result.begin(); pos != m_result.end(); ++pos) {
		if (*pos == item) {
           return;
		}
	}
	m_result.push_back(item);
}

