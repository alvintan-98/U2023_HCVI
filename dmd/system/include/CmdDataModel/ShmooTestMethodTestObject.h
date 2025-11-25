#ifndef _CSC_SHMOO_TEST_METHOD_TEST_OBJECT_

#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

class CSCShmooTestMethodTestObject : public CSCShmooTestMethodData
{
public:
	CSCShmooTestMethodTestObject() {
		m_testMethodName = "ShmooTestMethodTestObject";
	}
	CSCShmooTestMethodTestObject(const CSCShmooTestMethodTestObject &source)
	  : CSCShmooTestMethodData(source),
		m_testObjectName(source.m_testObjectName) {}
	virtual ~CSCShmooTestMethodTestObject() {}
	CSCShmooTestMethodTestObject &operator=(
	  const CSCShmooTestMethodTestObject &source) {
		if (this != &source) {
			CSCShmooTestMethodData::operator=(source);
			m_testObjectName = source.m_testObjectName;
		}
		return *this;
	}

	virtual bool isMeasure() const {
		return getTestMethodType() == CSC::DMD::TEST_OBJECT_MEAS;
	}
	virtual void marshal(DOMElement *elem);
	virtual void unmarshal(DOMElement *elem);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return getTestMethodType() == CSC::DMD::TEST_OBJECT_TEST
		  ? cscCmdData::ShmooTestMethodTestObject
		  : cscCmdData::ShmooTestMethodTestObjectMeasure;
	}

	void setTestObjectName(const std::string& name) { m_testObjectName = name; }
	const std::string& getTestObjectName() const { return m_testObjectName; }

private:
	std::string m_testObjectName;
};


#define  _CSC_SHMOO_TEST_METHOD_TEST_OBJECT_
#endif //_CSC_SHMOO_TEST_METHOD_TEST_OBJECT_
