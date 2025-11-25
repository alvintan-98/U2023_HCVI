#ifndef INCLUDE_SHMOOENGINE_CSCSpecBlock_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecBlock_H_HEADER_INCLUDED_C0009D2C

#include <limits>
#include <vector>
#include "SpecCatCol.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

#ifdef max
#undef max
#endif

class CSCSpecBlock : public CSCCmdResult
{
public:

	CSCSpecBlock()
	  : m_specCatCol(0),
		m_global(false),
		m_lineNumber(std::numeric_limits<unsigned int>::max()) {}
	CSCSpecBlock(const std::string &name)
	  : m_specCatCol(0),
		m_name(name),
		m_global(false),
		m_lineNumber(std::numeric_limits<unsigned int>::max()) {}


	virtual ~CSCSpecBlock();
	CSCSpecBlock &operator=(const CSCSpecBlock &data);

	virtual std::string toString();

	virtual void marshal(DOMElement * rootElement);

	virtual void unmarshal(DOMElement * rootElement);

	virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	// append the spec block to existing one.
	void append(CSCSpecCatCol *specCatCol);


	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecBlock; }

	void setSpecCatCol(CSCSpecCatCol* catCol) { m_specCatCol = catCol; }
	CSCSpecCatCol * getSpecCatCol() const { return m_specCatCol; }

	void setName(const std::string &name) { m_name = name; }
	std::string getName() const { return m_name; }

	void setGlobal(bool global) { m_global = global; }
	bool isGlobal() const { return m_global; }

	void setLineNumber(unsigned int lineNo) { m_lineNumber = lineNo; }
	unsigned int getLineNumber() const { return m_lineNumber; }

	virtual std::string toSTILString()const;


private: 
	void clear();
	void copyData(const CSCSpecBlock &inData);

	// output result buffer.
	std::string m_buffer;
	
	CSCSpecCatCol  *m_specCatCol;
	std::string m_name;
	bool m_global;
	unsigned int m_lineNumber;  // NOT supported in marsharl or serialize.
};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecBlock_H_HEADER_INCLUDED_C0009D2C */
