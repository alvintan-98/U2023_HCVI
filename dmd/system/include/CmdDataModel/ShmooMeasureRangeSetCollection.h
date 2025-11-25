#ifndef _SHMOO_MEASURE_RANGE_SET_COLLECTION_H_

#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooMeasureRangeSet.h"

class CSCShmooMeasureRangeSetCollection : public CSCCmdResult
{
public:  
	CSCShmooMeasureRangeSetCollection();
	CSCShmooMeasureRangeSetCollection(const
	  CSCShmooMeasureRangeSetCollection& source);
	CSCShmooMeasureRangeSetCollection& operator=(const
	  CSCShmooMeasureRangeSetCollection& source);
	~CSCShmooMeasureRangeSetCollection();

	void addSet(CSCShmooMeasureRangeSet *set) { m_sets.push_back(set); }
	std::vector<CSCShmooMeasureRangeSet*>getSets() const  { return m_sets; }


	void removeAllSets();

	virtual void marshal(DOMElement *elem);
	virtual void unmarshal(DOMElement *elem);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::ShmooMeasureRangeSetCol;
	}

private:
	void copyData(const CSCShmooMeasureRangeSetCollection &source);

	std::vector<CSCShmooMeasureRangeSet*>m_sets;
};

#define   _SHMOO_MEASURE_RANGE_SET_COLLECTION_H_
#endif // _SHMOO_MEASURE_RANGE_SET_COLLECTION_H_
