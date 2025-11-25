#include "ShmooMeasureRange.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CscDmdApi.h"

using namespace CSC::DMD;

CSCShmooMeasureRange::CSCShmooMeasureRange()
 : m_index(-1), m_min(UNUSED_DOUBLE), m_max(UNUSED_DOUBLE), m_red(0),
   m_green(0), m_blue(0), m_mult(cscCmdData::MULT_NONE),
   m_unit(cscCmdData::UNIT_NONE)

{
}

CSCShmooMeasureRange::CSCShmooMeasureRange(const CSCShmooMeasureRange& source)
{
	copyData(source);
}

CSCShmooMeasureRange& CSCShmooMeasureRange::operator=(const
  CSCShmooMeasureRange &source)
{
	if (&source != this) {
		copyData(source);
	}
	return *this;
}

void CSCShmooMeasureRange::marshal(DOMElement *elem)
{
	if (elem == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRange::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}	
	char data[256];
	ltoStr(m_index, data);
	elem->setAttribute(X("Index"), X(data));
	ftoStr(m_min, data);
	elem->setAttribute(X("Min"), X(data));
	ftoStr(m_max, data);
	elem->setAttribute(X("Max"), X(data));
	ltoStr(m_red, data);
	elem->setAttribute(X("R"), X(data));
	ltoStr(m_green, data);
	elem->setAttribute(X("G"), X(data));
	ltoStr(m_blue, data);
	elem->setAttribute(X("B"), X(data));
	if (m_mult != cscCmdData::MULT_NONE) {
		ltoStr(m_mult, data);
		elem->setAttribute(X("Mult"), X(data));
	}
	if (m_unit != cscCmdData::UNIT_NONE) {
		ltoStr(m_unit, data);
		elem->setAttribute(X("Unit"), X(data));
    }
}

void CSCShmooMeasureRange::unmarshal(DOMElement *elem)
{
	if (elem == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCShmooMeasureRange::unmarshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMNamedNodeMap *pAttributes = elem->getAttributes();
	if (pAttributes) {
		int nSize = pAttributes->getLength();
		for (int i = 0;i < nSize; ++i) {
			DOMAttr *pAttributeNode = static_cast<DOMAttr *>(pAttributes->
			  item(i));
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "Index") == 0) {
				m_index = atol(value);
			} else if (strcmp(name, "Min") == 0) {
				m_min = strtod(value, 0);
			} else if (strcmp(name, "Max") == 0) {
				m_max = strtod(value, 0);
			} else if (strcmp(name, "R") == 0) {
				m_red = atol(value);
			} else if (strcmp(name, "G") == 0) {
				m_green = atol(value);
			} else if (strcmp(name, "B") == 0) {
				m_blue = atol(value);
			} else if (strcmp(name, "Mult") == 0) {
				m_mult = static_cast<cscCmdData::MULT>(atoi(value));
			} else if (strcmp(name, "Unit") == 0) {
				m_unit = static_cast<cscCmdData::UNIT>(atoi(value));
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}

void CSCShmooMeasureRange::copyData(const CSCShmooMeasureRange &source)
{
	m_index = source.m_index;
	m_min = source.m_min;
	m_max = source.m_max;
	m_red = source.m_red;
	m_green = source.m_green;
	m_blue = source.m_blue;
	m_mult = source.m_mult;
	m_unit = source.m_unit;
}

