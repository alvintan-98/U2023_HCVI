//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           07/24/06
//
//   Author:         Hong Lin
//
//   Description:    dibu per signal data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_DIBU_H
#define _CMDDATAMODEL_DIBU_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CmdIntCollection.h"
#include "CscDmdApi.h"

class CSCCmdDibu : public CSCCmdResult
{
public:
	CSCCmdDibu ();
	virtual ~ CSCCmdDibu ();


	CSCCmdDibu& operator=(const CSCCmdDibu& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDibu;}

	CSCCmdSignal* getSignal() const {return m_signal;}
	void setSignal(CSCCmdSignal *signal){m_signal = signal;}
	std::string getSignalName() const;

	CSC::DMD::CSCDIBUChannelType	getDibuChannelType() const {return m_dibuChannelType;}
	void setDibuChannelType(CSC::DMD::CSCDIBUChannelType dibuChannelType) {m_dibuChannelType = dibuChannelType;}

	CSC::DMD::CSCDIBStatus	getDibuStatus() const {return m_dibuStatus;}
	void setDibuStatus(CSC::DMD::CSCDIBStatus dibuStatus) {m_dibuStatus = dibuStatus;}

	CSC::DMD::CSCConnectStatus getDibuConnectStatus() const {return m_dibuConnectStatus;}
	void setDibuConnectStatus(CSC::DMD::CSCConnectStatus dibuConnectStatus) {m_dibuConnectStatus = dibuConnectStatus;}

	CSC::DMD::CSCSupplyMode getDibuSupplyMode() const {return m_dibuSupplyMode;}
	void setDibuSupplyMode(CSC::DMD::CSCSupplyMode dibuSupplyMode) {m_dibuSupplyMode = dibuSupplyMode;}

	CSC::DMD::CSCSupplyStatus getDibuSupplyStatus() const {return m_dibuSupplyStatus;}
	void setDibuSupplyStatus(CSC::DMD::CSCSupplyStatus dibuSupplyStatus) {m_dibuSupplyStatus = dibuSupplyStatus;}

	unsigned long long	getDibuCBitsVal() const {return m_dibuCBitsVal;}
	void setDibuCBitsVal(unsigned long long dibuCBitsVal) {m_dibuCBitsVal = dibuCBitsVal;}

	unsigned long long	getDibuCBitsReadVal() const {return m_dibuCBitsReadVal;}
	void setDibuCBitsReadVal(unsigned long long dibuCBitsReadVal) {m_dibuCBitsReadVal = dibuCBitsReadVal;}

	std::map<int, int>	getParamModifyFlags() const {return m_paramModifyFlags;}
	void setParamModifyFlagbyIndex(int paramIndex, bool modifyFlag);


	void removeParamModifyFlagbyIndex(int paramIndex);
	void removeAllParamModifyFlags() {m_paramModifyFlags.clear();}
	
	std::map<int, std::string>	getParamMessages() const {return m_paramMessages;}
	void setParamMessages(std::map<int, std::string> paramMessages) {m_paramMessages = paramMessages;}
	void setParamMessagebyIndex(int paramIndex, std::string message);
	std::string getParamMessagebyIndex(int paramIndex) {return m_paramMessages[paramIndex];}


	void removeAllParamMessages() {m_paramMessages.clear();}
	
private:
	void copyData(const CSCCmdDibu &dibu); 

	CSCCmdSignal*				m_signal;

	CSC::DMD::CSCDIBUChannelType			m_dibuChannelType;
	CSC::DMD::CSCDIBStatus					m_dibuStatus;
	CSC::DMD::CSCConnectStatus				m_dibuConnectStatus; 

	CSC::DMD::CSCSupplyMode					m_dibuSupplyMode;
	CSC::DMD::CSCSupplyStatus				m_dibuSupplyStatus;

	unsigned long long						m_dibuCBitsVal;
	unsigned long long						m_dibuCBitsReadVal;

	std::map<int, int>						m_paramModifyFlags;
	std::map<int, std::string>				m_paramMessages;
};

#endif //_CMDDATAMODEL_DIBU_H

