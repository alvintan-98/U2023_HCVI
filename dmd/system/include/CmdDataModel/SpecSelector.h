#ifndef INCLUDE_SHMOOENGINE_CSCSpecSelector_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecSelector_H_HEADER_INCLUDED_C0009D2C

#include <limits>
#include <map>
#include <string>
#include "SpecValTypeCol.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

#ifdef max
#undef max
#endif

class CSCSpecSelector : public CSCCmdResult
{
 public:

	CSCSpecSelector()
	  : m_specValTypeCol(0),
		m_lineNumber(std::numeric_limits<unsigned int>::max()) {}
	CSCSpecSelector(const std::string &name)
	  : m_name(name),
		m_specValTypeCol(0),
		m_lineNumber(std::numeric_limits<unsigned int>::max()) {}


	virtual ~CSCSpecSelector();
	CSCSpecSelector &operator=(const CSCSpecSelector &data);

	virtual std::string toString();

	virtual void marshal(DOMElement * rootElement);

	virtual void unmarshal(DOMElement * rootElement);

	virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	// append the spec var define to existing one.
	void append(CSCSpecValTypeCol *specValCol);
	// output the result. toString() need call first, then it will output the m_buffer.


	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecSelector; }

	std::string getName() const { return m_name; }
 
	void setSpecValTypeCol(CSCSpecValTypeCol *specValTypeCol) {
		m_specValTypeCol = specValTypeCol;
	}
	CSCSpecValTypeCol * getSpecValTypeCol() const {
		return m_specValTypeCol;
	}

	void setLineNumber(unsigned int lineNo) { m_lineNumber = lineNo; }
	unsigned int getLineNumber() const { return m_lineNumber; }

	virtual std::string toSTILString()const;


private: 
	void clear();
	void copyData(const CSCSpecSelector &inData);

	// output result buffer.
	std::string m_buffer;
	
	std::string m_name;
	CSCSpecValTypeCol *m_specValTypeCol;
	unsigned int m_lineNumber;  // NOT supported in marsharl or serialize.
};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecSelector_H_HEADER_INCLUDED_C0009D2C */
