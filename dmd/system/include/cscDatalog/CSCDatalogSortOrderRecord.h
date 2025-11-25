#ifndef  _CSC_DATALOG_SORT_ORDER_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class SortOrderRecord : public Record
{
public:
	SortOrderRecord()
	  : Record(SortOrder, Record::SortOrderName),
		m_order(NoOrder) {}
	SortOrderRecord(Order order)
	  : Record(SortOrder, SortOrderName),
		m_order(order) {}
	SortOrderRecord(const SortOrderRecord& source) : Record(source) {
		m_order = source.m_order;
	}
	virtual ~SortOrderRecord() {}

	SortOrderRecord& operator=(const SortOrderRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_order = source.m_order;
		}
		return *this;
	}

	void setOrder(Order order) { m_order = order; }
	Order getOrder() const { return m_order; }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	Order m_order;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_SORT_ORDER_RECORD_H_
#endif //_CSC_DATALOG_SORT_ORDER_RECORD_H_
