#ifndef  _CSC_XML_PROCESSOR_H_

#include <xercesc/dom/DOM.hpp>
XERCES_CPP_NAMESPACE_USE
#include <fstream>
#include <map>
#include "CSCDatalog.h"
#include "CSCDatalogProcessor.h"
#include "CSCDatalogTestFilter.h"

namespace CSC {
namespace XML {

class Processor : public Datalog::Processor
{
public:
	Processor()
	  : m_options(0),
		m_ofstream(0),
		m_fileOk(true),
		m_DOMok(true),
		m_DOMimpl(0),
		m_DOMdoc(0),
		m_lotInfo(0) {}
	virtual ~Processor() {
		stop();
		if (m_DOMdoc != 0) {
			m_DOMdoc->release();
		}
	}

	virtual void setFilterOptions(unsigned long options) {
		m_options = options;
	}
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

	virtual void start() {}
	virtual void stop() {
		closeFile();
		delete m_lotInfo;
		m_lotInfo = 0;
	}

	virtual bool wantRecord(const Datalog::Record& record);
	virtual void processRecord(Datalog::Record& record);

    virtual void acceptCommand(const std::string& command,
      const std::string& arg) {
		if (command == "SetFileName") {
			closeFile();
			m_fileName = arg;
			m_fileOk = true;
		}
	}

private:
	Processor(const Processor& source);
	Processor& operator=(const Processor& source);

	void writeNode(const DOMNode& node, unsigned int indent = 1);
	void closeFile();

	unsigned long m_options;
	Datalog::TestFilter m_testFilter;
	std::string m_fileName;
	std::ofstream *m_ofstream;
	bool m_fileOk;
	bool m_DOMok;
	DOMImplementation *m_DOMimpl;
	DOMDocument *m_DOMdoc;
	Datalog::LotInformationRecord *m_lotInfo;
};

} // namespace XML
} // namespace CSC

#define  _CSC_XML_PROCESSOR_H_
#endif //_CSC_XML_PROCESSOR_H_
