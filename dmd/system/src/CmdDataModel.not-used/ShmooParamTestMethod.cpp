#include "ShmooParamTestMethod.h"

void CSCShmooParamTestMethod::marshal(DOMElement *parent)
{
	CSCShmooParamData::marshal(parent);
	if (m_testMethodName.empty() == false) {
    	parent->setAttribute(X("TestMethodName"), X(m_testMethodName.c_str()));
	}
	if (m_testObjectName.empty() == false) {
    	parent->setAttribute(X("TestObjectName"), X(m_testObjectName.c_str()));
	}
}

void CSCShmooParamTestMethod::unmarshal(DOMElement *parent)
{
	CSCShmooParamData::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *attributes = parent->getAttributes();
		for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
			DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
			std::string name(Str(attr->getName()));
			std::string value(Str(attr->getValue()));
			if (name == "TestMethodName") {
				m_testMethodName = value;
			} else if (name == "TestObjectName") {
				m_testObjectName = value;
			}
		}
	}
}
