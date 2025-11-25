#ifndef  _CSC_REALTIME_PROCESSOR_H_

#include <iostream>
#include <map>
#include "CSCDatalog.h"
#include "CSCDatalogProcessor.h"
#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>
#include "CSCDatalogTestFilter.h"

//changed min to minimum because gcc 3.4.4 doesn't like min (a reserved name).
#ifndef mininmum
#define minimum(a,b) (a) < (b) ? (a) : (b)
#endif
#ifndef max
#define max(a,b) (a) > (b) ? (a) : (b)
#endif

static const int percentSize = 9;

#define RT_NAMESPACE CSC

namespace RT_NAMESPACE {

class RealTimeProcessor : public Datalog::Processor
{
public:
	RealTimeProcessor()
	  : m_ostream(&std::cout),
		m_width(80),
        m_apgDatalog(0),
        m_histRamDatalog(0),
        m_options(0),
		m_sortOrder(Datalog::BySiteNumber),
		m_siteWidth(4),
		m_testNoWidth(6),
		m_testDescWidth(26),
		m_lowLimitWidth(12),
		m_highLimitWidth(12),
		m_resultWidth(12),
		m_statusWidth(6),
		m_printTestRecordHeader(false), 
		m_printDeviceResultHeader(false), 
		m_savedTestNumber(0),
		m_queueText(false),
		m_textNo(500),
		m_hasParametricTest(false) {}

	virtual ~RealTimeProcessor();

	virtual Datalog::Processor *clone() const  {
		RealTimeProcessor *processor = new RealTimeProcessor;
		processor->m_width = m_width;
		processor->m_options = m_options;
		processor->m_testFilter = m_testFilter;
        processor->m_apgDatalog = m_apgDatalog;
		processor->m_histRamDatalog = m_histRamDatalog;
		return processor;
	}

	virtual void setDisplayWidth(unsigned int width) {
		m_width = width;
		updateTestDescWidth();
	}
	virtual unsigned int getDisplayWidth() const { return m_width; }

    virtual void setApgDatalog(unsigned int apgDatalog) {
		m_apgDatalog = apgDatalog;
	}
	virtual unsigned int getApgDatalog() const { return m_apgDatalog; }

    virtual void setHistRamDatalog(unsigned int histRamDatalog) {
		m_histRamDatalog = histRamDatalog;
	}
	virtual unsigned int getHistRamDatalog() const { return m_histRamDatalog; }

	virtual void setFilterOptions(unsigned int options) {
		m_options = options;
	}
	virtual unsigned int getFilterOptions() const { return m_options; }

	virtual void addTestFilter(unsigned int testNumber) {
		m_testFilter.addNumber(testNumber);
	}
	virtual void addTestFilter(unsigned int firstTestNumber,
	  unsigned int lastTestNumber) {
		m_testFilter.addRange(firstTestNumber, lastTestNumber);
	}
	virtual void addTestFilter(const std::string& testName) {
		m_testFilter.addName(testName);
	}

	virtual void removeTestFilter(unsigned int testNumber) {
		m_testFilter.removeNumber(testNumber);
	}
	virtual void removeTestFilter(unsigned int firstTestNumber,
	  unsigned int lastTestNumber) {
		m_testFilter.removeRange(firstTestNumber, lastTestNumber);
	}
	virtual void removeTestFilter(const std::string& testName) {
		m_testFilter.removeName(testName);
	}

	virtual void clearTestNumbers() { m_testFilter.clearNumbers(); }
	virtual void clearTestNames() { m_testFilter.clearNames(); }

	virtual std::vector<std::pair<unsigned int,unsigned int> >
	  getTestFilterNumbers() const {
		std::vector<std::pair<unsigned int,unsigned int> >numbers;
		const std::map<unsigned int,std::pair<unsigned int,unsigned int> >&
		  testNumbers = m_testFilter.getNumbers();
		for (std::map<unsigned int,std::pair<unsigned int,unsigned int> >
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

	virtual void start() {}
	virtual void stop();

	virtual bool wantRecord(const Datalog::Record& record);
	virtual void processRecord(Datalog::Record& record);

	virtual void acceptCommand(const std::string& command,
	  const std::string& arg);

	unsigned int getSiteWidth() { return m_siteWidth; } 
	void setSiteWidth(unsigned int width) { m_siteWidth = width; } 

	unsigned int getTestNoWidth() { return m_testNoWidth; } 
	void setTestNoWidth(unsigned int width) { m_siteWidth = width; } 

	unsigned int getTestDescWidth() {
		updateTestDescWidth();
		return m_testDescWidth;
	} 
	void setTestDescWidth(unsigned int width) { m_testDescWidth = width; } 

	unsigned int getLowLimitWidth() { return m_lowLimitWidth; } 
	void setLowLimitWidth(unsigned int width) { m_lowLimitWidth = width; } 

	unsigned int getHighLimitWidth() { return m_highLimitWidth; } 
	void setHighLimitWidth(unsigned int width) { m_highLimitWidth = width; } 

	unsigned int getResultWidth() { return m_resultWidth; } 
	void setResultWidth(unsigned int width) { m_resultWidth = width; } 

	unsigned int getStatusWidth() { return m_statusWidth; } 
	void setStatusWidth(unsigned int width) { m_statusWidth = width; } 

	bool isTestRecordHeaderPrinted() { return m_printTestRecordHeader; }
	void setTestRecordHeaderPrintFlag(bool flag) {
		m_printTestRecordHeader = flag;
	}

	bool isDeviceResultHeaderPrinted() { return m_printDeviceResultHeader; }
	void setDeviceResultHeaderPrintFlag(bool flag) {
		m_printDeviceResultHeader = flag;
	}

	bool hasParametricTest() { return m_hasParametricTest; }

    std::vector<std::string> getAPGNameList(std::string &APGSteeringName);

    std::vector<std::string> appendAPGResIDName(
     std::vector<std::string>& signalNames,std::string& APGSteeringName);
    void datalogHistRam(const CSC::Datalog::FunctionalTestRecord& rec,std::string& APGSteeringName );
    void getFlatchStr(unsigned int tn, std::string& histStr);


private:
	RealTimeProcessor(const RealTimeProcessor& source);
	RealTimeProcessor& operator=(const RealTimeProcessor& source);

	void flushTestRecords(bool printHeader);

	void printBinSummaryAllSites(
	  const std::vector<const Datalog::BinSummaryRecord*>&records);
	void printBinSummaryPerSite(
	  const std::map<unsigned int,std::vector<Datalog::BinSummaryRecord*> >&
	  bins);
	void printDeviceInformation(const Datalog::DeviceInformationRecord *rec);
	void printDeviceResult(
	  const std::vector<const Datalog::DeviceResultRecord*>&records);
	void printDeviceSummaries(
	  const std::vector<const Datalog::DeviceSummaryRecord*>&records);
	void printFunctionalTestRecord(
	  const std::vector<const Datalog::FunctionalTestRecord*>&records);
	void printLotInformation(const Datalog::LotInformationRecord *rec);
	void printLotResult(const Datalog::LotResultRecord *rec);
	void printMapConfiguration(const Datalog::MapConfigurationRecord *rec);
	void printMapInformation(const Datalog::MapInformationRecord *rec);
	void printMapResult(const Datalog::MapResultRecord *rec);
	void printParametricTestRecord(
	  const std::vector<const Datalog::ParametricTestRecord*>&records);
	void printSiteInformation(const Datalog::SiteInformationRecord *rec);
	void printTestSummaries(
	  const std::vector<const Datalog::TestSummaryRecord*>&records);
	void printText(const Datalog::TextRecord *rec);
	void printTestRecordHeader();
	void printDeviceResultHeader();

	std::string formatElapsedTime(time_t seconds);
	std::string formatElapsedMicroTime(unsigned long long microSeconds);
	std::string formatHeader(const std::string& title,
	  char spacerChar = '*') const;
	std::string formatPercent(unsigned int low, unsigned int high);
	std::string formatTime(time_t value);
	std::string formatValue(double value, Datalog::TestScale scale,
	  const std::string& units, const std::string& format);

	std::string toString(unsigned int value);
	std::string toString(signed int value);
	std::string toString(unsigned long long value);
	std::string toString(double value, int precision = 8);
	std::string toString(Datalog::MapOrientation value);
	std::string toString(Datalog::MapUnits value);
	std::string toString(Datalog::TestMode value);
	std::string toString(Datalog::TestScale value);
	std::string toString(Datalog::TestStatus value);
	std::string toString(Datalog::TestType value);

	std::string right(const std::string& value, std::string::size_type width);
	std::string right(unsigned int value, std::string::size_type width);
	std::string right(signed int value, std::string::size_type width);
	std::string right(double value, std::string::size_type width);

	std::string left(const std::string& value, std::string::size_type width);
	std::string left(unsigned int value, std::string::size_type width);
	std::string left(signed int value, std::string::size_type width);
	std::string left(double value, std::string::size_type width);

	std::string center(const std::string& value, std::string::size_type width);
	std::string center(unsigned int value, std::string::size_type width);
	std::string center(signed int value, std::string::size_type width);
	std::string center(double value, std::string::size_type width);

	std::string line(std::string::size_type width);

	std::string getSpacer(const std::string& label,
	  std::string::size_type width);

	std::ostream *m_ostream;
	unsigned int m_width;
    unsigned int m_apgDatalog;
    unsigned int m_histRamDatalog;
	unsigned int m_options;
 
	Datalog::TestFilter m_testFilter;
	Datalog::Order m_sortOrder;
	std::map<unsigned int,Datalog::FunctionalTestRecord>m_functionalRecords;
	std::map<unsigned int,Datalog::ParametricTestRecord>m_parametricRecords;
	std::map<unsigned int,Datalog::DeviceSummaryRecord>m_deviceSummaries;
	std::map<unsigned int,std::vector<Datalog::BinSummaryRecord*> >
	  m_hardBinSummaries;
	std::map<unsigned int,Datalog::BinSummaryRecord*>m_hardBinAllSites;
	std::map<unsigned int,Datalog::BinSummaryRecord*>m_softBinAllSites;
	std::map<unsigned int,std::vector<Datalog::BinSummaryRecord*> >
	  m_softBinSummaries;
	std::map<unsigned int,std::vector<Datalog::TestSummaryRecord> >
	  m_testSummaries;

	unsigned int m_siteWidth; 
	unsigned int m_testNoWidth; 
	unsigned int m_testDescWidth; 
	unsigned int m_lowLimitWidth; 
	unsigned int m_highLimitWidth; 
	unsigned int m_resultWidth; 
	unsigned int m_statusWidth; 

	bool m_printTestRecordHeader; 
	bool m_printDeviceResultHeader; 

	unsigned int m_savedTestNumber;
	bool m_queueText;
	unsigned int m_textNo;
	bool m_hasParametricTest;

	void updateTestDescWidth() { 
		if (!m_hasParametricTest) {
			m_testDescWidth = m_width - m_siteWidth - m_testNoWidth -
			  m_statusWidth - 3;
		} else {
			m_testDescWidth = m_width - m_siteWidth - m_testNoWidth -
			  m_lowLimitWidth - m_highLimitWidth - m_resultWidth -
			  m_statusWidth - 6; 
		}
	}
	std::string truncateString(const std::string& label,
	  std::string::size_type width);

	std::vector<Datalog::Record*> m_testRecords;
	std::map<unsigned int,Datalog::DeviceResultRecord > m_deviceResult;
  

};

} // namespace CSC

#define  _CSC_REALTIME_PROCESSOR_H_
#endif //_CSC_REALTIME_PROCESSOR_H_
