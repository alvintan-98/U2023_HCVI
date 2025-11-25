#ifndef _CSC_CMD_DMD_STATUS_H_

#include <string>
#include "CmdResult.h"
#include "TstExecCmd.h"
#include <iostream>

class CSCCmdDmdStatus : public CSCCmdResult
{
 public:
	CSCCmdDmdStatus()
	  : m_status(CSC::DMD::EVENT_OK) {};
	CSCCmdDmdStatus(const std::string& command,
	  CSC::DMD::CSCCommandStatus status = CSC::DMD::EVENT_OK)
	  : m_command(command),
		m_status(status) {};
	CSCCmdDmdStatus(const std::string& command, CSC::DMD::CSCCommandStatus
	  status, const std::string& errorMessage)
	  : m_command(command),
		m_status(status),
		m_errorMessage(errorMessage) {};
	~CSCCmdDmdStatus() {};
	CSCCmdDmdStatus(const CSCCmdDmdStatus& source)
	  : m_command(source.m_command),
		m_status(source.m_status),
		m_errorMessage(source.m_errorMessage) {};
	CSCCmdDmdStatus& operator=(const CSCCmdDmdStatus& source) {
		if (this != &source) {
			m_command = source.m_command;
			m_status = source.m_status;
			m_errorMessage = source.m_errorMessage;
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdDmdStatus;
	}

	void setCommand(const std::string& command) {
		m_command = command;
	}
	std::string getCommand() const { return m_command; }

	void setStatus(CSC::DMD::CSCCommandStatus status) { m_status = status; }
	CSC::DMD::CSCCommandStatus getStatus() const { return m_status; }

	void setErrorMessage(const std::string& errorMessage) {
		m_errorMessage = errorMessage;
	}
	std::string getErrorMessage() const { return m_errorMessage; }

private:
	std::string m_command;
	CSC::DMD::CSCCommandStatus m_status;
	std::string m_errorMessage;
};

#define  _CSC_CMD_DMD_STATUS_H_
#endif //_CSC_CMD_DMD_STATUS_H_
