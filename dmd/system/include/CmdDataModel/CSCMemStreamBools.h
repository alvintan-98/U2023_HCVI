#ifndef _CSC_MEM_STREAM_BOOLS_H_

#include <vector>
#include "CSCMemStream.h"

class CSCMemStreamBools : public CSCMemStream
{
public:
	CSCMemStreamBools() {}
	CSCMemStreamBools(const CSCMemStreamBools& source)
	  : m_data(source.m_data) {}
	~CSCMemStreamBools() {}
	CSCMemStreamBools& operator=(const CSCMemStreamBools& source) {
		if (this != &source) {
			m_data = source.m_data;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamBools;
	}

	void addData(bool data) { m_data.push_back(data); }
	const std::vector<bool>& getData() const { return m_data; }

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<bool>m_data;
};

#define  _CSC_MEM_STREAM_BOOLS_H_
#endif //_CSC_MEM_STREAM_BOOLS_H_
