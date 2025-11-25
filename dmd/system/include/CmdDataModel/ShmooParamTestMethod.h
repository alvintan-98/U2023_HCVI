#ifndef  _CSC_SHMOO_PARAM_TEST_METHOD_H_
#include "ShmooParamData.h"

class CSCShmooParamTestMethod : public CSCShmooParamData
{
public:

	CSCShmooParamTestMethod() {
		setParamType(cscCmdData::ShmooParamTestMethod);
	}
	CSCShmooParamTestMethod(const CSCShmooParamTestMethod &source)
	  : CSCShmooParamData(source),
		m_testMethodName(source.m_testMethodName),
		m_testObjectName(source.m_testObjectName) {}
	virtual ~CSCShmooParamTestMethod() {}
	CSCShmooParamTestMethod &operator=(const CSCShmooParamTestMethod &source) {
		if (this != &source) {
			CSCShmooParamData::operator=(source);
			m_testMethodName = source.m_testMethodName;
			m_testObjectName = source.m_testObjectName;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::ShmooParamTestMethod;
	} 
	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);

	void setTestMethodName(const std::string& name) { m_testMethodName = name; }
	const std::string& getTestMethodName() const { return m_testMethodName; }

	void setTestObjectName(const std::string& name) { m_testObjectName = name; }
	const std::string& getTestObjectName() const { return m_testObjectName; }

private:
	std::string m_testMethodName;
	std::string m_testObjectName;
};

#define  _CSC_SHMOO_PARAM_TEST_METHOD_H_
#endif //_CSC_SHMOO_PARAM_TEST_METHOD_H_
