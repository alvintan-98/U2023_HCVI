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
//   Description:    visualize vis data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_VIS_H
#define _CMDDATAMODEL_VISUALIZE_VIS_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CmdIntCollection.h"
#include "CscDmdApi.h"
#include "VisualizeCommonDef.h"
#include "VisualizeAttrCollection.h"

class CSCVisualizeVis : public CSCCmdResult
{
 public:
	CSCVisualizeVis ();
	virtual ~ CSCVisualizeVis ();
	CSCVisualizeVis(const CSCVisualizeVis& source);
	CSCVisualizeVis& operator=(const CSCVisualizeVis& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeVis;}

	CSCCmdSignal* getSignal() const {return m_signal;}
	void setSignal(CSCCmdSignal *signal){m_signal = signal;}

	CSC::DMD::CSCGateControl getVGateState() const {return (CSC::DMD::CSCGateControl) m_attrs[Visualize::VisVGate]->getLong();}
	void setVGateState(CSC::DMD::CSCGateControl vGateState) { m_attrs[Visualize::VisVGate]->setValue((signed int) vGateState);}

	CSC::DMD::CSCGateControl getIGateState() const {return (CSC::DMD::CSCGateControl) m_attrs[Visualize::VisIGate]->getLong();}
	void setIGateState(CSC::DMD::CSCGateControl iGateState) {m_attrs[Visualize::VisIGate]->setValue((signed int) iGateState);}

	CSC::DMD::CSCGateControl getOGateHiState() const {return (CSC::DMD::CSCGateControl) m_attrs[Visualize::VisOGateHi]->getLong();}
	void setOGateHiState(CSC::DMD::CSCGateControl oGateHiState) {m_attrs[Visualize::VisOGateHi]->setValue((signed int) oGateHiState);}

	CSC::DMD::CSCGateControl getOGateLoState() const {return (CSC::DMD::CSCGateControl) m_attrs[Visualize::VisOGateLo]->getLong();}
	void setOGateLoState(CSC::DMD::CSCGateControl oGateLoState) {m_attrs[Visualize::VisOGateLo]->setValue((signed int) oGateLoState);}

	CSC::DMD::CSCConnectStatus getKelvinLink() const {return (CSC::DMD::CSCConnectStatus) m_attrs[Visualize::VisKelvinLink]->getLong();}
	void setKelvinLink(CSC::DMD::CSCConnectStatus kelvinLink) { m_attrs[Visualize::VisKelvinLink]->setValue((signed int) kelvinLink);}

	CSC::DMD::CSCConnectStatus getKelvinClamp() const { return (CSC::DMD::CSCConnectStatus) m_attrs[Visualize::VisKelvinClamp]->getLong();}
	void setKelvinClamp(CSC::DMD::CSCConnectStatus kelvinClamp) { m_attrs[Visualize::VisKelvinClamp]->setValue((signed int) kelvinClamp);}

	double getPowerAmp() const {return m_attrs[Visualize::VisPowerAmp]->getDouble();}
	void setPowerAmp(double powerAmp) { m_attrs[Visualize::VisPowerAmp]->setValue(powerAmp);}

	double getForceV() const {return m_attrs[Visualize::VisForceV]->getDouble();}
	void setForceV(double forceV) { m_attrs[Visualize::VisForceV]->setValue(forceV);}

	double getVRange() const { return m_attrs[Visualize::VisVRange]->getDouble();}
	void setVRange(double vRange) { m_attrs[Visualize::VisVRange]->setValue(vRange);}
	
	double getClampPos() const {return m_attrs[Visualize::VisClampPos]->getDouble();}
	void setClampPos(double clampPos) { m_attrs[Visualize::VisClampPos]->setValue(clampPos);}

	double getClampNeg() const { return m_attrs[Visualize::VisClampNeg]->getDouble();}
	void setClampNeg(double clampNeg) { m_attrs[Visualize::VisClampNeg]->setValue(clampNeg);}

	double getClampRange() const { return m_attrs[Visualize::VisClampRange]->getDouble();}
	void setClampRange(double clampRange){ m_attrs[Visualize::VisClampRange]->setValue(clampRange);}

	CSC::DMD::CSCMeasMode getMeasMode() const { return (CSC::DMD::CSCMeasMode) m_attrs[Visualize::VisMeasMode]->getLong();}
	void setMeasMode(CSC::DMD::CSCMeasMode measMode) {m_attrs[Visualize::VisMeasMode]->setValue((signed int) measMode);}

	double getMeasDiffVRange() const {return m_attrs[Visualize::VisMeasDiffVRange]->getDouble();}
	void setMeasDiffVRange(double measDiffVRange) { m_attrs[Visualize::VisMeasDiffVRange]->setValue(measDiffVRange);}

	double getMeasFilter() const {return m_attrs[Visualize::VisMeasFilter]->getDouble();}
	void setMeasFilter(double measFilter) { m_attrs[Visualize::VisMeasFilter]->setValue(measFilter);}

	CSC::DMD::CSCSampleMode getMeasSampleMode() const {return (CSC::DMD::CSCSampleMode) m_attrs[Visualize::VisMeasSampleMode]->getLong();}
	void setMeasSmapleMode(CSC::DMD::CSCSampleMode measSampleMode) {m_attrs[Visualize::VisMeasSampleMode]->setValue((signed int) measSampleMode);}

	unsigned int getMeasSample() const {return m_attrs[Visualize::VisMeasSample]->getULong();}
	void setMeasSmaple(unsigned int measSample) { m_attrs[Visualize::VisMeasSample]->setValue(measSample);}

	double getMeasFrequency() const {return m_attrs[Visualize::VisMeasFrequency]->getDouble();}
	void setMeasFrequency(double measFrequency) { m_attrs[Visualize::VisMeasFrequency]->setValue(measFrequency);}

	unsigned int getMeasPeriodic() const {return m_attrs[Visualize::VisMeasPeriodic]->getULong();}
	void setMeasPeriodic(unsigned int measPeriodic) { m_attrs[Visualize::VisMeasPeriodic]->setValue(measPeriodic);}

	double getMeasDelay() const {return m_attrs[ Visualize::VisMeasDelay]->getDouble();}
	void setMeasDelay(double measDelay) {m_attrs[ Visualize::VisMeasDelay]->setValue(measDelay);}

	CSC::DMD::CSCSlewRateSetting getSlewRate() const {return (CSC::DMD::CSCSlewRateSetting) m_attrs[Visualize::VisSlewRate]->getLong();}
	void setSlewRate(CSC::DMD::CSCSlewRateSetting slewRate) {m_attrs[Visualize::VisSlewRate]->setValue((signed int) slewRate);}

	CSC::DMD::CSCCompensationSetting getCompensation() const {return (CSC::DMD::CSCCompensationSetting) m_attrs[Visualize::VisCompensation]->getLong();}
	void setCompensation(CSC::DMD::CSCCompensationSetting compensation) {m_attrs[Visualize::VisCompensation]->setValue((signed int) compensation);}

	double getLimitHi() const {return m_attrs[Visualize::VisLimitHi]->getDouble();}
	void setLimitHi(double limitHi) {m_attrs[Visualize::VisLimitHi]->setValue(limitHi);}

	double getLimitLo() const {return m_attrs[Visualize::VisLimitLo]->getDouble();}
	void setLimitLo(double limitLo) {m_attrs[Visualize::VisLimitLo]->setValue(limitLo);}

	double getMeasResult() const {return m_attrs[Visualize::VisResult]->getDouble();}
	void setMeasResult(double measResult) {m_attrs[Visualize::VisResult]->setValue(measResult);}

	std::string getMeasPassFail() const { return m_attrs[Visualize::VisPassFail]->getValue();}
	void setMeasPassFail(std::string measPassFail) {m_attrs[Visualize::VisPassFail]->setValue(measPassFail);}

    
    
	// modify flags
	void setModifyFlag(int parameterIndex, bool bChanged)
	{m_paramModifyFlag[parameterIndex] =  bChanged;}
	bool getModifyFlag(int parameterIndex) const {return m_paramModifyFlag[parameterIndex];}

	CSCCmdIntCollection* getModifyFlagCollection()
	{return m_paramModifyFlagCollection;}
	void setModifyFlagCollection(CSCCmdIntCollection* collection)
	{m_paramModifyFlagCollection = collection;}

	void addModifyFlagToCollection();


    std::string getAttribute(std::string const & attributeName) const;

    bool setAttribute(std::string const & attributeName, std::string const & value, bool setModify = true);
 
    
 private:
	void copyData(const CSCVisualizeVis& source);

	CSCCmdSignal		*m_signal;

	CSC::DMD::CSCCompensationSetting m_compensation;

	bool m_paramModifyFlag[Visualize::VisMaxParam];
	CSCCmdIntCollection*	    m_paramModifyFlagCollection;
    
    CSCVisualizeAttrCollection m_attrs;
};

#endif //_CMDDATAMODEL_VISUALIZE_VIS_H

