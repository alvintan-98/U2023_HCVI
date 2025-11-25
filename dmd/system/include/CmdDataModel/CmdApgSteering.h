#ifndef _CSC_CMD_APG_STEERING_H_
#define _CSC_CMD_APG_STEERING_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdApgSteeringSignal.h"

class CSCCmdApgSteering : public CSCCmdResult
{
public:
	CSCCmdApgSteering() {}
	virtual ~CSCCmdApgSteering() {}
	CSCCmdApgSteering(const CSCCmdApgSteering& source) {
		copyData(source);
	}
	CSCCmdApgSteering& operator=(const CSCCmdApgSteering& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdApgSteering;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void addSignal(const CSCCmdApgSteeringSignal& signal) {
		m_signals.push_back(signal);
	}
	const std::vector<CSCCmdApgSteeringSignal>&getSignals() const {
		return m_signals;
	}

	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdApgSteering& source) {
		m_name = source.m_name;
		m_signals = source.m_signals;
	}

	std::string m_name;
	std::vector<CSCCmdApgSteeringSignal>m_signals;
};

#endif //_CSC_CMD_APG_STEERING_H_
