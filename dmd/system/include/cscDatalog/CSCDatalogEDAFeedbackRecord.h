#ifndef  _CSC_DATALOG_EDA_FEEDBACK_RECORD_H_

#include <string>
#include <vector>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class Feedback;

class EDAFeedbackRecord : public SiteRecord
{
public:
	EDAFeedbackRecord()
	  : SiteRecord(EDAFeedback, Record::EDAFeedbackName),
		m_testNumber(MissingUInt), m_serialNumber(MissingUInt) {}
	EDAFeedbackRecord(const EDAFeedbackRecord& source)
	  : SiteRecord(source) {
		m_testNumber = source.m_testNumber;
		m_testName = source.m_testName;
		m_feedback = source.m_feedback;
        m_serialNumber = source.m_serialNumber;
	}
	virtual ~EDAFeedbackRecord() {}

	EDAFeedbackRecord& operator=(const EDAFeedbackRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			m_testNumber = source.m_testNumber;
			m_testName = source.m_testName;
			m_feedback = source.m_feedback;
            m_serialNumber = source.m_serialNumber;
		}
		return *this;
	}

	void setTestNumber(unsigned int number) { m_testNumber = number; }
	unsigned int getTestNumber() const { return m_testNumber; }

	void setTestName(const std::string& name) { m_testName = name; }
	const std::string& getTestName() const { return m_testName; }

	void addFeedback(const Feedback& feedback) {
		m_feedback.push_back(feedback);
	}
	size_t getNumFeedback() const { return m_feedback.size(); }
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

    void setSerialNumber(unsigned int number) { m_serialNumber = number; }
    unsigned int getSerialNumber() const { return m_serialNumber; }

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	unsigned int m_testNumber;
	std::string m_testName;
	std::vector<Feedback>m_feedback;
    unsigned int m_serialNumber;
};

class Feedback
{
public:
	Feedback()
	  : m_cellNumber(MissingULong) {}
	Feedback(const std::string& tag, const std::string& chainName,
	  unsigned int cellNumber)
	  : m_tag(tag),
		m_chainName(chainName),
		m_cellNumber(cellNumber) {}
	Feedback(const Feedback& source) {
		m_tag = source.m_tag;
		m_chainName = source.m_chainName;
		m_cellNumber = source.m_cellNumber;
	}
	~Feedback() {}

Feedback& operator=(const Feedback& source) {
		if (this != &source) {
			m_tag = source.m_tag;
			m_chainName = source.m_chainName;
			m_cellNumber = source.m_cellNumber;
		}
		return *this;
	}

	void setTag(const std::string& tag) { m_tag = tag; }
	const std::string& getTag() const { return m_tag; }

	void setChainName(const std::string& name) { m_chainName = name; }
	const std::string& getChainName() const { return m_chainName; }

	void setCellNumber(unsigned int number) { m_cellNumber = number; }
	unsigned int getCellNumber() const { return m_cellNumber; }

	void marshal(void *DOMdoc, void *rootNode) const;
	void unmarshal(void *rootNode);

private:
	std::string m_tag;
	std::string m_chainName;
	unsigned int m_cellNumber;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_EDA_FEEDBACK_RECORD_H_
#endif //_CSC_DATALOG_EDA_FEEDBACK_RECORD_H_
