#ifndef _CSC_MEM_STREAM_DCMPAGECONFIG_H_

#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamDCMPageMap.h"
#include "CSCMemStreamDCMConfig.h"

enum {
	DCM_GET_ONE_MAP_ONE_PAGE		= 0,
	DCM_GET_ONE_MAP_NO_PAGE			= 1,
	DCM_GET_MORE_MAP_NO_PAGE		= 2,		
	DCM_GET_MORE_MAP_FIRST_PAGE
};

class CSCMemStreamDCMPageConfig : public CSCMemStream
{
public:
	
	CSCMemStreamDCMPageConfig() {
		m_commandType = 0;
		m_site = 0;
		m_dcmMap = 0;
		m_dcmConfig = 0;
	}

	CSCMemStreamDCMPageConfig(const CSCMemStreamDCMPageConfig& source) {
		if (&source != this) {
			copyData(source);
		}	
	}

	~CSCMemStreamDCMPageConfig() {
		cleanUp();
	}

	CSCMemStreamDCMPageConfig& operator=(const CSCMemStreamDCMPageConfig& source) {
		if (&source != this) {
			copyData(source);
			}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDCMPageConfig;
	}

public:

	int getCommandType() const {return m_commandType;}
	void setCommandType(int commandType) {m_commandType = commandType;}

	unsigned int	getSite() const {return m_site;}
	void setSite(unsigned int site) {m_site = site;}

	CSCMemStreamDCMPageMap*  getPageMap() {return m_dcmMap;}
	void setPageMap(CSCMemStreamDCMPageMap*  dcmMap) {m_dcmMap = dcmMap;}

	CSCMemStreamDCMConfig*  getConfig() {return m_dcmConfig;}
	void setConfig(CSCMemStreamDCMConfig*  dcmConfig) {m_dcmConfig = dcmConfig;}

	//--------------------------------------------------------------------------------------
	void cleanUp();
	
protected:

	void copyData(const CSCMemStreamDCMPageConfig& source);

	virtual void serialize();
	virtual void unserialize();

private:

	int							m_commandType;
	unsigned int				m_site;

	CSCMemStreamDCMConfig*		m_dcmConfig;
	CSCMemStreamDCMPageMap*		m_dcmMap;
};

#define  _CSC_MEM_STREAM_DCMPAGECONFIG_H_
#endif //_CSC_MEM_STREAM_DCMPAGECONFIG_H_



