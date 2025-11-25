#ifndef  _CSC_DATALOG_FUNCTIONAL_TEST_RECORD_H_

#include <map>
#include <vector>
#include "CSCDatalogTestRecord.h"
#include <sstream>

#include <cstring>

namespace CSC {
namespace Datalog {

class FunctionalVector;
class FunctionalSignal;

class FunctionalTestRecord : public TestRecord
{
public:
	FunctionalTestRecord()
	  : TestRecord(FunctionalTest, FunctionalTestName, Functional),
		m_stopCond(MissingULong),
		m_cycleCount(MissingULong),
		m_loopCount0(MissingULong),
		m_loopCount1(MissingULong),
		m_loopCount2(MissingULong),
		m_loopCount3(MissingULong),
		m_coutGroupA_z(MissingULong),
		m_coutGroupA_y(MissingULong),
		m_coutGroupA_x(MissingULong),
		m_coutGroupB_z(MissingULong),
		m_coutGroupB_y(MissingULong),
		m_coutGroupB_x(MissingULong),
		m_coutGroupC_z(MissingULong),
		m_coutGroupC_y(MissingULong),
		m_coutGroupC_x(MissingULong),
		m_coutGroupD_z(MissingULong),
		m_coutGroupD_y(MissingULong),
		m_coutGroupD_x(MissingULong),
		m_coutGroupE_z(MissingULong),
		m_coutGroupE_y(MissingULong),
		m_coutGroupE_x(MissingULong),
		m_coutGroupF_z(MissingULong),
		m_coutGroupF_y(MissingULong),
		m_coutGroupF_x(MissingULong){
                std::fill(m_pgData, m_pgData + sizeof(m_pgData) / sizeof(m_pgData[0]), MissingULong);
	}
	FunctionalTestRecord(const FunctionalTestRecord& source)
	  : TestRecord(source) {
		m_startPatternName = source.m_startPatternName;
		m_signalNames = source.m_signalNames;
		m_vectors = source.m_vectors;
		m_currentAPGSteeringName = source.m_currentAPGSteeringName;
		m_tgData = source.m_tgData;
		m_fCntAList = source.m_fCntAList;
		m_fCntBList = source.m_fCntBList;
		m_histRamSigNames = source.m_histRamSigNames;
		m_stopCond = source.m_stopCond;
		m_cycleCount = source.m_cycleCount;
		m_loopCount0 = source.m_loopCount0;
		m_loopCount1 = source.m_loopCount1;
		m_loopCount2 = source.m_loopCount2;
		m_loopCount3 = source.m_loopCount3;
		m_coutGroupA_z = source.m_coutGroupA_z;
		m_coutGroupA_y = source.m_coutGroupA_y;
		m_coutGroupA_x = source.m_coutGroupA_x;
		m_coutGroupB_z = source.m_coutGroupB_z;
		m_coutGroupB_y = source.m_coutGroupB_y;
		m_coutGroupB_x = source.m_coutGroupB_x;
		m_coutGroupC_z = source.m_coutGroupC_z;
		m_coutGroupC_y = source.m_coutGroupC_y;
		m_coutGroupC_x = source.m_coutGroupC_x;
		m_coutGroupD_z = source.m_coutGroupD_z;
		m_coutGroupD_y = source.m_coutGroupD_y;
		m_coutGroupD_x = source.m_coutGroupD_x;
		m_coutGroupE_z = source.m_coutGroupE_z;
		m_coutGroupE_y = source.m_coutGroupE_y;
		m_coutGroupE_x = source.m_coutGroupE_x;
		m_coutGroupF_z = source.m_coutGroupF_z;
		m_coutGroupF_y = source.m_coutGroupF_y;
		m_coutGroupF_x = source.m_coutGroupF_x;
		memcpy(m_pgData, source.m_pgData, sizeof(m_pgData));
	}
	virtual ~FunctionalTestRecord() {}

	FunctionalTestRecord& operator=(const FunctionalTestRecord& source) {
		if (this != &source) {
			TestRecord::operator=(source);
			m_startPatternName = source.m_startPatternName;
			m_signalNames = source.m_signalNames;
			m_vectors = source.m_vectors;
			m_currentAPGSteeringName = source.m_currentAPGSteeringName;
			m_tgData = source.m_tgData;
			m_fCntAList = source.m_fCntAList;
			m_fCntBList = source.m_fCntBList;
			m_histRamSigNames = source.m_histRamSigNames;
			m_stopCond = source.m_stopCond;
			m_cycleCount = source.m_cycleCount;
			m_loopCount0 = source.m_loopCount0;
			m_loopCount1 = source.m_loopCount1;
			m_loopCount2 = source.m_loopCount2;
			m_loopCount3 = source.m_loopCount3;
			m_coutGroupA_z = source.m_coutGroupA_z;
			m_coutGroupA_y = source.m_coutGroupA_y;
			m_coutGroupA_x = source.m_coutGroupA_x;
			m_coutGroupB_z = source.m_coutGroupB_z;
			m_coutGroupB_y = source.m_coutGroupB_y;
			m_coutGroupB_x = source.m_coutGroupB_x;
			m_coutGroupC_z = source.m_coutGroupC_z;
			m_coutGroupC_y = source.m_coutGroupC_y;
			m_coutGroupC_x = source.m_coutGroupC_x;
			m_coutGroupD_z = source.m_coutGroupD_z;
			m_coutGroupD_y = source.m_coutGroupD_y;
			m_coutGroupD_x = source.m_coutGroupD_x;
			m_coutGroupE_z = source.m_coutGroupE_z;
			m_coutGroupE_y = source.m_coutGroupE_y;
			m_coutGroupE_x = source.m_coutGroupE_x;
			m_coutGroupF_z = source.m_coutGroupF_z;
			m_coutGroupF_y = source.m_coutGroupF_y;
			m_coutGroupF_x = source.m_coutGroupF_x;
			memcpy(m_pgData, source.m_pgData, sizeof(m_pgData));
		}
		return *this;
	}

	void setStartPatternName(const std::string& name) {
		m_startPatternName = name;
	}
	const std::string& getStartPatternName() const {
		return m_startPatternName;
	}
	void setSignalNames(const std::vector<std::string>&names) {
		m_signalNames = names;
	}
	std::vector<std::string>getSignalNames() const { return m_signalNames; }
	std::string getSignalName(size_t index) const {
		std::string name;
		if (index < m_signalNames.size()) {
			name = m_signalNames.at(index);
		}
		return name;
	}
  
	void addVector(const FunctionalVector& vector) {
		m_vectors.push_back(vector);
	}
	size_t getNumVectors() const { return m_vectors.size(); }
	void resetVector() { m_vectors.clear(); }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

	std::string getCurrentAPGSteeringName() const {
		return m_currentAPGSteeringName;
	}
	void setCurrentAPGSteeringName(const std::string&name) {
		m_currentAPGSteeringName = name;
	} 
private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	std::string m_startPatternName;
	std::vector<std::string>m_signalNames;
	std::vector<FunctionalVector>m_vectors;
	std::string m_currentAPGSteeringName;
	static std::map<std::string,unsigned int>m_tagMap;
	// For TG histram data
	std::vector<unsigned int>m_tgData;
	std::vector<unsigned int>m_fCntAList;
	std::vector<unsigned int>m_fCntBList;
	std::vector<std::string>m_histRamSigNames;
	// For PG Histram data 
	// HistRamSize=64 rows, each row = 15 resources
	unsigned int m_pgData[HistRamSize * 15];
	unsigned int m_stopCond;
	unsigned int m_cycleCount;
	unsigned int m_loopCount0;
	unsigned int m_loopCount1;
	unsigned int m_loopCount2;
	unsigned int m_loopCount3;
	unsigned int m_coutGroupA_z, m_coutGroupA_y, m_coutGroupA_x;
	unsigned int m_coutGroupB_z, m_coutGroupB_y, m_coutGroupB_x;
	unsigned int m_coutGroupC_z, m_coutGroupC_y, m_coutGroupC_x;
	unsigned int m_coutGroupD_z, m_coutGroupD_y, m_coutGroupD_x;
	unsigned int m_coutGroupE_z, m_coutGroupE_y, m_coutGroupE_x;
	unsigned int m_coutGroupF_z, m_coutGroupF_y, m_coutGroupF_x;
};

class FunctionalVector
{
public:
	FunctionalVector()
	  : m_number(MissingULongLong),
		m_address(MissingULongLong),
		m_cycle(MissingULongLong),
		m_repeatCount(MissingULong) {}
	~FunctionalVector() {}
	FunctionalVector(const FunctionalVector& source) {
		copyData(source);
	}

	FunctionalVector& operator=(const FunctionalVector& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void setNumber(unsigned long long number) { m_number = number; }
	unsigned long long getNumber() const { return m_number; }

	void setAddress(unsigned long long address) { m_address = address; }
	unsigned long long getAddress() const { return m_address; }

	void setCycle(unsigned long long cycle) { m_cycle = cycle; }
	unsigned long long getCycle() const { return m_cycle; }

	void setRepeatCount(unsigned int count) { m_repeatCount = count; }
	unsigned int getRepeatCount() const { return m_repeatCount; }

	void setPatternName(const std::string& name) { m_patternName = name; }
	const std::string& getPatternName() const { return m_patternName; }

	void setVecTagName(const std::string& name) { m_vecTagName = name; }
	const std::string& getVecTagName() const { return m_vecTagName; }

	void setTimeSetName(const std::string& name) { m_timeSetName = name; }
	const std::string& getTimeSetName() const { return m_timeSetName; }

	void setOpCode(const std::string& opCode) { m_opCode = opCode; }
	const std::string& getOpCode() const { return m_opCode; }

	void addSignal(const FunctionalSignal& signal) {
		m_signals.push_back(signal);
	}
	size_t getNumSignals() const { return m_signals.size(); }
	std::vector<FunctionalSignal>getSignals() const;
	void resetSignal() { m_signals.clear(); }

private:
	void copyData(const FunctionalVector& source);

	unsigned long long m_number;
	unsigned long long m_address;
	unsigned long long m_cycle;
	unsigned int m_repeatCount;
	std::string m_patternName;
	std::string m_vecTagName;
	std::string m_timeSetName;
	std::string m_opCode;
	std::vector<FunctionalSignal>m_signals;
};

class FunctionalSignal
{
public:
	FunctionalSignal()
	  : m_expected(NoVectorState),
		m_measured(NoVectorState) {}
	FunctionalSignal(size_t index, VectorState expected, VectorState measured)
	  : m_signalIndex(index),
		m_expected(expected),
		m_measured(measured) {}
	~FunctionalSignal() {}

	FunctionalSignal(const FunctionalSignal& source) {
		m_signalIndex = source.m_signalIndex;
		m_expected = source.m_expected;
		m_measured = source.m_measured;
	}

	FunctionalSignal& operator=(const FunctionalSignal& source) {
		if (this != &source) {
			m_signalIndex = source.m_signalIndex;
			m_expected = source.m_expected;
			m_measured = source.m_measured;
		}
		return *this;
	}

	void setSignalIndex(size_t index) { m_signalIndex = index; }
	size_t getSignalIndex() const { return m_signalIndex; }

	void setExpectedState(VectorState state) { m_expected = state; };
	VectorState getExpectedState() const { return m_expected; };

	void setMeasuredState(VectorState state) { m_measured = state; };
	VectorState getMeasuredState() const { return m_measured; };

private:
	size_t m_signalIndex;
	VectorState m_expected;
	VectorState m_measured;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_FUNCTIONAL_TEST_RECORD_H_
#endif //_CSC_DATALOG_FUNCTIONAL_TEST_RECORD_H_
