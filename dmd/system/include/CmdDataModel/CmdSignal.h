#ifndef _CSC_CMD_SIGNAL_H_

#include <limits>
#include <map>
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CscDmdApi.h"

#ifdef max
#undef max
#endif

class CSCCmdSignal : public CSCCmdResult
{
 public:
	CSCCmdSignal()
	  : m_isElemental(true),
		m_type(CSC::DMD::SIGTYPE_IN),
		m_scanUse(CSC::DMD::SCANUSE_NONE),
		m_ID(std::numeric_limits<unsigned int>::max()), 
		m_mAPGSigType(CSC::DMD::APGSIGTYPE_EMPTY),
		m_aAPGSigType(CSC::DMD::APGSIGTYPE_EMPTY),
		m_mAPGRes(CSC::DMD::X0),
		m_aAPGRes(CSC::DMD::X0) {}
	CSCCmdSignal(const CSCCmdSignal &source) {
		copyData(source);
	}
	virtual ~CSCCmdSignal() {}
	CSCCmdSignal &operator=(const CSCCmdSignal &source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *root);
	virtual void unmarshal(DOMElement *root);
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdSignal;
	}

	void setName(const std::string &name) { m_name = name;}
	const std::string& getName() const { return m_name;}

	bool isElemental() const  { return m_isElemental; }
	void setIsElemental(bool type) { m_isElemental = type; }

	void setType(CSC::DMD::CSCSignalType type) { m_type = type; }
	CSC::DMD::CSCSignalType getType() const { return m_type; }

	void setScanUse(CSC::DMD::CSCSignalScanType use) { m_scanUse = use; }
	CSC::DMD::CSCSignalScanType getScanUse() const { return m_scanUse; }

	void setID(unsigned int ID) { m_ID = ID; }
	unsigned int getID() const { return m_ID;}

	void setResourceName(unsigned int site, const std::string& name) {
		m_resourceNames[site] = name;
	}
	std::string getResourceName(unsigned int site = 0) const {
		std::string name;
		std::map<unsigned int,std::string>::const_iterator pos =
		  m_resourceNames.find(site);
		if (pos != m_resourceNames.end()) {
			name = pos->second;
		}
		return name;
	}
	const std::map<unsigned int,std::string>& getResourceNames() const {
		return m_resourceNames;
	}

	void setChassis(unsigned int site, unsigned int chassis) {
		m_chassises[site] = chassis;
	}
	unsigned int getChassis(unsigned int site = 0) const {
		unsigned int chassis = std::numeric_limits<unsigned int>::max();
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_chassises.find(site);
		if (pos != m_chassises.end()) {
			chassis = pos->second;
		}
		return chassis;
	}
	const std::map<unsigned int,unsigned int>& getChassises() const {
		return m_chassises;
	}

	void setSlot(unsigned int site, unsigned int slot) {
		m_slots[site] = slot;
	}
	unsigned int getSlot(unsigned int site = 0) const {
		unsigned int slot = std::numeric_limits<unsigned int>::max();
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_slots.find(site);
		if (pos != m_slots.end()) {
			slot = pos->second;
		}
		return slot;
	}
	const std::map<unsigned int,unsigned int>& getSlots() const {
		return m_slots;
	}

	void setChannel(unsigned int site, unsigned int channel) {
		m_channels[site] = channel;
	}
	unsigned int getChannel(unsigned int site = 0) const {
		unsigned int channel = std::numeric_limits<unsigned int>::max();
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_channels.find(site);
		if (pos != m_channels.end()) {
			channel = pos->second;
		}
		return channel;
	}
	const std::map<unsigned int,unsigned int>& getChannels() const {
		return m_channels;
	}

	void setInstrument(const std::string instrument) {
		m_instrument = instrument;
	}
	const std::string& getInstrument() const { return m_instrument;}

	void addMember(const std::string& name) {
		m_memberNames.push_back(name);
	}
	const std::vector<std::string>& getMemberNames() const {
		return m_memberNames;
	}

	void addElemMember(const std::string& name) {
		for (std::vector<std::string>::const_iterator pos =
		  m_elemMemberNames.begin();pos != m_elemMemberNames.end(); ++pos) {
			if (*pos == name) {
				return;
			}
		}
		m_elemMemberNames.push_back(name);
	}
	const std::vector<std::string>& getElemMemberNames() const {
		return m_elemMemberNames;
	}

	void addGroup(const std::string& name) {
		m_groupNames.push_back(name);
	}
	const std::vector<std::string>& getGroupNames() const {
		return m_groupNames;
	}
	
	void setAPGMSigType(CSC::DMD::CSCAPGSignalType type) {
		m_mAPGSigType = type;
	}
	CSC::DMD::CSCAPGSignalType getAPGMSigType() { return m_mAPGSigType; }

	void setAPGASigType(CSC::DMD::CSCAPGSignalType type) {
		m_aAPGSigType = type;
	} 
	CSC::DMD::CSCAPGSignalType getAPGASigType() { return m_aAPGSigType; }

	void setAPGMRes(CSC::DMD::CSCAPGResourceID id) { m_mAPGRes = id; }
	CSC::DMD::CSCAPGResourceID getAPGMRes() { return m_mAPGRes; }

	void setAPGARes(CSC::DMD::CSCAPGResourceID id) { m_aAPGRes = id; }
	CSC::DMD::CSCAPGResourceID getAPGARes() { return m_aAPGRes; }

	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdSignal &source);


	std::string m_name;
	bool m_isElemental;
	CSC::DMD::CSCSignalType m_type;
	CSC::DMD::CSCSignalScanType m_scanUse;
	unsigned int m_ID;
	std::map<unsigned int,std::string>m_resourceNames;
	std::map<unsigned int,unsigned int>m_chassises;
	std::map<unsigned int,unsigned int>m_slots;
	std::map<unsigned int,unsigned int>m_channels;
	std::string m_instrument;
	std::vector<std::string> m_memberNames;
	std::vector<std::string> m_elemMemberNames;
	std::vector<std::string> m_groupNames;
	CSC::DMD::CSCAPGSignalType m_mAPGSigType;
	CSC::DMD::CSCAPGSignalType m_aAPGSigType;
	CSC::DMD::CSCAPGResourceID m_mAPGRes;
	CSC::DMD::CSCAPGResourceID m_aAPGRes;
};

#define  _CSC_CMD_SIGNAL_H_
#endif //_CSC_CMD_SIGNAL_H_
