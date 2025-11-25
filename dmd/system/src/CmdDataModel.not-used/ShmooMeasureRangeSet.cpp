#include "ShmooMeasureRangeSet.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

CSCShmooMeasureRangeSet::CSCShmooMeasureRangeSet()
{
}

CSCShmooMeasureRangeSet::CSCShmooMeasureRangeSet(const
  CSCShmooMeasureRangeSet& source)
{
	copyData(source);
}

CSCShmooMeasureRangeSet& CSCShmooMeasureRangeSet::operator=(const
  CSCShmooMeasureRangeSet &source)
{
	if (&source != this) {
		copyData(source);
	}
	return *this;
}

CSCShmooMeasureRangeSet::~CSCShmooMeasureRangeSet()
{
	removeAllRanges();
}

void CSCShmooMeasureRangeSet::removeAllRanges()
{
	for (std::vector<CSCShmooMeasureRange*>::iterator pos = m_ranges.begin();
	  pos != m_ranges.end(); ++pos ) {
		delete *pos;
	}
	m_ranges.clear();
}

void CSCShmooMeasureRangeSet::marshal(DOMElement *elem)
{
	if (elem == 0) {
        CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRangeSet::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	if (m_name.empty() == false) {
		elem->setAttribute(X("Name"), X(m_name.c_str()));
	}
	DOMDocument *doc = elem->getOwnerDocument();
	for (std::vector<CSCShmooMeasureRange*>::iterator pos = m_ranges.begin();
	  pos != m_ranges.end(); ++pos ) {
		std::string name = CSCCmdNodeFactory::getInstance()->getObjName(
		  (*pos)->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		(*pos)->marshal(subelem);
    }
}

void CSCShmooMeasureRangeSet::unmarshal(DOMElement *elem)
{
	if (elem == 0) {
        CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRangeSet::unmarshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMNamedNodeMap *pAttributes = elem->getAttributes();
	if (pAttributes) {
		int nSize = pAttributes->getLength();
		for(int i = 0;i < nSize;++i) {
			DOMAttr *pAttributeNode = (DOMAttr *)pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "Name") == 0) {
				m_name = value;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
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
		if (dynamic_cast<CSCShmooMeasureRange*>(param) != 0) {
			m_ranges.push_back(dynamic_cast<CSCShmooMeasureRange*>(param));
		}
		XMLString::release(&name);
	}
}

void CSCShmooMeasureRangeSet::copyData(const CSCShmooMeasureRangeSet &source)
{
	m_name = source.m_name;
    m_ranges.clear();
	for (std::vector<CSCShmooMeasureRange*>::const_iterator pos =
	  source.m_ranges.begin(); pos != source.m_ranges.end(); ++pos ) {
		m_ranges.push_back(new CSCShmooMeasureRange(*(*pos)));
	}
}
