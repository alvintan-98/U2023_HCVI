#include "ShmooMeasureRangeSetCollection.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

CSCShmooMeasureRangeSetCollection::CSCShmooMeasureRangeSetCollection()
{
}

CSCShmooMeasureRangeSetCollection::CSCShmooMeasureRangeSetCollection(const
  CSCShmooMeasureRangeSetCollection& source)
{
	copyData(source);
}

CSCShmooMeasureRangeSetCollection& CSCShmooMeasureRangeSetCollection::operator=(const
  CSCShmooMeasureRangeSetCollection &source)
{
	if (&source != this) {
		copyData(source);
	}
	return *this;
}

CSCShmooMeasureRangeSetCollection::~CSCShmooMeasureRangeSetCollection()
{
	removeAllSets();
}


void CSCShmooMeasureRangeSetCollection::removeAllSets()
{
	for (std::vector<CSCShmooMeasureRangeSet*>::iterator pos = m_sets.begin();
	  pos != m_sets.end(); ++pos) {
		delete *pos;
	}
	m_sets.clear();
}

void CSCShmooMeasureRangeSetCollection::marshal(DOMElement *elem)
{
	if (elem == 0) {
        CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRangeSetCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = elem->getOwnerDocument();
	for (std::vector<CSCShmooMeasureRangeSet*>::iterator pos = m_sets.begin();
	  pos != m_sets.end(); ++pos) {
		std::string name = CSCCmdNodeFactory::getInstance()->getObjName(
		  (*pos)->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		(*pos)->marshal(subelem);
    }
}

void CSCShmooMeasureRangeSetCollection::unmarshal(DOMElement *elem)
{
	if (elem == 0) {
        CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRangeSetCollection::unmarshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	for (DOMNode *subchild = elem->getFirstChild(); subchild != 0;
	  subchild = subchild->getNextSibling()){
		if (subchild->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)subchild)->
		  getTagName());
		CSCCmdResult *param = CSCCmdNodeFactory::getInstance()->
		  getObject(name);
		param->unmarshal((DOMElement *)subchild);
		if (dynamic_cast<CSCShmooMeasureRangeSet*>(param) != 0) {
			m_sets.push_back(dynamic_cast<CSCShmooMeasureRangeSet*>(param));
		}
		XMLString::release(&name);
	}
}

void CSCShmooMeasureRangeSetCollection::copyData(const CSCShmooMeasureRangeSetCollection &source)
{
    m_sets.clear();
	for (std::vector<CSCShmooMeasureRangeSet*>::const_iterator pos =
	  source.m_sets.begin(); pos != source.m_sets.end(); ++pos) {
		m_sets.push_back(new CSCShmooMeasureRangeSet(*(*pos)));
	}
}
