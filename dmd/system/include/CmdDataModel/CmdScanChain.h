#ifndef _CSC_CMD_SCAN_CHAIN_H_

#include <string>
#include <vector>
#include "CmdResult.h"

class CSCCmdScanChain : public CSCCmdResult
{
 public:
	CSCCmdScanChain()
	  : m_length(0),
		m_outLength(0),
		m_inversion(static_cast<unsigned int>(-1)) {}
	CSCCmdScanChain(const CSCCmdScanChain& source)
	  : m_name(source.m_name),
		m_length(source.m_length),
		m_outLength(source.m_outLength),
		m_cells(source.m_cells),
		m_in(source.m_in),
		m_out(source.m_out),
		m_masterClock(source.m_masterClock),
		m_slaveClock(source.m_slaveClock),
		m_inversion(source.m_inversion) {}
	~CSCCmdScanChain() {}	
	CSCCmdScanChain& operator=(const CSCCmdScanChain& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_length = source.m_length;
			m_outLength = source.m_outLength;
			m_cells = source.m_cells;
			m_in = source.m_in;
			m_out = source.m_out;
			m_masterClock = source.m_masterClock;
			m_slaveClock = source.m_slaveClock;
			m_inversion = source.m_inversion;
		}
		return *this;
	}

	void setName(const std::string &name){ m_name = name; }
	const std::string& getName() const { return m_name; }

	void setLength(unsigned int length) { m_length = length; }
	unsigned int getLength()const { return m_length; }

	void setOutLength(unsigned int length) { m_outLength = length; }
	unsigned int getOutLength() const { return m_outLength; }

	void addCell(const std::string &name) { m_cells.push_back(name); }
	void setCells(const std::vector<std::string>&cells) { m_cells = cells; }
	const std::vector<std::string>&getCells() const { return m_cells; }

	void setIn(const std::string &name){ m_in = name; }
	const std::string& getIn() const { return m_in; }

	void setOut(const std::string &name){ m_out = name; }
	const std::string& getOut() const { return m_out; }

	void setMasterClock(const std::string &name){ m_masterClock = name; }
	const std::string& getMasterClock() const { return m_masterClock; }

	void setSlaveClock(const std::string &name){ m_slaveClock = name; }
	const std::string& getSlaveClock() const { return m_slaveClock; }

	void setInversion(unsigned int inversion ){
		if (inversion == 0 || inversion == 1) {
			m_inversion = inversion;
		}
	}
	unsigned int getInversion() const { return m_inversion; }

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdScanChain;
	}

	virtual std::string toSTILString()const;

private:
	std::string m_name;
	unsigned int m_length;
	unsigned int m_outLength;
	std::vector<std::string>m_cells;
	std::string m_in;
	std::string m_out;
	std::string m_masterClock;
	std::string m_slaveClock;
	unsigned int m_inversion;
};

extern std::ostream& operator<<(std::ostream& stream, const CSCCmdScanChain&
  object);

#define  _CSC_CMD_SCAN_CHAIN_H_
#endif //_CSC_CMD_SCAN_CHAIN_H_
