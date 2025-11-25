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
//   Description:    visualize pin pmu data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_PINPMU_H
#define _CMDDATAMODEL_VISUALIZE_PINPMU_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdIntCollection.h"
#include "VisualizeCommonDef.h"


class CSCVisualizePinPmu : public CSCCmdResult
{
 public:
	CSCVisualizePinPmu ();
	virtual ~ CSCVisualizePinPmu ();
	CSCVisualizePinPmu(const CSCVisualizePinPmu& source);
	CSCVisualizePinPmu& operator=(const CSCVisualizePinPmu& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizePinPmu;}

	CSCCmdSignal* getSignal() const {return m_signal;}
	void setSignal(CSCCmdSignal* signal){m_signal = signal;}

	CSC::DMD::CSCForceMode getForceMode() const {return m_forceMode;}
	void setForceMode(CSC::DMD::CSCForceMode forceMode) {m_forceMode = forceMode;}

	CSC::DMD::CSCConnectStatus getConnectStatus() const {return m_connectStatus;}
	void setConnectStatus(CSC::DMD::CSCConnectStatus connectStatus) {m_connectStatus = connectStatus;}

	CSC::DMD::CSCPinPMUStatus getPinPMUStatus() const {return m_pinPMUStatus;}
	void setPinPMUStatus(CSC::DMD::CSCPinPMUStatus pinPMUStatus) {m_pinPMUStatus = pinPMUStatus;}

	double getDelay() const {return m_delay;}
	void setDelay(double delay) {m_delay = delay;}

	double getVForce() const {return m_vForce;}
	void setVForce(double vForce) {m_vForce = vForce;}

	double getILimitHi() const {return m_iLimitHi;}
	void setILimitHi(double iLimitHi) {m_iLimitHi = iLimitHi;}

	double getILimitLo() const {return m_iLimitLo;}
	void setILimitLo(double iLimitLo) {m_iLimitLo = iLimitLo;}

	double getIRange() const {return m_iRange;}
	void setIRange(double iRange) {m_iRange = iRange;}

	double getIForce() const {return m_iForce;}
	void setIForce(double iForce) {m_iForce = iForce;}

	double getVLimitHi() const {return m_vLimitHi;}
	void setVLimitHi(double vLimitHi) {m_vLimitHi = vLimitHi;}

	double getVLimitLo() const {return m_vLimitLo;}
	void setVLimitLo(double vLimitLo) {m_vLimitLo = vLimitLo;}

	double getVRange() const {return m_vRange;}
	void setVRange(double vRange) {m_vRange = vRange;}

	CSC::DMD::CSCControlFlags getTestStatus() const {return m_testStatus;}
	void setTestStatus(CSC::DMD::CSCControlFlags testStatus) {m_testStatus = testStatus;}

	CSC::DMD::CSCConnectStatus getADCConnectStatus() const {return m_adcConnectStatus;}
	void setADCConnectStatus(CSC::DMD::CSCConnectStatus adcConnectStatus) {m_adcConnectStatus = adcConnectStatus;}

	double getADCMResult() const {return m_adcMResult;}
	void setADCMResult(double adcMIResult) {m_adcMResult = adcMIResult;}

	void setClampState(CSC::DMD::CSCVClampStatus clampState){m_clampState = clampState;}
	void setForceClampVRange(double forceClampVRange){m_forceClampVRange = forceClampVRange;}
	void setVclampHi(double vclampHi){m_vclampHi = vclampHi;}
	void setVclampLo(double vclampLo){m_vclampLo = vclampLo;}

	CSC::DMD::CSCVClampStatus getClampState()const {return m_clampState;}
	double getVclampHi() const {return m_vclampHi;}
	double getVclampLo() const {return m_vclampLo;}
	double getForceClampVRange() const {return m_forceClampVRange;}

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
	void copyData(const CSCVisualizePinPmu &pinPmu);

	CSCCmdSignal		*m_signal;
	CSC::DMD::CSCForceMode		m_forceMode;
	CSC::DMD::CSCConnectStatus	m_connectStatus;
	CSC::DMD::CSCPinPMUStatus	m_pinPMUStatus;
	double				m_delay;
	double				m_vForce;
	double				m_iLimitLo;
	double				m_iLimitHi;
	double				m_iRange;
    double              m_iForce;
	double				m_vLimitHi;	
	double				m_vLimitLo;
	double				m_vRange;
	CSC::DMD::CSCControlFlags	m_testStatus;
	CSC::DMD::CSCConnectStatus	m_adcConnectStatus;
	double				m_adcMResult;

	CSC::DMD::CSCVClampStatus m_clampState;
	double m_forceClampVRange;
	double m_vclampHi;
	double m_vclampLo;

	bool m_paramModifyFlag[Visualize::PinPmuMaxParam];
	CSCCmdIntCollection*	    m_paramModifyFlagCollection;
};

#endif //_CMDDATAMODEL_VISUALIZE_PINPMU_H

