#ifndef _CSC_MEM_STREAM_DOUBLES_H_

#include <vector>
#include "CSCMemStream.h"

class CSCMemStreamDoubles : public CSCMemStream
{
public:
	CSCMemStreamDoubles() {}
	CSCMemStreamDoubles(const CSCMemStreamDoubles& source)
	  : m_data(source.m_data) {}
	~CSCMemStreamDoubles() {}
	CSCMemStreamDoubles& operator=(const CSCMemStreamDoubles& source) {
		if (this != &source) {
			m_data = source.m_data;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDoubles;
	}

	void addData(double data) { m_data.push_back(data); }
	const std::vector<double>& getData() const { return m_data; }

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<double>m_data;
};

#define  _CSC_MEM_STREAM_DOUBLES_H_
#endif //_CSC_MEM_STREAM_DOUBLES_H_
