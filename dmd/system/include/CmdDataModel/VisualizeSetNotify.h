//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           06/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize set notify 
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_NOTIFY_H
#define _CMDDATAMODEL_VISUALIZE_NOTIFY_H

#include <string>
#include "CmdResult.h"
#include "CmdIntCollection.h"
#include "CmdStringCollection.h"
#include "CscDmdApi.h"
#include "VisualizeCommonDef.h"



class CSCVisualizeSetNotify : public CSCCmdResult
{
public:
	CSCVisualizeSetNotify ();
	virtual ~ CSCVisualizeSetNotify ();
	CSCVisualizeSetNotify(const CSCVisualizeSetNotify& source);
	CSCVisualizeSetNotify& operator=(const CSCVisualizeSetNotify& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeSetNotify;}


	int getParamSize() const {return m_paramSize;}

	std::string getSignalName() const {return m_signalName;}
	void setSignalName(std::string signalName){m_signalName = signalName;}
	
	std::vector<unsigned int> getPassFlags()const {return m_passFlags;}
	std::vector<std::string>	getMessages()const {return m_messages;}
	
	unsigned int	getPassFlag(int paramIndex)const {return m_passFlags[paramIndex];}
	void setPassFlag(int paramIndex, unsigned int passFlag){m_passFlags[paramIndex]=passFlag;}
	
	std::string getMessage(int paramIndex)const{return m_messages[paramIndex];}
	void setMessage(int paramIndex, std::string message){m_messages[paramIndex]=message;}

	void addPassFlagsToCollection();


	void addMessagesToCollection();


private:
	void copyData(const CSCVisualizeSetNotify &source); 	int								m_paramSize;
	std::string						m_signalName;
	std::vector<unsigned int>		m_passFlags;
	CSCCmdIntCollection*			m_passFlagCollection;
	std::vector<std::string>		m_messages;
	CSCCmdStringCollection*		    m_messageCollection;

};

#endif //_CMDDATAMODEL_VISUALIZE_NOTIFY_H

