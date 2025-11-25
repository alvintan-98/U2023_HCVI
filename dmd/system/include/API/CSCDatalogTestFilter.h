#ifndef _CSC_DATALOG_TEST_FILTER_H_

#include <map>
#include <set>
#include <string>

namespace CSC {
namespace Datalog {

class TestRecord;

class TestFilter
/// Manage a datalog test filter of test numbers and names. For test numbers
/// Individual numbers and range of numbers can be added and removed. The
/// Filter managers overlapping ranges, split ranges, and adjacent numbers
/// to get the minumum set \p std::pair values. Overlapping ranges are
/// combined. Split ranges are split into two seperate ranges. Adjacent
/// test numbers are combined into ranges.
{
public:
	TestFilter() {}
	~TestFilter() {}
	TestFilter(const TestFilter& source)
	  : m_testNumbers(source.m_testNumbers),
		m_testNames(source.m_testNames) {}
	TestFilter& operator=(const TestFilter& source) {
		if (this != &source) {
			m_testNumbers = source.m_testNumbers;
			m_testNames = source.m_testNames;
		}
		return *this;
	}

	/// Add a single test number.
	void addNumber(unsigned int number);
	/// Add a range of test numbers.
	void addRange(unsigned int first, unsigned int last);
	/// Remove a single test number.
	void removeNumber(unsigned int number);
	/// \brief Remove a range of test numbers
	///
	/// Remove a range of test numbers. The range does not need to match
	/// any individual range previously set. All numbers from \p first
	/// to \p last are removed.
	void removeRange(unsigned int first, unsigned int last);
	/// Remove all numbers and ranges.
	void clearNumbers() { m_testNumbers.clear(); }
	/// \brief Get the list of test numbers
	///
	/// \retval "const std::map<unsigned int,std::pair<unsigned int,unsigned int> >&" A constant referance to the list of test numbers.  For a range,
	///    the \p first member of the \p std::pair is the lower limit and the
	///    \p second memeber is the upper limit.  For a single test, both \p
	///    first and \p second are the same value.
	const std::map<unsigned int,std::pair<unsigned int,unsigned int> >&
	  getNumbers() const { return m_testNumbers; }
	
	/// Add a test name.
	void addName(const std::string& name) {
		if (m_testNames.find(name) == m_testNames.end()) {
			m_testNames.insert(name);
		}
	}
	/// Remove a test name.
	void removeName(const std::string& name) {
		std::set<std::string>::iterator pos = m_testNames.find(name);
		if (pos != m_testNames.end()) {
			m_testNames.erase(pos);
		}
	}
	/// Remove all test names.
	void clearNames() { m_testNames.clear(); }
	/// Get the list of test names.
	const std::set<std::string>& getNames() const { return m_testNames; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	bool enabled() const {
		return m_testNumbers.empty() == false || m_testNames.empty() == false;
	}
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::map<unsigned int,std::pair<unsigned int,unsigned int> >
	  m_testNumbers;
	std::set<std::string>m_testNames;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_TEST_FILTER_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_TEST_FILTER_H_
