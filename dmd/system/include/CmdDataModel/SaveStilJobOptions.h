//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           11/30/06
//
//   Author:         Hong Lin
//
//   Description:    save stil settings
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_SAVE_STIL_JOB_PATTERN_OPTIONS_H
#define _CMDDATAMODEL_SAVE_STIL_JOB_PATTERN_OPTIONS_H

#include <string>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "CscDmdApi.h"
#include "CmdStringCollection.h"


class CSCSaveStilJobOptions : public CSCCmdResult
{
 public:
	CSCSaveStilJobOptions(){}
	~CSCSaveStilJobOptions(){}
	CSCSaveStilJobOptions(const CSCSaveStilJobOptions& source) {
		copyData(source);
	}
	CSCSaveStilJobOptions& operator=(const CSCSaveStilJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::SaveStilJobOptions;
	}

	void setPatternSettings(const std::string& name,const std::vector<std::string>& settings);


	void setSpecSettings(const std::string& name,const std::vector<std::string>& settings);


private:
	void copyData(const CSCSaveStilJobOptions& source) {
		m_patternSettings = source.m_patternSettings;
		m_specSettings = source.m_specSettings;
	}

	// key = pattern name, value = settings
	std::map<std::string,std::vector<std::string> >		m_patternSettings;

	// key = pattern name, value = settings
	std::map<std::string,std::vector<std::string> >		m_specSettings;
};


#endif //_CMDDATAMODEL_SAVE_STIL_JOB_PATTERN_OPTIONS_H


