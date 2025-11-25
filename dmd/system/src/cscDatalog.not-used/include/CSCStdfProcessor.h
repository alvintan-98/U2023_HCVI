#ifndef  _CSC_STDF_PROCESSOR_H_

#include <map>
#include <string>
#include "CSCDatalog.h"
#include "CSCDatalogProcessor.h"
#include "CSCStdfWriter.h"
#include "CSCDatalogTestFilter.h"

namespace CSC {
namespace STDF {

class Processor : public Datalog::Processor
{
public:
	Processor()
	  : m_writer(0),
		m_options(0),
		m_gotLotInfo(false),
		m_deviceSummary(0) {}
	virtual ~Processor() {
		delete m_writer;
	}

	virtual void setFilterOptions(unsigned long options);
	virtual unsigned long getFilterOptions() const { return m_options; }

	virtual void addTestFilter(unsigned long testNumber) {
		m_testFilter.addNumber(testNumber);
	}
	virtual void addTestFilter(unsigned long firstTestNumber,
	  unsigned long lastTestNumber) {
		m_testFilter.addRange(firstTestNumber, lastTestNumber);
	}
	virtual void addTestFilter(const std::string& testName) {
		m_testFilter.addName(testName);
	}

	virtual void removeTestFilter(unsigned long testNumber) {
		m_testFilter.removeNumber(testNumber);
	}
	virtual void removeTestFilter(unsigned long firstTestNumber,
	  unsigned long lastTestNumber) {
		m_testFilter.removeRange(firstTestNumber, lastTestNumber);
	}
	virtual void removeTestFilter(const std::string& testName) {
		m_testFilter.removeName(testName);
	}

	virtual void clearTestNumbers() { m_testFilter.clearNumbers(); }
	virtual void clearTestNames() { m_testFilter.clearNames(); }

	virtual std::vector<std::pair<unsigned long,unsigned long> >
	  getTestFilterNumbers() const {
		std::vector<std::pair<unsigned long,unsigned long> >numbers;
		const std::map<unsigned long,std::pair<unsigned long,unsigned long> >&
		  testNumbers = m_testFilter.getNumbers();
		for (std::map<unsigned long,std::pair<unsigned long,unsigned long> >
		  ::const_iterator pos = testNumbers.begin(); pos != testNumbers.end();
		  ++pos) {
			numbers.push_back(pos->second);
		}
		return numbers;
	}
	virtual std::vector<std::string>getTestFilterNames() const {
	    std::vector<std::string>names;
		const std::set<std::string>&testNames = m_testFilter.getNames();
		for (std::set<std::string>::const_iterator pos = testNames.begin();
		  pos != testNames.end(); ++pos) {
			names.push_back(*pos);
		}
	    return names;
	}

	virtual void start() {
		m_writer = new Writer();
		m_gotLotInfo = false;
	}
	virtual void stop() {
		delete m_writer;
		m_writer = 0;
		m_testSummaries.clear();
		m_hardBinSummaries.clear();
		m_softBinSummaries.clear();
		delete m_deviceSummary;
		m_deviceSummary = 0;
	};

	virtual bool wantRecord(const Datalog::Record& record);
	virtual void processRecord(Datalog::Record& record);

    virtual void acceptCommand(const std::string& command,
      const std::string& arg) {
		if (command == "SetFileName") {
			m_fileName = arg;
		}
	};

private:
	Processor(const Processor& source);
	Processor& operator=(const Processor& source);

	Writer *m_writer;
	unsigned long m_options;
	Datalog::TestFilter m_testFilter;
	std::string m_fileName;
	bool m_gotLotInfo;
	std::map<unsigned int,Datalog::TestSummaryRecord>m_testSummaries;
	std::map<unsigned int,Datalog::HardBinSummaryRecord>m_hardBinSummaries;
	std::map<unsigned int,Datalog::SoftBinSummaryRecord>m_softBinSummaries;
	Datalog::DeviceSummaryRecord *m_deviceSummary;
};

} // namespace STDF
} // namespace CSC

#define  _CSC_STDF_PROCESSOR_H_
#endif //_CSC_STDF_PROCESSOR_H_
