#ifndef _CSC_CMD_APG_STEERING_SIGNAL_H_
#define _CSC_CMD_APG_STEERING_SIGNAL_H_

#include <string>
#include "CmdResult.h"
#include "CscDmdApi.h"

class CSCCmdApgSteeringSignal : public CSCCmdResult
{
 public:
	CSCCmdApgSteeringSignal()
	  : m_type(CSC::DMD::APGSIGTYPE_EMPTY),
		m_altType(CSC::DMD::APGSIGTYPE_EMPTY),
		m_resourceId(CSC::DMD::X0),
		m_altResourceId(CSC::DMD::X0) {}
	virtual ~CSCCmdApgSteeringSignal() {}
	CSCCmdApgSteeringSignal(const CSCCmdApgSteeringSignal& source) {
		copyData(source);
	}
	CSCCmdApgSteeringSignal& operator=(const CSCCmdApgSteeringSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdApgSteeringSignal;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void setType(CSC::DMD::CSCAPGSignalType type) { m_type = type; }
	CSC::DMD::CSCAPGSignalType getType() const { return m_type; }

	void setAltType(CSC::DMD::CSCAPGSignalType type) { m_altType = type; }
	CSC::DMD::CSCAPGSignalType getAltType() const { return m_altType; }

	void setResourceId(CSC::DMD::CSCAPGResourceID id) { m_resourceId = id; }
	CSC::DMD::CSCAPGResourceID getResourceId() const { return m_resourceId; }

	void setAltResourceId(CSC::DMD::CSCAPGResourceID id) {
		m_altResourceId = id;
	}
	CSC::DMD::CSCAPGResourceID getAltResourceId() const {
		return m_altResourceId;
	}

	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdApgSteeringSignal& source) {
		m_name = source.m_name;
		m_type = source.m_type;
		m_altType = source.m_altType;
		m_resourceId = source.m_resourceId;
		m_altResourceId = source.m_altResourceId;
	}

	std::string m_name;
	CSC::DMD::CSCAPGSignalType m_type;
	CSC::DMD::CSCAPGSignalType m_altType;
	CSC::DMD::CSCAPGResourceID m_resourceId;
	CSC::DMD::CSCAPGResourceID m_altResourceId;
};

#endif //_CSC_CMD_APG_STEERING_SIGNAL_H_
