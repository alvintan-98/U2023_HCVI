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
//   Description:    visualize dps data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_DPS_H
#define _CMDDATAMODEL_VISUALIZE_DPS_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CmdIntCollection.h"
#include "CscDmdApi.h"
#include "VisualizeCommonDef.h"
#include "VisualizeDpsMeasParamCollection.h"



class CSCVisualizeDps : public CSCCmdResult
{
public:
	CSCVisualizeDps ();
	virtual ~ CSCVisualizeDps ();
	CSCVisualizeDps(const CSCVisualizeDps& source);
	CSCVisualizeDps& operator=(const CSCVisualizeDps& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeDps;}

	CSCCmdSignal* getSignal() const {return m_signal;}
	void setSignal(CSCCmdSignal *signal){m_signal = signal;}
	
	CSC::DMD::CSCConnectStatus getConnectStatus()const {return m_connectStatus;}
	void setConnectStatus(CSC::DMD::CSCConnectStatus connectStatus) {m_connectStatus = connectStatus;}

	double getVForce() const {return m_vForce;}
	void setVForce(double vForce) {m_vForce = vForce;}

	double getVRange() const {return m_vRange;}
	void setVRange(double vRange){ m_vRange = vRange;}

	CSC::DMD::CSCMeasMode getMeasMode()const{return m_measMode;}
	void setMeasMode(CSC::DMD::CSCMeasMode measMode) {m_measMode = measMode;}

	double getMeasFilter() const {return m_measFilter;}
	void setMeasFilter(double measFilter) {m_measFilter = measFilter;}

	double getILimitHi() const {return m_iLimitHi;}
	void setILimitHi(double iLimitHi) {m_iLimitHi = iLimitHi;}

	double getILimitLo() const {return m_iLimitLo;}
	void setILimitLo(double iLimitLo) {m_iLimitLo = iLimitLo;}

	double getIRange() const {return m_iRange;}
	void setIRange(double iRange) {m_iRange = iRange;}

	double getIClamp() const {return m_iClamp;}
	void setIClamp(double iClamp) {m_iClamp = iClamp;}

	double getIClampRange() const {return m_iClampRange;}
	void setIClampRange(double iClampRange) {m_iClampRange = iClampRange;}

	double getMeasVRange() const {return m_measVRange;}
	void setMeasVRange(double measVRange) { m_measVRange = measVRange;}

	// measure params
	unsigned int getParamIndex() const {return m_paramIndex;}
	void setParamIndex(unsigned int paramIndex) {m_paramIndex = paramIndex;}


	CSCVisualizeDpsMeasParamCollection* getMeasParamCollection() const
	{return m_measParamCollection;}
	void setMeasParamCollection(CSCVisualizeDpsMeasParamCollection* measParamCollection)
	{m_measParamCollection = measParamCollection;}

	// modify flags
	void setModifyFlag(int parameterIndex, bool bChanged)
	{m_paramModifyFlag[parameterIndex] =  bChanged;}
	bool getModifyFlag(int parameterIndex) const {return m_paramModifyFlag[parameterIndex];}

	CSCCmdIntCollection* getModifyFlagCollection()
	{return m_paramModifyFlagCollection;}
	void setModifyFlagCollection(CSCCmdIntCollection* collection)
	{m_paramModifyFlagCollection = collection;}

	void addModifyFlagToCollection();


private:
	void copyData(const CSCVisualizeDps &dps); 

	double				m_vForce;
	double				m_vRange;	
	double				m_measFilter;
	double				m_iLimitHi;
	double				m_iLimitLo;
	double				m_iRange;
	double				m_iClamp;
	double				m_iClampRange;
	double				m_measVRange;
	unsigned int		m_paramIndex;

	CSCCmdSignal*				m_signal;
	CSC::DMD::CSCConnectStatus	m_connectStatus;
	CSC::DMD::CSCMeasMode		m_measMode;

	CSCVisualizeDpsMeasParamCollection*		m_measParamCollection;
	bool m_paramModifyFlag[Visualize::DpsMaxParam];
	CSCCmdIntCollection*	    m_paramModifyFlagCollection;
};

#endif //_CMDDATAMODEL_VISUALIZE_DPS_H

