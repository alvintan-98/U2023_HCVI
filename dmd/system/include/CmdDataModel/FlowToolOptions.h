#ifndef _FLOW_TOOL_OPTIONS_H_

#include <limits>
#include "CmdResult.h"
#include "CmdColor.h"

class CSCFlowToolOptions : public CSCCmdResult
{
 public:
	CSCFlowToolOptions()
	  : m_frameX(std::numeric_limits<unsigned int>::max()),
		m_frameY(std::numeric_limits<unsigned int>::max()),
		m_frameWidth(std::numeric_limits<unsigned int>::max()),
		m_frameHeight(std::numeric_limits<unsigned int>::max()),
		m_testNumberInc(1) {}
	~CSCFlowToolOptions() {}
	CSCFlowToolOptions(const CSCFlowToolOptions& source) {
		copyData(source);
	}
	CSCFlowToolOptions& operator=(const CSCFlowToolOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::FlowToolOptions;
	}

	void setFrameRect(unsigned int x, unsigned int y, unsigned int width,
	  unsigned int height) {
		m_frameX = x;
		m_frameY = y;
		m_frameWidth = width;
		m_frameHeight = height;
	}
	void getFrameRect(unsigned int& x, unsigned int& y, unsigned int& width,
	  unsigned int& height) {
		x = m_frameX;
		y = m_frameY;
		width = m_frameWidth;
		height = m_frameHeight;
	}

	void setTestNumberInc(unsigned int increment) {
		m_testNumberInc = increment;
	}
	unsigned int getTestNumberInc() const { return m_testNumberInc; }
	
private:
	void copyData(const CSCFlowToolOptions& source) {
		m_frameX = source.m_frameX;
		m_frameY = source.m_frameY;
		m_frameWidth = source.m_frameWidth;
		m_frameHeight = source.m_frameHeight;
		m_testNumberInc = source.m_testNumberInc;
	}

	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;
	unsigned int m_testNumberInc;
};


#define  _FLOW_TOOL_OPTIONS_H_
#endif //_FLOW_TOOL_OPTIONS_H_
