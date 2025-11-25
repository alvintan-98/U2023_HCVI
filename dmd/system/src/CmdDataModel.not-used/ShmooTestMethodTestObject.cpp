#include "ShmooTestMethodTestObject.h"

void CSCShmooTestMethodTestObject::marshal(DOMElement *parent)
{
	CSCShmooTestMethodData::marshal(parent);
    parent->setAttribute(X("TestObjectName"), X(m_testObjectName.c_str()));
}

void CSCShmooTestMethodTestObject::unmarshal(DOMElement *parent)
{
	CSCShmooTestMethodData::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *attributes = parent->getAttributes();
		for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
			DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
			std::string name(Str(attr->getName()));
			std::string value(Str(attr->getValue()));
			if (name == "TestObjectName") {
				m_testObjectName = value;
			}
		}
	}
}
