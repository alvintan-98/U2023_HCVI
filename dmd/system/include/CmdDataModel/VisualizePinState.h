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
//   Description:    visualize pin state data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_PINSTATE_H
#define _CMDDATAMODEL_VISUALIZE_PINSTATE_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CmdIntCollection.h"
#include "CscDmdApi.h"
#include "VisualizeCommonDef.h"



class CSCVisualizePinState : public CSCCmdResult
{
 public:
	CSCVisualizePinState ();
	virtual ~ CSCVisualizePinState ();
	CSCVisualizePinState(const CSCVisualizePinState& source);
	CSCVisualizePinState& operator=(const CSCVisualizePinState& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizePinState;}

	void setSignal(CSCCmdSignal *signal){m_signal = signal;}
	
	void setInitState(CSC::DMD::CSCInitMode initMode) {m_initMode = initMode; }
	void setVForceMode(CSC::DMD::CSCVForceMode vForceMode) {m_vForceMode = vForceMode; }
	
	void setDriverMode(CSC::DMD::CSCDriveMode driverMode){m_driverMode = driverMode;}
	void setDriverState(CSC::DMD::CSCDriverStatus driverState){m_driverState = driverState;}
	void setDriverVRange(double driverVRange){m_driverVRange = driverVRange;}
	void setVih(double vih){m_vih = vih;}    
	void setVil(double vil){m_vil = vil;}
	void setVihh(double vihh){m_vihh = vihh;}     		

	void setComparatorState(CSC::DMD::CSCCmpStatus comparatorState){m_comparatorState = comparatorState;}
	void setComparatorVRange(double comparatorVRange){m_comparatorVRange =  comparatorVRange;}
	void setVoh(double voh){m_voh = voh;}
	void setVol(double vol){m_vol = vol;}
	
	CSCCmdSignal  *getSignal() const {return m_signal;}
	
	CSC::DMD::CSCInitMode getInitMode() const {return m_initMode;}
	CSC::DMD::CSCVForceMode getVForceMode() const {return m_vForceMode;}

	CSC::DMD::CSCDriveMode getDriverMode() const {return m_driverMode;}
	CSC::DMD::CSCDriverStatus getDiverState() const {return m_driverState;}
	double getDriverVRange()const {return m_driverVRange;}
	double getVih() const {return m_vih;}
	double getVil() const {return m_vil;}
	double getVihh() const {return m_vihh;}

	CSC::DMD::CSCCmpStatus getComparatorState() const {return m_comparatorState;}
	double getComparatorVRange() const{return m_comparatorVRange;}
	double getVoh() const {return m_voh;}
	double getVol() const{return m_vol;}

	void setModifyFlag(int parameterIndex, bool bChanged)
	{m_paramModifyFlag[parameterIndex] =  bChanged;}
	bool getModifyFlag(int parameterIndex) const {return m_paramModifyFlag[parameterIndex];}

	CSCCmdIntCollection* getModifyFlagCollection()
	{return m_paramModifyFlagCollection;}
	void setModifyFlagCollection(CSCCmdIntCollection* collection)
	{m_paramModifyFlagCollection = collection;}

	void addModifyFlagToCollection();


 private:
	void copyData(const CSCVisualizePinState &pinState);

	CSCCmdSignal		*m_signal;

	CSC::DMD::CSCInitMode		m_initMode;
	CSC::DMD::CSCVForceMode		m_vForceMode;
	
	CSC::DMD::CSCDriverStatus	m_driverState;
	CSC::DMD::CSCDriveMode		m_driverMode;

	double m_driverVRange;
	double m_vih;
	double m_vil;
	double m_vihh;

	CSC::DMD::CSCCmpStatus m_comparatorState;
	double m_comparatorVRange;
	double m_voh;
	double m_vol;

	bool m_paramModifyFlag[Visualize::PinStateMaxParam];
	CSCCmdIntCollection*	    m_paramModifyFlagCollection;
};

#endif //_CMDDATAMODEL_VISUALIZE_PINSTATE_H

