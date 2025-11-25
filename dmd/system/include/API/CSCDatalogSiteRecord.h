#ifndef  _CSC_DATALOG_SITE_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class SiteRecord : public Record
{
public:
	SiteRecord(RecordType type, const std::string& name)
	  : Record(type, name),
		m_siteNumber(0), 
		m_retest(false){}
	SiteRecord(const SiteRecord& source) : Record(source) {
		m_siteNumber = source.m_siteNumber;
		m_retest=source.m_retest;
	}
	virtual ~SiteRecord() {}

	SiteRecord& operator=(const SiteRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_siteNumber = source.m_siteNumber;
			m_retest=source.m_retest;
		}
		return *this;
	}

	/// Get site number. Site numbers are zero based.
	void setSiteNumber(unsigned int number) { m_siteNumber = number; }
	/// Set site number. Site numbers are zero based.
	unsigned int getSiteNumber() const { return m_siteNumber; }
	/// Set device retest flag.
	void setRetest(bool retest) { m_retest = retest; }

	/// \brief Get device retest flag.
	///
	/// Returns the rest flag.  If \p true, this record is for a retested
	/// device.
	bool getRetest() const { return m_retest; }

protected:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	unsigned int m_siteNumber;
	bool m_retest;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_SITE_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_SITE_RECORD_H_
