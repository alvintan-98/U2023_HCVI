//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize dps meas param class header
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_H
#define _CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_H

#include <string>
#include "CmdResult.h"
#include "CscDmdApi.h"
#include "VisualizeCommonDef.h"


class CSCVisualizeDpsMeasParam : public CSCCmdResult
{
public:
	CSCVisualizeDpsMeasParam ();
	virtual ~ CSCVisualizeDpsMeasParam ();
	CSCVisualizeDpsMeasParam(const CSCVisualizeDpsMeasParam& source);
	CSCVisualizeDpsMeasParam& operator=(const CSCVisualizeDpsMeasParam& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeDpsMeasParam;}

	unsigned int getParamIndex() const {return m_paramIndex;}
	void setParamIndex(unsigned int paramIndex) {m_paramIndex = paramIndex;}

	double getDelay() const {return m_delay;}
	void setDelay(double delay){m_delay = delay;}

	unsigned int getSampleNum()const {return m_sampleNum;}
	void setSampleNum(unsigned int sampleNum){m_sampleNum = sampleNum;}

	double getSampleInterval() const {return m_sampleInterval;}
	void setSampleInterval(double sampleInterval){m_sampleInterval = sampleInterval;}

	std::string getMeasResult() const {return m_measResult;}
	void setMeasResult(std::string measResult) { m_measResult = measResult;}

	std::string getPassFailResult() const {return m_passFailResult;}
	void setPassFailResult(std::string passFailResult) {m_passFailResult = passFailResult;}


private:
	void copyData(const CSCVisualizeDpsMeasParam& source);

	double				m_delay;
	double				m_sampleInterval;
	unsigned int		m_sampleNum;
	unsigned int		m_paramIndex;
	std::string			m_measResult;
	std::string			m_passFailResult;
};

#endif //_CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_H

