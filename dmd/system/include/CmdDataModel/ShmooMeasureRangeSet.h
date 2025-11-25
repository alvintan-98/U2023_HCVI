#ifndef _SHMOO_MEASURE_RANGE_SET_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooMeasureRange.h"

class CSCShmooMeasureRangeSet : public CSCCmdResult
{
public:  
	CSCShmooMeasureRangeSet();
	CSCShmooMeasureRangeSet(const CSCShmooMeasureRangeSet& source);
	CSCShmooMeasureRangeSet& operator=(const CSCShmooMeasureRangeSet& source);
	~CSCShmooMeasureRangeSet();

	void setName(std::string name) { m_name = name; };
	std::string getName() const { return m_name; };
	void addRange(CSCShmooMeasureRange *range) { m_ranges.push_back(range); }
	std::vector<CSCShmooMeasureRange*>getRanges() const { return m_ranges; }
	void removeAllRanges();

	virtual void marshal(DOMElement *elem);
	virtual void unmarshal(DOMElement *elem);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::ShmooMeasureRangeSet;
	}

private:
	void copyData(const CSCShmooMeasureRangeSet &source);

	std::string m_name;
	std::vector<CSCShmooMeasureRange*>m_ranges;
};

#define   _SHMOO_MEASURE_RANGE_SET_H_
#endif // _SHMOO_MEASURE_RANGE_H_
