
#ifndef _CMDDATAMODEL_PATTERNBURST_COL_H
#define _CMDDATAMODEL_PATTERNBURST_COL_H

#include <map>
#include "PatternExec.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "PatternBurst.h"


class CSCPatternBurstCol : public CSCCmdResult
{
public:

	CSCPatternBurstCol();


	CSCPatternBurstCol &operator=(const CSCPatternBurstCol &data);
	virtual ~CSCPatternBurstCol();

	virtual void marshal(DOMElement * rootElement);
	virtual void unmarshal(DOMElement * rootElement);

	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::PatternBurstCol; }

	virtual std::string toSTILString()const;

	bool addPatternBurst(CSCPatternBurst* burst); 
	const std::map<std::string, CSCPatternBurst *> & getPatternBursts() const  { return m_patternBursts; }


private: 
	void copyData(const CSCPatternBurstCol &inData);

	std::map<std::string, CSCPatternBurst *> m_patternBursts;
};

#endif // _CMDDATAMODEL_PATTERNBURST_COL_H



