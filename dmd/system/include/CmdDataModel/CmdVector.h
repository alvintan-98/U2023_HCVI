#ifndef _CSC_CMD_VECTOR_H_
#define _CSC_CMD_VECTOR_H_

#include <bitset>
#include <limits>
#include <map>
#include <string>
#include <vector>
#include "CmdResult.h"

#ifdef max
#undef max
#endif

class CSCCmdVector : public CSCCmdResult
{
 public:
	CSCCmdVector()
	  : m_siteNumber(0),
		m_number(std::numeric_limits<unsigned long long>::max()),
		m_address(std::numeric_limits<unsigned long long>::max()),
		m_repeatCount(std::numeric_limits<unsigned int>::max()),
		m_fset(std::numeric_limits<unsigned int>::max()),
		m_tset(std::numeric_limits<unsigned int>::max()),
		m_seqInstructions(0),
		m_loopCount(0),
		m_loopNesting(0),
		m_loopEndAddress(std::numeric_limits<unsigned long long>::max()),
		m_apgCodeSize(0) {}
	~CSCCmdVector() {}
	CSCCmdVector(const CSCCmdVector& source) {
		copyData(source);
	}
	CSCCmdVector& operator=(const CSCCmdVector& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdVector;
	}

	void setSiteNumber(unsigned int siteNumber) { m_siteNumber = siteNumber; }
	unsigned int getSiteNumber() const { return m_siteNumber; }

	void setNumber(unsigned long long number) { m_number = number; }
	unsigned long long getNumber() const { return m_number; }

	void setAddress(unsigned long long address) { m_address = address; }
	unsigned long long getAddress() const { return m_address; }

	void addCycle(unsigned long long cycle) { m_cycles.push_back(cycle); }
	unsigned int getNumCycles() const {
		return static_cast<unsigned int>(m_cycles.size());
	}
	const std::vector<unsigned long long>& getCycles() const {
		return m_cycles;
	}

	void setRepeatCount(unsigned int count) { m_repeatCount = count; }
	unsigned int getRepeatCount() const { return m_repeatCount; }

	void addLabel(const std::string& label) { m_labels.push_back(label); }
	unsigned int getNumLabels() const {
		return static_cast<unsigned int>(m_labels.size());
	}
	const std::vector<std::string>&getLabels() const { return m_labels; }

	void setWftName(const std::string& name) { m_wftName = name; }
	const std::string& getWftName() const { return m_wftName; }

	void setFSet(unsigned int fset) { m_fset = fset; }
	unsigned int getFSet() const { return m_fset; }

	void setTSet(unsigned int tset) { m_tset = tset; }
	unsigned int getTSet() const { return m_tset; }

	void setSeqInstructions(unsigned int instructions) {
		m_seqInstructions = instructions;
	}
	unsigned int getSeqInstructions() const { return m_seqInstructions; }

	void setIdle(bool idle) { m_flags[FlagIsIdle] = idle; }
	bool isIdle() const { return m_flags[FlagIsIdle]; }

	void setMatch(bool match) { m_flags[FlagIsMatch] = match; }
	bool isMatch() const { return m_flags[FlagIsMatch]; }

	void setLoopStart(bool start) { m_flags[FlagIsLoopStart] = start; }
	bool isLoopStart() const { return m_flags[FlagIsLoopStart]; }

	void setLoopEnd(bool end) { m_flags[FlagIsLoopEnd] = end; }
	bool isLoopEnd() const { return m_flags[FlagIsLoopEnd]; }

	void setLoopCount(unsigned int count) { m_loopCount = count; }
	unsigned int getLoopCount() const { return m_loopCount; }

	void setLoopNesting(unsigned int nesting) { m_loopNesting = nesting; }
	unsigned int getLoopNesting() const { return m_loopNesting; }

	void setLoopEndAddress(unsigned int address) { m_loopEndAddress = address; }
	unsigned long long getLoopEndAddress() const { return m_loopEndAddress; }

	void setScan(bool value) { m_flags[FlagIsScan] = value; }
	bool isScan() const { return m_flags[FlagIsScan]; }

	void setDSM(bool value) { m_flags[FlagIsDSM] = value; }
	bool isDSM() const { return m_flags[FlagIsDSM]; }

	void setGoto(bool value) { m_flags[FlagIsGoto] = value; }
	bool isGoto() const { return m_flags[FlagIsGoto]; }

	void setUserCollectCGSF(bool value) {
		m_flags[FlagIsUserCollectCGSF] = value;
	}
	bool isUserCollectCGSF() const {
		return m_flags[FlagIsUserCollectCGSF];
	}

	void setUserCondGotoStart(bool value) {
		m_flags[FlagIsUserCondGotoStart] = value;
	}
	bool isUserCondGotoStart() const {
		return m_flags[FlagIsUserCondGotoStart];
	}

	void setUserCondGotoEnd(bool value) {
		m_flags[FlagIsUserCondGotoEnd] = value;
	}
	bool isUserCondGotoEnd() const {
		return m_flags[FlagIsUserCondGotoEnd];
	}

	void setGotoLabel(const std::string& label) { m_gotoLabel = label; }
	const std::string& getGotoLabel() const { return m_gotoLabel; }

	void setVectorData(const std::string& data) { m_vectorData = data; }
	const std::string& getVectorData() const { return m_vectorData; }

	void addSignalVectorData(const std::string& signalName, const std::string&
	  data) {
		m_signalVectorData[signalName] = data;
	}
	const std::map<std::string,std::string>&getSignalVectorData() const {
		return m_signalVectorData;
	}

	void addScanData(const std::string& signalName, const std::string& data) {
		m_scanData[signalName] = data;
	}
	const std::map<std::string,std::string>&getScanData() const {
		return m_scanData;
	}

	void addSignalApgData(const std::string& signalName, const std::string&
	  data) {
		m_signalApgData[signalName] = data;
	}
	const std::map<std::string,std::string>&getSignalApgData() const {
		return m_signalApgData;
	}

	void setMasked(bool masked) { m_flags[FlagIsMasked] = masked; }
	bool isMasked() const { return m_flags[FlagIsMasked]; }

	void setInsertLoop(bool insert) { m_flags[FlagInsertLoop] = insert; }
	bool insertLoop() const { return m_flags[FlagInsertLoop]; }

	void setRemoveLoop(bool remove) { m_flags[FlagRemoveLoop] = remove; }
	bool removeLoop() const { return m_flags[FlagRemoveLoop]; }

	void setSetLoopCount(bool set) { m_flags[FlagSetLoopCount] = set; }
	bool setLoopCount() const { return m_flags[FlagSetLoopCount]; }

	void setInsertStop(bool insert) { m_flags[FlagInsertStop] = insert; }
	bool insertStop() const { return m_flags[FlagInsertStop]; }

	void setRemoveStop(bool remove) { m_flags[FlagRemoveStop] = remove; }
	bool removeStop() const { return m_flags[FlagRemoveStop]; }

	void addSignalName(const std::string& name) {
		m_signalNames.push_back(name);
	}
	unsigned int getNumSignalNames() const {
		return static_cast<unsigned int>(m_signalNames.size());
	}

	const std::vector<std::string>& getSignalNames() const {
		return m_signalNames;
	}
	void setSignalNames(const std::vector<std::string>& signalNames) {
		m_signalNames = signalNames;
	}
	
	void setApgPatternName(const std::string& name) { m_apgPatternName = name; }
	const std::string& getApgPatternName() const { return m_apgPatternName; }

	void addApgWftName(const std::string& name) {
		m_apgWftNames.push_back(name);
	}
	void setApgWftNames(const std::vector<std::string>& names) {
		m_apgWftNames = names;
	}
	const std::vector<std::string>& getApgWftNames() const {
		return m_apgWftNames;
	}

	void setApgConditionData(const std::string& data) {
		m_apgConditionData = data;
	}
	const std::string& getApgConditionData() const {
		return m_apgConditionData;
	}

	void setApgStartCode(const std::string& data) { m_apgStartCode = data; }
	const std::string& getApgStartCode() const { return m_apgStartCode; }

	void setApgCodeSize(unsigned int size) { m_apgCodeSize = size; }
	unsigned int getApgCodeSize() const { return m_apgCodeSize; }

	void setSignalGroupName(const std::string& signalGroupName) {
		m_signalGroupName = signalGroupName;
	}
	const std::string& getSignalGroupName() const { return m_signalGroupName; }

	void setLastWftName(const std::string& lastWftName) {
		m_lastWftName = lastWftName;
	}
	const std::string& getLastWftName() const { return m_lastWftName; }

	virtual std::string toSTILString() const;

private:
	void copyData(const CSCCmdVector& source) {
		m_siteNumber = source.m_siteNumber;
		m_number = source.m_number;
		m_address = source.m_address;
		m_cycles = source.m_cycles;
		m_repeatCount = source.m_repeatCount;
		m_labels = source.m_labels;
		m_wftName = source.m_wftName;
		m_fset = source.m_fset;
		m_tset = source.m_tset;
		m_seqInstructions = source.m_seqInstructions;
		m_loopCount = source.m_loopCount;
		m_loopNesting = source.m_loopNesting;
		m_loopEndAddress = source.m_loopEndAddress;
		m_gotoLabel = source.m_gotoLabel;
		m_vectorData = source.m_vectorData;
		m_scanData = source.m_scanData;
		m_signalNames = source.m_signalNames;
		m_apgPatternName = source.m_apgPatternName;
		m_apgWftNames = source.m_apgWftNames;
		m_apgConditionData = source.m_apgConditionData;
		m_apgStartCode = source.m_apgStartCode;
		m_apgCodeSize = source.m_apgCodeSize;
		m_signalGroupName = source.m_signalGroupName;
		m_lastWftName = source.m_lastWftName; 	
		m_flags = source.m_flags;
	}
	unsigned int m_siteNumber;
	unsigned long long m_number;
	unsigned long long m_address;
	std::vector<unsigned long long>m_cycles;
	unsigned int m_repeatCount;
	std::vector<std::string>m_labels;
	std::string m_wftName;
	unsigned int m_fset;
	unsigned int m_tset;
	unsigned int m_seqInstructions;
	unsigned int m_loopCount;
	unsigned int m_loopNesting;
	unsigned long long m_loopEndAddress;
	std::string m_gotoLabel;
	std::string m_vectorData;

	std::map<std::string,std::string> m_signalVectorData;
	std::map<std::string,std::string> m_signalApgData;
	std::map<std::string,std::string> m_scanData;

	std::vector<std::string>m_signalNames;
	std::string m_apgPatternName;
	std::vector<std::string>m_apgWftNames;
	std::string m_apgConditionData;
	std::string m_apgStartCode;
	unsigned int m_apgCodeSize;
	std::string m_signalGroupName;
	std::string m_lastWftName; 	

	enum {
		FlagIsIdle = 0,
		FlagIsMatch,
		FlagIsLoopStart,
		FlagIsLoopEnd,
		FlagIsScan,
		FlagIsDSM,
		FlagIsGoto,
		FlagIsUserCollectCGSF,
		FlagIsUserCondGotoStart,
		FlagIsUserCondGotoEnd,
		FlagIsMasked,
		FlagInsertLoop,
		FlagRemoveLoop,
		FlagSetLoopCount,
		FlagInsertStop,
		FlagRemoveStop,
		NumFlags,
	};
	std::bitset<NumFlags>m_flags;
};

extern std::ostream& operator<<(std::ostream& stream, const CSCCmdVector&
  object);

#endif //_CSC_CMD_VECTOR_H_
