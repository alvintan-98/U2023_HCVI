#ifndef _CSC_MEM_STREAM_DCMPAGEMAP_COL_H_

#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include <vector>
#include <map>
#include "CmdResult.h"
#include "TstExecCmd.h"
#include <iostream>
#include "CscDmdApi.h"
#include "CSCMemStream.h"
#include "CSCMemStreamDCMPageMap.h"

class CSCMemStreamDCMPageMapCol : public CSCMemStream
{
public:
	
	CSCMemStreamDCMPageMapCol(){
		m_errmsg.clear();
		m_status = CSC::DMD::EVENT_OK;
		m_dcmPageMapCol.clear();
	}
	CSCMemStreamDCMPageMapCol(const CSCMemStreamDCMPageMapCol& source) {
		if (&source != this) {
			copyData(source);
		}
	}
	~CSCMemStreamDCMPageMapCol() {
		cleanUp();
	}
	CSCMemStreamDCMPageMapCol& operator=(const CSCMemStreamDCMPageMapCol& source){
		if (&source != this) {
			copyData(source);
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDCMPageMapCol;
	}

public:

	void setStatus(CSC::DMD::CSCCommandStatus status) {m_status = status;}
    CSC::DMD::CSCCommandStatus getStatus() const { return m_status;}

    void setErrMsg(const std::string &msg) { m_errmsg = msg; }
    std::string getErrMsg() const { return m_errmsg; }


	std::map<unsigned int, CSCMemStreamDCMPageMap*> getPageMapCol()const{return m_dcmPageMapCol;}
	
	//-----------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------
	void cleanUp();

protected:

	void copyData(const CSCMemStreamDCMPageMapCol& source);
	virtual void serialize();
	virtual void unserialize();
	
private:

	std::string					m_errmsg;
	CSC::DMD::CSCCommandStatus	m_status;

	std::map<unsigned int, CSCMemStreamDCMPageMap*>	m_dcmPageMapCol;
};

#define  _CSC_MEM_STREAM_DCMPAGEMAP_COL_H_
#endif //_CSC_MEM_STREAM_DCMPAGEMAP_COL_H_

